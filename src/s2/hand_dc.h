#ifndef SHENMUE_S2_HAND_DC_H
#define SHENMUE_S2_HAND_DC_H

typedef struct Vector3 {
    float x, y, z;
} Vector3;
typedef struct Vector3i {
    long x, y, z;
} Vector3i;
typedef struct Vector4 {
    float x, y, z, w;
} Vector4;
typedef struct Matrix4x4 {
    Vector4 rows[4];
} Matrix4x4;
typedef struct MotionRigKey {
    float timeSeconds, tangentIn, tangentOut, value;
} MotionRigKey;
typedef struct MotionRigChannel {
    MotionRigKey current, next;
    float inverseDuration;
    unsigned long keysRemaining, keyCount;
    const unsigned short *frameCursor, *keyBlock;
    float scale, bias;
} MotionRigChannel;
typedef struct MotionRigAxis {
    MotionRigChannel channel;
    float dimensions[1];
} MotionRigAxis;
typedef struct MotionTimePair {
    float splitTimeFrames, ticksTime, maxTime;
} MotionTimePair;
typedef struct MotionRigClock {
    MotionTimePair current;
    float playbackSpeed;
    MotionTimePair authored;
} MotionRigClock;
typedef struct MotionRotationBasis {
    Vector3 targetAxis, targetTangent, sourceAxis, sourceTangent;
} MotionRotationBasis;
typedef struct MotionCallback {
    void (*evaluate)(void *parameters);
    void *parameters;
} MotionCallback;
typedef struct MotionRigRotation {
    MotionRigAxis axes[3];
    MotionRotationBasis basis;
    MotionCallback callback;
} MotionRigRotation;
typedef struct MotionRigTarget {
    MotionRigAxis axes[3];
    unsigned char retainedOutput[0x40];
} MotionRigTarget;
typedef struct MotionArmRig {
    unsigned long poseMode;
    MotionRigClock clock;
    MotionRigRotation shoulder;
    Matrix4x4 shoulderWorld;
    MotionRigRotation elbow;
    MotionRigTarget target;
    Matrix4x4 upperArmWorld, forearmWorld;
    MotionRotationBasis forearmBasis;
    MotionCallback forearmCallback;
    Matrix4x4 wristWorld;
    MotionRigAxis wristRotation[3];
    Matrix4x4 handWorld;
    MotionRotationBasis wristBasis;
    MotionCallback wristCallback;
} MotionArmRig;
typedef struct MotionChestRig {
    unsigned char retainedChest[0x350];
    Matrix4x4 upperChestWorld;
} MotionChestRig;
typedef struct IKRig {
    unsigned long boneId, useOverride;
    unsigned char retainedLowerBody[0xe10];
    MotionChestRig chest;
    unsigned char retainedHead[0x3d0];
    MotionArmRig rightArm, leftArm;
} IKRig;
typedef struct MotionWorkBindings {
    IKRig rig;
} MotionWorkBindings;
typedef struct MotionRegionClock {
    float splitTimeFrames, ticksTime, maxTime, playbackSpeed;
} MotionRegionClock;
typedef struct MotionWork {
    unsigned long rigBoneId;
    unsigned char retained0004[0x8c];
    MotionRegionClock lowerBodyClock;
    unsigned char retained00a0[0xd7c];
    MotionRegionClock chestClock;
    unsigned char retained0e2c[0x380];
    MotionRegionClock headClock;
    unsigned char retained11bc[0x3c0];
    MotionRegionClock rightArmClock;
    unsigned char retained158c[0x570];
    MotionRegionClock leftArmClock;
    unsigned char retained1b0c[0x8b0];
    unsigned long sequenceFlags;
    unsigned short regionFlags[5];
    unsigned char retained23ca[0x16];
    unsigned char parentBoneSelector;
    unsigned char retained23e1[0x29];
    unsigned short queuedMotionId[5];
    unsigned char retained2414[0x98];
    long entityYaw;
    unsigned char retained24b0[0x8];
    long requestedRootYawOffset;
    float layerLoopStartTime[5];
    float pendingLayerStartFrame[5];
    float layerEndFrame[5];
    unsigned char retained24f8[0x9c];
    float overrideBlendTime;
    unsigned char retained2598[0x14];
    const Vector3 *activeConstraintTarget[9];
    const Vector3 *latchedConstraintTarget[9];
    unsigned char retained25f4[0x22c];
} MotionWork;
typedef struct MotionOverride {
    unsigned long flags;
    void (*evaluate)(long side, long interpolationMode);
} MotionOverride;
typedef struct MotionRigConstantTables {
    const char (*names)[4];
    const unsigned long *const *defaults;
    const float (*dimensions)[6];
} MotionRigConstantTables;
typedef struct HandIKConfig {
    unsigned char flags, mode, pendingMode, totalTicks, ticksRemaining, blendTotalTicks, blendTicksRemaining, commandDelay;
    unsigned char jointTable, rotationAxis;
    unsigned short reserved0a, rotationAngle, reserved0e;
    unsigned char *beginPoseCommand, *endPoseCommand;
    float pathLength, pathBias;
    float jointAngles[8];
    Vector3 localTargetOffset, currentTarget, currentAxisX, currentAxisZ, destination, destinationAxisX, destinationAxisZ;
    MotionRigAxis path[3];
    Vector3 rotationOrigin;
    Matrix4x4 rotationTransform;
} HandIKConfig;
typedef struct Character Character;
typedef struct CharacterHandComponent CharacterHandComponent;

