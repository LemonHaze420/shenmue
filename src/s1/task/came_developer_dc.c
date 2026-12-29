#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#define SHENMUE_DEVELOPER_CAMERA_OWNER
#include "s1/task/came_dc.h"
#undef SHENMUE_DEVELOPER_CAMERA_OWNER
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/char_dc.h"
#include "s1/input_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/initialization_dc.h"
#include "s1/motion_dc.h"
#include "s1/legacy_renderer_dc.h"
#include <string.h>
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include <mathf.h>
#define DEVELOPER_CAMERA_CURRENT(iterator) ((&(iterator))->current)
#define DEVELOPER_CAMERA_OFFSET(axis, amount) ((axis) * (amount))
#define DEVELOPER_CAMERA_DOLLY(dst, axis) ((dst) += (axis) * g_developerCameraDolly)
#else
#define DEVELOPER_CAMERA_CURRENT(iterator) ((iterator).current)
#define DEVELOPER_CAMERA_OFFSET(axis, amount) ((amount) * (axis))
#define DEVELOPER_CAMERA_DOLLY(dst, axis) ((dst) = g_developerCameraDolly * (axis) + (dst))
#endif
#define DEVELOPER_CAMERA_CHARACTER DEVELOPER_CAMERA_CURRENT(g_developerCameraCharacterIterator)
#include "s1/builtin_models_dc.h"

#if !MATCHING || (defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1)
float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second);
#endif

