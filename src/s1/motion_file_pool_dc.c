#include "s1/startup_assets_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

BaseMotionFile *MOTN_AllocateFileNode() {
    size_t index;
    for (index = 1; index < (sizeof(g_baseMotionFiles) / sizeof((g_baseMotionFiles)[0])); ++index) {
        if (g_baseMotionFiles[index].handle == 0xffffffffU)
            return &g_baseMotionFiles[index];
    }
    return nullptr;
}

void MOTN_FreeFileNode(BaseMotionFile *node) {
    size_t index = 1;
    while (index < (sizeof(g_baseMotionFiles) / sizeof((g_baseMotionFiles)[0])) && node != &g_baseMotionFiles[index])
        ++index;
    if (index == (sizeof(g_baseMotionFiles) / sizeof((g_baseMotionFiles)[0])))
        return;
    node->handle = 0xffffffffU;
    node->data = nullptr;
    node->firstAnimation = 0;
    node->endAnimation = 0;
    node->previous = nullptr;
    node->next = nullptr;
    node->dataSize = 0;
}

#endif
