#if !defined(__cplusplus) && !defined(SHENMUE_S1_FACE_CACHE_HPP)
#define SHENMUE_S1_FACE_CACHE_HPP

#include "shenmue_dc.h"
#include "common/types_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#pragma pack(push, 1)
struct FaceModelCacheSlot {
    void *modelRoot;
    void *modelOwner;
    char filename[0x10];
    int16_t state;
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    uint8_t enabled;
    SHEN_BYTE retained1b;
#endif
};
#pragma pack(pop)

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if defined(SHENMUE_S1_SHC)
typedef uint8_t FaceCacheIndex;
typedef int8_t FaceCacheReferenceIndex;
#else
typedef uint32_t FaceCacheIndex;
typedef int32_t FaceCacheReferenceIndex;
#endif

void FACE_ResetModelCache();
#if SHENMUE_IS_S1
#define FACE_ENVIRONMENT ((shen_name)(SHEN_NAME4('F', 'E', 'N', 'V')))
#define IMAGE_YKB ((shen_name)(SHEN_NAME4('Y', 'K', 'B', '\0')))
#define IMAGE_YKC ((shen_name)(SHEN_NAME4('Y', 'K', 'C', '\0')))
#define IMAGE_YKD ((shen_name)(SHEN_NAME4('Y', 'K', 'D', '\0')))
#define IMAGE_YKE ((shen_name)(SHEN_NAME4('Y', 'K', 'E', '\0')))
#define IMAGE_YKF ((shen_name)(SHEN_NAME4('Y', 'K', 'F', '\0')))
#define IMAGE_FUB ((shen_name)(SHEN_NAME4('F', 'U', 'B', '\0')))
#define IMAGE_FUC ((shen_name)(SHEN_NAME4('F', 'U', 'C', '\0')))
#define IMAGE_FUD ((shen_name)(SHEN_NAME4('F', 'U', 'D', '\0')))
#define IMAGE_FUK ((shen_name)(SHEN_NAME4('F', 'U', 'K', '\0')))
extern const char *kFaceDialogueModels[8];

struct FtblPrologue {
    uint32_t programIndex;
    uint32_t channelBlock;
    uint32_t blendHeader;
    int32_t pitchMaximum;
    int32_t pitchMinimum;
    int32_t leftYawMaximum;
    int32_t leftYawMinimum;
    int32_t rightYawMaximum;
    int32_t rightYawMinimum;
};



int32_t FACE_AcquireModelCache(const char *directory, const char *filename, FaceCacheIndex cacheIndex);
void FACE_SetCacheModelName(const char *filename, int32_t reserved, FaceCacheIndex cacheIndex);
#endif
void FACE_ReleaseCacheReference(SHEN_CONST FaceWork *face, int32_t reserved, FaceCacheReferenceIndex cacheIndex);
void FACE_ReleaseTableBindings(int32_t cacheIndex, uint8_t releaseAllocation);
#endif

extern FaceModelCacheSlot g_faceModelCache[8];

#endif
