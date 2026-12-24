#include "shenmue_dc.h"
#include "s1/task/came_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"

Vector3 g_faceCameraPreviousEye = SHEN_ZERO;
Vector3 g_faceCameraOuterEye = SHEN_ZERO;
Vector3 g_faceCameraTransitionStep = SHEN_ZERO;
int32_t g_faceCameraTransitionFrame = 0;
int32_t g_cameraOverrideMode = 0;

void CAME_UpdateZoom() {
    Vector3 eye;
    Vector3 anchor;
    CAME_SetFieldOfView(g_faceCameraZoomFieldOfView);
    CAME_SetRollAngle(0);
    Matrix4x4_Push(nullptr);
    LoadMatrix(GetTransformForFACE_ForSpecificChara(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, 5));

    GetTranslation(&anchor);
    Matrix4x4_Pop(1);
    if (g_Fov_CameraMode == 1)
        anchor.y += 0.12f;
    else if (g_Fov_CameraMode == 2)
        anchor.y += 0.13f;
    else if (g_Fov_CameraMode == 3)
        anchor.y += 0.06f;
    else if (g_Fov_CameraMode == 4)
        anchor.y += 0.11f;
    else if (g_Fov_CameraMode == 5)
        anchor.y += 0.099999994f;
    else if (g_Fov_CameraMode == 6)
        anchor.y += 0.12f;
    else if (g_Fov_CameraMode == 7)
        anchor.y += 0.11f;
    else if (g_Fov_CameraMode == 8)
        anchor.y += 0.12f;
    else if (g_Fov_CameraMode == 9)
        anchor.y += 0.099999994f;
    else if (g_Fov_CameraMode == 10)
        anchor.y += 0.06f;
    else if (g_Fov_CameraMode == 11)
        anchor.y += 0.099999994f;
    CAME_SetTargetPosition(&anchor);
    switch (g_CameraZoomState) {
    case 3:
        CAME_SetEyePosition(&g_faceCameraPreviousEye);
        CAME_UpdateFaceDemoControls();
        break;
    case 2:
        CAME_SetEyePosition(&g_faceCameraPreviousEye);
        if (g_faceCameraTransitionFrame >= 20) {
            g_faceCameraTransitionFrame = 0;
            CAME_SetEyePosition(&g_faceCameraOuterEye);
            g_CameraZoomState = ((int32_t)(((uint32_t)(g_CameraZoomState)) + 1U));
        } else {
            CAME_GetEyePosition(&eye);
            eye.x += (&g_faceCameraTransitionStep)->x;
            eye.z += (&g_faceCameraTransitionStep)->z;
            CAME_SetEyePosition(&eye);
            g_faceCameraTransitionFrame = ((int32_t)(((uint32_t)(g_faceCameraTransitionFrame)) + 1U));
        }
        break;
    case 1: {
        uint32_t yaw;
        (&g_faceCameraOuterEye)->x = anchor.x;
        (&g_faceCameraOuterEye)->y = anchor.y;
        (&g_faceCameraOuterEye)->z = anchor.z;
        eye.x = anchor.x;
        eye.y = anchor.y;
        eye.z = anchor.z;
        yaw = 0U - ((uint32_t)(CHAR_GetLocalYaw(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo)));
        if (g_Fov_CameraMode == 1) {
            (&g_faceCameraOuterEye)->x = __builtin_fmaf(0.7f, CalculateFixedSine(yaw), (&g_faceCameraOuterEye)->x);
            (&g_faceCameraOuterEye)->z += -(CalculateFixedCosine(yaw) * 0.7f);
            eye.x = __builtin_fmaf(0.59999996f, CalculateFixedSine(yaw), eye.x);
            eye.z += -(CalculateFixedCosine(yaw) * 0.59999996f);
        } else if (g_Fov_CameraMode == 11) {
            (&g_faceCameraOuterEye)->x = __builtin_fmaf(0.59999996f, CalculateFixedSine(yaw), (&g_faceCameraOuterEye)->x);
            (&g_faceCameraOuterEye)->z += -(CalculateFixedCosine(yaw) * 0.59999996f);
            eye.x = __builtin_fmaf(0.5f, CalculateFixedSine(yaw), eye.x);
            eye.z += -(CalculateFixedCosine(yaw) * 0.5f);
        } else {
            (&g_faceCameraOuterEye)->x = __builtin_fmaf(0.9f, CalculateFixedSine(yaw), (&g_faceCameraOuterEye)->x);
            (&g_faceCameraOuterEye)->z += -(CalculateFixedCosine(yaw) * 0.9f);
            eye.x = __builtin_fmaf(0.79999995f, CalculateFixedSine(yaw), eye.x);
            eye.z += -(CalculateFixedCosine(yaw) * 0.79999995f);
        }
        (&g_faceCameraTransitionStep)->x = (g_faceCameraOuterEye.x - eye.x) / 20.0f;
        (&g_faceCameraTransitionStep)->y = eye.y;
        (&g_faceCameraTransitionStep)->z = (g_faceCameraOuterEye.z - eye.z) / 20.0f;
        CAME_SetEyePosition(&eye);
        CAME_SetTargetPosition(&anchor);
        g_faceCameraTransitionFrame = 0;
        g_cameraOverrideMode = 0;
        g_CameraZoomState = ((int32_t)(((uint32_t)(g_CameraZoomState)) + 1U));
        break;
    }
    }
    CAME_GetEyePosition(&g_faceCameraPreviousEye);
}

