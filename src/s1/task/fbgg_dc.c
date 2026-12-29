#include "shenmue_dc.h"
#include "s1/task/fbgg_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/fork_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/collision_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/fork_rider_dc.h"
#include "s1/task/came_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_inventory_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#else
#include "s1/task/fork.h"
#include "s1/boot_dc.h"
#include "s1/collision_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/input_dc.h"
#include "s1/lighting_dc.h"
#include "s1/matrix_stack_dc.h"
#include "s1/mt5_types_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/came.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/lamp.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/ui_runtime.h"
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/boot_dc.h"
#include "s1/collision_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/input_dc.h"
#include "s1/lighting_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/lamp_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/sond_dc.h"
#endif

#include <mathf.h>
#include <string.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

Character *g_pTempFBGGChara;
int32_t g_fbggRiderMotionState;
float g_fbggGauge;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t g_vehicleGlobalFlagGate = 0;
uint8_t g_fbggSavedControlMode;
#endif
uint32_t g_vehicleRideFrameCount;
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
Vector3 g_vehicleRightAnkleTarget = SHEN_ZERO;
Vector3 g_vehicleLeftAnkleTarget = SHEN_ZERO;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
struct FollowerControlState {
    uint8_t state;
    uint8_t retained01;
    SHEN_BYTE retained02[2];
    uint16_t value;
    uint8_t enabled;
    uint8_t retained07;
};
static FollowerControlState g_followerControlState = SHEN_ZERO;
static uint8_t g_followerRetainedControl = 0;
#endif

#if defined(SHENMUE_S1_SHC)
#define FollowerScalar(value, bits) (value)
#else
static constexpr float FollowerScalar(float value, uint32_t dreamcast) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    return u32AsFloat(dreamcast);
#else
    return value;
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
typedef Mt5Object FBGGModelNode;
#else
typedef Mt5RuntimeNode FBGGModelNode;
#endif

static void FBGGResetMatrix() {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    UnitCurrentMatrix();
#else
    workTransformMatrix = transformMatrix_prePass;
#endif
}
static void FBGGPushMatrix() {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    PushUnitMatrix();
#else
    Matrix4x4_SetActiveTransformToPrePass();
#endif
}
static void FBGGRotateX(float sine, float cosine) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    RotateXSinCos(sine, cosine);
#else
    Matrix4x4_RotateAroundX(sine, cosine);
#endif
}
static void FBGGRotateY(float sine, float cosine) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    RotateYSinCos(sine, cosine);
#else
    Matrix4x4_RotateAroundY(sine, cosine);
#endif
}
static Vector3i FBGGEulerAngles() {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Vector3i result;
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Matrix4x4 matrix;
    GetMatrix(&matrix);

    Matrix4x4_ExtractEulerAngles(&matrix, &result);
    return result;
#else
    return CHAR_EulerAnglesFromMatrix(workTransformMatrix);
#endif
}
#if SHENMUE_IS_DC && SHENMUE_IS_S1

#if defined(SHENMUE_S1_SHC)
void CAME_NoOp_3(int32_t enabled);
#else
static void FBGGFollowerControlNullsub(int32_t unused0) {
}
#endif
#endif

#if defined(SHENMUE_S1_SHC)
#pragma inline(FBGGInputLeftTrigger, FBGGInputSteering, RadiansToFixed16, AddFixed16)
#endif
static uint8_t FBGGInputLeftTrigger(const InputSlot *input) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    return input->triggers[1];
#else
    return ((uint8_t)(input->triggers >> 8));
#endif
}
static uint8_t FBGGInputRightTrigger(const InputSlot *input) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    return input->triggers[0];
#else
    return ((uint8_t)(input->triggers));
#endif
}
static uint8_t FBGGInputSteering(const InputSlot *input) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    return input->leftStickX;
#else
    return ((uint8_t)(input->rightStick));
#endif
}

#if defined(SHENMUE_S1_SHC)
#define kMissingSample 99999.0f
#else
static constexpr float kMissingSample = 99999.0f;
#endif
static constexpr double kRadiansToFixed16 = 10430.378350470464;
static constexpr float kHalfPi = 1.5707964f;
enum { kFollowerControlMode = 3 };
enum { kRiderMotionEngaged = 10 };
enum { kRiderMotionActive = 60 };
enum { kAicaEnvSetVolume = 0x10a5U };

static constexpr FBGGSegmentHeightRange g_fbggSegmentHeightRanges[5] = {{0.0f, 8, 16}, {0.0f, 63, 75}, {0.0f, 136, 141}, {7.19999981f, 208, 225}, {0.0f, 9999, 9999}};

static const float g_fbggSpeedTierThresholds[3][2] = {
#if defined(SHENMUE_S1_SHC)
    {0.74f, 0.27f}, {1.11f, 0.65f}, {1.48f, 1.02f}
#else
    {0.73999995f, 0.27000001f}, {1.11000001f, 0.64999998f}, {1.48000002f, 1.01999998f}
#endif
};

static float g_fbggLeanAngle = 0.0f;
static FBGGModelNode *g_fbggBikeModel = nullptr;
static const FBGGRoadCrossSection *g_fbggRoadSections = nullptr;
static Vector3 g_fbggSmoothedPosition = SHEN_ZERO;
static Vector3i g_fbggSmoothedEuler = SHEN_ZERO;

static float CosineFixed16(int32_t angle) {
    return cos_fixed16(((uint16_t)(angle)));
}

static int32_t RadiansToFixed16(float radians) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    return ((int32_t)(radians * 10430.378f) & 0xffff);
#else
    return ((uint16_t)(((int32_t)(((double)(radians)) * kRadiansToFixed16))));
#endif
}

static int32_t AtanToFixed16(float ratio) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    return atan_fixed16(ratio);
#else
    return ((uint16_t)(((int32_t)(SHEN_ATAN(ratio) * 65536.0f / 6.2831855f + 0.5f))));
#endif
}

