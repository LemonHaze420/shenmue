#include "shenmue_dc.h"
#include "s1/name_dc.h"
#include "s1/task/came_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#define MATRIX_STACK_TYPE_VALUE(name) name
#include "common/matrix_stack_dc.h"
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

Vector3 g_faceCameraPreviousEye;
Vector3 g_faceCameraOuterEye;
Vector3 g_faceCameraTransitionStep = SHEN_ZERO;
int32_t g_faceCameraTransitionFrame;
int32_t g_cameraOverrideMode;

CameState g_cameState;
CameraOrbitWork g_tmp_cam_fstep_0;
CameraOrbitWork g_cam_target_orbit_state;
int32_t g_look_around_angle_x;
int32_t g_look_around_angle_y;
int32_t g_playerCameraAngles_0 = 0;
int32_t g_playerCameraAngles_1;
uint8_t g_cameraStateWriteDisabled;
CameraTempRotation g_tmpCamRot;
float g_cam_shake_prev;
float g_cam_shake_curr;
float g_cam_shake_damp;
int32_t g_Fov_CameraMode;
int32_t g_CameraZoomState;
int32_t g_LookAroundViewMode;
int32_t g_temp_angle_deg;
int32_t g_temp_angle_deg2;
int32_t isScriptedCameraActive;
int32_t isPerspectiveTransitionActive;
int32_t g_developerCameraEnabled;
int32_t g_developerCameraCapturePending;
int32_t g_dCameraState;
int32_t g_CameraFOVState = -1;
uint8_t g_cameraSequenceHold;
Vector3 g_smoothedCameraEye = SHEN_ZERO;
Vector3 g_smoothedCameraTarget = SHEN_ZERO;
int32_t g_faceCameraSavedFieldOfView;
int32_t g_faceCameraZoomFieldOfView;

int8_t g_bIsConversationCamInactive;
int8_t g_CameraOverrideActiveFlag;
int8_t g_CameraCollisionEnabled;
uint32_t g_animatedCameraFlags;
float distanceFromRyoForCamera;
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
    int32_t zero = 0;
    Task *task;
    float *factor;
    g_cameraStateWriteDisabled = zero;
    CAME_SetShakeOffset(nullptr);
    g_tmpCamRot.zAdjust = zero;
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
    g_cameState.pendingState = zero;
    g_cameState.previousAuthorState = zero;
    g_cameState.authorState = zero;
    g_cameState.eyeNode.node.child = nullptr;
    g_cameState.eyeNode.node.position.z = 0.0f;
    g_cameState.eyeNode.node.position.y = 0.0f;
    g_cameState.eyeNode.node.position.x = 0.0f;
    g_cameState.eyeNode.node.rotation.z = zero;
    g_cameState.eyeNode.node.rotation.y = zero;
    g_cameState.eyeNode.node.rotation.x = zero;
    g_cameState.eyeNode.layer = zero;
    g_cameState.eyeNode.collisionData = nullptr;
    g_cameState.eye.x = 0.0f;
    g_cameState.eye.y = 0.0f;
    g_cameState.eye.z = -30.0f;
    g_cameState.eyeNode.node.position = g_cameState.eye;
    g_cameState.targetNode.node.child = nullptr;
    g_cameState.targetNode.node.position.z = 0.0f;
    g_cameState.targetNode.node.position.y = 0.0f;
    g_cameState.targetNode.node.position.x = 0.0f;
    g_cameState.targetNode.node.rotation.z = zero;
    g_cameState.targetNode.node.rotation.y = zero;
    g_cameState.targetNode.node.rotation.x = zero;
    g_cameState.targetNode.layer = zero;
    g_cameState.targetNode.collisionData = nullptr;
    factor = &g_cameState.target.z;
    *factor = 0.0f;
    *--factor = 0.0f;
    *--factor = 0.0f;
    g_cameState.targetNode.node.position = g_cameState.target;
    g_cameState.horizontalFieldOfView = 0x2aaa;
    g_cameState.baseFieldOfView = 0x2aaa;
    g_cameState.verticalFieldOfView = 0x216c;
    g_cameState.rollAngle = zero;
    DeveloperCamera_SetEnabled(zero);
    CAME_SetShakeParameters(0.0f, 0.0f, 1.0f);
    convCamInit();
    g_animatedCameraCollisionCheck = zero;
    CAME_InitializeLookAround();
    CAME_InitializePlayerFollow();
    convCamInit();
    CAME_ResetPerspectiveTransitions();
    g_Fov_CameraMode = zero;
    g_cameraOverrideMode = zero;
    g_CameraZoomState = zero;
    g_LookAroundViewMode = zero;
    g_temp_angle_deg = zero;
    g_temp_angle_deg2 = zero;
    if (g_sceneId == 80) {
        union ShenNameBytes name;
        char area[5];
        name.signedValue = g_areaId;
        area[0] = name.bytes[0];
        area[1] = name.bytes[1];
        area[2] = name.bytes[2];
        area[3] = name.bytes[3];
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

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
#include "s1/task/came_publish_view_dc.inc"
#endif

void CAME_Callback(TaskData *unused0) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
#define CAME_CAN_UPDATE g_framePresentationPermission
#else
    int32_t *permission = &g_framePresentationPermission;
#define CAME_CAN_UPDATE (*permission)
#endif
    CameState *const state = &g_cameState;
    const float *source;
    register uint32_t changed;
    if (!g_LookAroundViewMode && CAME_CAN_UPDATE)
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
            if (CAME_CAN_UPDATE)
                ryoApplyCameraSmoothingAndCollisionTrans();
        } else {
            if (changed || g_CameraFOVState != 1) {
                shenTransitionToCam3();
                g_CameraFOVState = 1;
            }
            if (CAME_CAN_UPDATE)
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
        if (CAME_CAN_UPDATE)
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
        if (CAME_CAN_UPDATE)
            UpdateCameraPositionAndRotation();
        break;
    default:
        break;
    }
