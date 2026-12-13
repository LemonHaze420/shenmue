#include "shenmue_dc.h"

void UpdateCombatCamera();

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/task/came_dc.h"
#include "platform/dc/sdk_dc.h"
void RecalculateCameraTargetYawAndPitch();

void CAME_ResetPerspectiveTransitions() {
    isScriptedCameraActive = 0;
    isPerspectiveTransitionActive = 0;
}

#if SHENMUE_IS_DEMO

void CAME_SetCombatCameraAvailability(uint32_t availability) {
    g_combatCameraAvailability = availability;
    if (!availability)
        CAME_SetCombatCameraActive(0);
}
#endif

float CAME_GetPlayerFollowAngle() {
    return CameraYAngle;
}

float CAME_GetPlayerFollowDistance() {
    return CameraDistanceFromPlayer;
}

float CAME_GetPlayerFollowHeight() {
    return CameraHeightAbovePlayer;
}

#if SHENMUE_IS_DEMO
void CAME_SetAnalogInputEnabled(int32_t enabled) {
    useAnalogInput = enabled;
}
#endif

void CAME_ResetLookAroundState() {
    g_animatedCameraFlags &= 0x03ffffffU;
    g_playerCameraState.owner = nullptr;
}

void CAME_ApplyPerspectiveTransitions() {
    Vector3 eye;
    Vector3 target;
    float distance;
    int32_t fieldOfView;
    if (isPerspectiveTransitionActive) {
        CAME_UpdateMovingPerspectiveTransition();
        return;
    }

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    (&eye)->x = (&eye)->x - (&target)->x;
    (&eye)->y = (&eye)->y - (&target)->y;
    (&eye)->z = (&eye)->z - (&target)->z;
    distance = Vector3_CalcMagnitude(&eye);
    fieldOfView = ((int16_t)(ArcTanFixed((TanFixed(initialPerspectiveFov) * initialCameraDistance) / distance)));
    if (fieldOfView < 0x4000 && fieldOfView > 10)
        CAME_SetFieldOfView(fieldOfView);
}

void CAME_SetShakeParameters(float previous, float current, float damping) {
    if (damping > 0.0f) {
        g_cam_shake_damp = damping;
        g_cam_shake_prev = previous;
        g_cam_shake_curr = current;
    } else {
        g_cam_shake_damp = 1.0f;
        g_cam_shake_prev = 0.0f;
        g_cam_shake_curr = 0.0f;
    }
}

#if SHENMUE_IS_DEMO

void CAME_SetViewYawOffset(int32_t angle) {
    g_tmp_cam_rot_z_adj = angle;
}
#else

void CAME_SetViewYawOffset(int32_t unused, int32_t angle) {
    g_tmpCamRot.zAdjust = angle;
}
#endif

int32_t CAME_IsCameraMoveActive() {
    return (g_animatedCameraFlags & CameraSequenceMoving) != 0;
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/fork_dc.h"
#include "s1/collision_dc.h"
#include <mathf.h>

#if SHENMUE_IS_S1
uint8_t g_bNegativeCamBlend = 0;
Vector3 targetCameraStepPosition = SHEN_ZERO;
Vector3 g_lookAroundPreviousEye = SHEN_ZERO;
Vector3 g_lookAroundPreviousTarget = SHEN_ZERO;
Vector3 g_lookAroundFilteredEye = SHEN_ZERO;
Vector3 g_lookAroundFilteredTarget = SHEN_ZERO;

#define CAME_IS_NORMAL_OR_ZERO(f)                                                                                                                  \
    ((!(0x00800000U > *(const uint32_t *)&(f)) && !(*(const uint32_t *)&(f) > 0x7f7fffffU)) ||                                                    \
     (!(0x80800000U > *(const uint32_t *)&(f)) && !(*(const uint32_t *)&(f) > 0xff7fffffU)) || *(const uint32_t *)&(f) == 0U ||                   \
     *(const uint32_t *)&(f) == 0x80000000U)
#endif

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/player_control_dc.h"
float smoothed_cam_rots[32] = SHEN_ZERO;
float filtered_cam_rots[32] = SHEN_ZERO;

float HandleColi(int32_t angle);

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
int32_t g_cameraTargetYaw = 0;
int32_t g_cameraTargetPitch = 0;
int16_t g_rawAnalogMagnitudeFixed = 0;
Vector3 g_lookAroundEyeVelocity = SHEN_ZERO;
Vector3 g_lookAroundTargetVelocity = SHEN_ZERO;
#endif
#if !SHENMUE_IS_S1
void RecalculateCameraTargetYawAndPitch() {
    Vector3 eye;
    Vector3 target;
    Vector3 direction;
    int32_t yaw;
    int32_t pitch;
    CAME_GetFollowDesiredEye(&eye);
    CAME_GetFollowDesiredTarget(&target);
    (&direction)->x = (&target)->x - (&eye)->x;
    (&direction)->y = (&target)->y - (&eye)->y;
    (&direction)->z = (&target)->z - (&eye)->z;

    CAME_GetDirectionAngles(&direction, &yaw, &pitch);
    g_cameraTargetPitch = pitch;
    g_cameraTargetYaw = yaw;
}
#endif

void CAME_GetFollowDesiredTarget(Vector3 *target) {
    *target = g_CameraLookDirection;
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/vfma_base_dc.h"
#if SHENMUE_IS_S1
int32_t g_tmp_interp_count = 0;
int32_t g_tmp_interp_count_0 = 0;
#endif

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
int16_t g_lookAroundRadialAccumulator = 0;

int32_t CAME_GetInputLookPitch() {
    const int32_t magnitude = g_playerCameraAngles_1 < 0 ? -g_playerCameraAngles_1 : g_playerCameraAngles_1;
    const float weight = ((float)(magnitude)) / 32768.0f;
    const int32_t signedY = g_playerCameraAngles_1 * g_cameraVerticalInputSign;
    const int32_t pitch = g_cam_input_pitch;
    const int32_t limit = (signedY < 0 ? -0x1c71 : 0x31c7) + pitch;
    const float change = ((float)(-limit)) * ((float)(g_cameraVerticalInputSign));
    return ((int32_t)(SHEN_FMA(weight, change, ((float)(pitch)))));
}
#endif

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/input_dc.h"
#include "s1/legacy_renderer_dc.h"
#include "s1/initialization_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include <mathf.h>
#include <string.h>

#if !MATCHING
float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second);
#endif

Vector3 g_developerCameraEye = SHEN_ZERO;
Vector3 g_developerCameraTarget = SHEN_ZERO;
int32_t g_developerCameraViewYaw = 0;
int32_t g_developerCameraCapturedYaw = 0;
DeveloperCameraView g_developerCameraSavedView = SHEN_ZERO;
int32_t g_developerCameraMode = 0;
int32_t g_developerCameraPitchStep = 0;
int32_t g_developerCameraYawStep = 0;
float g_developerCameraDolly = 0.0f;
float g_developerCameraLift = 0.0f;
float g_developerCameraStrafe = 0.0f;
float g_developerCameraPan = 0.0f;
int32_t g_developerCameraGuideMode = 0;
int32_t g_developerCameraSavedSequenceFrame = 0;
char g_developerCameraCharacterName[5] = SHEN_ZERO;
float g_developerCameraGuideHeight = 0.1f;
float g_developerCameraGuideVelocity = 0.0f;
int32_t g_developerCameraSelectionAccumulator = 0;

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
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));

        CHAR_GetPosition(control->ryo, &playerPosition);
        Matrix4x4_Push(nullptr);
        njUnitMatrix(nullptr);
        njTranslate(nullptr, playerPosition.x, playerPosition.y, playerPosition.z);
        Matrix4x4_TransformPoint(&g_developerCameraEye, eye);
        Matrix4x4_TransformPoint(&g_developerCameraTarget, target);
        Matrix4x4_Pop(1);
    } else {
        *eye = g_developerCameraEye;
        *target = g_developerCameraTarget;
    }
}

