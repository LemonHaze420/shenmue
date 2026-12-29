#include "shenmue_dc.h"
#include "s1/task/came_dc.h"
#if !defined(SHENMUE_S1_SHC)
#include "platform/dc/sdk_dc.h"
#endif

#if defined(SHENMUE_S1_SHC)
#include "s1/task/ctrl_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/motion_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

uint32_t g_playerCameraBlendFlags = 0;
int16_t g_playerCameraBlendInputY = 0;
int16_t g_playerCameraBlendInputX = 0;
CameraOrbitWork g_playerCameraEyeOrbit = SHEN_ZERO;
CameraOrbitWork g_playerCameraTargetOrbit = SHEN_ZERO;

static struct PlayerCameraBlend g_playerCameraBlend = SHEN_ZERO;
#define g_playerCameraBlendOffset g_playerCameraBlend.offset
#define g_playerCameraBlendInputMode g_playerCameraBlend.inputMode
#define g_playerCameraBlendYawOffset g_playerCameraBlend.yaw
#define g_playerCameraBlendPitchOffset g_playerCameraBlend.pitch
#define g_playerCameraBlendFieldOfView g_playerCameraBlend.fieldOfView
int32_t g_playerCameraBlendState = 0;
float g_playerCameraRecoveryScale = 0.0f;
#if SHENMUE_IS_S1
float g_playerCameraPositionBlendRate = 0.0f;
#endif

#endif

void CAME_UpdatePlayerBlendAngles(float pressure) {
    int32_t yaw;
    int32_t pitch;
    CAME_SetCameraMoveActive(1);
    yaw = 0;
    pitch = 0;
    if (g_playerCameraBlendState == 1) {
        yaw = ((int32_t)(0U - ((uint32_t)(g_playerCameraBlendYawOffset))));
        pitch = ((int32_t)(0U - ((uint32_t)(g_playerCameraBlendPitchOffset))));
        if (g_playerCameraBlendInputMode == 1) {
            g_playerCameraBlendInputX = 0;
            g_playerCameraBlendInputY = 0;
        }
    }
#if SHENMUE_IS_DEMO
    camCtrlBlendCameraAngles(g_playerCameraBlendInputX, g_playerCameraBlendInputY, pressure, 0.39999998f, &yaw, &pitch);
#else
    (void)pressure;
#endif
    g_playerCameraEyeOrbit.targetYaw = yaw;
    g_playerCameraEyeOrbit.targetPitch = pitch;
    g_playerCameraTargetOrbit.targetYaw = yaw;
    g_playerCameraTargetOrbit.targetPitch = pitch;
}

#if SHENMUE_IS_S1

void CAME_SetPlayerPositionBlendRate(float rate) {
    g_playerCameraPositionBlendRate = rate;
}

#endif