void DeveloperCamera_CaptureView() {
    CAME_GetEyePosition(&g_developerCameraSavedView.eye);
    CAME_GetTargetPosition(&g_developerCameraSavedView.target);
    g_developerCameraSavedView.roll = CAME_GetRollAngle();
    g_developerCameraSavedView.fieldOfView = CAME_GetFieldOfView();
#if SHENMUE_IS_S1
    g_developerCameraCapturedYaw = ((int32_t)(Shenmue_Atan2Fixed(
        g_developerCameraSavedView.eye.x - g_developerCameraSavedView.target.x, g_developerCameraSavedView.eye.z - g_developerCameraSavedView.target.z)));
#else
    g_developerCameraCapturedYaw =
        ((int32_t)(ArcTan2Fixed(g_developerCameraSavedView.eye.x - g_developerCameraSavedView.target.x, g_developerCameraSavedView.eye.z - g_developerCameraSavedView.target.z)));
#endif
    switch (g_dCameraState) {
    case 0:
        g_developerCameraEye = g_developerCameraSavedView.eye;
        g_developerCameraTarget = g_developerCameraSavedView.target;
        DeveloperCamera_MakePlayerRelative(&g_developerCameraEye, &g_developerCameraTarget);
        break;
    case 1:
        g_developerCameraEye = g_developerCameraSavedView.eye;
        g_developerCameraTarget = g_developerCameraSavedView.target;
        break;
    default:
        return;
    }
    g_developerCameraPitchStep = g_developerCameraYawStep = 0;
    g_developerCameraDolly = g_developerCameraLift = g_developerCameraStrafe = g_developerCameraPan = 0.0f;
    g_developerCameraMode = 9;
    CHAR_BeginIterator(&g_developerCameraCharacterIterator, 0);
    g_developerCameraGuideMode = 1;
    g_developerCameraSavedSequenceFrame = -1;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#define DEVELOPER_CAMERA_YAW (*yaw)
#else
#define DEVELOPER_CAMERA_YAW rotation.y
#endif
void UpdateDeveloperCameraController() {
    int32_t stickX;
    int32_t stickY;
    uint16_t pressed;
    uint16_t flags;
    int32_t capture = 0;
    int32_t pitchMode;
    Vector3 right;
    Vector3 forward;
    Vector3 axis;
    Vector3 direction;
    Vector3 eye;
    Vector3 target;
    Vector3i rotation;
    Vector3i *orientation;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    int32_t mode;
#endif
#if SHENMUE_IS_S1
    int32_t debugLog;
#endif
    if (g_developerCameraCapturePending) {
        DeveloperCamera_CaptureView();
        g_developerCameraCapturePending = 0;
    }
    flags = g_inputState.slots[0].held;
    pressed = g_inputState.slots[0].pressedPriority;
    stickX = 128 - g_inputState.slots[0].leftStickX;
    if ((stickX < 0 ? -stickX : stickX) < 5)
        stickX = 0;
    stickY = 128 - g_inputState.slots[0].leftStickY;
    if ((stickY < 0 ? -stickY : stickY) < 5)
        stickY = 0;
    if (flags & 4U)
        flags &= 0xfffdU;
    if (!(flags & 6U) && (pressed & 0x200U)) {
        ++g_dCameraState;
        if (g_dCameraState > 2)
            g_dCameraState = 0;
        switch (g_dCameraState) {
        case 0:
            CAME_GetEyePosition(&g_developerCameraEye);
            CAME_GetTargetPosition(&g_developerCameraTarget);
            DeveloperCamera_MakePlayerRelative(&g_developerCameraEye, &g_developerCameraTarget);
#if SHENMUE_IS_S1
            g_developerCameraCapturedYaw =
                ((int32_t)(Shenmue_Atan2Fixed(g_developerCameraEye.x - g_developerCameraTarget.x, g_developerCameraEye.z - g_developerCameraTarget.z)));
#else
            g_developerCameraCapturedYaw =
                ((int32_t)(ArcTan2Fixed(g_developerCameraEye.x - g_developerCameraTarget.x, g_developerCameraEye.z - g_developerCameraTarget.z)));
#endif
            g_developerCameraSavedView.roll = CAME_GetRollAngle();
            g_developerCameraSavedView.fieldOfView = CAME_GetFieldOfView();
            Matrix4x4_Pop(1);
            break;
        case 1:
            g_developerCameraEye = g_developerCameraSavedView.eye;
            g_developerCameraTarget = g_developerCameraSavedView.target;
#if SHENMUE_IS_S1
            g_developerCameraCapturedYaw =
                ((int32_t)(Shenmue_Atan2Fixed(g_developerCameraEye.x - g_developerCameraTarget.x, g_developerCameraEye.z - g_developerCameraTarget.z)));
#else
            g_developerCameraCapturedYaw =
                ((int32_t)(ArcTan2Fixed(g_developerCameraEye.x - g_developerCameraTarget.x, g_developerCameraEye.z - g_developerCameraTarget.z)));
#endif
            break;
        case 2:
            DeveloperCamera_ClearText();
            DeveloperCamera_SetScenarioHidden(0);
            if (g_developerCameraSavedSequenceFrame != -1) {
                AllocSPLI_ForCamera(g_developerCameraSavedSequenceFrame);
                g_developerCameraSavedSequenceFrame = -1;
            }
            break;
        default:
            g_dCameraState = 2;
            break;
        }
    }
#if SHENMUE_IS_S1
    set_debug_text_position(15, 2);
    debugLog = g_bDebugLog;
#endif
    switch (g_dCameraState) {
    case 0:
#if SHENMUE_IS_DEMO
        set_debug_text_position(15, 2);
#else
        if (debugLog)
#endif
            DrawText_Debug("CAM FIXED ");
        break;
    case 1:
#if SHENMUE_IS_DEMO
        set_debug_text_position(15, 2);
#else
        if (debugLog)
#endif
            DrawText_Debug(" CAM FREE ");
        break;
    case 2:
    default:
#if SHENMUE_IS_DEMO
        set_debug_text_position(15, 2);
#else
        if (debugLog)
#endif
            DrawText_Debug("CAM NORMAL");
        return;
    }
    DeveloperCamera_SetScenarioHidden(1);
    direction.x = g_developerCameraEye.x - g_developerCameraTarget.x;
    direction.y = g_developerCameraEye.y - g_developerCameraTarget.y;
    direction.z = g_developerCameraEye.z - g_developerCameraTarget.z;
#if SHENMUE_IS_S1
    g_developerCameraViewYaw = ((int32_t)(Shenmue_Atan2Fixed(direction.x, direction.z)));
#else
    g_developerCameraViewYaw = ((int32_t)(ArcTan2Fixed(direction.x, direction.z)));
#endif
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(g_developerCameraViewYaw);
    axis.x = 1.0f;
    axis.y = 0.0f;
    axis.z = 0.0f;
    Matrix4x4_TransformPoint(&axis, &right);
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    Matrix4x4_TransformPoint(&axis, &forward);
    Matrix4x4_Pop(1);
    if (g_developerCameraGuideHeight > 0.0f)
        g_developerCameraGuideVelocity -= 0.0001f;
    else
        g_developerCameraGuideVelocity += 0.0001f;
    g_developerCameraGuideHeight += g_developerCameraGuideVelocity;
    pitchMode = 0;
    if (!(flags & 6U)) {
        if (pressed & 0x400U) {
            DeveloperCamera_ClearText();
            ++g_developerCameraMode;
            if (g_developerCameraMode > 9)
                g_developerCameraMode = 0;
        }
        if ((flags & 0x1000U) || (flags & 0x2000U)) {
            if (flags & 0x1000U) {
                if (g_developerCameraPitchStep >= 0)
                    g_developerCameraPitchStep = -9;
                else if (g_developerCameraPitchStep > -546)
                    g_developerCameraPitchStep -= 4;
                pitchMode = 1;
            } else {
                if (g_developerCameraPitchStep <= 0)
                    g_developerCameraPitchStep = 9;
                else if (g_developerCameraPitchStep < 546)
                    g_developerCameraPitchStep += 4;
                pitchMode = 2;
            }
            PushUnitMatrix();
            TranslateVector(&g_developerCameraTarget);
            Matrix4x4_RotateAroundY_Wrapper(g_developerCameraCapturedYaw);
            Matrix4x4_RotateAroundX_Wrapper(g_developerCameraPitchStep);
            Matrix4x4_RotateAroundY_Wrapper(-g_developerCameraCapturedYaw);
            Matrix4x4_preTranslate(-g_developerCameraTarget.x, -g_developerCameraTarget.y, -g_developerCameraTarget.z);
            Matrix4x4_TransformPoint(&g_developerCameraEye, &g_developerCameraEye);
            Matrix4x4_Pop(1);
        } else {
            g_developerCameraPitchStep = 0;
        }
        if ((flags & 0x4000U) || (flags & 0x8000U)) {
            if (flags & 0x8000U) {
                if (g_developerCameraYawStep >= 0)
                    g_developerCameraYawStep = -9;
                else if (g_developerCameraYawStep > -546)
                    g_developerCameraYawStep -= 4;
            } else {
                if (g_developerCameraYawStep <= 0)
                    g_developerCameraYawStep = 9;
                else if (g_developerCameraYawStep < 546)
                    g_developerCameraYawStep += 4;
            }
            PushUnitMatrix();
            TranslateVector(&g_developerCameraTarget);
            Matrix4x4_RotateAroundY_Wrapper(g_developerCameraYawStep);
            Matrix4x4_preTranslate(-g_developerCameraTarget.x, -g_developerCameraTarget.y, -g_developerCameraTarget.z);
            Matrix4x4_TransformPoint(&g_developerCameraEye, &g_developerCameraEye);
            Matrix4x4_Pop(1);
        } else {
            g_developerCameraYawStep = 0;
        }
        if ((flags & 0x80U) || (flags & 0x40U)) {
            float length;
            if (flags & 0x40U) {
                if (!(g_developerCameraDolly > 0.0f))
                    g_developerCameraDolly = 0.005f;
                else if (g_developerCameraDolly < 2.0f)
                    g_developerCameraDolly += 0.0025f;
            } else {
                if (!(g_developerCameraDolly < 0.0f))
                    g_developerCameraDolly = -0.005f;
                else if (g_developerCameraDolly > -2.0f)
                    g_developerCameraDolly -= 0.0025f;
            }
            eye = g_developerCameraEye;
            length = Vector3_CalcMagnitude(&direction);
            DEVELOPER_CAMERA_DOLLY(g_developerCameraEye.x, direction.x / length);
            DEVELOPER_CAMERA_DOLLY(g_developerCameraEye.y, direction.y / length);
            DEVELOPER_CAMERA_DOLLY(g_developerCameraEye.z, direction.z / length);
            axis.x = g_developerCameraEye.x - g_developerCameraTarget.x;
            axis.y = g_developerCameraEye.y - g_developerCameraTarget.y;
            axis.z = g_developerCameraEye.z - g_developerCameraTarget.z;
            if (!(Vector3_InnerProduct(&direction, &axis) > 0.0f) || 0.19999999f > Vector3_CalcMagnitude(&axis))
                g_developerCameraEye = eye;
        } else {
            g_developerCameraDolly = 0.0f;
        }
        if (stickX)
            g_developerCameraSelectionAccumulator -= stickX;
        else
            g_developerCameraSelectionAccumulator = 0;
        if (g_developerCameraSelectionAccumulator > 250) {
            g_developerCameraSelectionAccumulator = 0;
            if (g_developerCameraMode >= 1 && g_developerCameraMode < 9)
                DeveloperCamera_NextCharacter();
        } else if (g_developerCameraSelectionAccumulator < -250) {
            g_developerCameraSelectionAccumulator = 0;
            if (g_developerCameraMode >= 1 && g_developerCameraMode < 9)
                DeveloperCamera_PreviousCharacter();
        }
    } else if (flags & 4U) {
        if ((flags & 0x1000U) || (flags & 0x2000U)) {
            if (flags & 0x1000U) {
                if (g_developerCameraPitchStep >= 0)
                    g_developerCameraPitchStep = -9;
                else if (g_developerCameraPitchStep > -546)
                    g_developerCameraPitchStep -= 4;
                pitchMode = 1;
            } else {
                if (g_developerCameraPitchStep <= 0)
                    g_developerCameraPitchStep = 9;
                else if (g_developerCameraPitchStep < 546)
                    g_developerCameraPitchStep += 4;
                pitchMode = 2;
            }
            PushUnitMatrix();
            TranslateVector(&g_developerCameraEye);
            Matrix4x4_RotateAroundY_Wrapper(g_developerCameraCapturedYaw);
            Matrix4x4_RotateAroundX_Wrapper(g_developerCameraPitchStep);
            Matrix4x4_RotateAroundY_Wrapper(-g_developerCameraCapturedYaw);
            Matrix4x4_preTranslate(-g_developerCameraEye.x, -g_developerCameraEye.y, -g_developerCameraEye.z);
            Matrix4x4_TransformPoint(&g_developerCameraTarget, &g_developerCameraTarget);
            Matrix4x4_Pop(1);
        } else {
            g_developerCameraPitchStep = 0;
        }
        if ((flags & 0x4000U) || (flags & 0x8000U)) {
            if (flags & 0x4000U) {
                if (g_developerCameraYawStep <= 0)
                    g_developerCameraYawStep = 9;
                else if (g_developerCameraYawStep < 546)
                    g_developerCameraYawStep += 4;
            } else {
                if (g_developerCameraYawStep >= 0)
                    g_developerCameraYawStep = -9;
                else if (g_developerCameraYawStep > -546)
                    g_developerCameraYawStep -= 4;
            }
            PushUnitMatrix();
            TranslateVector(&g_developerCameraEye);
            Matrix4x4_RotateAroundY_Wrapper(g_developerCameraYawStep);
            Matrix4x4_preTranslate(-g_developerCameraEye.x, -g_developerCameraEye.y, -g_developerCameraEye.z);
            Matrix4x4_TransformPoint(&g_developerCameraTarget, &g_developerCameraTarget);
            Matrix4x4_Pop(1);
        } else {
            g_developerCameraYawStep = 0;
        }
        if ((flags & 0x80U) || (flags & 0x40U)) {
            float length;
            if (flags & 0x40U) {
                if (!(g_developerCameraDolly < 0.0f))
                    g_developerCameraDolly = -0.005f;
                else if (g_developerCameraDolly > -2.0f)
                    g_developerCameraDolly -= 0.0025f;
            } else {
                if (!(g_developerCameraDolly > 0.0f))
                    g_developerCameraDolly = 0.005f;
                else if (g_developerCameraDolly < 2.0f)
                    g_developerCameraDolly += 0.0025f;
            }
#if defined(SHENMUE_S1_SHC)
            target.x = g_developerCameraTarget.x;
            target.y = g_developerCameraTarget.y;
            target.z = g_developerCameraTarget.z;
#else
            target = g_developerCameraTarget;
#endif
            length = Vector3_CalcMagnitude(&direction);
            DEVELOPER_CAMERA_DOLLY(g_developerCameraTarget.x, direction.x / length);
            DEVELOPER_CAMERA_DOLLY(g_developerCameraTarget.y, direction.y / length);
            DEVELOPER_CAMERA_DOLLY(g_developerCameraTarget.z, direction.z / length);
            axis.x = g_developerCameraEye.x - g_developerCameraTarget.x;
            axis.y = g_developerCameraEye.y - g_developerCameraTarget.y;
            axis.z = g_developerCameraEye.z - g_developerCameraTarget.z;
            if (!(Vector3_InnerProduct(&direction, &axis) > 0.0f) || 0.19999999f > Vector3_CalcMagnitude(&axis))
                g_developerCameraTarget = target;
        } else {
            g_developerCameraDolly = 0.0f;
        }
        if (pressed & 0x400U)
            capture = 1;
        if (flags & 0x200U)
            DeveloperCamera_SetScenarioHidden(0);
        g_developerCameraSavedView.roll = ((int16_t)(g_developerCameraSavedView.roll + (((int32_t)(((((float)(stickX)) / 500.0f) * 8192.0f) / 45.0f)) & 0xffff)));
    } else {
        g_developerCameraPitchStep = 0;
        g_developerCameraYawStep = 0;
        g_developerCameraDolly = 0.0f;
        g_developerCameraSelectionAccumulator = 0;
    }
    if (!pitchMode)
        g_developerCameraCapturedYaw = g_developerCameraViewYaw;
    orientation = &rotation;
    if (flags & 2U) {
        if ((flags & 0x1000U) || (flags & 0x2000U)) {
            if (flags & 0x1000U) {
                if (!(g_developerCameraLift > 0.0f))
                    g_developerCameraLift = 0.005f;
                else if (g_developerCameraLift < 2.0f)
                    g_developerCameraLift += 0.0025f;
            } else {
                if (!(g_developerCameraLift < 0.0f))
                    g_developerCameraLift = -0.005f;
                else if (g_developerCameraLift > -2.0f)
                    g_developerCameraLift -= 0.0025f;
            }
            g_developerCameraEye.y += g_developerCameraLift;
            g_developerCameraTarget.y += g_developerCameraLift;
        } else {
            g_developerCameraLift = 0.0f;
        }
        if ((flags & 0x4000U) || (flags & 0x8000U)) {
            if (flags & 0x4000U) {
                if (!(g_developerCameraStrafe < 0.0f))
                    g_developerCameraStrafe = -0.005f;
                else if (g_developerCameraStrafe > -2.0f)
                    g_developerCameraStrafe -= 0.0025f;
            } else {
                if (!(g_developerCameraStrafe > 0.0f))
                    g_developerCameraStrafe = 0.005f;
                else if (g_developerCameraStrafe < 2.0f)
                    g_developerCameraStrafe += 0.0025f;
            }
            g_developerCameraEye.x += DEVELOPER_CAMERA_OFFSET(right.x, g_developerCameraStrafe);
            g_developerCameraEye.y += DEVELOPER_CAMERA_OFFSET(right.y, g_developerCameraStrafe);
            g_developerCameraEye.z += DEVELOPER_CAMERA_OFFSET(right.z, g_developerCameraStrafe);
            g_developerCameraTarget.x += DEVELOPER_CAMERA_OFFSET(right.x, g_developerCameraStrafe);
            g_developerCameraTarget.y += DEVELOPER_CAMERA_OFFSET(right.y, g_developerCameraStrafe);
            g_developerCameraTarget.z += DEVELOPER_CAMERA_OFFSET(right.z, g_developerCameraStrafe);
        } else {
            g_developerCameraStrafe = 0.0f;
        }
        if ((flags & 0x40U) || (flags & 0x80U)) {
            if (flags & 0x40U) {
                if (!(g_developerCameraPan > 0.0f))
                    g_developerCameraPan = 0.005f;
                else if (g_developerCameraPan < 2.0f)
                    g_developerCameraPan += 0.0025f;
            } else {
                if (!(g_developerCameraPan < 0.0f))
                    g_developerCameraPan = -0.005f;
                else if (g_developerCameraPan > -2.0f)
                    g_developerCameraPan -= 0.0025f;
            }
            g_developerCameraEye.x += DEVELOPER_CAMERA_OFFSET(forward.x, g_developerCameraPan);
            g_developerCameraEye.y += DEVELOPER_CAMERA_OFFSET(forward.y, g_developerCameraPan);
            g_developerCameraEye.z += DEVELOPER_CAMERA_OFFSET(forward.z, g_developerCameraPan);
            g_developerCameraTarget.x += DEVELOPER_CAMERA_OFFSET(forward.x, g_developerCameraPan);
            g_developerCameraTarget.y += DEVELOPER_CAMERA_OFFSET(forward.y, g_developerCameraPan);
            g_developerCameraTarget.z += DEVELOPER_CAMERA_OFFSET(forward.z, g_developerCameraPan);
        } else {
            g_developerCameraPan = 0.0f;
        }
        if (pressed & 0x400U) {
            if (++g_developerCameraGuideMode == 3)
                g_developerCameraGuideMode = 0;
        }
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        mode = g_developerCameraMode;
        if ((pressed & 0x200U) && mode >= 1 && mode < 9) {
#else
        if ((pressed & 0x200U) && g_developerCameraMode >= 1 && g_developerCameraMode < 9) {
#endif
            if (DEVELOPER_CAMERA_CHARACTER)
                mtwkGetCharaBonePosition(DEVELOPER_CAMERA_CHARACTER, 5, &g_developerCameraTarget);
            else
                ASEQ_GetBaseTransform(&g_developerCameraTarget, orientation);
            if (!g_dCameraState) {
                eye.x = eye.y = eye.z = 0.0f;
                DeveloperCamera_MakePlayerRelative(&eye, &g_developerCameraTarget);
            }
        }
        g_developerCameraSavedView.fieldOfView =
            ((int16_t)(g_developerCameraSavedView.fieldOfView + (((int32_t)(((((float)(stickY)) / 1000.0f) * 8192.0f) / 45.0f)) & 0xffff)));
    } else {
        g_developerCameraLift = 0.0f;
        g_developerCameraStrafe = 0.0f;
        g_developerCameraPan = 0.0f;
    }
    DeveloperCamera_GetWorldView(&eye, &target);
    SetActiveStack(Temporary2);
    UnitCurrentMatrix();
    Matrix4x4_SetupCameraProjectionMatrix(
        ((int32_t)(((((((float)((int32_t)(ArcTanFixed(tanf((((((float)(g_developerCameraSavedView.fieldOfView)) * 360.0f) / 65536.0f) / 2.0f) / 180.0f * 3.1415f) * 0.75f)))) /
                        10430.378f) * 360.0f) / 3.1415f) * 8192.0f) / 45.0f)) & 0xffff,
        1.3333333f, 0.1f, 200000.0f);
    SetActiveStack(Primary);
    UnitCurrentMatrix();
    CalcCameraTransform(((const Vector4 *)(&eye)), ((const Vector4 *)(&target)), ((int16_t)(-g_developerCameraSavedView.roll)));
    g_developerCameraSavedView.eye = eye;
    g_developerCameraSavedView.target = target;
    Matrix4x4_Push(nullptr);
    switch (g_developerCameraGuideMode) {
    case 0:
        Matrix4x4_preTranslate(target.x, target.y + g_developerCameraGuideHeight, target.z);
        DrawBuiltInModel_int32_t_float(1, 0.5f);
        break;
    case 1:
        Matrix4x4_preTranslate(target.x, target.y, target.z);
        DrawBuiltInModel_int32_t_float(1, 0.5f);
        break;
    }
    Matrix4x4_Pop(1);
    switch (g_developerCameraMode) {
    case 0:
        set_debug_text_position(2, 3);
        DrawText_Debug("%s", kDeveloperCameraModeNames[0]);
        break;
    case 1:
    case 3:
    case 5:
    case 7:
        if (DEVELOPER_CAMERA_CHARACTER) {
            if (g_developerCameraMode == 1 || g_developerCameraMode == 3)
                mtwkGetCharaBonePosition(DEVELOPER_CAMERA_CHARACTER, 5, &axis);
            else
                CHAR_GetPosition(DEVELOPER_CAMERA_CHARACTER, &axis);
        } else {
            ASEQ_GetBaseTransform(&axis, orientation);
        }
        PushUnitMatrix();
        Matrix4x4_preTranslate(-axis.x, -axis.y, -axis.z);
        Matrix4x4_TransformPoint(&eye, &eye);
        Matrix4x4_TransformPoint(&target, &target);
        Matrix4x4_Pop(1);
        set_debug_text_position(2, 3);
        DrawText_Debug("%-13s ID:%s", kDeveloperCameraModeNames[g_developerCameraMode], DeveloperCamera_GetCharacterName(&g_developerCameraCharacterIterator));
        if (g_developerCameraMode == 3 || g_developerCameraMode == 7) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
            int32_t *yaw = &orientation->y;
#endif
            float radius = CalculatePlanarMagnitude(eye.x, eye.z);
#if SHENMUE_IS_S1
            DEVELOPER_CAMERA_YAW = ((int16_t)(-0x4000 - Shenmue_Atan2Fixed(eye.z, eye.x)));
#else
            DEVELOPER_CAMERA_YAW = ((int16_t)(-0x4000 - ArcTan2Fixed(eye.z, eye.x)));
#endif
            eye.z = eye.y;
            eye.x = radius;
            eye.y = ((float)(DEVELOPER_CAMERA_YAW)) / 182.04444f;
            radius = CalculatePlanarMagnitude(target.x, target.z);
#if SHENMUE_IS_S1
            DEVELOPER_CAMERA_YAW = ((int16_t)(-0x4000 - Shenmue_Atan2Fixed(target.z, target.x)));
#else
            DEVELOPER_CAMERA_YAW = ((int16_t)(-0x4000 - ArcTan2Fixed(target.z, target.x)));
#endif
            target.z = target.y;
            target.x = radius;
            target.y = ((float)(DEVELOPER_CAMERA_YAW)) / 182.04444f;
        }
        break;
    case 2:
    case 4:
    case 6:
    case 8:
        if (DEVELOPER_CAMERA_CHARACTER) {
            if (g_developerCameraMode == 2 || g_developerCameraMode == 4)
                mtwkGetCharaBonePosition(DEVELOPER_CAMERA_CHARACTER, 5, &axis);
            else
                CHAR_GetPosition(DEVELOPER_CAMERA_CHARACTER, &axis);
            rotation.x = rotation.z = 0;
            rotation.y = MOTM_GetWorldYaw(DEVELOPER_CAMERA_CHARACTER);
            if ((g_developerCameraMode == 2 || g_developerCameraMode == 4) && MOTM_HasComponent(DEVELOPER_CAMERA_CHARACTER))
                rotation.y = MOTI_GetNodeYaw(5, MOTN_getMOTM(DEVELOPER_CAMERA_CHARACTER));
        } else {
            ASEQ_GetBaseTransform(&axis, orientation);
        }
        PushUnitMatrix();
        Matrix4x4_RotateAroundZ_Wrapper(-rotation.z);
        Matrix4x4_RotateAroundY_Wrapper(-rotation.y);
        Matrix4x4_RotateAroundX_Wrapper(-rotation.x);
        Matrix4x4_preTranslate(-axis.x, -axis.y, -axis.z);
        Matrix4x4_TransformPoint(&eye, &eye);
        Matrix4x4_TransformPoint(&target, &target);
        Matrix4x4_Pop(1);
        set_debug_text_position(2, 3);
        DrawText_Debug("%-13s ID:%s", kDeveloperCameraModeNames[g_developerCameraMode], DeveloperCamera_GetCharacterName(&g_developerCameraCharacterIterator));
        if (g_developerCameraMode == 4 || g_developerCameraMode == 8) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
            int32_t *yaw = &orientation->y;
#endif
            float radius = CalculatePlanarMagnitude(eye.x, eye.z);
#if SHENMUE_IS_S1
            DEVELOPER_CAMERA_YAW = ((int16_t)(-0x4000 - Shenmue_Atan2Fixed(eye.z, eye.x)));
#else
            DEVELOPER_CAMERA_YAW = ((int16_t)(-0x4000 - ArcTan2Fixed(eye.z, eye.x)));
#endif
            eye.z = eye.y;
            eye.x = radius;
            eye.y = ((float)(DEVELOPER_CAMERA_YAW)) / 182.04444f;
            radius = CalculatePlanarMagnitude(target.x, target.z);
#if SHENMUE_IS_S1
            DEVELOPER_CAMERA_YAW = ((int16_t)(-0x4000 - Shenmue_Atan2Fixed(target.z, target.x)));
#else
            DEVELOPER_CAMERA_YAW = ((int16_t)(-0x4000 - ArcTan2Fixed(target.z, target.x)));
#endif
            target.z = target.y;
            target.x = radius;
            target.y = ((float)(DEVELOPER_CAMERA_YAW)) / 182.04444f;
        }
        break;
    }
    if (g_developerCameraMode != 9) {
        set_debug_text_position(2, 4);
        DrawText_Debug("CAM :");
        set_debug_text_position(2, 5);
        DrawText_Debug("%3.4f", eye.x);
        set_debug_text_position(2, 6);
        DrawText_Debug("%3.4f", eye.y);
        set_debug_text_position(2, 7);
        DrawText_Debug("%3.4f", eye.z);
        set_debug_text_position(2, 8);
        DrawText_Debug("TAR :");
        set_debug_text_position(2, 9);
        DrawText_Debug("%3.4f", target.x);
        set_debug_text_position(2, 10);
        DrawText_Debug("%3.4f", target.y);
        set_debug_text_position(2, 11);
        DrawText_Debug("%3.4f", target.z);
        set_debug_text_position(2, 12);
        DrawText_Debug("ZANG :");
        set_debug_text_position(2, 13);
        DrawText_Debug("%3.5f", ((float)(g_developerCameraSavedView.roll)) / 182.04444f);
        set_debug_text_position(2, 14);
        DrawText_Debug("PERS :");
        set_debug_text_position(2, 15);
        DrawText_Debug("%3.5f", ((float)(g_developerCameraSavedView.fieldOfView)) / 182.04444f);
    }
    if (capture)
        DeveloperCamera_CaptureNullsub(g_developerCameraMode, &eye, &target, g_developerCameraSavedView.roll, g_developerCameraSavedView.fieldOfView);
}
#undef DEVELOPER_CAMERA_YAW