void DeveloperCamera_CaptureNullsub(int32_t unused, const Vector3 *unused2, const Vector3 *unused3, int32_t unused4, int32_t unused5) {
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void CalculateCameraAngle(CameraOrbitWork *orbit, const Vector3 *position) {
    int32_t yaw;
    int32_t pitch;
    Vector3 direction;
    (&direction)->x = position->x - (&GCameraPos)->x;
    (&direction)->y = position->y - (&GCameraPos)->y;
    (&direction)->z = position->z - (&GCameraPos)->z;
    orbit->interpolationEnabled = 1;

#if SHENMUE_IS_S1
    orbit->orbit.y = orbit->orbit.x = CAME_GetDirectionAngles(&direction, &yaw, &pitch);
    orbit->interpolationState = 0.0f;
#else
    orbit->orbit.x = CAME_GetDirectionAngles(&direction, &yaw, &pitch);
    orbit->interpolationState = 0.0f;
    orbit->orbit.z = -orbit->orbit.x;
#endif

    orbit->yaw = ((int16_t)(yaw - ((int16_t)(g_cam_input_base_yaw))));
    orbit->pitch = ((int16_t)(pitch - ((int16_t)(g_cam_input_pitch))));
}

#endif
#if !SHENMUE_IS_DC || SHENMUE_IS_S1

void RotateAndNormalise(CameraOrbitWork *work, const Vector3 *origin, int32_t yawBase, int32_t pitchBase, int32_t mode, Vector3 *result) {
    int32_t sampleYaw;
    float negativePitchDepth;
    float positivePitchDepth;
    float length;
    float scale;
    Vector3 offset;
    sampleYaw = work->yaw + g_cam_input_base_yaw;
    work->yaw = ApplyAnalogStickRotationSmoothing(work->yaw, work->targetYaw, cpctLookYawUsesMovementInput() ? 16 : 24);
    work->pitch = ApplyAnalogStickRotationSmoothing(work->pitch, work->targetPitch, cpctLookPitchUsesMovementInput() ? 16 : 24);
    if (mode) {
        int32_t bucket;
        int32_t sectorOffset;
        float depth;
        float delta;
        float magnitude;
        float target;
        float step;
        float rise;
        float lowered;
        float clearance;
        float deepest;
        depth = 0.0f;
        bucket = sampleYaw / 2047;
        for (sectorOffset = -4; sectorOffset <= 4;) {
            int32_t sector;
            int32_t base;
            int32_t next;
            int32_t raw;
            int32_t start;
            int32_t end;
            float startRadians;
            float endRadians;
            sector = ((int32_t)(((uint32_t)(sectorOffset + bucket)) & 31U));
            base = 2047 * sector - sampleYaw - 1023;
            next = base + 2047;
            raw = ((int16_t)(base)) * 32 / 6;
            start = (raw < -32768 || raw > 32767) ? (raw < -32768 ? -32768 : 32767) : raw;
            raw = ((int16_t)(next)) * 32 / 6;
            end = (raw < -32768 || raw > 32767) ? (raw < -32768 ? -32768 : 32767) : raw;
            startRadians = ((float)(start)) * 3.1415926f / 32768.0f;
            endRadians = ((float)(end)) * 3.1415926f / 32768.0f;
            depth = filtered_cam_rots[((uint32_t)(sector))] * ((((SinFixed(end) - SinFixed(start)) - endRadians) + startRadians) / 6.2831852f) + depth;
            ++sectorOffset;
            sector = ((int32_t)(((uint32_t)(sectorOffset + bucket)) & 31U));
            base = 2047 * sector - sampleYaw - 1023;
            next = base + 2047;
            raw = ((int16_t)(base)) * 32 / 6;
            start = (raw < -32768 || raw > 32767) ? (raw < -32768 ? -32768 : 32767) : raw;
            raw = ((int16_t)(next)) * 32 / 6;
            end = (raw < -32768 || raw > 32767) ? (raw < -32768 ? -32768 : 32767) : raw;
            startRadians = ((float)(start)) * 3.1415926f / 32768.0f;
            endRadians = ((float)(end)) * 3.1415926f / 32768.0f;
            depth = filtered_cam_rots[((uint32_t)(sector))] * ((((SinFixed(end) - SinFixed(start)) - endRadians) + startRadians) / 6.2831852f) + depth;
            ++sectorOffset;
            sector = ((int32_t)(((uint32_t)(sectorOffset + bucket)) & 31U));
            base = 2047 * sector - sampleYaw - 1023;
            next = base + 2047;
            raw = ((int16_t)(base)) * 32 / 6;
            start = (raw < -32768 || raw > 32767) ? (raw < -32768 ? -32768 : 32767) : raw;
            raw = ((int16_t)(next)) * 32 / 6;
            end = (raw < -32768 || raw > 32767) ? (raw < -32768 ? -32768 : 32767) : raw;
            startRadians = ((float)(start)) * 3.1415926f / 32768.0f;
            endRadians = ((float)(end)) * 3.1415926f / 32768.0f;
            depth = filtered_cam_rots[((uint32_t)(sector))] * ((((SinFixed(end) - SinFixed(start)) - endRadians) + startRadians) / 6.2831852f) + depth;
            ++sectorOffset;
        }
        delta = depth - work->orbit.x;
        if (!work->interpolationEnabled) {
            work->orbit.x = depth;
        } else if (!((0.0f > delta ? -delta : delta) > 0.01f)) {
            work->orbit.x = depth;
        } else {
            magnitude = 0.0f > work->orbit.x ? -work->orbit.x : work->orbit.x;
            target = 0.0f > depth ? -depth : depth;
            step = delta * (magnitude > target ? g_lookAroundTargetStep : g_lookAroundOrbitStep);
            if ((0.0f > step ? -step : step) > 0.35f)
                step = (1.1920929e-07f > (0.0f > step ? -step : step) ? 0.0f : (step > 0.0f ? 1.0f : -1.0f)) * 0.35f;
            if (0.01f > (0.0f > step ? -step : step))
                work->orbit.x = work->orbit.x + (step > 0.0f ? 0.01f : -0.01f);
            else
                work->orbit.x = work->orbit.x + step;
        }
        rise = origin->y - g_playerCameraState.position.y;
        lowered = rise + -2.0f;
        negativePitchDepth = lowered > -1.0f ? lowered : -1.0f;
        clearance = (g_playerCameraState.position.y - origin->y) + -0.01f;
        deepest = clearance > depth ? clearance : depth;
        positivePitchDepth = deepest > -0.45f ? -0.45f : deepest;
    } else {
        work->orbit.x = -2.0f;
        positivePitchDepth = -2.0f;
        negativePitchDepth = -2.0f;
    }

    (&offset)->x = 0.0f;
    (&offset)->y = 0.0f;
    (&offset)->z = -work->orbit.x;
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((int16_t)(yawBase + work->yaw)));
    Matrix4x4_RotateAroundX_Wrapper(((int16_t)(pitchBase + work->pitch)));
    Matrix4x4_TransformPoint(&offset, result);
    Matrix4x4_Pop(1);
    length = Vector3_CalcMagnitude(result);
    if (((int16_t)(pitchBase + work->pitch)) >= 0)
        scale = length / positivePitchDepth;
    else
        scale = length / negativePitchDepth;
    result->y = result->y * scale;
    CAME_NormalizeOrbitVector(result);
    result->x = result->x * length;
    result->z = result->z * length;
    result->y = result->y * (length / scale);
    if (mode != 1) {
        result->x = -result->x;
        result->y = -result->y;
        result->z = -result->z;
    }
    result->x = result->x + origin->x;
    result->y = result->y + origin->y;
    result->z = result->z + origin->z;
}

