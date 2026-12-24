#include "shenmue_dc.h"
#include "s1/task/fbgg_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/fork_dc.h"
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

Character *g_pTempFBGGChara = nullptr;
int32_t g_fbggRiderMotionState = 0;
float g_fbggGauge = 0.0f;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t g_vehicleGlobalFlagGate = 0;
uint8_t g_fbggSavedControlMode = 0;
#endif
uint32_t g_vehicleRideFrameCount = 0;
Vector3 g_vehicleRightAnkleTarget = SHEN_ZERO;
Vector3 g_vehicleLeftAnkleTarget = SHEN_ZERO;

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

static constexpr float FollowerScalar(float pc, uint32_t dreamcast) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    return u32AsFloat(dreamcast);
#else
    return pc;
#endif
}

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

static void FBGGFollowerControlNullsub(int32_t unused0) {
}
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

static constexpr float kMissingSample = 99999.0f;
static constexpr double kRadiansToFixed16 = 10430.378350470464;
static constexpr float kHalfPi = 1.5707964f;
enum { kFollowerControlMode = 3 };
enum { kRiderMotionEngaged = 10 };
enum { kRiderMotionActive = 60 };
enum { kAicaEnvSetVolume = 0x10a5U };

static constexpr FBGGRowHeightRange g_fbggRowHeightRanges[5] = {{0.0f, 8, 16}, {0.0f, 63, 75}, {0.0f, 136, 141}, {7.19999981f, 208, 225}, {0.0f, 9999, 9999}};

static const float g_fbggSpeedTierThresholds[3][2] = {
    {0.73999995f, 0.27000001f}, {1.11000001f, 0.64999998f}, {1.48000002f, 1.01999998f}};

static float g_fbggLeanAngle = 0.0f;
static FBGGModelNode *g_fbggBikeModel = nullptr;
static const FBGGRowSample *g_fbggRows = nullptr;
static Vector3 g_fbggSmoothedPosition = SHEN_ZERO;
static Vector3i g_fbggSmoothedEuler = SHEN_ZERO;

static float CosineFixed16(int32_t angle) {
    return cos_fixed16(((uint16_t)(angle)));
}

static int32_t RadiansToFixed16(float radians) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    return ((uint16_t)(((int32_t)(radians * 10430.378f))));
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

static void GetPrevCurrNextSample(int32_t row, Vector3 *currentLeft, Vector3 *currentRight, Vector3 *nextLeft, Vector3 *nextRight) {
    const FBGGRowSample *const rows = g_fbggRows;
    (*currentLeft) = rows[row].left;
    (*currentRight) = rows[row].right;
    if (currentLeft->x > kMissingSample) {
        const FBGGRowSample *previous = rows + row - 1;
        while (previous->left.x > kMissingSample)
            --previous;
        currentLeft->x = previous->left.x;
        currentLeft->z = previous->left.z;
    }
    if (currentRight->x > kMissingSample) {
        const FBGGRowSample *previous = rows + row - 1;
        while (previous->right.x > kMissingSample)
            --previous;
        currentRight->x = previous->right.x;
        currentRight->z = previous->right.z;
    }
    (*nextLeft) = rows[row + 1].left;
    (*nextRight) = rows[row + 1].right;
}

static void GetRowCentreline(int32_t row, float *startX, float *startZ, float *endSumX, float *endSumZ) {
    Vector3 currentLeft = SHEN_ZERO;
    Vector3 currentRight = SHEN_ZERO;
    Vector3 nextLeft = SHEN_ZERO;
    Vector3 nextRight = SHEN_ZERO;
    GetPrevCurrNextSample(row, &(currentLeft), &(currentRight), &(nextLeft), &(nextRight));
    (*startX) = (currentRight.x + currentLeft.x) * 0.5f;
    (*startZ) = (currentRight.z + currentLeft.z) * 0.5f;
    if (nextLeft.x > kMissingSample) {
        (*endSumX) = nextRight.x + (*startX);
        (*endSumZ) = nextRight.z + (*startZ);
    } else if (nextRight.x > kMissingSample) {
        (*endSumX) = nextLeft.x + currentRight.x;
        (*endSumZ) = nextLeft.z + currentRight.z;
    } else {
        (*endSumX) = nextRight.x + nextLeft.x;
        (*endSumZ) = nextLeft.z + nextRight.z;
    }
}

static float CrossXZ(const Vector3 *point, const Vector3 *start, const Vector3 *end) {
    return (point->x - start->x) * (end->z - start->z) - (point->z - start->z) * (end->x - start->x);
}

static void KeepFarthestEdge(int32_t row, float cross, const Vector3 *start, const Vector3 *end, int32_t *bestRow, float *bestMetric) {
    const float dx = end->x - start->x;
    const float dz = end->z - start->z;
    const float metric = cross / SHEN_SQRT(dx * dx + dz * dz);
    if (metric > (*bestMetric)) {
        (*bestMetric) = metric;
        (*bestRow) = row;
    }
}

