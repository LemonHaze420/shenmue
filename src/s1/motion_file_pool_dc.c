#include "s1/startup_assets_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

BaseMotionFile *MOTN_AllocateFileNode() {
    int32_t index;
    for (index = 1; index < (int32_t)(sizeof(g_baseMotionFiles) / sizeof(g_baseMotionFiles[0])); ++index) {
        if (g_baseMotionFiles[(int16_t)index].handle == 0xffffffffU)
            break;
    }
    if (index == (int32_t)(sizeof(g_baseMotionFiles) / sizeof(g_baseMotionFiles[0])))
        return nullptr;
    return &g_baseMotionFiles[(int16_t)index];
}

#endif
