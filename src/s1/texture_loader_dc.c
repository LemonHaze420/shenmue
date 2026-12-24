#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/texture_loader_dc.h"
#include "platform/dc/ninja_dc.h"
#include "common/types_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/scrl_dc.h"
#include "s1/pvr_decoder_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/texture_dc.h"

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

CachedTextureSurfaces g_cachedTextureSurfaces = SHEN_ZERO;

uint32_t g_skyLuminanceEnabled = 0;
uint16_t g_skyLuminanceHigh = 0;
uint16_t g_skyLuminanceMiddle = 0;
uint16_t g_skyLuminanceLow = 0;

enum { kPvrTextureSlots = kTextureSlots };

static void ConvertTextureLuminance(uint32_t *texture) {
    PvrHeader *header;
    int32_t width;
    int32_t height;
    uint16_t *pixel;
    int32_t row;
    if (*texture == SHEN_NAME4('G', 'B', 'I', 'X'))
        texture += 3;
    header = ((PvrHeader *)(texture));
    width = ((int16_t)(header->width));
    height = ((int16_t)(header->height));
    if (header->dataFormat == 3) {
        width = 4;
        height = 256;
    }
    if (header->pixelFormat > 2)
        return;
    pixel = ((uint16_t *)(&(*header) + 1));
    for (row = 0; row < height; ++row) {
        int32_t column;
        for (column = 0; column < width; ++column, ++pixel)
            *pixel = ConvertLuminanceTexel(*pixel, header->pixelFormat);
    }
}

void InitializeCachedTextureSurfaces() {
    CachedTextureSurfaces *const cache = &g_cachedTextureSurfaces;
    *cache->references = 0;
    cache->references[1] = 0;
    memset(cache->surfaces, 0, sizeof(NJS_TEXSURFACE));
    memset(&cache->surfaces[1], 0, sizeof(NJS_TEXSURFACE));
    *cache->active = nullptr;
    cache->active[1] = nullptr;
    **cache->dimensions = 0;
    cache->dimensions[0][1] = 0;
    cache->dimensions[1][0] = 0;
    cache->dimensions[1][1] = 0;
}

void InitializePvrTextureSlotStorage() {
    njInitTexture(g_textureMemory, kPvrTextureSlots);
    {
    int32_t index;
    for (index = 0; index < (int32_t)(sizeof(g_textureReferences) / sizeof(g_textureReferences[0])); ++index)
        g_textureReferences[index] = 0;
}
}

void BindSpriteTexture(int32_t slot) {
    NJS_TEXLIST textures;
    textures.textures = g_textureNames + slot;
    textures.nbTexture = 1;
    njSetTexture(&textures);
}

void ReleaseSpriteTexture(int32_t slot) {
    if (slot > 0 && slot < ((int32_t)(kPvrTextureSlots))) {
        --g_textureReferences[slot];
        if (g_textureReferences[slot] != 0xff && !g_textureReferences[slot])
            njReleaseTextureNumG(slot);
    }
}

#if !MATCHING && SHENMUE_IS_DEMO
int kmGarbageCollectTexture();
#endif

void FreeAllTextureResources() {
    njReleaseTextureAll();
    njReleaseCacheTextureAll();
    kmGarbageCollectTexture();
    ReleaseCachedTextureSurfaces();
    {
    int32_t index;
    for (index = 0; index < (int32_t)(sizeof(g_textureReferences) / sizeof(g_textureReferences[0])); ++index)
        g_textureReferences[index] = 0;
}
}

int32_t LoadTEXN(void *data) {
    size_t index;
    uint32_t *texture;
    int32_t textureBytes;
    const uint32_t *const header = ((const uint32_t *)(data));
    for (index = 0; index < kPvrTextureSlots; ++index) {
        if (g_textureMemory[index].count && g_textureNameLow[index] == header[2] && g_textureNameHigh[index] == header[3]) {
            if (g_textureReferences[index] != 0xff)
                ++g_textureReferences[index];
            return ((int32_t)(index));
        }
    }
    texture = ((uint32_t *)(header + 4));
    while (*texture != SHEN_NAME4('P', 'V', 'R', 'T') && *texture != SHEN_NAME4('G', 'B', 'I', 'X'))
        ++texture;
    {
const PvrHeader *const pvr = ((PvrHeader *)(*texture == SHEN_NAME4('G', 'B', 'I', 'X') ? texture + 3 : texture));
    textureBytes = ((int16_t)(pvr->width)) * ((int16_t)(pvr->height)) * 2;
    PurgeDataCache(((void *)(((uintptr_t)(pvr + 1)) & ~((uintptr_t)31))), textureBytes / 32 + 1);
    if (g_skyLuminanceEnabled)
        ConvertTextureLuminance(texture);
    { size_t index = 0;
for (; index < kPvrTextureSlots; ++index) {
        int32_t format;
        if (g_textureMemory[index].count)
            continue;
        format = pvr->pixelFormat | (pvr->dataFormat << 8);
        if ((format & NJD_TEXFMT_TYPE_MASK) == 0x0a00)
            format = (format & NJD_TEXFMT_COLOR_MASK) | NJD_TEXFMT_RECTANGLE;
        njSetTextureInfo(g_textureInfos + index, ((Uint16 *)(((PvrHeader *)(pvr)) + 1)), format, ((int16_t)(pvr->width)), ((int16_t)(pvr->height)));
        njSetTextureName(g_textureNames + index, g_textureInfos + index, index, NJD_TEXATTR_TYPE_MEMORY | NJD_TEXATTR_GLOBALINDEX);
        {
NJS_TEXLIST list;
    list.textures = g_textureNames + index;
    list.nbTexture = 1;
        if (njLoadTexture(&list) < 0)
            return -1;
        g_textureNameLow[index] = header[2];
        g_textureNameHigh[index] = header[3];
        if (g_textureReferences[index] != 0xff)
            ++g_textureReferences[index];
        return ((int32_t)(index));
    
}
}
}
    return -1;

}
}

int32_t LoadSpriteTextureList(void *data, uint32_t size, int32_t *surfaces) {
    int32_t count;
    SHEN_BYTE *cursor = ((SHEN_BYTE *)(data));
    const SHEN_BYTE *const end = cursor + size;
    count = 0;
    while (cursor < end) {
        uint32_t tag;
        uint32_t length;
        memcpy(&tag, cursor, sizeof(tag));
        if (!tag)
            break;
        surfaces[count++] = LoadTEXN(cursor);
        memcpy(&length, cursor + 4, sizeof(length));
        cursor += length;
    }
    return count;
}

#endif