void FallbackCameraUpdate() {
    Vector3 direction;
    Vector3 eye;
    Vector3 target;
    Vector3 offset;
    float targetDistance;
    float eyeDistance;
    int32_t yawMagnitude;
#if SHENMUE_IS_S1
    g_playerCameraPositionBlendRate = 0.25f;
#endif
    ((uint8_t *)(&g_playerCameraBlendFlags))[3] &= 0x7f;
    ((uint8_t *)(&g_playerCameraBlendFlags))[3] |= 0x40;
    g_playerCameraState.owner = nullptr;
    g_playerCameraBlendState = 0;
    g_playerCameraBlendOffset.x = 0.0f;
    g_playerCameraBlendOffset.y = 0.0f;
    g_playerCameraBlendOffset.z = 0.0f;
#if SHENMUE_IS_S1
    g_playerCameraBlendFieldOfView = CAME_GetBaseFieldOfView();
#else
    g_playerCameraBlendFieldOfView = CAME_GetFieldOfView();
#endif
    if (!CAME_UpdatePlayerState(&g_playerCameraState))
        return;
#if SHENMUE_IS_S1
    g_playerCameraRecoveryScale = 0.099999994f;
#else
    g_playerCameraRecoveryScale = 0.29999998f;
#endif
    g_cam_input_base_yaw = g_playerCameraState.yaw;
    g_cam_input_pitch = 0;
    (&GCameraPos)->x = g_playerCameraState.position.x;
    (&GCameraPos)->y = g_playerCameraState.headAnchor.y;
    (&GCameraPos)->z = g_playerCameraState.position.z;
    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    (&offset)->x = (&eye)->x - (&GCameraPos)->x;
    (&offset)->y = (&eye)->y - (&GCameraPos)->y;
    (&offset)->z = (&eye)->z - (&GCameraPos)->z;
    if (Vector3_CalcMagnitude(&offset) > 30.0f)
        g_playerCameraRecoveryScale = 1.0f;
    (&direction)->x = (&target)->x - (&eye)->x;
    (&direction)->y = (&target)->y - (&eye)->y;
    (&direction)->z = (&target)->z - (&eye)->z;
    Vector3_NormalizeInPlace(&direction);
    target.x = SHEN_DC_FMAF(5.0f, direction.x, eye.x);
    target.y = SHEN_DC_FMAF(5.0f, direction.y, eye.y);
    target.z = SHEN_DC_FMAF(5.0f, direction.z, eye.z);
    (&direction)->x = (&target)->x - (&GCameraPos)->x;
    (&direction)->y = (&target)->y - (&GCameraPos)->y;
    (&direction)->z = (&target)->z - (&GCameraPos)->z;
    g_playerCameraTargetOrbit.interpolationEnabled = 1;
    targetDistance = CAME_GetDirectionAngles(&direction, &g_playerCameraTargetOrbit.yaw, &g_playerCameraTargetOrbit.pitch);
    g_playerCameraTargetOrbit.orbit.y = targetDistance;
    g_playerCameraTargetOrbit.orbit.x = targetDistance;
    g_playerCameraTargetOrbit.yaw = ((int16_t)(((uint32_t)(g_playerCameraTargetOrbit.yaw)) - ((uint32_t)(g_cam_input_base_yaw))));
    g_playerCameraTargetOrbit.pitch = ((int16_t)(((uint32_t)(g_playerCameraTargetOrbit.pitch)) - ((uint32_t)(g_cam_input_pitch))));
#if SHENMUE_IS_S1
    g_playerCameraTargetOrbit.yaw = 0;
    if (((float)(((int16_t)(g_playerCameraTargetOrbit.pitch)))) / 182.04443f < -16.0f)
        g_playerCameraTargetOrbit.pitch = 0xf4a0;
#endif
    g_playerCameraTargetOrbit.targetYaw = g_playerCameraTargetOrbit.yaw;
    g_playerCameraTargetOrbit.targetPitch = g_playerCameraTargetOrbit.pitch;
    g_playerCameraTargetOrbit.interpolationState = 0.0f;
    (&direction)->x = (&eye)->x - (&GCameraPos)->x;
    (&direction)->y = (&eye)->y - (&GCameraPos)->y;
    (&direction)->z = (&eye)->z - (&GCameraPos)->z;
    g_playerCameraEyeOrbit.interpolationEnabled = 1;
    eyeDistance = CAME_GetDirectionAngles(&direction, &g_playerCameraEyeOrbit.yaw, &g_playerCameraEyeOrbit.pitch);
    g_playerCameraEyeOrbit.orbit.y = eyeDistance;
    g_playerCameraEyeOrbit.orbit.x = eyeDistance;
    g_playerCameraEyeOrbit.yaw = ((int16_t)(((uint32_t)(g_playerCameraEyeOrbit.yaw)) - ((uint32_t)(g_cam_input_base_yaw))));
    g_playerCameraEyeOrbit.pitch = ((int16_t)(((uint32_t)(g_playerCameraEyeOrbit.pitch)) - ((uint32_t)(g_cam_input_pitch))));
    g_playerCameraEyeOrbit.targetYaw = g_playerCameraEyeOrbit.yaw;
    g_playerCameraEyeOrbit.targetPitch = g_playerCameraEyeOrbit.pitch;
    yawMagnitude = g_playerCameraEyeOrbit.yaw < 0 ? -g_playerCameraEyeOrbit.yaw : g_playerCameraEyeOrbit.yaw;
    if (yawMagnitude > 0x4000) {
        g_playerCameraEyeOrbit.yaw = ((int16_t)(((uint32_t)(g_playerCameraEyeOrbit.yaw)) - 0x8000U));
        g_playerCameraEyeOrbit.pitch = -g_playerCameraEyeOrbit.pitch;
        g_playerCameraEyeOrbit.targetYaw = g_playerCameraEyeOrbit.yaw;
        g_playerCameraEyeOrbit.targetPitch = g_playerCameraEyeOrbit.pitch;
        g_playerCameraEyeOrbit.orbit.y = -g_playerCameraEyeOrbit.orbit.y;
    }
    g_playerCameraEyeOrbit.interpolationState = 0.0f;
    ((uint8_t *)(&g_playerCameraBlendFlags))[3] |= 0x80;
    CAME_SetDistanceDamping(0.0f, 0.8f);
#if SHENMUE_IS_DEMO
    CAME_SetFieldOfView(CAME_GetFieldOfView());
#endif
    CAME_SetOverrideActive(0);
}

