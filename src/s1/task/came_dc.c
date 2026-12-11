#include "common/types_dc.h"
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include <umachine.h>
static float NativeDot3(const float *first, const float *second) {
    float a[4];
    float b[4];
    a[0] = first[0];
    a[1] = first[1];
    a[2] = first[2];
    a[3] = 0.0f;
    b[0] = second[0];
    b[1] = second[1];
    b[2] = second[2];
    b[3] = 0.0f;
    return fipr(a, b);
}
#endif
#include "s1/task/came_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/char_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/fork_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/motion_dc.h"
#include "s1/collision_dc.h"
#include "s1/input_dc.h"
#include "s1/legacy_renderer_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/builtin_models_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include <mathf.h>

#include <string.h>

void SRCH_ReleaseLockOnCamera();
void Vector3_Difference(Vector3 *out, const Vector3 *first, const Vector3 *second);

int32_t g_cameraFollowControlMode = 0;
int32_t g_cameraFollowTargetMode = 0;
int32_t g_numFramesActive = 0;
float g_cameraDeltaTimeRampStep = 0.0f;
float g_cameraFollowBlendRate = 0.0f;
float distanceFromRyoForCamera = 0.0f;
float MaxCameraDistanceOffset = 0.0f;
uint8_t g_cameraStateWriteDisabled = 0;
uint32_t g_animatedCameraFlags = 0;
int32_t g_cameraSequenceHold = 0;
int32_t g_tmp_cam_rot_z_adj = 0;
Vector3 g_tmp_interpolated_camrot = SHEN_ZERO;
float g_cam_shake_prev = 0.0f;
float g_cam_shake_curr = 0.0f;
float g_cam_shake_damp = 0.0f;
int32_t g_CameraZoomState = 0;
float g_tmp_cam_factor = 0.0f;
int32_t g_Fov_CameraMode = 0;
int32_t g_LookAroundViewMode = 0;
int32_t g_NeedsCameraUpdate = 0;
int32_t g_faceCameraSavedFieldOfView = 0;
int32_t g_cameraOverrideMode = 0;
int32_t g_cameraAuthorMode = 0;
int32_t g_CameraFOVState = 0;
int32_t g_CameraOverrideActiveFlag = 0;
int32_t g_cameraFocusMode = 0;
int32_t g_faceCameraTransitionFrame = 0;
Vector3 g_faceCameraPreviousEye = SHEN_ZERO;
Vector3 g_faceCameraOuterEye = SHEN_ZERO;
Vector3 g_faceCameraTransitionStep = SHEN_ZERO;
Vector3 g_smoothedCameraEye = SHEN_ZERO;
Vector3 g_smoothedCameraTarget = SHEN_ZERO;

int32_t g_terrainCameraAdjustmentEnabled = 0;
int32_t g_terrainCameraAdjustmentState = 0;
const Vector3 *g_terrainCameraTargetAnchor = nullptr;
Vector3 g_terrainCameraTargetStorage = SHEN_ZERO;
Vector3 g_cameraTerrainOrigin = SHEN_ZERO;
CameraTerrainVertex *g_cameraTerrainGrid = nullptr;
int32_t g_cameraTerrainGridDimension = 0;
Vector2 g_cameraTerrainExtents = SHEN_ZERO;
const CameraTerrainMeshPrefix *g_cameraTerrainMesh = nullptr;
int32_t isScriptedCameraActive = 0;
int32_t isPerspectiveTransitionActive = 0;
int32_t g_developerCameraEnabled = 0;
int32_t g_developerCameraCapturePending = 0;
int32_t g_dCameraState = 0;

float CameraDistanceFromPlayer = 0.0f;
float CameraHeightAbovePlayer = 0.0f;
float CameraHeightAbovePlayer_MAX = 0.0f;
float CameraYAngle = 0.0f;
int32_t g_bIsConversationCamInactive = 0;
int32_t g_CameraCollisionEnabled = 0;
int32_t g_cam_frm_counter = 0;
int32_t g_playerFollowUpdateState = 0;
float g_followCameraFacingBlend = 0.0f;
int32_t playerFacingAngle = 0;
float g_followCameraCollisionDistance = 0.0f;
float g_CameraRetractionLimit = 0.0f;
int32_t g_followCameraFacingMode = 0;
float g_followCameraTargetBlendRate = 0.0f;
float g_followCameraProbeDistance = 0.0f;
float g_CameraBlendProgress = 0.0f;
float g_CameraBlendSpeed = 0.0f;
int32_t g_followCameraFadeFrames = 0;
int32_t g_cam1_intersect_status = 0;
Vector3 g_tmp_velocity_vec_0 = SHEN_ZERO;
Vector3 g_tmp_velocity_vec = SHEN_ZERO;
int32_t g_VF_camera_active = 0;
uint32_t g_combatCameraAvailability = 0;
typedef struct CombatCameraState {
    VFMADataPrefix *work;
    Vector3 eye;
    Vector3 target;
    Vector3 framingOffset;
    int16_t pitch;
    int16_t yaw;
} CombatCameraState;
CombatCameraState g_combatCamera = SHEN_ZERO;
CameraPointSmoothingWork g_combatCameraEyeSmoothing = SHEN_ZERO;
CameraPointSmoothingWork g_combatCameraTargetSmoothing = SHEN_ZERO;
int32_t g_combatCameraFocusFrames = 0;
int32_t g_combatCameraInterveningFrames = 0;
int32_t g_combatCameraDuelFrames = 0;
int32_t g_combatCameraCollisionFrames = 0;
int32_t g_combatCameraOrbitHoldFrames = 0;
int16_t g_combatCameraOrbitYaw = 0;
int32_t g_combatCameraOrbitDirection = 1;
Character *g_twoCharacterSubjects[2] = {0};
MotionInformationPrefix *g_twoCharacterMotions[2] = {0};
uint32_t g_twoCharacterSubjectFlags[2] = {0};
uint32_t g_twoCharacterSubjectAuxiliaryFlags[2] = {0};
CameraTrackedPointWork g_twoCharacterSubjectPoints[2] = {0};
CameraTrackedPointWork g_twoCharacterEye = SHEN_ZERO;
CameraTrackedPointWork g_twoCharacterTarget = SHEN_ZERO;
float g_twoCharacterParameters[21] = {0};
int32_t g_twoCharacterGeometryProfile = 0;
int32_t g_twoCharacterHalfFieldOfView = 0;
uint32_t g_twoCharacterCameraFlags = 0;
int32_t g_twoCharacterResetFrames = 0;
int32_t g_twoCharacterPreset = 0;
int32_t g_twoCharacterTargetPreset = 0;
int32_t g_twoCharacterYaw = 0;
float g_twoCharacterYawVelocity = 0.0f;
int32_t g_twoCharacterYawHoldFrames = 0;
CameraParameterAssignment g_twoCharacterParameterPresets[5][10] = {
    {
        {&g_twoCharacterSubjectPoints[0].deadZone, 0.3200000f},
        {&g_twoCharacterSubjectPoints[1].deadZone, 0.3200000f},
        {&g_twoCharacterEye.deadZone, 0.39999998f},
        {&g_twoCharacterTarget.deadZone, 0.2400000f},
        {&g_twoCharacterParameters[2], 13.75000f},
        {&g_twoCharacterParameters[4], 0.095999994f},
        {&g_twoCharacterParameters[18], 0.1600000f},
        {&g_twoCharacterParameters[19], 0.3200000f},
        {&g_twoCharacterParameters[20], 2.800000f},
        {0, 0.0f}},
    {
        {&g_twoCharacterSubjectPoints[0].deadZone, 0.6400000f},
        {&g_twoCharacterSubjectPoints[1].deadZone, 0.6400000f},
        {&g_twoCharacterEye.deadZone, 0.79999996f},
        {&g_twoCharacterTarget.deadZone, 0.4800000f},
        {&g_twoCharacterParameters[2], 27.50000f},
        {&g_twoCharacterParameters[4], 0.015999999f},
        {&g_twoCharacterParameters[18], 0.0f},
        {&g_twoCharacterParameters[19], 0.39999998f},
        {&g_twoCharacterParameters[20], 3.1999999f},
        {0, 0.0f}},
    {
        {&g_twoCharacterSubjectPoints[0].deadZone, 0.6400000f},
        {&g_twoCharacterSubjectPoints[1].deadZone, 0.6400000f},
        {&g_twoCharacterEye.deadZone, 0.79999996f},
        {&g_twoCharacterTarget.deadZone, 0.4800000f},
        {&g_twoCharacterParameters[2], 27.50000f},
        {&g_twoCharacterParameters[4], 0.015999999f},
        {&g_twoCharacterParameters[18], 1.59999991f},
        {&g_twoCharacterParameters[19], 0.2400000f},
        {&g_twoCharacterParameters[20], 2.3999999f},
        {0, 0.0f}},
    {
        {&g_twoCharacterSubjectPoints[0].deadZone, 0.6400000f},
        {&g_twoCharacterSubjectPoints[1].deadZone, 0.6400000f},
        {&g_twoCharacterEye.deadZone, 0.79999996f},
        {&g_twoCharacterTarget.deadZone, 0.4800000f},
        {&g_twoCharacterParameters[2], 27.50000f},
        {&g_twoCharacterParameters[4], 0.015999999f},
        {&g_twoCharacterParameters[18], -0.39999998f},
        {&g_twoCharacterParameters[19], 0.3200000f},
        {&g_twoCharacterParameters[20], 2.3999999f},
        {0, 0.0f}},
    {
        {&g_twoCharacterSubjectPoints[0].deadZone, 0.3200000f},
        {&g_twoCharacterSubjectPoints[1].deadZone, 0.3200000f},
        {&g_twoCharacterEye.deadZone, 0.39999998f},
        {&g_twoCharacterTarget.deadZone, 0.2400000f},
        {&g_twoCharacterParameters[2], 13.75000f},
        {&g_twoCharacterParameters[4], 0.095999994f},
        {&g_twoCharacterParameters[18], 0.1600000f},
        {&g_twoCharacterParameters[19], 0.3200000f},
        {&g_twoCharacterParameters[20], 2.500000f},
        {0, 0.0f}},
};

void CAME_InitializeTerrainAdjustment(int32_t enabled) {
    g_terrainCameraAdjustmentState = 0;
    g_terrainCameraTargetAnchor = nullptr;
    g_terrainCameraAdjustmentEnabled = enabled;
}

void CAME_SetTerrainTarget(int32_t state, const Vector3 *target) {
    g_terrainCameraAdjustmentState = state;
    if (target) {
        g_terrainCameraTargetStorage = *target;
        g_terrainCameraTargetAnchor = &g_terrainCameraTargetStorage;
    } else {
        g_terrainCameraTargetAnchor = nullptr;
    }
}

void CAME_ApplyTerrainAdjustment() {
    Vector3 position;
    Vector3 previousEye;
    float height;
    float clearance;
    if (!g_terrainCameraAdjustmentEnabled)
        return;

    CAME_GetEyePosition(&position);
    CAME_GetEyePosition(&previousEye);
    height = CAME_GetTerrainHeight(&position);
    position.y += height - g_cameraTerrainOrigin.y;
    clearance = 0.15f;
    if (position.y - height < clearance)
        position.y = height + clearance;
    CAME_SetEyePosition(&position);
    CAME_GetTargetPosition(&position);
    if (!g_terrainCameraTargetAnchor) {
        const float targetHeight = CAME_GetTerrainHeight(&position);
        position.y += targetHeight - g_cameraTerrainOrigin.y;
    } else {
        float targetHeight;
        Vector3 direction = {0};
     float distance;

    direction.x = g_terrainCameraTargetAnchor->x - previousEye.x;
    direction.y = 0.0f;
    direction.z = g_terrainCameraTargetAnchor->z - previousEye.z;
        distance = Vector3_NormalizeInPlace(&(direction));
    direction.x = position.x - previousEye.x;
    direction.y = position.y - previousEye.y;
    direction.z = position.z - previousEye.z;
        Vector3_NormalizeInPlace(&(direction));
        position.x = g_terrainCameraTargetAnchor->x;
        position.y = previousEye.y;
        position.y = __builtin_fmaf(distance, direction.y, position.y);
        position.z = g_terrainCameraTargetAnchor->z;
        targetHeight = CAME_GetTerrainHeight(g_terrainCameraTargetAnchor);
        position.y += targetHeight - g_cameraTerrainOrigin.y;
        g_terrainCameraTargetAnchor = nullptr;
    }
    CAME_SetTargetPosition(&position);
}

int32_t CAME_IsPointInTerrainTriangle(const Vector3 *first, const Vector3 *second, const Vector3 *third, const Vector3 *position) {
    float firstSide;
    int32_t winding;
    int32_t index;
    const Vector3 *vertices[3];
    vertices[0] = first;
    vertices[1] = second;
    vertices[2] = third;
    firstSide = (second->x - first->x) * (position->z - first->z) - (second->z - first->z) * (position->x - first->x);
    winding = firstSide > 0.0f ? 1 : (firstSide < 0.0f ? -1 : 0);
    for (index = 1; index < 3; ++index) {
        float side;
        const Vector3 *const start = vertices[index];
        const Vector3 *const end = vertices[index == 2 ? 0 : index + 1];
        side = (end->x - start->x) * (position->z - start->z) - (end->z - start->z) * (position->x - start->x);
        if (!winding)
            winding = side > 0.0f ? 1 : -1;
        else if (winding > 0 ? side < 0.0f : side > 0.0f)
            return 0;
    }
    return 1;
}

int32_t CAME_QueryTerrainGridTriangle(Vector3 *triangle, const Vector3 *position) {
    int32_t last;
    float scale;
    int32_t x;
    int32_t z;
    uint32_t index;
    if (-25.0f > position->x || position->x > 25.0f || -25.0f > position->z || position->z > 25.0f)
        return 0;
    last = ((int32_t)(((uint32_t)(g_cameraTerrainGridDimension)) - 1U));
    scale = ((float)(last)) / 50.0f;
    x = ((int32_t)((position->x + 25.0f) * scale));
    z = ((int32_t)((position->z + 25.0f) * scale));
    index = ((uint32_t)(g_cameraTerrainGridDimension)) * ((uint32_t)(z)) + ((uint32_t)(x));
    {
const CameraTerrainVertex *const first = g_cameraTerrainGrid + index;
    const CameraTerrainVertex *const second = g_cameraTerrainGrid + index + g_cameraTerrainGridDimension;
    const CameraTerrainVertex *const third = first + 1;
    if (CAME_IsPointInTerrainTriangle(&first->position, &second->position, &third->position, position)) {
        triangle[0] = first->position;
        triangle[1] = second->position;
        triangle[2] = third->position;
    } else {
        triangle[0] = second->position;
        triangle[1] = third->position;
        triangle[2] = second[1].position;
    }
    return 1;

}
}

int32_t CAME_QueryTerrainMeshTriangle(const CameraTerrainMeshPrefix *mesh, Vector3 *triangle, const Vector3 *position) {
    int32_t row;
    int32_t column;
    const Vector3 *rowStart = ((const Vector3 *)(mesh->vertices));
    const int32_t lastRow = ((int32_t)(((uint32_t)(mesh->rows)) - 1U));
    const int32_t columns = mesh->columns;
    for (row = 0; row < lastRow; ++row) {
        const Vector3 *topLeft = rowStart;
        const Vector3 *bottomLeft = rowStart + columns * 2;
        if (CAME_IsPointInTerrainQuad(topLeft, bottomLeft - 2, bottomLeft - 2 + columns * 2, bottomLeft, position)) {
            const Vector3 *topRight = topLeft + 2;
            const Vector3 *bottomRight = bottomLeft + 2;
            for (column = 0; column < columns - 1; ++column) {
                if (CAME_IsPointInTerrainQuad(topLeft, topRight, bottomRight, bottomLeft, position)) {
                    if (CAME_IsPointInTerrainTriangle(topLeft, topRight, bottomRight, position)) {
                        *triangle++ = *topLeft;
                        *triangle++ = *topRight;
                        *triangle = *bottomRight;
                    } else {
                        *triangle++ = *topRight;
                        *triangle++ = *bottomRight;
                        *triangle = *bottomLeft;
                    }
                    return 1;
                }
                bottomLeft += 2;
                topLeft += 2;
                topRight += 2;
                bottomRight += 2;
            }
        }
        rowStart += columns * 2;
    }
    return 0;
}

float CAME_GetTerrainHeight(const Vector3 *position) {
    float firstY;
    float secondZ;
    float firstZ;
    float secondY;
    float reverseX;
    float secondReverseX;
    float normalX;
    float normalY;
    float normalZ;
    float plane;
    Vector3 query;
    Vector3 triangle[3];
    if (g_cameraTerrainGrid) {
        int32_t cellX;
        int32_t cellZ;
        const float x = position->x - g_cameraTerrainOrigin.x;
        const float z = position->z - g_cameraTerrainOrigin.z;
        if (g_cameraTerrainOrigin.x > position->x || x > g_cameraTerrainExtents.x || g_cameraTerrainOrigin.z > position->z || z > g_cameraTerrainExtents.y)
            return 0.0f;
        cellX = ((int32_t)(x / 50.0f));
        cellZ = ((int32_t)(z / 50.0f));
        query.x = (x - ((float)(cellX)) * 50.0f) + -25.0f;
        query.y = g_cameraTerrainOrigin.y;
        query.z = (z - ((float)(cellZ)) * 50.0f) + -25.0f;
        if (!CAME_QueryTerrainGridTriangle(triangle, &query))
            return 0.0f;
    } else {
        if (!g_cameraTerrainMesh)
            return 0.0f;
    query.x = position->x - g_cameraTerrainOrigin.x;
    query.y = g_cameraTerrainOrigin.y;
    query.z = position->z - g_cameraTerrainOrigin.z;
        if (!CAME_QueryTerrainMeshTriangle(g_cameraTerrainMesh, triangle, &query))
            return 0.0f;
    }
    firstY = triangle[1].y - triangle[0].y;
    secondZ = triangle[2].z - triangle[1].z;
    firstZ = triangle[1].z - triangle[0].z;
    secondY = triangle[2].y - triangle[1].y;
    reverseX = triangle[0].x - triangle[1].x;
    secondReverseX = triangle[1].x - triangle[2].x;
    normalX = secondZ * firstY - firstZ * secondY;
    normalY = secondZ * reverseX - firstZ * secondReverseX;
    normalZ = firstY * secondReverseX - reverseX * secondY;
    plane = normalY * triangle[0].y;
    plane = __builtin_fmaf(triangle[0].x, normalX, plane);
    plane = __builtin_fmaf(triangle[0].z, normalZ, plane);
    if (normalY == 0.0f)
        return 0.0f;
    {
const float x = normalX * query.x;
    const float z = normalZ * query.z;
    return ((plane - x) - z) / normalY + query.y;

}
}

void CAME_ClampCombatTargetStep(Vector3 *position, const Vector3 *previous) {
    int32_t axis;
    for (axis = 0; axis < 3; ++axis) {
        const float negative = axis == 1 ? -0.099999994f : -0.049999997f;
        const float positive = axis == 1 ? 0.099999994f : 0.049999997f;
        const float reference = (&previous->x)[axis];
        const float current = (&position->x)[axis];
        if (reference + negative > current)
            (&position->x)[axis] = reference + negative;
        else if (current > reference + positive)
            (&position->x)[axis] = reference + positive;
        else
            (&position->x)[axis] = current;
    }
}

void CAME_RotateCombatOffset(int32_t angle, float *x, float *z) {
    float second;
    const int16_t fixed = ((int16_t)(angle));
    const float sine = SinFixed(fixed);
    const float cosine = CosFixed(fixed);
    float first = *z * sine;
    first = __builtin_fmaf(cosine, *x, first);
    *x = first;
    second = *x * sine;
    *z = *z * cosine - second;
}

void CAME_SelectCombatRegionAnchor(const Vector3 *position, Vector3 *anchor) {
    if (position->z > 94.0f)
        *anchor = kCombatCameraRegionAnchors[0];
    else if ((position->x + position->z) + -110.69999f > 0.0f)
        *anchor = kCombatCameraRegionAnchors[1];
    else
        *anchor = kCombatCameraRegionAnchors[2];
}

#pragma inline(CombatCameraDirectionYaw)
static int32_t CombatCameraDirectionYaw(float x, float z, float originX, float originZ) {
    return ((int32_t)(ArcTan2Fixed(x - originX, z - originZ)));
}