static int32_t CheckPointInRowQuad_KeepFarthest(int32_t row, const Vector3 *point, int32_t *bestRow, float *bestMetric) {
    Vector3 currentLeft = SHEN_ZERO;
    Vector3 currentRight = SHEN_ZERO;
    Vector3 nextLeft = SHEN_ZERO;
    Vector3 nextRight = SHEN_ZERO;
    float cross;
    GetPrevCurrNextSample(row, &(currentLeft), &(currentRight), &(nextLeft), &(nextRight));
    if (nextLeft.x > kMissingSample) {
        float cross;
        if (CrossXZ(point, &currentLeft, &currentRight) < 0.0f || CrossXZ(point, &nextRight, &currentLeft) < 0.0f)
            return 0;
        cross = CrossXZ(point, &currentRight, &nextRight);
        if (cross < 0.0f) {
            KeepFarthestEdge(row, cross, &currentRight, &nextRight, &((*bestRow)), &((*bestMetric)));
            return 0;
        }
        return 1;
    }
    if (nextRight.x > kMissingSample) {
        float cross;
        if (CrossXZ(point, &currentLeft, &currentRight) < 0.0f || CrossXZ(point, &currentRight, &nextLeft) < 0.0f)
            return 0;
        cross = CrossXZ(point, &nextLeft, &currentLeft);
        if (cross < 0.0f) {
            KeepFarthestEdge(row, cross, &nextLeft, &currentLeft, &((*bestRow)), &((*bestMetric)));
            return 0;
        }
        return 1;
    }
    if (CrossXZ(point, &currentLeft, &currentRight) < 0.0f || CrossXZ(point, &nextRight, &nextLeft) < 0.0f)
        return 0;
    cross = CrossXZ(point, &currentRight, &nextRight);
    if (cross < 0.0f) {
        KeepFarthestEdge(row, cross, &currentRight, &nextRight, &((*bestRow)), &((*bestMetric)));
        return 0;
    }
    cross = CrossXZ(point, &nextLeft, &currentLeft);
    if (cross < 0.0f) {
        KeepFarthestEdge(row, cross, &nextLeft, &currentLeft, &((*bestRow)), &((*bestMetric)));
        return 0;
    }
    return 1;
}

static int32_t FindRowContainingPoint(int32_t row, const Vector3 *point, int32_t *bestRow, float *bestMetric) {
    int32_t lower;
    (*bestRow) = -1;
    (*bestMetric) = -99999.0f;
    if (((uint32_t)(row)) > 273U) {
        for (row = 0; row < 274; ++row) {
            if (CheckPointInRowQuad_KeepFarthest(row, point, &((*bestRow)), &((*bestMetric))))
                return row;
        }
        return -1;
    }
    if (CheckPointInRowQuad_KeepFarthest(row, point, &((*bestRow)), &((*bestMetric))))
        return row;
    lower = row;
    while (lower > 0 || row < 273) {
        if (--lower >= 0) {
            if (CheckPointInRowQuad_KeepFarthest(lower, point, &((*bestRow)), &((*bestMetric))))
                return lower;
        } else {
            lower = 0;
        }
        if (++row < 274) {
            if (CheckPointInRowQuad_KeepFarthest(row, point, &((*bestRow)), &((*bestMetric))))
                return row;
        } else {
            row = 273;
        }
    }
    return -1;
}

static float TransformParam2D(float dz, float dx, float nextDz, float nextDx, float pointZ, float pointX) {
    return ((dz * pointX - dx * pointZ) / (dz * pointZ + dx * pointX)) / ((dz * nextDx - dx * nextDz) / (dz * nextDz + dx * nextDx));
}

static float ProjectPointOntoSegmentPairXZ(int32_t row, const Vector3 *point) {
    float dz;
    float dx;
    float nextDx;
    float nextDz;
    float denominator;
    float nextConstant;
    float currentConstant;
    float intersectionX;
    float intersectionZ;
    Vector3 currentLeft = SHEN_ZERO;
    Vector3 currentRight = SHEN_ZERO;
    Vector3 nextLeft = SHEN_ZERO;
    Vector3 nextRight = SHEN_ZERO;
    GetPrevCurrNextSample(row, &(currentLeft), &(currentRight), &(nextLeft), &(nextRight));
    dz = currentRight.z - currentLeft.z;
    dx = currentRight.x - currentLeft.x;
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
    if (0.0f > denominator)
        return TransformParam2D(dz, dx, nextDz, nextDx, intersectionZ - point->z, intersectionX - point->x);
    return TransformParam2D(dz, dx, nextDz, nextDx, point->z - intersectionZ, point->x - intersectionX);
}

static float GetRowRelativeHeadingTangent(int32_t row) {
    float dx;
    float dz;
    float sine;
    float cosine;
    float startX = 0.0f;
    float startZ = 0.0f;
    float endSumX = 0.0f;
    float endSumZ = 0.0f;
    GetRowCentreline(row, &(startX), &(startZ), &(endSumX), &(endSumZ));
    dx = endSumX * 0.5f - startX;
    dz = endSumZ * 0.5f - startZ;
    sine = sin_fixed16(((int16_t)(g_fbggRideHeading)));
    cosine = CosineFixed16(g_fbggRideHeading);
    return (dx * cosine - dz * sine) / (-(dz * cosine) - dx * sine);
}

static float GetRowSegmentLengthFromSamples(int32_t row) {
    float dx;
    float dz;
    float startX = 0.0f;
    float startZ = 0.0f;
    float endSumX = 0.0f;
    float endSumZ = 0.0f;
    GetRowCentreline(row, &(startX), &(startZ), &(endSumX), &(endSumZ));
    dx = endSumX * 0.5f - startX;
    dz = endSumZ * 0.5f - startZ;
    return SHEN_SQRT(dx * dx + dz * dz);
}

static int32_t GetRowHeadingAngle(int32_t row) {
    float startX = 0.0f;
    float startZ = 0.0f;
    float endSumX = 0.0f;
    float endSumZ = 0.0f;
    GetRowCentreline(row, &(startX), &(startZ), &(endSumX), &(endSumZ));
    return atan2_fixed16(-(endSumX * 0.5f - startX), -(endSumZ * 0.5f - startZ));
}

static float RowCentreHeight(int32_t row) {
    return (g_fbggRows[row].right.y + g_fbggRows[row].left.y) * 0.5f;
}

