#include "shenmue_dc.h"
#include "s1/task/came_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/motion_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

CharacterIterator g_developerCameraCharacterIterator = SHEN_ZERO;
int32_t g_cameraVerticalInputSign = 1;
uint32_t g_playerCameraBlendFlags = 0;
int32_t g_playerCameraBlendPitchOffset = 0;
int32_t g_playerCameraBlendYawOffset = 0;
int32_t g_playerCameraBlendInputMode = 0;
int16_t g_playerCameraBlendInputY = 0;
int16_t g_playerCameraBlendInputX = 0;
CameraOrbitWork g_playerCameraEyeOrbit = SHEN_ZERO;
CameraOrbitWork g_playerCameraTargetOrbit = SHEN_ZERO;
Vector3 g_playerCameraBlendOffset = SHEN_ZERO;
int32_t g_playerCameraBlendFieldOfView = 0;
int32_t g_playerCameraBlendState = 0;
float g_playerCameraRecoveryScale = 0.0f;
float distanceDampingFactor = 0.0f;
float previousDistanceFactor = 0.0f;
#if SHENMUE_IS_S1
float g_playerCameraPositionBlendRate = 0.0f;
#endif

void RotateAroundYAndTransformWorldCoords(const Vector3 *offset, Vector3 *output, const Vector3 *anchor, int32_t yaw) {
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    njTranslate(nullptr, anchor->x, anchor->y, anchor->z);
    njRotateY(nullptr, yaw);
    njCalcPoint(nullptr, ((Vector3 *)(offset)), output);
    Matrix4x4_Pop(1);
}

void ctrlResetCharaLookAtPositionIfNeeded(int32_t updated) {
    const Vector3 target = SHEN_ZERO;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (!updated && g_ctrl_set_lookat) {
        if (control->ryo)
            SetCharaLookAtPosition(control->ryo, -1, &target, 0);
        g_ctrl_set_lookat = 0;
    }
}

#if SHENMUE_IS_DEMO

int32_t ApplyAnalogStickRotationSmoothing(int32_t angle, int32_t target, int32_t frames) {
    int32_t step = ((int16_t)(((uint32_t)(target)) - ((uint32_t)(angle)))) / frames;
    if (step > 0x444)
        step = 0x444;
    else if (step < -0x444)
        step = -0x444;
    return ((int16_t)(((uint32_t)(angle)) + ((uint32_t)(step))));
}
#endif

float CAME_NormalizeOrbitVector(Vector3 *vector) {
    float distance;
    float squared = vector->y * vector->y;
    squared = SHEN_DC_FMAF(vector->x, vector->x, squared);
    squared = SHEN_DC_FMAF(vector->z, vector->z, squared);
    if (!(squared > 1e-06f))
        return 0.0f;
    distance = squared;
    distance = SHEN_DC_SQRTF(distance);
    vector->x /= distance;
    vector->y /= distance;
    vector->z /= distance;
    return distance;
}

void CAME_RequestPlayerBlend(float x, float y, float z, int32_t inputMode, int32_t yaw, int32_t pitch, int32_t fieldOfView) {
    g_playerCameraBlendState = 1;
    g_playerCameraBlendOffset.x = x;
    g_playerCameraBlendOffset.y = y;
    g_playerCameraBlendOffset.z = z;
    g_playerCameraBlendInputMode = inputMode;
    g_playerCameraBlendYawOffset = yaw;
    g_playerCameraBlendPitchOffset = pitch;
    g_playerCameraBlendFieldOfView = fieldOfView > 0 ? fieldOfView : CAME_GetBaseFieldOfView();
}

void CAME_SetCameraMoveActive(int32_t active) {
    g_animatedCameraFlags = (g_animatedCameraFlags & ~CameraSequenceMoving) | ((((uint32_t)(active)) & 1U) << 28);
}

void CAME_SetCollisionEnabled(int32_t enabled) {
    g_CameraCollisionEnabled = enabled;
}