#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void camBeginDampedAnalogControl() {
    Vector3 direction;
    Vector3 eye;
    Vector3 target;
    int32_t pitch;
    int32_t yaw;
    CameraOrbitWork *orbit;
#if SHENMUE_IS_DEMO
    int32_t unblocked;
#endif
    g_rawAnalogMagnitudeFixed = 0;
    CAME_UpdatePlayerState(&g_playerCameraState);
    if (!g_playerCameraState.owner)
        return;
    g_turnYawOffsetActive = 1;
    SmoothCameraMovement(0, 0);
    ((int8_t *)(&g_animatedCameraFlags))[3] |= 0x80;
    ((int8_t *)(&g_animatedCameraFlags))[3] |= 0x10;
    if (VFMA_GetActiveTaskData())
        ((int8_t *)(&g_animatedCameraFlags))[3] |= 4;

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
#if SHENMUE_IS_S1
    g_lookAroundFilteredEye = eye;
    g_lookAroundFilteredTarget = target;
    g_lookAroundPreviousEye = eye;
    g_lookAroundPreviousTarget = target;
#endif
    (&direction)->x = (&eye)->x - (&target)->x;
    (&direction)->y = (&eye)->y - (&target)->y;
    (&direction)->z = (&eye)->z - (&target)->z;

    CAME_GetDirectionAngles(&direction, &yaw, &pitch);
    g_curr_look_around_factor = 0.0f;
#if SHENMUE_IS_S1
    (&g_lookAroundEyeVelocity)->x = 0.0f;
    (&g_lookAroundEyeVelocity)->y = 0.0f;
    (&g_lookAroundEyeVelocity)->z = 0.0f;
    (&g_lookAroundTargetVelocity)->x = 0.0f;
    (&g_lookAroundTargetVelocity)->y = 0.0f;
    (&g_lookAroundTargetVelocity)->z = 0.0f;
#endif
    g_lookAroundOrbitStep = 0.125f;
    g_lookAroundTargetStep = 0.25f;
#if SHENMUE_IS_S1
    g_cam_input_base_yaw = CAME_GetFollowFacingYaw();
#else
    g_cam_input_base_yaw = g_cameraOverrideFlipDirectionActive ? CAME_GetControlYaw() : g_playerCameraState.yaw;
#endif
    g_cam_input_pitch = 0;
    RecalculateCameraTargetYawAndPitch();
#if SHENMUE_IS_DEMO
    if (!CAME_IsLookAroundPoseBlocked() && !g_cameraOverrideFlipDirectionActive)
        unblocked = 1;
    else
        unblocked = 0;
    if (unblocked)
        camCtrlCalcNewLookAtPoint(&GCameraPos);
    else
#endif
        CAME_BlendVectors(&GCameraPos, &eye, &target, 0.5f);
    CalculateCameraAngle(&g_tmp_cam_fstep_0, &eye);
    if ((g_tmp_cam_fstep_0.yaw < 0 ? -g_tmp_cam_fstep_0.yaw : g_tmp_cam_fstep_0.yaw) > 0x4000) {
        (&g_tmp_cam_fstep_0)->yaw = ((int16_t)((&g_tmp_cam_fstep_0)->yaw + -0x8000));
        (&g_tmp_cam_fstep_0)->pitch = -(&g_tmp_cam_fstep_0)->pitch;
        (&g_tmp_cam_fstep_0)->orbit.x = -(&g_tmp_cam_fstep_0)->orbit.x;
    }
    orbit = &g_cam_target_orbit_state;
    CalculateCameraAngle(orbit, &target);
#if SHENMUE_IS_S1
    orbit->orbit.x = 1.0f;
#else
    orbit->orbit.z = 1.0f;
#endif
    if ((g_cam_target_orbit_state.yaw < 0 ? -g_cam_target_orbit_state.yaw : g_cam_target_orbit_state.yaw) > 0x4000) {
        (&g_cam_target_orbit_state)->yaw = ((int16_t)((&g_cam_target_orbit_state)->yaw + -0x8000));
        (&g_cam_target_orbit_state)->pitch = -(&g_cam_target_orbit_state)->pitch;
        (&g_cam_target_orbit_state)->orbit.x = -(&g_cam_target_orbit_state)->orbit.x;
    }
    g_curr_look_around_frms = 0;
    previousDistanceFactor = 0.0f;
    distanceDampingFactor = 0.8f;
}

void CAME_SetTurnYawOffset(int32_t yaw) {
    g_turnYawOffsetActive = 1;
    g_turnYawOffsetFromAccum = yaw;
}

#endif
#if !SHENMUE_IS_DC || SHENMUE_IS_S1

void SmoothCameraMovement(int32_t incremental, int32_t unused2) {
    int32_t last;
    int32_t index;
    int32_t first;
    float minimum[32];
    int32_t blendAngle = 0;
    int32_t velocity = 0;
    camCtrlBlendCameraAngles(g_playerCameraAngles_0, g_playerCameraAngles_1, CAME_UpdateAnalogPressure(0), 1.0f, &blendAngle, &velocity);
    blendAngle += g_cam_input_base_yaw;
    blendAngle /= 2047;
    if (!incremental) {
        first = 0;
        last = 31;
    } else {
        first = blendAngle - 2;
        last = blendAngle + 2;
        if (g_playerCameraState.previousYawDelta > 0)
            first -= 2;
        else
            last += 2;
    }

    for (index = first; index <= last; ++index) {
        const float hit = HandleColi(2047 * index);
        const float radius = SHEN_FMA(hit, 0.9f, -0.31f);
        const float weight = SHEN_FMA(((float)(blendAngle - index < 0 ? index - blendAngle : blendAngle - index)), 0.1f, 0.3f);
        if (!incremental)
            smoothed_cam_rots[((uint32_t)(index)) & 31U] = radius;
        else
            smoothed_cam_rots[((uint32_t)(index)) & 31U] = SHEN_FMA(smoothed_cam_rots[((uint32_t)(index)) & 31U], 1.0f - weight, weight * radius);
    }

    for (index = first; index <= last; ++index) {
        float *slot = &(smoothed_cam_rots[((uint32_t)(index)) & 31U]);
        *slot = !(*slot < (CosFixed(g_cam_input_base_yaw - 2047 * index) * 0.15f >= 0.0f ? CosFixed(g_cam_input_base_yaw - 2047 * index) * 0.15f : 0.0f) + 0.45f) && !(*slot > 3.02f) ? *slot : (*slot < (CosFixed(g_cam_input_base_yaw - 2047 * index) * 0.15f >= 0.0f ? CosFixed(g_cam_input_base_yaw - 2047 * index) * 0.15f : 0.0f) + 0.45f ? (CosFixed(g_cam_input_base_yaw - 2047 * index) * 0.15f >= 0.0f ? CosFixed(g_cam_input_base_yaw - 2047 * index) * 0.15f : 0.0f) + 0.45f : 3.02f);
    }

    for (index = 0; index < 32; ++index)
        filtered_cam_rots[index] = smoothed_cam_rots[((uint32_t)(index)) & 31U] <
                                  (CosFixed(g_cam_input_base_yaw - 2047 * index) * 0.15f >= 0.0f ? CosFixed(g_cam_input_base_yaw - 2047 * index) * 0.15f : 0.0f) + 0.45f
                              ? (CosFixed(g_cam_input_base_yaw - 2047 * index) * 0.15f >= 0.0f ? CosFixed(g_cam_input_base_yaw - 2047 * index) * 0.15f : 0.0f) + 0.45f
                              : smoothed_cam_rots[((uint32_t)(index)) & 31U];

    for (index = 0; index < 32; ++index)
        minimum[index] = filtered_cam_rots[index];
    for (index = 0; index < 32; ++index) {
        int32_t offset;
        minimum[index] = filtered_cam_rots[index];
        for (offset = -2; offset <= 2; ++offset)
            if (minimum[index] > filtered_cam_rots[(index + offset) & 31])
                minimum[index] = filtered_cam_rots[(index + offset) & 31];
    }
    for (index = 0; index < 32; ++index) {
        int32_t offset;
        filtered_cam_rots[index] = 0.0f;
        for (offset = -2; offset <= 2; ++offset)
            filtered_cam_rots[index] += minimum[(index + offset) & 31] / 5.0f;
    }
}