typedef char HandLayout0[sizeof(MotionRigChannel) == 0x3c ? 1 : -1];
typedef char HandLayout1[sizeof(MotionRigAxis) == 0x40 ? 1 : -1];
typedef char HandLayout2[sizeof(MotionRigClock) == 0x1c ? 1 : -1];
typedef char HandLayout3[sizeof(MotionRigRotation) == 0xf8 ? 1 : -1];
typedef char HandLayout4[sizeof(MotionRigTarget) == 0x100 ? 1 : -1];
typedef char HandLayout5[sizeof(MotionArmRig) == 0x580 ? 1 : -1];
typedef char HandLayout6[sizeof(IKRig) == 0x2078 ? 1 : -1];
typedef char HandLayout7[sizeof(MotionWork) == 0x2820 ? 1 : -1];
typedef char HandLayout8[sizeof(HandIKConfig) == 0x1a0 ? 1 : -1];
typedef char HandLayout9[sizeof(MotionOverride) == 8 ? 1 : -1];

enum HandIKMode { HandIK_Disabled, HandIK_PathFollow, HandIK_HoldTransform, HandIK_DeltaVector, HandIK_Unblended, HandIK_HandPose, HandIK_Unavailable };
enum HandIKFlags { HandIKEnabled = 1, HandIKPathActive = 2, HandIKBlendToPath = 4, HandIKFastCommandTiming = 8, HandIKRotatingTarget = 16 };
#define MSF_SearchHand 0x20000000U
#define MI_Linear 1
#define MP_FromAxisAngle 1
#define SEARCH_HAND_EPSILON 0.00000011920929f

static const float searchHandJointTables[4][2][8] = {{{0, -1.0471975803375244f, -0.6981317400932312f, 0, 1.7453293800354004f, 0, 0, 0},
                                                         {0, -1.0471975803375244f, 0.6981317400932312f, 0, 1.7453293800354004f, 0, 0, 0}},
    {{0, -0.7853981852531433f, -0.3490658700466156f, 0, 1.5707963705062866f, 0.7853981852531433f, 0, 0},
        {0, -0.7853981852531433f, 0.3490658700466156f, 0, 1.5707963705062866f, -0.7853981852531433f, 0, 0}},
    {{0, -0.8726646900177002f, -0.6981317400932312f, 0.7853981852531433f, 1.7453293800354004f, -0.5235987901687622f, 0, 0},
        {0, -0.8726646900177002f, 0.6981317400932312f, -0.7853981852531433f, 1.7453293800354004f, 0.5235987901687622f, 0, 0}},
    {{-0.3490658700466156f, -0.3490658700466156f, -0.6981317400932312f, -1.3962634801864624f, 1.7453293800354004f, 0, 0, 0},
        {0.3490658700466156f, -0.3490658700466156f, 0.6981317400932312f, 1.3962634801864624f, 1.7453293800354004f, 0, 0, 0}}};