done:
    if (g_CameraZoomState)
        CAME_UpdateZoom();
    if (CAME_ShouldApplyDamping() && CAME_CAN_UPDATE)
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
#undef CAME_CAN_UPDATE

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

#if defined(SHENMUE_S1_SHC)
int32_t CAME_GetVerticalFieldOfView(void) {
    return (&g_cameState)->verticalFieldOfView;
}
#endif

void CAME_ApplyShake() {
    if (SHEN_FABS(g_cam_shake_prev) < 0.0029999998f)
        g_cam_shake_prev = 0.0f;
    if (SHEN_FABS(g_cam_shake_curr) < 0.0029999998f)
        g_cam_shake_curr = 0.0f;
    if (!g_cam_shake_prev && !g_cam_shake_curr)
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

#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
#include "s1/task/came_publish_view_dc.inc"
#endif

#if !defined(SHENMUE_S1_SHC)
void CAME_SetOverrideActive(int32_t active) {
    g_CameraOverrideActiveFlag = ((int8_t)(active));
}
#endif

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

void CAME_CopyViewMatrix(Matrix4x4 *matrix) {
    CameState *state = &g_cameState;
    *matrix = state->view;
}

int32_t CAME_GetPendingGameState() {
    return (&g_cameState)->pendingState;
}

int32_t CAME_GetAuthorGameState() {
    return (&g_cameState)->authorState;
}

void CAME_SetEyeBlendFactors(const Vector3 *factors) {
    CameState *camera;
    camera = &g_cameState;
    camera->eyeBlendFactors = *factors;
}

void CAME_SetTargetBlendFactors(const Vector3 *factors) {
    (&g_cameState)->targetBlendFactors = *factors;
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

void CAME_UpdateZoom() {
    Vector3 eye;
    Vector3 anchor;
    Vector3 *const step = &g_faceCameraTransitionStep;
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
        anchor.y += 0.099999997f;
    else if (g_Fov_CameraMode == 6)
        anchor.y += 0.12f;
    else if (g_Fov_CameraMode == 7)
        anchor.y += 0.11f;
    else if (g_Fov_CameraMode == 8)
        anchor.y += 0.12f;
    else if (g_Fov_CameraMode == 9)
        anchor.y += 0.099999997f;
    else if (g_Fov_CameraMode == 10)
        anchor.y += 0.06f;
    else if (g_Fov_CameraMode == 11)
        anchor.y += 0.099999997f;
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
            eye.x += step->x;
            eye.z += step->z;
            CAME_SetEyePosition(&eye);
            g_faceCameraTransitionFrame = ((int32_t)(((uint32_t)(g_faceCameraTransitionFrame)) + 1U));
        }
        break;
    case 1: {
        uint32_t yaw;
        g_faceCameraOuterEye.x = anchor.x;
        g_faceCameraOuterEye.y = anchor.y;
        g_faceCameraOuterEye.z = anchor.z;
        eye.x = anchor.x;
        eye.y = anchor.y;
        eye.z = anchor.z;
        yaw = 0U - ((uint32_t)(CHAR_GetLocalYaw(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo)));
        if (g_Fov_CameraMode == 1) {
            g_faceCameraOuterEye.x = __builtin_fmaf(0.7f, CalculateFixedSine(yaw), g_faceCameraOuterEye.x);
            g_faceCameraOuterEye.z += -(CalculateFixedCosine(yaw) * 0.7f);
            eye.x = __builtin_fmaf(0.59999996f, CalculateFixedSine(yaw), eye.x);
            eye.z += -(CalculateFixedCosine(yaw) * 0.59999996f);
        } else if (g_Fov_CameraMode == 11) {
            g_faceCameraOuterEye.x = __builtin_fmaf(0.59999996f, CalculateFixedSine(yaw), g_faceCameraOuterEye.x);
            g_faceCameraOuterEye.z += -(CalculateFixedCosine(yaw) * 0.59999996f);
            eye.x = __builtin_fmaf(0.5f, CalculateFixedSine(yaw), eye.x);
            eye.z += -(CalculateFixedCosine(yaw) * 0.5f);
        } else {
            g_faceCameraOuterEye.x = __builtin_fmaf(0.9f, CalculateFixedSine(yaw), g_faceCameraOuterEye.x);
            g_faceCameraOuterEye.z += -(CalculateFixedCosine(yaw) * 0.9f);
            eye.x = __builtin_fmaf(0.79999995f, CalculateFixedSine(yaw), eye.x);
            eye.z += -(CalculateFixedCosine(yaw) * 0.79999995f);
        }
        step->x = (g_faceCameraOuterEye.x - eye.x) / 20.0f;
        step->y = eye.y;
        step->z = (g_faceCameraOuterEye.z - eye.z) / 20.0f;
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

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/input_dc.h"
#include "platform/dc/sdk_dc.h"

void CAME_UpdateFaceDemoControls() {
#if SHENMUE_IS_S1
    int32_t *pitchDelta = &(g_temp_angle_deg2);
    Vector3 delta;
    Vector3 eye;
    Vector3 target;
    Vector3 range;
    float upDistance;
    volatile float upStepDistance;
    int32_t upStep;
    volatile float upX;
    volatile float upZ;
    float upHorizontal;
    volatile float upScale;
    int32_t upLimit;
    float downDistance;
    register float downStepDistance;
    int32_t downStep;
    volatile float downX;
    volatile float downZ;
    float downHorizontal;
    volatile float downScale;
    int32_t downLimit;
    g_temp_angle_deg = 0;
    (*pitchDelta) = 0;
    if (g_inputState.slots[0].held & 0x40U) {
        float maximum;
        float distance;
        float rate;
        CAME_GetEyePosition(&eye);
        CAME_GetTargetPosition(&target);
        maximum = 1.0999999f;
        if (g_Fov_CameraMode == 3)
            maximum = 1.3f;
        else if (g_Fov_CameraMode == 2)
            maximum = 1.3f;
        else if (g_Fov_CameraMode == 4)
            maximum = 1.4f;
        else if (g_Fov_CameraMode == 6)
            maximum = 1.3f;
        else if (g_Fov_CameraMode == 7)
            maximum = 1.4f;
        else if (g_Fov_CameraMode == 9)
            maximum = 1.3f;
        else if (g_Fov_CameraMode == 10)
            maximum = 1.3f;
        else if (g_Fov_CameraMode == 11)
            maximum = 0.79999995f;
        if (CalculateDistanceBetweenPoints(&eye, &target) < 0.0f)
            distance = -CalculateDistanceBetweenPoints(&eye, &target);
        else
            distance = CalculateDistanceBetweenPoints(&eye, &target);
        if (maximum > distance) {
            delta.x = eye.x - target.x;
            delta.y = eye.y - target.y;
            delta.z = eye.z - target.z;
            rate = 0.01f;
            if (g_Fov_CameraMode == 11)
                rate = 0.005f;
            CAME_AddEyeOffset(delta.x * rate, delta.y * rate, delta.z * rate);
        }
    }
    if (g_inputState.slots[0].held & 0x80U) {
        float minimum;
        float distance;
        float rate;
        CAME_GetEyePosition(&eye);
        CAME_GetTargetPosition(&target);
        minimum = 0.29999998f;
        if (g_Fov_CameraMode == 3)
            minimum = 0.53f;
        else if (g_Fov_CameraMode == 2)
            minimum = 0.39999998f;
        else if (g_Fov_CameraMode == 4)
            minimum = 0.35999998f;
        else if (g_Fov_CameraMode == 10)
            minimum = 0.53f;
        else if (g_Fov_CameraMode == 9)
            minimum = 0.39999998f;
        else if (g_Fov_CameraMode == 11)
            minimum = 0.29999998f;
        if (CalculateDistanceBetweenPoints(&eye, &target) < 0.0f)
            distance = -CalculateDistanceBetweenPoints(&eye, &target);
        else
            distance = CalculateDistanceBetweenPoints(&eye, &target);
        if (distance > minimum) {
            delta.x = eye.x - target.x;
            delta.y = eye.y - target.y;
            delta.z = eye.z - target.z;
            rate = 0.01f;
            if (g_Fov_CameraMode == 11)
                rate = 0.005f;
            CAME_AddEyeOffset(-(delta.x * rate), -(delta.y * rate), -(delta.z * rate));
        }
    }
    if (g_inputState.slots[0].held & 0x4000U)
        g_cameraOverrideMode = -1;
    else if (g_inputState.slots[0].held & 0x8000U)
        g_cameraOverrideMode = 1;
    if (g_cameraOverrideMode) {
        float distance;
        uint32_t angle;
        CAME_GetEyePosition(&eye);
        CAME_GetTargetPosition(&target);
        if (CalculateDistanceBetweenPoints(&eye, &target) < 0.0f)
            distance = -CalculateDistanceBetweenPoints(&eye, &target);
        else
            distance = CalculateDistanceBetweenPoints(&eye, &target);
        angle = ((uint32_t)(int32_t)(((distance / 3.0f) * 8192.0f) / 45.0f) & 0xFFFFU) * (uint32_t)g_cameraOverrideMode;
        g_temp_angle_deg = (int32_t)angle;
        delta.x = eye.x - target.x;
        delta.z = eye.z - target.z;
        eye.x = CosFixed((int32_t)angle) * delta.x + target.x - delta.z * SinFixed((int32_t)angle);
        eye.z = SinFixed((int32_t)angle) * delta.x + target.z + CosFixed((int32_t)angle) * delta.z;
        CAME_SetEyePosition(&eye);
    }
    if (g_inputState.slots[0].held & 0x1000U) {
        CAME_GetEyePosition(&eye);
        CAME_GetTargetPosition(&target);
        if (CalculateDistanceBetweenPoints(&eye, &target) < 0.0f)
            upDistance = -CalculateDistanceBetweenPoints(&eye, &target);
        else
            upDistance = CalculateDistanceBetweenPoints(&eye, &target);
        upStepDistance = upDistance / 3.0f;
        upStep = (int32_t)((upStepDistance * 8192.0f) / 45.0f) & 0xFFFF;
        delta.x = eye.x - target.x;
        delta.y = eye.y - target.y;
        delta.z = eye.z - target.z;
        upX = delta.x;
        upZ = delta.z;
        upHorizontal = njSqrt(upZ * upZ + upX * upX);
        upScale = (upHorizontal * CosFixed(upStep) - delta.y * SinFixed(upStep)) / upHorizontal;
        eye.x = upScale * delta.x + target.x;
        eye.y = SinFixed(upStep) * upHorizontal + target.y + CosFixed(upStep) * delta.y;
        eye.z = upScale * delta.z + target.z;
        upLimit = 0x2aaa;
        if (g_Fov_CameraMode == 3 || g_Fov_CameraMode == 2)
            upLimit = 0x238e;
        else if (g_Fov_CameraMode == 4)
            upLimit = 0x271c;
        else if (g_Fov_CameraMode == 1)
            upLimit = 0x2000;
        else if (g_Fov_CameraMode == 9)
            upLimit = 0x238e;
        range.z = upStepDistance;
        range.y = (eye.y - target.y) < 0.0f ? target.y - eye.y : eye.y - target.y;
        if ((eye.y - target.y) > 0.0f) {
            if ((int32_t)ArcTan2Fixed(range.y, range.z) < upLimit) {
                (*pitchDelta) = upStep;
                CAME_SetEyePosition(&eye);
            }
        } else {
            (*pitchDelta) = upStep;
            CAME_SetEyePosition(&eye);
        }
    }
    if (g_inputState.slots[0].held & 0x2000U) {
        CAME_GetEyePosition(&eye);
        CAME_GetTargetPosition(&target);
        if (CalculateDistanceBetweenPoints(&eye, &target) < 0.0f)
            downDistance = -CalculateDistanceBetweenPoints(&eye, &target);
        else
            downDistance = CalculateDistanceBetweenPoints(&eye, &target);
        downStepDistance = downDistance / 3.0f;
        downStep = (int32_t)((downStepDistance * 8192.0f) / 45.0f) & 0xFFFF;
        delta.x = eye.x - target.x;
        delta.y = eye.y - target.y;
        delta.z = eye.z - target.z;
        downX = delta.x;
        downZ = delta.z;
        downHorizontal = njSqrt(downZ * downZ + downX * downX);
        downScale = (downHorizontal * CosFixed(-downStep) - delta.y * SinFixed(-downStep)) / downHorizontal;
        eye.x = downScale * delta.x + target.x;
        eye.y = SinFixed(-downStep) * downHorizontal + target.y + CosFixed(-downStep) * delta.y;
        eye.z = downScale * delta.z + target.z;
        downLimit = 0x271c;
        if (g_Fov_CameraMode == 3)
            downLimit = 0x238e;
        else if (g_Fov_CameraMode == 2 || g_Fov_CameraMode == 9)
            downLimit = 0x1c71;
        else if (g_Fov_CameraMode == 4)
            downLimit = 0x2888;
        range.z = downStepDistance;
        range.y = (eye.y - target.y) < 0.0f ? target.y - eye.y : eye.y - target.y;
        if ((eye.y - target.y) < 0.0f) {
            if ((int32_t)ArcTan2Fixed(range.y, range.z) < downLimit) {
                (*pitchDelta) = -downStep;
                CAME_SetEyePosition(&eye);
            }
        } else {
            (*pitchDelta) = -downStep;
            CAME_SetEyePosition(&eye);
        }
    }
#else
    float rate;
    int32_t *yawDelta = &(g_cameraAuthorMode);
    int32_t *pitchDelta = &(g_cameraFocusMode);
    (*yawDelta) = 0;
    (*pitchDelta) = 0;
    rate = 0.01f;
    if (g_inputState.slots[0].held & 0x40U) {
        float maximum;
        float distance;
        Vector3 eye;
    eye = CAME_GetTaskData()->eye;
        {
Vector3 target;
    target = CAME_GetTaskData()->target;

        if (g_Fov_CameraMode == 2)
            maximum = 1.1999999f;
        else if (g_Fov_CameraMode == 4 || g_Fov_CameraMode == 7)
            maximum = 1.4f;
        else if (g_Fov_CameraMode == 6)
            maximum = 1.3f;
        else
            maximum = 1.0999999f;

        if (CalculateDistanceBetweenPoints(&eye, &target) < 0.0f)
            distance = -CalculateDistanceBetweenPoints(&eye, &target);
        else
            distance = CalculateDistanceBetweenPoints(&eye, &target);
        if (maximum > distance)
            CAME_AddEyeOffset((eye.x - target.x) * rate, (eye.y - target.y) * rate, (eye.z - target.z) * rate);
    
}
}
    if (g_inputState.slots[0].held & 0x80U) {
        float minimum;
        float distance;
        Vector3 eye;
    eye = CAME_GetTaskData()->eye;
        {
Vector3 target;
    target = CAME_GetTaskData()->target;

        if (g_Fov_CameraMode == 2 || g_Fov_CameraMode == 3)
            minimum = 0.39999998f;
        else if (g_Fov_CameraMode == 4)
            minimum = 0.35999998f;
        else
            minimum = 0.29999998f;

        if (CalculateDistanceBetweenPoints(&eye, &target) < 0.0f)
            distance = -CalculateDistanceBetweenPoints(&eye, &target);
        else
            distance = CalculateDistanceBetweenPoints(&eye, &target);
        if (distance > minimum)
            CAME_AddEyeOffset(-((eye.x - target.x) * rate), -((eye.y - target.y) * rate), -((eye.z - target.z) * rate));
    
}
}
    if (g_inputState.slots[0].held & 0x4000U)
        g_cameraOverrideMode = -1;
    else if (g_inputState.slots[0].held & 0x8000U)
        g_cameraOverrideMode = 1;
    if (g_cameraOverrideMode) {
        float distance;
        float turn;
        uint32_t angle;
        float x;
        float z;
        float cosine;
        float position;
        float sine;
        Vector3 eye;
    eye = CAME_GetTaskData()->eye;
        {
Vector3 target;
    target = CAME_GetTaskData()->target;

        if (CalculateDistanceBetweenPoints(&eye, &target) < 0.0f)
            distance = -CalculateDistanceBetweenPoints(&eye, &target);
        else
            distance = CalculateDistanceBetweenPoints(&eye, &target);
        turn = ((distance / 3.0f) * 8192.0f) / 45.0f;
        angle = ((uint16_t)(((int32_t)(turn)))) * ((uint32_t)(g_cameraOverrideMode));
        (*yawDelta) = ((int32_t)(angle));
        x = eye.x - target.x;
        z = eye.z - target.z;
        cosine = CosFixed(((int32_t)(angle)));
        position = target.x;
        position = SHEN_DC_FMAF(cosine, x, position);
        sine = SinFixed(((int32_t)(angle)));
        eye.x = position - z * sine;
        sine = SinFixed(((int32_t)(angle)));
        position = target.z;
        position = SHEN_DC_FMAF(sine, x, position);
        cosine = CosFixed(((int32_t)(angle)));
        position = SHEN_DC_FMAF(cosine, z, position);
        eye.z = position;
        CAME_SetEyePosition(&eye);
    
}
}
    if (g_inputState.slots[0].held & 0x1000U) {
        float distance;
        float stepDistance;
        int32_t step;
        Vector3 delta;
        float horizontal;
        float cosine;
        float numerator;
        float sine;
        float scale;
        int32_t limit;
        float rise;
        float magnitude;
        Vector3 eye;
    eye = CAME_GetTaskData()->eye;
        {
Vector3 target;
    target = CAME_GetTaskData()->target;

        if (CalculateDistanceBetweenPoints(&eye, &target) < 0.0f)
            distance = -CalculateDistanceBetweenPoints(&eye, &target);
        else
            distance = CalculateDistanceBetweenPoints(&eye, &target);
        stepDistance = distance / 3.0f;
        step = ((uint16_t)(((int32_t)((stepDistance * 8192.0f) / 45.0f))));
        delta.x = eye.x - target.x;
        delta.y = eye.y - target.y;
        delta.z = eye.z - target.z;
        horizontal = delta.z * delta.z;
        horizontal = SHEN_DC_FMAF(delta.x, delta.x, horizontal);
        if (horizontal < 0.0f) {
            horizontal = -horizontal;
            horizontal = SHEN_DC_SQRTF(horizontal);
            horizontal = -horizontal;
        } else {
            horizontal = SHEN_DC_SQRTF(horizontal);
        }
        cosine = CosFixed(step);
        numerator = horizontal * cosine;
        sine = SinFixed(step);
        scale = (numerator - delta.y * sine) / horizontal;
        eye.x = target.x;
        eye.x = scale * delta.x + eye.x;
        sine = SinFixed(step);
        eye.y = target.y;
        eye.y = SHEN_DC_FMAF(sine, horizontal, eye.y);
        cosine = CosFixed(step);
        eye.y = SHEN_DC_FMAF(cosine, delta.y, eye.y);
        eye.z = target.z;
        eye.z = SHEN_DC_FMAF(scale, delta.z, eye.z);
        limit = 0x2aaa;
        if (g_Fov_CameraMode == 3)
            limit = 0x238e;
        else if (g_Fov_CameraMode == 2 || g_Fov_CameraMode == 4)
            limit = 0x271c;
        else if (g_Fov_CameraMode == 1)
            limit = 0x2000;
        rise = eye.y - target.y;
        magnitude = rise < 0.0f ? target.y - eye.y : rise;
        if (!(rise > 0.0f) || atan2_fixed16(magnitude, stepDistance) < limit) {
            (*pitchDelta) = step;
            CAME_SetEyePosition(&eye);
        }
    
}
}
    if (g_inputState.slots[0].held & 0x2000U) {
        float distance;
        float stepDistance;
        int32_t step;
        Vector3 delta;
        float horizontal;
        float cosine;
        float numerator;
        float sine;
        float scale;
        int32_t limit;
        float rise;
        float magnitude;
        Vector3 eye;
    eye = CAME_GetTaskData()->eye;
        {
Vector3 target;
    target = CAME_GetTaskData()->target;

        if (CalculateDistanceBetweenPoints(&eye, &target) < 0.0f)
            distance = -CalculateDistanceBetweenPoints(&eye, &target);
        else
            distance = CalculateDistanceBetweenPoints(&eye, &target);
        stepDistance = distance / 3.0f;
        step = -((int32_t)(((uint16_t)(((int32_t)((stepDistance * 8192.0f) / 45.0f))))));
        delta.x = eye.x - target.x;
        delta.y = eye.y - target.y;
        delta.z = eye.z - target.z;
        horizontal = delta.z * delta.z;
        horizontal = SHEN_DC_FMAF(delta.x, delta.x, horizontal);
        if (horizontal < 0.0f) {
            horizontal = -horizontal;
            horizontal = SHEN_DC_SQRTF(horizontal);
            horizontal = -horizontal;
        } else {
            horizontal = SHEN_DC_SQRTF(horizontal);
        }
        cosine = CosFixed(step);
        numerator = horizontal * cosine;
        sine = SinFixed(step);
        scale = (numerator - delta.y * sine) / horizontal;
        eye.x = target.x;
        eye.x = scale * delta.x + eye.x;
        sine = SinFixed(step);
        eye.y = target.y;
        eye.y = SHEN_DC_FMAF(sine, horizontal, eye.y);
        cosine = CosFixed(step);
        eye.y = SHEN_DC_FMAF(cosine, delta.y, eye.y);
        eye.z = target.z;
        eye.z = SHEN_DC_FMAF(scale, delta.z, eye.z);
        limit = 0x271c;
        if (g_Fov_CameraMode == 3)
            limit = 0x238e;
        else if (g_Fov_CameraMode == 2
        )
            limit = 0x1c71;
        else if (g_Fov_CameraMode == 4)
            limit = 0x2888;
        rise = eye.y - target.y;
        magnitude = rise < 0.0f ? target.y - eye.y : rise;
        if (!(0.0f > rise) || atan2_fixed16(magnitude, stepDistance) < limit) {
            (*pitchDelta) = step;
            CAME_SetEyePosition(&eye);
        }
    
}
}
#endif
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CAME_NoOp_4() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CAME_NoOp_5() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CAME_NoOp_6() {
}
#endif

#endif
