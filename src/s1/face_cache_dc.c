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

#if SHENMUE_IS_S1

void FACE_SetCacheModelName(const char *filename, int32_t reserved, FaceCacheIndex cacheIndex) {
    strcpy(((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(((uint16_t)(cacheIndex)) * sizeof(FaceModelCacheSlot)))))->filename, filename);
    ((FaceModelCacheSlot *)(((SHEN_BYTE *)(g_faceModelCache)) + ((uint8_t)(((uint16_t)(cacheIndex)) * sizeof(FaceModelCacheSlot)))))->state = 1;
}

#endif

#if defined(SHENMUE_S1_SHC)
uint8_t FACE_FindCacheSlotByModelName(const char *filename, int32_t reserved) {
#else
uint8_t FACE_FindCacheSlotByModelName(const char *filename) {
#endif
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

void FACE_ReleaseCacheReference(SHEN_CONST FaceWork *face, int32_t reserved, FaceCacheReferenceIndex cacheIndex) {
    uint8_t releaseAllocation;
#if SHENMUE_IS_S1
    if (!strcasecmp(g_faceModelCache[(uint8_t)cacheIndex].filename, "YKB_F.MT5"))
        return;
#endif
    if (strcasecmp(g_faceModelCache[(uint8_t)cacheIndex].filename, face->faceName))
        return;
    if (--g_faceModelCache[(uint8_t)cacheIndex].state > 0)
        return;
    strcpy(g_faceModelCache[(uint8_t)cacheIndex].filename, "NULL");
    g_faceModelCache[(uint8_t)cacheIndex].state = 0;
    releaseAllocation = 0;
    if (!PACK_FindModelOwner((PackModel *)g_faceModelCache[(uint8_t)cacheIndex].modelOwner)
#if SHENMUE_IS_S1
        && !FindBuiltInCharacterModelName((PackModel *)g_faceModelCache[(uint8_t)cacheIndex].modelOwner)
#endif
    ) {
        PAKF_ReleaseCharacterModel((PackModel *)g_faceModelCache[(uint8_t)cacheIndex].modelOwner);
        releaseAllocation = 1;
    }
    g_faceModelCache[(uint8_t)cacheIndex].modelRoot = nullptr;
    g_faceModelCache[(uint8_t)cacheIndex].modelOwner = nullptr;
    FACE_ReleaseTableBindings(cacheIndex, releaseAllocation);
}

#if SHENMUE_IS_S1

void FACE_ResetModelCache() {
    uint8_t index;
    for (index = 0; index < 8; ++index) {
        if (g_faceModelCache[index].modelRoot && g_faceModelCache[index].filename)
            FACE_ReleaseCacheReference((SHEN_CONST FaceWork *)g_faceModelCache[index].filename, 0, index);
        strcpy(g_faceModelCache[index].filename, "NULL");
        g_faceModelCache[index].state = 0;
        g_faceModelCache[index].modelRoot = nullptr;
        g_faceModelCache[index].modelOwner = nullptr;
    }
}

int32_t FACE_AcquireModelCache(const char *directory, const char *filename, FaceCacheIndex cacheIndex) {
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
