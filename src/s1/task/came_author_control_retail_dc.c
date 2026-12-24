#include "shenmue_dc.h"

#include "s1/task/came_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/padc_dc.h"

int32_t g_lookAroundAuthorState = 0;
Vector3 g_tmp_interpolated_cam_pos = SHEN_ZERO;
Vector3 g_lookAroundTargetPosition = SHEN_ZERO;
Vector3 GCameraPos = SHEN_ZERO;
int32_t g_cam_input_base_yaw = 0;
int32_t g_cam_input_pitch = 0;
float g_lookAroundOrbitStep = 0.0f;
float g_lookAroundTargetStep = 0.0f;

int32_t CAME_BeginAuthorControl() {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo)
        control->ryo->renderOpacity = 1.0f;
    g_tmp_cam_fstep_0.interpolationEnabled = 1;
    g_tmp_cam_fstep_0.orbit.x = 0.0f;
    g_tmp_cam_fstep_0.orbit.y = 0.0f;
    g_cam_target_orbit_state.interpolationEnabled = 1;
    g_cam_target_orbit_state.orbit.x = 1.0f;
    g_cam_target_orbit_state.orbit.y = 1.0f;
    g_lookAroundTargetStep = 0.08333333f;
    g_lookAroundOrbitStep = 0.08333333f;
    g_lookAroundAuthorActive = 1;
    g_lookAroundYawLimit = 0xaaa;
    g_lookAroundPitchLimit = 0xaaa;
    g_lookAroundAuthorState = CAME_GetAuthorGameState();
    CAME_ResetTargetOrbit();
    CAME_ResetLookAroundState();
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
}
}

void HandleCameraForAuthorState() {
    Vector3 direction;
    Vector3 offset;
    float distance;
    float pressure;
    CAME_GetEyePosition(&g_tmp_interpolated_cam_pos);
    GCameraPos = g_tmp_interpolated_cam_pos;
    CAME_GetTargetPosition(&g_lookAroundTargetPosition);
    {
        const float *eye = &g_tmp_interpolated_cam_pos.x;
        const float *target = &g_lookAroundTargetPosition.x;
        float *out = &direction.x;
        out[0] = target[0] - eye[0];
        out[1] = target[1] - eye[1];
        out[2] = target[2] - eye[2];
    }
    distance = CAME_GetDirectionAngles(&direction, &g_cam_input_base_yaw, &g_cam_input_pitch);
    g_cam_target_orbit_state.orbit.y = distance;
    g_cam_target_orbit_state.orbit.x = distance;
    if (g_camera_rot_step_lock > 5) {
        const float scale = ((float)(g_camera_rot_step_lock)) / 5.0f;
        const int32_t yawLimit = ((int32_t)(((float)(g_lookAroundYawLimit)) * scale));
        const int32_t pitchLimit = ((int32_t)(((float)(g_lookAroundPitchLimit)) * scale));
        g_cam_target_orbit_state.targetYaw = -((g_playerCameraAngles_0 * yawLimit) >> 15);
        g_cam_target_orbit_state.targetPitch = -(((g_playerCameraAngles_1 * pitchLimit) >> 15) * g_cameraVerticalInputSign);
    } else {
        g_cam_target_orbit_state.targetYaw = -((g_playerCameraAngles_0 * g_lookAroundYawLimit) >> 15);
        g_cam_target_orbit_state.targetPitch = -(((g_playerCameraAngles_1 * g_lookAroundPitchLimit) >> 15) * g_cameraVerticalInputSign);
    }
    InterpolateAnalogStickValues(&g_cam_target_orbit_state, &GCameraPos, &g_lookAroundTargetPosition, g_cam_target_orbit_state.orbit.y);
    CAME_GetEyePosition(&g_tmp_interpolated_cam_pos);
    {
        const float *eye = &g_tmp_interpolated_cam_pos.x;
        const float *target = &g_lookAroundTargetPosition.x;
        float *out = &offset.x;
        out[0] = target[0] - eye[0];
        out[1] = target[1] - eye[1];
        out[2] = target[2] - eye[2];
    }
    CAME_NormalizeOrbitVector(&offset);
    pressure = CAME_UpdateAnalogPressure(0);
    {
        float *out = &g_tmp_interpolated_cam_pos.x;
        const float *step = &offset.x;
        out[0] = SHEN_DC_FMAF(g_lookAroundCameraBias, step[0] * pressure, out[0]);
        out[1] = SHEN_DC_FMAF(g_lookAroundCameraBias, step[1] * pressure, out[1]);
        out[2] = SHEN_DC_FMAF(g_lookAroundCameraBias, step[2] * pressure, out[2]);
    }
    GCameraPos = g_tmp_interpolated_cam_pos;
    {
        float *out = &g_lookAroundTargetPosition.x;
        const float *step = &offset.x;
        out[0] = SHEN_DC_FMAF(g_lookAroundCameraBias, step[0] * pressure, out[0]);
        out[1] = SHEN_DC_FMAF(g_lookAroundCameraBias, step[1] * pressure, out[1]);
        out[2] = SHEN_DC_FMAF(g_lookAroundCameraBias, step[2] * pressure, out[2]);
    }
    CAME_SetEyePosition(&g_tmp_interpolated_cam_pos);
    CAME_SetTargetPosition(&g_lookAroundTargetPosition);
}

int32_t GetHasAuthorState() {
    const int32_t author = CAME_GetAuthorGameState();
    if (!g_lookAroundAuthorEnabled) {
        if (g_lookAroundAuthorActive)
            CAME_ResetAuthorControl();
    } else if (g_lookAroundAuthorActive || author == 8 || author == 6) {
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

#endif
