#include "s1/task/came_dc.h"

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
    float downStepDistance;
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