void CAME_UpdatePlayerBlendVisibility() {
    Vector3 eye;
    float x;
    float z;
    float radius;
    float magnitude;
    float threshold;
    if (!g_playerCameraState.owner)
        return;
    ((uint8_t *)(&g_playerCameraBlendFlags))[3] |= 0x40;

    CAME_GetEyePosition(&eye);
    x = eye.x - g_playerCameraState.position.x;
    z = eye.z - g_playerCameraState.position.z;
    radius = g_playerCameraEyeOrbit.orbit.y;
    magnitude = radius < 0.0f ? -radius : radius;
    threshold = 0.24f;
    if (magnitude < threshold) {
        ((uint8_t *)(&g_playerCameraBlendFlags))[3] &= 0xbf;
    } else {
        float distanceSquared = z * z;
        distanceSquared = SHEN_DC_FMAF(x, x, distanceSquared);
        if (distanceSquared < threshold)
            ((uint8_t *)(&g_playerCameraBlendFlags))[3] &= 0xbf;
    }
    if (((uint8_t *)(&g_playerCameraBlendFlags))[3] & 0x40) {
        CHAR_SetMotionFlags(g_playerCameraState.owner, 3, 1);
        CAME_SetDistanceDamping(0.0f, 0.8f);
        UpdateCameraDistanceDamping(g_playerCameraState.owner, 1.0f, 1.0f);
        CHAR_SetForcedVisibilityCheck(g_playerCameraState.owner, 0);
    } else {
        CAME_SetDistanceDamping(0.0f, 0.8f);
        UpdateCameraDistanceDamping(g_playerCameraState.owner, 1.0f, 1.0f);
        CHAR_SetMotionFlags(g_playerCameraState.owner, 3, 0);
        CHAR_SetForcedVisibilityCheck(g_playerCameraState.owner, 1);
    }
}