#endif

#include "shenmue_dc.h"
#define MATRIX_STACK_TYPE_VALUE(name) name
#include "s1/task/came_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/srch_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/initialization_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/legacy_renderer_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

CameState g_cameState = SHEN_ZERO;
CameraOrbitWork g_tmp_cam_fstep_0 = SHEN_ZERO;
CameraOrbitWork g_cam_target_orbit_state = SHEN_ZERO;
int32_t g_look_around_angle_x = 0;
int32_t g_look_around_angle_y = 0;
int32_t g_playerCameraAngles_0 = 0;
int32_t g_playerCameraAngles_1 = 0;
uint8_t g_cameraStateWriteDisabled = 0;
CameraTempRotation g_tmpCamRot = SHEN_ZERO;
float g_cam_shake_prev = 0.0f;
float g_cam_shake_curr = 0.0f;
float g_cam_shake_damp = 0.0f;
int32_t g_Fov_CameraMode = 0;
int32_t g_CameraZoomState = 0;
int32_t g_LookAroundViewMode = 0;
int32_t g_temp_angle_deg = 0;
int32_t g_temp_angle_deg2 = 0;
int32_t isScriptedCameraActive = 0;
int32_t isPerspectiveTransitionActive = 0;
int32_t g_developerCameraEnabled = 0;
int32_t g_developerCameraCapturePending = 0;
int32_t g_dCameraState = 0;
int32_t g_CameraFOVState = -1;
uint8_t g_cameraSequenceHold = 0;
Vector3 g_smoothedCameraEye = SHEN_ZERO;
Vector3 g_smoothedCameraTarget = SHEN_ZERO;
int32_t g_faceCameraSavedFieldOfView = 0;
int32_t g_faceCameraZoomFieldOfView = 0;

int8_t g_bIsConversationCamInactive = 0;
int8_t g_CameraOverrideActiveFlag = 0;
int8_t g_CameraCollisionEnabled = 0;
uint32_t g_animatedCameraFlags = 0;
float distanceFromRyoForCamera = 0.0f;
float MaxCameraDistanceOffset = 0.0f;

float CAME_GetHorizontalCullTangent() {
    return (&g_cameState)->horizontalCullTangent;
}

float CAME_GetVerticalCullTangent() {
    return (&g_cameState)->verticalCullTangent;
}

