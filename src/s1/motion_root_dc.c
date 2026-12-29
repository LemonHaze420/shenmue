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

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/motion_animation_flag_dc.inc"
#include "s1/motion_frame_count_dc.inc"
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_S1)
const uint32_t kBasePoseMotionIds[] = {
    594, 602, 762, 595, 596, 597, 600, 598, 599, 600, 600, 600, 601, 594, 601, 656, 814, 815, 832, 1000, 1405};
#endif
