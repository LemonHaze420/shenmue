#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/texture_loader_dc.h"
#include "platform/dc/weather_texture_dc.h"
#include "s1/task/effe_weather_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/pvr_decoder_dc.h"
#include <string.h>

#if SHENMUE_IS_DEMO

void ReleaseCachedTextureSurface(int32_t surface, int32_t index) {
    uint32_t references;
    CachedTextureSurfaces *cache;
    if (!surface)
        return;
    cache = &g_cachedTextureSurfaces;
    if (!index)
        references = *cache->references;
    else
        references = cache->references[1];
    if (!--references) {
        kmFreeTexture(((KMSURFACEDESC *)(surface)));
        if (!index) {
            *cache->active = nullptr;
            memset(&cache->surfaces[0], 0, sizeof(NJS_TEXSURFACE));
        } else {
            cache->active[1] = nullptr;
            memset(&cache->surfaces[1], 0, sizeof(NJS_TEXSURFACE));
        }
    }
    if (!index)
        *cache->references = references;
    else
        cache->references[1] = references;
}

NJS_TEXSURFACE *CreateCachedTextureSurface(int32_t width, int32_t height, int32_t format, const void *pixels, int32_t index) {
    uint32_t references;
    NJS_TEXSURFACE *surface;
    CachedTextureSurfaces *const cache = &g_cachedTextureSurfaces;
    if (!index) {
        references = *cache->references;
        surface = &cache->surfaces[0];
        *cache->active = surface;
    } else {
        references = cache->references[1];
        surface = &cache->surfaces[1];
        cache->active[1] = surface;
    }
    if (!references) {
        if (kmCreateTextureSurface(((KMSURFACEDESC *)(surface)), width, height, ((KMTEXTURETYPE)(format))))
            return nullptr;
        if (kmLoadTexture(((KMSURFACEDESC *)(surface)), ((Uint32 *)(pixels)), 0, 0))
            return nullptr;
        if (!index) {
            **cache->dimensions = width;
            cache->dimensions[0][1] = height;
        } else {
            cache->dimensions[1][0] = width;
            cache->dimensions[1][1] = height;
        }
    }
    ++references;
    if (!index)
        *cache->references = references;
    else
        cache->references[1] = references;
    return surface;
}

void FreeCachedTextureSurface(NJS_TEXSURFACE *surface) {
    if (surface)
        kmFreeTexture(((KMSURFACEDESC *)(surface)));
}

void ReleaseCachedTextureSurfaces() {
    CachedTextureSurfaces *const cache = &g_cachedTextureSurfaces;
    FreeCachedTextureSurface(*cache->active);
    FreeCachedTextureSurface(cache->active[1]);
    *cache->active = nullptr;
    cache->active[1] = nullptr;
    memset(&cache->surfaces[0], 0, sizeof(NJS_TEXSURFACE));
    memset(&cache->surfaces[1], 0, sizeof(NJS_TEXSURFACE));
    **cache->dimensions = 0;
    cache->dimensions[0][1] = 0;
    cache->dimensions[1][0] = 0;
    cache->dimensions[1][1] = 0;
}

NJS_TEXSURFACE *GetCachedTextureSurface(int32_t index) {
    CachedTextureSurfaces *const cache = &g_cachedTextureSurfaces;
    if (!index)
        return *cache->active;
    return cache->active[1];
}

const uint32_t *GetCachedTextureDimensions(int32_t index) {
    CachedTextureSurfaces *const cache = &g_cachedTextureSurfaces;
    if (!index)
        return *cache->dimensions;
    return cache->dimensions[1];
}

#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "s1/texture_retail_dc.h"
#include "s1/task/effe_material_dc.h"

void CreateDDSorPVR(const void *file) {
    const uint32_t *texture = (const uint32_t *)file;
    if (*texture == SHEN_NAME_VALUE(TEXTURE_GBIX))
        texture += 3;
    CreateWeatherTextureSurface((int16_t)((const PvrHeader *)texture)->width, (int16_t)((const PvrHeader *)texture)->height,
                                texture[2], texture + 4, 0);
}

void EFFE_SetSnowDrawEnabled(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled)
            node->snow.flags |= 0x80000000U;
        else
            node->snow.flags &= 0x7fffffffU;
    }
}

void EFFE_SetSnowCallbacksEnabled(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled)
            node->snow.flags &= ~kWeatherCallbacksSuppressed;
        else
            node->snow.flags |= kWeatherCallbacksSuppressed;
    }
}

void EFFE_SetSnowCountMode(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled)
            node->snow.flags |= 1U;
        else
            node->snow.flags &= ~1U;
    }
}

int32_t EFFE_GetSnowCountMode(const WeatherNodeData *node) {
    if (!node)
        return 0;
    return node->snow.flags & 1U;
}