static int32_t AddFixed16(int32_t angle, int32_t delta) {
    return ((int32_t)(((uint32_t)(angle)) + ((uint32_t)(delta))));
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void FBGG_LoadSoundBanks(FBGGWork *work) {
    work->engineSoundBank = ExecuteAICACommand_Wrapper(0x103U);
    work->brakeSoundBank = ExecuteAICACommand_Wrapper(0x105U);
    work->driftSoundBank = ExecuteAICACommand_Wrapper(0x104U);
    work->edgeScrapeSoundBank = ExecuteAICACommand_Wrapper(0x106U);
    work->edgeScrapeLateSoundBank = ExecuteAICACommand_Wrapper(0x107U);
    work->engineSoundBank = ExecuteAICACommand_Wrapper(0x103U);
}

#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_JP)
#pragma inline(FBGGSignExtendAngle)
static void FBGGSignExtendAngle(int32_t *value) {
    if (*value & 0x8000)
        *value |= -65536;
    else
        *value = (uint16_t)*value;
}

static void FBGGSignExtendEuler(Vector3i *angles) {
    FBGGSignExtendAngle(&angles->x);
    FBGGSignExtendAngle(&angles->y);
    FBGGSignExtendAngle(&angles->z);
}
#endif
#endif

#if defined(SHENMUE_S1_SHC)

#undef fabsf
extern float fabsf(float);

static void FindSegmentContainingPoint(int32_t *segmentIndex, int32_t *bestSegment, const Vector3 *point);
static float ProjectPointOntoSegmentPairXZ(int32_t segmentIndex, const Vector3 *point);
static float GetSegmentRelativeHeadingTangent(int32_t segmentIndex);
static float ComputeLeanAngleFromTurnDemand(float demand);
static bool SnapPointToSegment(int32_t segmentIndex, Vector3 *candidate, const Vector3 *previous, int32_t heading, int32_t previousHeading,
    int32_t steer, int32_t previousSteer, int32_t *unused, int32_t *side);
static void UpdateMotorcycleAttachmentTarget(FBGGWork *work, const Vector3 *position, int32_t segmentIndex, int32_t side);
static void SampleRoadHeight(int32_t segmentIndex, float t, Vector3 *output);
static int32_t ComputeMotorcyclePitch(
    const Vector3 *position, int32_t heading, float frontOffset, float rearOffset, int32_t segmentIndex, float t, float tangent);
static void AdvanceAlongSegment(int32_t segmentIndex, float t, Vector3 *output);
static int32_t FBGG_UpdateSpeedTier(FBGGWork *work);
static void UpdateMotorcyclePose(FBGGWork *work);

#define FBGG_FIXED16(radians) ((int32_t)((radians) * 10430.378f) & 0xffff)
#define FBGG_ADD_HEADING(delta) ((int32_t)((uint32_t)g_fbggRideHeading + (uint32_t)(delta)))
#define FBGG_ANGLES(rotation) (*(int32_t (*)[3])&(rotation))
#define FBGG_RELEASE_ROAD_EDGE(state) \
    do { \
        sondExecuteAICACommand(kAicaEnvSetVolume, (state)->edgeScrapeSoundBank, 0); \
        sondExecuteAICACommand(kAicaEnvSetVolume, (state)->edgeScrapeLateSoundBank, 0); \
        if (--(state)->roadEdgeContactDebounce <= 0) \
            (state)->roadEdgeContactDebounce = 0; \
    } while (0)

static void MOTN_UpdateMotorcycleController(Character *rider, MotionInformationWork *motion, FBGGWork *work, const InputSlot *input) {
    Vector3 position, offset;
    Vector3i euler, rotation;
    Matrix4x4 matrix;
    float lateral;
    float steeringAngle;
    int32_t segmentIndex;
    float velocity;
    float previousTarget;
    int32_t drift;
    int32_t weave;
    int32_t previousHeading;
    int32_t previousSteer;
    int32_t unused;
    int32_t bestSegment;
    float segmentFraction;
    float tangent;
    bool stalled;
    float maximumVelocity;
    float acceleration;
    float target;
    float targetDelta;
    float previousAngle;
    bool lateralActive;
    float lean;
    bool straight;
    float headingSine;
    float headingCosine;
    float leanSine;
    float leanCosine;
    float turnAngle;
    int32_t steer;
    int32_t side;
    int32_t enginePitch;
    int32_t engineEffect;
    int32_t *pitch;
    int32_t *roll;

    if (work->initializeRequested) {
#if !defined(SHENMUE_TARGET_S1_DC_JP)
        int32_t *initialPitch;
        int32_t *initialYaw;
#endif
        work->initializeRequested = 0;
        if (g_entryPoint != 2U)
            ++g_playerStats.pages.motorcycleRaceAttemptCount;
        motion->blendMode = 0;
        position.x = -3.0f;
        position.y = 0.0f;
        position.z = -2.0f;
        CHAR_SetLocalPosition(g_pTempFBGGChara, &position);
        CHAR_SetLocalPosition(rider, &position);
#if !defined(SHENMUE_TARGET_S1_DC_JP)
        g_fbggSmoothedPosition = position;
        *(initialPitch = &FBGG_ANGLES(euler)[0]) = 0;
        *(initialYaw = &FBGG_ANGLES(euler)[1]) = 0;
        FBGG_ANGLES(euler)[2] = 0;
#else
        euler.x = 0;
        euler.y = 0;
        euler.z = 0;
#endif
        CHAR_SetLocalRotation(rider, &euler);
        CHAR_SetLocalRotation(g_pTempFBGGChara, &euler);
#if !defined(SHENMUE_TARGET_S1_DC_JP)
        g_fbggSmoothedEuler.x = *initialPitch;
        g_fbggSmoothedEuler.y = *initialYaw;
        g_fbggSmoothedEuler.z = FBGG_ANGLES(euler)[2];
        FBGGSignExtendEuler(&g_fbggSmoothedEuler);
#endif
        g_fbggRideHeading = 0;
        g_fbggLeanAngle = 0.0f;
        g_fbggGauge = 0.371f;
        work->roadSegmentIndex = 0;
        work->driftAccumulator = 0;
        work->weaveAccumulator = 0;
        work->steeringAngle = 0.0f;
        work->steeringVelocity = 0.0f;
        work->previousSteeringTarget = 0.0f;
        work->previousSteeringInput = 0x80;
        g_vehicleRideFrameCount = 0;
    }

    segmentIndex = work->roadSegmentIndex;
    previousAngle = steeringAngle = work->steeringAngle;
    velocity = work->steeringVelocity;
    previousTarget = work->previousSteeringTarget;
    drift = work->driftAccumulator;
    weave = work->weaveAccumulator;
    previousHeading = g_fbggRideHeading;
    previousSteer = (int32_t)(steeringAngle * 10430.378f) & 0xffff;
    g_fbggRoadSections = work->roadSections;
    CAME_SetTurnYawOffset(g_fbggRideHeading);
    CAME_SetLookAtEnabled(0);
    CHAR_GetLocalPosition(g_pTempFBGGChara, &offset);
    FindSegmentContainingPoint(&segmentIndex, &bestSegment, &offset);
    if (segmentIndex != -1)
        segmentFraction = ProjectPointOntoSegmentPairXZ(segmentIndex, &offset);
    else
        segmentFraction = ProjectPointOntoSegmentPairXZ(bestSegment, &offset);
    tangent = GetSegmentRelativeHeadingTangent(segmentIndex);

    if (input->held & 0x80U) {
        g_fbggGauge += 0.004f / ((float)work->speedTier * 0.5f + 1.0f) * 0.8f;
        if (g_fbggGauge > 1.481f)
            g_fbggGauge = 1.481f;
    } else {
        g_fbggGauge -= g_fbggGauge > 1.02f ? 0.006f : 0.003f;
    }
    if (input->held & 0x40U) {
        g_fbggGauge -= 0.01f;
        sondExecuteAICACommand(kAicaEnvSetVolume, work->brakeSoundBank, 127);
        sondExecuteAICACommand(0xa6U, work->brakeSoundBank, (int32_t)input->triggers[1] / 2);
    } else {
        sondExecuteAICACommand(kAicaEnvSetVolume, work->brakeSoundBank, 0);
    }
    LAMP_SetIntensity(g_pTempFBGGChara, g_inputState.slots[0].triggers[1]);
    stalled = false;
    if (0.371f > g_fbggGauge) {
        g_fbggGauge = 0.371f;
    } else if (0.001f > g_fbggGauge) {
        g_fbggGauge = 0.0f;
        stalled = true;
    }
    if ((input->pressedPriority & 0x80U) != 0 && 0.74f > g_fbggGauge)
        sondExecuteAICACommand(0x304a9U, 0, 0);

    acceleration = (g_fbggGauge - 0.37f) * 0.005f + 0.015f;
    maximumVelocity = (g_fbggGauge - 0.37f) * 0.08f + 0.08f;
    if (input->held & 0xc000U) {

        if (input->held & 0x2000U)
            target = 0.78539813f;
        else if (input->held & 0x2000U)
            target = 0.39269907f;
        else
            target = 0.62831843f;
        if (input->held & 0x8000U)
            target = -target;
    } else if (input->leftStickX == 0x80U) {
        target = 0.0f;
    } else {
        target = (float)(128 - (input->leftStickX + (int32_t)work->previousSteeringInput) / 2) * 0.78539813f / 128.0f;
    }
    work->previousSteeringInput = input->leftStickX;
    targetDelta = target - steeringAngle;
    if (0.01f > SHEN_FABS(velocity)) {
        velocity = 0.0f;
        if (SHEN_FABS(targetDelta) < acceleration * 3.0f) {
            steeringAngle += targetDelta * 0.8f;
        } else {
            velocity = 0.0f > targetDelta ? -acceleration : acceleration;
            steeringAngle += velocity;
        }
    } else {
        if (0.0f > velocity) {
            if (target > steeringAngle) {
                velocity += acceleration * 2.0f;
                steeringAngle += velocity;
            } else {
                const float stop = ((SHEN_FABS(velocity) / acceleration + 1.0f) * velocity) * 0.5f;
                if (target > steeringAngle + stop) {
                    velocity += acceleration;
                    steeringAngle += velocity;
                } else {
                    velocity -= acceleration;
                    steeringAngle += velocity;
                }
            }
            if (-maximumVelocity > velocity)
                velocity = -maximumVelocity;
        } else {
            if (steeringAngle > target) {
                velocity -= acceleration * 2.0f;
                steeringAngle += velocity;
            } else {
                const float stop = ((velocity / acceleration + 1.0f) * velocity) * 0.5f;
                if (steeringAngle + stop > target) {
                    velocity -= acceleration;
                    steeringAngle += velocity;
                } else {
                    velocity += acceleration;
                    steeringAngle += velocity;
                }
            }
            if (velocity > maximumVelocity)
                velocity = maximumVelocity;
        }
        if (0.0f > (target - steeringAngle) * (previousTarget - previousAngle)) {
            if (acceleration * 2.0f > SHEN_FABS(velocity))
                velocity = 0.0f;
            else if (velocity > 0.0f)
                velocity -= acceleration;
            else
                velocity += acceleration;
        }
    }

    if (0.925925f > g_fbggGauge) {
        sondExecuteAICACommand(kAicaEnvSetVolume, work->driftSoundBank, 0);
        if (drift > 16)
            drift -= 16;
        else if (drift < -16)
            drift += 16;
        else
            drift = 0;
    } else if (0.62831843f > SHEN_FABS(steeringAngle) || 0.0f > target * steeringAngle || !(input->held & 0x80U)) {
        sondExecuteAICACommand(kAicaEnvSetVolume, work->driftSoundBank, 0);
        if (drift > 0) {
            if (0.62831843f > SHEN_FABS(steeringAngle))
                drift -= 16;
            else
                drift -= 2;
            if (drift < 0)
                drift = 0;
        } else if (drift < 0) {
            if (0.62831843f > SHEN_FABS(steeringAngle))
                drift += 16;
            else
                drift += 2;
            if (drift > 0)
                drift = 0;
        }
    } else {
        const float intensity = ((g_fbggGauge - 0.925925f) / 0.5740751f * 0.7f + 0.3f) * ((float)drift / 256.0f * 0.8f + 0.2f) * 127.0f;
        const int32_t driftPitch = (int32_t)SHEN_FABS(intensity);
        sondExecuteAICACommand(kAicaEnvSetVolume, work->driftSoundBank, 127);
        sondExecuteAICACommand(0xa6U, work->driftSoundBank, driftPitch);
        if (0.0f > steeringAngle && drift > -249) {
            if (drift > 0)
                drift -= 16;
            else
                drift -= input->triggers[0] / 32;
        } else if (steeringAngle > 0.0f && drift < 249) {
            if (drift < 0)
                drift += 16;
            else
                drift += input->triggers[0] / 32;
        }
    }
    if (drift != 0) {
        lateralActive = true;
        lateral = ((g_fbggGauge - 0.925925f) / 0.5740751f * 0.8f + 0.2f) * ((float)drift / 256.0f) * 0.75f;
    } else {
        lateralActive = false;
    }

    if (!(0.2f > SHEN_FABS(steeringAngle)) && 0.1f > SHEN_FABS(targetDelta) && 0.06f > SHEN_FABS(velocity) && (input->held & 0x80U) == 0) {
        if (0.0f > steeringAngle) {
            if (weave > 0)
                weave = 0;
            weave -= 64;
        } else {
            if (weave < 0)
                weave = 0;
            weave += 64;
        }
    } else if (weave > 0) {
        weave -= 64;
    } else if (weave < 0) {
        weave += 64;
    }
    if (weave > 256)
        weave = 256;
    else if (weave < -256)
        weave = -256;

    if (0.01f > SHEN_FABS(target)) {
        g_fbggLeanAngle = 0.0f;
    } else if (!stalled) {
        float byTurn = g_fbggGauge * g_fbggGauge / (tanf(SHEN_FABS(target)) * 0.01088889f);
        const float byGauge = g_fbggGauge / 0.07f;
        if (byGauge > byTurn)
            byTurn = byGauge;
        lean = ComputeLeanAngleFromTurnDemand(byTurn);
        if (0.0f > steeringAngle)
            g_fbggLeanAngle = -lean;
        else
            g_fbggLeanAngle = lean;
    } else {
        g_fbggLeanAngle = 0.0f;
        ComputeLeanAngleFromTurnDemand(g_fbggGauge * g_fbggGauge / 0.008929934f);
    }
    if (0.0001f > SHEN_FABS(g_fbggLeanAngle)) {
        g_fbggLeanAngle = 0.0f;
        straight = true;
    } else {
        straight = false;
    }
    g_fbggLeanAngle *= 2.0f;
    if (-1.4f > g_fbggLeanAngle)
        g_fbggLeanAngle = -1.4f;
    if (g_fbggLeanAngle > 1.4f)
        g_fbggLeanAngle = 1.4f;

    headingSine = SinFixed(g_fbggRideHeading);
    headingCosine = CosFixed(g_fbggRideHeading);
    leanSine = SHEN_SIN(g_fbggLeanAngle);
    leanCosine = SHEN_COS(g_fbggLeanAngle);
    CHAR_GetLocalPosition(g_pTempFBGGChara, &position);
    steer = FBGG_FIXED16(steeringAngle);
    roll = &euler.z;
    if (!straight && !stalled) {
        float centreX, centreZ, dx, dz;
        float turnSine, turnCosine;
        if (g_fbggLeanAngle > 0.0f) {
            float radius = ((1.0f - leanCosine) * 0.3520652f + leanCosine) / leanSine * 1.7795f;
            radius *= 1.0f - SinFixed(weave * 64) * 0.3f;
            turnAngle = g_fbggGauge / radius;
            g_fbggRideHeading = FBGG_ADD_HEADING(FBGG_FIXED16(turnAngle));
            turnSine = SHEN_SIN(turnAngle);
            turnCosine = SHEN_COS(turnAngle);
            centreZ = -(headingSine * radius);
            centreX = headingCosine * radius;
            if (lateralActive) {
                const float rimZ = (-radius - lateral) * headingSine;
                const float rimX = (radius + lateral) * headingCosine;
                dz = rimZ * turnCosine - rimX * turnSine;
                dx = rimX * turnCosine + rimZ * turnSine;
            } else {
                dz = centreZ;
                dz *= turnCosine;
                dz -= centreX * turnSine;
                dx = centreX;
                dx *= turnCosine;
                dx += centreZ * turnSine;
            }
        } else {
            float radius = ((1.0f - leanCosine) * 0.3520652f + leanCosine) / -leanSine * 1.7795f;
            radius *= SinFixed(weave * 64) * 0.3f + 1.0f;
            turnAngle = -g_fbggGauge / radius;
            g_fbggRideHeading = FBGG_ADD_HEADING(FBGG_FIXED16(turnAngle));
            turnSine = SHEN_SIN(turnAngle);
            turnCosine = SHEN_COS(turnAngle);
            centreZ = headingSine * radius;
            centreX = -(headingCosine * radius);
            if (lateralActive) {
                const float rimZ = (radius - lateral) * headingSine;
                const float rimX = (lateral - radius) * headingCosine;
                dz = rimZ * turnCosine - rimX * turnSine;
                dx = rimX * turnCosine + rimZ * turnSine;
            } else {
                dz = centreZ;
                dz *= turnCosine;
                dz -= centreX * turnSine;
                dx = centreX;
                dx *= turnCosine;
                dx += centreZ * turnSine;
            }
        }
        dx -= centreX;
        dz -= centreZ;
        *roll = steer;
        position.x += dx;
        position.z += dz;
    } else if (!stalled) {
        turnAngle = 0.0f;
        if (lateralActive) {
            position.z += -(headingCosine * g_fbggGauge) - headingSine * lateral;
            position.x += headingCosine * lateral - headingSine * g_fbggGauge;
        } else {
            position.z += -(headingCosine * g_fbggGauge);
            position.x += -(headingSine * g_fbggGauge);
        }
        *roll = steer;
    } else {
        *roll = 0;
        turnAngle = 0.0f;
    }

    if (-1.7320508f > tangent) {
        g_fbggRideHeading = FBGG_ADD_HEADING(0xd556 - ArcTanFixed(tangent));
        tangent = -1.7320508f;
    }
    if (tangent > 1.7320508f) {
        g_fbggRideHeading = FBGG_ADD_HEADING(0x2aaa - ArcTanFixed(tangent));
        tangent = 1.7320508f;
    }
    work->roadEdgeContact = 0;
    if (!stalled && segmentIndex != -1) {
        CHAR_GetLocalPosition(g_pTempFBGGChara, &offset);
        if (SnapPointToSegment(segmentIndex, &position, &offset, g_fbggRideHeading, previousHeading, *roll, previousSteer, &unused, &side)) {
            if (g_fbggGauge > 0.37037f)
                g_fbggGauge = g_fbggGauge - work->gaugeDecay;
            if (segmentIndex < 142 || (segmentIndex == 142 && 0.8f > segmentFraction)) {
                sondExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeSoundBank, 127);
                sondExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeLateSoundBank, 0);
                sondExecuteAICACommand(0xa6U, work->edgeScrapeSoundBank, (int32_t)((g_fbggGauge - 0.37f) * 112.389f));
            } else {
                sondExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeSoundBank, 0);
                sondExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeLateSoundBank, 127);
                sondExecuteAICACommand(0xa6U, work->edgeScrapeLateSoundBank, (int32_t)((g_fbggGauge - 0.37f) * 56.637001f + 64.0f));
            }
            if (SHEN_FABS(tangent) > 0.1f)
                g_fbggRideHeading = FBGG_ADD_HEADING(-ArcTanFixed(tangent * 0.2f));
            work->roadEdgeContact = 1;
            UpdateMotorcycleAttachmentTarget(work, &position, segmentIndex, side);
            if (work->roadEdgeContactDebounce == 0) {
                ++g_playerStats.pages.motorcycleRoadEdgeHitCount;
                ++work->roadEdgeContactDebounce;
            } else if (work->roadEdgeContactDebounce < 5) {
                ++work->roadEdgeContactDebounce;
            }
        } else {
            FBGG_RELEASE_ROAD_EDGE(work);
        }
    } else {
        FBGG_RELEASE_ROAD_EDGE(work);
    }

#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (g_framePresentationPermission >= 0) {
        const float smoothing = g_framePresentationPermission != 0 ? 1.1875f : 0.0625f;
        g_fbggSmoothedPosition.x = g_fbggSmoothedPosition.x + (position.x - g_fbggSmoothedPosition.x) * smoothing;
        g_fbggSmoothedPosition.y = g_fbggSmoothedPosition.y + (position.y - g_fbggSmoothedPosition.y) * smoothing;
        g_fbggSmoothedPosition.z = g_fbggSmoothedPosition.z + (position.z - g_fbggSmoothedPosition.z) * smoothing;
        position = g_fbggSmoothedPosition;
    }
#endif
    FindSegmentContainingPoint(&segmentIndex, &bestSegment, &position);
    segmentFraction = ProjectPointOntoSegmentPairXZ(segmentIndex, &position);
    SampleRoadHeight(segmentIndex, segmentFraction, &position);
    position.y += 0.05f;
    g_motnCameraFollowAngle = FBGG_FIXED16(turnAngle);
    pitch = &euler.x;
    *pitch = ComputeMotorcyclePitch(&position, g_fbggRideHeading, -1.153f, 0.6265f, segmentIndex, segmentFraction, tangent);
    euler.y = g_fbggRideHeading;
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (g_framePresentationPermission >= 0) {
        const float smoothing = g_framePresentationPermission != 0 ? 1.1875f : 0.0625f;
        FBGGSignExtendEuler(&euler);
        g_fbggSmoothedEuler.x += (int32_t)((float)(*pitch - g_fbggSmoothedEuler.x) * smoothing);
        g_fbggSmoothedEuler.y += (int32_t)((float)(euler.y - g_fbggSmoothedEuler.y) * smoothing);
        g_fbggSmoothedEuler.z += (int32_t)((float)(*roll - g_fbggSmoothedEuler.z) * smoothing);
        FBGGSignExtendEuler(&g_fbggSmoothedEuler);
        *pitch = g_fbggSmoothedEuler.x;
        euler.y = g_fbggSmoothedEuler.y;
        *roll = g_fbggSmoothedEuler.z;
    }
#endif

    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(euler.y);
    Matrix4x4_RotateAroundX_Wrapper(*pitch);
    Matrix4x4_RotateAroundZ_Wrapper(*roll);
    GetMatrix(&matrix);
    Matrix4x4_ExtractEulerAngles(&matrix, &rotation);
    CHAR_SetLocalRotation(g_pTempFBGGChara, &rotation);
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(euler.y);
    Matrix4x4_RotateAroundX_Wrapper(*pitch);
    GetMatrix(&matrix);
    Matrix4x4_ExtractEulerAngles(&matrix, &rotation);
    CHAR_SetLocalRotation(rider, &rotation);
    work->shadowProxyRotation.x = rotation.x;
    work->shadowProxyRotation.y = rotation.y;
    work->shadowProxyRotation.z = rotation.z;
    offset.x = -(SHEN_SIN(steeringAngle) * 1.08f);
    offset.y = 0.0f;
    offset.z = 0.2f;
    Matrix4x4_TransformPoint(&offset, &offset);
    offset.x += position.x;
    offset.y += position.y;
    offset.z += position.z;
    CHAR_SetLocalPosition(rider, &offset);
    offset.x = -(SHEN_SIN(steeringAngle) * 0.3f) + (lateralActive ? lateral : 0.0f);
    offset.y = 0.0f;
    offset.z = -g_fbggGauge;
    Matrix4x4_TransformPoint(&offset, &offset);
    work->shadowProxyPosition.x = offset.x + position.x;
    work->shadowProxyPosition.y = offset.y + position.y;
    work->shadowProxyPosition.z = offset.z + position.z;
    Matrix4x4_Pop(1);
    position.y += SinFixed((work->speedTier + 1) * g_vehicleRideFrameCount << 13) * g_fbggGauge * 0.004f;
    CHAR_SetLocalPosition(g_pTempFBGGChara, &position);
    VEHI_SetHandlebarYaw(g_fbggBikeModel, FBGG_FIXED16(g_fbggLeanAngle));
    if (0.01f > SHEN_FABS(steeringAngle)) {
        MOTI_SetPendingAnimation(motion, 21014);
    } else {
        if (0.0f > steeringAngle)
            motion->motionFlags |= 0x80U;
        else
            motion->motionFlags &= ~0x80U;
        MOTI_SetPendingAnimation(motion, 21015);
        motion->forcedFrameTime = SHEN_FMA(-SHEN_FABS(steeringAngle), 58.569f, 95.0f);
    }
    AdvanceAlongSegment(segmentIndex, segmentFraction, &position);
    CHAR_GetLocalPosition(rider, &offset);
    position.y = offset.y - 20.0f;
    MOTM_SetWorldTarget(rider, 6, &position);
    position.x = SHEN_SIN(steeringAngle) * 1.08f;
    position.y = -0.04f;
    position.z = -0.2f;
    rotation.y = 0;
    rotation.x = 0;
    rotation.z = *roll;
    offset.z = 0.0f;
    offset.y = 0.0f;
    offset.x = 0.0f;
    if (BuildMOTNNodeWorldTransforms(g_fbggBikeModel, &position, &rotation, offset, 0.0f)) {
        MOTM_SetLocalTarget(rider, 17, VEHI_GetAnkleTarget(0));
        MOTM_SetLocalTarget(rider, 11, VEHI_GetAnkleTarget(1));
    }

    enginePitch = FBGG_UpdateSpeedTier(work);
    if (segmentIndex < 142 || (segmentIndex == 142 && 0.8f > segmentFraction)) {
        sondExecuteAICACommand(kAicaEnvSetVolume, work->engineSoundBank, 127);
        engineEffect = -64;
    } else {
        sondExecuteAICACommand(kAicaEnvSetVolume, work->engineSoundBank, 110);
        engineEffect = 63;
    }
    sondExecuteAICACommand(0x40a5U, work->engineSoundBank, engineEffect);
    sondExecuteAICACommand(0xa6U, work->engineSoundBank, enginePitch);
    UpdateMotorcyclePose(work);
    work->roadSegmentIndex = segmentIndex;
    work->steeringAngle = steeringAngle;
    work->steeringVelocity = velocity;
    work->previousSteeringTarget = target;
    work->driftAccumulator = drift;
    work->weaveAccumulator = weave;
    ++g_vehicleRideFrameCount;
    if (g_entryPoint != 2U)
        ++g_playerStats.pages.motorcycleRideFrameCountTotal;
}

