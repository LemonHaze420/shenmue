#include "shenmue_dc.h"
#include "s1/face_cache_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/face_dc.h"
#include "s1/hlib_dc.h"
#include "s1/model_loader_dc.h"
#if SHENMUE_IS_S1
#include "s1/character_models_retail_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/task/pack_retail_dc.h"
#else
#include "s1/task/pack_base_dc.h"
#include "s1/motion_registry_dc.h"
#endif
#include <string.h>
int strcasecmp(const char *left, const char *right);

#if SHENMUE_IS_DEMO

PackSlot *PACK_FindModelOwner(PackModel *model) {
    {
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(g_packSlots) / sizeof(g_packSlots[0]); ++arrayIndex0) {
        PackSlot *slot = &g_packSlots[arrayIndex0];

        if ((*slot).state && &(*slot) != PACK_GetLoadingSlot() && (*slot).models) {
            int32_t index;
            for (index = 0; index < (*slot).modelIndex; ++index) {
                if ((*slot).models[index] == model)
                    return &(*slot);
            }
        }
    
    }
}
    return nullptr;
}

#endif

void FACE_ReleaseTableBindings(int32_t cacheIndex, uint8_t releaseAllocation) {
    uint32_t *bindings;
    if (g_faceTableFiles[((uint8_t)(cacheIndex))]) {
        if (releaseAllocation) {
#if SHENMUE_IS_S1
            HLib_DisableTokenCheck(g_faceTableFiles[((uint8_t)(cacheIndex))]);
            HLib_FreeTaskDataDefault(((TaskData *)(g_faceTableFiles[((uint8_t)(cacheIndex))])));
#else
            UNFO_FreeMemory(g_faceTableFiles[(uint8_t)cacheIndex]);
#endif
        }
        g_faceTableFiles[((uint8_t)(cacheIndex))] = nullptr;
        bindings = ((uint32_t *)(((SHEN_BYTE *)(g_faceTableBindings)) + ((uint8_t)(((uint32_t)(cacheIndex)) * 20U))));
        bindings[0] = 0;
        bindings[1] = 0;
        bindings[2] = 0;
        bindings[3] = 0;
        bindings[4] = 0;
    }
}
#if SHENMUE_IS_S1

void FACE_SetCacheModelName(const char *filename, int32_t reserved, uint32_t cacheIndex) {
    strcpy(((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(((uint16_t)(cacheIndex)) * sizeof(FaceModelCacheSlot)))))->filename, filename);
    ((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(((uint16_t)(cacheIndex)) * sizeof(FaceModelCacheSlot)))))->state = 1;
}

#endif

uint8_t FACE_FindCacheSlotByModelName(const char *filename) {
    uint8_t index;
    for (index = 0; index < 8; ++index) {
        if (!strcasecmp(((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(((uint16_t)(index)) * sizeof(FaceModelCacheSlot)))))->filename, filename))
            break;
    }
    if (index >= 8) {
        for (index = 0; index < 8; ++index) {
            if (!strcasecmp(((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(((uint16_t)(index)) * sizeof(FaceModelCacheSlot)))))->filename, "NULL"))
                break;
        }
    }
    return index;
}

void FACE_ReleaseCacheReference(SHEN_CONST FaceWork *face, int32_t reserved, int32_t cacheIndex) {
    uint8_t releaseAllocation;
    const uint8_t offset = ((uint8_t)(((uint16_t)(cacheIndex)) * sizeof(FaceModelCacheSlot)));
#if SHENMUE_IS_S1
    if (!strcasecmp(((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->filename, "YKB_F.MT5"))
        return;
#endif
    if (strcasecmp(((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->filename, face->faceName))
        return;
    if (--((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->state > 0)
        return;
    strcpy(((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(((uint16_t)(cacheIndex)) * sizeof(FaceModelCacheSlot)))))->filename, "NULL");
    ((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->state = 0;
    releaseAllocation = 0;
    if (!PACK_FindModelOwner(((PackModel *)(((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->modelOwner)))
#if SHENMUE_IS_S1
        && !FindBuiltInCharacterModelName(((PackModel *)(((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->modelOwner)))
#endif
    ) {
        PAKF_ReleaseCharacterModel(((PackModel *)(((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->modelOwner)));
        releaseAllocation = 1;
    }
    ((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->modelRoot = nullptr;
    ((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->modelOwner = nullptr;
    FACE_ReleaseTableBindings(cacheIndex, releaseAllocation);
}

#if SHENMUE_IS_S1

int32_t FACE_AcquireModelCache(const char *directory, const char *filename, uint32_t cacheIndex) {
    uint32_t offset;
    PackModel *model;
    int32_t result = 0;
    if (filename) {
        offset = ((uint8_t)(((uint16_t)(cacheIndex)) * sizeof(FaceModelCacheSlot)));
        if (((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->state) {
            result = 1;
        } else {
            result = 2;
            model = FindBuiltInCharacterModel(filename);
            if (!model && PACK_IsCacheEnabled())
                model = PACK_FindCharacterModel(PACK_GetReadyPack(), filename);
            if (!model)
                ((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->modelOwner =
                    PAKF_ReadStandalone(((PakChunkHeader *)(ReadFile(directory, filename, SHEN_NAME_VALUE(COMPONENT_FACE)))));
            else
                ((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->modelOwner = model;
            ((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->modelRoot =
                ((PackModel *)(((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + offset))->modelOwner))->model;
        }
    }
    return result;
}

#endif

#endif