void UpdateCombatCamera() {
    Vector3 eye;
    Vector3 target;
    Vector3 origin;
    Vector3 centre;
    Vector3 offset;
    Vector3 sum;
    Vector3 facing;
    uint8_t team;
    uint32_t focus;
    int16_t viewYaw;
    int32_t intervening;
    int32_t slot;
    float totalWeight;
    float weightedDistance;
    float closeOpponents;
    float averageDistance;
    float blend;
    float radius;
    float horizontal;
    float minimumHeight;
    float divisor;
    float distance;
    g_combatCamera.work = ((VFMADataPrefix *)(VFMA_GetActiveTaskData()));
    if (!g_combatCamera.work)
        return;
    {
Character *const character = g_combatCamera.work->characters[g_combatCamera.work->playerSlot];
    if (!character)
        return;
    team = g_combatCamera.work->slotTeamId[g_combatCamera.work->playerSlot];
    if (team == 1)
        return;
    if (team == 3)
        return;
    {
const FightingMotionWorkPrefix *const fighter = FGTM_GetWork(character);
    const FightingMotionWorkPrefix *const other = fighter->target;
    target.x = g_combatCamera.target.x;
    target.y = g_combatCamera.target.y;
    target.z = g_combatCamera.target.z;
    eye.x = g_combatCamera.eye.x;
    eye.y = g_combatCamera.eye.y;
    eye.z = g_combatCamera.eye.z;
    origin.x = fighter->u2.cameraPosition.x;
    origin.y = fighter->u2.cameraPosition.y;
    origin.z = fighter->u2.cameraPosition.z;
    focus = fighter->u10.cameraStateFlags & 0x20000000U;
    if (focus) {
        ++g_combatCameraFocusFrames;
        if (((float)(g_combatCameraFocusFrames)) > 64.0f)
            g_combatCameraFocusFrames = 64;
    } else {
        --g_combatCameraFocusFrames;
        if (g_combatCameraFocusFrames < 0)
            g_combatCameraFocusFrames = 0;
    }
    Matrix4x4_Push(nullptr);
    viewYaw = ((int16_t)(CombatCameraDirectionYaw(eye.x, eye.z, origin.x, origin.z)));
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(-viewYaw);
    TranslateInverseVector(&g_combatCamera.eye);
    intervening = 0;
    for (slot = 0; slot < 4; ++slot) {
        float width;
        if (!g_combatCamera.work->characters[slot] || slot == g_combatCamera.work->playerSlot)
            continue;

        CHAR_GetPosition(g_combatCamera.work->characters[slot], &centre);
        Matrix4x4_TransformPoint(&centre, &centre);
        width = centre.x < 0.0f ? -centre.x : centre.x;
        if (0.5f > width && -1.0f > centre.z && centre.z > -7.0f) {
            intervening = 1;
            break;
        }
    }
    if (intervening == 1 && !focus) {
        ++g_combatCameraInterveningFrames;
        if (((float)(g_combatCameraInterveningFrames)) > 96.0f)
            g_combatCameraInterveningFrames = 96;
    } else {
        --g_combatCameraInterveningFrames;
        if (g_combatCameraInterveningFrames < 0)
            g_combatCameraInterveningFrames = 0;
    }
    Matrix4x4_Pop(1);
    centre.x = origin.x;
    centre.y = origin.y;
    centre.z = origin.z;
    sum.x = 0.0f;
    sum.y = 0.0f;
    sum.z = 0.0f;
    totalWeight = 1.0f;
    weightedDistance = 0.0f;
    closeOpponents = 0.0f;
    for (slot = 0; slot < 4; ++slot) {
        Vector3 displacement;
        float squared;
        float height;
        float length;
        float weight;
        uint8_t actorTeam;
        int32_t opponent;
        float squaredWeight;
        if (g_combatCamera.work->characters[slot]) {
            if (slot != g_combatCamera.work->playerSlot) {
                CHAR_GetPosition(g_combatCamera.work->characters[slot], &displacement);
                displacement.x -= centre.x;
                displacement.y -= centre.y;
                displacement.z -= centre.z;
                squared = displacement.z * displacement.z;
                squared = __builtin_fmaf(displacement.x, displacement.x, squared);
                height = displacement.y < 0.0f ? -displacement.y : displacement.y;
                if (25.0f > squared) {
                    if (4.0f > height) {
                        length = squared;
                        length = __builtin_sqrtf(length);
                        weight = 1.0f;
                        if (length > 2.5f)
                            weight *= (5.0f - length) / 2.5f;
                        if (height > 2.0f)
                            weight *= (4.0f - height) / 2.0f;
                        actorTeam = g_combatCamera.work->slotTeamId[slot];
                        opponent = actorTeam == 1 || actorTeam == 3 ? 1 : 0;
                        if (!opponent)
                            weight *= 0.5f;
                        sum.x = __builtin_fmaf(weight, displacement.x * weight, sum.x);
                        sum.y = __builtin_fmaf(weight, displacement.y * weight, sum.y);
                        sum.z = __builtin_fmaf(weight, displacement.z * weight, sum.z);
                        squaredWeight = weight * weight;
                        weightedDistance = __builtin_fmaf(length, squaredWeight, weightedDistance);
                        totalWeight += weight;
                        if (3.4999998f > length && opponent)
                            closeOpponents += 1.0f;
                    }
                }
            }
        }
    }
    centre.x += sum.x / totalWeight;
    centre.y += sum.y / totalWeight;
    centre.z += sum.z / totalWeight;
    averageDistance = weightedDistance / totalWeight;
    distance = 2.1767995f;
    distance = __builtin_fmaf(0.75f, averageDistance, distance);
    offset.x = (centre.x - origin.x) * 0.59999996f;
    offset.y = (centre.y - origin.y) * 0.59999996f;
    offset.z = (centre.z - origin.z) * 0.59999996f;
    blend = ((float)(g_combatCameraFocusFrames)) / 64.0f;
    facing.x = -SinFixed(fighter->facingYaw);
    facing.z = -CosFixed(fighter->facingYaw);
    offset.x = __builtin_fmaf(blend, facing.x - offset.x, offset.x);
    offset.z = __builtin_fmaf(blend, facing.z - offset.z, offset.z);
    g_combatCamera.framingOffset.x += (offset.x - g_combatCamera.framingOffset.x) / 3.0f;
    g_combatCamera.framingOffset.y += (offset.y - g_combatCamera.framingOffset.y) / 3.0f;
    g_combatCamera.framingOffset.z += (offset.z - g_combatCamera.framingOffset.z) / 3.0f;
    centre.x = g_combatCamera.framingOffset.x + origin.x;
    centre.y = g_combatCamera.framingOffset.y + origin.y;
    centre.z = g_combatCamera.framingOffset.z + origin.z;
    centre.y += 0.14000005f;
    CAME_ClampCombatTargetStep(&target, &centre);
    radius = 0.39999998f;
    if (CAME_ClampCombatSegment(&origin, &target, &centre, radius) == 1) {
        target.x = centre.x;
        target.z = centre.z;
    }
    if (closeOpponents == 1.0f && !focus) {
        ++g_combatCameraDuelFrames;
        if (((float)(g_combatCameraDuelFrames)) > 64.0f)
            g_combatCameraDuelFrames = 64;
    } else {
        --g_combatCameraDuelFrames;
        if (g_combatCameraDuelFrames < 0)
            g_combatCameraDuelFrames = 0;
    }
    centre.x = __builtin_fmaf(0.75f, g_combatCamera.eye.x - g_combatCamera.target.x, g_combatCamera.target.x);
    centre.z = __builtin_fmaf(0.75f, g_combatCamera.eye.z - g_combatCamera.target.z, g_combatCamera.target.z);
    centre.x -= target.x;
    centre.z -= target.z;
    horizontal = centre.z * centre.z;
    horizontal = __builtin_fmaf(centre.x, centre.x, horizontal);
    horizontal = __builtin_sqrtf(horizontal);
    if (horizontal != 0.0f) {
        centre.x /= horizontal;
        centre.z /= horizontal;
    } else {
        centre.x = 1.0f;
        centre.z = 0.0f;
    }
    offset.x = __builtin_fmaf(distance, centre.x, target.x);
    offset.z = __builtin_fmaf(distance, centre.z, target.z);
    offset.y = target.y - ((float)(g_combatCameraDuelFrames)) / 64.0f + 0.7199999f;
    minimumHeight = fighter->u1.u.positionHeight + 0.14999999f;
    offset.y = offset.y > minimumHeight ? offset.y : minimumHeight;
    CAME_ClampCombatTargetStep(&eye, &offset);
    if (other) {
        if (!focus) {
            float squared;
            centre.x = eye.x;
            centre.y = eye.y;
            centre.z = eye.z;
            sum.x = other->u2.cameraPosition.x - fighter->u2.cameraPosition.x;
            sum.y = other->u2.cameraPosition.y - fighter->u2.cameraPosition.y;
            sum.z = other->u2.cameraPosition.z - fighter->u2.cameraPosition.z;
            squared = sum.y * sum.y;
            squared = __builtin_fmaf(sum.x, sum.x, squared);
            squared = __builtin_fmaf(sum.z, sum.z, squared);
            if (6.25f > squared) {
                int32_t current;
                int32_t difference;
                int16_t relative;
                int32_t turn;
                int32_t preferred = CombatCameraDirectionYaw(fighter->u2.cameraPosition.x, fighter->u2.cameraPosition.z, other->u2.cameraPosition.x,
                                                             other->u2.cameraPosition.z) + 0x4000;
                current = CombatCameraDirectionYaw(target.x, target.z, centre.x, centre.z);
                difference = ((int16_t)(preferred)) - ((int16_t)(current));
                if ((difference < 0 ? -difference : difference) > 0x4000)
                    preferred -= 0x8000;
                CAME_SelectCombatRegionAnchor(&origin, &sum);
                sum.x -= origin.x;
                sum.z -= origin.z;
                {
                    const int16_t facingYaw = ((int16_t)(preferred));
                    if (-(SinFixed(facingYaw) * sum.x) - CosFixed(facingYaw) * sum.z > 0.0f)
                        preferred -= 0x8000;
                }
                {
                    const int16_t candidateYaw = ((int16_t)(preferred));
                    sum.x = target.x - SinFixed(candidateYaw) * distance;
                    sum.y = centre.y;
                    sum.z = target.z - CosFixed(candidateYaw) * distance;
                }
                if (CAME_ClampCombatSegment(&target, &sum, &offset, radius) == 1)
                    preferred = current;
                relative = ((int16_t)(preferred - current));
                turn = relative > 0x1100 ? relative - 0x1100 : relative < -0x1100 ? relative + 0x1100 : 0;
                turn = ((int16_t)(turn)) / 4;
                turn = ((int16_t)(turn));
                if (turn < -0x600)
                    turn = -0x600;
                else if (turn > 0x600)
                    turn = 0x600;
                sum.x = centre.x - target.x;
                sum.y = centre.y - target.y;
                sum.z = centre.z - target.z;
                Matrix4x4_Push(nullptr);
                UnitCurrentMatrix();
                TranslateVector(&target);
                Matrix4x4_RotateAroundY_Wrapper(turn);
                Matrix4x4_TransformPoint(&sum, &centre);
                Matrix4x4_Pop(1);
                if (!CAME_ClampCombatSegment(&target, &centre, &offset, radius)) {
                    eye.x = centre.x;
                    eye.y = centre.y;
                    eye.z = centre.z;
                }
            }
        }
    }
    if (CAME_ClampCombatSegment(&origin, &eye, &sum, radius) == 1) {
        int32_t turn;
        if (!g_combatCameraCollisionFrames) {
            int32_t firstHit;
            float firstDistance;
            int32_t secondHit;
            float secondDistance;
            centre.x = eye.x - origin.x;
            centre.z = eye.z - origin.z;
            CAME_RotateCombatOffset(0x200, &centre.x, &centre.z);
            offset.x = origin.x + centre.x;
            offset.y = origin.y;
            offset.z = origin.z + centre.z;
            firstHit = CAME_ClampCombatSegment(&origin, &offset, &sum, radius);
            centre.x = origin.x - sum.x;
            centre.z = origin.z - sum.z;
            firstDistance = centre.z * centre.z;
            firstDistance = __builtin_fmaf(centre.x, centre.x, firstDistance);
            centre.x = eye.x - origin.x;
            centre.z = eye.z - origin.z;
            CAME_RotateCombatOffset(-0x200, &centre.x, &centre.z);
            offset.x = origin.x + centre.x;
            offset.y = origin.y;
            offset.z = origin.z + centre.z;
            secondHit = CAME_ClampCombatSegment(&origin, &offset, &sum, radius);
            centre.x = origin.x - sum.x;
            centre.z = origin.z - sum.z;
            secondDistance = centre.z * centre.z;
            secondDistance = __builtin_fmaf(centre.x, centre.x, secondDistance);
            if (g_combatCameraOrbitHoldFrames < 8) {
                if (!firstHit)
                    g_combatCameraOrbitDirection = 1;
                else if (!secondHit)
                    g_combatCameraOrbitDirection = 0;
                else
                    g_combatCameraOrbitDirection = firstDistance > secondDistance ? 1 : 0;
            }
            g_combatCameraOrbitYaw = ((int16_t)(CombatCameraDirectionYaw(origin.x, origin.z, offset.x, offset.z)));
        }
        turn = g_combatCameraCollisionFrames >= 64 ? 0x80 : 0x200;
        centre.x = eye.x - origin.x;
        centre.z = eye.z - origin.z;
        if (g_combatCameraOrbitDirection == 1)
            g_combatCameraOrbitYaw = ((int16_t)(g_combatCameraOrbitYaw + turn));
        else
            g_combatCameraOrbitYaw = ((int16_t)(g_combatCameraOrbitYaw - turn));
        centre.x = -SinFixed(g_combatCameraOrbitYaw);
        centre.z = -CosFixed(g_combatCameraOrbitYaw);
        eye.x = __builtin_fmaf(distance, centre.x, origin.x);
        eye.z = __builtin_fmaf(distance, centre.z, origin.z);
        ++g_combatCameraCollisionFrames;
        if (g_combatCameraCollisionFrames > 64)
            g_combatCameraCollisionFrames = 64;
        ++g_combatCameraOrbitHoldFrames;
        if (g_combatCameraOrbitHoldFrames > 32)
            g_combatCameraOrbitHoldFrames = 32;
    } else {
        g_combatCameraCollisionFrames = 0;
        --g_combatCameraOrbitHoldFrames;
        if (g_combatCameraOrbitHoldFrames < 0)
            g_combatCameraOrbitHoldFrames = 0;
    }
    if (g_combatCameraCollisionFrames > 16 && CAME_ClampCombatSegment(&origin, &eye, &sum, radius) == 1) {
        eye.x = sum.x;
        eye.z = sum.z;
    }
    divisor = focus ? 4.0f : 6.0f;
    g_combatCamera.eye.x += (eye.x - g_combatCamera.eye.x) / divisor;
    g_combatCamera.eye.y += (eye.y - g_combatCamera.eye.y) / divisor;
    g_combatCamera.eye.z += (eye.z - g_combatCamera.eye.z) / divisor;
    g_combatCamera.target.x += (target.x - g_combatCamera.target.x) / divisor;
    g_combatCamera.target.y += (target.y - g_combatCamera.target.y) / divisor;
    g_combatCamera.target.z += (target.z - g_combatCamera.target.z) / divisor;
    sum.x = g_combatCamera.target.x - g_combatCamera.eye.x;
    sum.y = g_combatCamera.target.y - g_combatCamera.eye.y;
    sum.z = g_combatCamera.target.z - g_combatCamera.eye.z;
    g_combatCamera.yaw = ((int16_t)(ArcTan2Fixed(sum.x, sum.z)));
    horizontal = sum.z * sum.z;
    horizontal = __builtin_fmaf(sum.x, sum.x, horizontal);
    horizontal = __builtin_sqrtf(horizontal);
    g_combatCamera.pitch = ((int16_t)(ArcTan2Fixed(sum.y, horizontal)));
    CAME_SetEyePosition(&g_combatCamera.eye);
    CAME_SetTargetPosition(&g_combatCamera.target);
}
}
}

void CAME_ManualPitchNullsub(int32_t unused) {
}

void CAME_ManualYawNullsub(int32_t unused) {
}

void CAME_SetPointForwardAcceleration(CameraPointSmoothingWork *work, float acceleration) {
    work->forwardAcceleration = acceleration;
}

void CAME_SmoothPoint(CameraPointSmoothingWork *work, Vector3 *point) {
    Vector3 requested;
    requested = *point;
    {
Vector3 position;
    Vector3 velocity;
    if (!work->initialized) {
        position = requested;
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
        work->deadZone = 0.06999999f;
        work->stopDistanceRatio = 0.06999999f;
        work->forwardAcceleration = 0.099999994f;
        work->reverseAcceleration = 0.39999998f;
        work->damping = 0.65999997f;
        work->speedLimitRatio = 0.51f;
        work->initialized = 1;
    } else {
        Vector3 delta;
        float distance;
        position = work->position;
        velocity = work->velocity;
        delta = Vector3_Subtract(requested, position);
        distance = Vector3_CalcMagnitude(&(delta));
        if (distance > work->deadZone) {
            float previousSpeed;
            Vector3 previousDirection;
            float remaining;
            float *left;
            float *right;
            float alignment;
            float acceleration;
            float transverse;
            float average;
            float root;
            float maximum;
            float limit;
            float speed;
            delta = Vector3_Scale(delta, (distance - work->deadZone) / distance);
            delta = Vector3_Subtract(delta, velocity);
            previousSpeed = Vector3_CalcMagnitude(&(velocity));

            if (previousSpeed != 0.0f)
                {
    previousDirection.x = velocity.x / previousSpeed;
    previousDirection.y = velocity.y / previousSpeed;
    previousDirection.z = velocity.z / previousSpeed;
}
            else
                {
    previousDirection.x = 0.0f;
    previousDirection.y = 0.0f;
    previousDirection.z = 0.0f;
}
            remaining = Vector3_CalcMagnitude(&(delta));
            if (remaining != 0.0f)
                {
    struct Vector3 initialValue11 = {0};
    initialValue11.x = delta.x / remaining;
    initialValue11.y = delta.y / remaining;
    initialValue11.z = delta.z / remaining;
    delta = initialValue11;
}
            else
                {
    delta.x = 0.0f;
    delta.y = 0.0f;
    delta.z = 0.0f;
}
            left = (&previousDirection.x);
            right = (&delta.x);

            alignment = NativeDot3(left, right);
    left += 3;
    right += 3;
            if (alignment > 1.0f)
                alignment = 1.0f;

            if (0.0f > alignment) {
                alignment = -alignment;
                acceleration = work->reverseAcceleration;
            } else {
                acceleration = work->forwardAcceleration;
            }
            transverse = 1.0f - alignment;
            average = (work->forwardAcceleration + work->reverseAcceleration) / 2.0f;
            remaining *= 30.0f;
            acceleration *= alignment;
            root = remaining;
            root = __builtin_sqrtf(root);
            {
    float fmaValue0 = acceleration;
    float fmaValue1 = transverse;
    float fmaValue2 = average;
    fmaValue0 = SHEN_FMA(fmaValue1, fmaValue2, fmaValue0);
    acceleration = fmaValue0;
}
            maximum = acceleration * root;
            if (remaining > maximum)
                remaining = maximum;
            delta = Vector3_Scale(delta, remaining * 0.03333333f);
            velocity = Vector3_Add(velocity, delta);
            limit = work->speedLimitRatio * distance;
            speed = Vector3_CalcMagnitude(&(velocity));
            if (speed > limit)
                velocity = Vector3_Scale(velocity, limit / speed);
        } else if (distance > work->deadZone * work->stopDistanceRatio) {
            velocity = Vector3_Scale(velocity, work->damping);
            if (0.0001f > Vector3_CalcMagnitude(&(velocity)))
                {
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
}
        } else {
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
        }
    }
    velocity.y *= 0.75f;
    position = Vector3_Add(position, velocity);
    work->position = position;
    work->velocity = velocity;
    *point = position;

}
}

void shenTransitionToCam3() {
    CAME_GetEyePosition(&g_combatCamera.eye);
    CAME_GetTargetPosition(&g_combatCamera.target);
    CAME_SetConversationInactive(1);
    CONV_ResetVectorSmoothing(&g_combatCameraEyeSmoothing);
    CONV_ResetVectorSmoothing(&g_combatCameraTargetSmoothing);
    CAME_SetPointForwardAcceleration(&g_combatCameraEyeSmoothing, 0.063999996f);
    CAME_SetPointForwardAcceleration(&g_combatCameraTargetSmoothing, 0.063999996f);
    CAME_SetOverrideActive(0);
    CAME_SetFieldOfView(CAME_GetBaseFieldOfView());
}

void CAME_BindTwoCharacterSubjects(Character *first, Character *second) {
    g_twoCharacterSubjects[0] = first;
    g_twoCharacterSubjects[1] = second;
    g_twoCharacterMotions[0] = MOTN_getMOTM(first);
    g_twoCharacterMotions[1] = MOTN_getMOTM(second);
}

void CAME_InitializeTrackedCharacterPoint(CameraTrackedPointWork *work, Character *character) {
    CHAR_GetLocalPosition(character, &work->requested);
    work->smoothed = work->requested;
    work->velocity.x = 0.0f;
    work->velocity.y = 0.0f;
    work->velocity.z = 0.0f;
}

void CAME_ConfigureTrackedPointMotion(CameraTrackedPointWork *work, const float *parameters) {
    work->deadZone = parameters[0];
    work->stopDistanceRatio = parameters[1];
    work->damping = parameters[2];
    work->speedLimitRatio = parameters[3];
    work->forwardAcceleration = parameters[4];
    work->reverseAcceleration = parameters[5];
}

void CAME_ConfigureTrackedPointFinalBlend(CameraTrackedPointWork *work, const float *parameters) {
    work->finalBlendSlope = (parameters[2] - parameters[1]) / parameters[0];
    work->finalBlendBase = parameters[1];
    work->finalBlendMinimum = parameters[2];
}

void CAME_InitializeTwoCharacterTracking() {
    CAME_InitializeTrackedCharacterPoint(&g_twoCharacterSubjectPoints[0], g_twoCharacterSubjects[0]);
    CAME_InitializeTrackedCharacterPoint(&g_twoCharacterSubjectPoints[1], g_twoCharacterSubjects[1]);
    CAME_GetEyePosition(&g_twoCharacterEye.smoothed);
    g_twoCharacterEye.position = g_twoCharacterEye.smoothed;
    g_twoCharacterEye.velocity.x = 0.0f;
    g_twoCharacterEye.velocity.y = 0.0f;
    g_twoCharacterEye.velocity.z = 0.0f;
    CAME_GetTargetPosition(&g_twoCharacterTarget.smoothed);
    g_twoCharacterTarget.position = g_twoCharacterTarget.smoothed;
    g_twoCharacterTarget.velocity.x = 0.0f;
    g_twoCharacterTarget.velocity.y = 0.0f;
    g_twoCharacterTarget.velocity.z = 0.0f;
    CAME_ConfigureTrackedPointMotion(&g_twoCharacterSubjectPoints[0], kTwoCharacterMotionParameters[0]);
    CAME_ConfigureTrackedPointMotion(&g_twoCharacterSubjectPoints[1], kTwoCharacterMotionParameters[1]);
    CAME_ConfigureTrackedPointMotion(&g_twoCharacterEye, kTwoCharacterMotionParameters[2]);
    CAME_ConfigureTrackedPointMotion(&g_twoCharacterTarget, kTwoCharacterMotionParameters[3]);
    CAME_ConfigureTrackedPointFinalBlend(&g_twoCharacterEye, kTwoCharacterFinalBlendParameters[0]);
    CAME_ConfigureTrackedPointFinalBlend(&g_twoCharacterTarget, kTwoCharacterFinalBlendParameters[1]);
}