#undef FBGG_RELEASE_ROAD_EDGE
#undef FBGG_ANGLES
#undef FBGG_ADD_HEADING
#undef FBGG_FIXED16
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
uint32_t VEHI_GetRideFrameCount() {
    return g_vehicleRideFrameCount;
}
#endif

static void GetRoadCrossSection(int32_t segmentIndex, Vector3 *left, Vector3 *right);
static void GetSegmentBoundaries(int32_t segmentIndex, Vector3 *currentLeft, Vector3 *currentRight, Vector3 *nextLeft, Vector3 *nextRight);
static void GetSegmentCentreline(int32_t segmentIndex, Vector3 *start, Vector3 *direction);

static float CrossXZ(const Vector3 *point, const Vector3 *start, const Vector3 *end) {
    return (point->x - start->x) * (end->z - start->z) - (point->z - start->z) * (end->x - start->x);
}

static int32_t InsideSegmentEdge(float x, float z, float endX, float endZ, const Vector3 *point);
static int32_t MeasureSegmentEdge(float x, float z, float endX, float endZ, const Vector3 *point, float *cross);
static int32_t TestSegmentAndTrackNearestEdge(int32_t segmentIndex, const Vector3 *point, int32_t *bestSegment, float *bestSignedDistance);

static void FindSegmentContainingPoint(int32_t *segmentIndex, int32_t *bestSegment, const Vector3 *point) {
    int32_t lower;
    int32_t upper;
    float bestSignedDistance;
    *bestSegment = -1;
    bestSignedDistance = -99999.0f;
    if (*segmentIndex < 0 || *segmentIndex >= 274) {
        for (lower = 0; lower < 274; ++lower) {
            if (TestSegmentAndTrackNearestEdge(lower, point, bestSegment, &bestSignedDistance)) {
                *segmentIndex = lower;
                return;
            }
        }
        *segmentIndex = -1;
        return;
    }
    if (TestSegmentAndTrackNearestEdge(*segmentIndex, point, bestSegment, &bestSignedDistance))
        return;
    upper = lower = *segmentIndex;
    while (lower > 0 || upper < 273) {
        if (--lower < 0) {
            lower = 0;
        } else if (TestSegmentAndTrackNearestEdge(lower, point, bestSegment, &bestSignedDistance)) {
            *segmentIndex = lower;
            return;
        }
        if (++upper >= 274) {
            upper = 273;
        } else if (TestSegmentAndTrackNearestEdge(upper, point, bestSegment, &bestSignedDistance)) {
            *segmentIndex = upper;
            return;
        }
    }
    *segmentIndex = -1;
}

static int32_t TestSegmentAndTrackNearestEdge(int32_t segmentIndex, const Vector3 *point, int32_t *bestSegment, float *bestSignedDistance) {
    Vector3 currentLeft, nextLeft, currentRight, nextRight;
    float cross;
    GetSegmentBoundaries(segmentIndex, &currentLeft, &currentRight, &nextLeft, &nextRight);
    if (nextLeft.x > kMissingSample) {
        if (!InsideSegmentEdge(currentLeft.x, currentLeft.z, currentRight.x, currentRight.z, point) ||
            !InsideSegmentEdge(nextRight.x, nextRight.z, currentLeft.x, currentLeft.z, point))
            return 0;
        if (!MeasureSegmentEdge(currentRight.x, currentRight.z, nextRight.x, nextRight.z, point, &cross)) {
            if (cross > *bestSignedDistance) {
                *bestSignedDistance = cross;
                *bestSegment = segmentIndex;
            }
            return 0;
        }
        return 1;
    }
    if (nextRight.x > kMissingSample) {
        if (!InsideSegmentEdge(currentLeft.x, currentLeft.z, currentRight.x, currentRight.z, point) ||
            !InsideSegmentEdge(currentRight.x, currentRight.z, nextLeft.x, nextLeft.z, point))
            return 0;
        if (!MeasureSegmentEdge(nextLeft.x, nextLeft.z, currentLeft.x, currentLeft.z, point, &cross)) {
            if (cross > *bestSignedDistance) {
                *bestSignedDistance = cross;
                *bestSegment = segmentIndex;
            }
            return 0;
        }
        return 1;
    }
    if (!InsideSegmentEdge(currentLeft.x, currentLeft.z, currentRight.x, currentRight.z, point) ||
        !InsideSegmentEdge(nextRight.x, nextRight.z, nextLeft.x, nextLeft.z, point))
        return 0;
#if defined(SHENMUE_S1_SHC)
    if (MeasureSegmentEdge(currentRight.x, currentRight.z, nextRight.x, nextRight.z, point, &cross) &&
        MeasureSegmentEdge(nextLeft.x, nextLeft.z, currentLeft.x, currentLeft.z, point, &cross))
        return 1;
    if (cross > *bestSignedDistance) {
        *bestSignedDistance = cross;
        *bestSegment = segmentIndex;
    }
    return 0;
#else
    if (!MeasureSegmentEdge(currentRight.x, currentRight.z, nextRight.x, nextRight.z, point, &cross)) {
        if (cross > *bestSignedDistance) {
            *bestSignedDistance = cross;
            *bestSegment = segmentIndex;
        }
        return 0;
    }
    if (!MeasureSegmentEdge(nextLeft.x, nextLeft.z, currentLeft.x, currentLeft.z, point, &cross)) {
        if (cross > *bestSignedDistance) {
            *bestSignedDistance = cross;
            *bestSegment = segmentIndex;
        }
        return 0;
    }
    return 1;
#endif
}

static int32_t InsideSegmentEdge(float x, float z, float endX, float endZ, const Vector3 *point) {
#if defined(SHENMUE_S1_SHC)
    endZ -= z;
    endX -= x;
    z = point->z - z;
    x = point->x - x;
    endZ *= x;
    endX *= z;
    if (0.0f > endZ - endX)
#else
    if ((point->x - x) * (endZ - z) - (point->z - z) * (endX - x) < 0.0f)
#endif
        return 0;
    return 1;
}