void DeveloperCamera_MakePlayerRelative(Vector3 *eye, Vector3 *target) {
    Vector3 playerPosition;
    PushUnitMatrix();
    CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &playerPosition);
    Matrix4x4_preTranslate(-playerPosition.x, -playerPosition.y, -playerPosition.z);
    Matrix4x4_TransformPoint(eye, eye);
    Matrix4x4_TransformPoint(target, target);
    Matrix4x4_Pop(1);
}

void DeveloperCamera_GetWorldView(Vector3 *eye, Vector3 *target) {
    if (!g_dCameraState) {
        Vector3 playerPosition;
        CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &playerPosition);
#if defined(SHENMUE_S1_SHC)
        PushUnitMatrix();
        TranslateVector(&playerPosition);
#else
        Matrix4x4_Push(nullptr);
        njUnitMatrix(nullptr);
        njTranslate(nullptr, playerPosition.x, playerPosition.y, playerPosition.z);
#endif
        Matrix4x4_TransformPoint(&g_developerCameraEye, eye);
        Matrix4x4_TransformPoint(&g_developerCameraTarget, target);
        Matrix4x4_Pop(1);
    } else {
        *eye = g_developerCameraEye;
        *target = g_developerCameraTarget;
    }
}

void DeveloperCamera_ClearText() {
    int32_t row;
    for (row = 3; row <= 15; ++row) {
        set_debug_text_position(2, row);
        DrawText_Debug("                    ");
    }
    for (row = 21; row <= 25; ++row) {
        set_debug_text_position(0, row);
        DrawText_Debug("                                          ");
    }
}

