#if !defined(__cplusplus) && !defined(SHENMUE_S1_TEXTURE_RETAIL_DC_HPP)
#define SHENMUE_S1_TEXTURE_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/ninja_dc.h"
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

extern uint32_t g_skyLuminanceEnabled;
extern uint16_t g_skyLuminanceHigh;
extern uint16_t g_skyLuminanceMiddle;
extern uint16_t g_skyLuminanceLow;

enum { kTextureCellCount = 0x280 };
enum { kTextureCacheBlockCount = 32 };
enum { kTextureCacheBlockBytes = 0x20000 };
enum { kTextureCacheArenaLimit = 0x260000 };
#define TEXTURE_TEXN ((shen_name)(SHEN_NAME4('T', 'E', 'X', 'N')))
#define TEXTURE_PVR ((shen_name)(SHEN_NAME4('P', 'V', 'R', 'T')))
#define TEXTURE_GBIX ((shen_name)(SHEN_NAME4('G', 'B', 'I', 'X')))

struct TextureCell {
    KMSURFACEDESC surface;
    SHEN_BYTE reserved20[8];
    int16_t handle;
    int16_t allocationType;
    uint32_t tsp;
    uint32_t texture;
    uint32_t nameLow;
    uint32_t nameHigh;
    TextureCell *next;
};

struct CachedTextureSurface {
    KMSURFACEDESC surface;
    SHEN_BYTE retained20[8];
    uint32_t header[4];
    uint32_t flags;
};




struct TextureCacheBlock {
    int16_t index;
    int16_t used;
    TextureCell *cell;
};








extern TextureCell g_textureCells[kTextureCellCount];
extern CachedTextureSurface g_cachedTextureSurfaceSlots[4];
extern TextureCacheBlock g_textureCacheBlocks[kTextureCacheBlockCount];
extern TextureCell *g_textureCellStorage;
extern int32_t g_textureCellCapacity;
extern TextureCell *g_textureCellHead;
extern TextureCell *g_textureCellTail;
extern TextureCell *g_textureCellFree;
extern int32_t g_spriteTextureBank;
extern uint8_t g_textureCacheForceNew;
extern uint8_t g_textureCacheState;
extern uintptr_t g_textureCacheCursor;
extern uintptr_t g_persistentTextureBase;
extern uint32_t g_persistentTextureBytes;
extern int32_t g_persistentTextureUsed;
extern KMSURFACEDESC g_persistentTextureSurface;
extern KMSURFACEDESC g_textureCachePartnerSurface;
extern uint32_t g_textureUploadCount;
extern uint32_t g_textureUploadFailureCount;
extern uint32_t g_textureCacheBlockBytes;
extern int16_t g_textureCacheReadyBlocks;
extern int16_t g_textureCacheCapacity;

int32_t LoadSpriteTextureList(void *data, int32_t *surfaces);
void InitializeTextureCells(TextureCell *cells, int32_t count);
void InitializeTextureCacheBlocks(TextureCacheBlock *blocks, int32_t count);
TextureCell *AllocateTextureCell();
TextureCell *FindTextureCell(uint32_t nameLow, uint32_t nameHigh);
TextureCell *FindReusableTextureCell(uint32_t nameLow, uint32_t nameHigh);
int32_t ReleaseTextureCell(TextureCell *cell);
int32_t FreeTextureCell(int32_t handle);
void ReleaseNonPersistentTextureCells();
void ReleaseCachedTextureSurface(int32_t index);
void ReleaseCachedTextureSurfaces();
void FreeAllTextureResources();
void PublishTextureCell(TextureCell *cell);
int32_t ReservePersistentTextureMemory(uint32_t bytes);
void SetSpriteTextureBank(int32_t bank);
void ResetSpriteTextureBank();

#endif

#endif