static float EvalRowHeightCubic(float t, float heights[4], int32_t row, int32_t start, int32_t end) {
    const float t2 = t * t;
    const float t3 = t2 * t;
    float c0 = 0.0f;
    float c1 = 0.0f;
    float c2 = 0.0f;
    float c3 = 0.0f;
    if (row == start) {
        heights[3] = 0.0f;
        c0 = ((float)(((double)(t3 * 1.5f)) - ((double)(t2)) * 2.5 + 1.0));
        c1 = t2 * 3.0f - (t3 + t3);
        c2 = t3 * 0.5f - t2 * 0.5f;
    } else if (row == end) {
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

static float EvalRowHeightCubicSlope(float t, const float heights[4], int32_t row, int32_t start, int32_t end) {
    const float threeTSquared = t * 3.0f * t;
    const float twoT = t + t;
    float c0 = 0.0f;
    float c1 = 0.0f;
    float c2 = 0.0f;
    float c3 = 0.0f;
    if (row == start) {
        c0 = ((float)(((double)(threeTSquared * 1.5f)) - ((double)(twoT)) * 2.5));
        c1 = twoT * 3.0f - (threeTSquared + threeTSquared);
        c2 = threeTSquared * 0.5f - twoT * 0.5f;
    } else if (row == end) {
        c1 = (twoT - threeTSquared * 0.5f) - 0.5f;
        c2 = (threeTSquared + threeTSquared) - twoT * 3.0f;
        c3 = (twoT * 2.0f - threeTSquared * 1.5f) + 0.5f;
    } else {
        c0 = (twoT - threeTSquared * 0.5f) - 0.5f;
        c1 = threeTSquared * 1.5f - twoT * 2.5f;
        c2 = (twoT * 2.0f - threeTSquared * 1.5f) + 0.5f;
        c3 = threeTSquared * 0.5f - twoT * 0.5f;
    }
    return ((c1 * heights[1] + c0 * heights[0]) + c2 * heights[2]) + c3 * heights[3];
}

static const FBGGRowHeightRange *FindRowHeightRange(int32_t row) {
    const FBGGRowHeightRange *range = g_fbggRowHeightRanges;
    if (row < 8)
        return nullptr;
    while (row > range->end) {
        ++range;
        if (row < range->start)
            return nullptr;
    }
    return range;
}

static void GatherRowCentreHeights(int32_t row, const FBGGRowHeightRange *range, float heights[4]) {
    if (row == range->start) {
        heights[0] = RowCentreHeight(row);
        heights[1] = RowCentreHeight(row + 1);
        heights[2] = RowCentreHeight(row + 2);
    } else if (row == range->end) {
        heights[1] = RowCentreHeight(row - 1);
        heights[2] = RowCentreHeight(row);
        heights[3] = RowCentreHeight(row + 1);
    } else {
        heights[0] = RowCentreHeight(row - 1);
        heights[1] = RowCentreHeight(row);
        heights[2] = RowCentreHeight(row + 1);
        heights[3] = RowCentreHeight(row + 2);
    }
}

static void SampleRowHeightChain(int32_t row, float t, Vector3 *output) {
    const FBGGRowHeightRange *range = g_fbggRowHeightRanges;
    if (row >= 8) {
        float heights[4] = SHEN_ZERO;
        while (row > range->end) {
            ++range;
            if (row < range->start) {
                output->y = range->baseHeight;
                return;
            }
        }
        GatherRowCentreHeights(row, range, heights);
        output->y = EvalRowHeightCubic(t, heights, row, range->start, range->end);
        return;
    }
    output->y = range->baseHeight;
}

static float GetRowPitchFromHeights(int32_t row, float t) {
    const FBGGRowSample *current;
    const FBGGRowSample *next;
    float dx;
    float dz;
    float slope;
    const FBGGRowHeightRange *const range = FindRowHeightRange(row);
    float heights[4] = SHEN_ZERO;
    if (!range)
        return 0.0f;
    GatherRowCentreHeights(row, range, heights);
    current = &(g_fbggRows[row]);
    next = &(g_fbggRows[row + 1]);
    dx = (next->right.x + next->left.x) * 0.5f - (current->right.x + current->left.x) * 0.5f;
    dz = (next->right.z + next->left.z) * 0.5f - (current->right.z + current->left.z) * 0.5f;
    slope = EvalRowHeightCubicSlope(t, heights, row, range->start, range->end);
    return SHEN_ATAN2(slope, SHEN_SQRT(dx * dx + dz * dz));
}

static int32_t ComputeRowFollowerPitch(const Vector3 *position, float frontOffset, float rearOffset, int32_t row, float t, float tangent) {
    int32_t tangentAngle;
    Vector3 front;
    Vector3 rear;
    int32_t bestRow;
    float bestMetric;
    int32_t frontRow;
    int32_t rearRow;
    float rearT;
    float frontT;
    const float rowPitch = GetRowPitchFromHeights(row, t);
    FBGGPushMatrix();
    Matrix4x4_preTranslate(position->x, position->y, position->z);
    tangentAngle = RadiansToFixed16(tangent);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(g_fbggRideHeading - tangentAngle)));
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(RadiansToFixed16(rowPitch))));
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
    bestRow = -1;
    bestMetric = 0.0f;
    frontRow = FindRowContainingPoint(row, &front, &(bestRow), &(bestMetric));
    if (frontRow == -1)
        frontRow = bestRow;
    rearRow = FindRowContainingPoint(row, &rear, &(bestRow), &(bestMetric));
    if (rearRow == -1)
        rearRow = bestRow;
    rearT = ProjectPointOntoSegmentPairXZ(rearRow, &rear);
    frontT = ProjectPointOntoSegmentPairXZ(frontRow, &front);
    SampleRowHeightChain(frontRow, frontT, &(front));
    SampleRowHeightChain(rearRow, rearT, &(rear));
    return atan2_fixed16(front.y - rear.y, rearOffset - frontOffset);
}