static const float searchHandJointLimits[2][8][2] = {
    {{-.8726646900177002f, .8726646900177002f}, {-1.7453293800354004f, 1.7453293800354004f}, {-1.2217305898666382f, .3490658700466156f},
        {-1.5707963705062866f, 1.5707963705062866f}, {0, 2.967059850692749f}, {-2.094395160675049f, 2.094395160675049f},
        {-1.3962634801864624f, 1.3962634801864624f}, {-1.5707963705062866f, 1.5707963705062866f}},
    {{-.8726646900177002f, .8726646900177002f}, {-1.7453293800354004f, 1.7453293800354004f}, {-.3490658700466156f, 1.2217305898666382f},
        {-1.5707963705062866f, 1.5707963705062866f}, {0, 2.967059850692749f}, {-2.094395160675049f, 2.094395160675049f},
        {-1.3962634801864624f, 1.3962634801864624f}, {-1.5707963705062866f, 1.5707963705062866f}}};

extern HandIKConfig g_searchHandConfigurations[2] __asm__("__Q27shenmue2s2.g_searchHandConfigurations");
extern MotionOverride g_searchHandMotionOverride __asm__("__Q27shenmue2s2.g_searchHandMotionOverride");
extern Character *g_searchHandCharacter __asm__("__Q27shenmue2s2.g_searchHandCharacter");
extern MotionWork *g_searchHandMotionWork __asm__("__Q27shenmue2s2.g_searchHandMotionWork");
extern long g_searchHandOverrideEnabled __asm__("__Q27shenmue2s2.g_searchHandOverrideEnabled");
extern long g_searchHandChestOverrideEnabled __asm__("__Q27shenmue2s2.g_searchHandChestOverrideEnabled");
extern unsigned char g_searchHandSolveStatus __asm__("__Q27shenmue2s2.g_searchHandSolveStatus");
extern unsigned char g_searchHandPreviousSolveStatus __asm__("__Q27shenmue2s2.g_searchHandPreviousSolveStatus");
extern MotionRigConstantTables g_motionConstData __asm__("__Q27shenmue2s2.g_motionConstData");
extern float g_motionCurrentAnimTime __asm__("__Q27shenmue2s2.g_motionCurrentAnimTime");
extern float g_motionMaximumAnimTime __asm__("__Q27shenmue2s2.g_motionMaximumAnimTime");
extern unsigned long g_motionInterpolationType __asm__("__Q27shenmue2s2.g_motionInterpolationType");

void SetCustomMotionOverride(MotionOverride *override) __asm__("_SetCustomMotionOverride__Q27shenmue2s2PQ37shenmue2s214MotionOverride");
float SampleMotionRigChannelAdvance(MotionRigChannel *channel) __asm__("_SampleMotionRigChannelAdvance__Q27shenmue2s2RQ37shenmue2s216MotionRigChannel");
void UpdateAnimRate(MotionRigChannel *channel, float scale, float bias) __asm__("_UpdateAnimRate__Q27shenmue2s2RQ37shenmue2s216MotionRigChannelff");
MotionWork *charFindMotionwork(const Character *character) __asm__("_charFindMotionwork__Q27shenmue2s2PCQ37shenmue2s29Character");
unsigned long SetLowQualityHands(Character *character) __asm__("_SetLowQualityHands__Q27shenmue2s2PQ37shenmue2s29Character");
CharacterHandComponent *AllocateHNDL(Character *character) __asm__("_AllocateHNDL__Q27shenmue2s2PQ37shenmue2s29Character");
CharacterHandComponent *AllocateHNDR(Character *character) __asm__("_AllocateHNDR__Q27shenmue2s2PQ37shenmue2s29Character");
void SetCharacterHandRegionEnabled(CharacterHandComponent *hand, signed char region, short pose, signed char alphaPolicy) __asm__(
    "_SetCharacterHandRegionEnabled__Q27shenmue2s2PQ37shenmue2s222CharacterHandComponentScsSc");