float CAME_GetPrimaryLodDistance() {
    return (&g_cameState)->primaryLodDistance;
}

void CAME_SetPrimaryLodDistance(float distance) {
    (&g_cameState)->primaryLodDistance = distance;
}

float CAME_GetSecondaryLodDistance() {
    return (&g_cameState)->secondaryLodDistance;
}

void CAME_SetSecondaryLodDistance(float distance) {
    (&g_cameState)->secondaryLodDistance = distance;
}

float CAME_GetTertiaryLodDistance() {
    return (&g_cameState)->tertiaryLodDistance;
}

void CAME_SetTertiaryLodDistance(float distance) {
    (&g_cameState)->tertiaryLodDistance = distance;
}

void CAME_SetFollowBlendRate(float unused0) {
}

Task *CAME_Init(int16_t queue) {
    Task *task;
    float *factor;
    g_cameraStateWriteDisabled = 0;
    CAME_SetShakeOffset(nullptr);
    g_tmpCamRot.zAdjust = 0;
    task = HLib_EnqueueTaskWithParameter(CAME_Callback, queue, 7, 0);
    factor = &g_cameState.targetBlendFactors.z;
    *factor = 1.0f;
    *--factor = 1.0f;
    *--factor = 1.0f;
    factor = &g_cameState.eyeBlendFactors.z;
    *factor = 1.0f;
    *--factor = 1.0f;
    *--factor = 1.0f;
    g_cameState.flags = 0xb;
    g_cameState.pendingState = 0;
    g_cameState.previousAuthorState = 0;
    g_cameState.authorState = 0;
    g_cameState.eyeNode.node.child = nullptr;
    g_cameState.eyeNode.node.position.z = 0.0f;
    g_cameState.eyeNode.node.position.y = 0.0f;
    g_cameState.eyeNode.node.position.x = 0.0f;
    g_cameState.eyeNode.node.rotation.z = 0;
    g_cameState.eyeNode.node.rotation.y = 0;
    g_cameState.eyeNode.node.rotation.x = 0;
    g_cameState.eyeNode.layer = 0;
    g_cameState.eyeNode.collisionData = nullptr;
    g_cameState.eye.x = 0.0f;
    g_cameState.eye.y = 0.0f;
    g_cameState.eye.z = -30.0f;
    g_cameState.eyeNode.node.position = g_cameState.eye;
    g_cameState.targetNode.node.child = nullptr;
    g_cameState.targetNode.node.position.z = 0.0f;
    g_cameState.targetNode.node.position.y = 0.0f;
    g_cameState.targetNode.node.position.x = 0.0f;
    g_cameState.targetNode.node.rotation.z = 0;
    g_cameState.targetNode.node.rotation.y = 0;
    g_cameState.targetNode.node.rotation.x = 0;
    g_cameState.targetNode.layer = 0;
    g_cameState.targetNode.collisionData = nullptr;
    factor = &g_cameState.target.z;
    *factor = 0.0f;
    *--factor = 0.0f;
    *--factor = 0.0f;
    g_cameState.targetNode.node.position = g_cameState.target;
    g_cameState.horizontalFieldOfView = 0x2aaa;
    g_cameState.baseFieldOfView = 0x2aaa;
    g_cameState.verticalFieldOfView = 0x216c;
    g_cameState.rollAngle = 0;
    DeveloperCamera_SetEnabled(0);
    CAME_SetShakeParameters(0.0f, 0.0f, 1.0f);
    convCamInit();
    g_animatedCameraCollisionCheck = 0;
    CAME_InitializeLookAround();
    CAME_InitializePlayerFollow();
    convCamInit();
    CAME_ResetPerspectiveTransitions();
    g_Fov_CameraMode = 0;
    g_cameraOverrideMode = 0;
    g_CameraZoomState = 0;
    g_LookAroundViewMode = 0;
    g_temp_angle_deg = 0;
    g_temp_angle_deg2 = 0;
    if (g_sceneId == 80) {
        int32_t name;
        char area[5];
        const char *source;
        name = g_areaId;
        source = (const char *)(&name);
        area[0] = source[0];
        area[1] = source[1];
        area[2] = source[2];
        area[3] = source[3];
        area[4] = 0;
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
        else if (!SIMM_CompareNames("HGCF", area))
            g_Fov_CameraMode = 9;
        else if (!SIMM_CompareNames("HGOF", area))
            g_Fov_CameraMode = 10;
        else if (!SIMM_CompareNames("HGNF", area))
            g_Fov_CameraMode = 11;
        if (g_Fov_CameraMode)
            g_LookAroundViewMode = 1;
    }
    return task;
}

