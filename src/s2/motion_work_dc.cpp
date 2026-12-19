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

const Matrix4x4 *GetCharacterMirrorMatrix();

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

const std::uint16_t motionBoneMatrixOffsets[] = {0x230, 0, 0, 0x1168, 0x12d0, 0x1508, 0, 0, 0x1690, 0x18c8, 0, 0, 0x1908, 0, 0x1a80, 0x1c10, 0x1e48, 0, 0,
    0x1e88, 0, 0x2000, 0x3e0, 0x620, 0x660, 0, 0x760, 0, 0xb10, 0xb50, 0, 0xc50};

const std::uint16_t motionOverrideMatrixPointerOffsets[] = {0x155c, 0, 0x1564, 0x156c, 0x1574, 0, 0x424, 0x914, 0xe04, 0xe0c, 0xe14};

const std::uint16_t motionControllerTargetOffsets[] = {0, 0x0fec, 0x14c4, 0x1884, 0x1e04, 0x05dc, 0x0acc};

const std::uint16_t motionControllerOverridePointerOffsets[] = {0x03dc, 0x1558};

#include "s2/motion_rig_constants_dc.inc"

static const char motionRigNames[17][4] = {
    "ARI", "JOY", "MEI", "BBY", "SEI", "WON", "KMN", "SAM", "RYO", "LLY", "HGN", "TGY", "CHA", "SIN", "SYE", "YUA", "ZBA"};

static const std::uint32_t *const motionRigDefaultRecords[17] = {motionRigDefaults[1], motionRigDefaults[5], motionRigDefaults[8], motionRigDefaults[2],
    motionRigDefaults[11], motionRigDefaults[15], motionRigDefaults[6], motionRigDefaults[10], motionRigDefaults[9], motionRigDefaults[7], motionRigDefaults[4],
    motionRigDefaults[14], motionRigDefaults[3], motionRigDefaults[12], motionRigDefaults[13], motionRigDefaults[16], motionRigDefaults[0]};

MotionRigConstantTables g_motionConstData = {motionRigNames, motionRigDefaultRecords, motionRigDimensionTable};

std::int32_t g_mtwkCurrentIsRyo = 0;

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

Character *g_transitionCharacter = 0;

MotionWork *g_transitionWork = 0;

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

std::int32_t g_motionUseOverride = 0;

std::uint32_t g_motionRigError = 0;

namespace {

#include "s2/motion_entity_rigs.inc"

} // namespace
#define SHENMUE_MOTION_ROOT_SIGNED_WORD MotionRootSignedWord

std::int32_t g_motionUseEnvironment;

void *charFindComp(const Character *character, shen_name token);

std::int32_t g_motionDrawOverridesEnabled = 1;

void GetCharacterLocalPosition(const Character *character, Vector3 *position);

std::uint32_t mtwkApplyTransforms(const Matrix4x4 *matrix);

void mtwkClearRetiredMotionRanges() {
    ClearRetiredMotionRanges();
}

// @verified - d
void MotionRigVersionError(std::uint32_t error) {
    g_motionRigError = error;
    for (;;) {
    }
}

static float motionRigVersion = 1.1f;

void InitializeMotionRig(IKRig *rig, MotionOverrideRig *overrides, std::uint32_t rigType) {
    std::memset(rig, 0, sizeof(*rig));
    const float *const defaults = reinterpret_cast<const float *>(g_motionConstData.defaults[rigType]);
    if (std::fabs(motionRigVersion - defaults[0]) > 0.01f)
        MotionRigVersionError(0);
    rig->boneId = rigType;
    if (rigType == 16U) {
        rig->useOverride = 1U;
        g_motionUseOverride = 1;
    } else {
        rig->useOverride = 0U;
        g_motionUseOverride = 0;
    }
    if (g_motionUseOverride) {
        rig->lowerBody.overrideHips = &overrides->hips;
        rig->lowerBody.overridePelvisTarget = &overrides->pelvisTarget;
        rig->lowerBody.leftHipNode = &overrides->leftHip;
        rig->lowerBody.leftHipWorld = &overrides->leftHipWorld;
        rig->lowerBody.rightHipNode = &overrides->rightHip;
        rig->lowerBody.rightHipWorld = &overrides->rightHipWorld;
        rig->lowerBody.rightToe1Node = &overrides->rightToe1;
        rig->lowerBody.rightToe1World = &overrides->rightToe1World;
        rig->lowerBody.rightToe2Node = &overrides->rightToe2;
        rig->lowerBody.rightToe2World = &overrides->rightToe2World;
        rig->lowerBody.rightToe3Node = &overrides->rightToe3;
        rig->lowerBody.rightToe3World = &overrides->rightToe3World;
        rig->head.aimSourceNode = &overrides->headAimSource;
        rig->head.aimTargetNode = &overrides->headAimTarget;
        rig->head.aimSourceWorld = &overrides->headAimSourceWorld;
        rig->head.nodeA = &overrides->headA;
        rig->head.nodeAWorld = &overrides->headAWorld;
        rig->head.nodeB = &overrides->headB;
        rig->head.nodeBWorld = &overrides->headBWorld;
        rig->head.nodeC = &overrides->headC;
        rig->head.nodeCWorld = &overrides->headCWorld;
    }
    if (!g_motionUseOverride)
        rig->chest.rotation.axes[1].dimensions[0] = defaults[1];
    else
        rig->chest.rotation.axes[2].dimensions[0] = defaults[2];
    rig->chest.target.axes[0].dimensions[0] = defaults[3];
    rig->chest.upperRotation.axes[0].dimensions[0] = defaults[4];
    if (!g_motionUseOverride) {
        rig->head.baseRotation.axes[0].dimensions[0] = defaults[5];
        rig->head.midRotation.axes[0].dimensions[0] = defaults[10];
        rig->head.eyeOffset.x = defaults[12];
        rig->head.eyeOffset.z = defaults[13];
    } else {
        rig->head.baseRotation.axes[1].dimensions[0] = defaults[6];
        rig->head.aimSourceNode->axes[0].dimensions[0] = defaults[7];
        rig->head.aimSourceNode->axes[1].dimensions[0] = defaults[8];
        rig->head.aimTargetNode->axes[0].dimensions[0] = defaults[9];
        rig->head.midRotation.axes[0].dimensions[0] = defaults[10];
        rig->head.midRotation.axes[1].dimensions[0] = defaults[11];
        rig->head.nodeA->axes[1].dimensions[0] = defaults[14];
        rig->head.nodeA->axes[2].dimensions[0] = defaults[15];
        rig->head.nodeB->axes[1].dimensions[0] = defaults[16];
        rig->head.nodeB->axes[2].dimensions[0] = defaults[17];
        rig->head.nodeC->axes[0].dimensions[0] = defaults[18];
        rig->head.nodeC->axes[2].dimensions[0] = defaults[19];
    }
    if (!g_motionUseOverride) {
        rig->rightArm.shoulder.axes[0].dimensions[0] = defaults[20];
        rig->rightArm.shoulder.axes[2].dimensions[0] = defaults[22];
        rig->rightArm.elbow.axes[2].dimensions[0] = defaults[25];
        rig->rightArm.target.axes[1].dimensions[0] = defaults[26];
        rig->rightArm.wristRotation[0].dimensions[0] = defaults[29];
        rig->rightArm.wristRotation[1].dimensions[0] = defaults[28];
    } else {
        rig->rightArm.shoulder.axes[0].dimensions[0] = defaults[20];
        rig->rightArm.shoulder.axes[1].dimensions[0] = defaults[21];
        rig->rightArm.shoulder.axes[2].dimensions[0] = defaults[22];
        rig->rightArm.elbow.axes[0].dimensions[0] = defaults[23];
        rig->rightArm.elbow.axes[1].dimensions[0] = defaults[24];
        rig->rightArm.elbow.axes[2].dimensions[0] = defaults[25];
        rig->rightArm.target.axes[1].dimensions[0] = defaults[26];
    }
    rig->rightArm.target.axes[0].dimensions[0] = defaults[27];
    if (!g_motionUseOverride) {
        rig->leftArm.shoulder.axes[0].dimensions[0] = defaults[30];
        rig->leftArm.shoulder.axes[2].dimensions[0] = defaults[32];
        rig->leftArm.elbow.axes[2].dimensions[0] = defaults[35];
        rig->leftArm.target.axes[1].dimensions[0] = defaults[36];
        rig->leftArm.wristRotation[0].dimensions[0] = defaults[39];
        rig->leftArm.wristRotation[1].dimensions[0] = defaults[38];
    } else {
        rig->leftArm.shoulder.axes[0].dimensions[0] = defaults[30];
        rig->leftArm.shoulder.axes[1].dimensions[0] = defaults[31];
        rig->leftArm.shoulder.axes[2].dimensions[0] = defaults[32];
        rig->leftArm.elbow.axes[0].dimensions[0] = defaults[33];
        rig->leftArm.elbow.axes[1].dimensions[0] = defaults[34];
        rig->leftArm.elbow.axes[2].dimensions[0] = defaults[35];
        rig->leftArm.target.axes[1].dimensions[0] = defaults[36];
    }
    rig->leftArm.target.axes[0].dimensions[0] = defaults[37];
    if (!g_motionUseOverride) {
        rig->lowerBody.hips.axes[1].dimensions[0] = defaults[40];
        rig->lowerBody.leftThigh.axes[1].dimensions[0] = defaults[47];
        rig->lowerBody.leftThigh.axes[2].dimensions[0] = defaults[48];
        rig->lowerBody.leftFootRotation[1].dimensions[0] = defaults[51];
        rig->lowerBody.leftFootRotation[2].dimensions[0] = defaults[52];
        rig->lowerBody.rightThigh.axes[1].dimensions[0] = defaults[57];
        rig->lowerBody.rightThigh.axes[2].dimensions[0] = defaults[58];
        rig->lowerBody.rightFootRotation[1].dimensions[0] = defaults[61];
        rig->lowerBody.rightFootRotation[2].dimensions[0] = defaults[62];
    } else {
        rig->lowerBody.overrideHips->axes[2].dimensions[0] = defaults[41];
        rig->lowerBody.overridePelvisTarget->axes[0].dimensions[0] = defaults[42];
        rig->lowerBody.leftHipNode->axes[0].dimensions[0] = defaults[43];
        rig->lowerBody.leftHipNode->axes[1].dimensions[0] = defaults[44];
        rig->lowerBody.leftHipNode->axes[2].dimensions[0] = defaults[45];
        rig->lowerBody.leftThigh.axes[0].dimensions[0] = defaults[46];
        rig->lowerBody.leftThigh.axes[1].dimensions[0] = defaults[47];
        rig->lowerBody.rightHipNode->axes[0].dimensions[0] = defaults[53];
        rig->lowerBody.rightHipNode->axes[1].dimensions[0] = defaults[54];
        rig->lowerBody.rightHipNode->axes[2].dimensions[0] = defaults[55];
        rig->lowerBody.rightThigh.axes[0].dimensions[0] = defaults[56];
        rig->lowerBody.rightThigh.axes[1].dimensions[0] = defaults[57];
        rig->lowerBody.rightToe1Node->axes[0].dimensions[0] = defaults[63];
        rig->lowerBody.rightToe1Node->axes[1].dimensions[0] = defaults[64];
        rig->lowerBody.rightToe2Node->axes[0].dimensions[0] = defaults[65];
        rig->lowerBody.rightToe2Node->axes[1].dimensions[0] = defaults[66];
        rig->lowerBody.rightToe3Node->axes[0].dimensions[0] = defaults[67];
        rig->lowerBody.rightToe3Node->axes[1].dimensions[0] = defaults[68];
    }
    rig->lowerBody.leftFoot.axes[0].dimensions[0] = defaults[50];
    rig->lowerBody.leftFoot.axes[1].dimensions[0] = defaults[49];
    rig->lowerBody.rightFoot.axes[0].dimensions[0] = defaults[60];
    rig->lowerBody.rightFoot.axes[1].dimensions[0] = defaults[59];
}