static int32_t MeasureSegmentEdge(float x, float z, float endX, float endZ, const Vector3 *point, float *cross) {
#if defined(SHENMUE_S1_SHC)
    endZ -= z;
    endX -= x;
    z = point->z - z;
    x = point->x - x;
    *cross = endZ * x - endX * z;
    if (0.0f > *cross) {
        *cross /= SHEN_SQRT(endZ * endZ + endX * endX);
#else
    const float dx = endX - x;
    const float dz = endZ - z;
    *cross = (point->x - x) * dz - (point->z - z) * dx;
    if (*cross < 0.0f) {
        *cross /= SHEN_SQRT(dx * dx + dz * dz);
#endif
        return 0;
    }
    return 1;
}

static float TransformParam2D(float dz, float dx, float nextDz, float nextDx, float pointZ, float pointX);

static float ProjectPointOntoSegmentPairXZ(int32_t segmentIndex, const Vector3 *point) {
    float dz;
    float dx;
    float nextDx;
    float nextDz;
    float denominator;
    float nextConstant;
    float currentConstant;
    float intersectionX;
    float intersectionZ;
    Vector3 currentLeft, nextLeft, currentRight, nextRight;
    GetSegmentBoundaries(segmentIndex, &currentLeft, &currentRight, &nextLeft, &nextRight);
    dz = currentRight.z - currentLeft.z;
    dx = currentRight.x - currentLeft.x;
#if defined(SHENMUE_S1_SHC)
    if (nextLeft.x > 99999.0f) {
        nextDz = nextRight.z - currentLeft.z;
        nextDx = nextRight.x - currentLeft.x;
        return TransformParam2D(dz, dx, nextDz, nextDx, point->z - currentLeft.z, point->x - currentLeft.x);
    }
    if (nextRight.x > 99999.0f) {
        nextDz = currentRight.z - nextLeft.z;
        nextDx = currentRight.x - nextLeft.x;
        return TransformParam2D(dz, dx, nextDz, nextDx, currentRight.z - point->z, currentRight.x - point->x);
    }
    nextDz = nextRight.z - nextLeft.z;
    nextDx = nextRight.x - nextLeft.x;
    denominator = dz * nextDx - dx * nextDz;
    if (SHEN_FABS(denominator) < 0.0001f) {
        return (dz * (point->x - currentLeft.x) - dx * (point->z - currentLeft.z)) /
            (dz * (nextLeft.x - currentLeft.x) - dx * (nextLeft.z - currentLeft.z));
    }
    nextConstant = nextDx * nextLeft.z - nextDz * nextLeft.x;
    currentConstant = dx * currentLeft.z - dz * currentLeft.x;
    intersectionZ = (dz * nextConstant - nextDz * currentConstant) / denominator;
    intersectionX = (dx * nextConstant - nextDx * currentConstant) / denominator;
#else
    if (nextLeft.x > kMissingSample) {
        const float pointX = point->x - currentLeft.x;
        const float pointZ = point->z - currentLeft.z;
        const float nextX = nextRight.x - currentLeft.x;
        const float nextZ = nextRight.z - currentLeft.z;
        return ((dz * pointX - pointZ * dx) / (pointZ * dz + dx * pointX)) / ((nextX * dz - nextZ * dx) / (nextX * dx + nextZ * dz));
    }
    if (nextRight.x > kMissingSample) {
        const float pointX = currentRight.x - point->x;
        const float pointZ = currentRight.z - point->z;
        const float nextX = currentRight.x - nextLeft.x;
        const float nextZ = currentRight.z - nextLeft.z;
        return ((pointX * dz - pointZ * dx) / (pointX * dx + pointZ * dz)) / ((nextX * dz - nextZ * dx) / (nextX * dx + nextZ * dz));
    }
    nextDx = nextRight.x - nextLeft.x;
    nextDz = nextRight.z - nextLeft.z;
    denominator = nextDx * dz - nextDz * dx;
    if (SHEN_FABS(denominator) < 0.0001f) {
        return ((point->x - currentLeft.x) * dz - (point->z - currentLeft.z) * dx) / ((nextLeft.x - currentLeft.x) * dz - (nextLeft.z - currentLeft.z) * dx);
    }
    nextConstant = nextLeft.z * nextDx - nextDz * nextLeft.x;
    currentConstant = dx * currentLeft.z - currentLeft.x * dz;
    intersectionX = (nextConstant * dx - currentConstant * nextDx) / denominator;
    intersectionZ = (nextConstant * dz - currentConstant * nextDz) / denominator;
#endif
    if (0.0f > denominator)
        return TransformParam2D(dz, dx, nextDz, nextDx, intersectionZ - point->z, intersectionX - point->x);
    return TransformParam2D(dz, dx, nextDz, nextDx, point->z - intersectionZ, point->x - intersectionX);
}

static float TransformParam2D(float dz, float dx, float nextDz, float nextDx, float pointZ, float pointX) {
#if defined(SHENMUE_S1_SHC)
    const float numerator = dz * nextDx - dx * nextDz;
    const float denominator = dz * nextDz + dx * nextDx;
    const float pointNumerator = dz * pointX - dx * pointZ;
    const float pointDenominator = dz * pointZ + dx * pointX;
    return (pointNumerator / pointDenominator) / (numerator / denominator);
#else
    return ((dz * pointX - dx * pointZ) / (dz * pointZ + dx * pointX)) / ((dz * nextDx - dx * nextDz) / (dz * nextDz + dx * nextDx));
#endif
}

#if defined(SHENMUE_S1_SHC)
#include <mathf.h>
#endif

static float GetSegmentRelativeHeadingTangent(int32_t segmentIndex) {
    float sine;
    float cosine;
    Vector3 start, direction;
    GetSegmentCentreline(segmentIndex, &start, &direction);
#if defined(SHENMUE_S1_SHC)
    sine = SinFixed(g_fbggRideHeading);
    cosine = CosFixed(g_fbggRideHeading);
    {
        float dx = -(direction.z * sine) + direction.x * cosine;
        float dz = -(direction.z * cosine);
        dz = dz - direction.x * sine;
        return dx / dz;
    }
#else
    sine = sin_fixed16(((int16_t)(g_fbggRideHeading)));
    cosine = CosineFixed16(g_fbggRideHeading);
    return (direction.x * cosine - direction.z * sine) / (-(direction.z * cosine) - direction.x * sine);
#endif
}

static float GetSegmentLength(int32_t segmentIndex);

static int32_t GetSegmentHeadingAngle(int32_t segmentIndex) {
    Vector3 start, direction;
    GetSegmentCentreline(segmentIndex, &start, &direction);
#if defined(SHENMUE_S1_SHC)
    return (int32_t)ArcTan2Fixed(-direction.x, -direction.z);
#else
    return atan2_fixed16(-direction.x, -direction.z);
#endif
}

static float EvalRoadHeightCubic(float t, float heights[4], int32_t segmentIndex, int32_t start, int32_t end);
static float EvalRoadHeightCubicSlope(float t, const float heights[4], int32_t segmentIndex, int32_t start, int32_t end);

#if defined(SHENMUE_S1_SHC)
int32_t FBGG_GetCameraFollowAngle() {
    return g_motnCameraFollowAngle;
}

float vehiGetGauge() {
    return g_fbggGauge * 108.0f;
}

static float GetSegmentPitchFromHeights(int32_t segmentIndex, float t);

static int32_t ComputeMotorcyclePitch(
    const Vector3 *position, int32_t heading, float frontOffset, float rearOffset, int32_t segmentIndex, float t, float tangent) {
    Vector3 offset, front, rear;
    float segmentPitch;
    float frontT, rearT;
    int32_t bestSegment;
    int32_t frontSegment, rearSegment;
    segmentPitch = GetSegmentPitchFromHeights(segmentIndex, t);
    PushUnitMatrix();
    TranslateVector(position);
    Matrix4x4_RotateAroundY_Wrapper(heading - ((int32_t)(tangent * 10430.378f) & 0xffff));
    Matrix4x4_RotateAroundX_Wrapper((int32_t)(segmentPitch * 10430.378f) & 0xffff);
    Matrix4x4_RotateAroundY_Wrapper((int32_t)(tangent * 10430.378f) & 0xffff);
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = frontOffset;
    Matrix4x4_TransformPoint(&offset, &front);
    offset.z = rearOffset;
    Matrix4x4_TransformPoint(&offset, &rear);
    Matrix4x4_Pop(1);
    frontSegment = rearSegment = segmentIndex;
    FindSegmentContainingPoint(&frontSegment, &bestSegment, &front);
    if (frontSegment == -1)
        frontSegment = bestSegment;
    FindSegmentContainingPoint(&rearSegment, &bestSegment, &rear);
    if (rearSegment == -1)
        rearSegment = bestSegment;
    frontT = ProjectPointOntoSegmentPairXZ(frontSegment, &front);
    rearT = ProjectPointOntoSegmentPairXZ(rearSegment, &rear);
    SampleRoadHeight(frontSegment, frontT, &front);
    SampleRoadHeight(rearSegment, rearT, &rear);
    return (int32_t)ArcTan2Fixed(front.y - rear.y, rearOffset - frontOffset);
}

#define FBGG_SAMPLE_HEIGHT(index, slot) \
    do { \
        GetRoadCrossSection((index), &left, &right); \
        heights[slot] = (left.y + right.y) * 0.5f; \
    } while (0)

static void SampleRoadHeight(int32_t segmentIndex, float t, Vector3 *output) {
    Vector3 left, right;
    float heights[4];
    const FBGGSegmentHeightRange *range = g_fbggSegmentHeightRanges;
    int32_t start, end;
    for (;;) {
        if (segmentIndex < range->start) {
            output->y = range->baseHeight;
            break;
        }
        if (segmentIndex <= range->end) {
            start = range->start;
            end = range->end;
            if (segmentIndex == start) {
                FBGG_SAMPLE_HEIGHT(segmentIndex, 0);
                FBGG_SAMPLE_HEIGHT(segmentIndex + 1, 1);
                FBGG_SAMPLE_HEIGHT(segmentIndex + 2, 2);
            } else if (segmentIndex == end) {
                FBGG_SAMPLE_HEIGHT(segmentIndex - 1, 1);
                FBGG_SAMPLE_HEIGHT(segmentIndex, 2);
                FBGG_SAMPLE_HEIGHT(segmentIndex + 1, 3);
            } else {
                FBGG_SAMPLE_HEIGHT(segmentIndex - 1, 0);
                FBGG_SAMPLE_HEIGHT(segmentIndex, 1);
                FBGG_SAMPLE_HEIGHT(segmentIndex + 1, 2);
                FBGG_SAMPLE_HEIGHT(segmentIndex + 2, 3);
            }
            output->y = EvalRoadHeightCubic(t, heights, segmentIndex, start, end);
            break;
        }
        ++range;
    }
}

static void FBGGLinearRoadHeight(int32_t segmentIndex, float t, Vector3 *output) {
    Vector3 currentLeft, nextLeft, currentRight, nextRight;
    GetSegmentBoundaries(segmentIndex, &currentLeft, &currentRight, &nextLeft, &nextRight);
    output->y = ((nextLeft.y + nextRight.y - currentLeft.y - currentRight.y) * t) * 0.5f + (currentRight.y + currentLeft.y) * 0.5f;
}

static float GetSegmentPitchFromHeights(int32_t segmentIndex, float t) {
    Vector3 left, right;
    float heights[4];
    float dx, dz;
    float slope;
    float pitch;
    const FBGGSegmentHeightRange *range = g_fbggSegmentHeightRanges;
    for (;;) {
        if (segmentIndex < range->start) {
            pitch = 0.0f;
            break;
        }
        if (segmentIndex <= range->end) {
            int32_t start = range->start;
            int32_t end = range->end;
            if (segmentIndex == start) {
                FBGG_SAMPLE_HEIGHT(segmentIndex, 0);
                dz = (left.z + right.z) * 0.5f;
                dx = (left.x + right.x) * 0.5f;
                FBGG_SAMPLE_HEIGHT(segmentIndex + 1, 1);
                dz = (left.z + right.z) * 0.5f - dz;
                dx = (left.x + right.x) * 0.5f - dx;
                FBGG_SAMPLE_HEIGHT(segmentIndex + 2, 2);
            } else if (segmentIndex == end) {
                FBGG_SAMPLE_HEIGHT(segmentIndex - 1, 1);
                FBGG_SAMPLE_HEIGHT(segmentIndex, 2);
                dz = (left.z + right.z) * 0.5f;
                dx = (left.x + right.x) * 0.5f;
                FBGG_SAMPLE_HEIGHT(segmentIndex + 1, 3);
                dz = (left.z + right.z) * 0.5f - dz;
                dx = (left.x + right.x) * 0.5f - dx;
            } else {
                FBGG_SAMPLE_HEIGHT(segmentIndex - 1, 0);
                FBGG_SAMPLE_HEIGHT(segmentIndex, 1);
                dz = (left.z + right.z) * 0.5f;
                dx = (left.x + right.x) * 0.5f;
                FBGG_SAMPLE_HEIGHT(segmentIndex + 1, 2);
                dz = (left.z + right.z) * 0.5f - dz;
                dx = (left.x + right.x) * 0.5f - dx;
                FBGG_SAMPLE_HEIGHT(segmentIndex + 2, 3);
            }
            slope = EvalRoadHeightCubicSlope(t, heights, segmentIndex, start, end);
            pitch = SHEN_ATAN2(slope, SHEN_SQRT(dz * dz + dx * dx));
            break;
        }
        ++range;
    }
    return pitch;
}

#undef FBGG_SAMPLE_HEIGHT
#else
static float RoadCentreHeight(int32_t segmentIndex) {
    Vector3 left, right;
    GetRoadCrossSection(segmentIndex, &left, &right);
    return (right.y + left.y) * 0.5f;
}

static const FBGGSegmentHeightRange *FindSegmentHeightRange(int32_t segmentIndex) {
    const FBGGSegmentHeightRange *range = g_fbggSegmentHeightRanges;
    if (segmentIndex < 8)
        return nullptr;
    while (segmentIndex > range->end) {
        ++range;
        if (segmentIndex < range->start)
            return nullptr;
    }
    return range;
}

static void GatherRoadCentreHeights(int32_t segmentIndex, const FBGGSegmentHeightRange *range, float heights[4]) {
    if (segmentIndex == range->start) {
        heights[0] = RoadCentreHeight(segmentIndex);
        heights[1] = RoadCentreHeight(segmentIndex + 1);
        heights[2] = RoadCentreHeight(segmentIndex + 2);
    } else if (segmentIndex == range->end) {
        heights[1] = RoadCentreHeight(segmentIndex - 1);
        heights[2] = RoadCentreHeight(segmentIndex);
        heights[3] = RoadCentreHeight(segmentIndex + 1);
    } else {
        heights[0] = RoadCentreHeight(segmentIndex - 1);
        heights[1] = RoadCentreHeight(segmentIndex);
        heights[2] = RoadCentreHeight(segmentIndex + 1);
        heights[3] = RoadCentreHeight(segmentIndex + 2);
    }
}

static void SampleRoadHeight(int32_t segmentIndex, float t, Vector3 *output) {
    const FBGGSegmentHeightRange *range = g_fbggSegmentHeightRanges;
    if (segmentIndex >= 8) {
        float heights[4] = SHEN_ZERO;
        while (segmentIndex > range->end) {
            ++range;
            if (segmentIndex < range->start) {
                output->y = range->baseHeight;
                return;
            }
        }
        GatherRoadCentreHeights(segmentIndex, range, heights);
        output->y = EvalRoadHeightCubic(t, heights, segmentIndex, range->start, range->end);
        return;
    }
    output->y = range->baseHeight;
}

static float GetSegmentPitchFromHeights(int32_t segmentIndex, float t) {
    Vector3 currentLeft, currentRight, nextLeft, nextRight;
    float dx;
    float dz;
    float slope;
    const FBGGSegmentHeightRange *const range = FindSegmentHeightRange(segmentIndex);
    float heights[4] = SHEN_ZERO;
    if (!range)
        return 0.0f;
    GatherRoadCentreHeights(segmentIndex, range, heights);
    GetRoadCrossSection(segmentIndex, &currentLeft, &currentRight);
    GetRoadCrossSection(segmentIndex + 1, &nextLeft, &nextRight);
    dx = (nextRight.x + nextLeft.x) * 0.5f - (currentRight.x + currentLeft.x) * 0.5f;
    dz = (nextRight.z + nextLeft.z) * 0.5f - (currentRight.z + currentLeft.z) * 0.5f;
    slope = EvalRoadHeightCubicSlope(t, heights, segmentIndex, range->start, range->end);
    return SHEN_ATAN2(slope, SHEN_SQRT(dx * dx + dz * dz));
}
#endif

#if !defined(SHENMUE_S1_SHC)
static int32_t ComputeMotorcyclePitch(const Vector3 *position, float frontOffset, float rearOffset, int32_t segmentIndex, float t, float tangent) {
    int32_t tangentAngle;
    Vector3 front;
    Vector3 rear;
    int32_t bestSegment;
    int32_t frontSegment;
    int32_t rearSegment;
    float rearT;
    float frontT;
    const float segmentPitch = GetSegmentPitchFromHeights(segmentIndex, t);
    FBGGPushMatrix();
    Matrix4x4_preTranslate(position->x, position->y, position->z);
    tangentAngle = RadiansToFixed16(tangent);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(g_fbggRideHeading - tangentAngle)));
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(RadiansToFixed16(segmentPitch))));
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(tangentAngle)));
    memset(&(front), 0, sizeof(front));
    memset(&(rear), 0, sizeof(rear));
    {
        Vector3 input;
        input.x = 0.0f;
        input.y = 0.0f;
        input.z = frontOffset;
        Matrix4x4_TransformPoint(&input, &(front));
    }
    {
        Vector3 input;
        input.x = 0.0f;
        input.y = 0.0f;
        input.z = rearOffset;
        Matrix4x4_TransformPoint(&input, &(rear));
    }
    Matrix4x4_Pop(1);
    frontSegment = segmentIndex;
    FindSegmentContainingPoint(&frontSegment, &bestSegment, &front);
    if (frontSegment == -1)
        frontSegment = bestSegment;
    rearSegment = segmentIndex;
    FindSegmentContainingPoint(&rearSegment, &bestSegment, &rear);
    if (rearSegment == -1)
        rearSegment = bestSegment;
    rearT = ProjectPointOntoSegmentPairXZ(rearSegment, &rear);
    frontT = ProjectPointOntoSegmentPairXZ(frontSegment, &front);
    SampleRoadHeight(frontSegment, frontT, &(front));
    SampleRoadHeight(rearSegment, rearT, &(rear));
    return atan2_fixed16(front.y - rear.y, rearOffset - frontOffset);
}
#endif

static void GetRoadCrossSection(int32_t segmentIndex, Vector3 *left, Vector3 *right) {
    const FBGGRoadCrossSection *const roadSections = g_fbggRoadSections;
    left->x = roadSections[segmentIndex].left.x;
    left->y = roadSections[segmentIndex].left.y;
    left->z = roadSections[segmentIndex].left.z;
    right->x = roadSections[segmentIndex].right.x;
    right->y = roadSections[segmentIndex].right.y;
    right->z = roadSections[segmentIndex].right.z;
}

static void GetSegmentBoundaries(int32_t segmentIndex, Vector3 *currentLeft, Vector3 *currentRight, Vector3 *nextLeft, Vector3 *nextRight) {
    int32_t previous;
    GetRoadCrossSection(segmentIndex, currentLeft, currentRight);
    previous = segmentIndex - 1;
    while (currentLeft->x > kMissingSample) {
        GetRoadCrossSection(previous, nextLeft, nextRight);
        currentLeft->z = nextLeft->z;
        currentLeft->x = nextLeft->x;
        --previous;
    }
    previous = segmentIndex - 1;
    while (currentRight->x > kMissingSample) {
        GetRoadCrossSection(previous, nextLeft, nextRight);
        currentRight->z = nextRight->z;
        currentRight->x = nextRight->x;
        --previous;
    }
    GetRoadCrossSection(segmentIndex + 1, nextLeft, nextRight);
}

#if defined(SHENMUE_S1_SHC)
static int32_t CornerCrossesSegmentEdge(const Vector3 *a, const Vector3 *b, const Vector3 *c, const Vector3 *d, const Vector3 *point);

#define FBGG_TEST_EDGES(start, end) \
    do { \
        GetRoadCrossSection((start), &left, &right); \
        GetRoadCrossSection((end), &nextLeft, &nextRight); \
        outerStart.z = left.z - right.z + left.z; \
        outerStart.x = left.x - right.x + left.x; \
        outerEnd.z = nextLeft.z - nextRight.z + nextLeft.z; \
        outerEnd.x = nextLeft.x - nextRight.x + nextLeft.x; \
        segment = (start); \
        edge = 0; \
        if ((nextLeft.z - left.z) * forwardZ + (nextLeft.x - left.x) * forwardX > 0.0f) { \
            if (CornerCrossesSegmentEdge(&outerStart, &left, &nextLeft, &outerEnd, &frontLeft)) { \
                corner = 0; \
                hit = 1; \
            } \
        } else if (CornerCrossesSegmentEdge(&outerStart, &left, &nextLeft, &outerEnd, &frontRight)) { \
            corner = 1; \
            hit = 1; \
        } \
        outerStart.z = nextRight.z - nextLeft.z + nextRight.z; \
        outerStart.x = nextRight.x - nextLeft.x + nextRight.x; \
        outerEnd.z = right.z - left.z + right.z; \
        outerEnd.x = right.x - left.x + right.x; \
        if ((nextRight.z - right.z) * forwardZ + (nextRight.x - right.x) * forwardX > 0.0f) { \
            if (CornerCrossesSegmentEdge(&outerStart, &nextRight, &right, &outerEnd, &frontRight)) { \
                edge = 1; \
                corner = 1; \
                hit = 1; \
            } \
        } else if (CornerCrossesSegmentEdge(&outerStart, &nextRight, &right, &outerEnd, &frontLeft)) { \
            edge = 1; \
            corner = 0; \
            hit = 1; \
        } \
    } while (0)

static bool SnapPointToSegment(int32_t segmentIndex, Vector3 *candidate, const Vector3 *previous, int32_t heading, int32_t previousHeading,
    int32_t steer, int32_t previousSteer, int32_t *unused, int32_t *side) {
    Vector3 frontLeft, frontRight, previousLeft, previousRight;
    Vector3 left, nextLeft, right, nextRight, outerStart, outerEnd;
    float sine;
    float reach;
    float forwardX, forwardZ;
    float along;
    int32_t hit, corner, edge, segment;
    if (segmentIndex < 142)
        reach = 0.6f;
    else
        reach = 0.8f;
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    TranslateVector(previous);
    Matrix4x4_RotateAroundY_Wrapper(previousHeading);
    sine = SinFixed(previousSteer);
    if (sine > 0.0f)
        previousLeft.x = -0.5f - sine * reach;
    else
        previousLeft.x = -0.5f;
    previousLeft.y = 0.0f;
    previousLeft.z = -0.95649994f;
    Matrix4x4_TransformPoint(&previousLeft, &previousLeft);
    if (sine > 0.0f)
        previousRight.x = 0.5f;
    else
        previousRight.x = 0.5f - sine * reach;
    previousRight.y = 0.0f;
    previousRight.z = -0.95649994f;
    Matrix4x4_TransformPoint(&previousRight, &previousRight);
    UnitCurrentMatrix();
    TranslateVector(candidate);
    Matrix4x4_RotateAroundY_Wrapper(heading);
    sine = SinFixed(steer);
    if (sine > 0.0f)
        frontLeft.x = -0.5f - sine * 0.7f;
    else
        frontLeft.x = -0.5f;
    frontLeft.y = 0.0f;
    frontLeft.z = -0.95649994f;
    Matrix4x4_TransformPoint(&frontLeft, &frontLeft);
    if (sine > 0.0f)
        frontRight.x = 0.5f;
    else
        frontRight.x = 0.5f - sine * 0.7f;
    frontRight.y = 0.0f;
    frontRight.z = -0.95649994f;
    Matrix4x4_TransformPoint(&frontRight, &frontRight);
    Matrix4x4_Pop(1);

    hit = 0;
    forwardX = -SinFixed(g_fbggRideHeading);
    forwardZ = -CosFixed(g_fbggRideHeading);
    if (segmentIndex != 0) {
        FBGG_TEST_EDGES(segmentIndex - 1, segmentIndex);
    }
    if (!hit) {
        FBGG_TEST_EDGES(segmentIndex, segmentIndex + 1);
    }
    if (!hit && segmentIndex != 273) {
        FBGG_TEST_EDGES(segmentIndex + 1, segmentIndex + 2);
    }
    if (!hit)
        return false;
    GetRoadCrossSection(segment, &left, &right);
    GetRoadCrossSection(segment + 1, &nextLeft, &nextRight);
    if (edge == 1) {
        left.z = right.z;
        left.x = right.x;
        nextLeft.z = nextRight.z;
        nextLeft.x = nextRight.x;
    }
    if (corner == 1) {
        previousLeft.z = previousRight.z;
        previousLeft.x = previousRight.x;
        frontLeft.z = frontRight.z;
        frontLeft.x = frontRight.x;
    }
    nextRight.z = frontLeft.z - left.z;
    nextRight.x = frontLeft.x - left.x;
    nextLeft.z -= left.z;
    nextLeft.x -= left.x;
    along = nextLeft.z * nextRight.z + nextLeft.x * nextRight.x;
    if (along > nextLeft.z * nextLeft.z + nextLeft.x * nextLeft.x) {
        candidate->z += left.z + nextLeft.z - frontLeft.z;
        candidate->x += left.x + nextLeft.x - frontLeft.x;
    } else if (along < 0.0f) {
        candidate->z += left.z - frontLeft.z;
        candidate->x += left.x - frontLeft.x;
    } else {
        along /= nextLeft.z * nextLeft.z + nextLeft.x * nextLeft.x;
        candidate->z += left.z + nextLeft.z * along - frontLeft.z;
        candidate->x += left.x + nextLeft.x * along - frontLeft.x;
    }
    *side = edge;
    return true;
}