void CAME_InitializeTwoCharacterParameters() {
    g_twoCharacterParameters[2] = 13.75f;
    g_twoCharacterParameters[3] = 0.32f;
    g_twoCharacterParameters[7] = 0.71999997f;
    g_twoCharacterParameters[4] = 0.09599999f;
    g_twoCharacterParameters[5] = 0.48f;
    g_twoCharacterParameters[6] = 0.97999996f;
    g_twoCharacterParameters[0] = 50.42f;
    g_twoCharacterParameters[8] = 0.12799999f;
    g_twoCharacterParameters[9] = 0.0f;
    g_twoCharacterParameters[10] = (0.9f - 0.59999996f) / 8.0f;
    g_twoCharacterParameters[12] = 0.9f;
    g_twoCharacterParameters[14] = 0.59999996f;
    g_twoCharacterParameters[11] = (0.79999995f - 0.5f) / 8.0f;
    g_twoCharacterParameters[13] = 0.79999995f;
    g_twoCharacterParameters[15] = 0.5f;
    g_twoCharacterParameters[17] = 0.027999999f;
    g_twoCharacterParameters[18] = 0.16f;
    g_twoCharacterParameters[16] = 0.16f;
    g_twoCharacterParameters[19] = 0.32f;
    g_twoCharacterParameters[20] = 2.5f;
}

void CAME_ResetTwoCharacterPreset(int32_t preset) {
    const int16_t offset = ((int16_t)(((uint32_t)(preset)) * 0x50U));
    CameraParameterAssignment *entry = ((CameraParameterAssignment *)(((SHEN_BYTE *)(g_twoCharacterParameterPresets)) + offset));
    for (; entry->parameter; ++entry)
        entry->value = g_twoCharacterParameterPresets[0][0].value;
}

void CAME_SetTwoCharacterParameterOffset(float value) {
    CameraParameterAssignment *entry;
    g_twoCharacterPreset = 4;
    for (entry = g_twoCharacterParameterPresets[4]; entry->parameter; ++entry) {
        if (entry->parameter == &g_twoCharacterParameters[18])
            entry->value = value - g_twoCharacterParameters[19];
    }
}

void CAME_UpdateTwoCharacterYaw() {
    uint32_t previousFlags;
    int32_t yaw;
    float velocity;
    int16_t difference;
    float degrees;
    float signedDegrees;
    float distance;
    Vector3 delta;
    float excess;
    float acceleration;
    int32_t sideYaw;
    float eyeX;
    float eyeZ;
    int32_t currentYaw;
    const float *deadZone;
    const float *releaseScale;
    const float *damping;
#if MATCHING
    (void)&excess;
    (void)&acceleration;
#endif
    delta.x = g_twoCharacterSubjectPoints[1].requested.x - g_twoCharacterSubjectPoints[0].requested.x;
    delta.z = g_twoCharacterSubjectPoints[1].requested.z - g_twoCharacterSubjectPoints[0].requested.z;
    sideYaw = ((int16_t)(ArcTan2Fixed(delta.z, delta.x) + 0x4000U));
    eyeX = g_twoCharacterEye.position.x - g_twoCharacterTarget.position.x;
    eyeZ = g_twoCharacterEye.position.z - g_twoCharacterTarget.position.z;
    if (g_twoCharacterCameraFlags & 1U) {
        if (g_twoCharacterCameraFlags & 4U) {
            currentYaw = sideYaw;
            g_twoCharacterYaw = currentYaw;
        } else {
            currentYaw = ((int32_t)(ArcTan2Fixed(eyeZ, eyeX)));
            g_twoCharacterYaw = currentYaw;
        }
        g_twoCharacterYawVelocity = 0.0f;
    } else {
        currentYaw = ((int32_t)(ArcTan2Fixed(eyeZ, eyeX)));
    }
    previousFlags = g_twoCharacterCameraFlags;
    g_twoCharacterCameraFlags &= ~0x20U;
    if (((uint16_t)(((uint32_t)(sideYaw)) - ((uint32_t)(currentYaw)) + 0x4000U)) & 0x8000U) {
        g_twoCharacterCameraFlags |= 0x20U;
        sideYaw = ((int16_t)(((uint32_t)(sideYaw)) - 0x8000U));
    }
    yaw = g_twoCharacterYaw;
    velocity = g_twoCharacterYawVelocity;
    if ((previousFlags ^ g_twoCharacterCameraFlags) & 0x20U) {
        yaw = ((int16_t)(((uint32_t)(yaw)) - ((uint32_t)(currentYaw))));
        yaw = ((int16_t)(((uint32_t)(currentYaw)) - ((uint32_t)(yaw))));
        velocity = -velocity;
    }
    difference = ((int16_t)(((uint32_t)(sideYaw)) - ((uint32_t)(yaw))));
    degrees = ((float)((((int32_t)(difference)) * 360) / 65536));
    signedDegrees = degrees;
    if (degrees > 180.0f) {
        degrees = 360.0f - degrees;
        signedDegrees = -degrees;
    }
    distance = CalculatePlanarMagnitude((&delta)->x, (&delta)->z);
    deadZone = &(&g_twoCharacterParameters)[0][2];
    excess = degrees - *deadZone;
    if (0.0f > excess || 0.79999995f > distance)
        excess = 0.0f;
    releaseScale = &(&g_twoCharacterParameters)[0][3];
    damping = &(&g_twoCharacterParameters)[0][7];
    if (distance > 0.39999998f) {
        if (!((g_twoCharacterSubjectFlags[0] | g_twoCharacterSubjectFlags[1]) & 0x11U)) {
            g_twoCharacterYawHoldFrames = 0;
        } else if (!g_twoCharacterYawHoldFrames) {
            g_twoCharacterYawHoldFrames = 40;
        } else if (g_twoCharacterYawHoldFrames != 1) {
            g_twoCharacterYawHoldFrames = ((int32_t)(((uint32_t)(g_twoCharacterYawHoldFrames)) - 1U));
            if (g_twoCharacterYawHoldFrames == 1 && degrees > (&g_twoCharacterParameters)[0][0])
                g_twoCharacterCameraFlags |= 4U;
        }
        if (g_twoCharacterCameraFlags & 4U) {
            yaw = sideYaw;
            excess = 0.0f;
            velocity = 0.0f;
        } else if (degrees > *deadZone) {
            float magnitude;
            float step;
            float limit;
            float speed;
            float targetVelocity = degrees - *deadZone;
            if (0.0f > signedDegrees)
                targetVelocity = -targetVelocity;
            signedDegrees = targetVelocity - velocity;
            if ((0.0f > velocity || 0.0f > signedDegrees) && (velocity > 0.0f || signedDegrees > 0.0f))
                acceleration = (&g_twoCharacterParameters)[0][6];
            else
                acceleration = (&g_twoCharacterParameters)[0][5];
            signedDegrees *= 30.0f;
            magnitude = 0.0f > signedDegrees ? -signedDegrees : signedDegrees;
            acceleration *= njSqrt(magnitude);
            if (magnitude > acceleration)
                magnitude = acceleration;
            step = 0.0f > signedDegrees ? -magnitude : magnitude;
            step *= 0.03333333f;
            velocity += step;
            limit = (&g_twoCharacterParameters)[0][4] * degrees;
            speed = 0.0f > velocity ? -velocity : velocity;
            if (speed > limit)
                speed = limit;
            velocity = 0.0f > velocity ? -speed : speed;
        } else if (degrees > *deadZone * *releaseScale) {
            velocity *= *damping;
        } else {
            velocity = 0.0f;
        }
    } else if (degrees > *deadZone * *releaseScale) {
        velocity *= *damping;
    } else {
        velocity = 0.0f;
    }
    (&g_twoCharacterParameters)[0][1] = excess;
    if ((&g_twoCharacterParameters)[0][9] != 0.0f)
        velocity = (&g_twoCharacterParameters)[0][9];
    {
const int32_t step = ((int32_t)((velocity * 65536.0f) / 360.0f));
    g_twoCharacterYaw = ((int16_t)(((uint32_t)(yaw)) + ((uint32_t)(step))));
    g_twoCharacterYawVelocity = velocity;

}
}

float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second);

float CAME_GetTwoCharacterViewScale() {
    Vector3 first;
    Vector3 second;
    Vector3 eye;
    Vector3 target;
    float cosine;
    float maximum;
    float excess;
    float scale;
    first = g_twoCharacterSubjectPoints[0].requested;
    second = g_twoCharacterSubjectPoints[1].requested;
    eye = g_twoCharacterEye.position;
    target = g_twoCharacterTarget.position;
    first.x -= eye.x;
    first.y -= eye.y;
    first.z -= eye.z;
    Vector3_NormalizeInPlace(&first);
    second.x -= eye.x;
    second.y -= eye.y;
    second.z -= eye.z;
    Vector3_NormalizeInPlace(&second);
    target.x -= eye.x;
    target.y -= eye.y;
    target.z -= eye.z;
    Vector3_NormalizeInPlace(&target);
    cosine = CosFixed((int16_t)(g_twoCharacterHalfFieldOfView - 0x222));
    maximum = cosine - Vector3_InnerProduct(&first, &target);
    if (0.0f > maximum)
        maximum = 0.0f;
    excess = cosine - Vector3_InnerProduct(&second, &target);
    if (0.0f > excess)
        excess = 0.0f;
    if (excess > maximum)
        maximum = excess;
    scale = __builtin_fmaf(2.0f, maximum, 1.0f);
    return scale * scale;
}

void CAME_RotateTwoCharacterOffset(Vector3 *offset, int32_t yaw) {
    Vector2 angles;
    Vector3 rotated;
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);

    CalculateFixedSinCos(((uint32_t)(yaw)), &angles);
    RotateYSinCos(angles.x, angles.y);

    Matrix4x4_TransformPoint(&(*offset), &(rotated));
    Matrix4x4_Pop(1);
    *offset = rotated;
}

void CAME_ComputeTwoCharacterPose() {
    Vector3 difference;
    Vector3 first;
    Vector3 second;
    Vector3 target;
    Vector3 eye;
    float verticalDifference;
    float floorHeight;
    float higherY;
    float horizontalDistance;
    int32_t scaledAngle;
    float degrees;
    float horizontalScale;
    float verticalScale;
    float distance;
    float targetLift;
    float eyeFloor;
    CharacterNodePrefix *const eyeNode = CAME_GetEyeNode();
    eyeNode->layer = CHAR_GetLayer((&g_twoCharacterSubjects)[0][0]);
    COLS_SelectCharacterMapQuery(CAME_GetEyeNode());
    target.x = g_twoCharacterSubjectPoints[0].requested.x + g_twoCharacterSubjectPoints[1].requested.x;
    target.y = g_twoCharacterSubjectPoints[0].requested.y + g_twoCharacterSubjectPoints[1].requested.y;
    target.z = g_twoCharacterSubjectPoints[0].requested.z + g_twoCharacterSubjectPoints[1].requested.z;
    target.x /= 2.0f;
    target.y /= 2.0f;
    target.z /= 2.0f;
    first = g_twoCharacterSubjectPoints[0].smoothed;
    second = g_twoCharacterSubjectPoints[1].smoothed;
    verticalDifference = first.y - second.y;

    if (!(0.0f > verticalDifference)) {
        floorHeight = CHAR_QueryFloorHeightAtPoint((&g_twoCharacterSubjects)[0][0], &first);
        if (kTwoCharacterGeometryProfiles[g_twoCharacterGeometryProfile].minimumFloorHeight > floorHeight)
            floorHeight = kTwoCharacterGeometryProfiles[g_twoCharacterGeometryProfile].minimumFloorHeight;
        higherY = first.y;
    } else {
        floorHeight = CHAR_QueryFloorHeightAtPoint((&g_twoCharacterSubjects)[0][1], &second);
        if (kTwoCharacterGeometryProfiles[g_twoCharacterGeometryProfile].minimumFloorHeight > floorHeight)
            floorHeight = kTwoCharacterGeometryProfiles[g_twoCharacterGeometryProfile].minimumFloorHeight;
        higherY = second.y;
        verticalDifference = -verticalDifference;
    }
    higherY -= floorHeight;
    if (0.0f > higherY)
        higherY = -higherY;
    if (higherY > verticalDifference)
        verticalDifference = higherY;
    difference.x = second.x - first.x;
    difference.y = second.y - first.y;
    difference.z = second.z - first.z;
    horizontalDistance = CalculatePlanarMagnitude(difference.x, difference.z);
    scaledAngle = ((int32_t)(((uint32_t)(g_twoCharacterHalfFieldOfView)) * 360U));
    degrees = ((float)(((int16_t)(scaledAngle / 65536))));
    horizontalScale = g_twoCharacterParameters[14];
    horizontalScale = __builtin_fmaf(horizontalDistance, g_twoCharacterParameters[10], horizontalScale);
    if (horizontalScale > g_twoCharacterParameters[12])
        horizontalScale = g_twoCharacterParameters[12];
    horizontalScale = degrees * horizontalScale;
    verticalScale = g_twoCharacterParameters[15];
    verticalScale = __builtin_fmaf(verticalDifference, g_twoCharacterParameters[11], verticalScale);
    if (verticalScale > g_twoCharacterParameters[13])
        verticalScale = g_twoCharacterParameters[13];
    verticalScale = degrees * verticalScale;
    {
const float planarRadius = (horizontalDistance / 2.0f) / TanFixed(((int16_t)(((int32_t)((horizontalScale * 65536.0f) / 360.0f)))));
    float verticalRadius = (verticalDifference / 2.0f) / TanFixed(((int16_t)(((int32_t)((verticalScale * 65536.0f) / 360.0f)))));
    if (verticalRadius > kTwoCharacterGeometryProfiles[g_twoCharacterGeometryProfile].maximumVerticalDistance)
        verticalRadius = kTwoCharacterGeometryProfiles[g_twoCharacterGeometryProfile].maximumVerticalDistance;
    distance = planarRadius > verticalRadius ? planarRadius : verticalRadius;
    if (g_twoCharacterParameters[20] > distance)
        distance = g_twoCharacterParameters[20];
    if (!(g_twoCharacterCameraFlags & 1U) && !CAME_IsCollisionEnabled())
        distance *= CAME_GetTwoCharacterViewScale();
    if (distance > kTwoCharacterGeometryProfiles[g_twoCharacterGeometryProfile].maximumDistance)
        distance = kTwoCharacterGeometryProfiles[g_twoCharacterGeometryProfile].maximumDistance;
    targetLift = g_twoCharacterParameters[19];
    targetLift = __builtin_fmaf(distance, g_twoCharacterParameters[16], targetLift);
    target.y += targetLift;
    eye.x = distance;
    eye.y = 0.0f;
    eye.z = 0.0f;
    CAME_RotateTwoCharacterOffset(&eye, ((int32_t)(0U - ((uint32_t)(g_twoCharacterYaw)))));
    eye.x += target.x;
    eye.y += target.y + g_twoCharacterParameters[18];
    eye.z += target.z;
    if (!((g_twoCharacterSubjectFlags[0] | g_twoCharacterSubjectFlags[1]) & 5U)) {
        eye.y = __builtin_fmaf(g_twoCharacterParameters[17], g_twoCharacterParameters[1], eye.y);
    }
    eyeFloor = MapProbe_UpdateIntersectionStateAtPoint(&eye);
    if (eyeFloor - target.y > 10.0f)
        eyeFloor = 0.0f;
    if (eyeFloor > target.y)
        eye.y = eyeFloor + g_twoCharacterParameters[18];
    if (!(0.0f > g_twoCharacterParameters[18])) {
        if (target.y > eye.y)
            eye.y = target.y;
    } else if (eye.y > target.y) {
        eye.y = target.y;
    }
    if (eye.y - target.y > kTwoCharacterGeometryProfiles[g_twoCharacterGeometryProfile].maximumEyeTargetHeight)
        target.y = eye.y - kTwoCharacterGeometryProfiles[g_twoCharacterGeometryProfile].maximumEyeTargetHeight;
    g_twoCharacterEye.requested = eye;
    g_twoCharacterTarget.requested = target;

}
}

void CAME_UpdateTwoCharacterPreset() {
    int16_t offset;
    CameraParameterAssignment *entry;
    if ((((&g_twoCharacterSubjectFlags)[0][0] & 5U) &&
         (((&g_twoCharacterSubjectAuxiliaryFlags)[0][0] & 6U) || MOTI_GetCameraPresetMetric((&g_twoCharacterMotions)[0][0]) > -32.0f)) ||
        (((&g_twoCharacterSubjectFlags)[0][1] & 6U) &&
         (((&g_twoCharacterSubjectAuxiliaryFlags)[0][1] & 5U) || MOTI_GetCameraPresetMetric((&g_twoCharacterMotions)[0][1]) > -32.0f)) ||
        !(((&g_twoCharacterSubjectFlags)[0][0] | (&g_twoCharacterSubjectFlags)[0][1]) & 5U))
        g_twoCharacterTargetPreset = g_twoCharacterPreset;
    else if (!g_twoCharacterTargetPreset)
        g_twoCharacterTargetPreset = ((int32_t)(RandomFloat() * 3.0f));
    offset = ((int16_t)(((uint32_t)(g_twoCharacterTargetPreset)) * 0x50U));
    entry = ((CameraParameterAssignment *)(((SHEN_BYTE *)(g_twoCharacterParameterPresets)) + offset));
    for (; entry->parameter; ++entry)
        *entry->parameter += (entry->value - *entry->parameter) * g_twoCharacterParameters[8];
}

void CAME_UpdateTwoCharacterSubjects() {
#if MATCHING
    CameraTrackedPointWork *volatile slot;
#endif
    CameraTrackedPointWork *point;
    (&g_twoCharacterSubjectFlags)[0][0] = 0;
    (&g_twoCharacterSubjectAuxiliaryFlags)[0][0] = 0;
    point = &(&g_twoCharacterSubjectPoints)[0][0];
#if MATCHING
    slot = point;
#endif
    CHAR_GetPosition((&g_twoCharacterSubjects)[0][0], &point->requested);
    (&g_twoCharacterSubjectFlags)[0][1] = 0;
    (&g_twoCharacterSubjectAuxiliaryFlags)[0][1] = 0;
    point = &(&g_twoCharacterSubjectPoints)[0][1];
#if MATCHING
    slot = point;
#endif
    CHAR_GetPosition((&g_twoCharacterSubjects)[0][1], &point->requested);
}

void CAME_SmoothTrackedPoint(CameraTrackedPointWork *work, int32_t collision) {
    Vector3 targetOffset;
    Vector3 requested;
    Vector3 position;
    Vector3 velocity;
    Vector3 delta;
    CollisionQuery query;
    uint8_t mask[32];
    float distance;
    float remaining;
    float previousSpeed;
    float alignment;
    float acceleration;
    float maximum;
    float limit;
    float speed;
    requested = work->requested;
    if (g_twoCharacterCameraFlags & 6U) {
        position = requested;
        velocity.x = velocity.y = velocity.z = 0.0f;
    } else {
        position = work->smoothed;
        velocity = work->velocity;
        delta.x = requested.x - position.x;
        delta.y = requested.y - position.y;
        delta.z = requested.z - position.z;
        distance = Vector3_CalcMagnitude(&delta);
        if (distance > work->deadZone) {
            delta.x *= (distance - work->deadZone) / distance;
            delta.y *= (distance - work->deadZone) / distance;
            delta.z *= (distance - work->deadZone) / distance;
            delta.x -= velocity.x;
            delta.y -= velocity.y;
            delta.z -= velocity.z;
            previousSpeed = Vector3_CalcMagnitude(&velocity);
            if (previousSpeed != 0.0f) {
                if (previousSpeed == 0.0f) {
                    requested.x = 0.0f;
                    requested.y = 0.0f;
                    requested.z = 0.0f;
                } else {
                    requested.x = velocity.x / previousSpeed;
                    requested.y = velocity.y / previousSpeed;
                    requested.z = velocity.z / previousSpeed;
                }
            } else {
                requested.x = requested.y = requested.z = 0.0f;
            }
            remaining = Vector3_CalcMagnitude(&delta);
            if (remaining != 0.0f) {
                if (remaining == 0.0f) {
                    delta.x = 0.0f;
                    delta.y = 0.0f;
                    delta.z = 0.0f;
                } else {
                    delta.x /= remaining;
                    delta.y /= remaining;
                    delta.z /= remaining;
                }
            } else {
                delta.x = delta.y = delta.z = 0.0f;
            }
            alignment = njInnerProduct(&requested, &delta);
            if (alignment > 1.0f)
                alignment = 1.0f;
            if (!(0.0f > alignment)) {
                acceleration = work->forwardAcceleration;
            } else {
                acceleration = work->reverseAcceleration;
                alignment = -alignment;
            }
            remaining *= 30.0f;
            maximum = __builtin_fmaf(1.0f - alignment, (work->forwardAcceleration + work->reverseAcceleration) / 2.0f, acceleration * alignment) * njSqrt(remaining);
            if (remaining > maximum)
                remaining = maximum;
            delta.x = delta.x * remaining * 0.033333331f;
            delta.y = delta.y * remaining * 0.033333331f;
            delta.z = delta.z * remaining * 0.033333331f;
            velocity.x += delta.x;
            velocity.y += delta.y;
            velocity.z += delta.z;
            limit = work->speedLimitRatio * distance;
            speed = Vector3_CalcMagnitude(&velocity);
            if (speed > limit) {
                velocity.x *= limit / speed;
                velocity.y *= limit / speed;
                velocity.z *= limit / speed;
            }
        } else if (!(distance > work->deadZone * work->stopDistanceRatio)) {
            velocity.x = velocity.y = velocity.z = 0.0f;
        } else {
            velocity.x *= work->damping;
            velocity.y *= work->damping;
            velocity.z *= work->damping;
            if (0.0001f > Vector3_CalcMagnitude(&velocity))
                velocity.x = velocity.y = velocity.z = 0.0f;
        }
        if (0.0f != velocity.x || 0.0f != velocity.z) {
            if (collision) {
                CopyAndClearCollisionMaskBit(mask, MAPCTRL_GetCollisionMask(), 9);
                targetOffset = g_twoCharacterTarget.requested;
                targetOffset.x -= position.x;
                targetOffset.y -= position.y;
                targetOffset.z -= position.z;
                if (5.0f > Vector3_CalcMagnitude(&targetOffset)) {
                    query.mode = CQ_Capsule;
                    query.shape.line.end.x = position.x;
                    query.shape.line.end.y = position.z;
                    query.shape.line.start.x = position.x + velocity.x;
                    query.shape.line.start.y = position.z + velocity.z;
                    query.shape.line.width = 0.19999999f;
                    if (((int8_t)(ExecuteMathFnWrapper((const CollisionLineQuery *)&query, mask)))) {
                        query.shape.line.start.y = position.z;
                        if (!((int8_t)(ExecuteMathFnWrapper((const CollisionLineQuery *)&query, mask)))) {
                            velocity.z = 0.0f;
                        } else {
                            query.shape.line.start.x = position.x;
                            query.shape.line.start.y = position.z + velocity.z;
                            if (((int8_t)(ExecuteMathFnWrapper((const CollisionLineQuery *)&query, mask))))
                                velocity.z = 0.0f;
                            velocity.x = 0.0f;
                        }
                    }
                }
            }
            position.x += velocity.x;
            position.y += velocity.y;
            position.z += velocity.z;
        }
    }
    work->smoothed = position;
    work->velocity = velocity;
}