struct MotionFootstepAttribute {
    std::uint32_t primary, secondary;
};

// @verified - d
void mtwkGetRegionClocks(MotionWork *work, MotionRegionClock **lower, MotionRegionClock **chest, MotionRegionClock **head, MotionRegionClock **rightArm,
    MotionRegionClock **leftArm) {
    if (lower)
        *lower = &work->lowerBodyClock;
    if (chest)
        *chest = &work->chestClock;
    if (head)
        *head = &work->headClock;
    if (rightArm)
        *rightArm = &work->rightArmClock;
    if (leftArm)
        *leftArm = &work->leftArmClock;
}

void MotionWorkUpdate(Character *character, void *payload);

void MotFileManageTaskEntry_Callback(void *);

void WriteMotionSnapshotData(MotionSnapshot *snapshot, Character *character, MotionWork *work);

bool charIsMotionworkEnabled(Character *character);

bool charIsMotionworkCulled(Character *character);

namespace {

std::int32_t MotionRootSignedWord(std::uint32_t bits) {
    std::int32_t value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

} // namespace
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool mtwkHasTrackCommand(const MotionWork *work, MotionRegion region) {
    bool found = false;
    if (!work)
        return false;
    if (region >= 5U)
        return found;
    const std::uint16_t *stream;
    if (region && (work->regionFlags[region] & 0x100U))
        stream = work->regionTrack[region];
    else
        stream = work->regionTrack[0];
    if (!stream)
        return found;
    const std::uint16_t count = stream[0];
    for (std::int32_t index = 0; index < count; ++index) {
        const std::uint16_t *const packet = reinterpret_cast<const std::uint16_t *>(
            reinterpret_cast<const std::byte *>(stream) + stream[index + 1]);
        if ((packet[1] & 0xffU) != 44U && static_cast<std::uint16_t>(region) == (packet[1] >> 8U))
            found = true;
    }
    return found;
}
#endif

namespace {

Matrix4x4 *characterMirroredControllerMatrices = 0;

} // namespace
bool mtwkCopyTransition(MotionWork *work, const Vector3 *position, std::int32_t yaw, std::int32_t operation, std::int32_t copyType);

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool mtwkRequestClampedPositionTransition(MotionWork *work, const Vector3 *position, std::int32_t yaw, std::int32_t copyType) {
    if (!work || !position || !work->currentMotionId[0])
        return false;
    Vector3 target = *position;
    target.x -= work->cachedRootPosition.x;
    target.y = 0.0f;
    target.z -= work->cachedRootPosition.z;
    const float limit = mtwkGetScaleFactorFor(work->rigBoneId, 8, 0) * 0.55f;
    float distance = Vector3::CalcMagnitude(target);
    float scale = limit * 0.9f;
    if (distance > scale) {
        distance = scale / distance;
        target.x = work->cachedRootPosition.x + distance * target.x;
        target.y = work->cachedRootPosition.y;
        target.z = work->cachedRootPosition.z + distance * target.z;
    } else {
        target = *position;
    }
    mtwkCopyTransition(work, &target, yaw, 6, copyType);
    return true;
}
#endif

// @verified - d
void mtwkSetEnvironmentEnabled(MotionWork *work, std::uint32_t enabled) {
    if (work)
        work->retainedMotionParameter = enabled;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool ApplyCharacterMotionToPose(Character *character, Vector3 *position, Vector3i *rotation, float frame, std::uint16_t motion);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool ApplyCharacterMotionToPose(Character *character, Vector3 *position, Vector3i *rotation, float frame, std::uint16_t motion);
#endif

std::int32_t charGetMotionRigType(const Character *character);

namespace {

Vector3i CopyGetRotation(const Character *character);

} // namespace
std::int16_t CopyHeading(const Vector3 &from, const Vector3 &to) {
    return static_cast<std::int16_t>(InverseFixedAtan2(to.x - from.x, to.z - from.z));
}

std::int32_t UpdateMotionTransitionControllers(Character *character);

void SetCashOrSegaCoins() {
    if (moneyIconFlags & 0x20U)
        return;
    if (moneyIconDrawMode)
        g_nativePlayerStats.cash = moneyIconDisplay;
    else
        g_nativePlayerStats.segaCoins = moneyIconDisplay;
}

void SetMoneyRelatedUIElement_0Wrapper(std::int32_t maximum, std::int16_t duration, std::int32_t step, std::uint32_t flags) {
    SetMoneyRelatedUIElement_0(maximum, duration, step, flags);
}

void SetMoneyRelatedUIElementCopy(std::int16_t maximum, std::int16_t duration, std::int16_t step) {
    SetMoneyRelatedUIElement_0(maximum & 0x7fff, static_cast<std::int16_t>(duration & 0x7fff), step & 0x7fff, 15);
}

// @verified - d
void mtwkRequestRegionDetach(MotionWork *work, MotionRegion region) {
    if (!work)
        return;
    if (region == LowerBody) {
        for (std::int32_t index = 1; index < 5; ++index)
            work->regionFlags[index] |= 0x400U;
    } else if (static_cast<std::uint32_t>(region) < 5) {
        work->regionFlags[region] |= 0x400U;
    }
}

// @verified - d
void mtwkInitFlags(MotionWork *work, std::uint32_t region) {
    if (!work)
        return;
    if (!region) {
        for (std::int32_t index = 1; index < 5; ++index)
            work->regionFlags[index] |= 0x200U;
    } else if (region < 5) {
        work->regionFlags[region] |= 0x200U;
    }
}

// @verified - d
void mtwkCopyRegionTimes(const MotionWork *work, float *split, float *current, float *maximum, MotionRegion region) {
    const std::uint32_t index = static_cast<std::uint32_t>(region);
    if (!work)
        return;
    MotionRegionClock *clocks[5];
    mtwkGetRegionClocks(const_cast<MotionWork *>(work), clocks, clocks + 1, clocks + 2, clocks + 3, clocks + 4);
    if (split)
        *split = clocks[index]->splitTimeFrames;
    if (current)
        *current = clocks[index]->ticksTime;
    if (maximum)
        *maximum = clocks[index]->maxTime;
}

// @verified - d
float mtwkGetSplitFrame(const MotionWork *work, MotionRegion region) {
    if (!work)
        return -1.0f;
    float split;
    mtwkCopyRegionTimes(work, &split, 0, 0, region);
    return split;
}

// @verified - d
float mtwkGetFrame(const MotionWork *work, MotionRegion region) {
    if (!work)
        return -1.0f;
    float frame;
    mtwkCopyRegionTimes(work, 0, &frame, 0, region);
    if (!(work->regionFlags[region] & 0x10U))
        return frame;
    const float speed = mtwkGetSpeed(work, region);
    switch (work->currentRootMode) {
    case 3:
        frame = work->layerSampleFrame[region] - speed * (static_cast<float>(work->blendTotalFrames[region]) - frame);
        while (frame < 0.0f)
            frame += static_cast<float>(GetMotionFrameCount(work->currentMotionId[region])) - 1.0f;
        break;
    case 4:
        frame = (static_cast<float>(GetMotionFrameCount(work->previousMotionId[region])) - 1.0f) -
            (static_cast<float>(work->blendTotalFrames[region]) - frame) * speed;
        break;
    case 5:
        if (!region)
            frame = work->transitionTimer;
        break;
    }
    return frame;
}

// @verified - d
float mtwkGetEndFrame(const MotionWork *work, MotionRegion region) {
    if (!work)
        return -1.0f;
    float maximum;
    mtwkCopyRegionTimes(work, 0, 0, &maximum, region);
    return maximum;
}

float mtwkGetRegionLoopStartOverride(const MotionWork *work, std::uint32_t region) {
    if (!work || region > 4 || !(work->regionFlags[region] & MRF_Transition))
        return -1.0f;
    if (work->regionFlags[region] & 0x100U)
        return work->layerLoopStartTime[region];
    return work->layerLoopStartTime[0];
}

float mtwkGetRegionTimeOverride(const MotionWork *work, std::uint32_t region) {
    if (!work || region > 4 || !(work->regionFlags[region] & MRF_Transition))
        return -1.0f;
    if (work->regionFlags[region] & 0x100U)
        return work->layerSampleFrame[region];
    return work->layerSampleFrame[0];
}

float mtwkGetRegionEndFrameOverride(const MotionWork *work, std::uint32_t region) {
    if (!work || region > 4 || !(work->regionFlags[region] & MRF_Transition))
        return -1.0f;
    if (work->regionFlags[region] & 0x100U)
        return work->layerEndFrame[region];
    return work->layerEndFrame[0];
}

// @verified - d
float mtwkGetSpeed(const MotionWork *work, MotionRegion region) {
    if (!work)
        return 0.0f;
    MotionRegionClock *clocks[5];
    mtwkGetRegionClocks(const_cast<MotionWork *>(work), clocks, clocks + 1, clocks + 2, clocks + 3, clocks + 4);
    return clocks[static_cast<std::uint32_t>(region)]->playbackSpeed;
}

// @verified - d
void mtwkSetLayerFrameRange(MotionWork *work, float loopStart, float start, float end, MotionRegion region) {
    const std::uint32_t index = static_cast<std::uint32_t>(region);
    if (!work || index >= 5)
        return;
    if (loopStart < 0.0f)
        loopStart = 0.0f;
    work->layerLoopStartTime[index] = loopStart;
    if (start < 0.0f)
        start = 0.0f;
    work->pendingLayerStartFrame[index] = start;
    if (end < 0.0f)
        end = 10000.0f;
    work->layerEndFrame[index] = end;
}

// @verified - d
void mtwkSetLayerLoopStartTime(MotionWork *work, float frame, MotionRegion region) {
    if (work) {
        if (frame < 0.0f)
            frame = 0.0f;
        if (static_cast<std::uint32_t>(region) < 5)
            work->layerLoopStartTime[static_cast<std::uint32_t>(region)] = frame;
    }
}

// @verified - d
void mtwkSetRegionEvalTime(MotionWork *work, float frame, MotionRegion region) {
    if (work) {
        if (frame < 0.0f)
            frame = 0.0f;
        if (static_cast<std::uint32_t>(region) < 5)
            work->pendingLayerStartFrame[static_cast<std::uint32_t>(region)] = frame;
    }
}

// @verified - d
void mtwkSetLayerEndFrame(MotionWork *work, float frame, MotionRegion region) {
    if (work) {
        if (frame < 0.0f)
            frame = 10000.0f;
        if (static_cast<std::uint32_t>(region) < 5)
            work->layerEndFrame[static_cast<std::uint32_t>(region)] = frame;
    }
}

// @verified - d
void mtwkSetSpeed(MotionWork *work, float speed, MotionRegion region) {
    if (!work || speed < 0.0f || speed > 4.0f)
        return;
    MotionRegionClock *clocks[5];
    mtwkGetRegionClocks(work, clocks, clocks + 1, clocks + 2, clocks + 3, clocks + 4);
    clocks[static_cast<std::uint32_t>(region)]->playbackSpeed = speed;
}

// @verified - d
void mtwkGetRootPosition(const MotionWork *work, Vector3 *position) {
    position->x = work->cachedRootPosition.x;
    position->y = work->cachedRootPosition.y;
    position->z = work->cachedRootPosition.z;
}

// @verified - d
void mtwkUpdateRootDeltaVector(const MotionWork *work, Vector3 *delta) {
    if (work->motionFlags & 1U) {
        delta->x = work->cachedRootPosition.x - work->previousRootPosition.x;
        delta->y = work->accumulatedTranslation.y;
        delta->z = work->cachedRootPosition.z - work->previousRootPosition.z;
    } else {
        delta->x = work->accumulatedTranslation.x;
        delta->y = work->accumulatedTranslation.y;
        delta->z = work->accumulatedTranslation.z;
    }
}

// @verified - d
void mtwkSetRootPosition(MotionWork *work, const Vector3 *position) {
    work->cachedRootPosition.x = position->x;
    work->cachedRootPosition.y = position->y;
    work->cachedRootPosition.z = position->z;
}

// @verified - d
std::int32_t mtwkGetEntityYaw(const MotionWork *work) {
    return work->entityYaw;
}

// @verified - d
std::uint32_t mtwkGetBoneYaw(const MotionWork *work, std::int32_t bone) {
    return mtwkApplyTransforms(mtwkGetBoneTransform(work, bone));
}

// @verified - d
void mtwkGetEntityRotation(const MotionWork *work, Vector3i *rotation) {
    rotation->x = work->entityRotationX;
    rotation->y = work->entityYaw;
    rotation->z = work->entityRotationZ;
}

// @verified - d
void mtwkSetEntityRotation(MotionWork *work, const Vector3i *rotation) {
    work->entityRotationX = rotation->x;
    work->entityYaw = rotation->y;
    work->entityRotationZ = rotation->z;
}

namespace {

void TranslateMatrix(Matrix4x4 &matrix, float x, float y, float z) {
    matrix.rows[3].x = x + matrix.rows[3].x;
    matrix.rows[3].y = y + matrix.rows[3].y;
    matrix.rows[3].z = z + matrix.rows[3].z;
}

} // namespace
// @verified - d
void mtwkAdvanceInterpolated(MotionWork *work, float x, float y, float z) {
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.hipsWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftThighWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftShinWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftAnkleWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightThighWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightShinWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightAnkleWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.upperChestWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.head.neckWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.head.headWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.shoulderWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.upperArmWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.forearmWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.handWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.shoulderWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.upperArmWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.forearmWorld, x, y, z);
    TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.handWorld, x, y, z);
    if (!reinterpret_cast<MotionWorkBindings *>(work)->rig.useOverride) {
        TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.chestWorld, x, y, z);
        TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.wristWorld, x, y, z);
        TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.wristWorld, x, y, z);
        TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftFootWorld, x, y, z);
        TranslateMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightFootWorld, x, y, z);
    } else {
        TranslateMatrix(*reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftHipWorld, x, y, z);
        TranslateMatrix(*reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightHipWorld, x, y, z);
        TranslateMatrix(*reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe1World, x, y, z);
        TranslateMatrix(*reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe2World, x, y, z);
        TranslateMatrix(*reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe3World, x, y, z);
        TranslateMatrix(*reinterpret_cast<MotionWorkBindings *>(work)->rig.head.aimSourceWorld, x, y, z);
        TranslateMatrix(*reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeAWorld, x, y, z);
        TranslateMatrix(*reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeBWorld, x, y, z);
        TranslateMatrix(*reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeCWorld, x, y, z);
    }
}