#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void camCtrlUpdateTargetFromInputAndDistance(float weight) {
    Vector3 eye;
    Vector3 delta;
    float velocityScale;
    Vector3 head;
    Vector3 position;
    Vector3 previousPosition;
    int32_t frames;
    int32_t yaw;
    int32_t pitch;
    float movementWeight;
    Vector3 *step;
    float distance;
    float reach;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;

    CHAR_GetPosition(ryo, &position);
    previousPosition = position;
    if (((const int8_t *)(&g_animatedCameraFlags))[3] & 4) {
        weight = 0.0f;
        frames = 48;
    } else {
        frames = 24;
    }

    mtwkGetCharaBonePosition(ryo, 0x2f, &head);
    yaw = 0;
    pitch = 0;
    camCtrlBlendCameraAngles(g_playerCameraAngles_0, g_playerCameraAngles_1, weight, 1.0f, &yaw, &pitch);
#if SHENMUE_IS_S1
    if (g_playerCameraAngles_1 > 0x7000 && CAME_UpdateAnalogPressure(0) > 0.5f) {
        if (++g_tmp_interp_count > 30)
            g_tmp_interp_count = 30;
    } else if (--g_tmp_interp_count < 0) {
        g_tmp_interp_count = 0;
    }
    if (g_tmp_interp_count < 20)
        velocityScale = 1.0f;
    else
        velocityScale = SHEN_FMA(((float)(30 - g_tmp_interp_count)) / 30.0f, 0.100000024f, 0.9f);
    pitch = ((int32_t)(((float)(pitch)) * velocityScale));
#endif
    g_tmp_cam_fstep_0.targetYaw = yaw;
    g_tmp_cam_fstep_0.targetPitch = pitch;
    g_cam_target_orbit_state.targetYaw = yaw;
    g_cam_target_orbit_state.targetPitch = pitch;
    g_cam_input_base_yaw = ApplyAnalogStickRotationSmoothing(g_cam_input_base_yaw, g_cameraTargetYaw, frames / 2);
    g_cam_input_pitch = ApplyAnalogStickRotationSmoothing(g_cam_input_pitch, g_cameraTargetPitch, frames / 2);
    movementWeight = -(Vector3_CalcMagnitude(&g_playerCameraState.motionDelta) * 2.0f) + 1.0f;
    if (movementWeight > 1.0f)
        movementWeight = 1.0f;
    else if (movementWeight < 0.0f)
        movementWeight = 0.0f;
    g_cam_target_orbit_state.targetPitch = ((int32_t)((((((float)(g_cam_target_orbit_state.targetPitch)) / 182.04444f) * movementWeight) * 8192.0f) / 45.0f)) & 0xffff;
    camCtrlCalcNewLookAtPoint(&position);
#if SHENMUE_IS_S1
    if (g_playerCameraAngles_1 > 0x7000 && CAME_UpdateAnalogPressure(0) > 0.5f) {
        if (++g_tmp_interp_count_0 > 30)
            g_tmp_interp_count_0 = 30;
    } else if (--g_tmp_interp_count_0 < 0) {
        g_tmp_interp_count_0 = 0;
    }
    position.y = SHEN_FMA(-((float)(g_tmp_interp_count_0)) / 30.0f, 0.6f, position.y);
#endif
    step = &delta;
    step->x = position.x - GCameraPos.x;
    step->z = position.z - GCameraPos.z;
    step->y = position.y - GCameraPos.y;
    GCameraPos.x = SHEN_FMA(0.5f, step->x, GCameraPos.x);
    GCameraPos.y = SHEN_FMA(0.5f, step->y, GCameraPos.y);
    GCameraPos.z = SHEN_FMA(0.5f, step->z, GCameraPos.z);

    CAME_GetEyePosition(&eye);
    eye.x = eye.x - previousPosition.x;
    eye.y = eye.y - previousPosition.y;
    eye.z = eye.z - previousPosition.z;
    distance = Vector3_CalcMagnitude(&eye);
    g_tmp_cam_fstep_0.orbit.y = distance;
    reach = SHEN_FMA(0.37f, distance < 0.0f ? -distance : distance, Vector3_CalcMagnitude(&g_playerCameraState.motionDelta) * 4.0f);
    if (reach >= 0.3f) {
        reach = SHEN_FMA(0.37f, g_tmp_cam_fstep_0.orbit.y < 0.0f ? -g_tmp_cam_fstep_0.orbit.y : g_tmp_cam_fstep_0.orbit.y,
                         Vector3_CalcMagnitude(&g_playerCameraState.motionDelta) * 4.0f);
    } else {
        reach = 0.3f;
    }
    g_cam_target_orbit_state.orbit.y = reach;
    if (!g_playerCameraState.animationState && Vector3_CalcMagnitude(&g_playerCameraState.motionDelta) < 0.03f) {
        float settled;
        float difference;
        settled = 0.01f;
        difference = g_tmp_cam_fstep_0.orbit.y - g_tmp_cam_fstep_0.orbit.x < 0.0f ? g_tmp_cam_fstep_0.orbit.x - g_tmp_cam_fstep_0.orbit.y
                                                                                     : g_tmp_cam_fstep_0.orbit.y - g_tmp_cam_fstep_0.orbit.x;
        if (settled > difference)
            g_tmp_cam_fstep_0.interpolationEnabled = 0;
        difference = g_cam_target_orbit_state.orbit.y - g_cam_target_orbit_state.orbit.x < 0.0f
                         ? g_cam_target_orbit_state.orbit.x - g_cam_target_orbit_state.orbit.y
                         : g_cam_target_orbit_state.orbit.y - g_cam_target_orbit_state.orbit.x;
        if (settled > difference)
            g_cam_target_orbit_state.interpolationEnabled = 0;
    } else {
        g_tmp_cam_fstep_0.interpolationEnabled = 1;
        g_cam_target_orbit_state.interpolationEnabled = 1;
    }
    g_lookAroundOrbitStep = 0.125f;
    g_lookAroundTargetStep = g_playerCameraState.animationState == 10 || g_playerCameraState.animationState == 4 ? 0.375f : 0.25f;
}

