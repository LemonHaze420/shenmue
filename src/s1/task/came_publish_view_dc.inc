void CAME_PublishView(void *unused0) {
    Vector3 eye;
    Vector3 target;
    Vector3 direction;
    Vector3 side;
    Vector3 offset;
#if defined(SHENMUE_S1_SHC)
    register const float *blend;
    float sum;
    register const float *axis;
#else
    register const Vector3 *blend;
    float sum;
#endif
    SetupStack();
    SetActiveStack(MATRIX_STACK_TYPE_VALUE(Temporary2));
    InitializeTransformConstants();
    CAME_SetFieldOfView(g_cameState.horizontalFieldOfView);
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
    if (((int8_t)(GetVideoMode())) == 'P')
        Matrix4x4_SetupCameraProjectionMatrix(((int32_t)(((float)(g_cameState.verticalFieldOfView)) * 0.9f)), 1.5466666f, 0.1f, 200000.0f);
    else
#endif
        Matrix4x4_SetupCameraProjectionMatrix(g_cameState.verticalFieldOfView, 1.3333333f, 0.1f, 200000.0f);
    SetActiveStack(MATRIX_STACK_TYPE_VALUE(Primary));
    InitializeTransformConstants();
    CAME_ApplyShake();
    GetPositionForEntity_Vector3(&g_cameState.eyeNode.node, &g_cameState.eye);
    GetPositionForEntity_Vector3(&g_cameState.targetNode.node, &g_cameState.target);
    eye = g_cameState.eye;
    target = g_cameState.target;
    direction.x = eye.x - target.x;
    direction.z = eye.z - target.z;
    if (!(SHEN_FABS(direction.x) < 1.1920929e-07f && SHEN_FABS(direction.z) < 1.1920929e-07f)) {
        direction.y = 0.0f;
        Vector3_NormalizeInPlace(&direction);
        offset = direction;
        offset.x = -(offset.x * g_tmpCamRot.interpolated.z);
        offset.z = -(offset.z * g_tmpCamRot.interpolated.z);
        side.x = direction.z * g_tmpCamRot.interpolated.x;
        side.z = -(direction.x * g_tmpCamRot.interpolated.x);
        side.y = g_tmpCamRot.interpolated.y;
        if (g_tmpCamRot.zAdjust) {
            target.x -= eye.x;
            target.z -= eye.z;
            direction.x = CalculateFixedSinCosSum(g_tmpCamRot.zAdjust, target.z, target.x);
            direction.z = CalculateFixedSinCosSum(g_tmpCamRot.zAdjust, -target.x, target.z);
            target.x = direction.x + eye.x;
            target.z = direction.z + eye.z;
        }
#if defined(SHENMUE_S1_SHC)
        {
            register const float *slide = &side.x;
            register const float *forward = &offset.x;
            sum = *slide++ + *forward++;
            ++forward;
            eye.x += sum;
            target.x += sum;
            sum = *slide++;
            eye.y += sum;
            target.y += sum;
            sum = *slide + *forward;
            eye.z += sum;
            target.z += sum;
        }
    }
    blend = &g_cameState.eyeBlendFactors.x;
    eye.x = __builtin_fmaf(eye.x - g_smoothedCameraEye.x, *blend++, g_smoothedCameraEye.x);
    eye.y = __builtin_fmaf(eye.y - g_smoothedCameraEye.y, *blend++, g_smoothedCameraEye.y);
    eye.z = __builtin_fmaf(eye.z - g_smoothedCameraEye.z, *blend, g_smoothedCameraEye.z);
    axis = &eye.x;
    g_smoothedCameraEye.x = *axis++;
    g_smoothedCameraEye.y = *axis++;
    g_smoothedCameraEye.z = *axis;
    blend = &g_cameState.targetBlendFactors.x;
    target.x = __builtin_fmaf(target.x - g_smoothedCameraTarget.x, *blend++, g_smoothedCameraTarget.x);
    target.y = __builtin_fmaf(target.y - g_smoothedCameraTarget.y, *blend++, g_smoothedCameraTarget.y);
    target.z = __builtin_fmaf(target.z - g_smoothedCameraTarget.z, *blend, g_smoothedCameraTarget.z);
    axis = &target.x;
    g_smoothedCameraTarget.x = *axis++;
    g_smoothedCameraTarget.y = *axis++;
    g_smoothedCameraTarget.z = *axis;
#else
        sum = side.x + offset.x;
        eye.x += sum;
        target.x += sum;
        eye.y += side.y;
        target.y += side.y;
        sum = side.z + offset.z;
        eye.z += sum;
        target.z += sum;
    }
    blend = &g_cameState.eyeBlendFactors;
    eye.x = __builtin_fmaf(blend->x, eye.x - g_smoothedCameraEye.x, g_smoothedCameraEye.x);
    eye.y = __builtin_fmaf(blend->y, eye.y - g_smoothedCameraEye.y, g_smoothedCameraEye.y);
    eye.z = __builtin_fmaf(blend->z, eye.z - g_smoothedCameraEye.z, g_smoothedCameraEye.z);
    g_smoothedCameraEye.x = eye.x;
    g_smoothedCameraEye.y = eye.y;
    g_smoothedCameraEye.z = eye.z;
    blend = &g_cameState.targetBlendFactors;
    target.x = __builtin_fmaf(blend->x, target.x - g_smoothedCameraTarget.x, g_smoothedCameraTarget.x);
    target.y = __builtin_fmaf(blend->y, target.y - g_smoothedCameraTarget.y, g_smoothedCameraTarget.y);
    target.z = __builtin_fmaf(blend->z, target.z - g_smoothedCameraTarget.z, g_smoothedCameraTarget.z);
    g_smoothedCameraTarget.x = target.x;
    g_smoothedCameraTarget.y = target.y;
    g_smoothedCameraTarget.z = target.z;
#endif
    CalcCameraTransform(((const Vector4 *)(&eye)), ((const Vector4 *)(&target)), -g_cameState.rollAngle);
    GetMatrix(&g_cameState.view);
    if (SHEN_FABS(g_cameState.target.z - g_cameState.eye.z) < 0.001f && SHEN_FABS(g_cameState.target.x - g_cameState.eye.x) < 0.001f)
        g_cameState.yaw = 0;
    else
        g_cameState.yaw = ((int16_t)(ArcTan2Fixed(g_cameState.target.z - g_cameState.eye.z, g_cameState.target.x - g_cameState.eye.x) + 0x4000U));
}
