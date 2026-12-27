#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/input_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

CameraPlayerState g_playerCameraState = SHEN_ZERO;
int32_t g_lookAroundEnabled = 0;
int32_t g_lookAroundAuthorEnabled = 0;
int32_t g_lookAroundAuthorActive = 0;
int32_t g_camera_rot_step_lock = 0;
int32_t useAnalogInput = 0;
uint8_t rawAnalogInputValue = 0;
int16_t g_curr_look_around_frms = 0;
int32_t g_lookAroundYawLimit = 0;
int32_t g_lookAroundPitchLimit = 0;
int32_t g_ctrlLookAtEnabled = 0;
int32_t g_ctrl_set_lookat = 0;
float g_lookAroundCameraBias = 0.0f;
int32_t g_turnYawOffsetActive = 0;
float g_curr_look_around_factor = 0.0f;
int32_t g_turnYawOffsetFromAccum = 0;
Vector3 g_lookAroundHeadAnchor = SHEN_ZERO;
int32_t g_ctrlLookAtYaw = 0;
int32_t g_ctrlLookAtPitch = 0;
int32_t g_ctrlLookAtAppliedYaw = 0;
int32_t g_ctrlLookAtAppliedPitch = 0;
Vector3 g_ctrlLookAtPoint = SHEN_ZERO;

int32_t CAME_GetPlayerFacingYaw() {
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!ryo)
        return 0;
    if (!ShouldRun())
        return (int16_t)charaGetWorldYaw(ryo);
    switch (GetPlayerAnimationState()) {
    case 1:
    case 4:
    case 10:
    case 11:
        return (int16_t)MOTM_GetWorldYaw(ryo);
    default:
        return (int16_t)charaGetWorldYaw(ryo);
    }
}

int32_t ApplyAnalogStickRotationSmoothing(int32_t angle, int32_t target, int32_t frames) {
    int32_t step = ((int16_t)(((uint32_t)(target)) - ((uint32_t)(angle)))) / frames;
    if ((step < 0 ? -step : step) > 0x444)
        step = (step == 0 ? 0 : step > 0 ? 1 : -1) * 0x444;
    return ((int16_t)(((uint32_t)(angle)) + ((uint32_t)(step))));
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
        state->motionDelta.x = (&position)->x - state->position.x;
        state->motionDelta.y = (&position)->y - state->position.y;
        state->motionDelta.z = (&position)->z - state->position.z;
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
        state->node = state->node->child;
    return 1;
}

void ctrlSeedLookAtFromHeadAngles() {
    const MotionInformationWork *const motion = MOTN_getMOTM(g_playerCameraState.owner);
    if (motion) {
        g_ctrlLookAtYaw = -motion->headLookCurrentYaw;
        g_ctrlLookAtPitch = -motion->lookAtState;
        g_ctrl_set_lookat = 1;
    }
}

