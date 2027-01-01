#pragma once
#ifndef SHENMUE_S1_TASK_CHAR_HPP
#define SHENMUE_S1_TASK_CHAR_HPP

#include "shenmue_dc.h"
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
#include "s1/task/char_types_dc.h"
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/character_attachment_dc.h"
#include <stdbool.h>
#include <stdint.h>

float CHAR_GetCachedCullDistance(Character *character);
void CHAR_GetCachedViewPosition(Character *character, Vector3 *position);
int32_t CHAR_IsMapOcclusionBypassed(Character *character);
int32_t CHAR_IsForcedVisibilityCheck(Character *character);
int32_t CHAR_IsShadowEnabled(Character *character);

extern const uint32_t kHeadLookCommands[22];

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/hlib_dc.h"
#include "common/math_dc.h"

#define CHARACTER_ENTITY ((shen_name)(SHEN_NAME4('C', 'E', 'W', 'P')))
#define CHAR_GROUP_ERROR ((shen_name)(SHEN_NAME4('E', 'R', 'R', 'R')))
#define COMPONENT_CLIP ((shen_name)(SHEN_NAME4('C', 'L', 'I', 'P')))
#define COMPONENT_MOTM ((shen_name)(SHEN_NAME4('M', 'O', 'T', 'M')))
#define COMPONENT_LKPT ((shen_name)(SHEN_NAME4('L', 'K', 'P', 'T')))
#define COMPONENT_CPCT ((shen_name)(SHEN_NAME4('C', 'P', 'C', 'T')))
#define COMPONENT_CPAM ((shen_name)(SHEN_NAME4('C', 'P', 'A', 'M')))
#define COMPONENT_OSAG ((shen_name)(SHEN_NAME4('O', 'S', 'A', 'G')))
#define COMPONENT_MODL ((shen_name)(SHEN_NAME4('M', 'O', 'D', 'L')))
#define COMPONENT_CLOK ((shen_name)(SHEN_NAME4('C', 'L', 'O', 'K')))
extern const uint8_t kCharacterMotionMasks[7];
SHEN_INLINE constexpr uint32_t kCharacterComponentTiming = 0x80000000U;
#define CHARACTER_BUCKET_NODE ((shen_name)(SHEN_NAME4('C', 'H', 'A', 'R')))
#define CHARACTER_ID_NODE ((shen_name)(SHEN_NAME4('C', 'H', 'I', 'D')))
typedef void (*CharacterComponentCallback)(Character *, void *);
typedef void (*CharacterPoseCallback)(Character *);
typedef void (*CharacterDrawCallback)(void *, float);

struct CharacterNodePrefix {
    CharacterNodePrefix *transformLink;
    Vector3 localPosition;
    Vector3i localRotation;
    int32_t layer;
    void *mapQuery;
};

extern Matrix4x4 g_characterTransformScratch;
void TransformCharacterHierarchyZYX(const CharacterNodePrefix *node);
void CHAR_RotateHierarchyXYZ(int32_t x, int32_t y, int32_t z);
void GetPositionForEntity_Vector3(const CharacterNodePrefix *node, Vector3 *position);
void SetPositionForEntity(CharacterNodePrefix *node, const Vector3 *position);
void WorldToEntityLocalPoint(const CharacterNodePrefix *node, Vector3 *point);
void LocalToEntityWorldPoint(const CharacterNodePrefix *node, Vector3 *point);
void WorldToMatrixLocalPoint(const Matrix4x4 *matrix, Vector3 *point);

struct CharacterComponentNode {
    CharacterComponentNode *greaterChild;
    CharacterComponentNode *lessChild;
    uint32_t componentId;
    CharacterComponentNode *next;
    uint32_t flags;
    void (*updateCallback)(Character *, void *);
    void (*destroyCallback)(Character *, void *);
    void (*drawCallback)(Character *, void *);
};

struct CharacterComponentHeapBlock {
    CharacterComponentHeapBlock *next;
    uint32_t usedSize;
};

union CharacterFlags {
    uint32_t value;
    SHEN_BYTE bytes[4];
};

struct CharacterAttachmentControl {
    SHEN_BYTE retained00[0x3c];
    uint8_t *flags;
};
struct CharacterAttachmentNode {
    SHEN_BYTE retained00[0xf];
    uint8_t flags;
    SHEN_BYTE retained10[0xf0];
    CharacterAttachmentNode *next;
};
struct CharacterAttachmentComponent {
    SHEN_BYTE retained00[0x1e4];
    CharacterAttachmentNode *nodes;
};

struct Character {
    shen_name identifier;
    CharacterNodePrefix *transformLink;
    Vector3 localPosition;
    Vector3i localRotation;
    int32_t layer;
    void *mapQuery;
    Vector3 accumulatedDisplacement;
    Vector3 scale;
    CharacterAttachmentControl *attachmentControl;
    void *shadowObject;
    float renderOpacity;
    float cachedCullDistance;
    Vector3 cachedViewPosition;
    Vector3 shadowPosition;
    Vector3 shadowScale;
    int32_t shadowParameter;
    int32_t shadowMode;
    float shadowHeight;
    int32_t displacementHandled;
    int8_t motionFlags;
    uint8_t reserved85;
    uint16_t allocatedSize;
    CharacterFlags flags;
    float clipAngle;
    int32_t groupId;
    CharacterComponentHeapBlock *componentAllocationBlocks;
    CharacterComponentNode *componentList;
    CharacterComponentNode *componentTree;
    void *unknownAllocationBlocks;
    int16_t propertyRoot;
    int16_t firstFreeProperty;
    void (*figurePoseCallback)(Character *);
    void (*processShadowCallback)(Character *);
    void (*drawCallback)(void *, float);
    void (*alphaDrawCallback)(void *, float);
    uint32_t lightMask;
    float lightRadius;
};