CharacterHandComponent *GetCharacterHand(Character *character, long side) __asm__("_GetCharacterHand__Q27shenmue2s2PQ37shenmue2s29Characterl");
void ParseHandPoseCommand(CharacterHandComponent *hand, unsigned char *command, short ticks) __asm__(
    "_ParseHandPoseCommand__Q27shenmue2s2RQ37shenmue2s222CharacterHandComponentPUcs");
void setSearchIKFlag(float blend) __asm__("_setSearchIKFlag__Q27shenmue2s2f");
const Matrix4x4 *mtwkGetBoneTransform(const MotionWork *work, long bone) __asm__("_mtwkGetBoneTransform__Q27shenmue2s2PCQ37shenmue2s210MotionWorkl");
int mtwkGetBonePosition(MotionWork *work, long bone, Vector3 *position) __asm__(
    "_mtwkGetBonePosition__Q27shenmue2s2PQ37shenmue2s210MotionWorklPQ27shenmuet8Vector3T1Zf");
float EvaluateCurveSlopeCubic(const MotionRigKey *previous, const MotionRigKey *key, float time) __asm__(
    "_EvaluateCurveSlopeCubic__Q27shenmue2s2PCQ37shenmue2s212MotionRigKeyT1f");
float EvaluateCurveSegmentCubic(const MotionRigKey *previous, const MotionRigKey *key, float time) __asm__(
    "_EvaluateCurveSegmentCubic__Q27shenmue2s2PCQ37shenmue2s212MotionRigKeyT1f");
void AxisAngleToBasisSlerp(MotionRotationBasis *basis) __asm__("_AxisAngleToBasisSlerp__Q27shenmue2s2RQ37shenmue2s219MotionRotationBasis");
float AlignFrameToTarget_Vector(const Vector3 *target) __asm__("_AlignFrameToTarget_Vector__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zf");
void Matrix4x4_ApplyAngleRotationToVector(const Vector3 *axis, long angle) __asm__("__ZN7shenmue2s236Matrix4x4_ApplyAngleRotationToVectorERKNS_8Vector3TIfEEt");
void am2Vector3Cross(const Vector3 *first, const Vector3 *second, Vector3 *output);
float Vector3_CalcMagnitude(const Vector3 *vector) __asm__("_CalcMagnitude__Q27shenmuet8Vector3T1ZfRCQ27shenmuet8Vector3T1Zf");
int PopCurrentMatrix(long count) __asm__("_PopCurrentMatrix__Q27shenmue2s2l");
int Matrix4x4_Push(const Matrix4x4 *matrix) __asm__("_Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4");
int PushUnitMatrix(void) __asm__("_PushUnitMatrix__Q27shenmue12matrix_stackv");
void UnitCurrentMatrix(void) __asm__("_UnitCurrentMatrix__Q27shenmue12matrix_stackv");
Matrix4x4 *GetMatrix(Matrix4x4 *matrix) __asm__("_GetMatrix__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4");
Matrix4x4 *GetMatrixPairs(Matrix4x4 *matrix) __asm__("_GetMatrixPairs__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4");
void LoadMatrix(const Matrix4x4 *matrix) __asm__("_LoadMatrix__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4");
float InvertMatrix(Matrix4x4 *matrix) __asm__("_InvertMatrix__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4");
void GetTranslation(Vector3 *translation) __asm__("_GetTranslation__Q27shenmue12matrix_stackPQ27shenmuet8Vector3T1Zf");
void Matrix4x4_MultiplyWithPrePassMatrix(const Matrix4x4 *matrix) __asm__("_MultiplyWithPrePassMatrix__Q27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4");
void Matrix4x4_preTranslate(float x, float y, float z) __asm__("_preTranslate__Q27shenmue9Matrix4x4fff");
void Matrix4x4_RotateAroundX(long angle) __asm__("_RotateAroundX_Wrapper__Q27shenmue9Matrix4x4l");
void Matrix4x4_RotateAroundY(long angle) __asm__("_RotateAroundY_Wrapper__Q27shenmue9Matrix4x4l");
void Matrix4x4_RotateAroundZ(long angle) __asm__("_RotateAroundZ_Wrapper__Q27shenmue9Matrix4x4l");
void Matrix4x4_TransformPoint(const Vector3 *input, Vector3 *output) __asm__(
    "_TransformPoint__Q27shenmue9Matrix4x4RCQ27shenmuet8Vector3T1ZfRQ27shenmuet8Vector3T1Zf");
