#include "shenmue_dc.h"
#include "s1/screen_space_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/ninja_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/texture_dc.h"
#include "s1/hlib_dc.h"
#include "s1/texture_loader_dc.h"
#if SHENMUE_IS_S1
#include "s1/texture_retail_dc.h"
#endif
#include <string.h>

#if SHENMUE_IS_DEMO
enum { kPvrTextureSlots = kTextureSlots };

static int32_t AllocateSurfaceTexture(int32_t width, int32_t height, int32_t format, uint16_t *pixels) {
    size_t index;
    for (index = 0; index < kPvrTextureSlots; ++index) {
        uintptr_t address;
        if (g_textureMemory[index].count)
            continue;
        njSetTextureInfo(g_textureInfos + index, pixels, format, width, height);
        njSetTextureName(g_textureNames + index, g_textureInfos + index, index, NJD_TEXATTR_TYPE_MEMORY | NJD_TEXATTR_GLOBALINDEX);
        {
NJS_TEXLIST textures;
        textures.textures = g_textureNames + index;
        textures.nbTexture = 1;
        address = ((uintptr_t)(pixels)) & ~((uintptr_t)(31));
        PurgeDataCache(((void *)(address)), width * height * 2 / 32 + 1);
        if (njLoadTexture(&textures) < 0)
            return -2;
        g_textureNameLow[index] = 0;
        g_textureNameHigh[index] = 0;
        return ((int32_t)(index));
    
}
}
    return -1;
}
#else

static int32_t AllocateSurfaceTexture(int32_t width, int32_t height, int32_t format);

static void PurgeSurfacePixels(ShenmueSurfaceBuffer *surface) {
    uintptr_t address;
    const int32_t width = ((int16_t)(surface->width));
    const int32_t height = ((int16_t)(surface->height));
    const int32_t bytes = ((int32_t)(((uint32_t)(width * height)) * 2U));
    address = ((uintptr_t)(surface->pixels)) & ~((uintptr_t)(31));
    PurgeDataCache(((void *)(address)), bytes / 32 + 1);
}

void ReleaseSpriteTexture(int32_t handle) {
    if (handle > 0 && handle < ((int32_t)(kTextureCellCount))) {
        --g_textureReferences[handle];
        if (g_textureReferences[handle] != 0xff && !g_textureReferences[handle]) {
            FreeTextureCell(handle);
        }
    }
}

#if defined(SHENMUE_S1_SHC) && (SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_JP))
void UploadSurfaceTexture(int32_t texture, uint16_t *pixels);
#else
static void UploadSurfaceTexture(int32_t texture, uint16_t *pixels);
#endif

#endif

void SurfaceUnlock(ShenmueSurfaceBuffer *surface) {
    if (--surface->updateDepth == 0) {
#if SHENMUE_IS_DEMO
        const uintptr_t address = ((uintptr_t)(surface->pixels)) & ~((uintptr_t)(31));
        const int32_t blocks = (surface->width * surface->height * 2) / 32 + 1;
        PurgeDataCache(((void *)(address)), blocks);
        njReLoadTextureNumG(surface->surfaces[surface->selectedSurface], surface->pixels, NJD_TEXATTR_TYPE_MEMORY, 0);
#else
        PurgeSurfacePixels(surface);
        UploadSurfaceTexture(surface->surfaces[surface->selectedSurface], surface->pixels);
#endif
    }
}

ShenmueSurfaceBuffer *SurfaceAllocation(int32_t width, int32_t height, int32_t layout, int32_t format) {
ShenmueSurfaceBuffer *surface;
    int32_t texture;

#if !(SHENMUE_IS_DEMO)
    uint32_t size;
    uint16_t *pixels;
#endif
#if SHENMUE_IS_DEMO
    const int32_t size = width * height * 2;
    uint16_t *const pixels = ((uint16_t *)(HLib_AllocHeapMemBlock(size, TASK_SHAD)));
    memset(pixels, 0, size);
    texture = AllocateSurfaceTexture(width, height, kSurfaceLayouts[layout] | kSurfaceFormats[format], pixels);
    if (texture == -1 || texture == -2) {
        HLib_FreeTaskDataDefault(((TaskData *)(pixels)));
        return nullptr;
    }
    ++g_textureReferences[texture];
#else
    texture = AllocateSurfaceTexture(width, height, kSurfaceLayouts[layout] | kSurfaceFormats[format]);
    if (texture == -1 || texture == -2)
        return nullptr;
    ++g_textureReferences[texture];
    size = ((uint32_t)(width)) * ((uint32_t)(height)) * 2U;
    pixels = ((uint16_t *)(HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(TASK_SHAD))));
    memset(pixels, 0, size);