static void AdvanceRowPointForward(int32_t row, float t, Vector3 *output) {
    float length = GetRowSegmentLengthFromSamples(row);
    const float remaining = (1.0f - t) * length;
    float startX = 0.0f;
    float startZ = 0.0f;
    float endSumX = 0.0f;
    float endSumZ = 0.0f;
    float along = 0.0f;
    if (80.0f > remaining) {
        float needed = 80.0f - remaining;
        int32_t next = row + 1;
        int32_t steps = 1;
        for (;;) {
            if (next > 273) {
                GetRowCentreline(273, &(startX), &(startZ), &(endSumX), &(endSumZ));
                along = needed / length + 1.0f;
                break;
            }
            length = GetRowSegmentLengthFromSamples(next);
            if (needed > length) {
                ++steps;
                needed -= length;
                ++next;
                if (steps < 273)
                    continue;
            }
            GetRowCentreline(row + steps, &(startX), &(startZ), &(endSumX), &(endSumZ));
            along = needed / length;
            break;
        }
    } else {
        GetRowCentreline(row, &(startX), &(startZ), &(endSumX), &(endSumZ));
        along = 80.0f / length + t;
    }
    output->x = along * (endSumX * 0.5f - startX) + startX;
    output->z = along * (endSumZ * 0.5f - startZ) + startZ;
}

static bool CornerCrossesRowEdge(
    SHEN_CREF(Vector3) corner, SHEN_CREF(Vector3) outerStart, SHEN_CREF(Vector3) edgeStart, SHEN_CREF(Vector3) edgeEnd, SHEN_CREF(Vector3) outerEnd) {
    return !(0.0f > CrossXZ(&corner, &outerStart, &edgeStart)) && !(0.0f > CrossXZ(&corner, &edgeStart, &edgeEnd)) && !(0.0f > CrossXZ(&corner, &edgeEnd, &outerEnd));
}

static Vector3 OuterRowPoint(const Vector3 *edge, const Vector3 *opposite) {
    Vector3 point;
    point.x = edge->x - (opposite->x - edge->x);
    point.y = 0.0f;
    point.z = edge->z - (opposite->z - edge->z);
    return point;
}

