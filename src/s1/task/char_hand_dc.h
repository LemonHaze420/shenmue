#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CHAR_HAND_HPP)
#define SHENMUE_S1_TASK_CHAR_HAND_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
struct HandPoseRecord {
    int32_t values[10];
};
struct HandPoseBlendState {
    Mt5Object *node;
    int32_t hand;
    int32_t poseIndex;
    int32_t framesRemaining;
    HandPoseRecord current;
    HandPoseRecord target;
    int32_t step[10];
};
typedef void (*HandCommandStateCallback)(Character *, HandCommandState *, HandPoseBlendState *);
struct HandCommandState {
    uint32_t mode;
    int32_t command;
    int32_t framesRemaining;
    const int32_t *cursor;
    const int32_t *loopStart;
    const int32_t *loopEnd;
    int32_t loopCount;
    HandCommandStateCallback callback;
    int32_t lastPose;
};
struct HandPoseWork {
    HandPoseBlendState right;
    HandPoseBlendState left;
    HandCommandState rightCommand;
    HandCommandState leftCommand;
};












#define COMPONENT_MHND ((shen_name)(SHEN_NAME4('M', 'H', 'N', 'D')))
extern const int32_t kIdleHandProgram[9];
extern const HandPoseRecord kMhndHandPoses[15][2];
void mhndApplyRightHandPose(Mt5Object *hand, const HandPoseRecord *pose);
void mhndCaptureRightHandPose(Mt5Object *hand, HandPoseRecord *pose);
void mhndApplyLeftHandPose(Mt5Object *hand, const HandPoseRecord *pose);
void mhndCaptureLeftHandPose(Mt5Object *hand, HandPoseRecord *pose);
void mhndAllocate(HandPoseWork *work);
void mhndInitHandPoseBlendState(
    HandPoseBlendState *state, Mt5Object *node, const HandPoseRecord *current, const HandPoseRecord *target, int32_t hand, int32_t poseIndex, int32_t frames);
void mhndBeginHandPoseBlend(HandPoseWork *work, Mt5Object *model, int32_t hand, int32_t poseIndex, int32_t frames);
void mhndBeginHandTargetBlend(HandPoseWork *work, Mt5Object *model, int32_t hand, const HandPoseRecord *target, int32_t frames);
void mhndAdvanceHandPoseBlend(HandPoseBlendState *state, int32_t hand);
void ProcessHandCommands(Character *character, HandCommandState *command, HandPoseBlendState *blend);
void MHND_Disable(Character *character);
void MHND_Callback(Character *character, void *payload);
void mhndApplyCharaHandTarget(Character *character, int32_t hand, const HandPoseRecord *target, int32_t frames);
void MHND_SetHandProgram(Character *character, int32_t hand, const int32_t *program);
void AutomaticHandCommand(Character *character, HandCommandState *command, HandPoseBlendState *blend);
void MHND_Initialize(Character *character);
void mhndApplyCharaHandPose(Character *character, int32_t hand, int32_t poseIndex, int32_t frameCount);
void mhndStartIdleHandProgram(Character *character);
int32_t mhndGetPoseStatus(Character *character, int32_t hand);