struct CharacterBucketNode {
    CharacterBucketNode *next;
    Character *character;
    Task *task;
};
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/character_attachment_dc.h"
#include "common/math_dc.h"
#include "common/types_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/char_types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define CHARACTER_ENTITY ((shen_name)(SHEN_NAME4('C', 'E', 'W', 'P')))
#define CHAR_GROUP_ERROR ((shen_name)(SHEN_NAME4('E', 'R', 'R', 'R')))
#define CHARACTER_BUCKET_NODE ((shen_name)(SHEN_NAME4('C', 'H', 'A', 'R')))
#define CHARACTER_ID_NODE ((shen_name)(SHEN_NAME4('C', 'H', 'I', 'D')))
#define COMPONENT_MOTM ((shen_name)(SHEN_NAME4('M', 'O', 'T', 'M')))
#define COMPONENT_CPAM ((shen_name)(SHEN_NAME4('C', 'P', 'A', 'M')))
#define COMPONENT_CPCT ((shen_name)(SHEN_NAME4('C', 'P', 'C', 'T')))
#define COMPONENT_CLIP ((shen_name)(SHEN_NAME4('C', 'L', 'I', 'P')))
#define COMPONENT_CLOK ((shen_name)(SHEN_NAME4('C', 'L', 'O', 'K')))
#define COMPONENT_LKPT ((shen_name)(SHEN_NAME4('L', 'K', 'P', 'T')))
#define COMPONENT_MEVW ((shen_name)(SHEN_NAME4('M', 'E', 'V', 'W')))
#define COMPONENT_MODL ((shen_name)(SHEN_NAME4('M', 'O', 'D', 'L')))
#define COMPONENT_IMGM ((shen_name)(SHEN_NAME4('I', 'M', 'G', 'M')))
enum { CharacterFlagVisible = 0x4 };
extern const uint8_t kCharacterMotionMasks[7];

#pragma pack(push, 1)
struct MotionInformationWork {
    uint32_t motionFlags;
    uint32_t rootAngleFlags;
    Vector3 *localTargets[10];
    Vector3 *worldTargets[10];
    int8_t blendMode;
    uint8_t requestedInterpolationMode;
    int8_t interpolationMode;
    int8_t poseEvaluationStage;
    uint8_t reserved0ac;
    uint8_t poseEvaluationSucceeded;
    uint8_t updateMode;
    uint8_t reserved0af;
    uint8_t secondaryBlendSeed;
    uint8_t secondaryBlendCountdown;
    uint8_t secondaryBlendFrames;
    uint8_t secondaryBlendFramesPrevious;
    uint8_t queuedSecondaryBlendFrames;
    uint8_t reserved0b5;
    uint16_t pendingAnimId;
    uint16_t currentAnimId;
    uint16_t requestedAnimId;
    uint16_t previousAnimId;
    uint16_t lookupAnimId;
    uint16_t queuedBlendAnimId;
    uint16_t secondaryAnimId;
    int16_t secondaryNodeId;
    uint16_t secondaryLookupAnimId;
    uint16_t blendFramesRemaining;
    uint16_t blendFramesTotal;
    uint16_t blendFrameCount;
    uint16_t walkBlendAnimId;
    int16_t headLookTimer;
    int16_t cachedClampedLookAngle;
    uint16_t headLookAngleCommand;
    int16_t headLookCurrentYaw;
    int16_t headLookAngleBase;
    int16_t headLookPreviousTimer;
    union {
        int32_t lookAtBlendTimer;
#if defined(SHENMUE_S1_SHC)
        struct {
            int16_t acceleration;
            int16_t decelerationOrigin;
        } headLookBlendState;
#else
        int16_t headLookBlendState[2];
#endif
    } u;
    int16_t lookAtState;
    int16_t lookAtMode;
    int16_t lookAtModeBackup;
    union {
#if defined(SHENMUE_S1_SHC)
        struct {
            int16_t acceleration;
            int16_t decelerationOrigin;
        } headLookHoldState;
#else
        int16_t headLookHoldState[2];
#endif
    } u1;
    uint16_t lookAtFlags;
    int16_t currentTurnAngle;
#if defined(SHENMUE_S1_SHC)
    struct {
        int16_t velocity;
        int16_t acceleration;
        int16_t decelerationOrigin;
    } turnCurveState;
#else
    int16_t turnCurveState[3];
#endif
    int16_t spineTurnCompensationAngle;
    int16_t targetTurnAngle;
    uint16_t deferredPrimaryAnimId;
    uint16_t queuedSecondaryAnimId;
    int16_t queuedSecondaryNodeId;
    int16_t reserved_ae;
    void *nodeMatrixPool;
    void *previousNodes;
    void *activeNodes;
    void *blendTargetNodes;
    void *transitionNodes;
    void *secondaryNodes;
    void *sourceNodes;
    intptr_t activeNodesCookie;
    intptr_t blendTargetNodesCookie;
    intptr_t transitionNodesCookie;
    intptr_t secondaryNodesCookie;
    float playbackRate;
    float previousPlaybackRate;
    float smoothedFrameDelta;
    float frameStart;
    float frameEnd;
    float frameTimer;
    float frameTimerRef;
    float residualFrameTime;
    float previousFrameStart;
    float previousFrameEnd;
    float previousFrameTimer;
    float previousFrameTimerRef;
    float previousPlaybackRate2;
    float previousResidualFrameTime;
    float secondaryPlaybackRate;
    float secondaryFrameStart;
    float secondaryFrameEnd;
    float secondaryResidualFrameTime;
    float secondaryFrameTimer;
    float secondaryFrameTimerRef;
    float scriptStartFrame;
    float scriptEndFrame;
    float forcedFrameTime;
    float blendScratch[4];
    float interpolationAmount;
    float handRotationBlend;
    Vector3 rootPreTranslate;
    Vector3 previousRootPreTranslate;
    Vector3 rootWorldPosition;
    float rootBlendScratch[3];
    Vector3 rootMotionDelta;
    Vector3i entityEuler;
    Vector3i previousEntityEuler;
    int32_t extractedYaw;
    Vector3i nextEntityEuler;
    void *mobjCallback;
    void *mobjCallbackUser;
    void *motionCallback;
    void *motionCallbackUser;
    int32_t basePoseTemplateIndex;
    int32_t previousBasePoseTemplateIndex;
    int32_t activeBasePoseAnimIndex;
    int32_t nextBasePoseAnimIndex;
    Vector3 basePoseAnklePosition[2];
    Vector3 rootOffsetPosition;
    Vector3 previousRootOffsetPosition;
    int32_t soundCommand;
    int32_t trackedNodeIndex;
    MotionNodeConstraintWorkspace *nodeConstraints;
    Matrix4x4 *externalTransform;
    int32_t externalTransformAnchorNodeId;
    void *nodeOffsetPairCursor;
    Vector3i pendingTurnEulerDelta;
    Vector3i activeTurnEulerDelta;
    Vector3i previousTurnEulerDelta;
    Vector3i lastTurnEulerDelta;
    int32_t rightHandRotationAngle;
    int32_t leftHandRotationAngle;
    float queuedSecondaryStartFrame;
    float queuedSecondaryEndFrame;
    uint32_t queuedSecondaryFlags;
    uint32_t motionControlLock;
    int32_t remainingTargetMotionCycles;
    uintptr_t frameContactOverlay;
    int32_t previousFootContactTargetIndex[2];
    float contactTargetRadiusBias;
    float contactIKBlend;
    Vector3 footTargetCurrent[2];
    Vector3 footTargetDamping[2];
    Vector3 cachedAnklePosition[2];
    SHEN_BYTE reserved368[0x18];
    int32_t leftAnkleTargetBlendFrames;
    int32_t rightAnkleTargetBlendFrames;
    uint32_t contactIKEnabled;
    float secondaryBlendFrameScale;
    float baseMotionScale;
    float motionScaleBlendStart;
    int32_t motionScaleFrames;
    float currentMotionScale;
    float targetMotionScale;
    Matrix4x4 rootTransformCache;
    float rootTransformBlend;
    Vector3 appliedPositionOffset;
    uint32_t spineYaw;
    Vector3 targetPositions[10];
    SHEN_BYTE reserved470[8];
};