int32_t DeveloperCamera_NextCharacter() {
    if (DEVELOPER_CAMERA_CHARACTER)
        return CHAR_NextIterator(&g_developerCameraCharacterIterator);
    return CHAR_BeginIterator(&g_developerCameraCharacterIterator, 0);
}

void DeveloperCamera_PreviousCharacter() {
    CharacterIterator previous;
    CharacterIterator current;
    if (!CHAR_BeginIterator(&previous, 0)) {
        g_developerCameraCharacterIterator = previous;
        return;
    }
    if (DEVELOPER_CAMERA_CURRENT(previous) == DEVELOPER_CAMERA_CHARACTER) {
        while (CHAR_NextIterator(&g_developerCameraCharacterIterator))
            ;
        return;
    }
    current = previous;
    while (CHAR_NextIterator(&current)) {
        if (DEVELOPER_CAMERA_CURRENT(current) == DEVELOPER_CAMERA_CHARACTER)
            break;
        previous = current;
    }
    g_developerCameraCharacterIterator = previous;
}

#if SHENMUE_IS_DEMO
void DeveloperCamera_NoOp_0() {
}
#endif

const char *DeveloperCamera_GetCharacterName(const CharacterIterator *iterator) {
    uint32_t name;
    Character *current;
    if (!(current = iterator->current)) {
#if defined(SHENMUE_S1_SHC)
        strcpy(g_developerCameraCharacterName, "POS ");
#else
        const char *source = "POS ";
        char *output = g_developerCameraCharacterName;
        *output++ = *source++;
        *output++ = *source++;
        *output++ = *source++;
        *output++ = *source++;
        *output++ = *source++;
#endif
    } else {
        const char *source = ((const char *)(&name));
        *((uint32_t *)(source)) = SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, *(&current));
        g_developerCameraCharacterName[0] = source[0];
        g_developerCameraCharacterName[1] = source[1];
        g_developerCameraCharacterName[2] = source[2];
        g_developerCameraCharacterName[3] = source[3];
        g_developerCameraCharacterName[4] = 0;
    }
    return g_developerCameraCharacterName;
}

