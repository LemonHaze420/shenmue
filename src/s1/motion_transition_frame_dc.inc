float MOTI_GetTransitionFrame(MotionInformationWork *motion) {
    float ratio;
    if (!motion->lookupAnimId)
        return -1.0f;
    ratio = ((float)(MOTN_GetFrameCountFromAnimId(motion->lookupAnimId) - motnGetRootMotionEndMarker(motion->lookupAnimId)));
    ratio /= ((float)(MOTN_GetFrameCountFromAnimId(motion->currentAnimId) - motnGetRootMotionEndMarker(motion->currentAnimId)));
    return motion->frameTimer * ratio;
}

#if defined(SHENMUE_TARGET_S1_DC_EU) || (defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_PASSPORT))
float MOTN_CalculateBlendRatio(int32_t elapsed, int32_t total) {
    float frame = (float)elapsed;
    if (g_framePresentationPermission > 0)
        frame += (float)g_framePresentationPermission * 0.199999988f;
    return MOTN_CalculateFrameBlendRatio(frame, (float)total);
}
#endif