void CAME_SmoothTwoCharacterSubjects() {
    CAME_SmoothTrackedPoint(&g_twoCharacterSubjectPoints[0], 0);
    CAME_SmoothTrackedPoint(&g_twoCharacterSubjectPoints[1], 0);
}

void CAME_SmoothTwoCharacterCameraPoints() {
    CAME_SmoothTrackedPoint(&g_twoCharacterEye, CAME_IsCollisionEnabled() == 1);
    CAME_SmoothTrackedPoint(&g_twoCharacterTarget, 0);
}

void CAME_FinalizeTrackedPoint(CameraTrackedPointWork *work, int32_t collision) {
    Vector3 candidate;
    Vector3 targetOffset;
    Vector3 movement;
    CollisionQuery query;
    uint8_t mask[32];
    float blend;
    movement = work->smoothed;
    if (g_twoCharacterCameraFlags & 5U) {
        work->position = movement;
    } else {
    candidate.x = movement.x - work->position.x;
    candidate.y = movement.y - work->position.y;
    candidate.z = movement.z - work->position.z;
    blend = __builtin_fmaf(Vector3_CalcMagnitude(&candidate), work->finalBlendSlope, work->finalBlendBase);
    if (work->finalBlendMinimum > blend)
        blend = work->finalBlendMinimum;
    movement.x = candidate.x * blend;
    movement.y = candidate.y * blend;
    movement.z = candidate.z * blend;
    candidate.x = work->position.x + movement.x;
    candidate.y = work->position.y + movement.y;
    candidate.z = work->position.z + movement.z;
    if (collision) {
        CopyAndClearCollisionMaskBit(mask, MAPCTRL_GetCollisionMask(), 9);
        targetOffset = g_twoCharacterTarget.requested;
        targetOffset.x -= work->position.x;
        targetOffset.y -= work->position.y;
        targetOffset.z -= work->position.z;
        if ((work->position.x != candidate.x || work->position.z != candidate.z) && 5.0f > Vector3_CalcMagnitude(&targetOffset)) {
            query.mode = CQ_Capsule;
            query.shape.line.end.x = work->position.x;
            query.shape.line.end.y = work->position.z;
            query.shape.line.start.x = candidate.x;
            query.shape.line.start.y = candidate.z;
            query.shape.line.width = 0.19999999f;
            if (((int8_t)(ExecuteMathFnWrapper((const CollisionLineQuery *)&query, mask)))) {
                query.shape.line.start.y = work->position.z;
                if (!((int8_t)(ExecuteMathFnWrapper((const CollisionLineQuery *)&query, mask)))) {
                    candidate.z = work->position.z;
                } else {
                    query.shape.line.start.x = work->position.x;
                    query.shape.line.start.y = candidate.z;
                    if (!((int8_t)(ExecuteMathFnWrapper((const CollisionLineQuery *)&query, mask))))
                        candidate.x = work->position.x;
                    else
                        candidate = work->position;
                }
            }
        }
    }
    work->position = candidate;
    }
}

void CAME_FinalizeTwoCharacterCameraPoints() {
    CAME_FinalizeTrackedPoint(&g_twoCharacterEye, CAME_IsCollisionEnabled() != 0);
    CAME_FinalizeTrackedPoint(&g_twoCharacterTarget, 0);
    g_twoCharacterCameraFlags &= ~5U;
}

void CAME_InitializeTwoCharacterCamera() {
    CAME_SetFieldOfView(CAME_GetBaseFieldOfView());
    g_twoCharacterHalfFieldOfView = ((int16_t)(CAME_GetBaseFieldOfView() / 2));
    g_twoCharacterResetFrames = 1;
    g_twoCharacterCameraFlags = 1;
    CAME_InitializeTwoCharacterTracking();
    CAME_InitializeTwoCharacterParameters();
    CAME_ResetTwoCharacterPreset(4);
    g_twoCharacterPreset = 0;
}

void CAME_UpdateTwoCharacterCamera() {
    if (g_twoCharacterResetFrames > 0) {
        --g_twoCharacterResetFrames;
        g_twoCharacterCameraFlags = 1;
    }
    CAME_UpdateTwoCharacterSubjects();
    CAME_SmoothTwoCharacterSubjects();
    CAME_UpdateTwoCharacterYaw();
    CAME_ComputeTwoCharacterPose();
    CAME_UpdateTwoCharacterPreset();
    CAME_SmoothTwoCharacterCameraPoints();
    CAME_FinalizeTwoCharacterCameraPoints();
    CAME_SetEyePosition(&g_twoCharacterEye.position);
    CAME_SetTargetPosition(&g_twoCharacterTarget.position);
}

void CAME_InitializePlayerFollow() {
    g_CameraOverrideActiveFlag = 0;
    CAME_FollowDistanceNullsub(-1.0f, 0);
    CAME_FollowTargetNullsub(0);
    CAME_SetCombatCameraActive(0);
    CameraDistanceFromPlayer = 3.1f;
    CameraHeightAbovePlayer = 1.3f;
    CameraHeightAbovePlayer_MAX = 1.3f;
    CAME_GetPlayerFollowAngle();
    CameraYAngle = 1.19999995f;
    g_bIsConversationCamInactive = 1;
    g_CameraCollisionEnabled = 1;
    g_playerFollowUpdateState = 0;
    g_numFramesActive = 0;
    g_cameraDeltaTimeRampStep = 0.0f;
    g_cam_frm_counter = 0;
    g_conversationCameraFollowOverride = 0;
    g_cam1_intersect_status = 0;
    g_cameraFollowBlendRate = 0.069999993f;
    g_cameraOverrideFlipDirectionActive = 0;
}

CameraPlayerState g_playerCameraState = SHEN_ZERO;
int32_t g_camera_rot_step_lock = 0;
int32_t useAnalogInput = 0;
uint8_t rawAnalogInputValue = 0;
int16_t g_curr_look_around_frms = 0;
int32_t g_look_around_angle_x = 0;
int32_t g_look_around_angle_y = 0;
int32_t g_playerCameraAngles_0 = 0;
int32_t g_playerCameraAngles_1 = 0;
int32_t g_ctrlLookAtEnabled = 0;
int32_t g_ctrl_set_lookat = 0;
float g_lookAroundCameraBias = 0.0f;
float g_lookAroundCameraDistance = 0.0f;
Vector3 g_lookAroundHeadAnchor = SHEN_ZERO;
float g_curr_look_around_factor = 0.0f;
int32_t g_ctrlLookAtYaw = 0;
int32_t g_ctrlLookAtPitch = 0;
int32_t g_ctrlLookAtAppliedYaw = 0;
int32_t g_ctrlLookAtAppliedPitch = 0;
Vector3 g_ctrlLookAtPoint = SHEN_ZERO;
int32_t g_turnYawOffsetActive = 0;
int32_t g_turnYawOffsetFromAccum = 0;
CameraOrbitWork g_tmp_cam_fstep_0 = SHEN_ZERO;
CameraOrbitWork g_cam_target_orbit_state = SHEN_ZERO;
Vector3 GCameraPos = SHEN_ZERO;
int32_t g_cam_input_base_yaw = 0;
int32_t g_cam_input_pitch = 0;
Vector3 g_followCameraDesiredEye = SHEN_ZERO;
Vector3 g_CameraLookDirection = SHEN_ZERO;
int32_t g_cameraTargetYaw = 0;
int32_t g_cameraTargetPitch = 0;
int16_t g_rawAnalogMagnitudeFixed = 0;
int16_t g_lookAroundRadialAccumulator = 0;
int32_t g_cameraControlYaw = 0;
float smoothed_cam_rots[32] = {0};
float filtered_cam_rots[32] = {0};
Vector3 g_tmp_interpolated_cam_pos = SHEN_ZERO;
Vector3 targetCameraStepPosition = SHEN_ZERO;
Vector3 g_lookAroundTargetPosition = SHEN_ZERO;
float g_lookAroundOrbitStep = 0.0f;
float g_lookAroundTargetStep = 0.0f;
int32_t g_lookAroundAuthorActive = 0;
int32_t g_lookAroundAuthorEnabled = 0;

void CAME_SetLookAtEnabled(int32_t enabled) {
    g_ctrlLookAtEnabled = enabled;
}

int32_t g_lookAroundYawLimit = 0;
int32_t g_lookAroundPitchLimit = 0;
int32_t g_lookAroundAuthorState = 0;
Vector3 g_manualCameraEye = SHEN_ZERO;
Vector3 g_manualCameraTarget = SHEN_ZERO;
Vector3 g_manualCameraSideStep = SHEN_ZERO;
int32_t g_manualCameraFieldOfView = 0;
int32_t g_manualCameraZoomState = 0;

void CAME_InitializeManualTargetView() {
    Vector3 direction;
    float scale;
    CAME_GetEyePosition(&g_manualCameraEye);
    CAME_GetTargetPosition(&g_manualCameraTarget);
    direction.x = g_manualCameraTarget.x - g_manualCameraEye.x;
    direction.y = g_manualCameraTarget.y - g_manualCameraEye.y;
    direction.z = g_manualCameraTarget.z - g_manualCameraEye.z;
    Vector3_NormalizeInPlace(&(direction));
    g_manualCameraTarget.x = direction.x + g_manualCameraEye.x;
    g_manualCameraTarget.y = direction.y + g_manualCameraEye.y;
    g_manualCameraTarget.z = direction.z + g_manualCameraEye.z;
    CAME_SetTargetPosition(&g_manualCameraTarget);
    scale = 0.39999998f;
    g_manualCameraSideStep.x = -(direction.z * scale);
    g_manualCameraSideStep.y = direction.y;
    g_manualCameraSideStep.z = direction.x * scale;
    g_manualCameraFieldOfView = 0x2aaa;
}

void CAME_UpdateManualTargetView() {
    float stickX;
    float stickY;
    Vector3 target;
    Vector3 current;
    const InputSlot *const input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    stickX = ((float)(((int32_t)(input->leftStickX)) - 128));
    stickY = ((float)(((int32_t)(input->leftStickY)) - 128));

    target.x = g_manualCameraTarget.x + (g_manualCameraSideStep.x * stickX) / 128.0f;
    target.y = g_manualCameraTarget.y - (stickY * 0.25f) / 128.0f;
    target.z = g_manualCameraTarget.z + (g_manualCameraSideStep.z * stickX) / 128.0f;

    CAME_GetTargetPosition(&current);
    target.x = (target.x - current.x) / 16.0f + current.x;
    target.y = (target.y - current.y) / 16.0f + current.y;
    target.z = (target.z - current.z) / 16.0f + current.z;
    CAME_SetTargetPosition(&target);
    if (g_manualCameraZoomState == 1) {
        if (g_manualCameraFieldOfView > 0x71c) {
            g_manualCameraFieldOfView -= 0x36;
        } else {
            g_manualCameraFieldOfView = 0x71c;
            g_manualCameraZoomState = 0;
        }
    } else if (g_manualCameraZoomState == 2) {
        if (g_manualCameraFieldOfView < 0x2aaa) {
            g_manualCameraFieldOfView += 0xb6;
        } else {
            g_manualCameraFieldOfView = 0x2aaa;
            g_manualCameraZoomState = 0;
        }
    }
    CAME_SetFieldOfView(g_manualCameraFieldOfView);
}

void CAME_SetManualZoomState(int32_t state) {
    g_manualCameraZoomState = state;
}

int32_t CAME_GetManualZoomState() {
    return g_manualCameraZoomState;
}

int32_t CAME_GetManualZoomPercent() {
    float percent = ((float)(0x2aaa - g_manualCameraFieldOfView));
    percent /= 182.04443f;
    percent /= 49.99878f;
    percent *= 100.0f;
    return ((int32_t)(percent));
}

int32_t CAME_BeginAuthorControl() {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo)
        control->ryo->renderOpacity = 1.0f;
    g_tmp_cam_fstep_0.interpolationEnabled = 1;
    g_tmp_cam_fstep_0.orbit.x = 0.0f;
    g_tmp_cam_fstep_0.orbit.y = 0.0f;
    g_tmp_cam_fstep_0.targetYaw = 0;
    g_tmp_cam_fstep_0.targetPitch = 0;
    g_tmp_cam_fstep_0.yaw = 0;
    g_tmp_cam_fstep_0.pitch = 0;
    g_cam_target_orbit_state.interpolationEnabled = 1;
    g_cam_target_orbit_state.orbit.x = 1.0f;
    g_cam_target_orbit_state.orbit.y = 1.0f;
    g_cam_target_orbit_state.yaw = 0;
    g_cam_target_orbit_state.pitch = 0;
    g_lookAroundTargetStep = 0.08333333f;
    g_lookAroundOrbitStep = 0.08333333f;
    g_lookAroundAuthorActive = 1;
    g_lookAroundYawLimit = 0xaaa;
    g_lookAroundPitchLimit = 0xaaa;
    g_lookAroundAuthorState = CAME_GetAuthorGameState();
    g_playerCameraAngles_0 = 0;
    g_playerCameraAngles_1 = 0;
    g_look_around_angle_x = 0;
    g_look_around_angle_y = 0;
    CAME_ResetLookAroundState();
    CAME_SelectPlayerControlRequest(0);
    return 1;
}

void CAME_ResetAuthorControl() {
    CAME_ResetLookAroundState();
    g_lookAroundAuthorActive = 0;
    g_lookAroundAuthorState = -1;
    {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo)
        control->ryo->renderOpacity = 1.0f;
    CAME_SelectPlayerControlRequest(0);

}
}

int32_t GetHasAuthorState() {
    const int32_t author = CAME_GetAuthorGameState();
    if (g_lookAroundAuthorEnabled && (g_lookAroundAuthorActive || author == 8 || author == 6)) {
        if (PADC_GetInput(MAPCTRL_GetPadCaptureEntry())) {
            if (!g_lookAroundAuthorActive)
                return CAME_BeginAuthorControl();
            if (g_lookAroundAuthorState == CAME_GetAuthorGameState())
                return 1;
            CAME_ResetAuthorControl();
        }
    }
    return 0;
}

void HandleCameraForAuthorState() {
    Vector3 direction;
    float distance;
    int32_t yaw;
    int32_t pitch;
    float pressure;
    int32_t axis;
    CAME_GetEyePosition(&g_tmp_interpolated_cam_pos);
    GCameraPos = g_tmp_interpolated_cam_pos;
    CAME_GetTargetPosition(&g_lookAroundTargetPosition);
    direction = Vector3_Subtract(g_lookAroundTargetPosition, g_tmp_interpolated_cam_pos);
    distance = CAME_GetDirectionAngles(&direction, &g_cam_input_base_yaw, &g_cam_input_pitch);
    g_cam_target_orbit_state.orbit.y = distance;
    g_cam_target_orbit_state.orbit.x = distance;
    {
const uint32_t yawProduct = ((uint32_t)(((int16_t)(g_playerCameraAngles_0)))) * ((uint32_t)(g_lookAroundYawLimit));
    yaw = ((int32_t)(yawProduct)) / 0x8000;
    g_cam_target_orbit_state.targetYaw = ((int32_t)(0U - ((uint32_t)(yaw))));
    {
const uint32_t pitchProduct = ((uint32_t)(((int16_t)(g_playerCameraAngles_1)))) * ((uint32_t)(g_lookAroundPitchLimit));
    pitch = ((int32_t)(pitchProduct)) / 0x8000;
    g_cam_target_orbit_state.targetPitch = ((int32_t)(0U - ((uint32_t)(pitch)) * ((uint32_t)(g_cameraVerticalInputSign))));
    InterpolateAnalogStickValues(&g_cam_target_orbit_state, &GCameraPos, &g_lookAroundTargetPosition, g_cam_target_orbit_state.orbit.y);
    CAME_GetEyePosition(&g_tmp_interpolated_cam_pos);
    direction = Vector3_Subtract(g_lookAroundTargetPosition, g_tmp_interpolated_cam_pos);
    CAME_NormalizeOrbitVector(&direction);
    pressure = CAME_UpdateAnalogPressure(0);
    for (axis = 0; axis < 3; ++axis) {
        float value = (&g_tmp_interpolated_cam_pos.x)[axis];
        const float step = (&direction.x)[axis] * pressure;
        value = __builtin_fmaf(g_lookAroundCameraBias, step, value);
        (&g_tmp_interpolated_cam_pos.x)[axis] = value;
    }
    GCameraPos = g_tmp_interpolated_cam_pos;
    { int32_t axis = 0;
for (; axis < 3; ++axis) {
        float value = (&g_lookAroundTargetPosition.x)[axis];
        const float step = (&direction.x)[axis] * pressure;
        value = __builtin_fmaf(g_lookAroundCameraBias, step, value);
        (&g_lookAroundTargetPosition.x)[axis] = value;
    }
}
    CAME_SetEyePosition(&g_tmp_interpolated_cam_pos);
    CAME_SetTargetPosition(&g_lookAroundTargetPosition);

}

}
}

int32_t CAME_CanUseLookAround() {
    int32_t author;
    if (!navIsNavigationControlBlocked() && !VFMA_GetActiveTaskData())
        return 0;
    author = CAME_GetAuthorGameState();
    if (author != 0 && author != 10)
        return 0;
    {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    return control->ryo ? 1 : 0;

}
}

int32_t CAME_GetPlayerFacingYaw() {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;
    if (!ryo)
        return 0;
    if (navIsNavigationControlBlocked()) {
        const int32_t state = GetPlayerAnimationState();
        if (state == 4 || state == 10 || state == 11)
            return ((int16_t)(MOTM_GetWorldYaw(ryo)));
    }
    return ((int16_t)(charaGetWorldYaw(ryo)));
}

int32_t CAME_UpdatePlayerState(CameraPlayerState *state) {
    Vector3 position;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;
    if (!ryo) {
        state->owner = nullptr;
        return 0;
    }

    CHAR_GetPosition(ryo, &position);
    if (state->owner) {
        state->motionDelta.x = position.x - state->position.x;
        state->motionDelta.y = position.y - state->position.y;
        state->motionDelta.z = position.z - state->position.z;
    } else {
        state->motionDelta.x = 0.0f;
        state->motionDelta.y = 0.0f;
        state->motionDelta.z = 0.0f;
    }
    mtwkGetCharaBonePosition(ryo, 0x2f, &state->headAnchor);
    state->headAnchor.y += 0.12f;
    state->position = position;
    state->owner = ryo;
    state->previousYawDelta = state->yaw;
    state->yaw = CAME_GetPlayerFacingYaw();
    state->previousYawDelta = ((int32_t)(((uint32_t)(state->previousYawDelta)) - ((uint32_t)(state->yaw))));
    state->animationState = GetPlayerAnimationState();
    state->node = CHAR_GetTransformNode(state->owner);
    if (state->node)
        state->node = state->node->transformLink;
    return 1;
}

void RotateAndNormalise(CameraOrbitWork *orbit, const Vector3 *anchor, int32_t yaw, int32_t pitch, int32_t mode, Vector3 *output) {
    int32_t sector;
    int32_t lastSector;
    int32_t previousSector;
    int32_t nextSector;
    float fraction;
    float first;
    float second;
    float third;
    float fourth;
    float quadratic;
    float cubic;
    float linear;
    float depth;
    float delta;
    float rise;
    float lowered;
    float negativeDepth;
    float clearance;
    float maximumDepth;
    float positiveDepth;
    Vector3 offset;
    float distance;
    float scale;
    const int32_t sampleYaw = ((int32_t)(((uint32_t)(g_cam_input_base_yaw)) + ((uint32_t)(orbit->yaw))));
    orbit->yaw = ApplyAnalogStickRotationSmoothing(orbit->yaw, orbit->targetYaw, 32);
    orbit->pitch = ApplyAnalogStickRotationSmoothing(orbit->pitch, orbit->targetPitch, 32);
    sector = sampleYaw / 0x7d2;
    fraction = ((float)(sampleYaw % 0x7d2)) / 2002.0f;
    if (fraction < 0.0f) {
        fraction += 1.0f;
        --sector;
    }
    if (fraction > 1.0f) {
        fraction -= 1.0f;
        ++sector;
    }
    previousSector = sector - 1;
    nextSector = sector + 1;
    lastSector = sector + 2;
    first = -filtered_cam_rots[previousSector & 31];
    second = -filtered_cam_rots[sector & 31];
    third = -filtered_cam_rots[nextSector & 31];
    fourth = -filtered_cam_rots[lastSector & 31];
    quadratic = (((first * 2.0f) - (second * 2.0f)) + third) - fourth;
    cubic = ((second - first) - third) + fourth;
    linear = third - first;
    quadratic *= fraction;
    cubic *= fraction;
    cubic *= fraction;
    cubic *= fraction;
    cubic = __builtin_fmaf(fraction, quadratic, cubic);
    cubic = __builtin_fmaf(fraction, linear, cubic);
    depth = cubic + second;
    delta = depth - orbit->orbit.z;
    if (orbit->interpolationEnabled && (delta < 0.0f ? -delta : delta) > 0.01f) {
        float maximumStep;
        delta *= (orbit->orbit.z < 0.0f ? -orbit->orbit.z : orbit->orbit.z) > (depth < 0.0f ? -depth : depth) ? g_lookAroundTargetStep : g_lookAroundOrbitStep;
        maximumStep = 0.35f;
        if ((delta < 0.0f ? -delta : delta) > maximumStep)
            delta = ((delta < 0.0f ? -delta : delta) < 1.1920929e-07f ? 0.0f : (delta > 0.0f ? 1.0f : -1.0f)) * maximumStep;
        if ((delta < 0.0f ? -delta : delta) < 0.01f)
            orbit->orbit.z += delta > 0.0f ? 0.01f : -0.01f;
        else
            orbit->orbit.z += delta;
    } else {
        orbit->orbit.z = depth;
    }
    rise = anchor->y - g_playerCameraState.position.y;
    lowered = rise + -2.0f;
    negativeDepth = lowered > -1.0f ? lowered : -1.0f;
    clearance = (g_playerCameraState.position.y - anchor->y) + -0.01f;
    if (clearance > depth)
        depth = clearance;
    maximumDepth = -0.45f;
    positiveDepth = depth > maximumDepth ? maximumDepth : depth;
    if (!mode) {
        orbit->orbit.z = -2.0f;
        negativeDepth = -2.0f;
        positiveDepth = -2.0f;
    }
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -orbit->orbit.z;
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper((int16_t)(yaw + orbit->yaw));
    Matrix4x4_RotateAroundX_Wrapper((int16_t)(pitch + orbit->pitch));
    Matrix4x4_TransformPoint(&offset, output);
    Matrix4x4_Pop(1);
    distance = njScalor(output);
    if ((int16_t)(pitch + orbit->pitch) < 0)
        scale = distance / negativeDepth;
    else
        scale = distance / positiveDepth;
    output->y *= scale;
    CAME_NormalizeOrbitVector(output);
    output->x *= distance;
    output->z *= distance;
    distance /= scale;
    output->y *= distance;
    if (mode != 1) {
        output->x = -output->x;
        output->y = -output->y;
        output->z = -output->z;
    }
    output->x += anchor->x;
    output->y += anchor->y;
    output->z += anchor->z;
}