namespace {

void TranslateTarget(Vector3 *output, float x, float y, float z) {
    output->x = x + output->x;
    output->y = y + output->y;
    output->z = z + output->z;
}

} // namespace
// @verified - d
void mtwkCopyInterpolated(MotionWork *work, float x, float y, float z) {
    IKRig &rig = reinterpret_cast<MotionWorkBindings *>(work)->rig;
    TranslateTarget(reinterpret_cast<Vector3 *>(rig.chest.target.axes[2].dimensions), x, y, z);
    TranslateTarget(reinterpret_cast<Vector3 *>(rig.head.target.axes[2].dimensions), x, y, z);
    TranslateTarget(reinterpret_cast<Vector3 *>(rig.rightArm.target.axes[2].dimensions), x, y, z);
    TranslateTarget(reinterpret_cast<Vector3 *>(rig.leftArm.target.axes[2].dimensions), x, y, z);
    TranslateTarget(reinterpret_cast<Vector3 *>(rig.lowerBody.leftFoot.axes[2].dimensions), x, y, z);
    TranslateTarget(reinterpret_cast<Vector3 *>(rig.lowerBody.rightFoot.axes[2].dimensions), x, y, z);
    if (rig.useOverride) {
        TranslateTarget(reinterpret_cast<Vector3 *>(rig.lowerBody.overridePelvisTarget->axes[2].dimensions), x, y, z);
        TranslateTarget(reinterpret_cast<Vector3 *>(rig.head.aimTargetNode->axes[2].dimensions), x, y, z);
    }
}

void mtwkTranslateRigInterpolated(MotionWork *work, float x, float y, float z) {
    if (!work)
        return;
    work->accumulatedTranslation.x += x;
    work->accumulatedTranslation.y += y;
    work->accumulatedTranslation.z += z;
    mtwkAdvanceInterpolated(work, x, y, z);
    mtwkCopyInterpolated(work, x, y, z);
    work->cachedRootPosition.x = reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisWorld.rows[3].x;
    work->cachedRootPosition.z = reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisWorld.rows[3].z;
}

void mtwkGetPendingRootTranslation(const MotionWork *work, Vector3 *translation) {
    if (work->motionFlags & 1U) {
        translation->x = work->cachedRootPosition.x - work->previousRootPosition.x - work->accumulatedTranslation.x;
        translation->y = 0.0f;
        translation->z = work->cachedRootPosition.z - work->previousRootPosition.z - work->accumulatedTranslation.z;
    } else {
        translation->x = 0.0f;
        translation->y = 0.0f;
        translation->z = 0.0f;
    }
}

void mtwkGetAccumulatedTranslation(const MotionWork *work, Vector3 *translation) {
    translation->x = work->accumulatedTranslation.x;
    translation->y = work->accumulatedTranslation.y;
    translation->z = work->accumulatedTranslation.z;
}

