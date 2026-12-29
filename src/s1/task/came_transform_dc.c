#include "shenmue_dc.h"
#include "s1/task/came_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/motion_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include <mathf.h>
#endif
#include <string.h>

CharacterIterator g_developerCameraCharacterIterator = SHEN_ZERO;
int32_t g_cameraVerticalInputSign = 1;
#if !defined(SHENMUE_S1_SHC)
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
#endif
float distanceDampingFactor = 0.0f;
float previousDistanceFactor = 0.0f;
#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
float g_playerCameraPositionBlendRate = 0.0f;
#endif

void RotateAroundYAndTransformWorldCoords(const Vector3 *offset, Vector3 *output, const Vector3 *anchor, int32_t yaw) {
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    TranslateCurrent(anchor->x, anchor->y, anchor->z);
    RotateCurrentY(yaw);
    TransformCurrentPoint(((Vector3 *)(offset)), output);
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
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    float squared = vector->x * vector->x + vector->y * vector->y + vector->z * vector->z;
    if (squared > 1e-06f) {
        distance = SHEN_DC_SQRTF(squared);
        vector->x /= distance;
        vector->y /= distance;
        vector->z /= distance;
        return distance;
    }
    return 0.0f;
#else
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
#endif
}

void CAME_SetCameraMoveActive(int32_t active) {
    g_animatedCameraFlags = (g_animatedCameraFlags & ~CameraSequenceMoving) | ((((uint32_t)(active)) & 1U) << 28);
}

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO
void CAME_SetCollisionEnabled(int32_t enabled) {
    g_CameraCollisionEnabled = enabled;
}
#endif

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

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/task/came_direction_angles_dc.inc"
#endif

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

#if SHENMUE_IS_DEMO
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
    RotateCurrentY(yaw);
    pitch = ((int16_t)(((uint32_t)(orbit->pitch)) + ((uint16_t)(g_cam_input_pitch))));
    RotateCurrentX(pitch);
    TransformCurrentPoint(output, output);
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