static bool SnapPointToRowQuad(int32_t row, Vector3 *candidate, const Vector3 *previous, int32_t previousHeading, int32_t steer, int32_t *side) {
    float steerSine;
    float leftX;
    float rightX;
    float forwardX;
    float forwardZ;
    int32_t segment;
    const int32_t heading = g_fbggRideHeading;
    const FBGGRowSample *rows;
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
    rows = g_fbggRows;
    for (segment = row - 1; segment <= row + 1; ++segment) {
        const FBGGRowSample *start;
        const FBGGRowSample *end;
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
        if ((segment == row - 1 && row == 0) || (segment == row + 1 && row == 273))
            continue;
        start = &(rows[segment]);
        end = &(rows[segment + 1]);
        hit = false;
        hitSide = 0;
        hitCorner = 0;
        leftCorner = (end->left.z - start->left.z) * forwardZ + (end->left.x - start->left.x) * forwardX > 0.0f ? 0 : 1;
        if (CornerCrossesRowEdge(corners[leftCorner], OuterRowPoint(&start->left, &start->right), start->left, end->left, OuterRowPoint(&end->left, &end->right))) {
            hit = true;
            hitCorner = leftCorner;
        }
        rightCorner = (end->right.x - start->right.x) * forwardX + (end->right.z - start->right.z) * forwardZ > 0.0f ? 1 : 0;
        if (CornerCrossesRowEdge(
                corners[rightCorner], OuterRowPoint(&end->right, &end->left), end->right, start->right, OuterRowPoint(&start->right, &start->left))) {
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

static void UpdateRowAttachmentTarget(FBGGWork *work, const Vector3 *position, int32_t row, int32_t side) {
    float t;
    Vector3 currentLeft;
    Vector3 currentRight;
    Vector3 nextLeft;
    Vector3 nextRight;
    Vector3 *edgeStart;
    Vector3 *edgeEnd;
    const int32_t heading = g_fbggRideHeading;
    const float sine = sin_fixed16(((int16_t)(heading)));
    const float reach = g_fbggGauge + 1.153f;
    const float cosine = CosineFixed16(heading);
    Vector3 probe;
    int32_t bestRow;
    float bestMetric;
    probe.x = position->x - reach * sine;
    probe.y = 0.0f;
    probe.z = position->z - cosine * reach;
    bestRow = -1;
    bestMetric = 0.0f;
    row = FindRowContainingPoint(row, &probe, &(bestRow), &(bestMetric));
    if (row == -1)
        row = bestRow;
    t = ProjectPointOntoSegmentPairXZ(row, &probe);
    memset(&(currentLeft), 0, sizeof(currentLeft));
    memset(&(currentRight), 0, sizeof(currentRight));
    memset(&(nextLeft), 0, sizeof(nextLeft));
    memset(&(nextRight), 0, sizeof(nextRight));
    GetPrevCurrNextSample(row, &(currentLeft), &(currentRight), &(nextLeft), &(nextRight));
    edgeStart = side ? &(currentRight) : &(currentLeft);
    edgeEnd = side ? &(nextRight) : &(nextLeft);
    work->roadEdgeContactPosition.z = (edgeEnd->z - edgeStart->z) * t + edgeStart->z;
    work->roadEdgeContactPosition.x = (edgeEnd->x - edgeStart->x) * t + edgeStart->x;
    SampleRowHeightChain(row, t, &(work->roadEdgeContactPosition));
    work->roadEdgeContactPosition.y += FollowerScalar(0.80000001f, 0x3f4cccccU);
}

static float FBGGLinearRowHeight(int32_t row, float t) {
    Vector3 currentLeft = SHEN_ZERO;
    Vector3 currentRight = SHEN_ZERO;
    Vector3 nextLeft = SHEN_ZERO;
    Vector3 nextRight = SHEN_ZERO;
    GetPrevCurrNextSample(row, &(currentLeft), &(currentRight), &(nextLeft), &(nextRight));
    return ((((nextRight.y + nextLeft.y) - currentLeft.y) - currentRight.y) * 0.5f) * t + (currentRight.y + currentLeft.y) * 0.5f;
}

static void UpdateRowFollowerPose(FBGGWork *work) {
    Vector3 bikePosition;
    Vector3 probe;
    int32_t bestRow;
    float bestMetric;
    float baseHeight;
    int32_t rowHeading;
    int32_t rowPitch;
    float headingCosine;
    float headingSine;
    Vector3 step;
    Vector3 five;
    Vector3 ten;
    int32_t tenBest;
    int32_t fiveBest;
    int32_t tenRow;
    int32_t fiveRow;
    float tenHeight;
    float fiveHeight;
    bool useTen;
    Vector3 *target;
    float targetHeight;
    float dx;
    float dz;
    int32_t pitch;
    int32_t row;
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

    bestRow = -1;
    bestMetric = 0.0f;
    row = FindRowContainingPoint(-1, &probe, &(bestRow), &(bestMetric));
    if (row == -1)
        row = bestRow;
    t = ProjectPointOntoSegmentPairXZ(row, &probe);
    baseHeight = FBGGLinearRowHeight(row, t);
    rowHeading = GetRowHeadingAngle(row);
    rowPitch = RadiansToFixed16(GetRowPitchFromHeights(row, t));
    FBGGResetMatrix();
    headingCosine = CosineFixed16(rowHeading);
    headingSine = sin_fixed16(((int16_t)(rowHeading)));
    Matrix4x4_RotateAroundY(headingSine, headingCosine);
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(rowPitch)));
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

    tenBest = -1;
    fiveBest = -1;
    tenRow = FindRowContainingPoint(-1, &ten, &(tenBest), &(bestMetric));
    fiveRow = FindRowContainingPoint(row, &five, &(fiveBest), &(bestMetric));
    if (tenRow == -1)
        tenRow = tenBest;
    if (fiveRow == -1)
        fiveRow = fiveBest;
    tenHeight = FBGGLinearRowHeight(tenRow, ProjectPointOntoSegmentPairXZ(tenRow, &ten));
    fiveHeight = FBGGLinearRowHeight(fiveRow, ProjectPointOntoSegmentPairXZ(fiveRow, &five));
    useTen = tenHeight - baseHeight > (fiveHeight - baseHeight) + (fiveHeight - baseHeight);
    target = useTen ? &(ten) : &(five);
    targetHeight = useTen ? tenHeight : fiveHeight;
    dx = target->x - probe.x;
    dz = target->z - probe.z;
    pitch = atan2_fixed16(targetHeight - baseHeight, SHEN_SQRT(dx * dx + dz * dz));
    FBGGResetMatrix();
    Matrix4x4_RotateAroundY(headingSine, headingCosine);
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(pitch)));
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(g_fbggRideHeading - rowHeading)));
    work->lienProxyRotation = FBGGEulerAngles();
    work->lienProxyPosition.x = probe.x;
    work->lienProxyPosition.y = baseHeight + FollowerScalar(0.15000001f, 0x3e199999U);
    work->lienProxyPosition.z = probe.z;
    Matrix4x4_Pop(1);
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

