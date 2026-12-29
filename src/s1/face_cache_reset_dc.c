#include "s1/face_cache_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <string.h>

FaceModelCacheSlot g_faceModelCache[8] = SHEN_ZERO;

#if SHENMUE_IS_DEMO
void FACE_ResetModelCache() {
    uint8_t index;
    for (index = 0; index < 8; ++index) {
        strcpy(g_faceModelCache[index].filename, "NULL");
        g_faceModelCache[index].enabled = 1;
        g_faceModelCache[index].state = 0;
        g_faceModelCache[index].modelRoot = nullptr;
        g_faceModelCache[index].modelOwner = nullptr;
    }
}
#endif

#endif
