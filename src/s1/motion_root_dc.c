#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_registry_dc.h"
#endif

#if SHENMUE_IS_DEMO
SHEN_CONST MotnAnimationHeader *MOTN_GetDataForAnimId(uint16_t animationId) {
    const MotnFileNode *file;
    const SHEN_BYTE *data;
    uint32_t index;
    const uint32_t *table;
    uint32_t dataOffset;
    uint32_t offset;
    if (!(file = MOTN_FindFileForAnimId(animationId)))
        return nullptr;
    data = (const SHEN_BYTE *)file->data;
    animationId--;
    index = (uint32_t)animationId - file->firstAnimation;
    table = (const uint32_t *)(data + *(const uint32_t *)data);
    dataOffset = *(const uint32_t *)(data + 8);
    offset = table[index * 2U];
    return (SHEN_CONST MotnAnimationHeader *)(data + offset + dataOffset);
}

#endif

uint32_t MOTN_GetAnimationFlag(uint16_t animationId) {
    const MotnAnimationHeader *animation;
    if (!animationId)
        return 0;
    if (!(animation = MOTN_GetDataForAnimId(animationId)))
        return 0;
    return animation->sourceRig & 0x8000U;
}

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

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_S1)
const uint32_t kBasePoseMotionIds[] = {
    594, 602, 762, 595, 596, 597, 600, 598, 599, 600, 600, 600, 601, 594, 601, 656, 814, 815, 832, 1000, 1405};
#endif