static float ComputeLeanAngleFromTurnDemand(float demand) {
    const float demandSquared = demand * demand;
    const float denominator = demandSquared + FollowerScalar(1.329409f, 0x3faa2a10U);
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const float minimumCosine = SHEN_SIN(1.5707963f - 1.1780971f);
#else
    const float minimumCosine = SHEN_SIN(kHalfPi - ((float)(1.1780972480773926)));
#endif
    const float cosine = MaxScalar(minimumCosine,
        (SHEN_SQRT(FollowerScalar(0.1647801f, 0x3e28bc19U) - (FollowerScalar(0.39250231f, 0x3ec8f60aU) - demandSquared) * denominator) -
            FollowerScalar(0.40593114f, 0x3ecfd633U)) /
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
}

static int32_t FBGGSmoothAngle(int32_t current, int32_t angle, float smoothing) {
    const int32_t step = ((int32_t)(((float)(((int16_t)(angle)) - current)) * smoothing));
    return ((int32_t)(((int16_t)(current + step))));
}

static void MOTN_UpdateRowFollowerController(Character *rider, MotionInformationWork *motion, FBGGWork *work, const InputSlot *input) {
    Vector3i pedalRotation;
    Vector3 pedalOffset;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#else
    int32_t frameMode;
#endif
    FBGGModelNode *bikeModel;
    float lateral;
    int32_t heading;
    float gauge;
    float steeringAngle;
    int32_t row;
    float velocity;
    float previousTarget;
    int32_t drift;
    int32_t weave;
    int32_t previousHeading;
    Vector3 startPosition;
    int32_t bestRow;
    float bestMetric;
    float rowT;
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
    Vector3i bikeRotation;
    Vector3i riderRotation;
    float steerSine;
    Vector3 offset;
    float bobGauge;
    uint32_t bobPhase;
    uint16_t animation;
    Vector3 pedalTranslation;
    int32_t enginePitch;
    int32_t engineEffect;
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
        gauge = 0.37099999f;
        g_fbggRideHeading = 0;
        g_fbggLeanAngle = 0.0f;
        work->rowIndex = 0;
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
    row = work->rowIndex;
    velocity = work->steeringVelocity;
    previousTarget = work->previousSteeringTarget;
    drift = work->driftAccumulator;
    weave = work->weaveAccumulator;
    g_fbggRows = work->rows;
    g_turnYawOffsetActive = 1;
    previousHeading = heading;
    g_turnYawOffsetFromAccum = heading;
    g_ctrlLookAtEnabled = 0;
    if (bike)
        startPosition = bike->entity.node.position;
    else
        memset(&startPosition, 0, sizeof(startPosition));
    bestRow = -1;
    bestMetric = 0.0f;
    row = FindRowContainingPoint(row, &startPosition, &(bestRow), &(bestMetric));
    rowT = ProjectPointOntoSegmentPairXZ(row != -1 ? row : bestRow, &startPosition);
    tangent = GetRowRelativeHeadingTangent(row);

    if ((input->held & 0x80U) != 0) {
        gauge += (FollowerScalar(0.004f, 0x3b83126eU) / (((float)(work->speedTier)) * 0.5f + 1.0f)) * FollowerScalar(0.80000001f, 0x3f4cccccU);
        g_fbggGauge = gauge;
        if (gauge > 1.4809999f) {
            g_fbggGauge = 1.4809999f;
            gauge = 1.4809999f;
        }
    } else {
        gauge += gauge > 1.02f ? FollowerScalar(-0.006f, 0xbbc49ba5U) : FollowerScalar(-0.003f, 0xbb449ba5U);
        g_fbggGauge = gauge;
    }
    brakeCommand = kAicaEnvSetVolume;
    brakeVolume = 0;
    if ((input->held & 0x40U) != 0) {
        g_fbggGauge = gauge + -0.01f;
        shenExecuteAICACommand(kAicaEnvSetVolume, work->brakeSoundBank, 127);
        brakeCommand = 0xa6U;
        brakeVolume = FBGGInputLeftTrigger(input) >> 1;
    }
    shenExecuteAICACommand(brakeCommand, work->brakeSoundBank, brakeVolume);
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
    if (0.37099999f > gauge) {
        gauge = 0.37099999f;
        g_fbggGauge = gauge;
    } else if (FollowerScalar(0.001f, 0x3a83126eU) > gauge) {
        gauge = 0.0f;
        stalled = true;
        g_fbggGauge = gauge;
    }
    if ((input->pressedPriority & 0x80U) != 0 && FollowerScalar(0.74000001f, 0x3f3d70a3U) > gauge) {
        shenExecuteAICACommand(0x304a9U, 0, 0);
        gauge = g_fbggGauge;
    }

    maximumVelocity = (gauge - FollowerScalar(0.37f, 0x3ebd70a3U)) * 0.08f + 0.08f;
    acceleration = (gauge - FollowerScalar(0.37f, 0x3ebd70a3U)) * 0.005f + 0.015f;
    target = 0.0f;
    if ((input->held & 0xc000U) != 0) {
        const float magnitude = (input->held & 0x2000U) != 0 ? FollowerScalar(0.78539819f, 0x3f490fdaU) : FollowerScalar(0.62831855f, 0x3f20d97aU);
        target = ((int16_t)(input->held)) < 0 ? -magnitude : magnitude;
    } else if (FBGGInputSteering(input) != 0x80U) {
        const int32_t average = (FBGGInputSteering(input) + ((int32_t)(work->previousSteeringInput))) / 2;
        target = ((float)(128 - average)) * FollowerScalar(0.78539819f, 0x3f490fdaU) * 0.0078125f;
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
    if (FollowerScalar(0.92592502f, 0x3f6d096bU) > gauge) {
        shenExecuteAICACommand(kAicaEnvSetVolume, work->driftSoundBank, 0);
        drift = drift > 16 ? drift - 16 : drift < -16 ? drift + 16 : 0;
    } else if (!(FollowerScalar(0.62831855f, 0x3f20d97aU) > SHEN_FABS(steeringAngle)) && !(0.0f > target * steeringAngle) && (input->held & 0x80U) != 0) {
        int32_t driftPitch;
        int32_t triggerStep;
        const float intensity = ((gauge - FollowerScalar(0.92592502f, 0x3f6d096bU)) / FollowerScalar(0.57407498f, 0x3f12f695U) * 0.69999999f +
                                    FollowerScalar(0.30000001f, 0x3e999999U)) *
            (((float)(drift)) * 0.00390625f * FollowerScalar(0.80000001f, 0x3f4cccccU) + FollowerScalar(0.2f, 0x3e4cccccU)) * 127.0f;
        driftPitch = ((int32_t)(SHEN_FABS(((double)(intensity)))));
        shenExecuteAICACommand(kAicaEnvSetVolume, work->driftSoundBank, 127);
        shenExecuteAICACommand(0xa6U, work->driftSoundBank, driftPitch);
        triggerStep = FBGGInputRightTrigger(input) >> 5;
        if (0.0f > steeringAngle && drift > -249)
            drift -= drift > 0 ? 16 : triggerStep;
        else if (steeringAngle > 0.0f && drift < 249)
            drift += drift < 0 ? 16 : triggerStep;
    } else {
        int32_t decay;
        shenExecuteAICACommand(kAicaEnvSetVolume, work->driftSoundBank, 0);
        decay = FollowerScalar(0.62831855f, 0x3f20d97aU) > SHEN_FABS(steeringAngle) ? 16 : 2;
        if (drift > 0)
            drift = drift - decay < 0 ? 0 : drift - decay;
        else if (drift < 0)
            drift = drift + decay > 0 ? 0 : drift + decay;
    }
    gauge = g_fbggGauge;
    if (drift == 0)
        lateralActive = false;
    else
        lateral = ((gauge - FollowerScalar(0.92592502f, 0x3f6d096bU)) / FollowerScalar(0.57407498f, 0x3f12f695U) * FollowerScalar(0.80000001f, 0x3f4cccccU) +
                      FollowerScalar(0.2f, 0x3e4cccccU)) *
            0.75f * (((float)(drift)) * 0.00390625f);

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
        const float byGauge = gauge / 0.06999999f;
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
        const float arc = (1.0f - leanCosine) * FollowerScalar(0.35206521f, 0x3eb441e3U) + leanCosine;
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
    if (!stalled && row != -1) {
        Vector3 previousPosition;
        if (bike)
            previousPosition = bike->entity.node.position;
        else
            memset(&previousPosition, 0, sizeof(previousPosition));
        snapped = SnapPointToRowQuad(row, &(position), &previousPosition, previousHeading, steer, &(side));
    }
    if (snapped) {
        if (gauge > FollowerScalar(0.37037f, 0x3ebda122U))
            g_fbggGauge = gauge - work->gaugeDecay;
        if (row < 142 || (row == 142 && 0.8 > ((double)(rowT)))) {
            shenExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeSoundBank, 127);
            shenExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeLateSoundBank, 0);
            shenExecuteAICACommand(0xa6U, work->edgeScrapeSoundBank, ((int32_t)((g_fbggGauge - FollowerScalar(0.37f, 0x3ebd70a3U)) * 112.389f)));
        } else {
            shenExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeSoundBank, 0);
            shenExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeLateSoundBank, 127);
            shenExecuteAICACommand(0xa6U, work->edgeScrapeLateSoundBank,
                ((int32_t)((g_fbggGauge - FollowerScalar(0.37f, 0x3ebd70a3U)) * FollowerScalar(56.637001f, 0x42628c49U) + 64.0f)));
        }
        if (SHEN_FABS(clampedTangent) > FollowerScalar(0.1f, 0x3dccccccU))
            g_fbggRideHeading = AddFixed16(g_fbggRideHeading, -AtanToFixed16(clampedTangent * FollowerScalar(0.2f, 0x3e4cccccU)));
        work->roadEdgeContact = 1;
        UpdateRowAttachmentTarget(work, &position, row, side);
        if (work->roadEdgeContactDebounce == 0) {
            ++g_playerStats.pages.motorcycleRoadEdgeHitCount;
            ++work->roadEdgeContactDebounce;
        } else if (work->roadEdgeContactDebounce < 5) {
            ++work->roadEdgeContactDebounce;
        }
    } else {
        shenExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeSoundBank, 0);
        shenExecuteAICACommand(kAicaEnvSetVolume, work->edgeScrapeLateSoundBank, 0);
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
    row = FindRowContainingPoint(row, &position, &(bestRow), &(bestMetric));
    rowT = ProjectPointOntoSegmentPairXZ(row, &position);
    SampleRowHeightChain(row, rowT, &(position));
    position.y += FollowerScalar(0.05f, 0x3d4cccccU);
    g_motnCameraFollowAngle = RadiansToFixed16(turnAngle);
    euler.x = ComputeRowFollowerPitch(&position, -1.153f, FollowerScalar(0.62650001f, 0x3f20624dU), row, rowT, clampedTangent);
    euler.y = g_fbggRideHeading;
    euler.z = steer;
    if (frameMode >= 0) {
        g_fbggSmoothedEuler.x = FBGGSmoothAngle(g_fbggSmoothedEuler.x, euler.x, smoothing);
        g_fbggSmoothedEuler.y = FBGGSmoothAngle(g_fbggSmoothedEuler.y, euler.y, smoothing);
        g_fbggSmoothedEuler.z = FBGGSmoothAngle(g_fbggSmoothedEuler.z, euler.z, smoothing);
        euler = g_fbggSmoothedEuler;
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
    riderRotation = FBGGEulerAngles();
    if (rider)
        rider->entity.node.rotation = riderRotation;
    work->shadowProxyRotation = riderRotation;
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
        motion->forcedFrameTime = SHEN_FMA(-SHEN_FABS(steeringAngle), 58.568996f, 95.0f);
#else
        motion->forcedFrameTime = ((float)(95.0 - steerMagnitude * 58.569000244140625));
#endif
    }
    motion->motionFlags &= ~2U;
    motion->pendingAnimId = animation;
    AdvanceRowPointForward(row, rowT, &(position));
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
    if (row < 142 || (row == 142 && 0.8 > ((double)(rowT)))) {
        shenExecuteAICACommand(kAicaEnvSetVolume, work->engineSoundBank, 127);
        engineEffect = -64;
    } else {
        shenExecuteAICACommand(kAicaEnvSetVolume, work->engineSoundBank, 110);
    }
    shenExecuteAICACommand(0x40a5U, work->engineSoundBank, engineEffect);
    shenExecuteAICACommand(0xa6U, work->engineSoundBank, enginePitch);
    UpdateRowFollowerPose(work);
    ++g_vehicleRideFrameCount;
    work->previousSteeringTarget = target;
    work->steeringAngle = steeringAngle;
    work->steeringVelocity = newVelocity;
    work->rowIndex = row;
    work->driftAccumulator = drift;
    work->weaveAccumulator = clampedWeave;
    if (g_entryPoint != 2U)
        ++g_playerStats.pages.motorcycleRideFrameCountTotal;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