struct MotionManagerChannel {
    int32_t mode;
    int32_t value;
};

#define MMW_U u.
struct MotionManagerWork {
    uint32_t flags;
    union {
        SHEN_BYTE cue20Values[0x10];
        MotionManagerChannel channels[2];
    } u;
    MotionInformationWork motion;
    Character *transformSourceCharacter;
    uint32_t transformNodeId;
    Vector3 transformTranslationOffset;
    Vector3i transformEulerOffset;
    Matrix4x4 transformMatrixCache;
};

#pragma pack(pop)

#pragma pack(push, 4)

struct CharacterComponentHeapBlock {
    CharacterComponentHeapBlock *next;
    uint32_t usedSize;
};

struct Character {
    CharacterEntity entity;
    uint32_t eventGroup;
    void *collisionQuery;
    Vector3 rootMotionDelta;
    Vector3 scale;
    void *model;
    void *shadowModel;
    float renderOpacity;
    float viewDistance;
    Vector3 viewPosition;
    CharacterFlags flags;
    Vector3 shadowPosition;
    Vector3 shadowScale;
    uint32_t shadowYaw;
    int32_t shadowMode;
    float shadowHeight;
    uint32_t skipRootMotionDelta;
    int8_t motionFlags;
    uint8_t reserved_99;
    uint16_t allocatedSize;
    float clipAngle;
    int32_t groupId;
    CharacterComponentHeapBlock *componentAllocationBlocks;
    CharacterComponentNode *componentList;
    CharacterComponentNode *componentTree;
    void *unknownAllocationBlocks;
    int16_t propertyRoot;
    int16_t firstFreeProperty;
    void (*figurePoseCallback)(Character *);
    void (*processShadowCallback)(Character *);
    void (*drawCallback)(void *, float);
    void (*alphaDrawCallback)(void *, float);
    uint32_t lightMask;
    float lightRadius;
    CharacterShadowState shadowState;
};
#endif

