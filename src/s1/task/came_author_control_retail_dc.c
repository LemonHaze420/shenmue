#include "shenmue_dc.h"

#include "s1/task/came_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/padc_dc.h"
#if defined(SHENMUE_S1_SHC)
#include "s1/task/char_dc.h"
#include "common/math_dc.h"
#include "platform/dc/matrix_dc.h"
#endif

int32_t g_lookAroundAuthorState;
Vector3 g_tmp_interpolated_cam_pos;
Vector3 g_lookAroundTargetPosition;
Vector3 GCameraPos;
int32_t g_cam_input_base_yaw;
int32_t g_cam_input_pitch;
float g_lookAroundOrbitStep;
float g_lookAroundTargetStep;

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
    float pressure;
    float step;
    CAME_GetEyePosition(&g_tmp_interpolated_cam_pos);
    GCameraPos = g_tmp_interpolated_cam_pos;
    CAME_GetTargetPosition(&g_lookAroundTargetPosition);
    (&direction)->x = (&g_lookAroundTargetPosition)->x - (&g_tmp_interpolated_cam_pos)->x;
    (&direction)->y = (&g_lookAroundTargetPosition)->y - (&g_tmp_interpolated_cam_pos)->y;
    (&direction)->z = (&g_lookAroundTargetPosition)->z - (&g_tmp_interpolated_cam_pos)->z;
    g_cam_target_orbit_state.orbit.x = g_cam_target_orbit_state.orbit.y = CAME_GetDirectionAngles(&direction, &g_cam_input_base_yaw, &g_cam_input_pitch);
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
    (&offset)->x = (&g_lookAroundTargetPosition)->x - (&g_tmp_interpolated_cam_pos)->x;
    (&offset)->y = (&g_lookAroundTargetPosition)->y - (&g_tmp_interpolated_cam_pos)->y;
    (&offset)->z = (&g_lookAroundTargetPosition)->z - (&g_tmp_interpolated_cam_pos)->z;
    CAME_NormalizeOrbitVector(&offset);
    pressure = CAME_UpdateAnalogPressure(0);
    step = (&offset)->x * pressure;
    g_tmp_interpolated_cam_pos.x = SHEN_DC_FMAF(g_lookAroundCameraBias, step, g_tmp_interpolated_cam_pos.x);
    step = (&offset)->y * pressure;
    g_tmp_interpolated_cam_pos.y = SHEN_DC_FMAF(g_lookAroundCameraBias, step, g_tmp_interpolated_cam_pos.y);
    step = (&offset)->z * pressure;
    g_tmp_interpolated_cam_pos.z = SHEN_DC_FMAF(g_lookAroundCameraBias, step, g_tmp_interpolated_cam_pos.z);
    GCameraPos = g_tmp_interpolated_cam_pos;
    step = (&offset)->x * pressure;
    g_lookAroundTargetPosition.x = SHEN_DC_FMAF(g_lookAroundCameraBias, step, g_lookAroundTargetPosition.x);
    step = (&offset)->y * pressure;
    g_lookAroundTargetPosition.y = SHEN_DC_FMAF(g_lookAroundCameraBias, step, g_lookAroundTargetPosition.y);
    step = (&offset)->z * pressure;
    g_lookAroundTargetPosition.z = SHEN_DC_FMAF(g_lookAroundCameraBias, step, g_lookAroundTargetPosition.z);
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

#if defined(SHENMUE_S1_SHC)
void CAME_NoOp_1() {
}

void CAME_ResetAuthorControlIfActive() {
    if (g_lookAroundAuthorActive)
        CAME_ResetAuthorControl();
}

int32_t CAME_GetLookAroundAuthorActive() {
    return g_lookAroundAuthorActive;
}

void CAME_SetCameraFlags(int32_t value) {
    g_lookAroundAuthorEnabled = value < 0 ? 1 : 0;
}

int32_t CAME_GetCameraFlags() {
    return g_lookAroundAuthorEnabled;
}

void CAME_GetPlayerLookTarget(Vector3 *output) {
    Vector3 offset;
    Vector3 point;
    Vector3 head;
    Vector3 direction;
    int32_t yaw;
    int32_t pitch;
    Character *ryo;
    const int32_t author = CAME_GetAuthorGameState();
    if (author == 17) {
        CAME_GetTargetPosition(output);
        return;
    }
    if (((const int8_t *)&g_animatedCameraFlags)[3] & 0x10) {
        *output = g_ctrlLookAtPoint;
        return;
    }
    ryo = ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo;
    if (!ryo)
        return;
    mtwkGetCharaBonePosition(ryo, 47, &head);
    PushUnitMatrix();
    if (author != 17) {
        float distance;
        mtwkGetCharaBonePosition(ryo, 6, &point);
        (&direction)->x = (&point)->x - (&head)->x;
        (&direction)->y = (&point)->y - (&head)->y;
        (&direction)->z = (&point)->z - (&head)->z;
        distance = CAME_GetDirectionAngles(&direction, &yaw, &pitch);
        (&offset)->x = 0.0f;
        (&offset)->y = 0.0f;
        (&offset)->z = -distance;
    } else {
        (&offset)->x = 0.0f;
        (&offset)->y = 0.0f;
        (&offset)->z = -1.0f;
        yaw = CAME_GetPlayerFacingYaw();
    }
    Matrix4x4_RotateAroundY_Wrapper(yaw);
    Matrix4x4_TransformPoint(&offset, &offset);
    output->x = (&head)->x + (&offset)->x;
    output->y = (&head)->y + (&offset)->y;
    output->z = (&head)->z + (&offset)->z;
    output->y += 0.12f;
    Matrix4x4_Pop(1);
}

void CAME_GetPlayerHeadAnchor(Vector3 *output) {
    Character *ryo;
    if (((const int8_t *)&g_animatedCameraFlags)[3] & 0x10) {
        *output = g_lookAroundHeadAnchor;
    } else {
        ryo = ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo;
        if (ryo) {
            mtwkGetCharaBonePosition(ryo, 47, output);
            output->y += 0.12f;
        }
    }
}
#endif

#endif