void DeveloperCamera_SetScenarioHidden(int32_t hidden) {
    const MapControlData *control;
#if SHENMUE_IS_S1
    ForEachCewpEntityApplyCallback(hidden ? 0 : 1, CHAR_SetVisibilityEnabled, 0);
#else
    ForEachCewpEntityApplyCallback(hidden ? 0 : 1, SetCharacterVisibility, 0);
#endif
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (hidden)
        HLib_DelayTask(control->scenarioTask, 0);
    else
        SetMainCallbackToInitForCleanup(control->scenarioTask);
}

int32_t DeveloperCamera_BlocksGameCamera() {
    const int32_t enabled = g_developerCameraEnabled;
    return enabled && g_dCameraState != 2 ? 1 : 0;
}

int32_t IsDeveloperCameraEnabled() {
    return g_developerCameraEnabled;
}

void DeveloperCamera_SetEnabled(int32_t enabled) {
    g_developerCameraEnabled = enabled;
    if (!enabled) {
        DeveloperCamera_SetScenarioHidden(0);
        return;
    }
    g_dCameraState = 0;
    g_developerCameraCapturePending = 1;
}

void DeveloperCamera_GetSavedEye(Vector3 *eye) {
    *eye = g_developerCameraSavedView.eye;
}

void DeveloperCamera_GetSavedTarget(Vector3 *target) {
    *target = g_developerCameraSavedView.target;
}

int32_t DeveloperCamera_GetSavedRoll() {
    return g_developerCameraSavedView.roll;
}

int32_t DeveloperCamera_GetSavedFieldOfView() {
    return g_developerCameraSavedView.fieldOfView;
}
#endif