#undef FBGG_TEST_EDGES

static int32_t CornerCrossesSegmentEdge(const Vector3 *a, const Vector3 *b, const Vector3 *c, const Vector3 *d, const Vector3 *point) {
    Vector3 edge, offset;
    edge.z = b->z - a->z;
    edge.x = b->x - a->x;
    offset.z = point->z - a->z;
    offset.x = point->x - a->x;
    if (0.0f > edge.z * offset.x - edge.x * offset.z)
        return 0;
    edge.z = c->z - b->z;
    edge.x = c->x - b->x;
    offset.z = point->z - b->z;
    offset.x = point->x - b->x;
    if (0.0f > edge.z * offset.x - edge.x * offset.z)
        return 0;
    edge.z = d->z - c->z;
    edge.x = d->x - c->x;
    offset.z = point->z - c->z;
    offset.x = point->x - c->x;
    if (0.0f > edge.z * offset.x - edge.x * offset.z)
        return 0;
    return 1;
}
#else
static bool CornerCrossesSegmentEdge(
    SHEN_CREF(Vector3) corner, SHEN_CREF(Vector3) outerStart, SHEN_CREF(Vector3) edgeStart, SHEN_CREF(Vector3) edgeEnd, SHEN_CREF(Vector3) outerEnd) {
    return !(0.0f > CrossXZ(&corner, &outerStart, &edgeStart)) && !(0.0f > CrossXZ(&corner, &edgeStart, &edgeEnd)) && !(0.0f > CrossXZ(&corner, &edgeEnd, &outerEnd));
}

static Vector3 OuterSegmentPoint(const Vector3 *edge, const Vector3 *opposite) {
    Vector3 point;
    point.x = edge->x - (opposite->x - edge->x);
    point.y = 0.0f;
    point.z = edge->z - (opposite->z - edge->z);
    return point;
}

static bool SnapPointToSegment(int32_t segmentIndex, Vector3 *candidate, const Vector3 *previous, int32_t previousHeading, int32_t steer, int32_t *side) {
    float steerSine;
    float leftX;
    float rightX;
    float forwardX;
    float forwardZ;
    int32_t segment;
    const int32_t heading = g_fbggRideHeading;
    const FBGGRoadCrossSection *roadSections;
    Vector3 corners[2] = SHEN_ZERO;
    FBGGPushMatrix();
    Matrix4x4_preTranslate(previous->x, previous->y, previous->z);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(previousHeading)));
    FBGGResetMatrix();
    Matrix4x4_preTranslate(candidate->x, candidate->y, candidate->z);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(heading)));
    steerSine = sin_fixed16(((int16_t)(steer)));
    leftX = steerSine > 0.0f ? -0.5f - steerSine * 0.69999999f : -0.5f;
    rightX = steerSine > 0.0f ? 0.5f : 0.5f - steerSine * 0.69999999f;
    {
        Vector3 input;
        input.x = leftX;
        input.y = 0.0f;
        input.z = -0.95650005f;
        Matrix4x4_TransformPoint(&input, &(corners[0]));
    }
    {
        Vector3 input;
        input.x = rightX;
        input.y = 0.0f;
        input.z = -0.95650005f;
        Matrix4x4_TransformPoint(&input, &(corners[1]));
    }
    Matrix4x4_Pop(1);
    forwardX = -sin_fixed16(((int16_t)(heading)));
    forwardZ = -CosineFixed16(heading);
    roadSections = g_fbggRoadSections;
    for (segment = segmentIndex - 1; segment <= segmentIndex + 1; ++segment) {
        const FBGGRoadCrossSection *start;
        const FBGGRoadCrossSection *end;
        bool hit;
        int32_t hitSide;
        int32_t hitCorner;
        int32_t leftCorner;
        int32_t rightCorner;
        const Vector3 *edgeStart;
        const Vector3 *edgeEnd;
        Vector3 *corner;
        float dz;
        float dx;
        float along;
        float lengthSquared;
        if ((segment == segmentIndex - 1 && segmentIndex == 0) || (segment == segmentIndex + 1 && segmentIndex == 273))
            continue;
        start = &(roadSections[segment]);
        end = &(roadSections[segment + 1]);
        hit = false;
        hitSide = 0;
        hitCorner = 0;
        leftCorner = (end->left.z - start->left.z) * forwardZ + (end->left.x - start->left.x) * forwardX > 0.0f ? 0 : 1;
        if (CornerCrossesSegmentEdge(corners[leftCorner], OuterSegmentPoint(&start->left, &start->right), start->left, end->left, OuterSegmentPoint(&end->left, &end->right))) {
            hit = true;
            hitCorner = leftCorner;
        }
        rightCorner = (end->right.x - start->right.x) * forwardX + (end->right.z - start->right.z) * forwardZ > 0.0f ? 1 : 0;
        if (CornerCrossesSegmentEdge(
                corners[rightCorner], OuterSegmentPoint(&end->right, &end->left), end->right, start->right, OuterSegmentPoint(&start->right, &start->left))) {
            hit = true;
            hitSide = 1;
            hitCorner = rightCorner;
        }
        if (!hit)
            continue;
        edgeStart = hitSide ? &(start->right) : &(start->left);
        edgeEnd = hitSide ? &(end->right) : &(end->left);
        corner = &(corners[hitCorner]);
        dz = edgeEnd->z - edgeStart->z;
        dx = edgeEnd->x - edgeStart->x;
        along = (corner->x - edgeStart->x) * dx + (corner->z - edgeStart->z) * dz;
        lengthSquared = dx * dx + dz * dz;
        if (along > lengthSquared) {
            candidate->z = ((dz + edgeStart->z) - corner->z) + candidate->z;
            candidate->x = ((dx + edgeStart->x) - corner->x) + candidate->x;
        } else if (0.0f > along) {
            candidate->z = (edgeStart->z - corner->z) + candidate->z;
            candidate->x = (edgeStart->x - corner->x) + candidate->x;
        } else {
            const float scale = along / lengthSquared;
            candidate->x = ((scale * dx + edgeStart->x) - corner->x) + candidate->x;
            candidate->z = ((scale * dz + edgeStart->z) - corner->z) + candidate->z;
        }
        (*side) = hitSide;
        return true;
    }
    return false;
}
#endif

static float EvalRoadHeightCubic(float t, float heights[4], int32_t segmentIndex, int32_t start, int32_t end) {
    const float t2 = t * t;
    const float t3 = t2 * t;
    float c0 = 0.0f;
    float c1 = 0.0f;
    float c2 = 0.0f;
    float c3 = 0.0f;
    if (segmentIndex == start) {
        heights[3] = 0.0f;
        c0 = ((float)(((double)(t3 * 1.5f)) - ((double)(t2)) * 2.5 + 1.0));
        c1 = t2 * 3.0f - (t3 + t3);
        c2 = t3 * 0.5f - t2 * 0.5f;
    } else if (segmentIndex == end) {
        heights[0] = 0.0f;
        c1 = (t2 - t3 * 0.5f) - t * 0.5f;
        c2 = ((t3 + t3) - t2 * 3.0f) + 1.0f;
        c3 = (t2 * 2.0f - t3 * 1.5f) + t * 0.5f;
    } else {
        c0 = (t2 - t3 * 0.5f) - t * 0.5f;
        c1 = (t3 * 1.5f - t2 * 2.5f) + 1.0f;
        c2 = (t2 * 2.0f - t3 * 1.5f) + t * 0.5f;
        c3 = t3 * 0.5f - t2 * 0.5f;
    }
    return ((c1 * heights[1] + c0 * heights[0]) + c2 * heights[2]) + c3 * heights[3];
}

static float EvalRoadHeightCubicSlope(float t, const float heights[4], int32_t segmentIndex, int32_t start, int32_t end) {
    const float threeTSquared = t * 3.0f * t;
    const float twoT = t + t;
    float c0 = 0.0f;
    float c1 = 0.0f;
    float c2 = 0.0f;
    float c3 = 0.0f;
    if (segmentIndex == start) {
        c0 = ((float)(((double)(threeTSquared * 1.5f)) - ((double)(twoT)) * 2.5));
        c1 = twoT * 3.0f - (threeTSquared + threeTSquared);
        c2 = threeTSquared * 0.5f - twoT * 0.5f;
    } else if (segmentIndex == end) {
        c1 = (twoT - threeTSquared * 0.5f) - 0.5f;
        c2 = (threeTSquared + threeTSquared) - twoT * 3.0f;
        c3 = (twoT * 2.0f - threeTSquared * 1.5f) + 0.5f;
    } else {
        c0 = (twoT - threeTSquared * 0.5f) - 0.5f;
        c1 = threeTSquared * 1.5f - twoT * 2.5f;
        c2 = (twoT * 2.0f - threeTSquared * 1.5f) + 0.5f;
        c3 = threeTSquared * 0.5f - twoT * 0.5f;
    }
#if defined(SHENMUE_S1_SHC)
    if (segmentIndex == start)
        return c1 * heights[1] + c0 * heights[0] + c2 * heights[2];
    if (segmentIndex == end)
        return c1 * heights[1] + c2 * heights[2] + c3 * heights[3];
#endif
    return ((c1 * heights[1] + c0 * heights[0]) + c2 * heights[2]) + c3 * heights[3];
}

static void ResetCollisionState(Character *character) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    ccowDisableCharaFlags(character, 7);
#else
    CharacterComponentNode *const component = HLib_GetCharacterComponent(character, SHEN_NAME4('C', 'C', 'O', 'W'));
    if (!component)
        return;
    auto *const collision = ((CharacterCollisionWork *)(component + 1));
    collision->stateFlags &= ~7U;
    collision->stateByte = 0;
#endif
}

static float MaxScalar(float left, float right) {
    return left > right ? left : right;
}

static float MinScalar(float left, float right) {
    return left < right ? left : right;
}

#if defined(SHENMUE_S1_SHC)
static int32_t FBGG_UpdateSpeedTier(FBGGWork *work) {
    float pitch;
    if (g_fbggSpeedTierThresholds[work->speedTier][1] > g_fbggGauge) {
        --work->speedTier;
        if (work->speedTier < 0)
            work->speedTier = 0;
    }
    if (g_fbggGauge > g_fbggSpeedTierThresholds[work->speedTier][0]) {
        ++work->speedTier;
        if (work->speedTier > 2)
            work->speedTier = 2;
    }
    pitch = g_fbggGauge * 127.0f / g_fbggSpeedTierThresholds[work->speedTier][0];
    return (int32_t)pitch;
}
#endif

static float ComputeLeanAngleFromTurnDemand(float demand) {
#if defined(SHENMUE_S1_SHC)
    const float denominator = demand * demand + 1.3294087f;
    float offset = 0.4059311f;
    float difference = 0.39250213f - demand * demand;
    float cosine = SHEN_SQRT(0.16478004f - difference * denominator);
    cosine = (cosine - offset) / denominator;
    if (SHEN_COS(1.1780972f) > cosine)
        cosine = SHEN_COS(1.1780972f);
    return (float)acos_fixed16(cosine) / 10430.378f;
#else
    const float demandSquared = demand * demand;
    const float denominator = demandSquared + FollowerScalar(1.3294087f, 0x3faa2a10U);
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const float minimumCosine = SHEN_SIN(1.5707963f - 1.1780971f);
#else
    const float minimumCosine = SHEN_SIN(kHalfPi - ((float)(1.1780972480773926)));
#endif
    const float cosine = MaxScalar(minimumCosine,
        (SHEN_SQRT(FollowerScalar(0.16478004f, 0x3e28bc19U) - (FollowerScalar(0.39250213f, 0x3ec8f60aU) - demandSquared) * denominator) -
            FollowerScalar(0.4059311f, 0x3ecfd633U)) /
            denominator);
    int32_t angle = 0;
    if (SHEN_FABS(cosine) > 1.0f)
        angle = cosine > 0.0f ? 0 : 0x8000;
    else
        angle = ((uint16_t)(0x4000 - asin_fixed16(cosine)));
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    return ((float)(angle)) / 10430.378f;
#else
    return ((float)(((double)(((float)(angle)))) / kRadiansToFixed16));
#endif
#endif
}

#if !defined(SHENMUE_S1_SHC)
static float FBGGLinearRoadHeight(int32_t segmentIndex, float t) {
    Vector3 currentLeft, nextLeft, currentRight, nextRight;
    GetSegmentBoundaries(segmentIndex, &currentLeft, &currentRight, &nextLeft, &nextRight);
    return ((((nextRight.y + nextLeft.y) - currentLeft.y) - currentRight.y) * 0.5f) * t + (currentRight.y + currentLeft.y) * 0.5f;
}
#endif