extern const int16_t kHandPoseJointIndices[19];
extern const int16_t kHandPositionJointIndices[19];
void HND_GetJointPosition(HandModelWork *hand, int32_t joint, Vector3 *position);
void HND_SetJointAngles(HandModelWork *hand, const Vector3i *angles, int16_t blendFrames);
#if SHENMUE_IS_S1
void HND_SetJointAnglesDegrees(HandModelWork *hand, SHEN_CONST int8_t *angles, float blendFrames);
#endif
struct HandFingerNode {
    int8_t jointIndex;
    int8_t childCount;
};
struct HandBindTransform {
    float length;
    Vector3 value;
    Matrix4x4 matrix;
};
struct HandAngleKey {
    int32_t frame;
    float inTangent;
    float outTangent;
    float angleDegrees;
};
struct HandAngleKeyDescriptor {
    int32_t count;
    const HandAngleKey *keys;
};
struct HandFingerCurveSet {
    HandAngleKeyDescriptor axes[3];
};
struct HandMotionModelHeader {
    const HandFingerNode *hierarchy;
    const HandBindTransform *bindTransforms;
    const int8_t *influenceCounts;
    const int8_t *influenceIndices;
    const float *influenceWeights;
    SHEN_CONST BuiltInModelVertex *originalVertices;
};
struct HandAnimationState {
    HandMotionModelHeader *motionDescriptor;
    uint32_t sequenceDuration;
    const HandFingerCurveSet *animationCurves;
    int16_t jointCount;
    int16_t vertexCount;
    BuiltInModelVertex *sourceVertices;
    BuiltInModelVertex *deformedVertices;
    int8_t side;
    uint8_t animationFlags;
    int16_t blendFrames;
    Vector3i targetAngleDeltas[71];
    Vector3i angleDeltas[71];
    Vector3 jointPositions[71];
};
struct HandProbePoint {
    Vector3 position;
    float radius;
};
struct HandFingerProbe {
    HandProbePoint start;
    HandProbePoint end;
};
struct HandMotionSequence {
    SHEN_BYTE retained00[0x20];
    uint32_t duration;
    uint32_t jointCount;
};

struct HandModelWork {
    char filename[16];
    Mt5Object *primaryRoot;
    void *primaryPack;
    void *primaryModelData;
    Mt5Object *secondaryRoot;
    void *secondaryPack;
    void *secondaryModelData;
    void (*previousPoseCallback)(Character *);
    HandMotionSequence *activeMotionRecord;
    HandAnimationState animation;
    Matrix4x4 *extraMatrixPool;
    Character *gripTarget;
    int8_t fingerBlendLimits[16];
    float frame;
    float frameStep;
    int8_t renderMode;
    uint8_t playbackMode;
    int16_t frameIndex;
    int16_t previousFrameIndex;
    int16_t startFrame;
    int16_t endFrame;
    int8_t control;
    uint8_t alternateModelEnabled;
#if SHENMUE_IS_S1
    int32_t motionCacheIndex;
#endif
};























#define RESOURCE_HAND ((shen_name)(SHEN_NAME4('H', 'A', 'N', 'D')))
struct HandMotionEntry {
    char name[4];
    void *motion;
#if SHENMUE_IS_S1
    uint16_t borrowed;
    int16_t references;
#endif
};
struct HandMotionAllocation {
    void *data;
    int16_t firstSequence;
    int16_t lastSequence;
    HandMotionAllocation *next;
    HandMotionAllocation *previous;
#if SHENMUE_IS_S1
    void *borrowedPack;
#endif
};


