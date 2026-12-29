void MOTN_CaptureNodeEulerAngles(MotionNodeRuntime *nodes) {
    int32_t index;
    Matrix4x4_Push(nullptr);
    for (index = 0; index < 11; ++index) {
        MotionNodeRuntime *first;
        MotionNodeRuntime *middle;
        MotionNodeRuntime *last;
        Matrix4x4 matrix;
        int32_t rotation[3];
        first = MOTN_FindNode(kMotionEulerNodeTriplets[index][0], nodes);
        if (!first || !(first->MNR_U_U bindFlags & 2U))
            continue;
        middle = MOTN_FindNode(kMotionEulerNodeTriplets[index][1], nodes);
        if (!middle || !(middle->MNR_U_U bindFlags & 2U))
            continue;
        last = MOTN_FindNode(kMotionEulerNodeTriplets[index][2], nodes);
        if (!last || !(last->MNR_U_U bindFlags & 2U))
            continue;
#if defined(SHENMUE_S1_SHC)
        Matrix4x4_LoadCurrentPairs(first->transform);
#else
        LoadMatrix(first->transform);
#endif
        if (first->nodeId == 9)
#if SHENMUE_IS_DEMO
            njRotateX(nullptr, g_pMotion->rightHandTwistYaw);
#else
            Matrix4x4_RotateAroundX_Wrapper(g_pMotion->rightHandRotationAngle);
#endif
        if (first->nodeId == 15)
#if SHENMUE_IS_DEMO
            njRotateX(nullptr, g_pMotion->leftHandTwistYaw);
#else
            Matrix4x4_RotateAroundX_Wrapper(g_pMotion->leftHandRotationAngle);
#endif
        if (first->nodeId == 3)
#if SHENMUE_IS_DEMO
            njRotateX(nullptr, g_pMotion->headLookFinalAngle);
#else
            Matrix4x4_RotateAroundX_Wrapper(g_pMotion->spineTurnCompensationAngle);
#endif
        Matrix4x4_Invert(nullptr);
        MOTQ_MATRIX(Multiply)(last->transform);
        if (last->nodeId == 2)
#if SHENMUE_IS_DEMO
            njRotateX(nullptr, -((int32_t)(g_pMotion->headLookFinalAngle)));
#else
            Matrix4x4_RotateAroundX_Wrapper(-((int32_t)(g_pMotion->spineTurnCompensationAngle)));
#endif
        if (last->nodeId == 9)
#if SHENMUE_IS_DEMO
            njRotateX(nullptr, g_pMotion->rightHandTwistYaw);
#else
            Matrix4x4_RotateAroundX_Wrapper(g_pMotion->rightHandRotationAngle);
#endif
        if (last->nodeId == 15)
#if SHENMUE_IS_DEMO
            njRotateX(nullptr, g_pMotion->leftHandTwistYaw);
#else
            Matrix4x4_RotateAroundX_Wrapper(g_pMotion->leftHandRotationAngle);
#endif

        GetMatrix(&matrix);

        Matrix4x4_ExtractEulerAngles(&matrix, (Vector3i *)rotation);
        middle->bindEuler.x = ((int16_t)(rotation[0]));
        middle->bindEuler.y = ((int16_t)(rotation[1]));
        middle->bindEuler.z = ((int16_t)(rotation[2]));
    }
    MOTQ_MATRIX(Pop)(1);
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void MOTN_CaptureNodeEulerAnglesWithoutHandRotation(MotionNodeRuntime *nodes) {
    const int32_t right = g_pMotion->rightHandRotationAngle;
    const int32_t left = g_pMotion->leftHandRotationAngle;
    g_pMotion->rightHandRotationAngle = 0;
    g_pMotion->leftHandRotationAngle = 0;
    MOTN_CaptureNodeEulerAngles(nodes);
    g_pMotion->rightHandRotationAngle = right;
    g_pMotion->leftHandRotationAngle = left;
}
#endif