#if defined(SHENMUE_S1_SHC)
static void UpdateMotorcyclePose(FBGGWork *work) {
    Vector3 farPoint, nearPoint, probe;
    Vector3i angles;
    Vector3i *rotation;
    Matrix4x4 matrix;
    float delta[2];
    float nearT, farT;
    int32_t farBest, nearBest;
    int32_t farSegment, nearSegment;
    float t, distance;
    int32_t *pitch;

    CHAR_GetLocalPosition(g_pTempFBGGChara, &nearPoint);
    rotation = &angles;
    CHAR_GetLocalRotation(g_pTempFBGGChara, rotation);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    TranslateVector(&nearPoint);
    Matrix4x4_RotateAroundY_Wrapper(g_fbggRideHeading);
    probe.x = 0.0f;
    probe.y = 0.0f;
    probe.z = -6.0f;
    Matrix4x4_TransformPoint(&probe, &probe);
    nearSegment = -1;
    FindSegmentContainingPoint(&nearSegment, &nearBest, &probe);
    if (nearSegment == -1)
        nearSegment = nearBest;
    t = ProjectPointOntoSegmentPairXZ(nearSegment, &probe);
    FBGGLinearRoadHeight(nearSegment, t, &probe);
    rotation->y = GetSegmentHeadingAngle(nearSegment);
    pitch = &rotation->x;
    *pitch = (int32_t)(GetSegmentPitchFromHeights(nearSegment, t) * 10430.378f) & 0xffff;

    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(rotation->y);
    Matrix4x4_RotateAroundX_Wrapper(*pitch);
    nearPoint.x = 0.0f;
    nearPoint.y = 0.0f;
    nearPoint.z = -5.0f;
    Matrix4x4_TransformPoint(&nearPoint, &nearPoint);
    farPoint.x = SHEN_FMA(2.0f, nearPoint.x, probe.x);
    farPoint.z = SHEN_FMA(2.0f, nearPoint.z, probe.z);
    nearPoint.x += probe.x;
    nearPoint.z += probe.z;
    farSegment = -1;
    FindSegmentContainingPoint(&farSegment, &farBest, &farPoint);
    FindSegmentContainingPoint(&nearSegment, &nearBest, &nearPoint);
    if (farSegment == -1)
        farSegment = farBest;
    if (nearSegment == -1)
        nearSegment = nearBest;
    farT = ProjectPointOntoSegmentPairXZ(farSegment, &farPoint);
    nearT = ProjectPointOntoSegmentPairXZ(nearSegment, &nearPoint);
    FBGGLinearRoadHeight(farSegment, farT, &farPoint);
    FBGGLinearRoadHeight(nearSegment, nearT, &nearPoint);
    if (farPoint.y - probe.y > (nearPoint.y - probe.y) * 2.0f) {
        nearPoint.x = farPoint.x;
        nearPoint.y = farPoint.y;
        nearPoint.z = farPoint.z;
    }
    delta[0] = nearPoint.x - probe.x;
    delta[1] = nearPoint.z - probe.z;
    distance = SHEN_SQRT(SHEN_FMA(delta[0], delta[0], delta[1] * delta[1]));
    *pitch = ArcTan2Fixed(nearPoint.y - probe.y, distance);

    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(rotation->y);
    Matrix4x4_RotateAroundX_Wrapper(*pitch);
    Matrix4x4_RotateAroundY_Wrapper(g_fbggRideHeading - rotation->y);
    GetMatrix(&matrix);
    Matrix4x4_ExtractEulerAngles(&matrix, rotation);
    work->lienProxyPosition.x = probe.x;
    work->lienProxyPosition.y = probe.y + 0.15f;
    work->lienProxyPosition.z = probe.z;
    work->lienProxyRotation.x = *pitch;
    work->lienProxyRotation.y = rotation->y;
    work->lienProxyRotation.z = rotation->z;
    Matrix4x4_Pop(1);
}
#else
static void UpdateMotorcyclePose(FBGGWork *work) {
    Vector3 bikePosition;
    Vector3 probe;
    int32_t bestSegment;
    float baseHeight;
    int32_t segmentHeading;
    int32_t segmentPitch;
    float headingCosine;
    float headingSine;
    Vector3 step;
    Vector3 five;
    Vector3 ten;
    int32_t tenBest;
    int32_t fiveBest;
    int32_t tenSegment;
    int32_t fiveSegment;
    float tenHeight;
    float fiveHeight;
    bool useTen;
    Vector3 *target;
    float targetHeight;
    float dx;
    float dz;
    int32_t pitch;
    int32_t segmentIndex;
    float t;
    Character *const bike = g_pTempFBGGChara;
    if (bike)
        bikePosition = bike->entity.node.position;
    else
        memset(&bikePosition, 0, sizeof(bikePosition));
    FBGGPushMatrix();
    Matrix4x4_preTranslate(bikePosition.x, bikePosition.y, bikePosition.z);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(g_fbggRideHeading)));
    memset(&(probe), 0, sizeof(probe));
    {
        Vector3 input;
        input.x = 0.0f;
        input.y = 0.0f;
        input.z = -6.0f;
        Matrix4x4_TransformPoint(&input, &(probe));
    }

    segmentIndex = -1;
    FindSegmentContainingPoint(&segmentIndex, &bestSegment, &probe);
    if (segmentIndex == -1)
        segmentIndex = bestSegment;
    t = ProjectPointOntoSegmentPairXZ(segmentIndex, &probe);
#if defined(SHENMUE_S1_SHC)
    FBGGLinearRoadHeight(segmentIndex, t, &probe);
    baseHeight = probe.y;
#else
    baseHeight = FBGGLinearRoadHeight(segmentIndex, t);
#endif
    segmentHeading = GetSegmentHeadingAngle(segmentIndex);
    segmentPitch = RadiansToFixed16(GetSegmentPitchFromHeights(segmentIndex, t));
    FBGGResetMatrix();
    headingCosine = CosineFixed16(segmentHeading);
    headingSine = sin_fixed16(((int16_t)(segmentHeading)));
    Matrix4x4_RotateAroundY(headingSine, headingCosine);
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(segmentPitch)));
    memset(&(step), 0, sizeof(step));
    {
        Vector3 input;
        input.x = 0.0f;
        input.y = 0.0f;
        input.z = -5.0f;
        Matrix4x4_TransformPoint(&input, &(step));
    }
    five.x = step.x + probe.x;
    five.y = step.y;
    five.z = step.z + probe.z;
    ten.x = step.x * 2.0f + probe.x;
    ten.y = 0.0f;
    ten.z = step.z * 2.0f + probe.z;

    tenSegment = -1;
    FindSegmentContainingPoint(&tenSegment, &tenBest, &ten);
    fiveSegment = segmentIndex;
    FindSegmentContainingPoint(&fiveSegment, &fiveBest, &five);
    if (tenSegment == -1)
        tenSegment = tenBest;
    if (fiveSegment == -1)
        fiveSegment = fiveBest;
#if defined(SHENMUE_S1_SHC)
    FBGGLinearRoadHeight(tenSegment, ProjectPointOntoSegmentPairXZ(tenSegment, &ten), &ten);
    FBGGLinearRoadHeight(fiveSegment, ProjectPointOntoSegmentPairXZ(fiveSegment, &five), &five);
    tenHeight = ten.y;
    fiveHeight = five.y;
#else
    tenHeight = FBGGLinearRoadHeight(tenSegment, ProjectPointOntoSegmentPairXZ(tenSegment, &ten));
    fiveHeight = FBGGLinearRoadHeight(fiveSegment, ProjectPointOntoSegmentPairXZ(fiveSegment, &five));
#endif
    useTen = tenHeight - baseHeight > (fiveHeight - baseHeight) + (fiveHeight - baseHeight);
    target = useTen ? &(ten) : &(five);
    targetHeight = useTen ? tenHeight : fiveHeight;
    dx = target->x - probe.x;
    dz = target->z - probe.z;
    pitch = atan2_fixed16(targetHeight - baseHeight, SHEN_SQRT(dx * dx + dz * dz));
    FBGGResetMatrix();
    Matrix4x4_RotateAroundY(headingSine, headingCosine);
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(pitch)));
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(g_fbggRideHeading - segmentHeading)));
    work->lienProxyRotation = FBGGEulerAngles();
    work->lienProxyPosition.x = probe.x;
    work->lienProxyPosition.y = baseHeight + FollowerScalar(0.15f, 0x3e199999U);
    work->lienProxyPosition.z = probe.z;
    Matrix4x4_Pop(1);
}
#endif

#if defined(SHENMUE_S1_SHC)
static void AdvanceAlongSegment(int32_t segmentIndex, float t, Vector3 *output) {
    float distance = 80.0f;
    float length = GetSegmentLength(segmentIndex);
    const float remaining = (1.0f - t) * length;
    Vector3 start, direction;
    float along;
    int32_t steps;

    if (distance > remaining) {
        distance -= remaining;
    } else {
        GetSegmentCentreline(segmentIndex, &start, &direction);
        output->z = (distance / length + t) * direction.z + start.z;
        output->x = (distance / length + t) * direction.x + start.x;
        return;
    }
    for (steps = 1; steps < 273; ++steps) {
        if (segmentIndex + steps > 273) {
            GetSegmentCentreline(273, &start, &direction);
            along = distance / length + 1.0f;
            output->z = along * direction.z + start.z;
            output->x = along * direction.x + start.x;
            return;
        }
        length = GetSegmentLength(segmentIndex + steps);
        if (!(distance > length))
            break;
        distance -= length;
    }
    GetSegmentCentreline(segmentIndex + steps, &start, &direction);
    along = distance / length;
    output->z = along * direction.z + start.z;
    output->x = along * direction.x + start.x;
}
#else
static void AdvanceAlongSegment(int32_t segmentIndex, float t, Vector3 *output) {
    float length = GetSegmentLength(segmentIndex);
    const float remaining = (1.0f - t) * length;
    Vector3 start, direction;
    float along = 0.0f;
    if (80.0f > remaining) {
        float needed = 80.0f - remaining;
        int32_t next = segmentIndex + 1;
        int32_t steps = 1;
        for (;;) {
            if (next > 273) {
                GetSegmentCentreline(273, &start, &direction);
                along = needed / length + 1.0f;
                break;
            }
            length = GetSegmentLength(next);
            if (needed > length) {
                ++steps;
                needed -= length;
                ++next;
                if (steps < 273)
                    continue;
            }
            GetSegmentCentreline(segmentIndex + steps, &start, &direction);
            along = needed / length;
            break;
        }
    } else {
        GetSegmentCentreline(segmentIndex, &start, &direction);
        along = 80.0f / length + t;
    }
    output->x = along * direction.x + start.x;
    output->z = along * direction.z + start.z;
}
#endif

static float GetSegmentLength(int32_t segmentIndex) {
    Vector3 start, direction;
    GetSegmentCentreline(segmentIndex, &start, &direction);
    return SHEN_SQRT(direction.x * direction.x + direction.z * direction.z);
}

static void GetSegmentCentreline(int32_t segmentIndex, Vector3 *start, Vector3 *direction) {
    Vector3 currentLeft, nextLeft, currentRight, nextRight;
    GetSegmentBoundaries(segmentIndex, &currentLeft, &currentRight, &nextLeft, &nextRight);
    currentLeft.x = (currentLeft.x + currentRight.x) * 0.5f;
    currentLeft.z = (currentLeft.z + currentRight.z) * 0.5f;
    if (nextLeft.x > kMissingSample) {
        nextLeft.x = (currentLeft.x + nextRight.x) * 0.5f;
        nextLeft.z = (currentLeft.z + nextRight.z) * 0.5f;
    } else if (nextRight.x > kMissingSample) {
        nextLeft.x = (nextLeft.x + currentRight.x) * 0.5f;
        nextLeft.z = (nextLeft.z + currentRight.z) * 0.5f;
    } else {
        nextLeft.x = (nextLeft.x + nextRight.x) * 0.5f;
        nextLeft.z = (nextLeft.z + nextRight.z) * 0.5f;
    }
    start->x = currentLeft.x;
    start->z = currentLeft.z;
    direction->x = nextLeft.x - currentLeft.x;
    direction->z = nextLeft.z - currentLeft.z;
}

static void UpdateMotorcycleAttachmentTarget(FBGGWork *work, const Vector3 *position, int32_t segmentIndex, int32_t side) {
#if defined(SHENMUE_S1_SHC)
    Vector3 probe;
    Vector3 currentLeft, nextLeft, currentRight, nextRight;
    float sine, cosine, t;
    int32_t bestSegment;
    sine = SinFixed(g_fbggRideHeading);
    cosine = CosFixed(g_fbggRideHeading);
    probe.z = position->z - (g_fbggGauge + 1.153f) * cosine;
    probe.x = position->x - (g_fbggGauge + 1.153f) * sine;
#else
    float t;
    Vector3 currentLeft, nextLeft, currentRight, nextRight;
    Vector3 *edgeStart;
    Vector3 *edgeEnd;
    const int32_t heading = g_fbggRideHeading;
    const float sine = sin_fixed16(((int16_t)(heading)));
    const float reach = g_fbggGauge + 1.153f;
    const float cosine = CosineFixed16(heading);
    Vector3 probe;
    int32_t bestSegment;
    probe.x = position->x - reach * sine;
    probe.y = 0.0f;
    probe.z = position->z - cosine * reach;
#endif
    FindSegmentContainingPoint(&segmentIndex, &bestSegment, &probe);
    if (segmentIndex == -1)
        segmentIndex = bestSegment;
    t = ProjectPointOntoSegmentPairXZ(segmentIndex, &probe);
    GetSegmentBoundaries(segmentIndex, &currentLeft, &currentRight, &nextLeft, &nextRight);
#if defined(SHENMUE_S1_SHC)
    if (side) {
        nextLeft.z = nextRight.z - currentRight.z;
        nextLeft.x = nextRight.x - currentRight.x;
        currentLeft.z = currentRight.z;
        currentLeft.x = currentRight.x;
    } else {
        nextLeft.z -= currentLeft.z;
        nextLeft.x -= currentLeft.x;
    }
    work->roadEdgeContactPosition.z = nextLeft.z * t + currentLeft.z;
    work->roadEdgeContactPosition.x = nextLeft.x * t + currentLeft.x;
#else
    edgeStart = side ? &(currentRight) : &(currentLeft);
    edgeEnd = side ? &(nextRight) : &(nextLeft);
    work->roadEdgeContactPosition.z = (edgeEnd->z - edgeStart->z) * t + edgeStart->z;
    work->roadEdgeContactPosition.x = (edgeEnd->x - edgeStart->x) * t + edgeStart->x;
#endif
    SampleRoadHeight(segmentIndex, t, &(work->roadEdgeContactPosition));
    work->roadEdgeContactPosition.y += FollowerScalar(0.80000001f, 0x3f4cccccU);
}

#if !defined(SHENMUE_S1_SHC)
static int32_t FBGGSmoothAngle(int32_t current, int32_t angle, float smoothing) {
    const int32_t step = ((int32_t)(((float)(((int16_t)(angle)) - current)) * smoothing));
    return ((int32_t)(((int16_t)(current + step))));
}