void Matrix4x4_Transform(const Vector3 *input, Vector3 *output) __asm__("_Transform__Q27shenmue9Matrix4x4RCQ27shenmuet8Vector3T1ZfRQ27shenmuet8Vector3T1Zf");

int mtwkIsSearchHandActive(const MotionWork *work) __asm__("_mtwkIsSearchHandActive__Q27shenmue2s2PCQ37shenmue2s210MotionWork");
int mtwkClearSearchHandRequests(MotionWork *work) __asm__("_mtwkClearSearchHandRequests__Q27shenmue2s2PQ37shenmue2s210MotionWork");
void mtwkAssignCallbacks(MotionWork *work) __asm__("_mtwkAssignCallbacks__Q27shenmue2s2PQ37shenmue2s210MotionWork");
long mtwkGetCustomOverrideFlags(const MotionWork *work) __asm__("_mtwkGetCustomOverrideFlags__Q27shenmue2s2PCQ37shenmue2s210MotionWork");
void GetSearchHandWristAngles(MotionWork *work, short *angles) __asm__("_GetSearchHandWristAngles__Q27shenmue2s2RQ37shenmue2s210MotionWorkRA3_s");
int BeginSearchHand(Character *character, long handSelection, unsigned long jointTable) __asm__("_BeginSearchHand__Q27shenmue2s2PQ37shenmue2s29CharacterlUl");
void mtwkResetBlends(void) __asm__("_mtwkResetBlends__Q27shenmue2s2v");
void ResetSearchHandState(void) __asm__("_ResetSearchHandState__Q27shenmue2s2v");
int srchSetTargetsWithParams(long side, const Matrix4x4 *transform, const Vector3 *tangentOrigin, const Vector3 *pathOrigin, unsigned char ticks) __asm__(
    "_srchSetTargetsWithParams__Q27shenmue2s2lPCQ27shenmue9Matrix4x4PCQ27shenmuet8Vector3T1ZfT3Uc");
int SetSearchHandRotatingTarget(unsigned char side, const Matrix4x4 *transform, const Matrix4x4 *rotationTransform, unsigned char axis, long angle,
    unsigned char ticks) __asm__("_SetSearchHandRotatingTarget__Q27shenmue2s2UcPCQ27shenmue9Matrix4x4T2UclUc");
int srchSetSearchJointAngles(unsigned char side, unsigned char *beginCommand, unsigned char *endCommand, long fastTiming) __asm__(
    "_srchSetSearchJointAngles__Q27shenmue2s2UcPUcT2l");
