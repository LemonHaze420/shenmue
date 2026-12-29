void MOTN_ExtractRootMotion(MotionNodeRuntime *root, float frame) {
    Vector3 wrap;
    float *const wrapX = &wrap.x;
    float *const wrapZ = &wrap.z;
    *wrapZ = 0.0f;
    wrap.y = 0.0f;
    *wrapX = 0.0f;
    g_RootMotionVector.z = 0.0f;
    g_RootMotionVector.y = 0.0f;
    g_RootMotionVector.x = 0.0f;
    if (!g_motnReverse && g_motnResidualTime > 0.0f) {
        MOTN_ReadNodePosition(SHEN_CEIL(g_motnFrameEnd) - g_motnResidualTime, root);
        *wrapX = -root->effectorPosition.x;
        *wrapZ = -root->effectorPosition.z;
        MOTN_ReadNodePosition(SHEN_CEIL(g_motnFrameEnd), root);
        *wrapX += root->effectorPosition.x;
        *wrapZ += root->effectorPosition.z;
        g_motnTimerRef = g_motnFrameStart;
    }
    if (!(g_motnTimerRef < 0.0f)) {
        MOTN_ReadNodePosition(g_motnTimerRef, root);
        g_RootMotionVector.x = -root->effectorPosition.x;
        g_RootMotionVector.z = -root->effectorPosition.z;
    }
    g_RootMotionVector.x += *wrapX;
    g_RootMotionVector.z += *wrapZ;
    MOTN_ReadNodePosition(frame, root);
    MOTN_ReadNodeRotation(frame, root);
}