static std::uint32_t ApplyMotionExtraFlag(MotionWork *work, std::uint32_t flag, std::int32_t operation) {
    std::uint32_t previous = 0;
    std::uint32_t *word;
    if (flag < 32) {
        word = &work->motionFlags;
    } else {
        if (flag > 63)
            return previous;
        flag -= 32;
        word = &work->sequenceFlags;
    }
    const std::uint32_t mask = 1U << flag;
    previous = mask & *word;
    if (operation == 0)
        *word |= mask;
    else if (operation == 2)
        *word &= ~(1U << flag);
    return previous;
}

// @verified - d
std::uint32_t mtwkSetExtraFlag(MotionWork *work, std::uint32_t flag, std::int32_t operation) {
    std::uint32_t result;
    if (!work)
        return 0;
    switch (flag) {
    case 0:
    case 1:
    case 3:
    case 6:
    case 9:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 55:
    case 56:
        result = ApplyMotionExtraFlag(work, flag, operation);
        break;
    default:
        result = ApplyMotionExtraFlag(work, flag, 1);
        break;
    }
    return result;
}

namespace {

// @verified - d
std::uint16_t ApplyMotionRegionFlag(MotionWork *work, std::uint32_t flag, std::int32_t operation, std::uint32_t region) {
    if (flag < 64)
        return 0;
    const std::uint32_t shift = flag - 64;
    std::uint16_t &flags = work->regionFlags[region];
    const std::uint16_t previous = flags & (1U << shift);
    if (operation == 0)
        flags |= static_cast<std::uint16_t>(1U << shift);
    else if (operation == 2)
        flags &= static_cast<std::uint16_t>(~(1U << shift));
    return previous;
}

} // namespace
// @verified - d
std::uint32_t mtwkSetRegionFlag(MotionWork *work, std::uint32_t flag, std::int32_t operation, MotionRegion region) {
    std::uint16_t result = 0;
    if (!work)
        return 0;
    const std::uint32_t index = static_cast<std::uint32_t>(region);
    switch (flag) {
    case 66:
        if (!operation)
            result = ApplyMotionRegionFlag(work, 76, 0, index);
        else
            result = ApplyMotionRegionFlag(work, flag, operation, index);
        break;
    case 69:
    case 71:
    case 73:
    case 74:
    case 76:
        result = ApplyMotionRegionFlag(work, flag, operation, index);
        break;
    case 72:
        operation = 1;
        if (!index) {
            for (std::int32_t target = 1; target < 5; ++target)
                result |= ApplyMotionRegionFlag(work, flag, operation, target);
            return result;
        }
        result = ApplyMotionRegionFlag(work, flag, operation, index);
        break;
    case 70:
        result = work->regionFlags[index] & 0x40U;
        if (MOTN_GetLeadFootFlag(work->currentMotionId[index]))
            result ^= 0x40U;
        break;
    default:
        operation = 1;
        result = ApplyMotionRegionFlag(work, flag, operation, index);
        break;
    }
    return result;
}

// @verified - d
std::int32_t ParentBoneId(std::uint32_t selector) {
    switch (selector) {
    case 0:
        return 0;
    case 2:
        return 1;
    case 7:
        return 2;
    case 10:
        return 3;
    case 17:
        return 4;
    case 25:
        return 5;
    case 30:
        return 6;
    case 38:
        return 7;
    case 34:
        return 8;
    default:
        return -1;
    }
}

std::int32_t ControllerBoneId(std::uint32_t controller) {
    switch (controller) {
    case 0:
        return 0;
    case 1:
        return 2;
    case 2:
        return 7;
    case 3:
        return 10;
    case 4:
        return 17;
    case 5:
        return 25;
    case 6:
        return 30;
    case 7:
        return 38;
    case 8:
        return 34;
    default:
        return -1;
    }
}

// @verified - d
const Matrix4x4 *mtwkGetBoneTransform(const MotionWork *work, std::int32_t boneIndex) {
    const Matrix4x4 *transform;
    if (!work)
        return SHENMUE_MOTION_NULL;
    switch (boneIndex) {
    case 0:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x230);
        break;
    case 3:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x1168);
        break;
    case 4:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x12d0);
        break;
    case 5:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x1508);
        break;
    case 8:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x1690);
        break;
    case 9:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x18c8);
        break;
    case 12:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x1908);
        break;
    case 14:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x1a80);
        break;
    case 15:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x1c10);
        break;
    case 16:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x1e48);
        break;
    case 19:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x1e88);
        break;
    case 21:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x2000);
        break;
    case 22:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x3e0);
        break;
    case 23:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x620);
        break;
    case 24:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x660);
        break;
    case 26:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x760);
        break;
    case 28:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0xb10);
        break;
    case 29:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0xb50);
        break;
    case 31:
        transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0xc50);
        break;
    default:
        if (!work->useMatrixOverrides) {
            switch (boneIndex) {
            case 1:
                transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x1030);
                break;
            case 13:
                transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x1980);
                break;
            case 20:
                transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x1f00);
                break;
            case 27:
                transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x898);
                break;
            case 32:
                transform = reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0xd88);
                break;
            default:
                transform = SHENMUE_MOTION_NULL;
                break;
            }
        } else {
            switch (boneIndex) {
            case 39:
                transform = *reinterpret_cast<const Matrix4x4 *const *>(reinterpret_cast<const std::byte *>(work) + 0x424);
                break;
            case 40:
                transform = *reinterpret_cast<const Matrix4x4 *const *>(reinterpret_cast<const std::byte *>(work) + 0x914);
                break;
            case 41:
                transform = *reinterpret_cast<const Matrix4x4 *const *>(reinterpret_cast<const std::byte *>(work) + 0xe04);
                break;
            case 42:
                transform = *reinterpret_cast<const Matrix4x4 *const *>(reinterpret_cast<const std::byte *>(work) + 0xe0c);
                break;
            case 43:
                transform = *reinterpret_cast<const Matrix4x4 *const *>(reinterpret_cast<const std::byte *>(work) + 0xe14);
                break;
            case 33:
                transform = *reinterpret_cast<const Matrix4x4 *const *>(reinterpret_cast<const std::byte *>(work) + 0x155c);
                break;
            case 35:
                transform = *reinterpret_cast<const Matrix4x4 *const *>(reinterpret_cast<const std::byte *>(work) + 0x1564);
                break;
            case 36:
                transform = *reinterpret_cast<const Matrix4x4 *const *>(reinterpret_cast<const std::byte *>(work) + 0x156c);
                break;
            case 37:
                transform = *reinterpret_cast<const Matrix4x4 *const *>(reinterpret_cast<const std::byte *>(work) + 0x1574);
                break;
            default:
                transform = SHENMUE_MOTION_NULL;
                break;
            }
        }
        break;
    }
    return transform;
}

// @verified - d
bool mtwkCopyBoneTransform(const MotionWork *work, std::int32_t boneIndex, Matrix4x4 *output) {
    if (!work || !output)
        return false;
    const Matrix4x4 *const matrix = mtwkGetBoneTransform(work, boneIndex);
    if (!matrix)
        return false;
    matrix_stack::CopyMatrix(output, matrix);
    return true;
}

bool mtwkSetBoneTransform(MotionWork *work, std::int32_t boneIndex, const Matrix4x4 *transform) {
    if (!work)
        return false;
    switch (boneIndex) {
    case 0:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x230), transform);
        break;
    case 3:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x1168), transform);
        break;
    case 4:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x12d0), transform);
        break;
    case 5:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x1508), transform);
        break;
    case 8:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x1690), transform);
        break;
    case 9:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x18c8), transform);
        break;
    case 12:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x1908), transform);
        break;
    case 14:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x1a80), transform);
        break;
    case 15:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x1c10), transform);
        break;
    case 16:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x1e48), transform);
        break;
    case 19:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x1e88), transform);
        break;
    case 21:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x2000), transform);
        break;
    case 22:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x3e0), transform);
        break;
    case 23:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x620), transform);
        break;
    case 24:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x660), transform);
        break;
    case 26:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x760), transform);
        break;
    case 28:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0xb10), transform);
        break;
    case 29:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0xb50), transform);
        break;
    case 31:
        matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0xc50), transform);
        break;
    default:
        if (!work->useMatrixOverrides) {
            switch (boneIndex) {
            case 1:
                matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x1030), transform);
                break;
            case 13:
                matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x1980), transform);
                break;
            case 20:
                matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x1f00), transform);
                break;
            case 27:
                matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0x898), transform);
                break;
            case 32:
                matrix_stack::CopyMatrix(reinterpret_cast<Matrix4x4 *>(reinterpret_cast<std::byte *>(work) + 0xd88), transform);
                break;
            default:
                return false;
            }
        } else {
            switch (boneIndex) {
            case 39:
                matrix_stack::CopyMatrix(*reinterpret_cast<Matrix4x4 **>(reinterpret_cast<std::byte *>(work) + 0x424), transform);
                break;
            case 40:
                matrix_stack::CopyMatrix(*reinterpret_cast<Matrix4x4 **>(reinterpret_cast<std::byte *>(work) + 0x914), transform);
                break;
            case 41:
                matrix_stack::CopyMatrix(*reinterpret_cast<Matrix4x4 **>(reinterpret_cast<std::byte *>(work) + 0xe04), transform);
                break;
            case 42:
                matrix_stack::CopyMatrix(*reinterpret_cast<Matrix4x4 **>(reinterpret_cast<std::byte *>(work) + 0xe0c), transform);
                break;
            case 43:
                matrix_stack::CopyMatrix(*reinterpret_cast<Matrix4x4 **>(reinterpret_cast<std::byte *>(work) + 0xe14), transform);
                break;
            case 33:
                matrix_stack::CopyMatrix(*reinterpret_cast<Matrix4x4 **>(reinterpret_cast<std::byte *>(work) + 0x155c), transform);
                break;
            case 35:
                matrix_stack::CopyMatrix(*reinterpret_cast<Matrix4x4 **>(reinterpret_cast<std::byte *>(work) + 0x1564), transform);
                break;
            case 36:
                matrix_stack::CopyMatrix(*reinterpret_cast<Matrix4x4 **>(reinterpret_cast<std::byte *>(work) + 0x156c), transform);
                break;
            case 37:
                matrix_stack::CopyMatrix(*reinterpret_cast<Matrix4x4 **>(reinterpret_cast<std::byte *>(work) + 0x1574), transform);
                break;
            default:
                return false;
            }
        }
    }
    return true;
}