void MaintainHorizontalDistance(Vector3 *point, const Vector3 *origin, float distance) {
    Vector3 direction;
    float x;
    float z;
    Vector3 center = {0};
     float currentDistance;

    center.x = origin->x;
    center.y = point->y;
    center.z = origin->z;
    {
Vector3 separation = {0};
    separation.x = center.x - point->x;
    separation.y = center.y - point->y;
    separation.z = center.z - point->z;
    currentDistance = Vector3_CalcMagnitude(&(separation));
    if (!(distance > currentDistance))
        return;

    if (currentDistance < 0.0009999999f) {
        {
    struct Vector3 initialValue34 = {0};
    direction = initialValue34;
}
    } else {
        {
    struct Vector3 initialValue35 = {0};
    initialValue35.x = point->x - center.x;
    initialValue35.y = point->y - center.y;
    initialValue35.z = point->z - center.z;
    direction = initialValue35;
}
        Vector3_NormalizeInPlace(&(direction));
    }
    x = center.x;
    x = __builtin_fmaf(distance, direction.x, x);
    point->x = x;
    z = center.z;
    z = __builtin_fmaf(distance, direction.z, z);
    point->z = z;

}
}

void CAME_CalculateFollowOffset(Vector3 *offset) {
    uint32_t angle;
    float radius;
    float scale;
    int32_t halfFieldOfView;
    Vector2 angles;
    float y;
    float height;
    if (navHasTatehizaState()) {
        Vector3 head;
        Vector3 position;
        mtwkGetCharaBonePosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, 47, &head);
        CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &position);
        height = head.y - position.y;
    } else {
        height = CameraHeightAbovePlayer;
    }
    height -= CameraYAngle;
    angle = ArcTan2Fixed(height, CameraDistanceFromPlayer);
    radius = __builtin_sqrtf(CameraDistanceFromPlayer * CameraDistanceFromPlayer + height * height);
    scale = CalculateFixedTangent(0x1555U);
    halfFieldOfView = CAME_GetFieldOfView() / 2;
    scale /= CalculateFixedTangent(((uint32_t)(halfFieldOfView)));
    radius *= scale;
    y = 0.0f;
    CalculateFixedSinCos(angle, &angles);
    offset->x = 0.0f;
    y += angles.x * radius;
    offset->y = y + CameraYAngle;
    offset->z = angles.y * radius;
}

void CAME_ComputeLocalFollowEye(Vector3 *eye) {
    Vector3 position;
    Vector3 offset;
    uint32_t rotation;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;

    CHAR_GetPosition(ryo, &position);
    CAME_CalculateFollowOffset(&offset);
    if (!g_playerFollowUpdateState)
        rotation = 0U;
    else
        rotation = 0x8000U - ((uint32_t)(g_playerFollowUpdateState)) * 0x1555U;
    RotateAroundYAndTransformWorldCoords(&offset, eye, &position, ((int16_t)(((uint32_t)(navResolveCharacterFacingYaw(ryo, 1))) + rotation)));
}

void CAME_ResetFollowViewSide() {
    g_playerFollowUpdateState = 0;
}

void CAME_SetFollowViewSide(int32_t side) {
    Vector3 eye;
    g_playerFollowUpdateState = side;

    CAME_ComputeLocalFollowEye(&eye);
    CAME_SetEyePosition(&eye);
}

void CAME_SetFollowFacingMode(int32_t mode) {
    g_followCameraFacingMode = mode;
}

void CAME_SetFollowFacingBlend(float blend) {
    g_followCameraFacingBlend = blend;
}

void CAME_ClearReverseFollowView() {
    if (g_cameraOverrideFlipDirectionActive)
        g_followCameraFacingBlend = 0.19999999f;
    g_cameraOverrideFlipDirectionActive = 0;
}

void CAME_BeginFollowFade() {
    g_followCameraTargetBlendRate = 0.0009999999f;
    g_followCameraFadeFrames = 30;
}

int32_t CAME_GetFollowFacingYaw() {
    int32_t state;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;
    if (!ryo)
        return 0;
    if (navIsNavigationControlBlocked() && ((uint8_t)(navGetCameraControlMode())) == 2) {
        playerFacingAngle = CAME_GetControlYaw();
        return playerFacingAngle;
    }
    if (g_cameraOverrideFlipDirectionActive && !g_followCameraFacingMode) {
        playerFacingAngle = ((int16_t)(CAME_GetControlYaw()));
        return playerFacingAngle;
    }
    state = GetPlayerAnimationState();
    if (state == 4 || state == 10) {
        playerFacingAngle = ((int16_t)(MOTM_GetWorldYaw(ryo)));
        return playerFacingAngle;
    }
    if (GetVehicleCameraMode() == 1) {
        playerFacingAngle = ((int16_t)(GetVehicleCameraYaw()));
        return playerFacingAngle;
    }
    if (!g_followCameraFacingMode) {
        int16_t difference;
        const int32_t yaw = charaGetWorldYaw(ryo);
        const int16_t delta = ((int16_t)(((uint32_t)(yaw)) - ((uint32_t)(playerFacingAngle))));
        float blended = ((float)(playerFacingAngle));
        blended = __builtin_fmaf(g_followCameraFacingBlend, ((float)(delta)), blended);
        playerFacingAngle = ((int16_t)(((int32_t)(blended))));
        difference = ((int16_t)(((uint32_t)(playerFacingAngle)) - ((uint32_t)(yaw))));
        if (difference > -0x38e && difference < 0x38e)
            g_followCameraFacingBlend = 1.0f;
    } else {
        playerFacingAngle = ((int16_t)(MOTM_GetWorldYaw(ryo)));
    }
    return playerFacingAngle;
}

bool CAME_IsAutomaticHeightEnabled() {
    return !(CAME_GetTaskData()->flags & 8U);
}

void CAME_RestorePlayerOpacity() {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;
    if (1.0f > ryo->renderOpacity) {
        const float remaining = 1.0f - ryo->renderOpacity;
        float opacity = ryo->renderOpacity;
        opacity = __builtin_fmaf(0.089999996f, remaining, opacity);
        if (opacity > 0.97999996f)
            opacity = 1.0f;
        ryo->renderOpacity = opacity;
    }
}

void CAME_SmoothFollowPoint(const Vector3 *desired, Vector3 *current, Vector3 *velocity) {
    float projection;
    float previousSpeed;
    float speed;
    float absoluteLength;
    float absoluteSpeed;
    Vector3 step = {0};
    float length;

    step.x = (desired->x - current->x) / 5.0f;
    step.y = (desired->y - current->y) / 5.0f;
    step.z = (desired->z - current->z) / 5.0f;
    length = step.y * step.y;
    length = __builtin_fmaf(step.x, step.x, length);
    length = __builtin_fmaf(step.z, step.z, length);
    length = __builtin_sqrtf(length);
    if (!(length > 0.0f)) {
    velocity->x = 0.0f;
    velocity->y = 0.0f;
    velocity->z = 0.0f;
        return;
    }
    projection = velocity->y * step.y;
    {
    float fmaValue0 = projection;
    float fmaValue1 = step.x;
    float fmaValue2 = velocity->x;
    fmaValue0 = SHEN_FMA(fmaValue1, fmaValue2, fmaValue0);
    projection = fmaValue0;
}
    projection = __builtin_fmaf(step.z, velocity->z, projection);
    previousSpeed = projection / length;
    if ((previousSpeed > 0.0f && !(length > 0.0f)) || (!(previousSpeed > 0.0f) && length > 0.0f))
        previousSpeed = 0.0f;
    speed = previousSpeed + 0.031999998f;
    absoluteLength = length < 0.0f ? -length : length;
    absoluteSpeed = speed < 0.0f ? -0.031999998f - previousSpeed : speed;
    if (absoluteLength > absoluteSpeed) {
        const float scale = speed / length;
        step.x *= scale;
        step.y *= scale;
        step.z *= scale;
    }
    current->x += step.x;
    current->y += step.y;
    current->z += step.z;
    *velocity = step;
}

float CAME_GetFollowHeightBias(const Vector3 *position) {
    Vector3 local;
    Vector3 root;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;

    CHAR_WorldToLocalPoint(ryo, position, &local);
    if (!CheckIsPointIntersectWith(&local, nullptr, CAMERA_HEIGHT_BIAS_REGION))
        return 0.0f;

    CHAR_GetPosition(ryo, &root);
    return MapProbe_UpdateIntersectionStateAtPoint(position) - root.y;
}

void Vector3_AddInPlace(Vector3 *value, const Vector3 *addend);
float Vector3_ScaleToLength(Vector3 *out, const Vector3 *value, float length);

void CAME_ComputeThirdPersonPose(Character *character, Vector3 *eye, Vector3 *target, int32_t mode) {
    Vector3 offset;
    Vector3 desiredDirection;
    Vector3 currentDirection;
    Vector3 current;
    Vector3 desired;
    CHAR_GetPosition(character, target);
    CAME_CalculateFollowOffset(&offset);
    switch (mode) {
    case 0:
        CAME_ComputeLocalFollowEye(eye);
        break;
    case 2:
        RotateAroundYAndTransformWorldCoords(&offset, &desired, target, (int16_t)CAME_GetFollowFacingYaw());
        CAME_GetEyePosition(&current);
        Vector3_Difference(&desiredDirection, &desired, target);
        Vector3_Difference(&currentDirection, &current, target);
        currentDirection.y = 0.0f;
        desiredDirection.y = 0.0f;
    case 1:
        RotateAroundYAndTransformWorldCoords(&offset, eye, target, CAME_GetFollowFacingYaw());
        break;
    }
    if (g_CameraCollisionEnabled) {
        CameraCollisionProbe probe;
        Vector3 localEye;
        Vector3 localTarget;
        Vector3 direction;
        float distance;
        COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
        CHAR_GetPosition(character, target);
        CHAR_WorldToLocalPoint(character, eye, &localEye);
        CHAR_WorldToLocalPoint(character, target, &localTarget);
        direction.x = localEye.x - localTarget.x;
        direction.y = 0.0f;
        direction.z = localEye.z - localTarget.z;
        if (__builtin_fmaf(direction.x, direction.x, direction.z * direction.z) != 0.0f) {
            njUnitVector(&direction);
            probe.start = &localTarget;
            probe.direction = &direction;
            probe.hitRecord = nullptr;
            probe.radius = CCOW_GetRadialExtent(character) + -0.11f;
            probe.flags = 1;
            distance = CAME_TraceFollowCollision(&probe);
        } else {
            distance = CameraDistanceFromPlayer;
        }
        distance += 0.19999999f;
        if (distance > CameraDistanceFromPlayer)
            distance = CameraDistanceFromPlayer;
        if (distance > g_followCameraCollisionDistance) {
            float step = (distance - g_followCameraCollisionDistance) * 0.02f;
            if (step > 0.29999998f)
                step = 0.29999998f;
            distance = g_followCameraCollisionDistance + step;
        }
        g_followCameraCollisionDistance = distance;
        if (CameraDistanceFromPlayer > distance) {
            float retraction;
            localEye.x = __builtin_fmaf(distance, direction.x, localTarget.x);
            localEye.z = __builtin_fmaf(distance, direction.z, localTarget.z);
            retraction = CameraDistanceFromPlayer - distance;
            localTarget.x -= direction.x * retraction;
            localTarget.z -= direction.z * retraction;
            CHAR_LocalToWorldPoint(character, &localEye, eye);
            CHAR_LocalToWorldPoint(character, &localTarget, target);
        }
    }
    if (mode == 2) {
        CHAR_GetPosition(character, target);
        CAME_CalculateFollowOffset(&offset);
        RotateAroundYAndTransformWorldCoords(&offset, &desired, target, (int16_t)(CAME_GetFollowFacingYaw() + 0x8000));
        Vector3_Difference(&desiredDirection, &desired, target);
        desiredDirection.y = 0.0f;
        if (0.01f > __builtin_fmaf(desiredDirection.x, desiredDirection.x, desiredDirection.z * desiredDirection.z)) {
            desired.x = 0.0f;
            desired.y = 0.0f;
            desired.z = 0.0f;
        } else {
            Vector3_ScaleToLength(&desired, &desiredDirection, CAME_GetDistanceOffset());
        }
        Vector3_AddInPlace(target, &desired);
    }
    target->y += CameraYAngle;
    if (navHasTatehizaState() && cpctIsTatehizaStateActive() != 0x4f)
        g_followCameraProbeDistance = 0.0f;
    else if (1.0f > g_followCameraProbeDistance)
        g_followCameraProbeDistance += 0.099999994f;

    {
    Vector3 position;
    float distance;
    CHAR_GetPosition(character, &position);
    distance = CalculatePlanarDistanceBetweenPoints(eye, &position);
    if (1.5f > distance) {
        float lift;
        float maximum;
        float gap;
        gap = 1.5f - distance;
        lift = 0.59999996f > gap ? gap : 0.59999996f;
        maximum = (position.y - eye->y) + 1.9499999f;
        if (!(maximum > lift))
            lift = maximum;
        eye->y = __builtin_fmaf(1.01f, g_followCameraProbeDistance * lift, eye->y);
        target->y = __builtin_fmaf(0.39999998f, lift, target->y);
    } else {
        if (!(eye->y > position.y))
            eye->y = position.y;
        if (!(target->y > position.y))
            target->y = position.y;
    }
    eye->y += CAME_GetFollowHeightBias(eye);

}
}

int32_t CAME_TestFollowSegment(const Vector3 *start, const Vector3 *end, float radius) {
    uint8_t mask[32];
    if (!navHasTatehizaState()) {
        uint8_t temporary[32];
        CopyAndClearCollisionMaskBit(temporary, MAPCTRL_GetCollisionMask(), 8);
        CopyAndClearCollisionMaskBit(mask, temporary, 9);
    } else {
        memcpy(mask, MAPCTRL_GetCollisionMask(), sizeof(mask));
    }
    return ctrlCheckColi(start, end, radius, mask);
}

int32_t CAME_ClampCameraSegment(const Vector3 *start, const Vector3 *end, Vector3 *output, const uint8_t *mask, int32_t checkCharacters, float radius) {
    CollisionQuery query;
    Vector3 direction;
    Vector3 localStart;
    Vector3 localEnd;
    float distance;
    int32_t hitKind;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(ryo));

    CHAR_WorldToLocalPoint(ryo, start, &localStart);
    CHAR_WorldToLocalPoint(ryo, end, &localEnd);
    Vector3_Difference(&direction, &localEnd, &localStart);
    if (0.0009999999f > CalculateDistanceBetweenPoints(&localEnd, &localStart)) {
        *output = *end;
        return 0;
    }
    distance = Vector3_NormalizeInPlace(&(direction));

    
    if (radius > 0.0f) {
        query.shape.extended10.type = CQ_Unknown10;
        query.mode = CQ_Unknown10;
        query.shape.extended10.type = query.mode;
        query.shape.extended10.result.fraction = 1e+37f;
        query.shape.extended10.result.flags.result = 0;
        query.shape.extended10.result.flags.hitRecordRequested = 0;
        query.shape.extended10.direction.x = direction.x * distance;
        query.shape.extended10.direction.y = direction.z * distance;
        query.shape.extended10.position.x = localStart.x;
        query.shape.extended10.position.y = localStart.z;
        query.shape.extended10.width = radius;
    } else {
        query.shape.extended9.type = CQ_Unknown9;
        query.mode = CQ_Unknown9;
        query.shape.extended9.type = query.mode;
        query.shape.extended9.result.fraction = 1e+37f;
        query.shape.extended9.result.flags.result = 0;
        query.shape.extended9.result.flags.hitRecordRequested = 0;
        query.shape.extended9.direction.x = direction.x * distance;
        query.shape.extended9.direction.y = direction.z * distance;
        query.shape.extended9.position.x = localStart.x;
        query.shape.extended9.position.y = localStart.z;
    }
    query.shape.extended9.result.flags.alternate = 0;
    COLS_QuerySweptMap(&query, mask);
    hitKind = query.shape.extended9.result.flags.result;
    if (checkCharacters)
        CAME_TraceFollowCharacters(&query, &hitKind);
    if (hitKind == 1 && !(0.0f > query.shape.extended9.result.fraction) && !(query.shape.extended9.result.fraction > 1.0f)) {
        Vector3 point;
        point.x = localStart.x + direction.x * distance * query.shape.extended9.result.fraction;
        point.y = localStart.y;
        point.z = localStart.z + direction.z * distance * query.shape.extended9.result.fraction;
        CHAR_LocalToWorldPoint(ryo, &point, output);
        return 1;
    }
    if (hitKind == 2) {
        *output = *start;
        return 1;
    }
    *output = *end;
    return 0;
}

void CAME_ClampCameraSegmentForPlayer(const Vector3 *start, const Vector3 *end, Vector3 *output, float radius) {
    uint8_t mask[32];
    if (!navHasTatehizaState()) {
        uint8_t temporary[32];
        CopyAndClearCollisionMaskBit(temporary, MAPCTRL_GetCollisionMask(), 8);
        CopyAndClearCollisionMaskBit(mask, temporary, 9);
    } else {
        memcpy(mask, MAPCTRL_GetCollisionMask(), sizeof(mask));
    }
    CAME_ClampCameraSegment(start, end, output, mask, 0, radius);
}

int32_t CAME_ClampCombatSegment(const Vector3 *start, const Vector3 *end, Vector3 *output, float radius) {
    uint8_t mask[32];
    if (!navHasTatehizaState()) {
        uint8_t temporary[32];
        CopyAndClearCollisionMaskBit(temporary, MAPCTRL_GetCollisionMask(), 8);
        CopyAndClearCollisionMaskBit(mask, temporary, 9);
    } else {
        memcpy(mask, MAPCTRL_GetCollisionMask(), sizeof(mask));
    }
    return CAME_ClampCameraSegment(start, end, output, mask, 0, radius);
}