int mtwkApplyHand(unsigned char mode, unsigned char side) __asm__("_mtwkApplyHand__Q27shenmue2s2UcUc");
enum HandIKMode getSearchHandConfigModeFor(unsigned char side) __asm__("_getSearchHandConfigModeFor__Q27shenmue2s2Uc");
int srchSetXformFor(const Vector3 *targetOffset, unsigned char side) __asm__("_srchSetXformFor__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfUc");
int get_x_from_target(Vector3 *targetOffset, unsigned char side) __asm__("_get_x_from_target__Q27shenmue2s2PQ27shenmuet8Vector3T1ZfUc");
int SetSearchHandCurrentTransform(const Matrix4x4 *transform, unsigned char side) __asm__(
    "_SetSearchHandCurrentTransform__Q27shenmue2s2PCQ27shenmue9Matrix4x4Uc");
const Matrix4x4 *mtwkGetSearchArmTransform(unsigned char side) __asm__("_mtwkGetSearchArmTransform__Q27shenmue2s2Uc");
void GetSearchHandJointRotation(unsigned char side, Vector3i *rotation) __asm__("_GetSearchHandJointRotation__Q27shenmue2s2UcPQ27shenmuet8Vector3T1Zl");
void SetSearchHandJointRotation(unsigned char side, const Vector3i *rotation) __asm__("_SetSearchHandJointRotation__Q27shenmue2s2UcPCQ27shenmuet8Vector3T1Zl");
void SetSearchHandOverrideEnabled(unsigned char enabled) __asm__("_SetSearchHandOverrideEnabled__Q27shenmue2s2Uc");
int IsSearchHandOverrideEnabled(void) __asm__("_IsSearchHandOverrideEnabled__Q27shenmue2s2v");
void SetSearchHandChestTransform(const Vector3 *position, const Vector3i *rotation) __asm__(
    "_SetSearchHandChestTransform__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfPCQ27shenmuet8Vector3T1Zl");
long GetSearchHandChestTransform(Vector3 *position, Vector3i *rotation) __asm__(
    "_GetSearchHandChestTransform__Q27shenmue2s2PQ27shenmuet8Vector3T1ZfPQ27shenmuet8Vector3T1Zl");
void ClearSearchHandChestTransform(void) __asm__("_ClearSearchHandChestTransform__Q27shenmue2s2v");
float srchSetPathBiasFor(unsigned char side, float bias) __asm__("_srchSetPathBiasFor__Q27shenmue2s2Ucf");
float srchGetPathBiasFor(unsigned char side) __asm__("_srchGetPathBiasFor__Q27shenmue2s2Uc");
unsigned char srchSetJointTable(unsigned char table, unsigned char side) __asm__("_srchSetJointTable__Q27shenmue2s2UcUc");
unsigned char srchGetJointTable(unsigned char side) __asm__("_srchGetJointTable__Q27shenmue2s2Uc");
int srchSetNewTicksTimeFor(long ticks, unsigned char side) __asm__("_srchSetNewTicksTimeFor__Q27shenmue2s2lUc");
long srchGetTicksDifference(unsigned char side) __asm__("_srchGetTicksDifference__Q27shenmue2s2Uc");
long srchGetCurrentTotalTicks(unsigned char side) __asm__("_srchGetCurrentTotalTicks__Q27shenmue2s2Uc");
int SearchIK_SetTarget(const Matrix4x4 *transform) __asm__("_SearchIK_SetTarget__Q27shenmue2s2PCQ27shenmue9Matrix4x4");
signed char srchGetSolveStatus(void) __asm__("_srchGetSolveStatus__Q27shenmue2s2v");
void srchArmEvaluate(MotionArmRig *arm, unsigned long interpolationMode, const float *angles) __asm__(
    "_srchArmEvaluate__Q27shenmue2s2RQ37shenmue2s212MotionArmRigUlPCf");
void MotionCommonCallback(long mode, long interpolationMode) __asm__("_MotionCommonCallback__Q27shenmue2s2ll");

#endif