int32_t ctrlUpdateCameraLookAtVectors() {
    float speedWeight;
    int32_t pitchBias;
    int32_t yawInput;
    int32_t yawBase;
    int32_t pitchInput;
    int32_t yawDifference;
    Vector3 point;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    g_playerCameraState.owner = control->ryo;
    if (!g_ctrlLookAtEnabled || CAME_IsLookAroundPoseBlocked() || !g_playerCameraState.owner || !CAME_CanUseLookAround())
        return 0;
    if (!g_ctrl_set_lookat)
        ctrlSeedLookAtFromHeadAngles();
    mtwkGetCharaBonePosition(g_playerCameraState.owner, 0x2f, &g_lookAroundHeadAnchor);
    if (!((CameraAnimatedFlagBits *)&g_animatedCameraFlags)->headAnchorRaw)
        g_lookAroundHeadAnchor.y += kLookAroundHeadHeightOffset;
    speedWeight = VECTOR3_MAGNITUDE(g_playerCameraState.motionDelta) / 0.22999999f;
    if (speedWeight > 1.0f)
        speedWeight = 1.0f;
    else if (0.0f > speedWeight)
        speedWeight = 0.0f;
    pitchBias = -(((int32_t)(speedWeight * 122880.0f / 45.0f)) & 0xffff);
    yawInput = ((int16_t)((((uint32_t)(g_playerCameraAngles_0)) * 0x271cU) >> 16));
    if (!g_turnYawOffsetActive) {
        yawInput = -yawInput;
        yawBase = CAME_GetFollowFacingYaw();
    } else {
        yawInput = -((1 - g_turnYawOffsetActive) * yawInput) - g_turnYawOffsetFromAccum * g_turnYawOffsetActive;
        yawBase = g_turnYawOffsetFromAccum ? g_playerNodeYaw : g_previousPlayerNodeYaw;
        g_turnYawOffsetFromAccum = 0;
    }
    pitchInput = -((g_playerCameraAngles_1 * 8192 >> 15) * g_cameraVerticalInputSign);
    yawDifference = ((int16_t)(g_ctrlLookAtYaw - yawInput));
    ((CameraAnimatedFlagBits *)&g_animatedCameraFlags)->lookAtSettled = (yawDifference < 0 ? -yawDifference : yawDifference) < 0x16c &&
        (((int16_t)(g_ctrlLookAtPitch - pitchInput)) < 0 ? -((int16_t)(g_ctrlLookAtPitch - pitchInput)) : ((int16_t)(g_ctrlLookAtPitch - pitchInput))) < 0x16c ? 1 : 0;
    g_ctrlLookAtYaw = yawInput;
    g_ctrlLookAtPitch = ApplyAnalogStickRotationSmoothing(g_ctrlLookAtPitch, pitchInput, 10);
    g_ctrlLookAtAppliedYaw = ((int16_t)(g_ctrlLookAtYaw + yawBase));
    g_ctrlLookAtAppliedPitch = ((int16_t)(g_ctrlLookAtPitch + pitchBias));
    PushUnitMatrix();
    mtwkGetCharaBonePosition(g_playerCameraState.owner, 0x2f, &point);
    Matrix4x4_preTranslate(point.x, point.y, point.z);
    Matrix4x4_RotateAroundY_Wrapper(g_ctrlLookAtAppliedYaw);
    Matrix4x4_RotateAroundX_Wrapper(g_ctrlLookAtAppliedPitch + 0x1f4a0);
    (&point)->x = 0.0f;
    (&point)->y = 0.0f;
    (&point)->z = -1.0f;
    Matrix4x4_TransformPoint(&point, &point);
    if (CAME_GetAuthorGameState() != 17) {
        Matrix4x4_RotateAroundX_Wrapper(0x5b0);
        (&point)->x = 0.0f;
        (&point)->y = 0.0f;
        (&point)->z = -1.0f;
        Matrix4x4_TransformPoint(&point, &point);
        g_ctrlLookAtPoint = point;
        g_ctrlLookAtPoint.y += kLookAroundHeadHeightOffset;
    } else {
        g_ctrlLookAtPoint = point;
    }
    MATRIX_CALL(Pop)(1);
    SetLookPointDetails(g_playerCameraState.owner, 182, &g_ctrlLookAtPoint, 0);
    g_turnYawOffsetActive = ((int32_t)(((uint32_t)(g_turnYawOffsetActive)) - 1U));
    if (g_turnYawOffsetActive < 0)
        g_turnYawOffsetActive = 0;
    return 1;
}

void CAME_SetLookAroundCameraBias(float bias) {
    g_lookAroundCameraBias = bias;
}

void CAME_SetRotationStepSize(int32_t step) {
    g_camera_rot_step_lock = step >= 0 && step <= 10 ? step : (step < 0 ? 0 : 10);
}