void CAME_SetSequenceParameters(int32_t count, const void *parameters) {
#if SHENMUE_IS_S1
    memcpy((&g_cameState)->sequenceParameters, parameters, ((uint32_t)(count)) << 2);
    g_cameState.flags |= 2U;
#else
    memcpy(CAME_GetTaskData()->sequenceParameters, parameters, ((uint32_t)(count)) << 2);
    CAME_GetTaskData()->flags |= 2U;
#endif
}

PadCaptureEntry *CAME_GetCombatPad() {
#if SHENMUE_IS_S1
    const FightingMotionWork *work;
#else
    const FightingMotionWorkPrefix *work;
#endif
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (!control->ryo)
        return nullptr;
    work = FGTM_GetWork(control->ryo);
    return work ? work->game->VFMAD_U padCapture : nullptr;
}

void CAME_AddEyeOffset(float x, float y, float z) {
#if SHENMUE_IS_S1
    CameState *const state = &g_cameState;
#else
    CameTaskDataPrefix *const state = CAME_GetTaskData();
#endif
    if (!g_cameraStateWriteDisabled) {
        state->eye.x += x;
        state->eye.y += y;
        state->eye.z += z;
#if SHENMUE_IS_S1
        SetPositionForEntity(&state->eyeNode.node, &state->eye);
#else
        SetPositionForEntity(&state->eyeNode, &state->eye);
#endif
    }
}