void ryoApplyCameraSmoothingAndCollisionTrans() {
    float offsetDifference;
    float blend;
    int32_t mode;
    Vector3 desiredEye;
    Vector3 desiredTarget;
    Vector3 direction;
    float distance;
    float offset;
    int32_t axis;
    Vector3 anchor;
    float collisionRadius;
    Vector3 eye;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;
    if (!ryo)
        return;
    offsetDifference = distanceFromRyoForCamera - MaxCameraDistanceOffset;
    MaxCameraDistanceOffset = __builtin_fmaf(0.099999994f, offsetDifference, MaxCameraDistanceOffset);
    CAME_RestorePlayerOpacity();

    if ((navIsNavigationControlBlocked() && ((uint8_t)(navGetCameraControlMode())) == 2) || g_cam_frm_counter > 0)
        blend = CAME_UpdateFollowBlendRate();
    else
        blend = 0.03f;
    if (g_cam_frm_counter > 0)
        --g_cam_frm_counter;
    if (navIsNavigationControlBlocked() && ((uint8_t)(navGetCameraControlMode())) == 2) {
        float fieldOfView = ((float)(CAME_GetFieldOfView()));
        const int32_t desiredFieldOfView = CAME_GetBaseFieldOfView();
        const int16_t difference = ((int16_t)(((uint32_t)(desiredFieldOfView)) - ((uint32_t)(CAME_GetFieldOfView()))));
        fieldOfView = __builtin_fmaf(0.074999996f, ((float)(difference)), fieldOfView);
        CAME_SetFieldOfView(((int16_t)(((int32_t)(fieldOfView)))));
    }
    if (CAME_IsAutomaticHeightEnabled() && (g_playerStats.runtimeFlags & 1U)) {
        if (!(3.0f > CameraDistanceFromPlayer)) {
            CameraHeightAbovePlayer = 2.1999998f;
        } else if (!(CameraDistanceFromPlayer > 2.1999998f)) {
            CameraHeightAbovePlayer = 2.0f;
        } else {
            CameraHeightAbovePlayer = ((CameraDistanceFromPlayer + -2.5f) * 0.19999981f) / 0.8000002f + 2.0f;
        }
    } else {
        CameraHeightAbovePlayer = CameraHeightAbovePlayer_MAX;
    }
    mode = MAPCTRL_GetCameraResetAuxiliary() ? 1 : 2;

    CAME_ComputeThirdPersonPose(ryo, &desiredEye, &desiredTarget, mode);
    direction = Vector3_Subtract(desiredEye, desiredTarget);
    distance = Vector3_NormalizeInPlace(&(direction));
    offset = CAME_GetDistanceOffset();
    if (distance > CameraDistanceFromPlayer + offset)
        distance = CameraDistanceFromPlayer + CAME_GetDistanceOffset();
    for (axis = 0; axis < 3; ++axis) {
        (&desiredEye.x)[axis] = (&desiredTarget.x)[axis];
        (&desiredEye.x)[axis] = __builtin_fmaf(distance, (&direction.x)[axis], (&desiredEye.x)[axis]);
    }

    if (g_CameraRetractionLimit != 0.0f)
        CHAR_GetPosition(ryo, &anchor);
    if (0.5f > CAME_UpdateAnalogPressure(0)) {
        float minimumDistance;
        CHAR_GetPosition(ryo, &anchor);
        minimumDistance = navHasTatehizaState() ? 0.35f : 0.27999997f;
        MaintainHorizontalDistance(&desiredEye, &anchor, minimumDistance);
    }
    mtwkGetCharaBonePosition(ryo, 47, &anchor);
    collisionRadius = 0.14999999f;
    if (!CAME_IsCameraMoveActive()) {
        Vector3 previousEye;
        CAME_GetEyePosition(&previousEye);
        if (CAME_TestFollowSegment(&desiredEye, &previousEye, collisionRadius)) {
            Vector3 side;
            Vector3 candidate;
            Vector3 target;
            Vector3 movement;
     float halfDistance;

    movement = Vector3_Subtract(desiredEye, previousEye);
            halfDistance = Vector3_NormalizeInPlace(&(movement)) * 0.5f;
            movement.x *= halfDistance;
            movement.z *= halfDistance;

            
            side.x = -movement.z;
            side.z = movement.x;
            candidate = Vector3_Add(previousEye, side);
            candidate = Vector3_Add(candidate, movement);
            if (!CAME_TestFollowSegment(&desiredEye, &candidate, collisionRadius) && !CAME_TestFollowSegment(&candidate, &previousEye, collisionRadius))
                goto acceptCandidate;
            candidate = Vector3_Subtract(previousEye, side);
            candidate = Vector3_Add(candidate, movement);
            if (!CAME_TestFollowSegment(&desiredEye, &candidate, collisionRadius) && !CAME_TestFollowSegment(&candidate, &previousEye, collisionRadius))
                goto acceptCandidate;
            candidate = Vector3_Add(previousEye, side);
            {
                Vector3 alternate;
    alternate = Vector3_Add(candidate, movement);
                alternate = Vector3_Add(alternate, movement);
                if (!CAME_TestFollowSegment(&desiredEye, &candidate, collisionRadius) && !CAME_TestFollowSegment(&candidate, &alternate, collisionRadius) &&
                    !CAME_TestFollowSegment(&alternate, &previousEye, collisionRadius))
                    goto acceptCandidate;
            }
            candidate = Vector3_Subtract(previousEye, side);
            {
                Vector3 alternate;
    alternate = Vector3_Add(candidate, movement);
                alternate = Vector3_Add(alternate, movement);
                if (CAME_TestFollowSegment(&desiredEye, &candidate, collisionRadius) || CAME_TestFollowSegment(&candidate, &alternate, collisionRadius) ||
                    CAME_TestFollowSegment(&alternate, &previousEye, collisionRadius))
                    goto blendCamera;
            }
        acceptCandidate:
    target.x = candidate.x;
    target.y = desiredEye.y;
    target.z = candidate.z;
            InterpolateVector3InPlace(&desiredEye, &target, 0.34999996f);
        }
    }
blendCamera: {
    Vector3 target;
    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    CAME_UpdateCam1Region(&desiredEye);
    if (g_cameraOverrideFlipDirectionActive) {
        g_followCameraDesiredEye = desiredEye;
        g_CameraLookDirection = desiredTarget;
        CAME_SmoothFollowPoint(&desiredEye, &eye, &g_tmp_velocity_vec_0);
        CAME_SmoothFollowPoint(&desiredTarget, &target, &g_tmp_velocity_vec);
    } else {
        float x;
        float z;
        float planarDistance;
        float rate;
        Vector3 position;
        CHAR_GetPosition(ryo, &position);
        if (collisionRadius > g_followCameraTargetBlendRate)
            g_followCameraTargetBlendRate += 0.005f;
        if (g_followCameraFadeFrames) {
            g_followCameraFadeFrames = ((int32_t)(((uint32_t)(g_followCameraFadeFrames)) - 1U));
            blend = (((float)(30U - ((uint32_t)(g_followCameraFadeFrames)))) * blend) / 30.0f;
        }
        x = desiredEye.x - position.x;
        z = desiredEye.z - position.z;
        planarDistance = z * z;
        planarDistance = __builtin_fmaf(x, x, planarDistance);
        planarDistance = __builtin_sqrtf(planarDistance);
        rate = 1.0f;
        {
    float fmaValue0 = rate;
    float fmaValue1 = 0.45899996f;
    float fmaValue2 = planarDistance;
    fmaValue0 = SHEN_FMA(fmaValue1, fmaValue2, fmaValue0);
    rate = fmaValue0;
}
        rate = blend * rate;
        if (rate > 1.0f)
            rate = 1.0f;
        rate *= g_CameraBlendProgress;
        InterpolateVector3InPlace(&eye, &desiredEye, rate);
        InterpolateVector3InPlace(&target, &desiredTarget, g_followCameraTargetBlendRate);
        g_followCameraDesiredEye = desiredEye;
        g_CameraLookDirection = desiredTarget;
    }
    mtwkGetCharaBonePosition(ryo, 47, &anchor);
    if (0.5f > CAME_UpdateAnalogPressure(0))
        CHAR_GetPosition(ryo, &anchor);
    CAME_SetEyePosition(&eye);
    CAME_SetTargetPosition(&target);
    g_CameraBlendProgress += g_CameraBlendSpeed;
    if (g_CameraBlendProgress > 1.0f)
        g_CameraBlendProgress = 1.0f;
    else if (0.0f > g_CameraBlendProgress)
        g_CameraBlendProgress = 0.0f;
    g_CameraOverrideActiveFlag = 0;
}
}

void CAME_UpdateCam1Region(const Vector3 *position) {
    Vector3 local;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    CHAR_WorldToLocalPoint(ryo, position, &local);
    if (CheckIsPointIntersectWith(&local, nullptr, CAMERA_REVERSE_BLEND_REGION)) {
        if (!g_cam1_intersect_status)
            g_CameraBlendSpeed = -0.125f;
        g_cam1_intersect_status = 1;
    } else {
        if (g_cam1_intersect_status)
            g_CameraBlendSpeed = 0.125f;
        g_cam1_intersect_status = 0;
    }
}

void CAME_SetCam1RegionState(int32_t state) {
    g_cam1_intersect_status = state;
}

int32_t CAME_GetCam1RegionState() {
    return g_cam1_intersect_status;
}

void UpdateThirdPersonCamera() {
    Vector3 eye;
    Vector3 target;
    Character *ryo;
    int32_t zero;
    float one;
    float none;
    zero = 0;
    one = 1.0f;
    g_followCameraFacingBlend = one;
    none = 0.0f;
    g_CameraRetractionLimit = none;
    g_followCameraFacingMode = zero;
    g_followCameraTargetBlendRate = 0.14999999f;
    g_followCameraFadeFrames = zero;
    g_followCameraProbeDistance = one;
    CAME_GetEyePosition(&eye);
    CAME_UpdateCam1Region(&eye);
    g_CameraBlendProgress = one;
    g_CameraBlendSpeed = one;
    ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!ryo)
        return;
    g_cameraFollowControlMode = zero;
    g_cameraFollowTargetMode = zero;
    {
        float distance = 2.0f;
        CAME_GetDistanceOffset();
        distanceFromRyoForCamera = distance;
    }
    CAME_SetRollAngle(0);
    if (((float)(g_numFramesActive)) != 0.0f)
        g_followCameraTargetBlendRate = 0.0009999999f;
    CONV_RestoreCharacterSimulation();
    if (g_bIsConversationCamInactive != 1) {
        if (g_conversationCameraControlState) {
            Vector3 player;
            Vector3 conversationEye;
            Vector3 conversationTarget;
            g_conversationCameraFollowOverride = zero;
            g_conversationCameraControlState = zero;
            CHAR_GetPosition(ryo, &player);
            CAME_ComputeThirdPersonPose(ryo, &conversationEye, &conversationTarget, 2);
            CAME_SetEyePosition(&conversationEye);
            CAME_SetTargetPosition(&conversationTarget);
            ryoApplyCameraSmoothingAndCollisionTrans();
            CAME_GetEyePosition(&conversationEye);
            CAME_GetTargetPosition(&conversationTarget);
            InterpolateVector3InPlace(&conversationEye, &player, 0.19999999f);
            CAME_SetEyePosition(&conversationEye);
            CAME_GetTargetPosition(&player);
            InterpolateVector3InPlace(&conversationTarget, &player, 0.19999999f);
            CAME_SetTargetPosition(&conversationTarget);
        }
        g_bIsConversationCamInactive = 1;
    } else {
        CAME_ComputeThirdPersonPose(ryo, &eye, &target, 2);
        CAME_SetEyePosition(&eye);
        CAME_SetTargetPosition(&target);
        ryoApplyCameraSmoothingAndCollisionTrans();
        CAME_GetEyePosition(&eye);
        CAME_GetTargetPosition(&target);
        CAME_SetEyePosition(&eye);
        CAME_SetTargetPosition(&target);
        g_tmp_velocity_vec_0.x = none;
        g_tmp_velocity_vec_0.y = none;
        g_tmp_velocity_vec_0.z = none;
        g_tmp_velocity_vec.x = none;
        g_tmp_velocity_vec.y = none;
        g_tmp_velocity_vec.z = none;
    }
}

void CAME_SetZoomState(int32_t state) {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;
    if (!ryo || !IMGM_GetSelectedModel(ryo) || !GetTransformForFACE_ForSpecificChara(ryo, 5))
        return;
    g_NeedsCameraUpdate = state;
    if (g_Fov_CameraMode != 1) {
        if (state) {
            g_faceCameraSavedFieldOfView = CAME_GetTaskData()->horizontalFieldOfView;
            CAME_SetFieldOfView(0xe38);
        } else {
            CAME_SetFieldOfView(g_faceCameraSavedFieldOfView);
        }
    }
}

float CAME_GetTemporaryAngleDegrees(bool secondary) {
    return ((float)(secondary ? g_cameraFocusMode : g_cameraAuthorMode)) / 182.04443f;
}

void CAME_UpdateFaceDemoCamera() {
    MapControlData *control;
    Vector3 anchor;
    if (g_Fov_CameraMode != 1)
        CAME_SetFieldOfView(0xe38);
    CAME_SetRollAngle(0);
    Matrix4x4_Push(nullptr);
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    LoadMatrix(GetTransformForFACE_ForSpecificChara(control->ryo, 5));

    GetTranslation(&anchor);
    Matrix4x4_Pop(1);
    switch (g_Fov_CameraMode) {
    case 1:
    case 6:
    case 8:
        anchor.y += 0.12f;
        break;
    case 2:
        anchor.y += 0.13f;
        break;
    case 3:
        anchor.y += 0.049999997f;
        break;
    case 4:
    case 7:
        anchor.y += 0.11f;
        break;
    case 5:
        anchor.y += 0.099999994f;
        break;
    default:
        break;
    }
    CAME_SetTargetPosition(&anchor);
    if (g_NeedsCameraUpdate == 1) {
        Vector3 inner;
        uint32_t yaw;
        float outerDistance;
        float innerDistance;
        float sine;
        float cosine;
        g_faceCameraOuterEye = anchor;
        inner = anchor;
        control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        yaw = 0U - ((uint32_t)(CHAR_GetLocalYaw(control->ryo)));
        outerDistance = u32AsFloat((uint32_t)(g_Fov_CameraMode == 1 ? 0x3f333333U : 0x3f666666U));
        innerDistance = u32AsFloat((uint32_t)(g_Fov_CameraMode == 1 ? 0x3f199999U : 0x3f4cccccU));
        sine = CalculateFixedSine(yaw);
        g_faceCameraOuterEye.x = __builtin_fmaf(outerDistance, sine, g_faceCameraOuterEye.x);
        cosine = CalculateFixedCosine(yaw);
        g_faceCameraOuterEye.z += -(cosine * outerDistance);
        sine = CalculateFixedSine(yaw);
        inner.x = __builtin_fmaf(innerDistance, sine, inner.x);
        cosine = CalculateFixedCosine(yaw);
        inner.z += -(cosine * innerDistance);
        g_faceCameraTransitionStep.x = (g_faceCameraOuterEye.x - inner.x) / 20.0f;
        g_faceCameraTransitionStep.y = inner.y;
        g_faceCameraTransitionStep.z = (g_faceCameraOuterEye.z - inner.z) / 20.0f;
        CAME_SetEyePosition(&inner);
        CAME_SetTargetPosition(&anchor);
        g_faceCameraTransitionFrame = 0;
        g_cameraOverrideMode = 0;
        g_NeedsCameraUpdate = ((int32_t)(((uint32_t)(g_NeedsCameraUpdate)) + 1U));
    } else if (g_NeedsCameraUpdate == 2) {
        CAME_SetEyePosition(&g_faceCameraPreviousEye);
        if (g_faceCameraTransitionFrame < 20) {
            Vector3 eye;
    eye = CAME_GetTaskData()->eye;
            eye.x += g_faceCameraTransitionStep.x;
            eye.z += g_faceCameraTransitionStep.z;
            CAME_SetEyePosition(&eye);
            g_faceCameraTransitionFrame = ((int32_t)(((uint32_t)(g_faceCameraTransitionFrame)) + 1U));
        } else {
            g_faceCameraTransitionFrame = 0;
            CAME_SetEyePosition(&g_faceCameraOuterEye);
            g_NeedsCameraUpdate = ((int32_t)(((uint32_t)(g_NeedsCameraUpdate)) + 1U));
        }
    } else if (g_NeedsCameraUpdate == 3) {
        CAME_SetEyePosition(&g_faceCameraPreviousEye);
        CAME_UpdateFaceDemoControls();
    }
    g_faceCameraPreviousEye = CAME_GetTaskData()->eye;
}

int32_t CAME_GetControlYaw() {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (!control->ryo) {
        g_cameraControlYaw = 0;
        return 0;
    }
    return g_cameraControlYaw;
}

void CAME_GetInputLookAngles(int32_t *yaw, int32_t *pitch) {
    int32_t firstStep;
    int32_t secondStep;
    float value;
    const float pressure = CAME_UpdateAnalogPressure(0);
    const uint32_t magnitude = g_playerCameraAngles_1 < 0 ? 0U - ((uint32_t)(g_playerCameraAngles_1)) : g_playerCameraAngles_1;
    const float verticalWeight = ((float)(((int32_t)(magnitude)))) / 32768.0f;
    const int32_t signedY = ((int32_t)(((uint32_t)(g_playerCameraAngles_1)) * ((uint32_t)(g_cameraVerticalInputSign))));
    const int32_t limit = ((int32_t)(((uint32_t)(signedY < 0 ? -0x1c71 : 0x31c7)) + ((uint32_t)(g_cam_input_pitch))));
    firstStep = ((int32_t)(((float)(g_playerCameraAngles_0)) * pressure));
    *yaw = ((int32_t)(0U - (((uint32_t)(firstStep)) << 14)));
    secondStep = ((int32_t)(((float)(g_playerCameraAngles_0)) * (1.0f - pressure)));
    *yaw -= secondStep * 0x3555;
    value = ((float)(g_cam_input_pitch));
    {
const float adjustment = ((float)(((int32_t)(0U - ((uint32_t)(limit)))))) * ((float)(g_cameraVerticalInputSign));
    value = __builtin_fmaf(verticalWeight, adjustment, value);
    *pitch = ((int32_t)(value));

}
}

float HandleColi(int32_t angle, float radius) {
    Vector3 endpoint;
    Vector3 position;
    CameraCollisionProbe probe;
    Vector3 start;
    Vector3 end;
    Vector3 direction;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;
    if (!ryo)
        return 0.0f;
    CHAR_GetPosition(ryo, &position);
    endpoint.y = position.y;
    endpoint.x = position.x + SinFixed(angle);
    endpoint.z = position.z + CosFixed(angle);
    if (!CAME_IsCollisionEnabled())
        return 0.0f;
    CHAR_WorldToLocalPoint(ryo, &position, &start);
    CHAR_WorldToLocalPoint(ryo, &endpoint, &end);
    direction.x = end.x - start.x;
    direction.y = 0.0f;
    direction.z = end.z - start.z;
    if (Vector3_NormalizeInPlace(&endpoint) != 0.0f) {
        probe.start = &start;
        probe.direction = &direction;
        probe.hitRecord = nullptr;
        probe.radius = radius;
        probe.flags = 1;
        return RaycastIntoScene(&probe);
    }
    return 0.0f;
}

float RaycastIntoScene(const CameraCollisionProbe *probe) {
    uint32_t flags;
    float radius;
    int32_t hitKind;
    float fraction;
    CollisionQuery query;
    float distance;
    const Vector3 *const start = probe->start;
    const Vector3 *const direction = probe->direction;
    uint32_t *const hitRecord = probe->hitRecord;
    flags = probe->flags;
    radius = probe->radius;
    hitKind = 0;
    fraction = 1.0f;
    g_sceneRaycastSource = 0;

    query.mode = radius > 0.0f ? CQ_Unknown10 : CQ_Unknown9;
    query.shape.extended9.type = query.mode;
    query.shape.extended9.result.fraction = 1e+37f;
    query.shape.extended9.result.flags.result = 0;
    query.shape.extended9.result.flags.hitRecordRequested = hitRecord ? 1 : 0;
    {
    struct Vector2 initialValue48 = {0};
    initialValue48.x = direction->x * 10.0f;
    initialValue48.y = direction->z * 10.0f;
    query.shape.extended9.direction = initialValue48;
}
    if (query.mode == CQ_Unknown10) {
        {
    struct Vector2 initialValue49 = {0};
    initialValue49.x = start->x;
    initialValue49.y = start->z;
    query.shape.extended10.position = initialValue49;
}
        query.shape.extended10.width = radius;
    } else {
        {
    struct Vector2 initialValue50 = {0};
    initialValue50.x = start->x;
    initialValue50.y = start->z;
    query.shape.extended9.position = initialValue50;
}
    }
    query.shape.extended9.result.flags.alternate = 0;
    if (flags & 1U)
        COLS_TraceSweptMap(&query, &hitKind, &fraction);
    if ((flags & 2U) && fraction > 0.0f) {
        COLS_TraceSweptCharacters(&query, &hitKind, &fraction);
        if (fraction > 0.0f)
            COLS_TraceSweptAuxiliary(&query, &hitKind, &fraction);
    }

    if (hitRecord && hitKind != 1) {
        distance = hitKind == 2 ? 0.0f : 10.0f;
    } else {
        if (hitRecord)
            *hitRecord = ((uint32_t)(query.shape.extended9.result.hitRecord));
        if (hitKind == 1 && !(fraction < 0.0f)) {
            const float hitDistance = fraction * 10.0f;
            distance = 10.0f > hitDistance ? hitDistance : 10.0f;
        } else {
            distance = hitKind == 2 ? 0.0f : 10.0f;
        }
    }
    g_sceneRaycastHitKind = hitKind;
    return distance;
}

float CAME_TraceFollowCollision(const CameraCollisionProbe *probe) {
    uint32_t flags;
    float radius;
    int32_t hitKind;
    CollisionQuery query;
    float fraction;
    float result;
    const Vector3 *const start = probe->start;
    const Vector3 *const direction = probe->direction;
    uint32_t *const hitRecord = probe->hitRecord;
    flags = probe->flags;
    radius = probe->radius;
    hitKind = 0;
    if (radius > 0.0f) {
        query.shape.extended10.type = CQ_Unknown10;
        query.mode = CQ_Unknown10;
        query.shape.extended10.type = query.mode;
        query.shape.extended10.result.fraction = 1e+37f;
        query.shape.extended10.result.flags.result = 0;
        query.shape.extended10.result.flags.hitRecordRequested = hitRecord ? 1 : 0;
        query.shape.extended10.direction.x = direction->x * 5.0f;
        query.shape.extended10.direction.y = direction->z * 5.0f;
        query.shape.extended10.position.x = start->x;
        query.shape.extended10.position.y = start->z;
        query.shape.extended10.width = radius;
        query.shape.extended10.result.flags.alternate = 0;
    }
    if (flags & 1U)
        CAME_TraceFollowMap(&query, &hitKind);
    fraction = query.shape.extended10.result.fraction;
    if (hitRecord && hitKind == 1)
        *hitRecord = ((uint32_t)(query.shape.extended10.result.hitRecord));
    if (hitKind == 1 && !(0.0f > fraction)) {
        const float distance = fraction * 5.0f;
        result = 5.0f > distance ? distance : 5.0f;
    } else
        result = hitKind == 2 ? 0.0f : 5.0f;
    return result;
}

