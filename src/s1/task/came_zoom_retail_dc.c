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
