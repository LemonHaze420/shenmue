bool MOTN_IsAnimationUnavailable(uint16_t animationId) {
    const MotnAnimationHeader *animation;
    if (!animationId)
        return false;
#if SHENMUE_IS_DEMO
    animation = MOTN_GetDataForAnimId(animationId);
    return animation && animation->sourceRig == 0xffffU;
#else
    if (!(animation = MOTN_GetDataForAnimId(animationId)))
        return false;
    if (animation->sourceRig == 0xffffU)
        return true;
    return false;
#endif
}