void SmoothCameraMovement(int32_t incremental, int32_t unused) {
    float averaged[32];
    int32_t pitch = 0;
    int32_t yaw = 0;
    int32_t first;
    int32_t last;
    int32_t index;
    uint32_t entry;
    int32_t pass;
    float floorBias;
    float floorScale;
    float radiusScale;
    float previousWeight;
    float averageWeight;
    const float pressure = CAME_UpdateAnalogPressure(0);
    camCtrlBlendCameraAngles(g_playerCameraAngles_0, g_playerCameraAngles_1, pressure, 1.0f, &yaw, &pitch);
    yaw = ((int32_t)(((uint32_t)(yaw)) + ((uint32_t)(g_cam_input_base_yaw))));
    yaw /= 0x7d2;
    if (!incremental) {
        first = 0;
        last = 31;
    } else {
        first = yaw - 2;
        last = yaw + 2;
        if (g_playerCameraState.previousYawDelta > 0)
            first -= 2;
        else
            last += 2;
    }
    for (index = first; index <= last; ++index) {
        const float radius = __builtin_fmaf(0.9f, HandleColi(((int32_t)(((uint32_t)(index)) * 0x7d2U)), 0.29999998f), -0.30999997f);
        const float weight = __builtin_fmaf(0.099999994f, ((float)(yaw - index < 0 ? index - yaw : yaw - index)), 0.29999998f);
        if (!incremental) {
            smoothed_cam_rots[((uint32_t)(index)) & 31U] = radius;
        } else {
            float *const slot = &(smoothed_cam_rots[((uint32_t)(index)) & 31U]);
            const float inverse = 1.0f - weight;
            float value = radius * weight;
            value = __builtin_fmaf((*slot), inverse, value);
            (*slot) = value;
        }
    }
    floorBias = 0.45f;
    floorScale = 0.14999999f;
    for (index = first; index <= last; ++index) {
        const int32_t step = ((int32_t)(((uint32_t)(index)) * 0x7d2U));
        float *const slot = &(smoothed_cam_rots[((uint32_t)(index)) & 31U]);
        (*slot) = (*slot)
                < ((CosFixed(g_cam_input_base_yaw - step) * floorScale >= 0.0f ? CosFixed(g_cam_input_base_yaw - step) * floorScale : 0.0f) + floorBias)
                || (*slot) > 3.02f
            ? ((*slot) < ((CosFixed(g_cam_input_base_yaw - step) * floorScale >= 0.0f ? CosFixed(g_cam_input_base_yaw - step) * floorScale : 0.0f) + floorBias)
                    ? ((CosFixed(g_cam_input_base_yaw - step) * floorScale >= 0.0f ? CosFixed(g_cam_input_base_yaw - step) * floorScale : 0.0f) + floorBias)
                    : 3.02f)
            : (*slot);
    }
    radiusScale = 0.95f;
    for (entry = 0; entry < 32; ++entry) {
        filtered_cam_rots[entry] = smoothed_cam_rots[entry & 31U] * radiusScale
                    < ((CosFixed(((int32_t)(((uint32_t)(g_cam_input_base_yaw)) - entry * 0x7d2U))) * floorScale >= 0.0f
                        ? CosFixed(((int32_t)(((uint32_t)(g_cam_input_base_yaw)) - entry * 0x7d2U))) * floorScale
                        : 0.0f) + floorBias)
                || smoothed_cam_rots[entry & 31U] * radiusScale > 3.02f
            ? (smoothed_cam_rots[entry & 31U] * radiusScale
                          < ((CosFixed(((int32_t)(((uint32_t)(g_cam_input_base_yaw)) - entry * 0x7d2U))) * floorScale >= 0.0f
                        ? CosFixed(((int32_t)(((uint32_t)(g_cam_input_base_yaw)) - entry * 0x7d2U))) * floorScale
                        : 0.0f) + floorBias)
                    ? ((CosFixed(((int32_t)(((uint32_t)(g_cam_input_base_yaw)) - entry * 0x7d2U))) * floorScale >= 0.0f
                        ? CosFixed(((int32_t)(((uint32_t)(g_cam_input_base_yaw)) - entry * 0x7d2U))) * floorScale
                        : 0.0f) + floorBias)
                    : 3.02f)
            : smoothed_cam_rots[entry & 31U] * radiusScale;
    }
    previousWeight = 0.79999995f;
    averageWeight = 0.19999999f;
    for (pass = 0; pass < 5; ++pass) {
        for (entry = 0; entry < 32; ++entry)
            averaged[entry] = filtered_cam_rots[entry];
        for (entry = 0; entry < 32; ++entry) {
            float sum = filtered_cam_rots[(entry - 2U) & 31U] + filtered_cam_rots[(entry - 1U) & 31U];
            sum += filtered_cam_rots[(entry + 1U) & 31U];
            sum += filtered_cam_rots[(entry + 2U) & 31U];
            sum += filtered_cam_rots[entry & 31U];
            averaged[entry] = sum / 5.0f;
        }
        for (entry = 0; entry < 32; ++entry) {
            if (filtered_cam_rots[entry] > averaged[entry]) {
                filtered_cam_rots[entry] = averaged[entry];
            } else {
                float value = filtered_cam_rots[entry] * previousWeight;
                value = __builtin_fmaf(averageWeight, averaged[entry], value);
                filtered_cam_rots[entry] = value;
            }
        }
    }
}

void ctrlSeedLookAtFromHeadAngles() {
    const MotionInformationPrefix *const motion = MOTN_getMOTM(g_playerCameraState.owner);
    if (motion) {
        g_ctrlLookAtYaw = -motion->headLookAngleBase;
        g_ctrlLookAtPitch = -motion->lookAtMode;
    }
    g_ctrl_set_lookat = 1;
}

int32_t ctrlUpdateCameraLookAtVectors() {
    float headLift;
    float speedWeight;
    float pitchLift;
    int32_t pitchBias;
    uint32_t yawProduct;
    int32_t yawInput;
    int32_t yawBase;
    int32_t pitchInput;
    int32_t yawDifference;
    int32_t pitchDifference;
    int32_t yawMagnitude;
    int32_t pitchMagnitude;
    Vector3 point;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    g_playerCameraState.owner = control->ryo;
    if (!g_ctrl_set_lookat)
        ctrlSeedLookAtFromHeadAngles();
    if (!g_ctrlLookAtEnabled || CAME_IsLookAroundPoseBlocked() || !g_playerCameraState.owner || !CAME_CanUseLookAround())
        return 0;
    charaGetWorldYaw(g_playerCameraState.owner);
    mtwkGetCharaBonePosition(g_playerCameraState.owner, 0x2f, &g_lookAroundHeadAnchor);
    headLift = 0.12f;
    if (!(g_animatedCameraFlags & 0x04000000U))
        g_lookAroundHeadAnchor.y += headLift;
    speedWeight = Vector3_CalcMagnitude(&(g_playerCameraState.motionDelta)) / 0.22999999f;
    if (speedWeight > 1.0f)
        speedWeight = 1.0f;
    else if (speedWeight < 0.0f)
        speedWeight = 0.0f;
    pitchLift = (speedWeight * 122880.0f) / 45.0f;
    pitchBias = -((uint16_t)(((int32_t)(pitchLift))));
    yawProduct = ((uint32_t)(g_playerCameraAngles_0)) * 0x271cU;
    yawInput = ((int16_t)(yawProduct >> 16));

    if (!g_turnYawOffsetActive) {
        yawInput = -yawInput;
        yawBase = ((int16_t)(CAME_GetPlayerFacingYaw()));
    } else {
        const uint32_t weightedYaw = (1U - ((uint32_t)(g_turnYawOffsetActive))) * ((uint32_t)(yawInput));
        const uint32_t accumulatedYaw = ((uint32_t)(g_turnYawOffsetActive)) * ((uint32_t)(g_turnYawOffsetFromAccum));
        yawInput = ((int32_t)(0U - weightedYaw - accumulatedYaw));
        yawBase = ((int16_t)(charaGetWorldYaw(g_playerCameraState.owner)));
        g_turnYawOffsetFromAccum = 0;
    }
    pitchInput = ((int32_t)(((uint32_t)(g_playerCameraAngles_1)) << 13));
    pitchInput = ((int32_t)(0U - ((uint32_t)(pitchInput >> 15)) * ((uint32_t)(g_cameraVerticalInputSign))));
    yawDifference = ((int16_t)(((uint32_t)(g_ctrlLookAtYaw)) - ((uint32_t)(yawInput))));
    pitchDifference = ((int16_t)(((uint32_t)(g_ctrlLookAtPitch)) - ((uint32_t)(pitchInput))));
    yawMagnitude = yawDifference < 0 ? -yawDifference : yawDifference;
    pitchMagnitude = pitchDifference < 0 ? -pitchDifference : pitchDifference;
    g_animatedCameraFlags = (g_animatedCameraFlags & ~0x08000000U) | (yawMagnitude < 0x16c && pitchMagnitude < 0x16c ? 0x08000000U : 0U);
    g_ctrlLookAtYaw = yawInput;
    g_ctrlLookAtPitch = ApplyAnalogStickRotationSmoothing(g_ctrlLookAtPitch, pitchInput, 10);
    g_ctrlLookAtAppliedYaw = ((int16_t)(((uint32_t)(yawInput)) + ((uint32_t)(yawBase))));
    g_ctrlLookAtAppliedPitch = ((int16_t)(((uint32_t)(g_ctrlLookAtPitch)) + ((uint32_t)(pitchBias))));
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);

    mtwkGetCharaBonePosition(g_playerCameraState.owner, 0x2f, &point);
    njTranslate(nullptr, point.x, point.y, point.z);
    njRotateY(nullptr, g_ctrlLookAtAppliedYaw);
    njRotateX(nullptr, g_ctrlLookAtAppliedPitch + 0x1f4a0);
    {
    struct Vector3 initialValue53 = {0};
    initialValue53.x = 0.0f;
    initialValue53.y = 0.0f;
    initialValue53.z = -1.0f;
    point = initialValue53;
}
    njCalcPoint(nullptr, &point, &point);
    if (CAME_GetAuthorGameState() == 17) {
        g_ctrlLookAtPoint = point;
    } else {
        njRotateX(nullptr, 0x5b0);
        {
    struct Vector3 initialValue54 = {0};
    initialValue54.x = 0.0f;
    initialValue54.y = 0.0f;
    initialValue54.z = -1.0f;
    point = initialValue54;
}
        njCalcPoint(nullptr, &point, &point);
        g_ctrlLookAtPoint = point;
        g_ctrlLookAtPoint.y += headLift;
    }
    Matrix4x4_Pop(1);
    SetLookPointDetails(g_playerCameraState.owner, kCameraHeadLookRequest, &g_ctrlLookAtPoint, 0);
    g_turnYawOffsetActive = ((int32_t)(((uint32_t)(g_turnYawOffsetActive)) - 1U));
    if (g_turnYawOffsetActive < 0)
        g_turnYawOffsetActive = 0;
    return 1;
}

int32_t CAME_GetDampingMode() {
    int32_t pressing;
    struct {
        uint8_t low[3];
        uint8_t b7 : 1;
        uint8_t holding : 1;
        uint8_t b5 : 1;
        uint8_t moving : 1;
        uint8_t b3 : 1;
        uint8_t reset : 1;
        uint8_t b1 : 1;
        uint8_t b0 : 1;
    } *flags;
    const int32_t author = CAME_GetAuthorGameState();
    if (g_lookAroundAuthorActive) {
        CAME_SelectPlayerControlRequest(0);
        return 0;
    }
    if (!CAME_CanUseLookAround()) {
        CAME_ResetLookAroundState();
        if (author != 17 && author != 9)
            CAME_SelectPlayerControlRequest(0);
        return 0;
    }
    if (0.049999998f > CAME_UpdateAnalogPressure(0))
        CAME_SelectPlayerControlRequest(0);
    if (g_look_around_angle_x || g_look_around_angle_y || CAME_UpdateAnalogPressure(2) > 0.049999998f)
        pressing = 1;
    else
        pressing = 0;
    flags = (void *)&g_animatedCameraFlags;
    if (pressing) {
        flags->holding = 0;
    } else {
        if (!flags->moving)
            return 1;
        if (!flags->holding) {
            g_curr_look_around_frms = 0;
            flags->holding = 1;
        } else if (0.001f > g_curr_look_around_factor) {
            g_curr_look_around_frms = ((int16_t)(((uint16_t)(g_curr_look_around_frms)) + 1U));
        }
    }
    if (flags->moving && flags->holding) {
        if (flags->reset && 0.001f > g_curr_look_around_factor && g_curr_look_around_frms > 20) {
            CAME_ResetLookAroundState();
            return 1;
        }
        if (0.001f > g_curr_look_around_factor && g_curr_look_around_frms > 50) {
            CAME_SelectPlayerControlRequest(0);
            if (author == 17)
                FallbackCameraUpdate();
            CAME_ResetLookAroundState();
            return 1;
        }
    }
    return 2;
}

uint8_t GetLookingAroundFactor() {
    InputSlot *const input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    if (input) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (control->ryo) {
            const int32_t pressure = ((int32_t)(input->triggers[0])) - 10;
            return pressure < 0 ? 0 : ((uint8_t)(pressure));
        }
    }
    return 0;
}

float ShcReadFr4(void);
float CAME_UpdateAnalogPressure(int32_t mode) {
    float value;
    float zero = 0.0f;
    int32_t none = 0;
    switch (mode) {
    case 0:
        if (useAnalogInput)
            value = ((float)(rawAnalogInputValue)) / 245.0f;
        else
            value = zero;
        break;
    case 1: {
        int32_t difference;
        int32_t magnitude;
        float ratio;
        int32_t rate;
        int32_t pressure = GetLookingAroundFactor();
        if (!useAnalogInput)
            pressure = none;
        difference = pressure - rawAnalogInputValue;
        rate = 16;
        magnitude = difference < 0 ? -difference : difference;
        if (magnitude < rate && difference)
            difference = difference == 0 ? 0 : (difference > 0 ? 1 : -1);
        else
            difference = difference / rate;
        rawAnalogInputValue += difference;
        pressure = rawAnalogInputValue;
        rawAnalogInputValue = ((uint8_t)((pressure >= 0 && pressure <= 245) ? pressure : (pressure < 0 ? 0 : 245)));
        ratio = ((float)(rawAnalogInputValue)) / 245.0f;
        value = ratio;
        break;
    }
    case 2: {
        int32_t pressure = GetLookingAroundFactor();
        if (!useAnalogInput)
            pressure = none;
        if (pressure >= 1)
            value = 1.0f;
        else
            value = zero;
        break;
    }
    case 4:
        rawAnalogInputValue = none;
        value = zero;
        break;
    default:
        break;
    }
    return value;
}

void CAME_InitializeLookAround() {
    CAME_ResetLookAroundState();
    g_lookAroundCameraDistance = 3.02f;
    g_camera_rot_step_lock = 5;
    useAnalogInput = 1;
    g_lookAroundAuthorEnabled = 1;
    CAME_UpdateAnalogPressure(4);
    g_curr_look_around_frms = 999;
    g_look_around_angle_x = 0;
    g_look_around_angle_y = 0;
    g_playerCameraAngles_0 = 0;
    g_playerCameraAngles_1 = 0;
    g_ctrlLookAtEnabled = 1;
    g_ctrl_set_lookat = 0;
    g_lookAroundCameraBias = 0.0f;
}

void UpdateLookAroundAnalogInput() {
    int32_t x;
    int32_t y;
    int32_t deltaX;
    int32_t deltaY;
    int32_t stepX;
    int32_t stepY;
    PadCaptureEntry *const pad = VFMA_GetActiveTaskData() ? CAME_GetCombatPad() : MAPCTRL_GetPadCaptureEntry();
    if (!pad)
        return;
    {
InputSlot *const input = PADC_GetInput(pad);
    if (!input)
        return;

    if (navIsNavigationControlBlocked()) {
        x = navGetCameraStickX();
        y = navGetCameraStickY();
    } else {
        x = ((int8_t)(input->leftStickX - 128));
        y = ((int8_t)(input->leftStickY - 128));
    }
    x = ((int8_t)(x)) * 0x123;
    y = ((int8_t)(y)) * 0x123;
    g_look_around_angle_x = x < -0x8000 ? -0x8000 : (x > 0x7fff ? 0x7fff : x);
    g_look_around_angle_y = y < -0x8000 ? -0x8000 : (y > 0x7fff ? 0x7fff : y);
    deltaX = g_look_around_angle_x - g_playerCameraAngles_0;
    deltaY = g_look_around_angle_y - g_playerCameraAngles_1;
    stepX = deltaX < 0 ? -((15 - deltaX) / 16) : (deltaX + 15) / 16;
    stepY = deltaY < 0 ? -((15 - deltaY) / 16) : (deltaY + 15) / 16;
    if (stepX < -0xa00)
        stepX = -0xa00;
    else if (stepX > 0xa00)
        stepX = 0xa00;
    if (stepY < -0xa00)
        stepY = -0xa00;
    else if (stepY > 0xa00)
        stepY = 0xa00;
    g_playerCameraAngles_0 += stepX;
    g_playerCameraAngles_1 += stepY;
    CAME_UpdateAnalogPressure(1);

}
}

int32_t isCameraInterpolationActive = 0;
int32_t cameraInterpStepsRemaining = 0;
Vector3 cameraDirectionUnitVector = SHEN_ZERO;
Vector3 cameraStartPosition = SHEN_ZERO;
int32_t initialHorizontalFov = 0;
float halfViewHeightWorld = 0.0f;
float totalViewHeightWorld = 0.0f;
float viewHeightIncrementPerStep = 0.0f;
float horizontalCamDistance = 0.0f;
int32_t initialPerspectiveFov = 0;
float initialCameraDistance = 0.0f;

int32_t CAME_GetFieldOfView() {
    return CAME_GetTaskData()->horizontalFieldOfView;
}

int32_t CAME_GetBaseFieldOfView() {
    return CAME_GetTaskData()->baseFieldOfView;
}

void CAME_SetBaseFieldOfView(int32_t angle) {
    CAME_GetTaskData()->baseFieldOfView = angle;
}

int32_t CAME_GetRollAngle() {
    return CAME_GetTaskData()->rollAngle;
}

CharacterNodePrefix *CAME_GetEyeNode() {
    return &CAME_GetTaskData()->eyeNode;
}

void camCtrlStartPerspective(int32_t fieldOfView, int32_t frames) {
    Vector3 eye;
    int32_t halfFieldOfView;
    float x;
    float z;
    initialHorizontalFov = fieldOfView;
    isCameraInterpolationActive = 1;
    cameraInterpStepsRemaining = frames / 2;

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&cameraStartPosition);
    halfFieldOfView = CAME_GetFieldOfView() / 2;
    x = eye.x - cameraStartPosition.x;
    z = eye.z - cameraStartPosition.z;
    horizontalCamDistance = CalculatePlanarMagnitude(x, z);
    cameraDirectionUnitVector.y = (eye.y - cameraStartPosition.y) / horizontalCamDistance;
    cameraDirectionUnitVector.x = x / horizontalCamDistance;
    cameraDirectionUnitVector.z = z / horizontalCamDistance;
    halfViewHeightWorld = horizontalCamDistance * CalculateFixedTangent(halfFieldOfView);
    totalViewHeightWorld = halfViewHeightWorld * 2.0f;
    viewHeightIncrementPerStep = (horizontalCamDistance * (CalculateFixedTangent(halfFieldOfView) + CalculateFixedTangent(initialHorizontalFov / 2)) - totalViewHeightWorld) / ((float)(cameraInterpStepsRemaining));
}

void UpdateAuthorPerspectiveTransition() {
    float distance;
    int32_t fieldOfView;
    float movement;
    Vector3 eye;
    if (cameraInterpStepsRemaining > 0) {
        totalViewHeightWorld += viewHeightIncrementPerStep;
        distance = (totalViewHeightWorld * horizontalCamDistance) / (totalViewHeightWorld - halfViewHeightWorld);
        fieldOfView = ((int32_t)(atan2_fixed16(totalViewHeightWorld, distance))) * 2;
        movement = distance - horizontalCamDistance;
        eye.x = __builtin_fmaf(movement, cameraDirectionUnitVector.x, cameraStartPosition.x);
        eye.y = __builtin_fmaf(movement, cameraDirectionUnitVector.y, cameraStartPosition.y);
        eye.z = __builtin_fmaf(movement, cameraDirectionUnitVector.z, cameraStartPosition.z);
        CAME_SetEyePosition(&eye);
        if (--cameraInterpStepsRemaining)
            CAME_SetFieldOfView(fieldOfView);
        else
            CAME_SetFieldOfView(initialHorizontalFov);
    } else
        isCameraInterpolationActive = 0;
}

void CAME_UpdateMovingPerspectiveTransition() {
    Vector3 position;
    Vector3 target;
    Vector3 eye;
    Vector3 direction;
    int32_t fieldOfView;
    float distance;
    float movement;
    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    direction.x = eye.x - target.x;
    direction.y = eye.y - target.y;
    direction.z = eye.z - target.z;
    Vector3_NormalizeInPlace(&direction);
    if (cameraInterpStepsRemaining > 0) {
        totalViewHeightWorld += viewHeightIncrementPerStep;
        distance = (totalViewHeightWorld * horizontalCamDistance) / (totalViewHeightWorld - halfViewHeightWorld);
        fieldOfView = ((int32_t)(atan2_fixed16(totalViewHeightWorld, distance))) * 2;
        movement = distance - horizontalCamDistance;
        position.x = __builtin_fmaf(movement, direction.x, target.x);
        position.y = __builtin_fmaf(movement, direction.y, target.y);
        position.z = __builtin_fmaf(movement, direction.z, target.z);
        CAME_SetEyePosition(&position);
        if (--cameraInterpStepsRemaining)
            CAME_SetFieldOfView(fieldOfView);
        else
            CAME_SetFieldOfView(initialHorizontalFov);
    } else
        isCameraInterpolationActive = 0;
}

void CAME_StartMovingPerspective(int32_t fieldOfView, int32_t frames) {
    int32_t halfFieldOfView;
    Vector3 eye;
    Vector3 difference;
    initialHorizontalFov = fieldOfView;
    isPerspectiveTransitionActive = 1;
    cameraInterpStepsRemaining = frames / 2;

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&cameraStartPosition);
    halfFieldOfView = CAME_GetFieldOfView() / 2;
    difference.x = eye.x - cameraStartPosition.x;
    difference.y = eye.y - cameraStartPosition.y;
    difference.z = eye.z - cameraStartPosition.z;
    horizontalCamDistance = Vector3_CalcMagnitude(&difference);
    halfViewHeightWorld = horizontalCamDistance * CalculateFixedTangent(halfFieldOfView);
    totalViewHeightWorld = halfViewHeightWorld * 2.0f;
    viewHeightIncrementPerStep = (horizontalCamDistance * (CalculateFixedTangent(halfFieldOfView) + CalculateFixedTangent(initialHorizontalFov / 2)) - totalViewHeightWorld) / ((float)(cameraInterpStepsRemaining));
}

void HandleCameraZoomStates();
void UpdateEffectLightsForCamera();
void DYNM_UpdateCameraState();
void COLS_UpdateMapFrustum();

