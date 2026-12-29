#include "shenmue_dc.h"

#ifdef _STRICT_UNION_
#define KMS_USIZE uSize.
#else
#define KMS_USIZE
#endif
#include "s1/texture_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "platform/dc/texture_dc.h"
#include "s1/pvr_decoder_dc.h"
#include "s1/texture_loader_dc.h"
#include <string.h>

#if defined(SHENMUE_S1_SHC)
int32_t AdmitDirectTexture(const uint32_t *texture);
int32_t AdmitCachedTexture(const uint32_t *texture);
int32_t AdmitPersistentTexture(const uint32_t *texture);

#if SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_JP)
void PurgeTexturePayload(uint32_t *payload) {
#else
static void PurgeTexturePayload(uint32_t *payload) {
#endif
    if (*payload == SHEN_NAME_VALUE(TEXTURE_GBIX))
        payload += 3;
    PurgeDataCache((void *)((uintptr_t)(payload + 4) & ~(uintptr_t)31),
                   ((int16_t)((const PvrHeader *)payload)->height * (int16_t)((const PvrHeader *)payload)->width * 2) / 32 + 1);
}
#else
    int
    njCheckTextureFormatLow(KMSURFACEDESC *surface, int width, int height, unsigned type);
#endif

static const uint32_t *FindTexturePayload(const uint32_t *texture) {
    while (*texture != SHEN_NAME_VALUE(TEXTURE_PVR) && *texture != SHEN_NAME_VALUE(TEXTURE_GBIX))
        ++texture;
    return texture;
}

static void ConvertTextureLuminance(uint32_t *texture) {
    uint32_t *payload;
    const PvrHeader *header;
    int32_t width;
    int32_t height;
    uint16_t *pixel;
    int32_t x;
    if (FindTextureCell(texture[2], texture[3]))
        return;
    payload = ((uint32_t *)(FindTexturePayload(texture + 4)));
    if (*payload == SHEN_NAME_VALUE(TEXTURE_GBIX))
        payload += 3;
    header = ((const PvrHeader *)(payload));
    width = ((int16_t)(header->width));
    height = ((int16_t)(header->height));
    if (header->dataFormat == 3) {
        width = 4;
        height = 256;
    }
    if (header->pixelFormat > 2)
        return;
    pixel = ((uint16_t *)(payload + 4));
    for (x = 0; x < width; ++x) {
        int32_t y;
        for (y = 0; y < height; ++y, ++pixel)
            *pixel = ConvertLuminanceTexel(*pixel, header->pixelFormat);
    }
}

#if defined(SHENMUE_S1_SHC)
int32_t LoadTEXN(void *data) {
    int32_t handle;
    uint32_t *const texture = (uint32_t *)data;
    PurgeTexturePayload(texture + 4);
    if (g_skyLuminanceEnabled)
        ConvertTextureLuminance(texture);
    if (g_spriteTextureBank == 0)
        handle = AdmitDirectTexture(texture);
    else if (g_spriteTextureBank == 1)
        handle = AdmitCachedTexture(texture);
    else
        handle = AdmitPersistentTexture(texture);
    if (handle >= 0) {
        uint8_t *count = &g_textureReferences[handle];
        if (*count < 0xff)
            ++*count;
    }
    return handle;
}

int32_t LoadSpriteTextureList(void *data, int32_t *surfaces) {
    uint32_t *cursor = (uint32_t *)data;
    int32_t count = 0;
    for (;;) {
        if (*cursor != SHEN_NAME_VALUE(TEXTURE_TEXN))
            break;
        surfaces[count] = LoadTEXN(cursor);
        cursor = (uint32_t *)((SHEN_BYTE *)cursor + cursor[1]);
        ++count;
    }
    return count;
}

int32_t LoadSpriteTextureListSized(void *data, uint32_t size, int32_t *surfaces) {
    int32_t count;
    uint32_t *cursor = (uint32_t *)data;
    const SHEN_BYTE *const end = (const SHEN_BYTE *)data + size;
    count = 0;
    while ((const SHEN_BYTE *)cursor < end && *cursor) {
        surfaces[count] = LoadTEXN(cursor);
        cursor = (uint32_t *)((SHEN_BYTE *)cursor + cursor[1]);
        ++count;
    }
    return count;
}
#else
static int32_t ReadTextureSurface(const uint32_t *payload, TextureCell *cell, bool cached) {
    PvrHeader header;
    uint32_t format;
    if (*payload == SHEN_NAME_VALUE(TEXTURE_GBIX))
        payload += 3;

    memcpy(&header, payload, sizeof(header));
    if (header.dataFormat == 0x0a)
        header.dataFormat = 0x09;
    format = header.pixelFormat | (((uint32_t)(header.dataFormat)) << 8U);
    if (cached) {
        cell->surface.pSurface = ((Uint32 *)(g_textureCacheCursor));
        njCheckTextureFormatLow(&cell->surface, ((int16_t)(header.width)), ((int16_t)(header.height)), format);
        g_textureCacheCursor = (g_textureCacheCursor + cell->surface.KMS_USIZE dwTextureSize + 0x7ffU) & ~((uintptr_t)(0x7ff));
    } else if (kmCreateTextureSurface(&cell->surface, ((int16_t)(header.width)), ((int16_t)(header.height)), format) != 0) {
        ++g_textureUploadFailureCount;
        return -1;
    }
    kmLoadTexture(&cell->surface, ((uint32_t *)(payload + 4)), 0, 0);
    ++g_textureUploadCount;
    return 0;
}

static int32_t AdmitTexture(const uint32_t *texture, int32_t bank) {
    const uint32_t nameLow = texture[2];
    const uint32_t nameHigh = texture[3];
    const uint32_t *const payload = FindTexturePayload(texture + 4);
    TextureCell *cell;
    if (!bank || (bank == 1 && !g_textureCacheForceNew)) {
        TextureCell *const existing = FindReusableTextureCell(nameLow, nameHigh);
        if (existing)
            return existing->handle;
    }
    cell = AllocateTextureCell();
    if (!cell)
        return -1;
    if (bank != 0 && bank != 1)
        g_textureCacheCursor = g_persistentTextureBase + ((uintptr_t)(g_persistentTextureUsed));
    if (ReadTextureSurface(payload, cell, bank != 0) == -1)
        return -1;
    if (bank != 0 && bank != 1) {
        g_persistentTextureUsed = ((int32_t)(g_textureCacheCursor - g_persistentTextureBase));
        if (g_persistentTextureUsed > ((int32_t)(g_persistentTextureSurface.KMS_USIZE dwTextureSize * 2U)))
            return -2;
    }
    PublishTextureCell(cell);
    cell->nameLow = nameLow;
    cell->nameHigh = nameHigh;
    cell->allocationType = bank == 0 ? 1 : bank == 1 ? 2 : 4;
    g_textureNameLow[cell->handle] = nameLow;
    g_textureNameHigh[cell->handle] = nameHigh;
    return cell->handle;
}

int32_t LoadSpriteTextureListSized(void *data, uint32_t size, int32_t *surfaces) {
    int32_t count;
    uint32_t *cursor = ((uint32_t *)(data));
    const SHEN_BYTE *const end = ((SHEN_BYTE *)(cursor)) + size;
    count = 0;
    while (((const SHEN_BYTE *)(cursor)) < end && *cursor) {
        surfaces[count++] = LoadTEXN(cursor);
        cursor = ((uint32_t *)(((SHEN_BYTE *)(cursor)) + cursor[1]));
    }
    return count;
}

int32_t LoadTEXN(void *data) {
    uint32_t *payload;
    const PvrHeader *header;
    int32_t bytes;
    int32_t handle;
    uint32_t *const texture = ((uint32_t *)(data));
    payload = texture + 4;
    if (*payload == SHEN_NAME_VALUE(TEXTURE_GBIX))
        payload += 3;
    header = ((const PvrHeader *)(payload));
    bytes = ((int16_t)(header->width)) * ((int16_t)(header->height)) * 2;
    PurgeDataCache(((void *)(((uintptr_t)(payload + 4)) & ~((uintptr_t)(31)))), bytes / 32 + 1);
    if (g_skyLuminanceEnabled)
        ConvertTextureLuminance(texture);
    handle = AdmitTexture(texture, g_spriteTextureBank);
    if (handle >= 0 && g_textureReferences[handle] != 0xff)
        ++g_textureReferences[handle];
    return handle;
}

int32_t LoadSpriteTextureList(void *data, int32_t *surfaces) {
    uint32_t *cursor = ((uint32_t *)(data));
    int32_t count = 0;
    while (*cursor == SHEN_NAME_VALUE(TEXTURE_TEXN)) {
        surfaces[count++] = LoadTEXN(cursor);
        cursor = ((uint32_t *)(((SHEN_BYTE *)(cursor)) + cursor[1]));
    }
    return count;
}
#endif

#endif