// @verified - d
bool mtwkGetBonePosition(MotionWork *work, MotionBoneId bone, Vector3 *position) {
    const Matrix4x4 *transform;
    Matrix4x4 eye;
    if (work) {
        switch (bone) {
        case 2:
        case 7:
        case 10:
        case 17:
        case 25:
        case 30:
        case 34:
        case 38:
            return mtwkGetBoneTargetPosition(work, static_cast<std::int32_t>(bone), position);
        case 6: {
            if (!reinterpret_cast<const Matrix4x4 *>(reinterpret_cast<const std::byte *>(work) + 0x1508))
                return false;
            Matrix4x4_PushMatrixAndTranslate(*reinterpret_cast<const MotionHeadRig *>(reinterpret_cast<const std::byte *>(work) + kMotionHeadRigOffset), &eye);
            position->x = eye.rows[3].x;
            position->y = eye.rows[3].y;
            position->z = eye.rows[3].z;
            return true;
        }
        case 11:
            return mtwkGetBonePosition(work, static_cast<MotionBoneId>(13), position);
        case 18:
            return mtwkGetBonePosition(work, static_cast<MotionBoneId>(20), position);
        default:
            transform = mtwkGetBoneTransform(work, static_cast<std::int32_t>(bone));
            if (transform)
                goto copy;
            break;
        }
    }
    return false;
copy:
    position->x = transform->rows[3].x;
    position->y = transform->rows[3].y;
    position->z = transform->rows[3].z;
    return true;
}

// @verified - d
bool mtwkGetBoneTargetPosition(const MotionWork *work, std::int32_t selector, Vector3 *position) {
    const std::int32_t controller = ParentBoneId(static_cast<std::uint32_t>(selector));
    if (controller == -1)
        return false;
    return mtwkGetControllerTargetPosition(work, static_cast<std::uint32_t>(controller), *position);
}

bool mtwkGetControllerTargetPosition(const MotionWork *work, std::uint32_t controller, Vector3 &position) {
    const std::byte *target = 0;
    if (!work || static_cast<std::int32_t>(controller) > 8)
        return false;
    if (controller < 7U) {
        switch (controller) {
        case 0:
            mtwkGetBonePosition(const_cast<MotionWork *>(work), static_cast<MotionBoneId>(0), &position);
            return true;
        case 1:
            target = reinterpret_cast<const std::byte *>(work) + 0x0fec;
            break;
        case 2:
            target = reinterpret_cast<const std::byte *>(work) + 0x14c4;
            break;
        case 3:
            target = reinterpret_cast<const std::byte *>(work) + 0x1884;
            break;
        case 4:
            target = reinterpret_cast<const std::byte *>(work) + 0x1e04;
            break;
        case 5:
            target = reinterpret_cast<const std::byte *>(work) + 0x05dc;
            break;
        case 6:
            target = reinterpret_cast<const std::byte *>(work) + 0x0acc;
            break;
        }
    } else {
        if (!work->useMatrixOverrides)
            return false;
        switch (controller) {
        case 7:
            target = *reinterpret_cast<const std::byte *const *>(reinterpret_cast<const std::byte *>(work) + 0x03dc) + kMotionOverrideTargetPositionOffset;
            break;
        case 8:
            target = *reinterpret_cast<const std::byte *const *>(reinterpret_cast<const std::byte *>(work) + 0x1558) + kMotionOverrideTargetPositionOffset;
            break;
        }
    }
    const Vector3 *const source = reinterpret_cast<const Vector3 *>(target);
    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    return true;
}

// @verified - d
bool mtwkSetBoneTarget(MotionWork *work, std::int32_t selector, const Vector3 *position) {
    const std::int32_t controller = ParentBoneId(static_cast<std::uint32_t>(selector));
    if (controller == -1)
        return false;
    if (!position) {
        work->activeConstraintTarget[controller] = 0;
        work->latchedConstraintTarget[controller] = 0;
        return false;
    }
    work->constraintBlendSource[controller] = *position;
    work->activeConstraintTarget[controller] = &work->constraintBlendSource[controller];
    work->latchedConstraintTarget[controller] = 0;
    return true;
}

bool mtwkSetControllerTarget(MotionWork *work, std::uint32_t controller, const Vector3 *position) {
    if (!position) {
        work->activeConstraintTarget[controller] = 0;
        work->latchedConstraintTarget[controller] = 0;
        return false;
    }
    work->constraintBlendSource[controller] = *position;
    work->activeConstraintTarget[controller] = &work->constraintBlendSource[controller];
    work->latchedConstraintTarget[controller] = 0;
    return true;
}

// @verified - d
bool mtwkLatchBoneTarget(MotionWork *work, std::int32_t selector, const Vector3 *position) {
    const std::int32_t controller = ParentBoneId(static_cast<std::uint32_t>(selector));
    if (controller == -1)
        return false;
    if (!position) {
        work->activeConstraintTarget[controller] = 0;
        work->latchedConstraintTarget[controller] = 0;
        return false;
    }
    work->constraintBlendSource[controller] = *position;
    work->activeConstraintTarget[controller] = 0;
    work->latchedConstraintTarget[controller] = &work->constraintBlendSource[controller];
    return true;
}

// @verified - d
bool mtwkLatchControllerTarget(MotionWork *work, std::uint32_t controller, const Vector3 *position) {
    if (!position) {
        work->activeConstraintTarget[controller] = 0;
        work->latchedConstraintTarget[controller] = 0;
        return false;
    }
    work->constraintBlendSource[controller] = *position;
    work->activeConstraintTarget[controller] = 0;
    work->latchedConstraintTarget[controller] = &work->constraintBlendSource[controller];
    return true;
}

// @verified - d
float mtwkGetBoneTargetStepLimit(const MotionWork *work, MotionBoneId bone) {
    const std::int32_t controller = ParentBoneId(static_cast<std::uint32_t>(bone));
    return controller == -1 ? 0.0f : work->constraintStepLimit[controller];
}

float mtwkGetConstraintStepLimit(const MotionWork *work, std::int32_t controller) {
    return work->constraintStepLimit[controller];
}

// @verified - d
std::uint32_t mtwkGetConstraintAngle(const MotionWork *work) {
    return static_cast<std::int32_t>(work->constraintStepLimit[2] * 10430.378f) & 0xFFFFU;
}

// @verified - d
bool mtwkSetBoneTargetStepLimit(MotionWork *work, MotionBoneId bone, float limit) {
    const std::int32_t controller = ParentBoneId(static_cast<std::uint32_t>(bone));
    if (controller != -1 && !(limit < 0.0f)) {
        work->constraintStepLimit[controller] = limit;
        return true;
    }
    return false;
}

bool mtwkSetConstraintStepLimit(MotionWork *work, std::int32_t controller, float limit) {
    if (limit < 0.0f)
        return false;
    work->constraintStepLimit[controller] = limit;
    return true;
}

// @verified - d
bool mtwkSetConstraintAngle(MotionWork *work, std::int32_t angle) {
    const float value = static_cast<float>(angle);
    if (value < 0)
        return false;
    work->constraintStepLimit[2] = value / 10430.378f;
    return true;
}

std::int32_t mtwkGetFootstepAttributes(const MotionWork *work, std::uint8_t *attributes) {
    return MOTN_GetFootstepAttributes(mtwkGetAnimationId(work, static_cast<MotionRegion>(0)), attributes);
}

bool mtwkSetSequenceParameter0(MotionWork *work, std::uint32_t value) {
    if (!work)
        return false;
    *reinterpret_cast<std::uint32_t *>(work->retainedSequenceState + 2) = value;
    return true;
}

bool mtwkSetSequenceParameter1(MotionWork *work, std::uint32_t value) {
    if (!work)
        return false;
    *reinterpret_cast<std::uint32_t *>(work->retainedSequenceState + 6) = value;
    return true;
}

bool mtwkSetSequenceParameter2(MotionWork *work, std::uint32_t value) {
    if (!work)
        return false;
    *reinterpret_cast<std::uint32_t *>(work->retainedSequenceState + 10) = value;
    return true;
}