void UpdateEffectLightsForCamera();
void DYNM_UpdateCameraState();
void COLS_UpdateMapFrustum();

void CAME_Callback(TaskData *unused0) {
    int32_t *permission = &g_framePresentationPermission;
    CameState *const state = &g_cameState;
    const float *source;
    uint32_t changed;
    if (!g_LookAroundViewMode && *permission)
        UpdateLookAroundAnalogInput();
    source = &state->eye.x;
    state->previousEye.x = *source++;
    state->previousEye.y = *source++;
    state->previousEye.z = *source;
    source = &state->target.x;
    state->previousTarget.x = *source++;
    state->previousTarget.y = *source++;
    state->previousTarget.z = *source;
    if (DeveloperCamera_BlocksGameCamera())
        goto done;
    changed = state->flags & 3U;
    state->flags &= ~3U;
    switch (state->authorState) {
    case 0:
        if (!IsCombatCameraActive()) {
            if (changed || g_CameraFOVState) {
                CAME_SetOverrideActive(0);
                UpdateThirdPersonCamera();
                g_CameraFOVState = 0;
            }
            if (*permission)
                ryoApplyCameraSmoothingAndCollisionTrans();
        } else {
            if (changed || g_CameraFOVState != 1) {
                shenTransitionToCam3();
                g_CameraFOVState = 1;
            }
            if (*permission)
                UpdateCombatCamera();
        }
        break;
    case 6:
        if (changed) {
            authUpdate(((int32_t)(((const uint32_t *)(state->sequenceParameters))[0])), ((Character *)(((const uint32_t *)(state->sequenceParameters))[1])), ((Character *)(((const uint32_t *)(state->sequenceParameters))[2])));
        }
        ReadCameraSequenceKeyframes();
        break;
    case 7:
        HandleDynamicInteractionState();
        break;
    case 8:
        if (changed) {
            StartAnimatedCamera(((void *)(((const uint32_t *)(state->sequenceParameters))[0])), ((Character *)(((const uint32_t *)(state->sequenceParameters))[1])), ((Character *)(((const uint32_t *)(state->sequenceParameters))[2])));
            ReadCameraSequenceKeyframes();
            g_cameraSequenceHold = 0;
        }
        if (!g_cameraSequenceHold)
            ReadCameraSequenceKeyframes();
        break;
    case 9:
        break;
    case 10:
        if (changed)
            CAME_InitializeTwoCharacterCamera();
        if (*permission)
            CAME_UpdateTwoCharacterCamera();
        break;
    case 14:
        ReadCameraSequenceKeyframes();
        break;
    case 15:
        break;
    case 16:
        if (changed) {
            camCtrlStartPerspective(((const int32_t *)(state->sequenceParameters))[0], ((const int32_t *)(state->sequenceParameters))[1]);
        }
        UpdateAuthorPerspectiveTransition();
        break;
    case 17:
        if (changed)
            FallbackCameraUpdate();
        if (*permission)
            UpdateCameraPositionAndRotation();
        break;
    default:
        break;
    }
done:
    if (g_CameraZoomState)
        CAME_UpdateZoom();
    if (CAME_ShouldApplyDamping() && *permission)
        camHandleDamping();
    if (CAME_HasPerspectiveTransitions())
        CAME_ApplyPerspectiveTransitions();
    if (GetHasAuthorState())
        HandleCameraForAuthorState();
    if (IsDeveloperCameraEnabled())
        UpdateDeveloperCameraController();
    if (!DeveloperCamera_BlocksGameCamera())
        SubmitRenderCallback(CAME_PublishView, state);
    UpdateEffectLightsForCamera();
    DYNM_UpdateCameraState();
    COLS_UpdateMapFrustum();
}