#if SHENMUE_IS_S1
extern HandMotionEntry g_handMotionTable[65];
#define HAND_MOTION_NODES ((shen_name)(SHEN_NAME4('H', 'N', 'D', 'P')))
#define HAND_COLLISION_VERTICES ((shen_name)(SHEN_NAME4('H', 'N', 'D', 'C')))
#define HAND_MOTION_DATA ((shen_name)(SHEN_NAME4('H', 'N', 'D', 'M')))
#else
extern HandMotionEntry g_handMotionTable[42];
#define HAND_JOINT_MATRICES ((shen_name)(SHEN_NAME4('H', 'A', 'N', 'D')))
#endif
extern HandMotionAllocation g_handMotionRoot;
extern void *g_handNodePoolPrimary;
extern void *g_handCollisionPool;
void AssignHNDP();
void *HND_RegisterMotion(int32_t scene, shen_name area, const char *filename);
int32_t HND_UnregisterMotion(void *data);
#if SHENMUE_IS_DEMO
HandMotionAllocation *HND_GetMotionRoot();
#endif
#define COMPONENT_HNDL ((shen_name)(SHEN_NAME4('H', 'N', 'D', 'L')))
#define COMPONENT_HNDR ((shen_name)(SHEN_NAME4('H', 'N', 'D', 'R')))
extern const int16_t kHandJointMatrixIndices[71];
extern const int16_t kHandJointFingerGroups[71];
extern const int16_t kHandJointProbeIndices[71];
extern const HandFingerProbe kHandFingerProbes[5];
extern HandFingerProbe g_handFingerProbes[5];
extern int16_t g_handGripProbeIndex;
void HND_BuildFingerTransforms(int32_t frame, HandAnimationState *animation, Matrix4x4 *matrices);
void HND_DeformVertices(HandAnimationState *animation, Matrix4x4 *matrices);
void HND_TransformGripVertices(SHEN_CONST Matrix4x4 *matrix, SHEN_CONST BuiltInModelVertex *vertices, Vector3 *output, int32_t count);
void HND_GetGripTriangleNormal(const Vector3 *first, const Vector3 *second, const Vector3 *third, Vector3 *normal);
float HND_GripEdgeDistanceSquared(const HandProbePoint *start, HandProbePoint *end, const Vector3 *first, const Vector3 *second);
int32_t HND_ClassifyGripPolygons(int8_t *limits, const int16_t *polygons, const Vector3 *vertices, const HandFingerProbe *probes);
void HND_UpdateFingers(int32_t frame, HandAnimationState *animation, Matrix4x4 *matrices);
void HND_TransformJointOutputs(const Matrix4x4 *root, Vector3 *positions, Matrix4x4 *extraMatrices, const HandFingerNode *hierarchy);
void HND_ClassifyTargetGrip(HandModelWork *hand);
void HND_WalkGripGeometry(int8_t *limits, Mt5Object *node);
void HND_InitializeWork(HandModelWork *hand);
HandModelWork *HND_GetLeftWork(Character *character);
HandModelWork *HND_GetRightWork(Character *character);
void HND_GetRootRotation(HandModelWork *hand, Vector3i *rotation);
void HND_GetDisplayedRootRotation(Character *character, int32_t right, Vector3i *rotation);
void HND_SetRootRotation(HandModelWork *hand, int32_t x, int32_t y, int32_t z);
void HND_CaptureRootTransform(Character *character, HandModelWork *hand);
int32_t HND_IsPlaybackComplete(HandModelWork *hand);
void HND_SetControlFlags(HandModelWork *hand, int16_t enabled, uint8_t mask);
void HND_SetFrameStep(HandModelWork *hand, float rate);
int32_t HND_GetFrame(HandModelWork *hand);
void HND_SetGripTarget(HandModelWork *hand, Character *target);
Matrix4x4 *HND_GetJointMatrices(Character *character, int32_t side);
extern void *g_handNodeRight;
extern void *g_handNodeLeft;
void HND_Allocate(Character *character, const char *left, const char *right, int32_t flags);
void HND_UpdateBodyHands(Character *character);
void HND_UpdateArmPose(Character *character);
void HND_UpdateArmShadow(Character *character);
void HND_DrawArmShadow(Character *character, int32_t side);
void HND_Callback(Character *character, void *payload);
void HND_Cleanup(Character *character, void *payload);
int32_t HMOT_SampleAngle(int32_t count, const HandAngleKey *keys, int32_t frame);
void HND_SetTargetFrame(int32_t frame, HandAnimationState *animation);
void HND_ComputeTargetDeltas(int32_t frame, HandAnimationState *animation);
void HND_SetNewData(
    HandModelWork *hand, int16_t sequenceId, int16_t startFrame, int16_t endFrame, int16_t initialFrame, uint8_t control, float frameStep, int16_t blendFrames);