struct CharacterIterator {
    uint32_t flags;
    int32_t bucketIndex;
    CharacterBucketNode *node;
    Character *current;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct CharacterIdLookupNode {
    CharacterIdLookupNode *left;
    CharacterIdLookupNode *right;
    uint32_t id;
    CharacterIdLookupNode *bucketNext;
    Character *character;
};

Character *CHAR_EnqueueCharacterTask(int16_t queue, Task **task);
Character *CHAR_AddMapCharacter(int32_t priority);
void CHAR_TaskCallback(TaskData *data);
void CHAR_ApplyAccumulatedDisplacement(Character *character);
int32_t CHAR_IsAlternateDebugLayout();
void CHAR_DrawDefaultFigure(Character *character);
void CHAR_DrawDefaultShadow(Character *character);
void CHAR_DrawComponentCallbacks(Character *character);
void CHAR_DrawFigure(Character *character);
void CHAR_DrawShadow(Character *character);
void CLOK_Allocate(Character *character, int16_t minuteOffset);
void CLOK_Callback(Character *character, void *payload);
void CLOK_NormalizeTime(int16_t *hours, int16_t *minutes);
void CalculateMatrixRotationFromParamsHelper(Character *target, Character *source, int32_t nodeId);
void SetCharacterRenderOpacity(Character *character, float opacity);
void CHAR_SetDisplacementHandled(Character *character, int32_t handled);
void ApplyEulerAnglesToNode(CharacterNodePrefix *node, const Vector3i *rotation);
#if SHENMUE_DC_HOST
void CalculateAttachmentRelativeTransform(const Matrix4x4 *source, Vector3 *position, Vector3i *rotation);
#endif
void CHAR_SetWorldRotation(Character *character, const Vector3i *rotation);
void CHAR_UpdateAttachedModelPose(Character *character);
Character *FIXO_GetOwner(Character *character);
extern int32_t g_attachedModelForcedVisible;
extern Matrix4x4 g_transformComposeScratch;
void MT5_DrawOpaque(void *model, float opacity);
void MT5_DrawTransparent(void *model, float opacity);
void CHID_Init(Task *task, uint32_t id, Character *character);
Task *CHAR_GetOwnerTask(Character *character);
void CHAR_RequestRetirement(Character *character, int32_t immediate);
void CHAR_SetShadowEnabled(Character *character, int32_t enabled);
void CHAR_SetDefaultShadow(Character *character);
void CHAR_SetMirrored(Character *character, int32_t mirrored);
int32_t CHAR_GetGroup(Character *character);
void CHAR_SetGroup(Character *character, uint32_t group);
void CHAR_SetClipAngle(Character *character, float angle);
float CHAR_GetClipAngle(Character *character);

int32_t CHAR_IsShadowVisible(Character *character);
void CHAR_SetShadowVisible(Character *character, int32_t visible);
int32_t CHAR_UpdateVisibility(Character *character, int32_t parameter);
int32_t CHAR_SetComponentActive(Character *character, shen_name component, int32_t active);
CharacterPoseCallback CHAR_SetFigurePoseCallback(Character *character, CharacterPoseCallback callback);
CharacterPoseCallback CHAR_SetShadowCallback(Character *character, CharacterPoseCallback callback);
CharacterDrawCallback CHAR_SetDrawCallback(Character *character, CharacterDrawCallback callback);
CharacterDrawCallback CHAR_SetAlphaDrawCallback(Character *character, CharacterDrawCallback callback);
void CPAM_Allocate(Character *character);
void CPAM_Callback(Character *character, void *data);
void CASD_Allocate(Character *character);
void CAST_Allocate(Character *character);

void *AllocateHeapMemoryMODL(Character *character, uint32_t componentId, int32_t payloadSize, CharacterComponentCallback updateCallback);
void SetHeapMemoryFreeCallback(Character *character, uint32_t componentId, CharacterComponentCallback destroyCallback);
void SetHeapMemoryDrawCallback(Character *character, uint32_t componentId, CharacterComponentCallback drawCallback);
void *GetHeapMemoryForMODL(Character *character, uint32_t componentId);
int32_t CHAR_IsComponentActive(Character *character, uint32_t componentId);
int32_t CHAR_SetClipComponent(Character *character, const void *clip);
uint32_t CHAR_GetLightMask(Character *character);
void CHAR_SetLightMask(Character *character, uint32_t mask);
float CHAR_GetLightRadius(Character *character);
void CHAR_SetLightRadius(Character *character, float radius);
int32_t CHAR_IsInvalid(Character *character);
Character *CHAR_FromTransformNode(CharacterNodePrefix *node);
int32_t CHAR_IsActive(Character *character);
int32_t CHAR_IsVisible(Character *character);
void CHAR_SetWithinVisibleDistance(Character *character, int32_t enabled);
void CHAR_SetForcedVisibilityCheck(Character *character, int32_t enabled);
int32_t cewpGetFlag(Character *character);
void MOTM_SetPoseEvaluationStage(Character *character, int32_t stage);
int32_t MOTM_GetPoseEvaluationStage(Character *character);
uint32_t MOTM_GetCacheParticipation(Character *character);
int32_t CPAM_SetEnabled(Character *character, int32_t enabled);
int32_t CHAR_BeginIterator(CharacterIterator *iterator, uint32_t flags);
int32_t CHAR_NextIterator(CharacterIterator *iterator);
int32_t SetCharacterVisibility(Character *character, int32_t visible);
int32_t ForEachCewpEntityApplyCallback(int32_t parameter, int32_t (*callback)(Character *, int32_t), uint32_t flags);
void ccowEnableCharaFlags(Character *character, uint32_t flags);
void ccowDisableCharaFlags(Character *character, uint32_t flags);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#pragma pack(pop)

#pragma pack(push, 1)
#define MNR_U_U u.u.
struct MotionNodeRuntime {
    int8_t nodeId;
    int8_t templateParentOrMode;
    uint8_t flipFlags;
    int8_t flags;
    int8_t childCount;
    int8_t channelSet;
    int8_t nodeKind;
    uint8_t keyframeSlot;
    union {
        uint8_t bindPositionPacked[2];
        struct {
            uint8_t pairedKeyframeSlot;
            uint8_t bindFlags;
        } u;
    } u;
    Vector3s bindEuler;
    Vector3 effectorPosition;
    MotnKeyframeChannel *translationKeys;
    MotnKeyframeChannel *rotationKeys;
    const Vector3 *bindPosition;
    const Vector3i *bindEulerSource;
    MotionNodeRuntime *children[3];
    MotionNodeRuntime *pairedSourceNode;
    float interpolationAmount;
    float timeScale;
    Matrix4x4 *transform;
};
#pragma pack(pop)

struct LookPointWork {
    Vector3 target;
    uint16_t savedCommand;
    uint16_t currentCommand;
    uint32_t active;
    uint32_t moveRequestLook;
};

typedef void (*CharacterComponentCallback)(Character *, void *);
typedef void (*CharacterPoseCallback)(Character *);
typedef void (*CharacterDrawCallback)(void *, float);
CharacterPoseCallback CHAR_SetFigurePoseCallback(Character *character, CharacterPoseCallback callback);
CharacterPoseCallback CHAR_SetShadowCallback(Character *character, CharacterPoseCallback callback);
const Matrix4x4 *GetTransformForFACE_ForSpecificChara(Character *character, int32_t boneId);
MotionNodeRuntime *MOTN_FindNode(int32_t nodeId, MotionNodeRuntime *nodes);
MotionNodeRuntime *MOTN_FindBranchNode(int32_t nodeId, MotionNodeRuntime *node);
#if defined(SHENMUE_S1_SHC)
void MOTN_SetNodeInterpolation(MotionNodeRuntime *nodes, float amount);
#else
void MOTN_SetNodeInterpolation(float amount, MotionNodeRuntime *nodes);
#endif
const Matrix4x4 *MOTN_GetNodeTransform(int32_t nodeId, MotionNodeRuntime *nodes);
int32_t MOTN_GetNodePosition(int32_t nodeId, MotionNodeRuntime *nodes, Vector3 *position);
int32_t MOTN_GetNodeCachedPosition(int32_t nodeId, MotionNodeRuntime *nodes, Vector3 *position);
int32_t MOTI_GetNodeYaw(int32_t nodeId, MotionInformationWork *motion);
int32_t MOTN_SetNodeCachedPosition(int32_t nodeId, MotionNodeRuntime *nodes, const Vector3 *position);
void mtwkGetCharaBonePosition(Character *character, int32_t nodeId, Vector3 *position);
void MOTM_GetParentNodePosition(Character *character, int32_t nodeId, Vector3 *position);
void MOTM_GetWorldNodePosition(Character *character, int32_t nodeId, Vector3 *position);
void MOTM_GetParentEffectorPosition(Character *character, int32_t nodeId, Vector3 *position);
void MOTM_GetLocalEffectorPosition(Character *character, int32_t nodeId, Vector3 *position);
void MOTM_GetWorldEffectorPosition(Character *character, int32_t nodeId, Vector3 *position);
CharacterDrawCallback CHAR_SetDrawCallback(Character *character, CharacterDrawCallback callback);
CharacterDrawCallback CHAR_SetAlphaDrawCallback(Character *character, CharacterDrawCallback callback);
void *AllocateHeapMemoryMODL(Character *character, uint32_t componentId, int32_t payloadSize, void (*updateCallback)(Character *, void *));
void *GetHeapMemoryForMODL(Character *character, uint32_t componentId);
void ccowSetGroundYOffset(Character *character, float offset);
int32_t CHAR_IsComponentActive(Character *character, uint32_t componentId);
int32_t CHAR_SetComponentActive(Character *character, uint32_t componentId, int32_t active);
void CHAR_RequestRetirement(Character *character, int32_t immediate);
int32_t CHAR_BeginIterator(CharacterIterator *iterator, uint32_t flags);
int32_t CHAR_NextIterator(CharacterIterator *iterator);
int32_t ForEachCewpEntityApplyCallback(int32_t parameter, int32_t (*callback)(Character *, int32_t), uint32_t flags);
void CPAM_Allocate(Character *character);
float CHAR_GetLocalY(Character *character);
void CHAR_SetGroup(Character *character, uint32_t group);
void CHAR_SetEventGroup(Character *character, uint32_t group);
float F16ToF32(int16_t value);

void HLTaskFunc_CharacterHandler_Callback(TaskData *taskData);
void CHAR_ApplyAccumulatedDisplacement(Character *character);
Character *HLTaskFunc_CharacterHandler_Enqueue(uint16_t taskIndex, Task **taskOut);
void CHAR_DrawComponentCallbacks(Character *character);
void CHAR_DrawFigure(Character *character);
void CHAR_DrawShadow(Character *character);
void CharacterHandler_FigurePose(Character *character);
void CharacterHandler_ProcessShadow(Character *character);
void CharacterHandler_DrawSubmitAndScale(void *model, float opacity);
void CharacterHandler_AlphaDraw(void *model, float opacity);
CharacterShadowState *GetCharacterShadowState(Character *character);
void CHAR_SetRenderOpacity(Character *character, float opacity);
float CHAR_GetOpacity(Character *character);
void CHAR_SetShadowEnabled(Character *character, int32_t enabled);
void CHAR_SetShadowVisible(Character *character, int32_t visible);
int32_t CHAR_IsShadowVisible(Character *character);
void CHAR_SetMirrored(Character *character, int32_t mirrored);
void CASD_Allocate(Character *character);
void CAST_Allocate(Character *character);
void KEYR_Allocate(Character *character);
void CLOK_Allocate(Character *character, int16_t minuteOffset);
void CLOK_Callback(Character *character, void *payload);
void CLOK_NormalizeTime(int16_t *hours, int16_t *minutes);
void CHAR_SetDefaultShadow(Character *character);
CharacterNode *CHAR_GetTransformNode(Character *character);
void *CHAR_GetModelCycleData(Character *character);
int32_t CHAR_GetGroup(Character *character);
void TransformCharacterHierarchyZYX(const CharacterNode *node);
void WorldToEntityLocalPoint(const CharacterNode *node, Vector3 *point);
void LocalToEntityWorldPoint(const CharacterNode *node, Vector3 *point);
void CHAR_LocalToWorldPoint(Character *character, const Vector3 *local, Vector3 *world);
void CHAR_WorldToLocalPoint(Character *character, const Vector3 *world, Vector3 *local);
void RotateCharacterHierarchyXYZ(const CharacterNode *node);
void WorldToEntityLocalVector(const CharacterNode *node, Vector3 *vector);
void GetPositionForEntity_Vector3(const CharacterNode *node, Vector3 *position);
void SetPositionForEntity(CharacterNode *node, const Vector3 *position);
void CHAR_RotateHierarchyXYZ(int32_t x, int32_t y, int32_t z);

const SHEN_BYTE *MOTN_GetMarkerData(uint16_t animationId);
const SHEN_BYTE *MOTN_FindAnimationExtraRecord(uint16_t animationId, int32_t tag);
int32_t MOTN_GetAnimationProperties(uint16_t animationId, uint8_t *properties);
int32_t MOTN_GetFrameCountFromAnimId(uint16_t animationId);
int32_t motnGetRootMotionEndMarker(uint16_t animationId);

MotionInformationWork *MOTN_getMOTM(Character *character);
int32_t getMOTNType(int32_t nodeId);
int32_t MOTM_SetWorldTarget(Character *character, int32_t nodeId, const Vector3 *position);
int32_t MOTM_SetLocalTarget(Character *character, int32_t nodeId, const Vector3 *position);
int32_t MOTM_SetParentTarget(Character *character, int32_t nodeId, const Vector3 *position);
int32_t MOTM_GetLocalYaw(Character *character);
int32_t MT5_TestPrimaryClipSphere(const Vector3 *position, float radius);
#endif

bool ccowHasAnyCharaFlags(Character *character, uint32_t flags);
void ccowSetLevel(Character *character, int32_t level);
int32_t ccowGetLevel(Character *character);
void ccowSetDistanceInteractLimits(Character *character, float distanceLimit, float interactionHeight, int32_t maxAngle);
void ccowClearInteractionFlags(Character *character, uint32_t flags);
uint32_t ccowGetInteractionFlags(Character *character);

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
int32_t MOTM_HasComponent(Character *character);
int32_t CHAR_HasMotionFlags(Character *character, int32_t index);
void CHAR_SetMotionFlags(Character *character, int32_t index, int32_t enabled);
void CHAR_DestroyAndFreeComponents(Character *character);
void CHAR_GetLocalPosition(Character *character, Vector3 *position);
void CHAR_GetAccumulatedDisplacement(Character *character, Vector3 *displacement);
void CHAR_SetAccumulatedDisplacement(Character *character, const Vector3 *displacement);
float CHAR_GetLocalY(Character *character);
void CHAR_SetLocalHeight(Character *character, float height);
int32_t CHAR_GetLayer(Character *character);
float CHAR_QueryFloorHeightAtPoint(Character *character, Vector3 *position);
void CHAR_SetAttachedControlFlags(Character *character, uint8_t flags, int32_t enable);
void CHAR_ResetAttachedSimulation(Character *character);
void CHAR_GetPosition(Character *character, Vector3 *position);
void mtwkGetCharaBonePosition(Character *character, int32_t nodeId, Vector3 *position);
void MOTM_GetParentNodePosition(Character *character, int32_t nodeId, Vector3 *position);
void MOTM_GetWorldNodePosition(Character *character, int32_t nodeId, Vector3 *position);
void MOTM_GetParentEffectorPosition(Character *character, int32_t nodeId, Vector3 *position);
void MOTM_GetLocalEffectorPosition(Character *character, int32_t nodeId, Vector3 *position);
void MOTM_GetWorldEffectorPosition(Character *character, int32_t nodeId, Vector3 *position);
void CHAR_WorldToLocalPoint(Character *character, const Vector3 *world, Vector3 *local);
void CHAR_LocalToWorldPoint(Character *character, const Vector3 *local, Vector3 *world);
void CHAR_SetLocalPosition(Character *character, const Vector3 *position);
void CHAR_SetWorldPosition(Character *character, const Vector3 *position);
void CHAR_SetScale(Character *character, const Vector3 *scale);
int32_t CHAR_GetLocalYaw(Character *character);
int32_t charaGetWorldYaw(Character *character);
void CHAR_SetLocalYaw(Character *character, int32_t yaw);
void CHAR_SetWorldYaw(Character *character, int32_t yaw);
void CHAR_GetLocalRotation(Character *character, Vector3i *rotation);
void CHAR_GetWorldRotation(Character *character, Vector3i *rotation);
void GetEulerAnglesForEntity(const CharacterNodePrefix *node, Vector3i *rotation);
void Matrix4x4_ExtractEulerAngles(const Matrix4x4 *matrix, Vector3i *rotation);
void CHAR_SetLocalRotation(Character *character, const Vector3i *rotation);
int32_t MOTM_IsActive(Character *character);
void MOTM_SetActive(Character *character, int32_t active);
int32_t MOTM_GetWorldYaw(Character *character);
int32_t MOTM_GetLocalYaw(Character *character);
FaceClipControllerState *CLIP_GetWork(Character *character);
CharacterNodePrefix *CHAR_GetTransformNode(Character *character);
uint32_t cpctGetAccumYaw(Character *character);
MotionInformationPrefix *MOTN_getMOTM(Character *character);
int32_t getMOTNType(int32_t nodeId);
int32_t MOTM_SetLocalTarget(Character *character, int32_t nodeId, const Vector3 *position);
int32_t MOTM_SetWorldTarget(Character *character, int32_t nodeId, const Vector3 *position);
int32_t MOTM_SetParentTarget(Character *character, int32_t nodeId, const Vector3 *position);

struct LookPointWork {
    Vector3 target;
    uint16_t savedCommand;
    uint16_t currentCommand;
    uint32_t active;
};

enum { kCameraHeadLookRequest = 182 };
enum { kCameraHeadLookCommand = 0x8066 };
int32_t LKPT_HasActiveTarget(Character *character);
void LKPT_Callback(Character *character, void *payload);
void SetCharaLookAtPosition(Character *character, int32_t angle, const Vector3 *target, int32_t mode);
void SetLookPointDetails(Character *character, int32_t angle, const Vector3 *target, int32_t mode);
const Matrix4x4 *GetTransformForFACE_ForSpecificChara(Character *character, int32_t boneId);
Character *CHID_Find(Task *scenarioTask, uint32_t id);
uint32_t SCEN_PromoteCharacterIndexNode(Task *scenarioTask, Character *character);
void SCEN_UnlinkCharacterIndexNode(Task *scenarioTask, Character *character);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
void MOTI_NormalizeHeadLookCommand(MotionInformationWork *motion);
void MOTI_ResetHeadLookTransition(MotionInformationWork *motion);
void MOTI_SetHeadLookMode(MotionInformationWork *motion, int32_t mode);
void LKPT_Callback(Character *character, void *payload);
void SetCharaLookAtPosition(Character *character, int32_t angle, const Vector3 *target, int32_t mode);
void SetLookPointDetails(Character *character, int32_t angle, const Vector3 *target, int32_t mode);
float MOTI_GetInterpolationAmount(MotionInformationWork *motion);
void MOTI_SetInterpolationAmount(MotionInformationWork *motion, float amount);
int32_t MOTI_GetAnimationProperties(MotionInformationWork *motion, uint8_t *properties);
int32_t MOTI_GetExtractedYaw(MotionInformationWork *motion);
void MOTI_GetCurrentRootPosition(MotionInformationWork *motion, Vector3 *position);
void MOTI_SetRootReferencePosition(MotionInformationWork *motion, const Vector3 *position);
void MOTI_SetRootRotation(MotionInformationWork *motion, const Vector3i *rotation);
int32_t MOTI_GetCurrentAnimationId(MotionInformationWork *motion);
void MOTI_SetPendingAnimation(MotionInformationWork *motion, int32_t animation);
void MOTI_SetFlags(MotionInformationWork *motion, uint32_t flags);
void MOTI_ClearFlags(MotionInformationWork *motion, uint32_t flags);
uint32_t MOTI_IsAnimationComplete(MotionInformationWork *motion);
void MOTN_FootPlantingCallback(MotionInformationWork *motion);
int32_t MOTM_HasComponent(Character *character);
uint32_t MOTM_IsBudgeted(Character *character);
void MOTM_SetBudgeted(Character *character, int32_t enabled);
void MOTI_GetRootDisplacement(MotionInformationWork *motion, Vector3 *displacement);
int32_t MOTI_EstimateLookPointFrames(MotionInformationWork *motion);
uint32_t MOTI_SelectLookPointAnimation(MotionInformationWork *motion, const Vector3 *target, int32_t upperBody);
void MOTI_StopLookPointMotion(MotionInformationWork *motion);
float MOTI_GetCameraPresetMetric(MotionInformationWork *motion);
float MOTI_GetTransitionFrame(MotionInformationWork *motion);
bool MOTI_RefreshInterpolationState(MotionInformationWork *motion);
void MOTI_SetRootTransformBlendBits(MotionInformationWork *motion, uint32_t value);
uint32_t MOTN_GetAnimationFlag(uint16_t animationId);
void CHAR_GetPosition(Character *character, Vector3 *position);
void CHAR_GetLocalPosition(Character *character, Vector3 *position);
void CHAR_SetLocalPosition(Character *character, const Vector3 *position);
void CHAR_SetWorldPosition(Character *character, const Vector3 *position);
void CHAR_SetLocalHeight(Character *character, float height);
int32_t CHAR_GetLocalYaw(Character *character);
void CHAR_SetLocalYaw(Character *character, int32_t yaw);
int32_t MOTM_GetWorldYaw(Character *character);
int32_t charaGetWorldYaw(Character *character);
void CHAR_SetWorldYaw(Character *character, int32_t yaw);
void CHAR_GetLocalRotation(Character *character, Vector3i *rotation);
void CHAR_SetLocalRotation(Character *character, const Vector3i *rotation);
void CHAR_GetWorldRotation(Character *character, Vector3i *rotation);
void WorldToMatrixLocalPoint(const Matrix4x4 *matrix, Vector3 *point);
void GetEulerAnglesForEntity_Vector3i(const CharacterNode *node, Vector3i *rotation);
void Matrix4x4_ExtractEulerAngles(const Matrix4x4 *matrix, Vector3i *rotation);
extern Matrix4x4 g_characterTransformScratch;
void ApplyEulerAnglesToNode(CharacterNode *node, const Vector3i *rotation);
void CHAR_SetWorldRotation(Character *character, const Vector3i *rotation);
void MOTM_SetActive(Character *character, int32_t active);
int32_t MOTM_IsActive(Character *character);
int32_t MOTM_GetChannelState(Character *character, int32_t index, int32_t *value);
int32_t charaHasMoveRequest(Character *character);
int32_t charaHasMotionSequence(Character *character);
int32_t MOTN_TryPlaySecondaryMotion(MotionInformationWork *motion, uint16_t animation, int16_t node, float frame, int32_t flags);
void MOTN_ReadRootPositionAtFrame_Vector3Ptr(uint16_t animation, int32_t basePose, float frame, Vector3 *position);
void MOTN_ReadRootPositionAtStart(uint16_t animation, int32_t basePose, Vector3 *position);
void CHAR_AddAccumulatedDisplacement(Character *character, const Vector3 *displacement);
void CHAR_GetAccumulatedDisplacement(Character *character, Vector3 *displacement);
void CHAR_SetAccumulatedDisplacement(Character *character, const Vector3 *displacement);
void CHAR_SetWorldDisplacement(Character *character, const Vector3 *displacement);
void CHAR_SetMotionFlags(Character *character, int32_t index, int32_t enabled);
int32_t CHAR_HasMotionFlags(Character *character, int32_t index);
int32_t cewpGetFlag(Character *character);
int32_t CPAM_SetEnabled(Character *character, int32_t enabled);
int32_t CHAR_IsActive(Character *character);
int32_t CHAR_GetLayer(Character *character);
void CHAR_SetScale(Character *character, const Vector3 *scale);
void CHAR_GetScale(Character *character, Vector3 *scale);
void CHAR_SetShadowPosition(Character *character, const Vector3 *position);
void CHAR_SetShadowScale(Character *character, const Vector3 *scale);
void CHAR_SetShadowYaw(Character *character, int32_t yaw);
void CHAR_SetShadowMode(Character *character, int32_t mode);
void CHAR_SetShadowHeight(Character *character, float height);
void CHAR_SetStoredShadowHeightEnabled(Character *character, int32_t enabled);
int32_t CHAR_GetShadowMode(Character *character);
void CHAR_GetShadowPosition(Character *character, Vector3 *position);
void CHAR_GetShadowScale(Character *character, Vector3 *scale);
int32_t CHAR_GetShadowYaw(Character *character);
float CHAR_GetShadowHeight(Character *character);
int32_t CHAR_IsStoredShadowHeightEnabled(Character *character);
void CHAR_SetDisplacementHandled(Character *character, int32_t handled);
void CHAR_DestroyAndFreeComponents(Character *character);
int32_t CHAR_SetVisibilityEnabled(Character *character, int32_t enabled);
int32_t CCOW_HasComponent(Character *character);
void ccowEnableCharaFlags(Character *character, uint32_t flags);
void ccowDisableCharaFlags(Character *character, uint32_t flags);
void SetHeapMemoryFreeCallback(Character *character, uint32_t component, void (*callback)(Character *, void *));
void SetHeapMemoryDrawCallback(Character *character, uint32_t component, void (*callback)(Character *, void *));
void MOTI_SetPlaybackRate(MotionInformationWork *motion, float rate);
Character *CHID_Find(Task *task, uint32_t id);
void FIGP_SetMode(Character *character, uint8_t mode);
void CLMD_Setup(Character *character, uint8_t mode);
void CalculateMatrixRotationFromParamsHelper(Character *target, Character *source, int32_t mode);
bool fixoSetAttachmentOffsetFromNode(Character *character, int32_t kind);
enum SHEN_ENUM_CLASS StepParameter SHEN_ENUM_BASE(uint8_t) { Enabled = 0, Mode = 1 };
void STEP_SetParameter(Character *character, StepParameter parameter, uint8_t value);
void CHAR_SetClipAngle(Character *character, float angle);
float CHAR_GetClipAngle(Character *character);
void MOTN_RequestSecondaryMotionStop(MotionInformationWork *motion);
int32_t MOTN_GetSignedCurrentAnimationId(MotionInformationWork *motion);
void charaSubmitMoveRequest(Character *character, const Vector3 *position, int32_t yaw, int32_t flags, const uint32_t *motionIds, float radius, uint32_t mode);
int32_t CHAR_SetClipComponent(Character *character, const void *clip);
int32_t MOTM_GetPoseEvaluationStage(Character *character);
void MOTM_SetPoseEvaluationStage(Character *character, int32_t stage);
Character *CHAR_AddMapCharacter(int32_t priority);
Task *CHAR_GetOwnerTask(Character *character);
void CHAR_RetireGroup(uint32_t group, int32_t state);
int32_t CCOW_SetProximityState(Character *character, uint32_t flags, uint32_t object, float distance);
float CCOW_ProcessGlobalGroundDropLimit(int32_t mode, float limit);
float CCOW_ProcessGroundDropLimit(Character *character, int32_t mode, float limit);
int32_t CHAR_IsInvalid(Character *character);
Character *CHAR_FromTransformNode(CharacterNode *node);
void CHID_Init(Task *task, uint32_t name, Character *character);
void MOTM_ClearMovementRequests(Character *character);
void MOTI_ResetKeepingPrimaryBuffers(MotionInformationWork *motion);
void UNFO_Init(MotionInformationWork *motion);
void MOTI_InitAndAllocPrimaryBuffers(MotionInformationWork *motion);
void MOTI_InitializeIdleLook(MotionInformationWork *motion);
void MOTI_InitializeFlagged(MotionInformationWork *motion);
void MOTI_InitializeCommon(MotionInformationWork *motion);
void MOTI_Cleanup(MotionInformationWork *motion);
void MOTI_Free(MotionInformationWork *motion);
void MOTI_Release(MotionInformationWork *motion);
void MOTI_TransferPrimaryNodes(MotionInformationWork *source, MotionInformationWork *destination);
void AllocateMotionNodes_void_intptr_t_void(void **nodes, intptr_t *cookie, void **matrices);
void MOTN_FreeNodesAndMatrixPool(void **nodes, intptr_t *cookie, void **matrices);

extern int32_t g_motnNodeBytesInUse;

void LAMP_SetEnabled(Character *character, int32_t enabled);
void LAMP_SetIntensity(Character *character, int32_t intensity);
int32_t CHAR_IsVisible(Character *character);
void CHAR_SetWithinVisibleDistance(Character *character, int32_t enabled);
void CHAR_SetForcedVisibilityCheck(Character *character, int32_t enabled);
void MOTM_Reinitialize(Character *character);
void CLMD_Flag(Character *character);
void CLMD_RestoreVertexBindings(Character *character);
void OSAG_Allocate(Character *character);
void FIGP_SetCacheDimensions(Character *character, uint8_t first, uint8_t second);
uint32_t CHAR_GetLightMask(Character *character);
void CHAR_SetLightMask(Character *character, uint32_t mask);
float CHAR_GetLightRadius(Character *character);
void CHAR_SetLightRadius(Character *character, float radius);
extern int32_t g_characterDrawMode;
extern int32_t g_drawMode;
extern int32_t g_characterDrawSelector;
void CHAR_SetDrawSelector(int32_t selector);
int32_t SetCharacterDrawMode(uint32_t mode, int32_t value);
void CHAR_SetAttachedControlFlags(Character *character, uint8_t flags, int32_t enable);
void CHAR_ResetAttachedSimulation(Character *character);
#endif

#endif