void EFFE_SetSnowBlending(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled) {
            EnableWeatherBlend(&node->snow.material);
            EnableWeatherAlpha(&node->snow.material);
            SetWeatherBlendMode(&node->snow.material, 0x94000000U);
            node->snow.flags |= 0x40000000U;
        } else {
            DisableWeatherBlend(&node->snow.material);
            DisableWeatherAlpha(&node->snow.material);
            SetWeatherBlendMode(&node->snow.material, 0x20000000U);
            node->snow.flags &= ~0x40000000U;
        }
    }
}

void EFFE_SetSnowFiltering(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled) {
            ModelPolygonContext *header = &node->snow.material;
            uint32_t *tsp = &header->tsp;
            *tsp = (*tsp & 0xffff9fffU) | 0x2000U;
        } else
            node->snow.material.tsp &= 0xffff9fffU;
    }
}

static int32_t BindSnowTexture(WeatherNodeData *node) {
    int32_t widthBits;
    int32_t heightBits;
    int32_t width;
    int32_t height;
    const NJS_TEXSURFACE *surface;
    const uint32_t *dimensions;
    uint32_t size;
    uint32_t flags;
    uint32_t texture;
    node->snow.textureReference = GetWeatherTextureSurface(0);
    surface = (const NJS_TEXSURFACE *)node->snow.textureReference;
    node->snow.material.flags = 0xa0000002U;
    dimensions = GetWeatherTextureDimensions(0);
    width = (int32_t)*dimensions++;
    height = (int32_t)*dimensions;
    for (widthBits = 0; width; width >>= 1)
        ++widthBits;
    widthBits -= 4;
    size = (uint32_t)(widthBits * 8);
    for (heightBits = 0; height; height >>= 1)
        ++heightBits;
    heightBits -= 4;
    size = (size & ~7U) | (uint32_t)heightBits;
    flags = surface->fSurfaceFlags;
    texture = (((flags & 1U) << 31) & 0xbfffffffU) | ((flags & 8U) << 27);
    texture = (texture & 0xc7ffffffU) | (surface->PixelFormat & 0x38000000U);
    texture = (texture & 0xfbffffffU) | ((~(flags & 4U) & 4U) << 24);
    texture = (texture & 0xfdffffffU) | ((flags & 16U) << 21);
    texture = (texture & 0xfeffffffU) | ((flags & 2U) << 23);
    texture = (texture & 0xff800000U) | ((uint32_t)(((int32_t)(surface->pSurface)) >> 3));
    node->snow.material.flags |= 8U;
    node->snow.material.isp = 0x8a800000U;
    node->snow.material.tsp = 0x940242c0U | size;
    node->snow.material.texture = texture;
    node->snow.flags |= 0x04000000U;
    return 1;
}
#else
static void BindSnowTexture(WeatherNodeData *node, const NJS_TEXSURFACE *surface) {
    int32_t widthBits;
    int32_t heightBits;
    uint32_t value;
    uint32_t size;
    uint32_t flags;
    uint32_t texture;
#if SHENMUE_IS_S1
    const uint32_t *const dimensions = GetWeatherTextureDimensions(0);
#else
    const uint32_t *const dimensions = GetCachedTextureDimensions(0);
#endif
    widthBits = 0, heightBits = 0;
    for (value = dimensions[0]; value; value >>= 1)
        ++widthBits;
    for (value = dimensions[1]; value; value >>= 1)
        ++heightBits;
    widthBits -= 4;
    heightBits -= 4;
    size = (((uint32_t)(widthBits * 8)) & ~7U) | ((uint32_t)(heightBits));
    flags = surface->fSurfaceFlags;
    texture = (((flags & 1U) << 31) & 0xbfffffffU) | ((flags & 8U) << 27);
    texture = (texture & 0xc7ffffffU) | (surface->PixelFormat & 0x38000000U);
    texture = (texture & 0xfbffffffU) | ((~flags & 4U) << 24);
    texture = (texture & 0xfdffffffU) | ((flags & 16U) << 21);
    texture = (texture & 0xfeffffffU) | ((flags & 2U) << 23);
#if SHENMUE_IS_S1
    texture = (texture & 0xff800000U) | ((uint32_t)(((int32_t)(surface->pSurface)) >> 3));
#else
    texture = (texture & 0xff800000U) | (((uint32_t)(surface->pSurface)) >> 3);
#endif
    node->snow.material.flags = 0xa000000aU;
    node->snow.material.isp = 0x8a800000U;
    node->snow.material.tsp = 0x940242c0U | size;
    node->snow.material.texture = texture;
    node->snow.flags |= 0x04000000U;
}
#endif

#if SHENMUE_IS_DEMO