void HND_ResetMotion(HandModelWork *hand, int8_t mode, int16_t sequenceId, uint8_t playbackMode);
int32_t HND_LoadOneModel(Character *character, HandModelWork *hand);
int32_t HND_LoadModels(Character *character);
int32_t HND_ReleaseOneModel(Character *character, HandModelWork *hand);
int32_t HND_ReleaseModels(Character *character);
#if SHENMUE_IS_S1
void mhndApplyCharaHandPose(Character *character, int32_t hand, int32_t poseIndex, int32_t frames);
SHEN_INLINE constexpr float kHandEulerSingularityLimit = 0.999999f;
void HND_NormalizeEulerAngles(Vector3i *angles);
void HND_ExtractEulerAngles(Vector3i *angles);
void HND_GetComposedRootRotation(HandModelWork *hand, Vector3i *rotation);
void HND_SetComposedRootRotation(HandModelWork *hand, int32_t x, int32_t y, int32_t z);
#define HAND_ALTERNATE_MODEL ((shen_name)(SHEN_NAME4('H', 'N', 'D', 'T')))
#define HAND_DEFORMED_VERTICES ((shen_name)(SHEN_NAME4('H', 'N', 'D', 'V')))
#define HAND_MODEL_DATA ((shen_name)(SHEN_NAME4('H', 'N', 'D', 'B')))
#define HAND_JOINT_MATRICES ((shen_name)(SHEN_NAME4('H', 'N', 'D', 'X')))
SHEN_INLINE constexpr char kHandModelSuffixes[4][8] = {"_TL.MT5", "_TR.MT5", "_UL.MT5", "_UR.MT5"};
int32_t HND_AcquireMotionModel(const char *filename, int32_t kind);
#endif
uint32_t HND_DrawPrimaryModel(HandModelWork *hand, float opacity);
uint32_t HND_DrawSecondaryModel(HandModelWork *hand, float opacity);
uint32_t HND_DrawBodyNode(Mt5Object *node, float opacity);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/types_dc.h"
#include "common/math_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define kHandPoses kMhndHandPoses
void HND_SetJointAngles16(HandModelWork *hand, const Vector3s *angles, int16_t blendFrames);
SHEN_INLINE constexpr char kHandModelSuffixes[4][8] = {"_TL.MT5", "_TR.MT5", "_UL.MT5", "_UR.MT5"};
void *HND_AcquireMotionModel(const char *filename, int32_t kind);
void HND_DrawArmShadow(Character *character, int32_t mode);

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/math_dc.h"
#include <stdbool.h>
#include <stdint.h>
SHEN_INLINE constexpr HandPoseRecord kHandPoses[10][2] = {{{{0, 0, 0, 3640, 0, 910, 0, 0, 64626, 0}}, {{0, 0, 0, 3640, 0, 910, 0, 0, 64626, 0}}},
    {{{0, 0, 0, 3185, 1601, 800, 1601, 1601, 64736, 1601}}, {{0, 0, 0, 3185, 63935, 800, 63935, 63935, 64736, 63935}}},
    {{{0, 0, 0, 2730, 3185, 691, 3185, 3185, 64845, 3185}}, {{0, 0, 0, 2730, 62351, 691, 62351, 62351, 64845, 62351}}},
    {{{0, 0, 0, 2275, 4787, 564, 4787, 4787, 64972, 4787}}, {{0, 0, 0, 2275, 60749, 564, 60749, 60749, 64972, 60749}}},
    {{{0, 0, 0, 1820, 6371, 455, 6371, 6371, 65081, 6371}}, {{0, 0, 0, 1820, 59165, 455, 59165, 59165, 65081, 59165}}},
    {{{0, 0, 0, 1365, 7973, 345, 7973, 7973, 65191, 7973}}, {{0, 0, 0, 1365, 57563, 345, 57563, 57563, 65191, 57563}}},
    {{{0, 0, 0, 910, 9557, 236, 9557, 9557, 65300, 9557}}, {{0, 0, 0, 910, 55979, 236, 55979, 55979, 65300, 55979}}},
    {{{0, 0, 0, 455, 11159, 127, 11159, 11159, 65409, 11159}}, {{0, 0, 0, 455, 54377, 127, 54377, 54377, 65409, 54377}}},
    {{{0, 0, 0, 0, 12743, 0, 12743, 12743, 0, 12743}}, {{0, 0, 0, 0, 52793, 0, 52793, 52793, 0, 52793}}},
    {{{0, 0, 0, 0, 2912, 0, 5461, 12743, 0, 12743}}, {{0, 0, 0, 0, 62624, 0, 60075, 52793, 0, 52793}}}};

#endif

#endif