void CAME_SetFieldOfView(int32_t angle) {
    float tangent;
    if (g_cameraStateWriteDisabled)
        return;
    g_cameState.horizontalFieldOfView = angle;
    tangent = tanf(((float)(angle)) * 360.0f / 65536.0f / 2.0f / 180.0f * 3.1415f) * 0.75f;
    g_cameState.verticalFieldOfView = ((int32_t)(((float)((int32_t)ArcTanFixed(tangent))) / 10430.378f * 360.0f / 3.1415f * 8192.0f / 45.0f)) & 0xffff;
    g_cameState.verticalCullTangent = njTan(g_cameState.verticalFieldOfView >> 1);
    g_cameState.horizontalCullTangent = njTan(g_cameState.horizontalFieldOfView >> 1);
}

void CAME_ApplyShake() {
    if (SHEN_FABS(g_cam_shake_prev) < 0.0029999998f)
        g_cam_shake_prev = 0.0f;
    if (SHEN_FABS(g_cam_shake_curr) < 0.0029999998f)
        g_cam_shake_curr = 0.0f;
    if (g_cam_shake_prev == 0.0f && g_cam_shake_curr == 0.0f)
        return;
    Matrix4x4_preTranslate(g_cam_shake_prev * ((-RandomFloat() + 0.5f) / 2.0f + 1.0f), g_cam_shake_curr * ((-RandomFloat() + 0.5f) / 2.0f + 1.0f), 0.0f);
    g_cam_shake_prev *= g_cam_shake_damp;
    g_cam_shake_curr *= -g_cam_shake_damp;
    if (g_cam_shake_curr == 0.0f || (RandomInt() & 1U))
        g_cam_shake_prev = -g_cam_shake_prev;
}

void CAME_SetShakeOffset(const Vector3 *offset) {
    if (offset) {
        g_tmpCamRot.interpolated = *offset;
    } else {
        g_tmpCamRot.interpolated.z = 0.0f;
        g_tmpCamRot.interpolated.y = 0.0f;
        g_tmpCamRot.interpolated.x = 0.0f;
    }
}