bool mtwkSetSequenceParameter3(MotionWork *work, std::uint32_t value) {
    if (!work)
        return false;
    *reinterpret_cast<std::uint32_t *>(work->retainedSequenceState + 14) = value;
    return true;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
bool mtwkAssignTargetCallback(MotionWork *work, MotionTargetCallback callback, std::int32_t selector) {
    if (!work)
        return false;
    const std::int32_t controller = ParentBoneId(static_cast<std::uint32_t>(selector));
    if (controller == -1)
        return false;
    switch (controller) {
    case 0:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[0].callback = callback;
        break;
    case 1:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[4].callback = callback;
        break;
    case 2:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[6].callback = callback;
        break;
    case 3:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[7].callback = callback;
        break;
    case 4:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[8].callback = callback;
        break;
    case 5:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[2].callback = callback;
        break;
    case 6:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[3].callback = callback;
        break;
    default:
        if (!work->useMatrixOverrides)
            return false;
        switch (controller) {
        case 7:
            reinterpret_cast<MotionWorkBindings *>(work)->targets[1].callback = callback;
            break;
        case 8:
            reinterpret_cast<MotionWorkBindings *>(work)->targets[5].callback = callback;
            break;
        }
        break;
    }
    return true;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
void **mtwkGetTargetField(MotionWork *work, std::int32_t selector, std::int32_t field) {
    if (!work)
        return 0;
    const std::int32_t controller = ParentBoneId(static_cast<std::uint32_t>(selector));
    if (controller == -1)
        return 0;
    switch (controller) {
    case 0:
        return reinterpret_cast<void **>(&reinterpret_cast<MotionWorkBindings *>(work)->targets[0]) + field;
    case 1:
        return reinterpret_cast<void **>(&reinterpret_cast<MotionWorkBindings *>(work)->targets[4]) + field;
    case 2:
        return reinterpret_cast<void **>(&reinterpret_cast<MotionWorkBindings *>(work)->targets[6]) + field;
    case 3:
        return reinterpret_cast<void **>(&reinterpret_cast<MotionWorkBindings *>(work)->targets[7]) + field;
    case 4:
        return reinterpret_cast<void **>(&reinterpret_cast<MotionWorkBindings *>(work)->targets[8]) + field;
    case 5:
        return reinterpret_cast<void **>(&reinterpret_cast<MotionWorkBindings *>(work)->targets[2]) + field;
    case 6:
        return reinterpret_cast<void **>(&reinterpret_cast<MotionWorkBindings *>(work)->targets[3]) + field;
    default:
        if (!work->useMatrixOverrides)
            return 0;
        switch (controller) {
        case 7:
            return reinterpret_cast<void **>(&reinterpret_cast<MotionWorkBindings *>(work)->targets[1]) + field;
        case 8:
            return reinterpret_cast<void **>(&reinterpret_cast<MotionWorkBindings *>(work)->targets[5]) + field;
        }
        return 0;
    }
}

// @verified - d
bool mtwkAssignTargetCallback(MotionWork *work, MotionTargetCallback callback, std::int32_t selector) {
    void **slot = mtwkGetTargetField(work, selector, 6);
    if (slot) {
        *reinterpret_cast<MotionTargetCallback *>(slot) = callback;
        return true;
    }
    return false;
}

// @verified - d
bool mtwkAssignTargetParameter(MotionWork *work, void *parameter, std::int32_t selector) {
    void **slot = mtwkGetTargetField(work, selector, 7);
    if (slot) {
        *slot = parameter;
        return true;
    }
    return false;
}

// @verified - d
MotionTargetCallback mtwkGetTargetCallback(const MotionWork *work, std::int32_t selector) {
    void **slot = mtwkGetTargetField(const_cast<MotionWork *>(work), selector, 6);
    if (slot)
        return *reinterpret_cast<MotionTargetCallback *>(slot);
    return 0;
}

// @verified - d
void *mtwkGetTargetParameter(const MotionWork *work, std::int32_t selector) {
    void **slot = mtwkGetTargetField(const_cast<MotionWork *>(work), selector, 7);
    if (slot)
        return *slot;
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
bool mtwkAssignTargetParameter(MotionWork *work, void *parameter, std::int32_t selector) {
    if (!work)
        return false;
    const std::int32_t controller = ParentBoneId(static_cast<std::uint32_t>(selector));
    if (controller == -1)
        return false;
    switch (controller) {
    case 0:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[0].user = parameter;
        break;
    case 1:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[4].user = parameter;
        break;
    case 2:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[6].user = parameter;
        break;
    case 3:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[7].user = parameter;
        break;
    case 4:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[8].user = parameter;
        break;
    case 5:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[2].user = parameter;
        break;
    case 6:
        reinterpret_cast<MotionWorkBindings *>(work)->targets[3].user = parameter;
        break;
    default:
        if (!work->useMatrixOverrides)
            return false;
        switch (controller) {
        case 7:
            reinterpret_cast<MotionWorkBindings *>(work)->targets[1].user = parameter;
            break;
        case 8:
            reinterpret_cast<MotionWorkBindings *>(work)->targets[5].user = parameter;
            break;
        }
        break;
    }
    return true;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
MotionTargetCallback mtwkGetTargetCallback(const MotionWork *work, std::int32_t selector) {
    if (!work)
        return 0;
    const std::int32_t controller = ParentBoneId(static_cast<std::uint32_t>(selector));
    if (controller == -1)
        return 0;
    switch (controller) {
    case 0:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[0].callback;
    case 1:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[4].callback;
    case 2:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[6].callback;
    case 3:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[7].callback;
    case 4:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[8].callback;
    case 5:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[2].callback;
    case 6:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[3].callback;
    default:
        if (!work->useMatrixOverrides)
            return 0;
        switch (controller) {
        case 7:
            return reinterpret_cast<const MotionWorkBindings *>(work)->targets[1].callback;
        case 8:
            return reinterpret_cast<const MotionWorkBindings *>(work)->targets[5].callback;
        }
        return 0;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
void *mtwkGetTargetParameter(const MotionWork *work, std::int32_t selector) {
    if (!work)
        return 0;
    const std::int32_t controller = ParentBoneId(static_cast<std::uint32_t>(selector));
    if (controller == -1)
        return 0;
    switch (controller) {
    case 0:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[0].user;
    case 1:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[4].user;
    case 2:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[6].user;
    case 3:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[7].user;
    case 4:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[8].user;
    case 5:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[2].user;
    case 6:
        return reinterpret_cast<const MotionWorkBindings *>(work)->targets[3].user;
    default:
        if (!work->useMatrixOverrides)
            return 0;
        switch (controller) {
        case 7:
            return reinterpret_cast<const MotionWorkBindings *>(work)->targets[1].user;
        case 8:
            return reinterpret_cast<const MotionWorkBindings *>(work)->targets[5].user;
        }
        return 0;
    }
}
#endif

std::int32_t mtwkGetBonePairHeading(MotionWork *work, MotionBoneId first, MotionBoneId second) {
    Vector3 a, b;
    mtwkGetBonePosition(work, first, &a);
    mtwkGetBonePosition(work, second, &b);
    if (a.x == b.x && a.z == b.z)
        return 0x10000;
    return static_cast<std::int16_t>(dc::sdk::ArcTan2Fixed(a.x - b.x, a.z - b.z));
}

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
std::uint32_t mtwkGetClipMode(const MotionWork *work) {
    return work->clipMode;
}

// @verified - d
void mtwkSetClipMode(MotionWork *work, std::int32_t mode) {
    work->clipMode = mode;
}
#endif

// @verified - d
void mtwkSetUseEnvFlag(std::int32_t enabled) {
    g_motionUseEnvironment = enabled;
}

// @verified - d
void mtwkSetUnknownField(MotionWork *work, std::uint32_t value) {
    if (work)
        work->retainedMotionParameter = value;
}

// @verified - d
std::uint32_t mtwkGetTrackedRootMode(const MotionWork *work) {
    for (std::int32_t index = 0; index < 5; ++index)
        if (work->regionFlags[index] & 0x10U)
            return work->currentRootMode;
    return 0;
}

// @verified - d
bool mtwkSetRequestedRootMode(MotionWork *work, std::uint32_t mode) {
    if (mode < 6) {
        work->requestedRootMode = static_cast<std::uint8_t>(mode);
        return true;
    }
    return false;
}

// @verified - d
float mtwkGetTransitionFramesRemaining(const MotionWork *work, MotionRegion region) {
    const std::uint32_t index = static_cast<std::uint32_t>(region);
    if (!work || !(work->regionFlags[index] & 0x10U))
        return 0.0f;
    float current;
    mtwkCopyRegionTimes(work, 0, &current, 0, static_cast<MotionRegion>(index));
    switch (work->currentRootMode) {
    case 0:
    default:
        return 0.0f;
    case 1:
    case 3:
    case 4:
    case 5:
        return static_cast<float>(work->blendTotalFrames[index]) - current;
    case 2:
        return static_cast<float>(work->blendRemainingFrames[index]);
    }
}

// @verified - d
bool mtwkSetFrameTime(MotionWork *work, std::uint32_t frames, MotionRegion region) {
    if (static_cast<std::uint32_t>(region) < 5) {
        work->defaultRegionStepFrames[region] = static_cast<std::uint16_t>(frames > 255 ? 255 : frames);
        return true;
    }
    return false;
}

// @verified - d
bool mtwkGetParentBoneWrapper(MotionWork *work, std::int32_t selector) {
    std::uint8_t flags = 0;
    std::uint32_t absolute = static_cast<std::uint32_t>(selector);
    if (selector < 0) {
        flags |= 0x80U;
        absolute = static_cast<std::uint32_t>(static_cast<std::int32_t>(std::fabs(static_cast<float>(selector))));
    } else if (absolute & 0x70000000U) {
        if (absolute & 0x40000000U)
            flags |= 0x80U;
        if (absolute & 0x20000000U)
            flags |= 0x40U;
        if (absolute & 0x10000000U)
            flags |= 0x20U;
    }
    const std::int32_t parent = ParentBoneId(absolute & 0xffU);
    if (parent != -1 && work->currentMotionId[0]) {
        work->parentBoneSelector = flags | static_cast<std::uint8_t>(parent);
        return true;
    }
    return false;
}

// @verified - d
void mtwkSetRootTransformOverride(MotionWork *work, const Matrix4x4 *transform) {
    if (work)
        work->transformStart = transform;
}

// @verified - d
bool mtwkIsRightFootLower(MotionWork *work) {
    Vector3 left, right;
    mtwkGetBonePosition(work, 0x19, &left);
    mtwkGetBonePosition(work, 0x1e, &right);
    if (left.y > right.y)
        return true;
    return false;
}

// @verified - d
bool mtwkIsRightFootTargetAhead(MotionWork *work) {
    Vector3 left, right, root;
    mtwkGetBonePosition(work, static_cast<MotionBoneId>(0), &root);
    mtwkGetBonePosition(work, static_cast<MotionBoneId>(25), &left);
    mtwkGetBonePosition(work, static_cast<MotionBoneId>(30), &right);
    left.x -= root.x;
    left.z -= root.z;
    right.x -= root.x;
    right.z -= root.z;
    matrix_stack::PushUnitMatrix();
    Matrix4x4::RotateAroundY_Wrapper(0U - static_cast<std::uint32_t>(work->entityYaw));
    Matrix4x4::TransformPoint(left, left);
    Matrix4x4::TransformPoint(right, right);
    PopCurrentMatrix(1);
    if (left.z < right.z)
        return true;
    return false;
}

// @verified - d
std::uint32_t mtwkSetProjectionAngle(MotionWork *work, std::int32_t angle, std::int32_t slot) {
    switch (slot) {
    case 0:
        work->retainedCollisionValues[0] = dc::sdk::CosFixed(static_cast<std::uint16_t>(angle)) / dc::sdk::SinFixed(static_cast<std::uint16_t>(angle));
        return 1;
    case 1:
        work->retainedCollisionValues[1] = dc::sdk::CosFixed(static_cast<std::uint16_t>(angle)) / dc::sdk::SinFixed(static_cast<std::uint16_t>(angle));
        return 1;
    case 2:
        work->retainedCollisionValues[2] = -(dc::sdk::CosFixed(static_cast<std::uint16_t>(angle)) / dc::sdk::SinFixed(static_cast<std::uint16_t>(angle)));
        return 1;
    }
    return 0;
}

// @verified - d
std::uint32_t mtwkGetProjectionAngle(const MotionWork *work, std::int32_t slot) {
    float value;
    switch (slot) {
    case 0:
        value = work->retainedCollisionValues[0];
        break;
    case 1:
        value = work->retainedCollisionValues[1];
        break;
    case 2:
        value = work->retainedCollisionValues[2];
        break;
    default:
        return 0;
    }
    return dc::sdk::ArcTanFixed(std::fabs(value));
}

// @verified - d
bool mtwkAssignRigYawOffset(MotionWork *work, std::int32_t offset) {
    if (!work)
        return false;
    work->requestedRootYawOffset = offset;
    return true;
}

float mtwkSetRigScale(MotionWork *work, float scale) {
    float result = -1.0f;
    const MotnAnimationHeader *sequence = 0;
    if (work) {
        if (!work->currentMotionId[0])
            return result;
        std::uint16_t motionId = work->currentMotionId[0];
        if (motionId)
            sequence = MOTN_GetDataForAnimId(motionId);
        else if ((motionId = work->queuedMotionId[0]) != 0)
            sequence = MOTN_GetDataForAnimId(motionId);
        if (!sequence)
            return result;
        const float factor = mtwkGetScaleFactorFor(work->rigBoneId, static_cast<std::uint32_t>(static_cast<std::int8_t>(sequence->flags)), 0);
        if (factor != 0.0f) {
            result = reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisPosition[2].channel.scale / factor;
            work->overrideBlendTime = scale;
        }
    }
    return result;
}

// @verified - d
bool mtwkSetDrawOverrideData(MotionWork *work, const Matrix4x4 *matrix) {
    if (!work)
        return false;
    work->drawOverrideData = matrix;
    return true;
}

// @verified - d
const Matrix4x4 *mtwkGetDrawOverrideData(const MotionWork *work) {
    return work ? work->drawOverrideData : 0;
}

bool mtwkSetDrawOverrideParameter(MotionWork *work, void *parameter) {
    if (!work)
        return false;
    *reinterpret_cast<void **>(work->retainedExecutionStateTail) = parameter;
    return true;
}

void *mtwkGetDrawOverrideParameter(const MotionWork *work) {
    return work ? *reinterpret_cast<void *const *>(work->retainedExecutionStateTail) : 0;
}

// @verified - d
void mtwkSetReactFlags(MotionWork *work, std::uint8_t flags) {
    if (work)
        work->environmentFlags |= flags & 15U;
}

// @verified - d
float mtwkGetClusterPosition(const MotionWork *work, Vector3 *position) {
    if (!work)
        return 0.0f;
    *position = work->clusterCenter;
    return work->clusterRadius;
}

// @verified - d
bool mtwkSetIkTargetPosition(MotionWork *work, Vector3 *position) {
    if (!work)
        return false;
    work->ikTargetPosition = position;
    return true;
}

// @verified - d
void mtwkSetPelvisYawStep(MotionWork *work, std::int16_t step) {
    work->pelvisYawStep = step;
}

// @verified - d
bool mtwkHasRegionTracks(const MotionWork *work) {
    bool found = false;
    if (!work)
        return false;
    for (std::int32_t region = 0; region < 5; ++region)
        if (!(work->regionFlags[region] & 0x100U) && work->regionTrack[region])
            found = true;
    return found;
}

float mtwkGetHandTrackValue(const MotionWork *work) {
    return *reinterpret_cast<const float *>(work->retainedHandTrackState);
}

void mtwkSetHandTrackValue(MotionWork *work, float value) {
    *reinterpret_cast<float *>(work->retainedHandTrackState) = value;
}

namespace {

// @verified - d
void BindMotionNode(MT7Node *model, std::int16_t id, const Matrix4x4 *matrix) {
    MT7Node *const node = FindMT7Node(model, id);
    if (node)
        node->transformOverride = matrix;
}

} // namespace
// @verified - d
void BindMotionControllerMatricesToModelNodes(MotionWork *work, MT7Node *model) {
    IKRig &rig = reinterpret_cast<MotionWorkBindings *>(work)->rig;
    if (work->sequenceFlags & MSF_ModelMatricesBound)
        return;
    ClearShadowNodeTransforms(model);
    BindMotionNode(model, 1, &rig.chest.upperChestWorld);
    BindMotionNode(model, 2, &rig.head.neckWorld);
    BindMotionNode(model, -67, &rig.head.headWorld);
    BindMotionNode(model, 4, &rig.rightArm.shoulderWorld);
    BindMotionNode(model, 5, &rig.rightArm.upperArmWorld);
    BindMotionNode(model, 6, &rig.rightArm.forearmWorld);
    BindMotionNode(model, -65, &rig.rightArm.handWorld);
    BindMotionNode(model, 9, &rig.leftArm.shoulderWorld);
    BindMotionNode(model, 10, &rig.leftArm.upperArmWorld);
    BindMotionNode(model, 11, &rig.leftArm.forearmWorld);
    BindMotionNode(model, -66, &rig.leftArm.handWorld);
    BindMotionNode(model, 14, &rig.lowerBody.hipsWorld);
    BindMotionNode(model, 16, &rig.lowerBody.leftThighWorld);
    BindMotionNode(model, 17, &rig.lowerBody.leftShinWorld);
    BindMotionNode(model, 18, &rig.lowerBody.leftAnkleWorld);
    BindMotionNode(model, 21, &rig.lowerBody.rightThighWorld);
    BindMotionNode(model, 22, &rig.lowerBody.rightShinWorld);
    BindMotionNode(model, 23, &rig.lowerBody.rightAnkleWorld);
    if (!rig.useOverride) {
        BindMotionNode(model, 0, &rig.chest.chestWorld);
        BindMotionNode(model, 7, &rig.rightArm.wristWorld);
        BindMotionNode(model, 12, &rig.leftArm.wristWorld);
    } else {
        BindMotionNode(model, 0, &rig.lowerBody.pelvisWorld);
        BindMotionNode(model, 15, rig.lowerBody.leftHipWorld);
        BindMotionNode(model, 20, rig.lowerBody.rightHipWorld);
        BindMotionNode(model, 55, rig.lowerBody.rightToe1World);
        BindMotionNode(model, 56, rig.lowerBody.rightToe2World);
        BindMotionNode(model, 57, rig.lowerBody.rightToe3World);
        BindMotionNode(model, -79, rig.head.aimSourceWorld);
        BindMotionNode(model, 58, rig.head.nodeAWorld);
        BindMotionNode(model, 59, rig.head.nodeBWorld);
        BindMotionNode(model, 119, rig.head.nodeCWorld);
    }
    work->sequenceFlags |= MSF_ModelMatricesBound;
}

// @verified - d
void AllocateCharacterMirrorMatrices(std::int32_t enabled) {
    if (enabled) {
        characterMirroredControllerMatrices = static_cast<Matrix4x4 *>(HLib::AllocateTaskData(0x780, shen_name(SHEN_NAME4('M', 'I', 'R', 'M'))));
    } else if (characterMirroredControllerMatrices) {
        HLib::FreeTaskData(characterMirroredControllerMatrices);
        characterMirroredControllerMatrices = 0;
    }
}

namespace {

// @verified - d
void BindMirroredMotionNode(MT7Node *model, std::int16_t id, const Matrix4x4 *matrix, std::int32_t index) {
    MT7Node *const node = FindMT7Node(model, id);
    if (node) {
        matrix_stack::LoadMatrix(GetCharacterMirrorMatrix());
        Matrix4x4::MultiplyWithPrePassMatrix(matrix);
        matrix_stack::GetMatrix(characterMirroredControllerMatrices + index);
        node->transformOverride = characterMirroredControllerMatrices + index;
    }
}

} // namespace
// @verified - d
void mtwkBindMirroredControllerMatricesToModelNodes(MotionWork *work, MT7Node *model) {
    matrix_stack::Matrix4x4_Push(0);
    ClearShadowNodeTransforms(model);
    std::int32_t index = 0;
    BindMirroredMotionNode(model, 1, &reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.upperChestWorld, index++);
    BindMirroredMotionNode(model, -67, &reinterpret_cast<MotionWorkBindings *>(work)->rig.head.headWorld, index++);
    BindMirroredMotionNode(model, 2, &reinterpret_cast<MotionWorkBindings *>(work)->rig.head.neckWorld, index++);
    BindMirroredMotionNode(model, 4, &reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.shoulderWorld, index++);
    BindMirroredMotionNode(model, 5, &reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.upperArmWorld, index++);
    BindMirroredMotionNode(model, 6, &reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.forearmWorld, index++);
    BindMirroredMotionNode(model, -65, &reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.handWorld, index++);
    BindMirroredMotionNode(model, 9, &reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.shoulderWorld, index++);
    BindMirroredMotionNode(model, 10, &reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.upperArmWorld, index++);
    BindMirroredMotionNode(model, 11, &reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.forearmWorld, index++);
    BindMirroredMotionNode(model, -66, &reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.handWorld, index++);
    BindMirroredMotionNode(model, 14, &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.hipsWorld, index++);
    BindMirroredMotionNode(model, 16, &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftThighWorld, index++);
    BindMirroredMotionNode(model, 17, &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftShinWorld, index++);
    BindMirroredMotionNode(model, 18, &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftAnkleWorld, index++);
    BindMirroredMotionNode(model, 21, &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightThighWorld, index++);
    BindMirroredMotionNode(model, 22, &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightShinWorld, index++);
    BindMirroredMotionNode(model, 23, &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightAnkleWorld, index++);

    if (!reinterpret_cast<MotionWorkBindings *>(work)->rig.useOverride) {
        BindMirroredMotionNode(model, 0, &reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.chestWorld, index++);
        BindMirroredMotionNode(model, 7, &reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.wristWorld, index++);
        BindMirroredMotionNode(model, 12, &reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.wristWorld, index++);
    } else {
        BindMirroredMotionNode(model, 0, &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisWorld, index++);
        BindMirroredMotionNode(model, 15, reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftHipWorld, index++);
        BindMirroredMotionNode(model, 20, reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightHipWorld, index++);
        BindMirroredMotionNode(model, 55, reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe1World, index++);
        BindMirroredMotionNode(model, 56, reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe2World, index++);
        BindMirroredMotionNode(model, 57, reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe3World, index++);
        BindMirroredMotionNode(model, -79, reinterpret_cast<MotionWorkBindings *>(work)->rig.head.aimSourceWorld, index++);
        BindMirroredMotionNode(model, 58, reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeAWorld, index++);
        BindMirroredMotionNode(model, 59, reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeBWorld, index++);
        BindMirroredMotionNode(model, 119, reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeCWorld, index++);
    }
    PopCurrentMatrix(1);
}

// @verified - d
void SampleMotionStreamChannels(
    MotionRigAxis *axes, const MotnAnimationHeader *animation, float *output, std::uint32_t first, std::uint32_t count, float frame) {
    const std::uint16_t flags = animation->flags;
    const std::uint16_t frames = animation->frameCount;
    const std::int16_t keyDataOffset = animation->keyDataOffset;
    if ((flags >> 8) & 1U)
        g_motionWideKeyCounts = reinterpret_cast<const std::uint16_t *>(reinterpret_cast<const std::byte *>(animation) + sizeof(MotnAnimationHeader));
    else
        g_motionKeyCounts = reinterpret_cast<const std::uint8_t *>(reinterpret_cast<const std::byte *>(animation) + sizeof(MotnAnimationHeader));
    g_motionKeyData = reinterpret_cast<const std::uint16_t *>(reinterpret_cast<const std::byte *>(animation) + keyDataOffset);
    if (first)
        SetMotionStreamFlags(static_cast<std::int32_t>(first - 1U), motionInitStream, flags);
    g_motionInitFlags = motionInitStream;
    g_motionAnimFlags = flags;
    g_motionPreviousAnimTime = 0.0f;
    g_motionMaximumAnimTime = static_cast<float>(static_cast<std::int32_t>(frames) - 1) * kMotionStreamFrameSeconds;
    for (std::uint32_t index = 0; index < count; ++index)
        ReadMotionKeyBlock(axes[index].channel);
    g_motionInterpolationType = 0;
    if (0.0f > frame)
        g_motionCurrentAnimTime = g_motionMaximumAnimTime;
    else
        g_motionCurrentAnimTime = frame * kMotionStreamFrameSeconds;
    for (std::uint32_t index = 0; index < count; ++index)
        output[index] = SampleMotionRigChannelAdvance(axes[index].channel);
}

// @verified - d
float GetMotionRigScale(std::uint16_t target, std::uint16_t source, std::int32_t dimension) {
    float scale = 1.0f;
    const float (*const dims)[6] = g_motionConstData.dimensions;
    if (target != source)
        scale = dims[target][dimension] / dims[source][dimension];
    return scale;
}

// @verified - d
bool SampleNativeMotionRootAndRotation(std::uint16_t animation, std::int32_t boneId, float frame, Vector3 *position, Vector3i *rotation) {
    const MotnAnimationHeader *const data = MOTN_GetDataForAnimId(animation);
    if (!data) {
        if (position)
            position->x = position->y = position->z = 0.0f;
        if (rotation)
            rotation->x = rotation->y = rotation->z = 0;
        return false;
    }
    const std::uint16_t sourceRig = data->flags & 0xffU;
    if (boneId > 16)
        boneId = 8;
    float scale;
    if (boneId < 0)
        scale = 1.0f;
    else
        scale = GetMotionRigScale(static_cast<std::uint16_t>(boneId), sourceRig, 0);
    MotionRigAxis axes[6];
    UpdateAnimRate(axes[0].channel, scale, 0.0f);
    UpdateAnimRate(axes[1].channel, scale, 0.0f);
    UpdateAnimRate(axes[2].channel, scale, 0.0f);
    UpdateAnimRate(axes[3].channel, 1.0f, 0.0f);
    UpdateAnimRate(axes[4].channel, 1.0f, 0.0f);
    UpdateAnimRate(axes[5].channel, 1.0f, 0.0f);
    float sampled[6];
    SampleMotionStreamChannels(axes, data, sampled, 0, 6, frame);
    if (position) {
        position->x = sampled[0];
        position->y = sampled[1];
        position->z = sampled[2];
    }
    if (rotation) {
        rotation->x = static_cast<std::int32_t>((sampled[5] * 57.29578f) * 182.04443f);
        rotation->y = static_cast<std::int32_t>((sampled[4] * 57.29578f) * 182.04443f);
        rotation->z = static_cast<std::int32_t>((sampled[3] * 57.29578f) * 182.04443f);
    }
    return true;
}

// @verified - d
bool SampleNativeMotionRoot(std::uint16_t animation, std::int32_t boneId, float frame, Vector3 *output) {
    const MotnAnimationHeader *const data = MOTN_GetDataForAnimId(animation);
    if (!data) {
        if (output)
            output->x = output->y = output->z = 0.0f;
        return false;
    }
    const std::uint16_t sourceRig = data->flags & 0xffU;
    if (boneId > 16)
        boneId = 8;
    float scale;
    if (boneId < 0)
        scale = 1.0f;
    else
        scale = GetMotionRigScale(static_cast<std::uint16_t>(boneId), sourceRig, 0);
    MotionRigAxis axes[3];
    UpdateAnimRate(axes[0].channel, scale, 0.0f);
    UpdateAnimRate(axes[1].channel, scale, 0.0f);
    UpdateAnimRate(axes[2].channel, scale, 0.0f);
    float sampled[3];
    SampleMotionStreamChannels(axes, data, sampled, 0, 3, frame);
    if (output) {
        output->x = sampled[0];
        output->y = sampled[1];
        output->z = sampled[2];
    }
    return true;
}

void mtwkSampleQueuedMotionRoot(MotionWork *work, float frame, Vector3 *output) {
    const std::uint32_t bone = mtwkGetRigBoneId(work);
    const std::uint16_t queued = work->queuedMotionId[0];
    std::uint16_t animation;
    std::uint16_t mirrored;
    if (queued) {
        animation = queued;
        const std::uint32_t lead = static_cast<std::int16_t>(work->regionFlags[0]) & 0x20U;
        mirrored = lead != MOTN_GetLeadFootFlag(queued);
    } else {
        animation = work->currentMotionId[0];
        mirrored = work->regionFlags[0] & MRF_Mirrored;
    }
    SampleNativeMotionRoot(animation, bone, frame, output);
    if (mirrored)
        output->x = -output->x;
}

// @verified - d
void mtwkSampleCurrentMotion(MotionWork *work, float frame, Vector3 *output) {
    const std::int32_t bone = static_cast<std::int32_t>(mtwkGetRigBoneId(work));
    const std::uint16_t queued = work->queuedMotionId[0];
    std::uint16_t animation;
    std::uint32_t mirrored;
    float previousFrame;
    if (queued) {
        animation = queued;
        if (frame != 0)
            mtwkSetRegionEvalTime(work, frame, LowerBody);
        const std::uint32_t leadFoot = work->regionFlags[0] & 0x20U;
        mirrored = leadFoot != MOTN_GetLeadFootFlag(animation);
        previousFrame = -1;
    } else {
        animation = work->currentMotionId[0];
        previousFrame = work->layerPreviousTicks[0];
        if (previousFrame > frame)
            previousFrame = -1;
        mtwkSetRegionEvalTime(work, frame, LowerBody);
        mirrored = work->regionFlags[0] & 0x40U;
    }
    Vector3 previous;
    if (previousFrame >= 0) {
        SampleNativeMotionRoot(animation, bone, previousFrame, &previous);
        if (mirrored)
            previous.x = -previous.x;
    } else {
        previous.x = 0;
        previous.z = 0;
    }
    previous.y = 0;
    SampleNativeMotionRoot(animation, bone, frame, output);
    if (mirrored)
        output->x = -output->x;
    output->x -= previous.x;
    output->z -= previous.z;
}

} // namespace s2
} // namespace shenmue

#undef SHENMUE_MOTION_ROOT_SIGNED_WORD
#undef SHENMUE_COPY_STATE
#undef SHENMUE_COPY_ANIMATION
#undef SHENMUE_MOTION_NULL
#undef SHENMUE_MOTION_CONST_CAST

#endif
