#include "s1/face_cache_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <string.h>

FaceModelCacheSlot g_faceModelCache[8] = SHEN_ZERO;

void FACE_ResetModelCache() {
    uint8_t index;
    for (index = 0; index < 8; ++index) {
#if SHENMUE_IS_S1
        if (((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(index * sizeof(FaceModelCacheSlot)))))->modelRoot && ((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(index * sizeof(FaceModelCacheSlot)))))->filename)
            FACE_ReleaseCacheReference(((SHEN_CONST FaceWork *)(((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(index * sizeof(FaceModelCacheSlot)))))->filename)), 0, index);
#endif
        strcpy(((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(index * sizeof(FaceModelCacheSlot)))))->filename, "NULL");
#if SHENMUE_IS_DEMO
        ((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(index * sizeof(FaceModelCacheSlot)))))->enabled = 1;
#endif
        ((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(index * sizeof(FaceModelCacheSlot)))))->state = 0;
        ((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(index * sizeof(FaceModelCacheSlot)))))->modelRoot = nullptr;
        ((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(index * sizeof(FaceModelCacheSlot)))))->modelOwner = nullptr;
    }
}

#endif