static void MOTN_UpdateMotorcycleController(Character *rider, MotionInformationWork *motion, FBGGWork *work, const InputSlot *input) {
    Vector3i pedalRotation;
    Vector3 pedalOffset;
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
    int32_t frameMode;
#endif
    float lateral;
    int32_t heading;
    float gauge;
    float steeringAngle;
    int32_t segmentIndex;
    float velocity;
    float previousTarget;
    int32_t drift;
    int32_t weave;
    int32_t previousHeading;
    Vector3 startPosition;
    int32_t bestSegment;
    float segmentFraction;
    float tangent;
    uint32_t brakeCommand;
    int32_t brakeVolume;
    bool stalled;
    float maximumVelocity;
    float acceleration;
    float target;
    float targetDelta;
    float newVelocity;
    bool lateralActive;
    double steerMagnitude;
    int32_t clampedWeave;
    float lean;
    bool straight;
    int32_t rideHeading;
    float headingSine;
    float headingCosine;
    float leanSine;
    float leanCosine;
    Vector3 position;
    float turnAngle;
    int32_t steer;
    float clampedTangent;
    bool snapped;
    int32_t side;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    int32_t frameMode;
#endif
    float smoothing;
    Vector3i euler;
    float yawCosine;
    float yawSine;
    float pitchCosine;
    float pitchSine;
    Vector3i rotation;
    float steerSine;
    Vector3 offset;
    float bobGauge;
    uint32_t bobPhase;
    Vector3 pedalTranslation;
    int32_t enginePitch;
    int32_t engineEffect;
    Vector3i bikeRotation;
    FBGGModelNode *bikeModel;
    uint16_t animation;
    Character *const bike = g_pTempFBGGChara;
    lateral = 0.0f;
    heading = 0;
    gauge = 0.0f;
    if (work->initializeRequested) {
        work->initializeRequested = 0;
        if (g_entryPoint != 2U)
            ++g_playerStats.pages.motorcycleRaceAttemptCount;
        motion->blendMode = 0;
        if (bike) {
            bike->entity.node.position.x = -3.0f;
            bike->entity.node.position.y = 0.0f;
            bike->entity.node.position.z = -2.0f;
        }
        if (rider) {
            rider->entity.node.position.x = -3.0f;
            rider->entity.node.position.y = 0.0f;
            rider->entity.node.position.z = -2.0f;
        }
        g_fbggSmoothedPosition.x = -3.0f;
        g_fbggSmoothedPosition.y = 0.0f;
        g_fbggSmoothedPosition.z = -2.0f;
        if (rider)
            memset(&(rider->entity.node.rotation), 0, sizeof(rider->entity.node.rotation));
        if (bike)
            memset(&(bike->entity.node.rotation), 0, sizeof(bike->entity.node.rotation));
        memset(&(g_fbggSmoothedEuler), 0, sizeof(g_fbggSmoothedEuler));
        gauge = 0.371f;
        g_fbggRideHeading = 0;
        g_fbggLeanAngle = 0.0f;
        work->roadSegmentIndex = 0;
        work->steeringAngle = 0.0f;
        work->driftAccumulator = 0;
        work->weaveAccumulator = 0;
        work->steeringVelocity = 0.0f;
        work->previousSteeringTarget = 0.0f;
        work->previousSteeringInput = 0x80;
        g_vehicleRideFrameCount = 0;
    } else {
        heading = g_fbggRideHeading;
        gauge = g_fbggGauge;
    }
    steeringAngle = work->steeringAngle;
    segmentIndex = work->roadSegmentIndex;
    velocity = work->steeringVelocity;
    previousTarget = work->previousSteeringTarget;
    drift = work->driftAccumulator;
    weave = work->weaveAccumulator;
    g_fbggRoadSections = work->roadSections;
    g_turnYawOffsetActive = 1;
    previousHeading = heading;
    g_turnYawOffsetFromAccum = heading;
    g_ctrlLookAtEnabled = 0;
    if (bike)
        startPosition = bike->entity.node.position;
    else
        memset(&startPosition, 0, sizeof(startPosition));
    FindSegmentContainingPoint(&segmentIndex, &bestSegment, &startPosition);
    segmentFraction = ProjectPointOntoSegmentPairXZ(segmentIndex != -1 ? segmentIndex : bestSegment, &startPosition);
    tangent = GetSegmentRelativeHeadingTangent(segmentIndex);

    if ((input->held & 0x80U) != 0) {
        gauge += (FollowerScalar(0.004f, 0x3b83126eU) / (((float)(work->speedTier)) * 0.5f + 1.0f)) * FollowerScalar(0.80000001f, 0x3f4cccccU);
        g_fbggGauge = gauge;
        if (gauge > 1.481f) {
            g_fbggGauge = 1.481f;
            gauge = 1.481f;
        }
    } else {
        gauge += gauge > 1.02f ? FollowerScalar(-0.006f, 0xbbc49ba5U) : FollowerScalar(-0.003f, 0xbb449ba5U);
        g_fbggGauge = gauge;
    }
    brakeCommand = kAicaEnvSetVolume;
    brakeVolume = 0;
    if ((input->held & 0x40U) != 0) {
        g_fbggGauge = gauge + -0.01f;
        sondExecuteAICACommand(kAicaEnvSetVolume, work->brakeSoundBank, 127);
        brakeCommand = 0xa6U;
        brakeVolume = FBGGInputLeftTrigger(input) >> 1;
    }
    sondExecuteAICACommand(brakeCommand, work->brakeSoundBank, brakeVolume);
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    LAMP_SetIntensity(g_pTempFBGGChara, FBGGInputLeftTrigger(&g_inputState.slots[0]));
#else
    {
    LampComponentPayload *const lamp = LAMP_GetWork(g_pTempFBGGChara);
    if (lamp)
        lamp->glowLevel = FBGGInputLeftTrigger(g_inputState.slots[0]);
}
#endif
    gauge = g_fbggGauge;
    stalled = false;
    if (0.371f > gauge) {
        gauge = 0.371f;
        g_fbggGauge = gauge;
    } else if (FollowerScalar(0.001f, 0x3a83126eU) > gauge) {
        gauge = 0.0f;
        stalled = true;
        g_fbggGauge = gauge;
    }
    if ((input->pressedPriority & 0x80U) != 0 && FollowerScalar(0.74f, 0x3f3d70a3U) > gauge) {
        sondExecuteAICACommand(0x304a9U, 0, 0);
        gauge = g_fbggGauge;
    }

    maximumVelocity = (gauge - FollowerScalar(0.37f, 0x3ebd70a3U)) * 0.08f + 0.08f;
    acceleration = (gauge - FollowerScalar(0.37f, 0x3ebd70a3U)) * 0.005f + 0.015f;
    target = 0.0f;
    if ((input->held & 0xc000U) != 0) {
        const float magnitude = (input->held & 0x2000U) != 0 ? FollowerScalar(0.78539813f, 0x3f490fdaU) : FollowerScalar(0.62831843f, 0x3f20d97aU);
        target = ((int16_t)(input->held)) < 0 ? -magnitude : magnitude;
    } else if (FBGGInputSteering(input) != 0x80U) {
        const int32_t average = (FBGGInputSteering(input) + ((int32_t)(work->previousSteeringInput))) / 2;
        target = ((float)(128 - average)) * FollowerScalar(0.78539813f, 0x3f490fdaU) * 0.0078125f;
    }
    work->previousSteeringInput = FBGGInputSteering(input);
    targetDelta = target - steeringAngle;
    newVelocity = 0.0f;
    if (SHEN_FABS(velocity) < 0.01f) {
        if (acceleration * 3.0f > SHEN_FABS(targetDelta)) {
            steeringAngle += targetDelta * FollowerScalar(0.80000001f, 0x3f4cccccU);
        } else {
            newVelocity = 0.0f > targetDelta ? -acceleration : acceleration;
            steeringAngle += newVelocity;
        }
    } else {
        float previousRemaining;
        float candidateVelocity = 0.0f;
        if (0.0f > velocity) {
            if (target > steeringAngle) {
                candidateVelocity = velocity + (acceleration + acceleration);
            } else {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
                const float stop = ((SHEN_FABS(velocity) / acceleration + 1.0f) * velocity) * 0.5f;
#else
                const double stop = (((double)(SHEN_FABS(velocity))) / ((double)(acceleration)) + 1.0) * ((double)(velocity)) * 0.5;
#endif
                candidateVelocity = target > ((float)(stop)) + steeringAngle ? velocity + acceleration : velocity - acceleration;
            }
            newVelocity = MaxScalar(-maximumVelocity, candidateVelocity);
        } else {
            if (steeringAngle > target) {
                candidateVelocity = velocity - (acceleration + acceleration);
            } else {
                const float stop = ((velocity / acceleration + 1.0f) * velocity) * 0.5f + steeringAngle;
                candidateVelocity = stop > target ? velocity - acceleration : velocity + acceleration;
            }
            newVelocity = MinScalar(maximumVelocity, candidateVelocity);
        }
        previousRemaining = previousTarget - steeringAngle;
        steeringAngle = candidateVelocity + steeringAngle;
        if (0.0f > (target - steeringAngle) * previousRemaining) {
            if (acceleration + acceleration > SHEN_FABS(newVelocity))
                newVelocity = 0.0f;
            else
                newVelocity += newVelocity > 0.0f ? -acceleration : acceleration;
        }
    }

    lateralActive = true;
    if (FollowerScalar(0.925925f, 0x3f6d096bU) > gauge) {
        sondExecuteAICACommand(kAicaEnvSetVolume, work->driftSoundBank, 0);
        drift = drift > 16 ? drift - 16 : drift < -16 ? drift + 16 : 0;
    } else if (!(FollowerScalar(0.62831843f, 0x3f20d97aU) > SHEN_FABS(steeringAngle)) && !(0.0f > target * steeringAngle) && (input->held & 0x80U) != 0) {
        int32_t driftPitch;
        int32_t triggerStep;
        const float intensity = ((gauge - FollowerScalar(0.925925f, 0x3f6d096bU)) / FollowerScalar(0.5740751f, 0x3f12f695U) * 0.69999999f +
                                    FollowerScalar(0.30000001f, 0x3e999999U)) *
            (((float)(drift)) * 0.00390625f * FollowerScalar(0.80000001f, 0x3f4cccccU) + FollowerScalar(0.2f, 0x3e4cccccU)) * 127.0f;
        driftPitch = ((int32_t)(SHEN_FABS(((double)(intensity)))));
        sondExecuteAICACommand(kAicaEnvSetVolume, work->driftSoundBank, 127);
        sondExecuteAICACommand(0xa6U, work->driftSoundBank, driftPitch);
        triggerStep = FBGGInputRightTrigger(input) >> 5;
        if (0.0f > steeringAngle && drift > -249)
            drift -= drift > 0 ? 16 : triggerStep;
        else if (steeringAngle > 0.0f && drift < 249)
            drift += drift < 0 ? 16 : triggerStep;
    } else {
        int32_t decay;
        sondExecuteAICACommand(kAicaEnvSetVolume, work->driftSoundBank, 0);
        decay = FollowerScalar(0.62831843f, 0x3f20d97aU) > SHEN_FABS(steeringAngle) ? 16 : 2;
        if (drift > 0)
            drift = drift - decay < 0 ? 0 : drift - decay;
        else if (drift < 0)
            drift = drift + decay > 0 ? 0 : drift + decay;
    }
    gauge = g_fbggGauge;
    if (drift == 0) {
        lateralActive = false;
    } else {
        lateral = ((gauge - FollowerScalar(0.925925f, 0x3f6d096bU)) / FollowerScalar(0.5740751f, 0x3f12f695U) * FollowerScalar(0.80000001f, 0x3f4cccccU) +
                      FollowerScalar(0.2f, 0x3e4cccccU)) *
            0.75f * (((float)(drift)) * 0.00390625f);
    }

    steerMagnitude = SHEN_FABS(((double)(steeringAngle)));
    if (!(FollowerScalar(0.2f, 0x3e4cccccU) > SHEN_FABS(steeringAngle)) && FollowerScalar(0.1f, 0x3dccccccU) > SHEN_FABS(targetDelta) &&
        0.06f > SHEN_FABS(newVelocity) && (input->held & 0x80U) == 0) {
        if (0.0f > steeringAngle)
            weave = (weave > 0 ? 0 : weave) - 64;
        else
            weave = (weave < 0 ? 0 : weave) + 64;
    } else if (weave > 0) {
        weave -= 64;
    } else if (weave < 0) {
        weave += 64;
    }
    clampedWeave = weave > 256 ? 256 : weave < -256 ? -256 : weave;

    lean = 0.0f;
    if (!(0.01f > SHEN_FABS(target)) && !stalled) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
        const float byGauge = gauge / FollowerScalar(0.07f, 0x3d8f5c28U);
#else
        const float byGauge = ((float)(((double)(gauge)) / 0.07));
#endif
        const float byTurn = gauge * gauge / (tanf(SHEN_FABS(target)) * FollowerScalar(0.01088889f, 0x3c326750U));
        lean = ComputeLeanAngleFromTurnDemand(MaxScalar(byGauge, byTurn));
        if (0.0f > steeringAngle)
            lean = -lean;
    }
    straight = false;
    if (0.0001 > SHEN_FABS(((double)(lean)))) {
        lean = 0.0f;
        straight = true;
    }
    lean *= 2.0f;
    g_fbggLeanAngle = lean;
    if (-1.4f > lean) {
        g_fbggLeanAngle = -1.4f;
        lean = -1.4f;
    } else if (lean > 1.4f) {
        g_fbggLeanAngle = 1.4f;
        lean = 1.4f;
    }

    rideHeading = g_fbggRideHeading;
    headingSine = sin_fixed16(((int16_t)(rideHeading)));
    headingCosine = CosineFixed16(rideHeading);
    leanSine = SHEN_SIN(lean);
    leanCosine = SHEN_SIN(kHalfPi - SHEN_FABS(lean));
    if (bike)
        position = bike->entity.node.position;
    else
        memset(&position, 0, sizeof(position));
    turnAngle = 0.0f;
    steer = 0;
    if (stalled) {
        steer = 0;
    } else if (straight) {
        if (lateralActive) {
            position.z = position.z - (headingCosine * gauge + headingSine * lateral);
            position.x = position.x + (headingCosine * lateral - headingSine * gauge);
        } else {
            position.z = position.z - headingCosine * gauge;
            position.x = position.x - headingSine * gauge;
        }
        steer = RadiansToFixed16(steeringAngle);
    } else {
        float turnSine;
        float turnCosine;
        const float weaveSine = sin_fixed16(((int16_t)(clampedWeave << 6)));
        const float arc = (1.0f - leanCosine) * FollowerScalar(0.3520652f, 0x3eb441e3U) + leanCosine;
        float centreX = 0.0f;
        float centreZ = 0.0f;
        float rimX = 0.0f;
        float rimZ = 0.0f;
        if (lean > 0.0f) {
            const float radius = (1.0f - weaveSine * FollowerScalar(0.30000001f, 0x3e999999U)) * (arc / leanSine * FollowerScalar(1.7795f, 0x3fe3c6a7U));
            turnAngle = gauge / radius;
            centreZ = -(headingSine * radius);
            centreX = headingCosine * radius;
            rimX = centreX;
            rimZ = centreZ;
            if (lateralActive) {
                const float rim = radius + lateral;
                rimX = rim * headingCosine;
                rimZ = -(rim * headingSine);
            }
        } else {
            const float radius = (weaveSine * FollowerScalar(0.30000001f, 0x3e999999U) + 1.0f) * (arc / -leanSine * FollowerScalar(1.7795f, 0x3fe3c6a7U));
            turnAngle = -(gauge / radius);
            centreX = -(headingCosine * radius);
            centreZ = headingSine * radius;
            rimX = centreX;
            rimZ = centreZ;
            if (lateralActive) {
                const float rim = radius - lateral;
                rimZ = rim * headingSine;
                rimX = -(rim * headingCosine);
            }
        }
        rideHeading = AddFixed16(rideHeading, RadiansToFixed16(turnAngle));
        g_fbggRideHeading = rideHeading;
        turnSine = SHEN_SIN(turnAngle);
        turnCosine = SHEN_SIN(kHalfPi - SHEN_FABS(turnAngle));
        position.x = position.x + ((rimX * turnCosine + rimZ * turnSine) - centreX);
        position.z = position.z + ((rimZ * turnCosine - rimX * turnSine) - centreZ);
        steer = RadiansToFixed16(steeringAngle);
    }

    clampedTangent = tangent;
    if (-1.7320508f > tangent) {
        clampedTangent = -1.7320508f;
        g_fbggRideHeading = AddFixed16(rideHeading, 0xd556 - AtanToFixed16(tangent));
    } else if (tangent > 1.7320508f) {
        clampedTangent = 1.7320508f;
        g_fbggRideHeading = AddFixed16(rideHeading, 0x2aaa - AtanToFixed16(tangent));
    }
    work->roadEdgeContact = 0;
    snapped = false;
    side = 0;
    if (!stalled && segmentIndex != -1) {
        Vector3 previousPosition;
        if (bike)
            previousPosition = bike->entity.node.position;
        else
            memset(&previousPosition, 0, sizeof(previousPosition));
        snapped = SnapPointToSegment(segmentIndex, &(position), &previousPosition, previousHeading, steer, &(side));
    }
    if (snapped) {
        if (gauge > FollowerScalar(0.37037f, 0x3ebda122U))
            g_fbggGauge = gauge - work->gaugeDecay;
        if (segmentIndex < 142 || (segmentIndex == 142 && 0.8 > ((double)(segmentFraction)))) {
            sondExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeSoundBank, 127);
            sondExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeLateSoundBank, 0);
            sondExecuteAICACommand(0xa6U, work->edgeScrapeSoundBank, ((int32_t)((g_fbggGauge - FollowerScalar(0.37f, 0x3ebd70a3U)) * 112.389f)));
        } else {
            sondExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeSoundBank, 0);
            sondExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeLateSoundBank, 127);
            sondExecuteAICACommand(0xa6U, work->edgeScrapeLateSoundBank,
                ((int32_t)((g_fbggGauge - FollowerScalar(0.37f, 0x3ebd70a3U)) * FollowerScalar(56.637001f, 0x42628c49U) + 64.0f)));
        }
        if (SHEN_FABS(clampedTangent) > FollowerScalar(0.1f, 0x3dccccccU))
            g_fbggRideHeading = AddFixed16(g_fbggRideHeading, -AtanToFixed16(clampedTangent * FollowerScalar(0.2f, 0x3e4cccccU)));
        work->roadEdgeContact = 1;
        UpdateMotorcycleAttachmentTarget(work, &position, segmentIndex, side);
        if (work->roadEdgeContactDebounce == 0) {
            ++g_playerStats.pages.motorcycleRoadEdgeHitCount;
            ++work->roadEdgeContactDebounce;
        } else if (work->roadEdgeContactDebounce < 5) {
            ++work->roadEdgeContactDebounce;
        }
    } else {
        sondExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeSoundBank, 0);
        sondExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeLateSoundBank, 0);
        if (--work->roadEdgeContactDebounce <= 0)
            work->roadEdgeContactDebounce = 0;
    }

