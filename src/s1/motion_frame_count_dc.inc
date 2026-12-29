int32_t MOTN_GetFrameCountFromAnimId(uint16_t animationId) {
    const MotnAnimationHeader *animation;
#if SHENMUE_IS_S1
    const uint32_t *basePose = kBasePoseMotionIds;
    int32_t basePoseIndex = 0;
    do {
        if (*basePose == animationId)
            return g_basePoseMotionFrames;
        ++basePoseIndex;
        ++basePose;
    } while (basePoseIndex < (int32_t)(sizeof(kBasePoseMotionIds) / sizeof(kBasePoseMotionIds[0])));
#endif
    if (!animationId)
        return 0;
    if (!(animation = MOTN_GetDataForAnimId(animationId)))
        return 0;
    return animation->attribute & 0x7fffU;
}