uint32_t VEHI_GetRideFrameCount() {
    return g_vehicleRideFrameCount;
}
#endif

FBGGWork *FBGG_GetWork(Character *character) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    return ((FBGGWork *)(GetHeapMemoryForMODL(character, kFBGGComponent)));
#else
    CharacterComponentNode *const component = HLib_GetCharacterComponent(character, kFBGGComponent);
    return component ? ((FBGGWork *)(component + 1)) : nullptr;
#endif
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

void FBGG_EnterFollowerControl();
#endif

void LoadAndSetupFBGG(Character *character) {
    FBGGWork *work;
    const char *const sounds[8] = {nullptr, nullptr, "bgm076.snd", "e1dobmin.snd", nullptr, nullptr, nullptr, nullptr};
    FBGGModelNode *model;
    work = ((FBGGWork *)(AllocateHeapMemoryMODL(character, kFBGGComponent, sizeof(FBGGWork), nullptr)));
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SetHeapMemoryDrawCallback(character, kFBGGComponent, FBGG_Callback);
#else
    if (character)
        HLib_GetCharacterComponent(character, kFBGGComponent)->drawCallback = FBGG_Callback;
#endif
    work->riderEngaged = 0;
    work->reserved00c = 0.0f;
    work->speedTier = 0;
    work->reserved010 = 0.0f;
    work->reserved014 = 0.0f;
    model = ((FBGGModelNode *)(character->model));
    if (!model || ((int8_t)(FBGG_CaptureModelNodePositions(model, work))))
        return;
    work->previousSteeringInput = 0x80;
    work->rows = ((const FBGGRowSample *)(ReadFile("scene/03/FBGG", "COLI.BIN", SHEN_NAME4('C', 'O', 'L', 'I'))));
    work->initializeRequested = 0;
    work->exitRequested = 0;
    work->gaugeDecayTier = 0;
    work->gaugeDecay = FollowerScalar(0.05f, 0x3d4cccccU);
    work->rowIndex = 0;
    work->steeringAngle = 0.0f;
    work->steeringVelocity = 0.0f;
    work->previousSteeringTarget = 0.0f;
    work->driftAccumulator = 0;
    work->weaveAccumulator = 0;
    work->roadEdgeContactDebounce = 0;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SND_LoadSND(g_sceneId, sounds);
#else
    SND_LoadSND(sounds);
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SOND_ExecuteAICACommand(0x4ea8U, 0, 0);
    SOND_ExecuteAICACommand(0x04a0U, 2, 110);
    FBGG_LoadSoundBanks(work);
    LGHT_SetLightIntensityRadius(400.0f);
    LGHT_SetSelectionCapacity(24);
    g_pTempFBGGChara = character;
    FBGG_EnterFollowerControl();
#else
    shenExecuteAICACommand(0x4ea8U, 0, 0);
    shenExecuteAICACommand(0x04a0U, 2, 110);
    work->engineSoundBank = ExecuteAICACommand_Wrapper(0x103U);
    work->brakeSoundBank = ExecuteAICACommand_Wrapper(0x105U);
    work->driftSoundBank = ExecuteAICACommand_Wrapper(0x104U);
    work->edgeScrapeSoundBank = ExecuteAICACommand_Wrapper(0x106U);
    work->edgeScrapeLateSoundBank = ExecuteAICACommand_Wrapper(0x107U);
    work->engineSoundBank = ExecuteAICACommand_Wrapper(0x103U);
    LGHT_SetLightIntensityRadius(400.0f);
    g_pTempFBGGChara = character;
    useAnalogInput = 0;
    g_pControlPadController->controlMode = kFollowerControlMode;
    UI_SetConversationPromptSceneEnabled(false);
#endif
}