void camHandleDamping() {
    float weight;
#if SHENMUE_IS_S1
    float reachBias = 0.0f;
#else
    float reachBias;
#endif
    float change;
#if SHENMUE_IS_S1
    Vector3 previousEye;
    Vector3 previousTarget;
#else
    bool pressing;
#endif
    Vector3 eye;
    Vector3 target;
    Vector3 direction;
    float distance;
    float currentDistance;
    float blend;
#if SHENMUE_IS_S1
    if (CAME_GetNegativeCamBlend() || GetVehicleCameraMode())
        return;
#endif
    weight = CAME_UpdateAnalogPressure(0) * 0.8f;
#if SHENMUE_IS_DEMO
    reachBias = 0.0f;
    if (g_cameraOverrideFlipDirectionActive)
        reachBias = 1.5f;
#endif
    CAME_UpdatePlayerState(&g_playerCameraState);
    if (!g_playerCameraState.owner)
        return;
    CHAR_SetWithinVisibleDistance(g_playerCameraState.owner, 1);
    if (!(((const int8_t *)(&g_animatedCameraFlags))[3] & 0x40) && !(((const int8_t *)(&g_animatedCameraFlags))[3] & 0x80))
        camBeginDampedAnalogControl();
#if SHENMUE_IS_S1
    if (CAME_IsLookAroundInputActive()) {
#else
    pressing = g_look_around_angle_x || g_look_around_angle_y || CAME_UpdateAnalogPressure(2) > 0.05f;

    if (pressing) {
#endif
#if SHENMUE_IS_S1
        change = SHEN_FMA(0.05f, g_curr_look_around_factor, 0.02f);
#else
        change = SHEN_FMA(0.05f, g_curr_look_around_factor, 0.0019999999f);
#endif
        g_curr_look_around_factor += change;
        if (CAME_UpdateAnalogPressure(2) > 0.05f)
#if SHENMUE_IS_S1
            g_curr_look_around_factor += 0.05f;
#else
            g_curr_look_around_factor += 0.005f;
#endif
    } else {
#if SHENMUE_IS_S1
        constexpr float reverse = 0.05f;
#else
        constexpr float reverse = 0.005f;
#endif
        change = SHEN_FMA(0.02f, g_curr_look_around_factor, reverse);
        g_curr_look_around_factor -= change;
    }
    g_curr_look_around_factor = !(g_curr_look_around_factor < 0.0f) && !(g_curr_look_around_factor > 2.0f) ? g_curr_look_around_factor
                                                                                                         : (g_curr_look_around_factor < 0.0f ? 0.0f : 2.0f);
    camCtrlUpdateTargetFromInputAndDistance(weight);

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
#if SHENMUE_IS_S1
    previousEye = g_tmp_interpolated_cam_pos;
    previousTarget = g_lookAroundTargetPosition;
#endif
    SmoothCameraMovement(1, 0);
    RotateAndNormalise(&g_tmp_cam_fstep_0, &GCameraPos, g_cam_input_base_yaw, g_cam_input_pitch, 1, &targetCameraStepPosition);
    RotateAndNormalise(&g_cam_target_orbit_state, &GCameraPos, g_cam_input_base_yaw, g_cam_input_pitch, 0, &g_lookAroundTargetPosition);
    (&direction)->x = (&targetCameraStepPosition)->x - (&GCameraPos)->x;
    (&direction)->y = (&targetCameraStepPosition)->y - (&GCameraPos)->y;
    (&direction)->z = (&targetCameraStepPosition)->z - (&GCameraPos)->z;
    distance = Vector3_CalcMagnitude(&direction);
    (&g_tmp_interpolated_cam_pos)->x = (&targetCameraStepPosition)->x - (&GCameraPos)->x;
    (&g_tmp_interpolated_cam_pos)->y = (&targetCameraStepPosition)->y - (&GCameraPos)->y;
    (&g_tmp_interpolated_cam_pos)->z = (&targetCameraStepPosition)->z - (&GCameraPos)->z;
    currentDistance = Vector3_CalcMagnitude(&g_tmp_interpolated_cam_pos);
    weight *= (currentDistance + 7.0f) / 10.1f;
#if SHENMUE_IS_S1
    CAME_BlendVectors(&g_tmp_interpolated_cam_pos, &targetCameraStepPosition, &GCameraPos, (weight * distance) / (*(&reachBias) + distance));
#else
    reachBias += distance;
    CAME_BlendVectors(&g_tmp_interpolated_cam_pos, &targetCameraStepPosition, &GCameraPos, (weight * distance) / reachBias);
#endif
    blend = g_curr_look_around_factor > 1.0f ? 1.0f : g_curr_look_around_factor;
    CAME_BlendVectors(&g_tmp_interpolated_cam_pos, &eye, &g_tmp_interpolated_cam_pos, blend);
    CAME_BlendVectors(&g_lookAroundTargetPosition, &target, &g_lookAroundTargetPosition, blend);
#if SHENMUE_IS_S1
    (&g_lookAroundEyeVelocity)->x = (&targetCameraStepPosition)->x - (&previousEye)->x;
    (&g_lookAroundEyeVelocity)->y = (&targetCameraStepPosition)->y - (&previousEye)->y;
    (&g_lookAroundEyeVelocity)->z = (&targetCameraStepPosition)->z - (&previousEye)->z;
    (&g_lookAroundTargetVelocity)->x = (&g_lookAroundTargetPosition)->x - (&previousTarget)->x;
    (&g_lookAroundTargetVelocity)->y = (&g_lookAroundTargetPosition)->y - (&previousTarget)->y;
    (&g_lookAroundTargetVelocity)->z = (&g_lookAroundTargetPosition)->z - (&previousTarget)->z;
    CAME_LimitVerticalStep(&g_tmp_interpolated_cam_pos, &g_lookAroundFilteredEye, &g_lookAroundPreviousEye);
    CAME_LimitVerticalStep(&g_lookAroundTargetPosition, &g_lookAroundFilteredTarget, &g_lookAroundPreviousTarget);
    if (((const int8_t *)(&g_animatedCameraFlags))[3] & 4) {
        Character *ryo;
        const float floor = MapProbe_UpdateIntersectionStateAtPoint(&g_tmp_interpolated_cam_pos) + 0.55f;
        if (floor > g_tmp_interpolated_cam_pos.y)
            g_tmp_interpolated_cam_pos.y = floor;
        ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
        if (ryo) {
            Vector3 position;
            CHAR_GetPosition(ryo, &position);
            MaintainHorizontalDistance(&g_tmp_interpolated_cam_pos, &position, 0.53f);
        }
    }
    g_lookAroundFilteredEye = g_tmp_interpolated_cam_pos;
    g_lookAroundFilteredTarget = g_lookAroundTargetPosition;
    if (CAME_IS_NORMAL_OR_ZERO(g_tmp_interpolated_cam_pos.x) && CAME_IS_NORMAL_OR_ZERO(g_tmp_interpolated_cam_pos.y) &&
        CAME_IS_NORMAL_OR_ZERO(g_tmp_interpolated_cam_pos.z) && CAME_IS_NORMAL_OR_ZERO(g_lookAroundTargetPosition.x) &&
        CAME_IS_NORMAL_OR_ZERO(g_lookAroundTargetPosition.y) && CAME_IS_NORMAL_OR_ZERO(g_lookAroundTargetPosition.z)) {
        CAME_SetEyePosition(&g_tmp_interpolated_cam_pos);
        CAME_SetTargetPosition(&g_lookAroundTargetPosition);
    }
#else
    if (g_cameraOverrideFlipDirectionActive) {
        Character *ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
        if (ryo) {
            Vector3 position;
            CHAR_GetPosition(ryo, &position);
            MaintainHorizontalDistance(&g_tmp_interpolated_cam_pos, &position, 0.5f);
        }
    }
    CAME_SetEyePosition(&g_tmp_interpolated_cam_pos);
    CAME_SetTargetPosition(&g_lookAroundTargetPosition);
#endif
    UpdateCameraDistanceDamping(g_playerCameraState.owner, 1.0f, weight);
#if SHENMUE_IS_DEMO
    CAME_SetPlayerControlForDistance(CAME_UpdateAnalogPressure(2));
#endif
}

#if SHENMUE_IS_S1

void CAME_LimitVerticalStep(Vector3 *point, const Vector3 *filtered, Vector3 *previous) {
    Vector3 current;
    Vector3 delta;
    current.x = point->x;
    current.y = point->y;
    current.z = point->z;
    delta.y = point->y - previous->y;
    if ((delta.y < 0.0f ? -delta.y : delta.y) > 0.3f)
        point->y = filtered->y;
    previous->x = current.x;
    previous->y = current.y;
    previous->z = current.z;
}

#endif

void CAME_ResetTargetOrbit() {
    g_look_around_angle_x = 0;
    g_look_around_angle_y = 0;
    g_playerCameraAngles_0 = 0;
    g_playerCameraAngles_1 = 0;
    g_cam_target_orbit_state.targetYaw = 0;
    g_cam_target_orbit_state.targetPitch = 0;
    g_tmp_cam_fstep_0.targetYaw = 0;
    g_tmp_cam_fstep_0.targetPitch = 0;
    g_cam_target_orbit_state.yaw = 0;
    g_cam_target_orbit_state.pitch = 0;
    g_tmp_cam_fstep_0.yaw = 0;
    g_tmp_cam_fstep_0.pitch = 0;
}

void camCtrlCalcNewLookAtPoint(Vector3 *output) {
    Vector3 player;
    Vector3 eye;
    Vector3 target;
    Vector3 offset;
    Vector3 eyeOffset;
    Vector3 targetOffset;
    Vector3 direction;
    Vector3 head;
    float blend;
    uint32_t x;
    uint32_t y;
    float step;
    int32_t angle;
    float bias;
    float heightScale;
    float height;
    float sine;
    float eyeDistance;
    float targetDistance;
    int32_t pitch;
    int32_t yaw;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    int32_t inputYaw;
    int32_t inputPitch;
#if SHENMUE_IS_S1
    int32_t blocked;
#endif
     float denominator;

    CHAR_GetPosition(ryo, &player);
#if SHENMUE_IS_S1
    CAME_GetInputLookPitch();
#else
    
    CAME_GetInputLookAngles(&inputYaw, &inputPitch);
#endif
#if SHENMUE_IS_S1
    if (CAME_GetAuthorGameState() != 10 && !IsCombatCameraActive())
        blocked = 0;
    else
        blocked = 1;
    if (blocked) {
#else
    if (CAME_GetAuthorGameState() == 10 || IsCombatCameraActive()) {
#endif
        mtwkGetCharaBonePosition(ryo, 47, output);
        g_cameraTargetPitch = 0;
#if SHENMUE_IS_S1
        g_cameraTargetYaw = CAME_GetFollowFacingYaw();
#else
        g_cameraTargetYaw = CAME_GetControlYaw();
#endif
        return;
    }
#if SHENMUE_IS_DEMO
    if (g_cameraOverrideFlipDirectionActive) {
        float distance;
        float minimumY;
        mtwkGetCharaBonePosition(ryo, 47, output);
        g_cameraTargetPitch = 0;
        g_cameraTargetYaw = CAME_GetControlYaw();
        distance = 0.15f;
        output->x -= SinFixed(g_cameraTargetYaw) * distance;
        output->z -= CosFixed(g_cameraTargetYaw) * distance;
        minimumY = player.y + 1.0f;
        if (minimumY > output->y) {
            output->y = minimumY;
            if (inputPitch > 0) {
                const float lift = SinFixed(inputPitch);
                const float weight = 0.19999999f;
                output->y = SHEN_FMA(weight, lift, output->y);
            }
        }
        return;
    }
#endif
    x = ((uint32_t)(g_playerCameraAngles_0));
    y = ((uint32_t)(g_playerCameraAngles_1));
    step = ((float)(((int32_t)(x * x + y * y + 0xfd1451c0U))));
    if (step > 0.0f) {
        step = SHEN_SQRT(step);
        step /= 50.0f;
    } else {
        step = -step;
        step = SHEN_SQRT(step);
        step = -step / 20.0f;
    }
#if SHENMUE_IS_S1
    g_lookAroundRadialAccumulator =
        ((int16_t)(((int32_t)(!(step < -200.0f) && !(step > 200.0f) ? step : ((float)(step < -200.0f ? -200 : 200)))) + g_lookAroundRadialAccumulator));
    {
        int32_t radial = g_lookAroundRadialAccumulator;
        g_lookAroundRadialAccumulator = ((int16_t)(!(radial < 0) && !(radial > 12000) ? radial : (radial < 0 ? 0 : 12000)));
    }
    g_rawAnalogMagnitudeFixed = ((int16_t)(((int32_t)(CAME_UpdateAnalogPressure(0) * 10000.0f))));
    blend = ((float)(g_lookAroundRadialAccumulator + g_rawAnalogMagnitudeFixed * 2)) / 5000.0f;
    blend = !(blend < 0.0f) && !(blend > 1.0f) ? blend : ((float)(blend < 0.0f ? 0 : 1));
#else
    if (step < -200.0f || step > 200.0f)
        step = ((float)(step < -200.0f ? -200 : 200));
    g_lookAroundRadialAccumulator = ((int16_t)(g_lookAroundRadialAccumulator + ((int32_t)(step))));
    g_rawAnalogMagnitudeFixed = ((int16_t)(((int32_t)(CAME_UpdateAnalogPressure(0) * 10000.0f))));
    if (g_lookAroundRadialAccumulator < 0 || g_lookAroundRadialAccumulator > 12000)
        g_lookAroundRadialAccumulator = g_lookAroundRadialAccumulator < 0 ? 0 : 12000;
    blend = ((float)(g_lookAroundRadialAccumulator + g_rawAnalogMagnitudeFixed * 2)) / 5000.0f;
    if (blend < 0.0f || blend > 1.0f)
        blend = ((float)(blend < 0.0f ? 0 : 1));
#endif

    CAME_GetFollowDesiredEye(&eye);
    CAME_GetFollowDesiredTarget(&target);
    (&direction)->x = (&target)->x - (&eye)->x;
    (&direction)->y = (&target)->y - (&eye)->y;
    (&direction)->z = (&target)->z - (&eye)->z;

    CAME_GetDirectionAngles(&direction, &yaw, &pitch);
    g_cameraTargetPitch = pitch;
    g_cameraTargetYaw = yaw;

    mtwkGetCharaBonePosition(ryo, 47, &head);
    head.x = player.x;
    head.z = player.z;
    angle = ((int32_t)(((uint32_t)(g_tmp_cam_fstep_0.pitch)) + ((uint32_t)(g_cam_input_pitch))));
    angle = angle < 0 ? angle / 2 : angle + angle;
    angle = ((int32_t)(((uint32_t)(angle)) - 0x2000U));
    angle = ((int32_t)(((uint32_t)(angle / 3)) + 0x1555U));

    if (angle < 0) {
        bias = 2.0f;
        heightScale = 0.7f;
    } else {
        bias = 0.0f;
        heightScale = 0.5f;
        angle += angle;
    }
    head.x -= SinFixed(g_cam_input_base_yaw) * ((bias + CosFixed(angle)) / (bias + 1.0f)) * 0.19999999f;
    head.z -= CosFixed(g_cam_input_base_yaw) * ((bias + CosFixed(angle)) / (bias + 1.0f)) * 0.19999999f;
    height = -0.1f;
    sine = SinFixed(angle);
    height = SHEN_FMA(sine, heightScale, height);
    head.y += height;
    (&eyeOffset)->x = (&player)->x - (&eye)->x;
    (&eyeOffset)->y = (&player)->y - (&eye)->y;
    (&eyeOffset)->z = (&player)->z - (&eye)->z;
    (&targetOffset)->x = (&player)->x - (&target)->x;
    (&targetOffset)->y = (&player)->y - (&target)->y;
    (&targetOffset)->z = (&player)->z - (&target)->z;
    eyeOffset.y = 0.0f;
    targetOffset.y = 0.0f;
    eyeDistance = Vector3_CalcMagnitude(&eyeOffset);
    targetDistance = Vector3_CalcMagnitude(&targetOffset);
#if SHENMUE_IS_S1
    CAME_BlendVectors(output, &eye, &target, eyeDistance / (eyeDistance + targetDistance));
#else
    denominator = eyeDistance + targetDistance;
    { int32_t axis = 0;
for (; axis < 3; ++axis) {
        float value = (&target.x)[axis] * eyeDistance;
        const float eyeValue = (&eye.x)[axis];
        value = SHEN_FMA(targetDistance, eyeValue, value);
        (&output->x)[axis] = value / denominator;
    }
}
#endif
    CAME_BlendVectors(output, output, &head, blend);

    CAME_GetAnalogLookOffset(&offset, CAME_UpdateAnalogPressure(0));
    if (offset.y > 0.0f)
        offset.y /= 3.0f;
    else
        offset.y *= 1.3f;
    output->x += offset.x;
    output->y += offset.y;
    output->z += offset.z;
}

int32_t CAME_IsLookAroundPoseBlocked() {
    if (CAME_GetAuthorGameState() != 10 && !IsCombatCameraActive())
        return 0;
    return 1;
}

#endif
#if !SHENMUE_IS_DC || SHENMUE_IS_S1

float HandleColi(int32_t angle) {
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    Vector3 endpoint;
    Vector3 position;
    struct {
        const Vector3 *start;
        const Vector3 *direction;
        uint32_t retained08;
        float radius;
        uint32_t flags;
    } probe;
    Vector3 start;
    Vector3 end;
    Vector3 direction;
    if (ryo) {
        CHAR_GetPosition(ryo, &position);
        endpoint.y = position.y;
        endpoint.x = position.x + SinFixed(angle);
        endpoint.z = position.z + CosFixed(angle);
        if (CAME_IsCollisionEnabled()) {
            CHAR_WorldToLocalPoint(ryo, &position, &start);
            CHAR_WorldToLocalPoint(ryo, &endpoint, &end);
            direction.x = end.x - start.x;
            direction.y = 0.0f;
            direction.z = end.z - start.z;
            if (!(Vector3_NormalizeInPlace(&endpoint) == 0.0f)) {
                probe.start = &start;
                probe.direction = &direction;
                probe.retained08 = 0;
                probe.radius = 0.3f;
                probe.flags = 1;
                return CAME_TraceFollowCollision(((const CameraCollisionProbe *)(&probe)));
            }
        }
    }
    return 0.0f;
}

#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void CAME_BlendVectors(Vector3 *output, const Vector3 *first, const Vector3 *second, float weight) {
    float fVar1;
    fVar1 = 1.0 - weight;
    output->x = fVar1 * first->x + second->x * weight;
    output->y = fVar1 * first->y + second->y * weight;
    output->z = fVar1 * first->z + second->z * weight;
}

#endif

void Script_ScreenToWorldAssign(ScenarioContext *context, void *arguments) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    UpdateWorldToScreenMatrix(640.0f, 480.0f);
    ProjectWorldPointToScreen(((const Vector3 *)(*((const uint32_t *)(arguments)))), ((Vector2 *)(*((const uint32_t *)((const uint32_t *)(arguments) + 1)))));
#endif
}

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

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
    g_developerCameraYawStep = 0;
    g_developerCameraPitchStep = 0;
    g_developerCameraPan = 0.0f;
    g_developerCameraStrafe = 0.0f;
    g_developerCameraLift = 0.0f;
    g_developerCameraDolly = 0.0f;
    g_developerCameraMode = 9;
    CHAR_BeginIterator(&g_developerCameraCharacterIterator, 0);
    g_developerCameraGuideMode = 1;
    g_developerCameraSavedSequenceFrame = -1;
}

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
    int32_t debugLog;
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
    set_debug_text_position(15, 2);
    debugLog = g_bDebugLog;
    switch (g_dCameraState) {
    case 0:
        if (!SHENMUE_IS_S1 || debugLog)
            DrawText_Debug("CAM FIXED ");
        break;
    case 1:
        if (!SHENMUE_IS_S1 || debugLog)
            DrawText_Debug(" CAM FREE ");
        break;
    case 2:
    default:
        if (!SHENMUE_IS_S1 || debugLog)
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
            g_developerCameraEye.x = g_developerCameraDolly * (direction.x / length) + g_developerCameraEye.x;
            g_developerCameraEye.y = g_developerCameraDolly * (direction.y / length) + g_developerCameraEye.y;
            g_developerCameraEye.z = g_developerCameraDolly * (direction.z / length) + g_developerCameraEye.z;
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
            target = g_developerCameraTarget;
            length = Vector3_CalcMagnitude(&direction);
            g_developerCameraTarget.x = g_developerCameraDolly * (direction.x / length) + g_developerCameraTarget.x;
            g_developerCameraTarget.y = g_developerCameraDolly * (direction.y / length) + g_developerCameraTarget.y;
            g_developerCameraTarget.z = g_developerCameraDolly * (direction.z / length) + g_developerCameraTarget.z;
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
            g_developerCameraEye.x = g_developerCameraStrafe * right.x + g_developerCameraEye.x;
            g_developerCameraEye.y = g_developerCameraStrafe * right.y + g_developerCameraEye.y;
            g_developerCameraEye.z = g_developerCameraStrafe * right.z + g_developerCameraEye.z;
            g_developerCameraTarget.x = g_developerCameraStrafe * right.x + g_developerCameraTarget.x;
            g_developerCameraTarget.y = g_developerCameraStrafe * right.y + g_developerCameraTarget.y;
            g_developerCameraTarget.z = g_developerCameraStrafe * right.z + g_developerCameraTarget.z;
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
            g_developerCameraEye.x = g_developerCameraPan * forward.x + g_developerCameraEye.x;
            g_developerCameraEye.y = g_developerCameraPan * forward.y + g_developerCameraEye.y;
            g_developerCameraEye.z = g_developerCameraPan * forward.z + g_developerCameraEye.z;
            g_developerCameraTarget.x = g_developerCameraPan * forward.x + g_developerCameraTarget.x;
            g_developerCameraTarget.y = g_developerCameraPan * forward.y + g_developerCameraTarget.y;
            g_developerCameraTarget.z = g_developerCameraPan * forward.z + g_developerCameraTarget.z;
        } else {
            g_developerCameraPan = 0.0f;
        }
        if (pressed & 0x400U) {
            if (++g_developerCameraGuideMode == 3)
                g_developerCameraGuideMode = 0;
        }
        if ((pressed & 0x200U) && g_developerCameraMode >= 1 && g_developerCameraMode < 9) {
            if (g_developerCameraCharacterIterator.current)
                mtwkGetCharaBonePosition(g_developerCameraCharacterIterator.current, 5, &g_developerCameraTarget);
            else
                ASEQ_GetBaseTransform(&g_developerCameraTarget, &rotation);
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
        if (g_developerCameraCharacterIterator.current) {
            if (g_developerCameraMode == 1 || g_developerCameraMode == 3)
                mtwkGetCharaBonePosition(g_developerCameraCharacterIterator.current, 5, &axis);
            else
                CHAR_GetPosition(g_developerCameraCharacterIterator.current, &axis);
        } else {
            ASEQ_GetBaseTransform(&axis, &rotation);
        }
        PushUnitMatrix();
        Matrix4x4_preTranslate(-axis.x, -axis.y, -axis.z);
        Matrix4x4_TransformPoint(&eye, &eye);
        Matrix4x4_TransformPoint(&target, &target);
        Matrix4x4_Pop(1);
        set_debug_text_position(2, 3);
        DrawText_Debug("%-13s ID:%s", kDeveloperCameraModeNames[g_developerCameraMode], DeveloperCamera_GetCharacterName(&g_developerCameraCharacterIterator));
        if (g_developerCameraMode == 3 || g_developerCameraMode == 7) {
            float radius = CalculatePlanarMagnitude(eye.x, eye.z);
#if SHENMUE_IS_S1
            rotation.y = ((int16_t)(-0x4000 - Shenmue_Atan2Fixed(eye.z, eye.x)));
#else
            rotation.y = ((int16_t)(-0x4000 - ArcTan2Fixed(eye.z, eye.x)));
#endif
            eye.z = eye.y;
            eye.x = radius;
            eye.y = ((float)(rotation.y)) / 182.04444f;
            radius = CalculatePlanarMagnitude(target.x, target.z);
#if SHENMUE_IS_S1
            rotation.y = ((int16_t)(-0x4000 - Shenmue_Atan2Fixed(target.z, target.x)));
#else
            rotation.y = ((int16_t)(-0x4000 - ArcTan2Fixed(target.z, target.x)));
#endif
            target.z = target.y;
            target.x = radius;
            target.y = ((float)(rotation.y)) / 182.04444f;
        }
        break;
    case 2:
    case 4:
    case 6:
    case 8:
        if (g_developerCameraCharacterIterator.current) {
            if (g_developerCameraMode == 2 || g_developerCameraMode == 4)
                mtwkGetCharaBonePosition(g_developerCameraCharacterIterator.current, 5, &axis);
            else
                CHAR_GetPosition(g_developerCameraCharacterIterator.current, &axis);
            rotation.z = 0;
            rotation.x = 0;
            rotation.y = MOTM_GetWorldYaw(g_developerCameraCharacterIterator.current);
            if ((g_developerCameraMode == 2 || g_developerCameraMode == 4) && MOTM_HasComponent(g_developerCameraCharacterIterator.current))
                rotation.y = MOTI_GetNodeYaw(5, MOTN_getMOTM(g_developerCameraCharacterIterator.current));
        } else {
            ASEQ_GetBaseTransform(&axis, &rotation);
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
            float radius = CalculatePlanarMagnitude(eye.x, eye.z);
#if SHENMUE_IS_S1
            rotation.y = ((int16_t)(-0x4000 - Shenmue_Atan2Fixed(eye.z, eye.x)));
#else
            rotation.y = ((int16_t)(-0x4000 - ArcTan2Fixed(eye.z, eye.x)));
#endif
            eye.z = eye.y;
            eye.x = radius;
            eye.y = ((float)(rotation.y)) / 182.04444f;
            radius = CalculatePlanarMagnitude(target.x, target.z);
#if SHENMUE_IS_S1
            rotation.y = ((int16_t)(-0x4000 - Shenmue_Atan2Fixed(target.z, target.x)));
#else
            rotation.y = ((int16_t)(-0x4000 - ArcTan2Fixed(target.z, target.x)));
#endif
            target.z = target.y;
            target.x = radius;
            target.y = ((float)(rotation.y)) / 182.04444f;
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

void DeveloperCamera_PreviousCharacter() {
    CharacterIterator previous;
    CharacterIterator current;
    if (!CHAR_BeginIterator(&previous, 0)) {
        g_developerCameraCharacterIterator = previous;
        return;
    }
    if (previous.current == g_developerCameraCharacterIterator.current) {
        while (CHAR_NextIterator(&g_developerCameraCharacterIterator))
            ;
        return;
    }
    current = previous;
    while (CHAR_NextIterator(&current)) {
        if (current.current == g_developerCameraCharacterIterator.current)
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
    Character *current = iterator->current;
    if (!current) {
        const char *source = "POS ";
        char *output = g_developerCameraCharacterName;
        *output++ = *source++;
        *output++ = *source++;
        *output++ = *source++;
        *output++ = *source++;
        *output++ = *source++;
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

#if SHENMUE_IS_S1
void DeveloperCamera_GetSavedEye(Vector3 *eye) {
    *eye = g_developerCameraSavedView.eye;
}
#endif

#if SHENMUE_IS_S1
void DeveloperCamera_GetSavedTarget(Vector3 *target) {
    *target = g_developerCameraSavedView.target;
}
#endif

#if SHENMUE_IS_S1
int32_t DeveloperCamera_GetSavedRoll() {
    return g_developerCameraSavedView.roll;
}
#endif

#if SHENMUE_IS_S1
int32_t DeveloperCamera_GetSavedFieldOfView() {
    return g_developerCameraSavedView.fieldOfView;
}
#endif

#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_DEMO

void CAME_FollowDistanceNullsub(float unused2, int32_t unused3) {
}

void CAME_FollowTargetNullsub(int32_t unused) {
}

void CAME_SetCombatCameraActive(int32_t active) {
    if (active == 1 && !g_combatCameraAvailability)
        active = 0;
    g_VF_camera_active = active;
}

int32_t IsCombatCameraActive() {
    return g_VF_camera_active;
}
#endif

float CAME_SetPlayerFollowDistance(float distance) {
    const float previous = CameraDistanceFromPlayer;
    CameraDistanceFromPlayer = distance;
    return previous;
}

float CAME_SetPlayerFollowHeight(float height) {
    const float previous = CameraHeightAbovePlayer;
    CameraHeightAbovePlayer = height;
    CameraHeightAbovePlayer_MAX = height;
    return previous;
}

float CAME_SetPlayerFollowAngle(float angle) {
    const float previous = CameraYAngle;
    CameraYAngle = angle;
    return previous;
}

int32_t CAME_GetOverrideActive() {
    return g_CameraOverrideActiveFlag;
}

void CAME_GetFollowDesiredEye(Vector3 *eye) {
    *eye = g_followCameraDesiredEye;
}

void CAME_StartPerspectiveTracking() {
    Vector3 eye;
    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&cameraStartPosition);
    initialPerspectiveFov = CAME_GetFieldOfView();
    (&eye)->x = (&eye)->x - (&cameraStartPosition)->x;
    (&eye)->y = (&eye)->y - (&cameraStartPosition)->y;
    (&eye)->z = (&eye)->z - (&cameraStartPosition)->z;
    initialCameraDistance = Vector3_CalcMagnitude(&eye);
    isScriptedCameraActive = 1;
}

uint32_t CAME_HasPerspectiveTransitions() {
    return ((uint32_t)(isScriptedCameraActive | isPerspectiveTransitionActive));
}

#if SHENMUE_IS_DEMO
int32_t CAME_GetIsPerspectiveTransitionActive() {
    return isPerspectiveTransitionActive;
}
#endif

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
#endif

#endif