void UpdateCameraPositionAndRotation() {
#if SHENMUE_IS_DEMO
    Vector3 eye;
#endif
#if SHENMUE_IS_DEMO
    Vector3 target;
#endif
#if SHENMUE_IS_S1
    Vector3 newEye;
    Vector3 newTarget;
#endif
    Vector3 anchor;
    float difference;
    float magnitude;
#if SHENMUE_IS_S1
    float catchupScale;
#endif
    float horizontalStep;
    float verticalStep;
#if !SHENMUE_IS_S1
    Vector3 newEye;
    Vector3 newTarget;
#endif
#if SHENMUE_IS_DEMO
    Vector3 blendedEye;
#endif
#if SHENMUE_IS_DEMO
    Vector3 blendedTarget;
#endif
    const float pressure = CAME_UpdateAnalogPressure(0);
     float half;

#if SHENMUE_IS_DEMO
    if (!(g_playerCameraBlendFlags & 0x80000000U)) {
        FallbackCameraUpdate();
        if (!(g_playerCameraBlendFlags & 0x80000000U))
            return;
    }
#else
    if (!(((const int8_t *)&g_playerCameraBlendFlags)[3] & 0x80)) {
        FallbackCameraUpdate();
        return;
    }
#endif
    if (!CAME_UpdatePlayerState(&g_playerCameraState))
        return;
#if SHENMUE_IS_DEMO

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
#endif
    g_playerCameraRecoveryScale += 0.01f;
    if (!(1.0f > g_playerCameraRecoveryScale))
        g_playerCameraRecoveryScale = 1.0f;
    CAME_UpdatePlayerBlendVisibility();
    g_cam_input_base_yaw = ApplyAnalogStickRotationSmoothing(g_cam_input_base_yaw, g_playerCameraState.yaw, 6);
    g_cam_input_pitch = ApplyAnalogStickRotationSmoothing(g_cam_input_pitch, 0, 6);
    anchor.x = g_playerCameraState.position.x;
    anchor.y = g_playerCameraState.headAnchor.y;
    anchor.z = g_playerCameraState.position.z;
    CAME_GetSmoothedInputAngles(&g_playerCameraBlendInputX, &g_playerCameraBlendInputY);
    if (!g_playerCameraBlendState) {
        Vector3 offset;
        CAME_GetAnalogLookOffset(&offset, pressure);
        anchor.x += offset.x;
        anchor.y += offset.y;
        anchor.z += offset.z;
    }
    if (g_playerCameraBlendState == 1) {
#if SHENMUE_IS_S1
        anchor.x += -(g_playerCameraBlendOffset.z * SinFixed(g_playerCameraState.yaw)) + CosFixed(g_playerCameraState.yaw) * g_playerCameraBlendOffset.x;
        anchor.y += g_playerCameraBlendOffset.y;
        anchor.z += -(g_playerCameraBlendOffset.z * CosFixed(g_playerCameraState.yaw)) - g_playerCameraBlendOffset.x * SinFixed(g_playerCameraState.yaw);
#else
        float cosineZ;
        float z;
        float sineZ;
        const float sine = SinFixed(g_playerCameraState.yaw);
        float x = -(g_playerCameraBlendOffset.z * sine);
        const float cosine = CosFixed(g_playerCameraState.yaw);
        const float localX = g_playerCameraBlendOffset.x;
        x = SHEN_DC_FMAF(cosine, localX, x);
        anchor.x += x;
        anchor.y += g_playerCameraBlendOffset.y;
        cosineZ = CosFixed(g_playerCameraState.yaw);
        z = -(g_playerCameraBlendOffset.z * cosineZ);
        sineZ = SinFixed(g_playerCameraState.yaw);
        z -= g_playerCameraBlendOffset.x * sineZ;
        anchor.z += z;
#endif
    }
#if SHENMUE_IS_S1
    CAME_SetFieldOfView(((int16_t)(((int32_t)(((float)(CAME_GetFieldOfView())) +
        0.074999996f * ((float)(((int16_t)(((uint32_t)(g_playerCameraBlendFieldOfView)) - ((uint32_t)(CAME_GetFieldOfView())))))))))));
#else
    CAME_SetFieldOfView(g_playerCameraBlendFieldOfView);
#endif
    difference = anchor.x - GCameraPos.x;
    magnitude = difference < 0.0f ? GCameraPos.x - anchor.x : difference;
#if SHENMUE_IS_S1
    catchupScale = 2.0f;
#else
    half = 0.5f;
#endif
    if (magnitude > 10.0f) {
#if SHENMUE_IS_S1
        GCameraPos.x = SHEN_DC_FMAF(catchupScale, (anchor.x - GCameraPos.x) * g_playerCameraPositionBlendRate, GCameraPos.x);
#else
        GCameraPos.x = SHEN_DC_FMAF(half, difference, GCameraPos.x);
#endif
    }
    difference = anchor.z - GCameraPos.z;
    magnitude = difference < 0.0f ? GCameraPos.z - anchor.z : difference;
    if (magnitude > 10.0f) {
#if SHENMUE_IS_S1
        GCameraPos.z = SHEN_DC_FMAF(catchupScale, (anchor.z - GCameraPos.z) * g_playerCameraPositionBlendRate, GCameraPos.z);
#else
        GCameraPos.z = SHEN_DC_FMAF(half, difference, GCameraPos.z);
#endif
    }
#if SHENMUE_IS_S1
    horizontalStep = g_playerCameraPositionBlendRate;
#else
    horizontalStep = 0.25f;
#endif
    difference = anchor.x - GCameraPos.x;
    GCameraPos.x = SHEN_DC_FMAF(horizontalStep, difference, GCameraPos.x);
    difference = anchor.z - GCameraPos.z;
    GCameraPos.z = SHEN_DC_FMAF(horizontalStep, difference, GCameraPos.z);
    verticalStep = 0.099999995f;
    difference = anchor.y - GCameraPos.y;
    GCameraPos.y = SHEN_DC_FMAF(verticalStep, difference, GCameraPos.y);
    CAME_UpdatePlayerBlendAngles(pressure);

    InterpolateAnalogStickValues(&g_playerCameraEyeOrbit, &GCameraPos, &newEye, 0.0f);
    InterpolateAnalogStickValues(&g_playerCameraTargetOrbit, &GCameraPos, &newTarget, 1.0f);
#if SHENMUE_IS_DEMO

    CAME_BlendVectors(&blendedEye, &eye, &newEye, g_playerCameraRecoveryScale);
    CAME_BlendVectors(&blendedTarget, &target, &newTarget, g_playerCameraRecoveryScale);
    CAME_SetEyePosition(&blendedEye);
    CAME_SetTargetPosition(&blendedTarget);
#else
    CAME_SetEyePosition(&newEye);
    CAME_SetTargetPosition(&newTarget);
#endif
    CAME_SetDistanceDamping(0.0f, 0.8f);
    UpdateCameraDistanceDamping(g_playerCameraState.owner, 1.0f, 1.0f);
#if SHENMUE_IS_S1
    g_playerCameraBlendFieldOfView = CAME_GetBaseFieldOfView();
#else
    g_playerCameraBlendFieldOfView = CAME_GetFieldOfView();
#endif
    g_playerCameraBlendState = 0;
#if SHENMUE_IS_DEMO
    CAME_SetPlayerControlForDistance(CAME_UpdateAnalogPressure(2));
#endif
}

void CAME_RequestPlayerBlend(float x, float y, float z, int32_t inputMode, int32_t yaw, int32_t pitch, int32_t fieldOfView) {
    g_playerCameraBlendState = 1;
    g_playerCameraBlendOffset.x = x;
    g_playerCameraBlendOffset.y = y;
    g_playerCameraBlendOffset.z = z;
    g_playerCameraBlendInputMode = inputMode;
    g_playerCameraBlendYawOffset = yaw;
    g_playerCameraBlendPitchOffset = pitch;
    if (fieldOfView > 0)
        g_playerCameraBlendFieldOfView = fieldOfView;
    else
        g_playerCameraBlendFieldOfView = CAME_GetBaseFieldOfView();
}
