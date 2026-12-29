uint32_t MOTN_GetAnimationFlag(uint16_t animationId) {
    const MotnAnimationHeader *animation;
    if (!animationId)
        return 0;
    if (!(animation = MOTN_GetDataForAnimId(animationId)))
        return 0;
    return animation->sourceRig & 0x8000U;
}