int32_t DeveloperCamera_NextCharacter() {
    if (g_developerCameraCharacterIterator.current)
        return CHAR_NextIterator(&g_developerCameraCharacterIterator);
    return CHAR_BeginIterator(&g_developerCameraCharacterIterator, 0);
}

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
    if (!(((uint8_t *)(&g_playerCameraBlendFlags))[3] & 0x80)) {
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

float CAME_GetDirectionAngles(const Vector3 *direction, int32_t *yaw, int32_t *pitch) {
    const float distance = Vector3_CalcMagnitude(direction);
    if (distance > 0.001f) {
#if SHENMUE_IS_S1
        *yaw = -((int16_t)(Shenmue_Atan2Fixed(direction->x, -direction->z)));
#else
        *yaw = -((int16_t)(Shenmue_Atan2DirectFixed(direction->x, -direction->z)));
#endif
        *pitch = ((int16_t)(ArcSinFixed(direction->y / distance)));
    } else {
        *yaw = 0;
        *pitch = 0;
    }
    return distance;
}

int32_t CAME_ShouldApplyDamping() {
    const int32_t mode = CAME_GetDampingMode();
    if (mode == 2) {
        ctrlResetCharaLookAtPositionIfNeeded(ctrlUpdateCameraLookAtVectors());
        return 1;
    }
    if (mode == 1 && g_turnYawOffsetActive > 0) {
        ctrlResetCharaLookAtPositionIfNeeded(ctrlUpdateCameraLookAtVectors());
        return 0;
    }
    ctrlResetCharaLookAtPositionIfNeeded(0);
    return 0;
}

void CAME_SetDistanceDamping(float previous, float distance) {
    previousDistanceFactor = previous;
    distanceDampingFactor = distance;
}

void UpdateCameraDistanceDamping(Character *character, float proximity, float scale) {
    Vector3 position;
    Vector3 eye;
    Vector3 horizontal;
    float vertical;
    float offset;
    float opacity;
    const float minimumCandidate = 1.0f - scale * 10.0f;
    const float minimum = minimumCandidate < 0.0f ? 0.0f : minimumCandidate;
    CHAR_GetPosition(character, &position);
    CAME_GetEyePosition(&eye);
    horizontal.x = position.x - eye.x;
    horizontal.y = 0.0f;
    horizontal.z = position.z - eye.z;
    vertical = (position.y - eye.y) + 1.6999999f;
    offset = -0.45f;

    if (previousDistanceFactor > (Vector3_CalcMagnitude(&horizontal) + offset) / distanceDampingFactor ||
        (Vector3_CalcMagnitude(&horizontal) + offset) / distanceDampingFactor > 1.0f) {
        if (previousDistanceFactor > (Vector3_CalcMagnitude(&horizontal) + offset) / distanceDampingFactor)
            opacity = previousDistanceFactor;
        else
            opacity = 1.0f;
    } else {
        opacity = (Vector3_CalcMagnitude(&horizontal) + offset) / distanceDampingFactor;
    }
    if (vertical > 2.5f || proximity < 0.5f
#if SHENMUE_IS_DEMO
        || g_cameraOverrideFlipDirectionActive
#endif
    )
        opacity = 1.0f;
    if (minimum > opacity)
        opacity = minimum;
    character->renderOpacity = opacity;
}

#if SHENMUE_IS_S1
void CAME_GetAnalogLookOffset(Vector3 *output, float pressure) {
    int32_t baseYaw;
    int32_t yaw = 0;
    int32_t pitch = 0;
    camCtrlBlendCameraAngles(g_playerCameraAngles_0, g_playerCameraAngles_1, pressure, 1.0f, &yaw, &pitch);
    CAME_GetPlayerFacingYaw();
    baseYaw = CAME_GetFollowFacingYaw();
    output->x = -(pressure * CosFixed((pitch * 0x271c) >> 15) * SinFixed(yaw + baseYaw) * 0.19999999f);
    output->z = -(pressure * CosFixed((pitch * 0x271c) >> 15) * CosFixed(yaw + baseYaw) * 0.19999999f);
    output->y = pressure * SinFixed(pitch) * pressure * 0.39999998f;
}
#else
void CAME_GetAnalogLookOffset(Vector3 *output, float pressure) {
    int32_t baseYaw;
    int32_t pitchProduct;
    int32_t verticalAngle;
    int32_t horizontalAngle;
    float scale;
    float horizontal;
    float vertical;
    int32_t yaw = 0;
    int32_t pitch = 0;
    camCtrlBlendCameraAngles(g_playerCameraAngles_0, g_playerCameraAngles_1, pressure, 1.0f, &yaw, &pitch);
    CAME_GetPlayerFacingYaw();
    baseYaw = g_cameraOverrideFlipDirectionActive ? CAME_GetControlYaw() : CAME_GetPlayerFacingYaw();
    pitchProduct = ((int32_t)(((uint32_t)(pitch)) * 0x271cU));
    if (pitchProduct < 0)
        pitchProduct = ((int32_t)(((uint32_t)(pitchProduct)) + 0x7fffU));
    verticalAngle = pitchProduct >> 15;
    horizontalAngle = ((int32_t)(((uint32_t)(yaw)) + ((uint32_t)(baseYaw))));
    scale = 0.19999999f;
    horizontal = pressure * CosFixed(verticalAngle);
    horizontal *= SinFixed(horizontalAngle);
    output->x = -(horizontal * scale);
    horizontal = pressure * CosFixed(verticalAngle);
    horizontal *= CosFixed(horizontalAngle);
    output->z = -(horizontal * scale);
    vertical = pressure * SinFixed(pitch);
    vertical *= pressure;
    output->y = vertical * 0.39999998f;
}
#endif

void CAME_GetSmoothedInputAngles(int16_t *x, int16_t *y) {
    *x = ((int16_t)(g_playerCameraAngles_0));
    *y = ((int16_t)(g_playerCameraAngles_1));
}

void InterpolateAnalogStickValues(CameraOrbitWork *orbit, const Vector3 *anchor, Vector3 *output, float distance) {
    float delta;
    int32_t yaw;
    int32_t pitch;
    orbit->orbit.y = distance;
    delta = distance - orbit->orbit.x;
    if (orbit->interpolationEnabled && (delta < 0.0f ? -delta : delta) > 0.01f) {
        orbit->interpolationState = delta / 10.0f;
        orbit->orbit.y += orbit->interpolationState;
        orbit->orbit.x = orbit->orbit.y;
    } else {
        orbit->orbit.x = orbit->orbit.y;
    }
    if (orbit->interpolationEnabled) {
        orbit->yaw = ApplyAnalogStickRotationSmoothing(orbit->yaw, orbit->targetYaw, 32);
        orbit->pitch = ApplyAnalogStickRotationSmoothing(orbit->pitch, orbit->targetPitch, 32);
    } else {
        orbit->yaw = orbit->targetYaw;
        orbit->pitch = orbit->targetPitch;
    }
    output->x = 0.0f;
    output->y = 0.0f;
    output->z = -orbit->orbit.x;
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    yaw = ((int16_t)(((uint32_t)(orbit->yaw)) + ((uint16_t)(g_cam_input_base_yaw))));
    njRotateY(nullptr, yaw);
    pitch = ((int16_t)(((uint32_t)(orbit->pitch)) + ((uint16_t)(g_cam_input_pitch))));
    njRotateX(nullptr, pitch);
    njCalcPoint(nullptr, output, output);
    Matrix4x4_Pop(1);
    output->x += anchor->x;
    output->y += anchor->y;
    output->z += anchor->z;
}

void camCtrlBlendCameraAngles(int32_t x, int32_t y, float weight, float scale, int32_t *yaw, int32_t *pitch) {
    float inputX;
    int32_t step;
    float pitchStep;
#if SHENMUE_IS_S1
    const float verticalWeight = ((float)(((int16_t)(y)) < 0 ? -((int16_t)(y)) : ((int16_t)(y)))) / 32768.0f;
    const int32_t vertical = ((int32_t)(((uint32_t)(((int16_t)(y)))) * ((uint32_t)(g_cameraVerticalInputSign))));
    int32_t target = (vertical < 0 ? -0x1c71 : 0x31c7) + g_cam_input_pitch;
    if (*pitch) {
        if (vertical < 0)
            target = -0x1c71 - *pitch;
        else
            target = *pitch + 0x31c7;
    }
#else
    const int32_t inputY = ((int16_t)(y));
    const int32_t magnitude = inputY < 0 ? -inputY : inputY;
    const float verticalWeight = ((float)(magnitude)) / 32768.0f;
    const int32_t vertical = ((int32_t)(((uint32_t)(inputY)) * ((uint32_t)(g_cameraVerticalInputSign))));
    const int32_t limit = vertical < 0 ? -0x1c71 : 0x31c7;
    int32_t target = ((int32_t)(((uint32_t)(limit)) + ((uint32_t)(g_cam_input_pitch))));
    if (*pitch) {
        if (vertical < 0)
            target = ((int32_t)(((uint32_t)(limit)) - ((uint32_t)(*pitch))));
        else
            target = ((int32_t)(((uint32_t)(*pitch)) + ((uint32_t)(limit))));
    }
#endif
    inputX = ((float)(((int16_t)(x))));
    step = ((int32_t)(inputX * weight));
    step = ((int32_t)(((uint32_t)(step)) << 14)) >> 15;
    *yaw = ((int32_t)(((float)(*yaw)) - ((float)(step)) * scale));
    step = ((int32_t)((1.0f - weight) * inputX));
    step = ((int32_t)(((uint32_t)(step)) * 0x3555U)) >> 15;
    *yaw = ((int32_t)(((float)(*yaw)) - ((float)(step)) * scale));
    *pitch = ((int32_t)(((float)(*pitch)) * (1.0f - verticalWeight)));
    pitchStep = ((float)(target)) * ((float)(g_cameraVerticalInputSign));
    pitchStep *= verticalWeight;
    *pitch = ((int32_t)(((float)(*pitch)) - pitchStep));
}

int32_t CAME_GetVerticalInputSign() {
    return g_cameraVerticalInputSign;
}

void DeveloperCamera_RetireCharacter(Character *character) {
    if (g_developerCameraCharacterIterator.current == character)
        DeveloperCamera_NextCharacter();
}

void CAME_SetFollowRetractionLimit(float limit) {
    g_CameraRetractionLimit = limit;
}

#endif