void FBGG_Callback(Character *character, void *rawWork) {
    FBGGWork *const work = ((FBGGWork *)(rawWork));
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    if (!g_vehicleGlobalFlagGate)
        g_vehicleMountAnimationActive = 0;
#else
    g_vehicleGlobalFlag = g_vehicleGlobalFlagGate ? g_vehicleGlobalFlag : 0;
#endif
    if (work->riderEngaged || g_pControlPadController->controlMode == kFollowerControlMode)
        return;
    g_inputState.slots[0].pressedPriority = 0;
    g_fbggBikeModel = ((FBGGModelNode *)(character->model));
    g_pTempFBGGChara = character;
    work->riderEngaged = 1;
    g_fbggRiderMotionState = kRiderMotionEngaged;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    g_followerRetainedControl = 0;
    FBGGFollowerControlNullsub(1);
    g_followerControlState.state = 0;
    g_followerControlState.value = 0;
    g_followerControlState.enabled = 0;
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void FBGG_EnterFollowerControl() {
    g_fbggSavedControlMode = ((uint8_t)(ryoGetControlMode()));
    navSetControlMode(kFollowerControlMode);
    CAME_SetAnalogInputEnabled(0);
    UI_ICONSetSystemMenuInputEnabled(0);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1

static void SetCameraVehicleFlag(int32_t enabled) {
    if (enabled)
        g_bCameraVehicleFlag = 1;
    else
        g_bCameraVehicleFlag = 0;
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
    FBGGFollowerControlNullsub(0);
    g_fbggRiderMotionState = -1;
}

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
        MOTN_UpdateRowFollowerController(rider, motion, work, input);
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