void CAME_PublishView(void *unused0) {
    Vector3 eye;
    Vector3 target;
    Vector3 direction;
    Vector3 side;
    Vector3 offset;
    const float *blend;
    float sum;
    SetupStack();
    SetActiveStack(MATRIX_STACK_TYPE_VALUE(Temporary2));
    InitializeTransformConstants();
    CAME_SetFieldOfView(g_cameState.horizontalFieldOfView);
    if (((int8_t)(GetVideoMode())) == 'P')
        Matrix4x4_SetupCameraProjectionMatrix(((int32_t)(((float)(g_cameState.verticalFieldOfView)) * 0.9f)), 1.5466666f, 0.1f, 200000.0f);
    else
        Matrix4x4_SetupCameraProjectionMatrix(g_cameState.verticalFieldOfView, 1.3333333f, 0.1f, 200000.0f);
    SetActiveStack(MATRIX_STACK_TYPE_VALUE(Primary));
    InitializeTransformConstants();
    CAME_ApplyShake();
    GetPositionForEntity_Vector3(&g_cameState.eyeNode.node, &g_cameState.eye);
    GetPositionForEntity_Vector3(&g_cameState.targetNode.node, &g_cameState.target);
    eye = g_cameState.eye;
    target = g_cameState.target;
    direction.x = eye.x - target.x;
    direction.z = eye.z - target.z;
    if (!(SHEN_FABS(direction.x) < 1.1920929e-07f && SHEN_FABS(direction.z) < 1.1920929e-07f)) {
        direction.y = 0.0f;
        Vector3_NormalizeInPlace(&direction);
        offset = direction;
        offset.x = -(offset.x * g_tmpCamRot.interpolated.z);
        offset.z = -(offset.z * g_tmpCamRot.interpolated.z);
        side.x = direction.z * g_tmpCamRot.interpolated.x;
        side.z = -(direction.x * g_tmpCamRot.interpolated.x);
        side.y = g_tmpCamRot.interpolated.y;
        if (g_tmpCamRot.zAdjust) {
            target.x -= eye.x;
            target.z -= eye.z;
            direction.x = CalculateFixedSinCosSum(g_tmpCamRot.zAdjust, target.z, target.x);
            direction.z = CalculateFixedSinCosSum(g_tmpCamRot.zAdjust, -target.x, target.z);
            target.x = direction.x + eye.x;
            target.z = direction.z + eye.z;
        }
        sum = side.x + offset.x;
        eye.x += sum;
        target.x += sum;
        eye.y += side.y;
        target.y += side.y;
        sum = side.z + offset.z;
        eye.z += sum;
        target.z += sum;
    }
    blend = &g_cameState.eyeBlendFactors.x;
    eye.x = __builtin_fmaf(*blend++, eye.x - g_smoothedCameraEye.x, g_smoothedCameraEye.x);
    eye.y = __builtin_fmaf(*blend++, eye.y - g_smoothedCameraEye.y, g_smoothedCameraEye.y);
    eye.z = __builtin_fmaf(*blend, eye.z - g_smoothedCameraEye.z, g_smoothedCameraEye.z);
    g_smoothedCameraEye.x = eye.x;
    g_smoothedCameraEye.y = eye.y;
    g_smoothedCameraEye.z = eye.z;
    blend = &g_cameState.targetBlendFactors.x;
    target.x = __builtin_fmaf(*blend++, target.x - g_smoothedCameraTarget.x, g_smoothedCameraTarget.x);
    target.y = __builtin_fmaf(*blend++, target.y - g_smoothedCameraTarget.y, g_smoothedCameraTarget.y);
    target.z = __builtin_fmaf(*blend, target.z - g_smoothedCameraTarget.z, g_smoothedCameraTarget.z);
    g_smoothedCameraTarget.x = target.x;
    g_smoothedCameraTarget.y = target.y;
    g_smoothedCameraTarget.z = target.z;
    CalcCameraTransform(((const Vector4 *)(&eye)), ((const Vector4 *)(&target)), -g_cameState.rollAngle);
    GetMatrix(&g_cameState.view);
    if (SHEN_FABS(g_cameState.target.z - g_cameState.eye.z) < 0.001f && SHEN_FABS(g_cameState.target.x - g_cameState.eye.x) < 0.001f)
        g_cameState.yaw = 0;
    else
        g_cameState.yaw = ((int16_t)(ArcTan2Fixed(g_cameState.target.z - g_cameState.eye.z, g_cameState.target.x - g_cameState.eye.x) + 0x4000U));
}

void CAME_SetOverrideActive(int32_t active) {
    g_CameraOverrideActiveFlag = ((int8_t)(active));
}

int32_t CAME_GetAuthorGameState() {
    return (&g_cameState)->authorState;
}

int32_t CAME_GetRollAngle() {
    return (&g_cameState)->rollAngle;
}

void CAME_SetRollAngle(int32_t angle) {
    if (!g_cameraStateWriteDisabled)
        (&g_cameState)->rollAngle = angle;
}

int32_t CAME_GetBaseFieldOfView() {
    return (&g_cameState)->baseFieldOfView;
}

void CAME_SetBaseFieldOfView(int32_t angle) {
    if (!g_cameraStateWriteDisabled)
        (&g_cameState)->baseFieldOfView = angle;
}