#endif
    surface = ((ShenmueSurfaceBuffer *)(HLib_AllocHeapMemBlock(sizeof(ShenmueSurfaceBuffer), SHEN_NAME_VALUE(TASK_SURF))));
    surface->width = ((uint16_t)(width));
    surface->height = ((uint16_t)(height));
    surface->layout = ((uint8_t)(layout));
    surface->format = ((uint8_t)(format));
    surface->updateDepth = 0;
    surface->surfaces[0] = ((int16_t)(texture));
    surface->surfaces[1] = -1;
    surface->selectedSurface = 0;
    surface->pixels = pixels;
    return surface;
}

void SurfaceAllocateBackBuffer(ShenmueSurfaceBuffer *surface) {
#if SHENMUE_IS_DEMO
    const int32_t texture =
        AllocateSurfaceTexture(surface->width, surface->height, kSurfaceLayouts[surface->layout] | kSurfaceFormats[surface->format], surface->pixels);
#else
    const int32_t texture = AllocateSurfaceTexture(
        ((int16_t)(surface->width)), ((int16_t)(surface->height)), kSurfaceLayouts[surface->layout] | kSurfaceFormats[surface->format]);
#endif

    ++g_textureReferences[texture];
    surface->surfaces[1] = ((int16_t)(texture));
}

void SurfaceRelease(ShenmueSurfaceBuffer *surface) {
    if (surface->surfaces[0] != -1)
        ReleaseSpriteTexture(surface->surfaces[0]);
    if (surface->surfaces[1] != -1)
        ReleaseSpriteTexture(surface->surfaces[1]);
    HLib_FreeTaskDataDefault(((TaskData *)(surface->pixels)));
    HLib_FreeTaskDataDefault(((TaskData *)(surface)));
}

uint16_t *SurfaceLock(ShenmueSurfaceBuffer *surface) {
    ++surface->updateDepth;
    return surface->pixels;
}

int32_t SurfaceDetachTexture(ShenmueSurfaceBuffer *surface) {
    const int32_t texture = surface->surfaces[0];
    if (surface->surfaces[1] != -1)
        ReleaseSpriteTexture(surface->surfaces[1]);
    HLib_FreeTaskDataDefault(((TaskData *)(surface->pixels)));
    HLib_FreeTaskDataDefault(((TaskData *)(surface)));
    return texture;
}

int32_t SurfaceDisplayedTexture(const ShenmueSurfaceBuffer *surface) {
    return surface->surfaces[surface->selectedSurface ^ 1];
}

void SurfaceSwap(ShenmueSurfaceBuffer *surface) {
    surface->selectedSurface ^= 1;
}

#if !(SHENMUE_IS_DEMO)

#if defined(SHENMUE_S1_SHC) && (SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_JP))
void UploadSurfaceTexture(int32_t texture, uint16_t *pixels) {
#else
static void UploadSurfaceTexture(int32_t texture, uint16_t *pixels) {
#endif
    kmLoadTexture(&g_textureCellStorage[texture].surface, ((Uint32 *)(pixels)), 0, 0);
}

static int32_t AllocateSurfaceTexture(int32_t width, int32_t height, int32_t format) {
    TextureCell *const cell = AllocateTextureCell();
    if (!cell)
        return -1;
    if (kmCreateTextureSurface(&cell->surface, width, height, format) != 0)
        return -2;
    PublishTextureCell(g_textureCellStorage + cell->handle);
    cell->nameLow = 0xffffffffU;
    cell->nameHigh = 0xfffffffeU;
    cell->allocationType = 1;
    ++g_textureUploadCount;
    return cell->handle;
}

#endif

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const uint32_t kSurfaceLayouts[2] = {0x900, 0x100};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const uint32_t kSurfaceFormats[4] = {0, 1, 2, 3};
#endif
