#include "platform/dc/texture_dc.h"
#ifdef _STRICT_UNION_
#define KMS_U0 u0.
#define KMS_U1 u1.
#else
#define KMS_U0
#define KMS_U1
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include <string.h>

#pragma section ALIGN32
NJS_TEXMEMLIST g_textureMemory[kTextureSlots] = SHEN_ZERO;
#pragma section
#if SHENMUE_IS_DEMO || SHENMUE_DC_HOST
NJS_TEXNAME g_textureNames[kTextureSlots] = SHEN_ZERO;
NJS_TEXINFO g_textureInfos[kTextureSlots] = SHEN_ZERO;
#endif
uint32_t g_textureNameLow[kTextureSlots] = SHEN_ZERO;
uint32_t g_textureNameHigh[kTextureSlots] = SHEN_ZERO;
#if SHENMUE_IS_DEMO || SHENMUE_DC_HOST
uint8_t g_textureReferences[kTextureSlots] = SHEN_ZERO;
#else
uint8_t g_textureReferences[kTextureSlots];
#endif

#if SHENMUE_IS_S1
TextureCell g_defaultTextureSurface = SHEN_ZERO;


#if defined(SHENMUE_S1_SHC)
void InitializeDefaultTextureSurface() {
    KMSURFACEDESC *surface = &g_defaultTextureSurface.surface;
    kmCreateTextureSurface(surface, kDefaultTextureImage.width, kDefaultTextureImage.height, kDefaultTextureImage.type);
    kmLoadTexture(surface, (Uint32 *)kDefaultTextureImage.pixels, 0, 0);
    PublishTextureCell(&g_defaultTextureSurface);
}
#else
static uint32_t TextureDimensionBits(uint32_t dimension) {
    switch (dimension) {
    case 8:
        return 0;
    case 16:
        return 1;
    case 32:
        return 2;
    case 64:
        return 3;
    case 128:
        return 4;
    case 256:
        return 5;
    case 512:
        return 6;
    case 1024:
        return 7;
    default:
        return dimension;
    }
}

void InitializeDefaultTextureSurface() {
    uint32_t flags;
    KMSURFACEDESC *surface = &g_defaultTextureSurface.surface;
    kmCreateTextureSurface(surface, kDefaultTextureImage.width, kDefaultTextureImage.height, kDefaultTextureImage.type);
    kmLoadTexture(surface, (Uint32 *)(kDefaultTextureImage.pixels), 0, 0);
    g_defaultTextureSurface.tsp = (TextureDimensionBits(surface->KMS_U0 USize) << 3U) | TextureDimensionBits(surface->KMS_U1 VSize);
    flags = surface->fSurfaceFlags;
    g_defaultTextureSurface.texture = ((flags & 2U) << 23U) | ((uint32_t)((flags & 1U) != 0) << 31U) | ((flags & 8U) << 27U) |
        (surface->PixelFormat & 0x38000000U) | ((~flags & 4U) << 24U) | ((flags & 16U) << 21U) | ((uintptr_t)(surface->pSurface) >> 3U);
}
#endif
#endif

#if SHENMUE_IS_DEMO
void SetModelTextureIds(void *data, int32_t count) {
    int32_t index;
    const NJS_TEXNAME *const textures = (const NJS_TEXNAME *)(data);
    for (index = 0; index < count; ++index) {
        uint32_t name[2];
        int32_t texture = 0;
        size_t slot;
        memcpy(name, textures[index].filename, sizeof(name));
        for (slot = 0; slot < kTextureSlots; ++slot) {
            if (g_textureMemory[slot].count && g_textureNameLow[slot] == name[0] && g_textureNameHigh[slot] == name[1]) {
                texture = (int16_t)(g_textureMemory[slot].globalIndex);
                break;
            }
        }
        g_modelTextureIds[index] = texture;
    }
}

#else
void SetPackageModelTextureIds(const int32_t *packageTextures, void *data, int32_t count, int32_t *output) {
    int32_t index;
    const NJS_TEXNAME *textures;
    if (!packageTextures)
        return;
    textures = (const NJS_TEXNAME *)(data);
#if defined(SHENMUE_S1_SHC)
    for (index = 0; index < count; ++index, ++textures) {
        const uint32_t *name = (const uint32_t *)textures->filename;
#else
    for (index = 0; index < count; ++index) {
        const uint32_t *name = (const uint32_t *)(textures[index].filename);
#endif
        const uint32_t high = name[1];
        const uint32_t low = name[0];
        const int32_t *texture = packageTextures;
        while (*texture >= 0) {
#if defined(SHENMUE_S1_SHC)
            if (g_textureCellStorage[*texture].nameLow == low && g_textureCellStorage[*texture].nameHigh == high)
#else
            if (g_textureNameLow[*texture] == low && g_textureNameHigh[*texture] == high)
#endif
                break;
            ++texture;
        }
        if (*texture >= 0)
            output[index] = *texture;
        else
            output[index] = -1;
    }
}
#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void BindModelTexture(ModelPolygonContext *context, int32_t texture) {
    const TextureCell *cell = &g_textureCellStorage[texture];
    context->tsp = (context->tsp & 0xffffffc0U) | cell->tsp;
    context->texture = cell->texture;
}

void BindDefaultModelTexture(ModelPolygonContext *context) {
    context->tsp = (context->tsp & 0xffffffc0U) | g_defaultTextureSurface.tsp;
    context->texture = (context->texture & 0xf8000000U) | g_defaultTextureSurface.texture;
}
#else
void BindModelTexture(ModelPolygonContext *context, int32_t texture) {
    const NJS_TEXMEMLIST *memory = &g_textureMemory[texture];
    context->tsp = (context->tsp & 0xffffffc0U) | memory->tspparambuffer;
    context->texture = memory->texparambuffer;
}
#endif


#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_S1)
static const uint32_t kDefaultTexturePixels[32] = {UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX,
    UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX,
    UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX};

const TextureImage kDefaultTextureImage = {8, 8, KM_TEXTURE_TWIDDLED | KM_TEXTURE_RGB565, kDefaultTexturePixels};
#endif