int32_t CAME_CanUseLookAround() {
    if (!g_lookAroundEnabled || !((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo)
        return 0;
    if (!ShouldRun() && !VFMA_GetActiveTaskData())
        return 0;
    switch (CAME_GetAuthorGameState()) {
    case 0:
    case 10:
        break;
    default:
        return 0;
    }
    return 1;
}

void CAME_SetLookAroundEnabled(int32_t enabled) {
    g_lookAroundEnabled = enabled ? 1 : 0;
}

int32_t CAME_GetDampingMode() {
    CameraAnimatedFlagBits *const flags = ((CameraAnimatedFlagBits *)(&g_animatedCameraFlags));
    const int32_t author = CAME_GetAuthorGameState();
    if (g_lookAroundAuthorActive)
        return 0;
    if (!CAME_CanUseLookAround()) {
        CAME_ResetLookAroundState();
        return 0;
    }
    CAME_UpdateAnalogPressure(0);
    if (CAME_IsLookAroundInputActive()) {
        flags->lookAroundIdle = 0;
    } else {
        if (!flags->sequenceMoving)
            return 1;
        if (!flags->lookAroundIdle) {
            g_curr_look_around_frms = 0;
            flags->lookAroundIdle = 1;
        } else if (kCameraYawDirectionEpsilon > g_curr_look_around_factor) {
            ++g_curr_look_around_frms;
        }
    }
    if (flags->sequenceMoving && flags->lookAroundIdle) {
        if (flags->headAnchorRaw) {
            if (!(kCameraYawDirectionEpsilon > g_curr_look_around_factor))
                return 2;
            if (g_curr_look_around_frms > 20) {
                CAME_ResetLookAroundState();
                return 1;
            }
        }
        if (kCameraYawDirectionEpsilon > g_curr_look_around_factor && g_curr_look_around_frms > 50) {
            if (author == 17)
                FallbackCameraUpdate();
            CAME_ResetLookAroundState();
            return 1;
        }
    }
    return 2;
}

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
void CAME_NoOp_1() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
int32_t CAME_GetLookAroundAuthorActive() {
    return g_lookAroundAuthorActive;
}
#endif

void CAME_SetCameraFlags(int32_t value) {
    g_lookAroundAuthorEnabled = value < 0 ? 1 : 0;
}

int32_t CAME_GetCameraFlags() {
    return g_lookAroundAuthorEnabled;
}

void CAME_SetAnalogInputEnabled(int32_t enabled) {
    useAnalogInput = enabled;
}

int32_t CAME_GetAnalogInputEnabled() {
    return useAnalogInput;
}

uint8_t GetLookingAroundFactor() {
    int32_t pressure;
    InputSlot *const input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    if (!input)
        return 0;
    {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (!control->ryo)
        return 0;
    pressure = input->triggers[GetDefaultTriggerLayout() != 0] - 10;
    if (pressure < 0)
        return 0;
    return ((uint8_t)(input->triggers[GetDefaultTriggerLayout() != 0] - 10));
}
}

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
float CAME_UpdateAnalogPressure_Wrapper(int32_t mode) {
    return CAME_UpdateAnalogPressure(mode);
}
#endif

void CAME_InitializeLookAround() {
    CAME_ResetLookAroundState();
    g_lookAroundEnabled = 1;
    g_camera_rot_step_lock = 5;
    CAME_SetAnalogInputEnabled(1);
    g_lookAroundAuthorEnabled = 0;
    g_lookAroundAuthorActive = 0;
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

float CAME_UpdateAnalogPressure(int32_t mode) {
    float result;
    int32_t pressure;
    int32_t difference;
    int32_t step;
    const float zero = 0.0f;
    switch (mode) {
    case 0:
        if (useAnalogInput)
            result = ((float)(rawAnalogInputValue)) / 245.0f;
        else
            result = zero;
        break;
    case 1:
        pressure = GetLookingAroundFactor();
        if (!useAnalogInput)
            pressure = 0;
        difference = pressure - rawAnalogInputValue;
        if ((difference < 0 ? -difference : difference) < 16 && difference)
            step = difference == 0 ? 0 : difference > 0 ? 1 : -1;
        else
            step = difference / 16;
        rawAnalogInputValue += step;
        rawAnalogInputValue = rawAnalogInputValue >= 0 && rawAnalogInputValue <= 245 ? rawAnalogInputValue : (rawAnalogInputValue < 0 ? 0 : 245);
        result = ((float)(rawAnalogInputValue)) / 245.0f;
        break;
    case 2:
        pressure = GetLookingAroundFactor();
        if (!useAnalogInput)
            pressure = 0;
        result = pressure >= 1 ? 1.0f : zero;
        break;
    case 4:
        rawAnalogInputValue = 0;
        result = zero;
        break;
    }
    return result;
}

int32_t CAME_IsLookAroundInputActive() {
    if (!g_look_around_angle_x && !g_look_around_angle_y && !(CAME_UpdateAnalogPressure(2) > 0.049999998f))
        return 0;
    return 1;
}

int32_t CAME_IsAnalogPressureActive() {
    return !(CAME_UpdateAnalogPressure(0) < 0.5f);
}

void UpdateLookAroundAnalogInput() {
    int32_t x;
    int32_t y;
    int32_t deltaX;
    int32_t deltaY;
    int32_t step;
    PadCaptureEntry *pad;
    InputSlot *input;
    if (VFMA_GetActiveTaskData())
        pad = CAME_GetCombatPad();
    else
        pad = MAPCTRL_GetPadCaptureEntry();
    if (!pad)
        return;
    input = PADC_GetInput(pad);
    if (!input)
        return;
    if (ShouldRun()) {
        x = navGetCameraStickX();
        y = navGetCameraStickY();
    } else {
        x = ((int8_t)(input->leftStickX)) - 128;
        y = ((int8_t)(input->leftStickY)) - 128;
    }
    x = ((int8_t)(x)) * 0x123;
    g_look_around_angle_x = x >= -0x8000 && x <= 0x7fff ? x : (x < -0x8000 ? -0x8000 : 0x7fff);
    y = ((int8_t)(y)) * 0x123;
    y = y >= -0x8000 && y <= 0x7fff ? y : (y < -0x8000 ? -0x8000 : 0x7fff);
    g_look_around_angle_y = y;
    deltaX = g_look_around_angle_x - g_playerCameraAngles_0;
    deltaY = y - g_playerCameraAngles_1;
    deltaX = deltaX < 0 ? deltaX - 15 : deltaX + 15;
    deltaY = deltaY < 0 ? deltaY - 15 : deltaY + 15;
    step = deltaX / 16;
    g_playerCameraAngles_0 += step >= -0xa00 && step <= 0xa00 ? step : (step < -0xa00 ? -0xa00 : 0xa00);
    step = deltaY / 16;
    g_playerCameraAngles_1 += step >= -0xa00 && step <= 0xa00 ? step : (step < -0xa00 ? -0xa00 : 0xa00);
    CAME_UpdateAnalogPressure(1);
}

#endif