void CAME_SetFieldOfView(int32_t angle) {
    if (g_cameraStateWriteDisabled)
        return;
    CAME_GetTaskData()->horizontalFieldOfView = angle;
    CAME_GetTaskData()->verticalFieldOfView =
        ((int32_t)(((float)(((int32_t)(ArcTanFixed(tanf(((float)(angle)) * 360.0f / 65536.0f / 2.0f / 180.0f * 3.1415f) * 0.75f))))) / 10430.378f * 360.0f /
                   3.1415f * 8192.0f / 45.0f)) & 0xffff;
    CAME_GetTaskData()->verticalCullTangent = njTan(CAME_GetTaskData()->verticalFieldOfView / 2);
    CAME_GetTaskData()->horizontalCullTangent = njTan(CAME_GetTaskData()->horizontalFieldOfView / 2);
}

Task *CAME_Init(int16_t queue) {
    int32_t zero;
    CAME_SetShakeOffset(nullptr);
    zero = 0;
    g_tmp_cam_rot_z_adj = zero;
    CAME_InitializeTerrainAdjustment(zero);
    {
Task *const task = HLib_EnqueueTaskWithParameter(CAME_Callback, queue, 7, sizeof(CameTaskDataPrefix));
    CameTaskDataPrefix *const work = ((CameTaskDataPrefix *)(HLib_GetTaskDataForTask(task)));
    work->targetBlendFactors.z = 1.0f;
    work->targetBlendFactors.y = 1.0f;
    work->targetBlendFactors.x = 1.0f;
    work->eyeBlendFactors.z = 1.0f;
    work->eyeBlendFactors.y = 1.0f;
    work->eyeBlendFactors.x = 1.0f;
    work->flags = 0xb;
    work->pendingState = zero;
    work->previousAuthorState = zero;
    work->authorState = zero;
    work->eyeNode.transformLink = (CharacterNodePrefix *)zero;
    work->eyeNode.localPosition.z = 0.0f;
    work->eyeNode.localPosition.y = 0.0f;
    work->eyeNode.localPosition.x = 0.0f;
    work->eyeNode.localRotation.z = zero;
    work->eyeNode.localRotation.y = zero;
    work->eyeNode.localRotation.x = zero;
    work->eyeNode.layer = zero;
    work->eyeNode.mapQuery = (void *)zero;
    work->eye.x = 0.0f;
    work->eye.y = 0.0f;
    work->eye.z = -30.0f;
    work->eyeNode.localPosition = work->eye;
    work->targetNode.transformLink = (CharacterNodePrefix *)zero;
    work->targetNode.localPosition.z = 0.0f;
    work->targetNode.localPosition.y = 0.0f;
    work->targetNode.localPosition.x = 0.0f;
    work->targetNode.localRotation.z = zero;
    work->targetNode.localRotation.y = zero;
    work->targetNode.localRotation.x = zero;
    work->targetNode.layer = zero;
    work->targetNode.mapQuery = (void *)zero;
    work->target.x = 0.0f;
    work->target.y = 0.0f;
    work->target.z = 0.0f;
    work->targetNode.localPosition = work->target;
    work->horizontalFieldOfView = 0x2aaa;
    work->baseFieldOfView = 0x2aaa;
    work->verticalFieldOfView = 0x216c;
    work->rollAngle = zero;
    DeveloperCamera_SetEnabled(zero);
    CAME_SetShakeParameters(0.0f, 0.0f, 1.0f);
    convCamInit();
    ASEQ_SetCollisionCheck(zero);
    CAME_InitializeLookAround();
    CAME_InitializePlayerFollow();
    convCamInit();
    CAME_ResetPerspectiveTransitions();
    g_Fov_CameraMode = zero;
    g_cameraOverrideMode = zero;
    g_NeedsCameraUpdate = zero;
    g_LookAroundViewMode = zero;
    g_cameraAuthorMode = zero;
    g_cameraFocusMode = zero;
    if (g_sceneId == 80) {
        uint32_t id;
        char area[5];
        id = g_areaId;
        area[0] = ((const char *)(&id))[0];
        area[1] = ((const char *)(&id))[1];
        area[2] = ((const char *)(&id))[2];
        area[3] = ((const char *)(&id))[3];
        area[4] = zero;
        if (!SIMM_CompareNames("SYPF", area))
            g_Fov_CameraMode = 1;
        else if (!SIMM_CompareNames("CHAF", area))
            g_Fov_CameraMode = 2;
        else if (!SIMM_CompareNames("KOTF", area))
            g_Fov_CameraMode = 3;
        else if (!SIMM_CompareNames("GICF", area))
            g_Fov_CameraMode = 4;
        else if (!SIMM_CompareNames("HGRF", area))
            g_Fov_CameraMode = 5;
        else if (!SIMM_CompareNames("HGYF", area))
            g_Fov_CameraMode = 6;
        else if (!SIMM_CompareNames("HGMF", area))
            g_Fov_CameraMode = 7;
        else if (!SIMM_CompareNames("HGSF", area))
            g_Fov_CameraMode = 8;
        if (g_Fov_CameraMode)
            g_LookAroundViewMode = 1;
    }
    return task;

}
}

void CAME_Callback(TaskData *data) {
    CameTaskDataPrefix *const work = ((CameTaskDataPrefix *)(data));
    SetupStack();
    SetActiveStack(Primary);
    InitializeTransformConstants();
    if (!g_LookAroundViewMode)
        UpdateLookAroundAnalogInput();
    work->previousTarget = CAME_GetTaskData()->target;
    work->previousEye = CAME_GetTaskData()->eye;
    if (!DeveloperCamera_BlocksGameCamera()) {
        if (navGetCameraControlMode() != 1)
            CAME_HasScriptedCameraControl();
        switch (work->authorState) {
        case 0:
            if (!IsCombatCameraActive()) {
                if ((work->flags & 3U) || g_CameraFOVState) {
                    CAME_SetOverrideActive(0);
                    UpdateThirdPersonCamera();
                    g_CameraFOVState = 0;
                }
                ryoApplyCameraSmoothingAndCollisionTrans();
            } else {
                if ((work->flags & 3U) || g_CameraFOVState != 1) {
                    shenTransitionToCam3();
                    g_CameraFOVState = 1;
                }
                UpdateCombatCamera();
            }
            break;
        case 1:
            if (work->flags & 3U)
                shenTransitionToCam3();
            UpdateCombatCamera();
            break;
        case 6:
            if (work->flags & 3U) {
                const uint32_t *const parameters = ((const uint32_t *)(work->sequenceParameters));
                authUpdate(((int32_t)(parameters[0])), ((Character *)(parameters[1])), ((Character *)(parameters[2])));
            }
            ReadCameraSequenceKeyframes();
            break;
        case 7:
            HandleDynamicInteractionState();
            break;
        case 8:
            if (work->flags & 3U) {
                const uint32_t *const parameters = ((const uint32_t *)(work->sequenceParameters));
                StartAnimatedCamera(((void *)(parameters[0])), ((Character *)(parameters[1])), ((Character *)(parameters[2])));
                ReadCameraSequenceKeyframes();
                g_cameraSequenceHold = 0;
            }
            if (!g_cameraSequenceHold) {
                ReadCameraSequenceKeyframes();
                CAME_ApplyTerrainAdjustment();
            }
            break;
        case 10:
            if (work->flags & 3U)
                CAME_InitializeTwoCharacterCamera();
            CAME_UpdateTwoCharacterCamera();
            break;
        case 14:
            ReadCameraSequenceKeyframes();
            break;
        case 16: {
            if (work->flags & 3U) {
                const int32_t *const parameters = ((const int32_t *)(work->sequenceParameters));
                camCtrlStartPerspective(parameters[0], parameters[1]);
            }
            UpdateAuthorPerspectiveTransition();
            break;
        }
        case 17:
            if (work->flags & 3U)
                FallbackCameraUpdate();
            UpdateCameraPositionAndRotation();
            break;
        case 18:
            if (work->flags & 3U)
                CAME_InitializeManualTargetView();
            CAME_UpdateManualTargetView();
            break;
        default:
            break;
        }
        if (work->flags & 3U) {
            if (MAPCTRL_GetCameraResetGate()) {
                g_CameraZoomState = 0;
                g_tmp_cam_factor = 0.0f;
            }
            work->flags &= ~3U;
        }
    }
    if (g_NeedsCameraUpdate)
        CAME_UpdateFaceDemoCamera();
    if (CAME_ShouldApplyDamping()) {
        Vector3 previousEye;
        Vector3 previousTarget;
        Vector3 eye;
        Vector3 target;
        camHandleDamping();
        previousEye = CAME_GetTaskData()->previousEye;
        previousTarget = CAME_GetTaskData()->previousTarget;
        eye = CAME_GetTaskData()->eye;
        target = CAME_GetTaskData()->target;
        InterpolateVector3InPlace(&eye, &previousEye, 0.01f);
        InterpolateVector3InPlace(&target, &previousTarget, 0.01f);
        CAME_SetEyePosition(&eye);
        CAME_SetTargetPosition(&target);
    }
    if (CAME_HasPerspectiveTransitions())
        CAME_ApplyPerspectiveTransitions();
    if (GetHasAuthorState())
        HandleCameraForAuthorState();
    if (IsDeveloperCameraEnabled())
        UpdateDeveloperCameraController();
    if (!DeveloperCamera_BlocksGameCamera())
        SubmitRenderCallback(CAME_PublishView, work);
    UpdateEffectLightsForCamera();
    DYNM_UpdateCameraState();
    COLS_UpdateMapFrustum();
}

void CAME_ApplyShake() {
    const float threshold = 0.0029999998f;
    if (SHEN_FABS(g_cam_shake_prev) < threshold)
        g_cam_shake_prev = 0.0f;
    if (SHEN_FABS(g_cam_shake_curr) < threshold)
        g_cam_shake_curr = 0.0f;
    if (!g_cam_shake_prev && !g_cam_shake_curr)
        return;
    Matrix4x4_preTranslate(g_cam_shake_prev * ((-RandomFloat() + 0.5f) / 2.0f + 1.0f), g_cam_shake_curr * ((-RandomFloat() + 0.5f) / 2.0f + 1.0f), 0.0f);
    g_cam_shake_prev *= g_cam_shake_damp;
    g_cam_shake_curr *= -g_cam_shake_damp;
    if (g_cam_shake_curr == 0.0f || (RandomInt() & 1U))
        g_cam_shake_prev = -g_cam_shake_prev;
}

void CAME_PublishView(void *taskData) {
    Vector3 eye;
    Vector3 target;
    Vector3 direction;
    int32_t axis;
    CameTaskDataPrefix *const work = ((CameTaskDataPrefix *)(taskData));
    SetupStack();
    SetActiveStack(Temporary2);
    InitializeTransformConstants();
    CAME_SetFieldOfView(work->horizontalFieldOfView);
    Matrix4x4_SetupCameraProjectionMatrix(work->verticalFieldOfView, 1.3333333f, 0.099999994f, 200000.0f);
    SetActiveStack(Primary);
    InitializeTransformConstants();
    CAME_ApplyShake();
    GetPositionForEntity_Vector3(&work->eyeNode, &work->eye);
    GetPositionForEntity_Vector3(&work->targetNode, &work->target);
    eye = work->eye;
    target = work->target;
    direction.x = eye.x - target.x;
    direction.y = 0.0f;
    direction.z = eye.z - target.z;
    if (direction.x != 0.0f && direction.z != 0.0f) {
        Vector3 offset;
        Vector3 side;
        Vector3_NormalizeInPlace(&(direction));
    offset.x = -(direction.x * g_tmp_interpolated_camrot.z);
    offset.y = direction.y;
    offset.z = -(direction.z * g_tmp_interpolated_camrot.z);
    side.x = direction.z * g_tmp_interpolated_camrot.x;
    side.y = g_tmp_interpolated_camrot.y;
    side.z = -(direction.x * g_tmp_interpolated_camrot.x);
        if (g_tmp_cam_rot_z_adj) {
            float cosine;
            float rotatedX;
            float rotatedZ;
            float secondCosine;
            target.x -= eye.x;
            target.z -= eye.z;
            cosine = CosFixed(g_tmp_cam_rot_z_adj);
            rotatedX = target.z * SinFixed(g_tmp_cam_rot_z_adj);
            rotatedX = __builtin_fmaf(cosine, target.x, rotatedX);
            rotatedZ = -(target.x * SinFixed(g_tmp_cam_rot_z_adj));
            secondCosine = CosFixed(g_tmp_cam_rot_z_adj);
            rotatedZ = __builtin_fmaf(secondCosine, target.z, rotatedZ);
            target.x = rotatedX + eye.x;
            target.z = rotatedZ + eye.z;
        }
        eye.x += side.x + offset.x;
        eye.y += side.y;
        eye.z += side.z + offset.z;
        target.x += side.x + offset.x;
        target.y += side.y;
        target.z += side.z + offset.z;
    }
    for (axis = 0; axis < 3; ++axis) {
        const float difference = (&eye.x)[axis] - (&g_smoothedCameraEye.x)[axis];
        float component = (&g_smoothedCameraEye.x)[axis];
        component = __builtin_fmaf((&work->eyeBlendFactors.x)[axis], difference, component);
        (&eye.x)[axis] = component;
    }
    { int32_t axis = 0;
for (; axis < 3; ++axis) {
        const float difference = (&target.x)[axis] - (&g_smoothedCameraTarget.x)[axis];
        float component = (&g_smoothedCameraTarget.x)[axis];
        component = __builtin_fmaf((&work->targetBlendFactors.x)[axis], difference, component);
        (&target.x)[axis] = component;
    }
}
    g_smoothedCameraEye = eye;
    g_smoothedCameraTarget = target;
    {
        Vector4 viewEye;
        Vector4 viewTarget;
        viewEye.x = eye.x;
        viewEye.y = eye.y;
        viewEye.z = eye.z;
        viewEye.w = 0.0f;
        viewTarget.x = target.x;
        viewTarget.y = target.y;
        viewTarget.z = target.z;
        viewTarget.w = 0.0f;
        CalcCameraTransform(&viewEye, &viewTarget, ((int16_t)(-((uint32_t)(work->rollAngle)))));
    }
    GetMatrix(&work->view);
    work->yaw = ((int16_t)(atan2_fixed16(work->target.z - work->eye.z, work->target.x - work->eye.x) + 0x4000U));
}

void CAME_SetOverrideActive(int32_t active) {
    g_CameraOverrideActiveFlag = active;
}

float CAME_GetPrimaryLodDistance() {
    return CAME_GetTaskData()->primaryLodDistance;
}

void CAME_SetPrimaryLodDistance(float distance) {
    CAME_GetTaskData()->primaryLodDistance = distance;
}

float CAME_GetSecondaryLodDistance() {
    return CAME_GetTaskData()->secondaryLodDistance;
}

void CAME_SetSecondaryLodDistance(float distance) {
    CAME_GetTaskData()->secondaryLodDistance = distance;
}

float CAME_GetHorizontalCullTangent() {
    return CAME_GetTaskData()->horizontalCullTangent;
}

float CAME_GetVerticalCullTangent() {
    return CAME_GetTaskData()->verticalCullTangent;
}

void CAME_SetShakeOffset(const Vector3 *offset) {
    if (offset)
        g_tmp_interpolated_camrot = *offset;
    else
        g_tmp_interpolated_camrot.x = g_tmp_interpolated_camrot.y = g_tmp_interpolated_camrot.z = 0.0f;
}

CameTaskDataPrefix *CAME_GetTaskData() {
    return ((CameTaskDataPrefix *)(HLib_GetTaskDataForTask(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->cameraTask)));
}

int32_t ReturnCurrentFixed16Angle() {
    return CAME_GetTaskData()->yaw;
}

void CAME_AttachEyeNode(CharacterNodePrefix *parent) {
    Vector3 position;
    position = CAME_GetTaskData()->eye;
    CAME_GetTaskData()->eyeNode.transformLink = parent;
    CAME_SetEyePosition(&position);
}

void CAME_AttachTargetNode(CharacterNodePrefix *parent) {
    Vector3 position;
    position = CAME_GetTaskData()->target;
    CAME_GetTaskData()->targetNode.transformLink = parent;
    CAME_SetTargetPosition(&position);
}

void CAME_SetEyeBlendFactors(const Vector3 *factors) {
    CameTaskDataPrefix *const work = CAME_GetTaskData();
    work->eyeBlendFactors.x = factors->x;
    work->eyeBlendFactors.y = factors->y;
    work->eyeBlendFactors.z = factors->z;
}

void CAME_SetTargetBlendFactors(const Vector3 *factors) {
    CameTaskDataPrefix *const work = CAME_GetTaskData();
    work->targetBlendFactors.x = factors->x;
    work->targetBlendFactors.y = factors->y;
    work->targetBlendFactors.z = factors->z;
}

bool CAME_IsLookAtEnabled() {
    return g_ctrlLookAtEnabled != 0;
}

void CAME_ResetFollowBlendForTurn() {
    g_cameraFollowBlendRate = 0.0009999999f;
    g_numFramesActive = 30;
}

void CAME_GetEyePosition(Vector3 *position) {
    *position = CAME_GetTaskData()->eye;
}

void CAME_GetTargetPosition(Vector3 *position) {
    *position = CAME_GetTaskData()->target;
}

void CAME_SetEyePosition(const Vector3 *position) {
    CameTaskDataPrefix *const state = CAME_GetTaskData();
    if (!g_cameraStateWriteDisabled) {
        state->eye = *position;
        SetPositionForEntity(&state->eyeNode, &state->eye);
    }
}

void CAME_SetTargetPosition(const Vector3 *position) {
    CameTaskDataPrefix *const state = CAME_GetTaskData();
    if (!g_cameraStateWriteDisabled) {
        state->target = *position;
        SetPositionForEntity(&state->targetNode, &state->target);
    }
}

int32_t CAME_GetAuthorGameState() {
    return CAME_GetTaskData()->authorState;
}

int32_t CAME_GetPendingGameState() {
    return CAME_GetTaskData()->pendingState;
}

void ApplyPendingGameState(int32_t value) {
    CameTaskDataPrefix *const state = CAME_GetTaskData();
    state->pendingState = value;
    CAME_UpdateAuthorState(state);
}

void CAME_SetRollAngle(int32_t mode) {
    if (!g_cameraStateWriteDisabled)
        CAME_GetTaskData()->rollAngle = mode;
}

void CAME_SelectPlayerControlRequest(uint32_t request) {
    const uint32_t current = navGetSpecialControlRequest();
    if (request != current && (current == kCameraPlayerControlRequest || !current))
        navRequestSpecialControl(request);
}

void CAME_SetPlayerControlForDistance(float distance) {
    CAME_SelectPlayerControlRequest(distance < kCameraControlDistanceThreshold ? 0 : kCameraPlayerControlRequest);
}

void CAME_FollowViewNullsub(const Vector3 * unused, const Vector3 * unused1) {
}

void CAME_RestorePlayerFollow() {
    Vector3 eye;
    Vector3 target;
    CAME_SetPlayerControlForDistance(0.0f);
    CAME_SetCameraMoveActive(0);

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    CAME_FollowViewNullsub(&eye, &target);
    {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo)
        CHAR_SetMotionFlags(control->ryo, 3, 1);

}
}

void CAME_CopyViewMatrix(Matrix4x4 *matrix) {
    *matrix = CAME_GetTaskData()->view;
}

void SetNewAuthorGameState(int32_t state) {
    SRCH_ReleaseLockOnCamera();
    {
CameTaskDataPrefix *const work = CAME_GetTaskData();
    work->previousAuthorState = state;
    CAME_UpdateAuthorState(work);
    switch (state) {
    case 6:
    case 7:
    case 9:
        g_playerDiagonalWalkStartsEnabled = 0;
    }

}
}

int32_t CAME_SetFollowControlMode(int32_t mode) {
    const int32_t previous = g_cameraFollowControlMode;
    g_cameraFollowControlMode = mode;
    return previous;
}

int32_t CAME_SetFollowTargetMode(int32_t mode) {
    const int32_t previous = g_cameraFollowTargetMode;
    g_cameraFollowTargetMode = mode;
    return previous;
}

void CAME_SetDistanceOffset(float distance) {
    CAME_GetDistanceOffset();
    distanceFromRyoForCamera = distance;
}

float CAME_GetDistanceOffset() {
    HLib_GetTaskDataForTask(g_mapControlTask);
    return MAPCTRL_GetCameraResetAuxiliary() ? 0.0f : MaxCameraDistanceOffset;
}

void CAME_SetConversationInactive(int32_t inactive) {
    g_bIsConversationCamInactive = inactive;
}

void CAME_StartFollowBlend(float rate, int32_t frames) {
    g_numFramesActive = frames;
    g_cameraDeltaTimeRampStep = (rate - g_cameraFollowBlendRate) / ((float)(frames));
}

float CAME_UpdateFollowBlendRate() {
    float rate;
    float frames;
    if (g_numFramesActive < 1)
        return g_cameraFollowBlendRate;
    --g_numFramesActive;
    rate = g_cameraFollowBlendRate;
    frames = ((float)(g_numFramesActive));
    rate = __builtin_fmaf(g_cameraDeltaTimeRampStep, frames, rate);
    return rate;
}

void CAME_SetFollowBlendRate(float rate) {
    if (g_numFramesActive < 1)
        g_cameraFollowBlendRate = rate;
}

void ResetPlayerNavigationCamera() {
    CAME_SetFollowControlMode(0);
    CAME_SetFollowTargetMode(0);
    CAME_SetDistanceOffset(0.0f);
    CAME_SetFollowBlendRate(0.06999999f);
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void CAME_SetSequenceHold(int32_t hold) {
    g_cameraSequenceHold = hold;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const Vector3 kCombatCameraRegionAnchors[3] = {
    { 38.0f,  1.0f,  9.15f}, { 26.4f,  1.0f,  80.5f}, { 65.7f,  1.0f,  28.9f}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kTwoCharacterMotionParameters[4][6] = {{0.32f, 0.32f, 0.79999995f, 0.25599998f, 0.48f, 0.97999996f},
    {0.32f, 0.32f, 0.79999995f, 0.25599998f, 0.48f, 0.97999996f}, {0.39999998f, 0.32f, 0.88f, 0.25599998f, 0.48f, 0.97999996f},
    {0.24f, 0.32f, 0.71999997f, 0.25599998f, 0.48f, 0.97999996f}};
#endif