#if SHENMUE_IS_DC && SHENMUE_IS_S1
    frameMode = g_framePresentationPermission;
#else
    frameMode = g_updateRenderFrameMode;
#endif
    smoothing = frameMode != 0 ? 1.1875f : 0.0625f;
    if (frameMode >= 0) {
        g_fbggSmoothedPosition.x = g_fbggSmoothedPosition.x + (position.x - g_fbggSmoothedPosition.x) * smoothing;
        g_fbggSmoothedPosition.y = g_fbggSmoothedPosition.y + (position.y - g_fbggSmoothedPosition.y) * smoothing;
        g_fbggSmoothedPosition.z = g_fbggSmoothedPosition.z + (position.z - g_fbggSmoothedPosition.z) * smoothing;
        position = g_fbggSmoothedPosition;
    }
    FindSegmentContainingPoint(&segmentIndex, &bestSegment, &position);
    segmentFraction = ProjectPointOntoSegmentPairXZ(segmentIndex, &position);
    SampleRoadHeight(segmentIndex, segmentFraction, &(position));
    position.y += FollowerScalar(0.05f, 0x3d4cccccU);
    g_motnCameraFollowAngle = RadiansToFixed16(turnAngle);
    euler.x = ComputeMotorcyclePitch(&position, -1.153f, FollowerScalar(0.62650001f, 0x3f20624dU), segmentIndex, segmentFraction, clampedTangent);
    euler.y = g_fbggRideHeading;
    euler.z = steer;
    if (frameMode >= 0) {
        g_fbggSmoothedEuler.x = FBGGSmoothAngle(g_fbggSmoothedEuler.x, euler.x, smoothing);
        g_fbggSmoothedEuler.y = FBGGSmoothAngle(g_fbggSmoothedEuler.y, euler.y, smoothing);
        g_fbggSmoothedEuler.z = FBGGSmoothAngle(g_fbggSmoothedEuler.z, euler.z, smoothing);
        euler.x = g_fbggSmoothedEuler.x;
        euler.y = g_fbggSmoothedEuler.y;
        euler.z = g_fbggSmoothedEuler.z;
    }

    FBGGPushMatrix();
    yawCosine = CosineFixed16(euler.y);
    yawSine = sin_fixed16(((int16_t)(euler.y)));
    FBGGRotateY(yawSine, yawCosine);
    pitchCosine = CosineFixed16(euler.x);
    pitchSine = sin_fixed16(((int16_t)(euler.x)));
    FBGGRotateX(pitchSine, pitchCosine);
    Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(euler.z)));
    bikeRotation = FBGGEulerAngles();
    if (bike)
        bike->entity.node.rotation = bikeRotation;
    FBGGResetMatrix();
    FBGGRotateY(yawSine, yawCosine);
    FBGGRotateX(pitchSine, pitchCosine);
    rotation = FBGGEulerAngles();
    if (rider)
        rider->entity.node.rotation = rotation;
    work->shadowProxyRotation = rotation;
    steerSine = SHEN_SIN(steeringAngle);
    memset(&(offset), 0, sizeof(offset));
    {
        Vector3 input;
        input.x = steerSine * -FollowerScalar(1.08000004f, 0x3f8a3d70U);
        input.y = 0.0f;
        input.z = FollowerScalar(0.2f, 0x3e4cccccU);
        Matrix4x4_TransformPoint(&input, &(offset));
    }
    if (rider) {
        rider->entity.node.position.x = offset.x + position.x;
        rider->entity.node.position.y = offset.y + position.y;
        rider->entity.node.position.z = offset.z + position.z;
    }
    bobGauge = g_fbggGauge;
    {
        Vector3 input;
        input.x = lateral - steerSine * FollowerScalar(0.30000001f, 0x3e999999U);
        input.y = 0.0f;
        input.z = -bobGauge;
        Matrix4x4_TransformPoint(&input, &(offset));
    }
    work->shadowProxyPosition.x = offset.x + position.x;
    work->shadowProxyPosition.y = offset.y + position.y;
    work->shadowProxyPosition.z = offset.z + position.z;
    Matrix4x4_Pop(1);
    bobPhase = ((uint32_t)(work->speedTier + 1)) * g_vehicleRideFrameCount << 13;
    position.y = position.y + sin_fixed16(((int16_t)(bobPhase))) * (bobGauge * FollowerScalar(0.004f, 0x3b83126eU));
    if (bike)
        bike->entity.node.position = position;
    bikeModel = g_fbggBikeModel;
    {
        FBGGModelNode *const leanNode = shenGetNodeByChildIdx(bikeModel, 14);
        if (leanNode)
            leanNode->rotation.y = RadiansToFixed16(g_fbggLeanAngle);
    }

    animation = 21014;
    if (!(0.01f > SHEN_FABS(steeringAngle))) {
        if (0.0f > steeringAngle)
            motion->motionFlags |= 0x80U;
        else
            motion->motionFlags &= ~0x80U;
        animation = 21015;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
        motion->forcedFrameTime = SHEN_FMA(-SHEN_FABS(steeringAngle), FollowerScalar(58.569f, 0x426a46a7U), 95.0f);
#else
        motion->forcedFrameTime = ((float)(95.0 - steerMagnitude * 58.569000244140625));
#endif
    }
    motion->motionFlags &= ~2U;
    motion->pendingAnimId = animation;
    AdvanceAlongSegment(segmentIndex, segmentFraction, &(position));
    position.y = (rider ? rider->entity.node.position.y : 0.0f) - 20.0f;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    MOTM_SetWorldTarget(rider, 6, &position);
#else
    MOTM_SetTarget(rider, 6, &position, 0x40000000U);
#endif
    pedalTranslation.x = steerSine * FollowerScalar(1.08000004f, 0x3f8a3d70U);
    pedalTranslation.y = -0.04f;
    pedalTranslation.z = -FollowerScalar(0.2f, 0x3e4cccccU);
    pedalRotation.x = 0;
    pedalRotation.y = 0;
    pedalRotation.z = euler.z;
    memset(&pedalOffset, 0, sizeof(pedalOffset));
    if (BuildMOTNNodeWorldTransforms(bikeModel, pedalTranslation, pedalRotation, pedalOffset, 0.0f)) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
        MOTM_SetLocalTarget(rider, 17, &g_vehicleRightAnkleTarget);
        MOTM_SetLocalTarget(rider, 11, &g_vehicleLeftAnkleTarget);
#else
        MOTM_SetTarget(rider, 17, &g_vehicleRightAnkleTarget, 0x01000000U);
        MOTM_SetTarget(rider, 11, &g_vehicleLeftAnkleTarget, 0x01000000U);
#endif
    }

    if (g_fbggSpeedTierThresholds[work->speedTier][1] > bobGauge)
        work->speedTier = work->speedTier - 1 < 0 ? 0 : work->speedTier - 1;
    if (bobGauge > g_fbggSpeedTierThresholds[work->speedTier][0])
        work->speedTier = work->speedTier + 1 > 2 ? 2 : work->speedTier + 1;
    enginePitch = ((int32_t)(bobGauge * 127.0f / g_fbggSpeedTierThresholds[work->speedTier][0]));
    engineEffect = 63;
    if (segmentIndex < 142 || (segmentIndex == 142 && 0.8 > ((double)(segmentFraction)))) {
        sondExecuteAICACommand(kAicaEnvSetVolume, work->engineSoundBank, 127);
        engineEffect = -64;
    } else {
        sondExecuteAICACommand(kAicaEnvSetVolume, work->engineSoundBank, 110);
    }
    sondExecuteAICACommand(0x40a5U, work->engineSoundBank, engineEffect);
    sondExecuteAICACommand(0xa6U, work->engineSoundBank, enginePitch);
    UpdateMotorcyclePose(work);
    work->roadSegmentIndex = segmentIndex;
    work->steeringAngle = steeringAngle;
    work->steeringVelocity = newVelocity;
    work->previousSteeringTarget = target;
    work->driftAccumulator = drift;
    work->weaveAccumulator = clampedWeave;
    ++g_vehicleRideFrameCount;
    if (g_entryPoint != 2U)
        ++g_playerStats.pages.motorcycleRideFrameCountTotal;
}
#endif

#if defined(SHENMUE_S1_SHC)
#include "s1/task/vehicle_map_step_dc.inc"
#endif

FBGGWork *FBGG_GetWork(Character *character) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    return ((FBGGWork *)(GetHeapMemoryForMODL(character, kFBGGComponent)));
#else
    CharacterComponentNode *const component = HLib_GetCharacterComponent(character, kFBGGComponent);
    return component ? ((FBGGWork *)(component + 1)) : nullptr;
#endif
}

#if !defined(SHENMUE_S1_SHC)
#include "s1/task/vehicle_loader_dc.inc"
#endif

#if defined(SHENMUE_S1_SHC)
#include "s1/task/vehicle_script_dc.inc"

#pragma inline(SetCameraVehicleFlag)
void SetCameraVehicleFlag(int8_t enabled);
static void FBGG_StartRider(Character *rider, MotionInformationWork *motion, FBGGWork *work, InputSlot *input);

void ryoUpdateFollower(Character *rider, InputSlot *input) {
    MotionInformationWork *const motion = MOTN_getMOTM(rider);
    FBGGWork *const work = (FBGGWork *)GetHeapMemoryForMODL(g_pTempFBGGChara, kFBGGComponent);
    if (g_fbggRiderMotionState != kRiderMotionActive) {
        FBGG_StartRider(rider, motion, work, input);
    } else if (!work->exitRequested) {
        SetCameraVehicleFlag(1);
        MOTN_UpdateMotorcycleController(rider, motion, work, input);
    } else {
        SetCameraVehicleFlag(0);
        LGHT_SetSelectionCapacity(16);
        ryoBlockControl();
    }
}
#endif

void FBGG_Callback(Character *character, void *rawWork) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
    HLib_GetTaskDataForTask(g_mapControlTask);
#endif
    if (!g_vehicleGlobalFlagGate)
        g_vehicleMountAnimationActive = 0;
#else
    g_vehicleGlobalFlag = g_vehicleGlobalFlagGate ? g_vehicleGlobalFlag : 0;
#endif
#if defined(SHENMUE_S1_SHC)
    if (((FBGGWork *)rawWork)->riderEngaged || (uint8_t)ryoGetControlMode() == kFollowerControlMode)
#else
    if (((FBGGWork *)rawWork)->riderEngaged || g_pControlPadController->controlMode == kFollowerControlMode)
#endif
        return;
    g_inputState.slots[0].pressedPriority = 0;
    g_fbggBikeModel = ((FBGGModelNode *)(character->model));
    g_pTempFBGGChara = character;
    ((FBGGWork *)rawWork)->riderEngaged = 1;
    g_fbggRiderMotionState = kRiderMotionEngaged;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    g_followerRetainedControl = 0;
#if defined(SHENMUE_S1_SHC)
    CAME_NoOp_3(1);
#else
    FBGGFollowerControlNullsub(1);
#endif
    g_followerControlState.state = 0;
    g_followerControlState.value = 0;
    g_followerControlState.enabled = 0;
#endif
}

#if defined(SHENMUE_S1_SHC)
static void FBGG_StartRider(Character *rider, MotionInformationWork *motion, FBGGWork *work, InputSlot *input) {
    (void)work;
    (void)input;
    motion->blendMode = 0;
    motion->blendFrameCount = 5;
    MOTI_SetPendingAnimation(motion, 21014);
    MOTI_SetPlaybackRate(motion, 1.0f);
    g_fbggRiderMotionState = kRiderMotionActive;
    ccowDisableCharaFlags(rider, 7);
    ccowDisableCharaFlags(g_pTempFBGGChara, 7);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#if !defined(SHENMUE_S1_SHC)
static
#endif
void SetCameraVehicleFlag(int8_t enabled) {
    if (enabled == 1)
        g_bCameraVehicleFlag = 1;
    else
        g_bCameraVehicleFlag = 0;
}

void FBGG_EnterFollowerControl() {
    g_fbggSavedControlMode = ((uint8_t)(ryoGetControlMode()));
    navSetControlMode(kFollowerControlMode);
    CAME_SetAnalogInputEnabled(0);
    UI_ICONSetSystemMenuInputEnabled(0);
}

void InitializeMapVehicleState() {
    g_followerControlState.state = 0;
    g_followerControlState.value = 0;
    g_followerControlState.enabled = 0;
    g_followerControlState.retained01 = 0;
    g_followerControlState.retained07 = 0;
    g_vehicleStayMountedOnStop = 0;
    g_vehicleGlobalFlagGate = 1;
    g_followerRetainedControl = 0;
    SetCameraVehicleFlag(0);
#if defined(SHENMUE_S1_SHC)
    CAME_NoOp_3(0);
#else
    FBGGFollowerControlNullsub(0);
#endif
    g_fbggRiderMotionState = -1;
}
#endif

#if !defined(SHENMUE_S1_SHC)
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void ryoUpdateFollower(Character *rider, InputSlot *input) {
    MotionInformationWork *const motion = MOTN_getMOTM(rider);
#else
void ryoUpdateFollower(Character *rider, const InputSlot *input) {
    MotionManagerWork *const manager = MOTM_GetWork(rider);
    MotionInformationWork *const motion = manager ? &manager->motion : nullptr;
#endif
    FBGGWork *const work = FBGG_GetWork(g_pTempFBGGChara);
    if (g_fbggRiderMotionState == kRiderMotionActive) {
        if (work->exitRequested) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
            g_bCameraVehicleFlag = 0;
            LGHT_SetSelectionCapacity(16);
#else
            g_cameraOverrideFlipDirectionActive = 0;
            g_suppressDefaultHudPromptIcons = 1;
#endif
            g_pControlPadController->blockedCanControl = 0;
            g_pControlPadController->state = 2;
            g_tmexValHigh = 0;
            return;
        }
#if SHENMUE_IS_DC && SHENMUE_IS_S1
        g_bCameraVehicleFlag = 1;
#else
        g_cameraOverrideFlipDirectionActive = 1;
#endif
        MOTN_UpdateMotorcycleController(rider, motion, work, input);
        return;
    }
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
    motion->motionFlags &= ~2U;
#endif
    motion->blendFrameCount = 5;
    motion->pendingAnimId = 21014;
    motion->blendMode = 0;
    motion->playbackRate = 1.0f;
    g_fbggRiderMotionState = kRiderMotionActive;
    ResetCollisionState(rider);
    ResetCollisionState(g_pTempFBGGChara);
}
#endif