int32_t EFFE_SetSnowTexture(WeatherNodeData *node, int32_t width, int32_t height, int32_t format, const void *pixels) {
    node->snow.textureReference = CreateCachedTextureSurface(width, height, format, pixels, 0);
    if (!node->snow.textureReference)
        return 0;
    BindSnowTexture(node, (const NJS_TEXSURFACE *)(node->snow.textureReference));
    return 1;
}

void EFFE_LoadSnowTexture(WeatherNodeData *node, void *file) {
    PvrHeader *header;
    uint32_t format;
    SHEN_BYTE * base;
    SHEN_BYTE *cursor;
    SHEN_BYTE *texture;

    if (!node)
        return;
    base = ((SHEN_BYTE *)(file));
    cursor = base;
    
    for (;;) {
        const shen_name tag = *((const shen_name *)(cursor));
        if (tag == SHEN_NAME4('T', 'E', 'X', 'N'))
            texture = cursor + 0x10;
        if (tag == SHEN_NAME4('P', 'T', 'R', 'L')) {
            int32_t index;
            const int32_t count = *((const int32_t *)(cursor + 8));
            const uint32_t *const offsets = ((const uint32_t *)(cursor + 12));
            for (index = 0; index < count; ++index) {
                uint32_t *const pointer = ((uint32_t *)(base + offsets[index]));
                if (*pointer)
                    *pointer += ((uint32_t)(base));
            }
            break;
        }
        cursor += *((const uint32_t *)(cursor + 4));
    }
    if (*((const shen_name *)(texture)) == SHEN_NAME4('G', 'B', 'I', 'X'))
        texture += 12;
    header = ((const PvrHeader *)(texture));
    format = *((const uint32_t *)(texture + 8));
    EFFE_SetSnowTexture(node, ((int16_t)(header->width)), ((int16_t)(header->height)), format, texture + 16);
}

#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void EFFE_InitializeSphereSnowMaterial(WeatherNodeData *node) {
    EFFE_InitializeSnowMaterial(node, EFFE_SpawnSphereSnow);
}

void EFFE_InitializeClippedSphereSnowMaterial(WeatherNodeData *node) {
    EFFE_InitializeSnowMaterial(node, EFFE_SpawnClippedSphereSnow);
}

void EFFE_InitializeVolumeSnowMaterial(WeatherNodeData *node) {
    EFFE_InitializeSnowMaterial(node, EFFE_SpawnVolumeSnow);
}
#endif

void EFFE_InitializeSnowMaterial(WeatherNodeData *node, void (*spawn)(WeatherSnowParticle *, WeatherNodeData *)) {
    int32_t index;
    WeatherSnowParticle *particles;
    node->snow.material.flags = 0xa0000002U;
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    node->snow.material.isp = 0x8a000000U;
    {
        ModelPolygonContext *header = &node->snow.material;
        uint32_t *isp = &header->isp;
        *isp = (*isp & 0xfc3fffffU) | ((int32_t)(header->flags & 15U) << 22);
    }
#else
    node->snow.material.isp = 0x8a800000U;
#endif
    node->snow.material.tsp = 0x208000c0U;
    node->snow.material.texture = 0;
    node->snow.flags = 0x88000000U;
    particles = ((WeatherSnowParticle *)(node->snow.pool.records));
    for (index = 0; index < node->snow.pool.capacity; ++index) {
        particles[index].flags = 0x40000000U;
        particles[index].update = spawn;
        particles[index].position.x = 0.0f;
        particles[index].position.y = 0.0f;
        particles[index].position.z = 0.0f;
        particles[index].velocity.x = 0.0f;
        particles[index].velocity.y = 0.0f;
        particles[index].velocity.z = 0.0f;
    }
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    BindSnowTexture(node);
    EFFE_SetSnowBlending(node, 1);
#else
#if SHENMUE_IS_S1
    node->snow.textureReference = GetWeatherTextureSurface(0);
    BindSnowTexture(node, (const NJS_TEXSURFACE *)(node->snow.textureReference));
#else
    if (!GetCachedTextureSurface(0)) {
        void *const file = ReadFile("weather", "PATR0YKG.MT5", SHEN_NAME4('D', 'R', 'O', 'P'));
        EFFE_LoadSnowTexture(node, file);
        HLib_FreeTaskDataDefault(((TaskData *)(file)));
    } else {
        EFFE_SetSnowTexture(node, 0, 0, 0, nullptr);
    }
#endif
    node->snow.material.flags |= 0x02000000U;
    node->snow.material.tsp |= 0x100000U;
    node->snow.material.tsp = (node->snow.material.tsp & 0xffffffU) | 0x94000000U;
    node->snow.flags |= 0x40000000U;
#endif
}

#endif