int32_t CAME_GetFieldOfView() {
    return (&g_cameState)->horizontalFieldOfView;
}

void CAME_GetEyePosition(Vector3 *position) {
    float *component = &position->z;
    *component = g_cameState.eye.z;
    *--component = g_cameState.eye.y;
    *--component = g_cameState.eye.x;
}

void CAME_GetTargetPosition(Vector3 *position) {
    float *component = &position->z;
    *component = g_cameState.target.z;
    *--component = g_cameState.target.y;
    *--component = g_cameState.target.x;
}

void CAME_CopyViewMatrix(Matrix4x4 *matrix) {
    CameState *state = &g_cameState;
    *matrix = state->view;
}

void CAME_SetEyePosition(const Vector3 *position) {
    CameState *const state = &g_cameState;
    if (!g_cameraStateWriteDisabled) {
        float *component = &state->eye.z;
        *component = position->z;
        *--component = position->y;
        *--component = position->x;
        SetPositionForEntity(&state->eyeNode.node, &state->eye);
    }
}

void CAME_SetTargetPosition(const Vector3 *position) {
    CameState *const state = &g_cameState;
    if (!g_cameraStateWriteDisabled) {
        float *component = &state->target.z;
        *component = position->z;
        *--component = position->y;
        *--component = position->x;
        SetPositionForEntity(&state->targetNode.node, &state->target);
    }
}

void CAME_AttachEyeNode(CharacterNode *parent) {
    Vector3 position;
    CAME_GetEyePosition(&position);
    (&g_cameState)->eyeNode.node.child = parent;
    CAME_SetEyePosition(&position);
}

void CAME_AttachTargetNode(CharacterNode *parent) {
    Vector3 position;
    CAME_GetTargetPosition(&position);
    (&g_cameState)->targetNode.node.child = parent;
    CAME_SetTargetPosition(&position);
}

void CAME_SetZoomState(int32_t state) {
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!ryo || !IMGM_GetSelectedModel(ryo) || !GetTransformForFACE_ForSpecificChara(ryo, 5))
        return;
    if ((g_CameraZoomState = state)) {
        g_faceCameraSavedFieldOfView = (&g_cameState)->horizontalFieldOfView;
        g_faceCameraZoomFieldOfView = kCameraZoomDefaultFieldOfView;
        if (g_Fov_CameraMode == 11)
            g_faceCameraZoomFieldOfView = kCameraZoomView11FieldOfView;
        else if (g_Fov_CameraMode == 9)
            g_faceCameraZoomFieldOfView = kCameraZoomView9FieldOfView;
        CAME_SetFieldOfView(g_faceCameraZoomFieldOfView);
    } else {
        CAME_SetFieldOfView(g_faceCameraSavedFieldOfView);
    }
}

float CAME_GetTemporaryAngleDegrees(uint8_t secondary) {
    const float divisor = 182.044434f;
    return ((float)(!secondary ? g_temp_angle_deg : g_temp_angle_deg2)) / divisor;
}

void CAME_SetEyeBlendFactors(const Vector3 *factors) {
    CameState *camera;
    camera = &g_cameState;
    camera->eyeBlendFactors = *factors;
}

void CAME_SetTargetBlendFactors(const Vector3 *factors) {
    (&g_cameState)->targetBlendFactors = *factors;
}

int32_t ReturnCurrentFixed16Angle() {
    return (&g_cameState)->yaw;
}

void CAME_SetConversationInactive(int32_t inactive) {
    g_bIsConversationCamInactive = ((int8_t)(inactive));
}

float CAME_SetDistanceOffset(float distance) {
    const float current = MaxCameraDistanceOffset;
    distanceFromRyoForCamera = distance;
    return current;
}

void CAME_ResetFollowCameraNullsub() {
}

int32_t CAME_GetPendingGameState() {
    return (&g_cameState)->pendingState;
}

#endif
