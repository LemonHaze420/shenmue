#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_registry_dc.h"
#endif

int32_t MOTN_GetFrameCountFromAnimId(uint16_t animationId) {
    size_t basePoseIndex;
    uint32_t basePose;
    const MotnAnimationHeader *animation;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    for (basePoseIndex = 0; basePoseIndex < sizeof(kBasePoseMotionIds) / sizeof((kBasePoseMotionIds)[0]); ++basePoseIndex) {
        basePose = (kBasePoseMotionIds)[basePoseIndex];
        if (animationId == basePose)
            return g_basePoseMotionFrames;
    }
#endif
    if (!animationId)
        return 0;
    animation = MOTN_GetDataForAnimId(animationId);
    return animation ? *((const uint16_t *)(animation)) & 0x7fffU : 0;
}

int32_t motnGetRootMotionEndMarker(uint16_t animationId) 
#if SHENMUE_IS_S1
{
    uint8_t *puVar1;
    uint32_t *puVar2;
    int iVar3;
    puVar2 = &kBasePoseMotionIds;
    iVar3 = 0;
    do {
        if (*puVar2 == (uint32_t)animationId) {
            return g_basePoseRootEndMarker;
        }
        iVar3 = iVar3 + 1;
        puVar2 = puVar2 + 1;
    } while (iVar3 < 0x15);
    puVar1 = MOTN_FindAnimationExtraRecord(animationId,0x18);
    if (puVar1 == (uint8_t *)0x0) {
        return 0;
    }
    return 1;
}
#else
{
    size_t basePoseIndex;
    uint32_t basePose;
    return MOTN_FindAnimationExtraRecord(animationId, 24) ? 1 : 0;
}
#endif


#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_S1)
const uint32_t kBasePoseMotionIds[] = {
    594, 602, 762, 595, 596, 597, 600, 598, 599, 600, 600, 600, 601, 594, 601, 656, 814, 815, 832, 1000, 1405};
#endif
