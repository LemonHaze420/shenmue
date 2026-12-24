#include "s2/texture_cache_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/mt7.hpp"
#include "platform/dc/sdk.hpp"
#include "s2/pvr_chunk_names_dc.hpp"
#include <cstring>

extern "C" {
int kmStartVertexStrip(KMVERTEXBUFFDESC *buffer);
#if SHENMUE_S2_GCC295
int kmSetModifierRenderState(KMVERTEXCONTEXT *context);
int kmGarbageCollectTexture();
#endif
int kmSetVertex(KMVERTEXBUFFDESC *buffer, void *vertex, KMVERTEXTYPE type, Sint32 size);
extern KMVERTEXBUFFDESC g_ninjaVertexBuffer asm("__nj_vertex_buffer_");
}

namespace shenmue {
namespace s2 {

#if SHENMUE_S2_GCC295
std::uint32_t g_vertexPacketSizes[] = {
    sizeof(KMVERTEX0),  sizeof(KMVERTEX1),  sizeof(KMVERTEX2),  sizeof(KMVERTEX3),  sizeof(KMVERTEX4),  sizeof(KMVERTEX5),
    sizeof(KMVERTEX6),  sizeof(KMVERTEX7),  sizeof(KMVERTEX8),  sizeof(KMVERTEX9),  sizeof(KMVERTEX10), sizeof(KMVERTEX11),
    sizeof(KMVERTEX12), sizeof(KMVERTEX13), sizeof(KMVERTEX14), sizeof(KMVERTEX15), sizeof(KMVERTEX16), sizeof(KMVERTEX17)
};
#endif

TextureCacheSurface *g_textureCacheSurfaces = 0;

TextureIndexMap *g_textureIndexMap = 0;

std::uint32_t *g_textureCacheSlotMasks = 0;

std::int32_t g_textureCacheSurfaceCount = 0, g_textureCacheIndexCount = 0, g_textureCacheMaskWords = 0;

std::uint32_t g_textureCreationCount = 0;

TextureSourceCallback g_textureSourceCallback = 0;

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint8_t *g_lastLoadedTexturePixels = 0;
#endif

TextureCacheSurface g_defaultTextureSurface;

PvrChunkNames kPvrChunkNames = {kPvrtChunkName, kGbixChunkName};

PvrTextureHeader g_pvrTextureHeader;

std::int32_t g_sequentialTextureStatus;

std::int32_t g_boundTextureCacheSurface;

std::int32_t g_defaultTextureSurfaceInitialized = 0;

// @verified - d
void InitializeTextureSurfaceStorage(void *storage, std::int32_t count) {
    g_textureCacheSurfaces = static_cast<TextureCacheSurface *>(storage);
    g_textureCacheSurfaceCount = count;
    g_textureCreationCount = 0;
    dc::sdk::g_modelTextureIdBase = 0;
    TextureCacheSurface *surface = static_cast<TextureCacheSurface *>(storage);
    for (std::int32_t index = 0; index < count; ++index, ++surface) {
        surface->creationStatus = -1;
        surface->references = 0;
        surface->index = -1;
    }
}

// @verified - d
void InitializeTextureCache(void *storage, std::int32_t surfaceCount, std::int32_t indexCount) {
    ++surfaceCount;
    ++indexCount;
    InitializeTextureSurfaceStorage(storage, surfaceCount);
    storage = static_cast<std::byte *>(storage) + 8;
    TextureIndexMap *map = reinterpret_cast<TextureIndexMap *>(static_cast<TextureCacheSurface *>(storage) + surfaceCount);
    g_textureIndexMap = map;
    g_textureCacheSlotMasks = reinterpret_cast<std::uint32_t *>(map + indexCount);
    g_textureCacheMaskWords = (indexCount + 31) / 32;
    g_textureCacheIndexCount = indexCount - 1;
    std::int32_t index;
    for (index = -1; index < g_textureCacheIndexCount; ++index) {
        g_textureIndexMap[index].references = 0;
        g_textureIndexMap[index].surface = -1;
    }
    for (index = 0; index < g_textureCacheMaskWords; ++index)
        g_textureCacheSlotMasks[index] = 0;
    dc::sdk::g_modelTextureIdBase = 0;
}

// @verified - d
void ResetTextureCache() {
    ReleaseTextureCacheSurfaces();
    if (g_textureCacheIndexCount != 0) {
        std::int32_t index;
        for (index = -1; index < g_textureCacheIndexCount; ++index) {
            g_textureIndexMap[index].references = 0;
            g_textureIndexMap[index].surface = -1;
        }
        for (index = 0; index < g_textureCacheMaskWords; ++index)
            g_textureCacheSlotMasks[index] = 0;
    }
}

// @verified - d
void SetTextureIndexBase(std::int32_t base) {
    dc::sdk::g_modelTextureIdBase = base;
}

// @verified - d
std::int32_t ReloadTextureIndex(std::int32_t index, const void *pixels) {
    if (index >= 0)
        index += dc::sdk::g_modelTextureIdBase;
    if (g_textureIndexMap[index].references == 0)
        return 0;
    index = g_textureIndexMap[index].surface;
    if (g_textureCacheSurfaces[index].creationStatus != 0)
        return 0;
    if (kmLoadTexture(&g_textureCacheSurfaces[index].surface, static_cast<Uint32 *>(const_cast<void *>(pixels)), 0, 0) != 0)
        return 0;
    return 1;
}

// @verified - d
std::int32_t ReloadTextureIndexRequest(std::int32_t index, const NamedTextureRequest *requests, std::int32_t request) {
    return ReloadTextureIndex(index, requests[request].image.pixels);
}

namespace {

inline TextureCacheSurface *GetTextureCacheSurface(std::int32_t index) {
    const std::uintptr_t base = reinterpret_cast<std::uintptr_t>(g_textureCacheSurfaces);
    return reinterpret_cast<TextureCacheSurface *>(index * sizeof(TextureCacheSurface) + base);
}

} // namespace

std::int32_t CopyTextureIndexPixels(std::int32_t index, std::uint32_t *pixels) {
    if (index >= 0)
        index += dc::sdk::g_modelTextureIdBase;
    if (g_textureIndexMap[index].references == 0)
        return 0;
    index = g_textureIndexMap[index].surface;
    if (g_textureCacheSurfaces[index].creationStatus != 0)
        return 0;
    const TextureCacheSurface *const surface = GetTextureCacheSurface(index);
    const std::uint32_t *source = reinterpret_cast<const std::uint32_t *>(reinterpret_cast<std::uintptr_t>(surface->surface.pSurface) + 0xa4000000U);
    const std::int32_t count = surface->surface.Height * surface->surface.Width;
    for (std::int32_t texel = 0; texel < count; texel += 2)
        *pixels++ = *source++;
    return 1;
}

// @verified - d
std::uint32_t GetFreeTextureMemory() {
    KMUINT32 total, largest;
    kmGetFreeTextureMem(&total, &largest);
    return total;
}

// @verified - d
std::uint32_t GetLargestFreeTextureBlock() {
    KMUINT32 total, largest;
    kmGetFreeTextureMem(&total, &largest);
    return largest;
}

std::int32_t AllocateTextureCacheSurface() {
    for (std::int32_t word = 0; word < g_textureCacheMaskWords; ++word) {
        const std::uint32_t mask = g_textureCacheSlotMasks[word];
        if (mask == UINT32_MAX)
            continue;
        for (std::uint32_t offset = 0, bit = 1;; bit <<= 1, ++offset) {
            if (!(mask & bit)) {
                g_textureCacheSlotMasks[word] |= bit;
                return (word << 5) + offset;
            }
        }
    }
    return -1;
}

// @verified - d
void FreeTextureCacheSurface(std::int32_t index) {
    if (index >= 0) {
        const std::uint32_t bit = 1U << (index & 31);
        g_textureCacheSlotMasks[index >> 5] &= ~bit;
    }
}

// @verified - d
void BindTextureIndexPacketState(std::uint32_t *material, std::int32_t index) {
    const std::int32_t surface = g_textureIndexMap[index].surface;
    std::uint32_t word = material[2];
    word &= 0xffffffc0U;
    const TextureCacheSurface *const entry = g_textureCacheSurfaces + surface;
    word |= entry->tsp;
    const std::uint32_t tcw = entry->tcw;
    material[2] = word;
    material[3] = tcw;
}

#if SHENMUE_S2_GCC295
void CollectTextureCacheGarbage() {
    kmGarbageCollectTexture();
    TextureCacheSurface *surface = g_textureCacheSurfaces;
    for (std::int32_t index = 0; index < g_textureCacheSurfaceCount; ++index, ++surface) {
        if (!surface->creationStatus)
            BuildTextureSurfacePacketState(surface);
    }
}
#endif

// @verified - d
void SetTextureSourceCallback(TextureSourceCallback callback) {
    g_textureSourceCallback = callback;
}

// @verified - d
std::uint32_t CreateTextureCacheSurface(const TextureImage *image, std::int32_t index, const void *pixels) {
    TextureCacheSurface *const surface = &g_textureCacheSurfaces[index];
    ++g_textureCreationCount;
    surface->creationStatus = kmCreateTextureSurface(&surface->surface, image->width, image->height, static_cast<KMTEXTURETYPE>(image->type));
    if (!surface->creationStatus) {
        if (g_textureSourceCallback) {
            const void *const replacement = g_textureSourceCallback(image);
            if (replacement)
                pixels = replacement;
        }
        kmLoadTexture(&g_textureCacheSurfaces[index].surface, static_cast<Uint32 *>(const_cast<void *>(pixels)), 0, 0);
        return 0;
    }
    return 1;
}

// @verified - d
void CreateTextureSurfaces(std::int32_t count, const NamedTextureRequest *requests) {
    for (std::int32_t index = 0; index < count; ++index, ++requests) {
        CreateSequentialTextureSurface(requests->image.width, requests->image.height, requests->image.type, requests->image.pixels);
        UpdateTextureSurfacePacketState(index);
    }
}

// @verified - d
void CreateSequentialTextureSurface(std::int32_t width, std::int32_t height, std::uint32_t type, const void *pixels) {
    g_sequentialTextureStatus =
        kmCreateTextureSurface(&g_textureCacheSurfaces[g_textureCreationCount].surface, width, height, static_cast<KMTEXTURETYPE>(type));
    kmLoadTexture(&g_textureCacheSurfaces[g_textureCreationCount].surface, static_cast<Uint32 *>(const_cast<void *>(pixels)), 0, 0);
    ++g_textureCreationCount;
}

// @verified - d
void CreateTextureSurfacesFromOffsets(const NamedTextureRequest *requests, const std::byte *base, std::int32_t count) {
    for (std::int32_t index = 0; index < count; ++index, ++requests) {
        CreateSequentialTextureSurface(requests->image.width, requests->image.height, requests->image.type,
                                       base + (reinterpret_cast<std::uintptr_t>(requests->image.pixels) >> 2 << 2));
        UpdateTextureSurfacePacketState(index);
    }
}

namespace {

inline const std::byte *ReadPvrTextureHeader(const std::byte *data) {
    std::int32_t isGbix = 0;
    char signature[5];
    const char *source = reinterpret_cast<const char *>(data);
    signature[0] = *source++;
    signature[1] = *source++;
    signature[2] = *source++;
    signature[3] = *source;
    signature[4] = 0;
    if (!std::strcmp(signature, kPvrChunkNames[1]))
        isGbix = 1;
    const std::byte *pixels;
    const PvrTextureHeader *const header = reinterpret_cast<const PvrTextureHeader *>(data);
    if (isGbix == 1) {
        g_pvrTextureHeader = *reinterpret_cast<const PvrTextureHeader *>(data + 12);
        pixels = data + 28;
    } else {
        g_pvrTextureHeader = *header;
        pixels = data + 16;
    }
    if ((g_pvrTextureHeader.type & 0xff00) == 0xa00)
        g_pvrTextureHeader.type = (g_pvrTextureHeader.type & 0xff) | 0x900;
    return pixels;
}

} // namespace

std::int32_t LoadPvrTexture(const std::byte *data) {
    const std::byte *const pixels = ReadPvrTextureHeader(data);
    if (kmCreateTextureSurface(&g_textureCacheSurfaces[g_textureCreationCount].surface, g_pvrTextureHeader.width, g_pvrTextureHeader.height,
                               static_cast<KMTEXTURETYPE>(g_pvrTextureHeader.type)))
        return -1;
    UpdateTextureSurfacePacketState(g_textureCreationCount);
    kmLoadTexture(&g_textureCacheSurfaces[g_textureCreationCount].surface, reinterpret_cast<Uint32 *>(const_cast<std::byte *>(pixels)), 0, 0);
    g_textureCacheSurfaces[g_textureCreationCount].references = 1;
    ++g_textureCreationCount;
    return 0;
}

std::int32_t LoadPvrTextureAt(const std::byte *data, std::int32_t index) {
    const std::byte *const pixels = ReadPvrTextureHeader(data);
    if (kmCreateTextureSurface(&g_textureCacheSurfaces[index].surface, g_pvrTextureHeader.width, g_pvrTextureHeader.height,
                               static_cast<KMTEXTURETYPE>(g_pvrTextureHeader.type))) {
#if SHENMUE_DC_HOST
        __builtin_trap();
#else
        asm volatile("trapa #0x30");
#endif
        return -1;
    }
    UpdateTextureSurfacePacketState(index);
    kmLoadTexture(&g_textureCacheSurfaces[index].surface, reinterpret_cast<Uint32 *>(const_cast<std::byte *>(pixels)), 0, 0);
    g_textureCacheSurfaces[index].references = 1;
    return 0;
}

// @verified - d
void ReloadTextureCacheSurface(std::int32_t surfaceIndex, const void *pixels) {
    kmLoadTexture(&g_textureCacheSurfaces[surfaceIndex].surface, static_cast<Uint32 *>(const_cast<void *>(pixels)));
}

// @verified - d
void ReleaseTextureCacheSurface(std::int32_t index) {
    TextureCacheSurface &surface = g_textureCacheSurfaces[index];
    if (static_cast<std::int32_t>(surface.references) > 0 && --surface.references == 0) {
        if (surface.creationStatus == 0)
            kmFreeTexture(&surface.surface);
        surface.creationStatus = -1;
        surface.references = 0;
        surface.index = -1;
    }
}

// @verified - d
std::uint32_t GetTextureCreationCount() {
    return g_textureCreationCount;
}

void BindTextureCacheSurface(std::int32_t index) {
    if (index != g_boundTextureCacheSurface) {
        KMVERTEXCONTEXT *const context = g_ninjaCurrentContext;
        std::uint32_t tsp = context->TSPPARAMBUFFER;
        std::uint32_t texture = context->TexturePARAMBUFFER;
        tsp &= ~63U;
        const TextureCacheSurface *const surface = GetTextureCacheSurface(index);
        context->TSPPARAMBUFFER = tsp | surface->tsp;
        context->TexturePARAMBUFFER = (texture & 0x800000U) | surface->tcw;
        g_boundTextureCacheSurface = index;
    }
}

std::int32_t CreateTextureCacheSlot(std::int32_t width, std::int32_t height, std::uint32_t type) {
    std::int32_t index = 0;
    while (index < static_cast<std::int32_t>(g_textureCreationCount) && g_textureCacheSurfaces[index].references)
        ++index;
    if (index == static_cast<std::int32_t>(g_textureCreationCount))
        g_textureCreationCount = index + 1;
    kmCreateTextureSurface(&g_textureCacheSurfaces[index].surface, width, height, static_cast<KMTEXTURETYPE>(type));
    UpdateTextureSurfacePacketState(index);
    TextureCacheSurface *const surface = GetTextureCacheSurface(index);
    surface->references = 1;
    surface->index = 0;
    return index;
}

// @verified - d
std::uint32_t GetTextureDimensionBits(std::int32_t size) {
    std::uint32_t bits;
    if (size == 8)
        bits = 0;
    else if (size == 16)
        bits = 1;
    else if (size == 32)
        bits = 2;
    else if (size == 64)
        bits = 3;
    else if (size == 128)
        bits = 4;
    else if (size == 256)
        bits = 5;
    else if (size == 512)
        bits = 6;
    else if (size == 1024)
        bits = 7;
    return bits;
}

// @verified - d
void BuildTextureSurfacePacketState(TextureCacheSurface *surface) {
    std::uint32_t tsp = GetTextureDimensionBits(surface->surface.Width) << 3;
    tsp |= GetTextureDimensionBits(surface->surface.Height);
    surface->tsp = tsp;
    const std::uint32_t flags = surface->surface.fSurfaceFlags;
    surface->tcw = (flags << 31U) | ((flags & 8U) << 27U) | (surface->surface.PixelFormat & 0x38000000U) | ((~flags & 4U) << 24U) | ((flags & 0x10U) << 21U) |
        (reinterpret_cast<std::uintptr_t>(surface->surface.pSurface) >> 3U);
}

// @verified - d
void UpdateTextureSurfacePacketState(std::int32_t index) {
    TextureCacheSurface &surface = g_textureCacheSurfaces[index];
    if (!surface.creationStatus) {
        BuildTextureSurfacePacketState(&surface);
    } else {
        surface.tsp = g_defaultTextureSurface.tsp;
        surface.tcw = g_defaultTextureSurface.tcw;
    }
}

// @verified - d
void BindTextureSurfacePacketState(std::uint32_t *material, std::int32_t index) {
    std::uint32_t word = material[2];
    word &= 0xffffffc0U;
    const TextureCacheSurface *const surface = g_textureCacheSurfaces + index;
    word |= surface->tsp;
    const std::uint32_t tcw = surface->tcw;
    material[2] = word;
    material[3] = tcw;
}

// @verified - d
void ClearTextureSurfacePacketState(std::uint32_t *material) {
    std::uint32_t tsp = material[2];
    std::uint32_t tcw = material[3];
    tsp &= 0xffffffc0U;
    tcw &= 0xf8000000U;
    tsp |= g_defaultTextureSurface.tsp;
    tcw |= g_defaultTextureSurface.tcw;
    material[2] = tsp;
    material[3] = tcw;
}

// @verified - d
void ReleaseTextureCacheSurfaces() {
    std::int32_t index;
    TextureCacheSurface *surface = g_textureCacheSurfaces;
    for (index = 0; index < g_textureCacheSurfaceCount; ++index, ++surface) {
        if (surface->references != 0 && surface->creationStatus == 0)
            kmFreeTexture(&surface->surface);
    }
    surface = g_textureCacheSurfaces;
    for (index = 0; index < g_textureCacheSurfaceCount; ++index, ++surface) {
        surface->creationStatus = -1;
        surface->references = 0;
        surface->index = -1;
    }
    dc::sdk::g_modelTextureIdBase = 0;
    g_textureCreationCount = 0;
}

void InitializeDefaultTextureSurface() {
    const TextureImage &image = kDefaultTextureImage;
    kmCreateTextureSurface(&g_defaultTextureSurface.surface, image.width, image.height, static_cast<KMTEXTURETYPE>(image.type));
    kmLoadTexture(&g_defaultTextureSurface.surface, static_cast<Uint32 *>(const_cast<void *>(image.pixels)));
    BuildTextureSurfacePacketState(&g_defaultTextureSurface);
}

// @verified - d
std::int32_t ReleaseTextureIndex(std::int32_t index) {
    const std::int32_t resolved = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + dc::sdk::g_modelTextureIdBase);
    if (g_textureIndexMap[resolved].references) {
        const std::int32_t slot = g_textureIndexMap[resolved].surface;
        if (!g_textureCacheSurfaces[slot].creationStatus && kmFreeTexture(&g_textureCacheSurfaces[slot].surface))
            return -2;
        g_textureCacheSurfaces[slot].references = 0;
        g_textureCacheSurfaces[slot].index = -1;
        FreeTextureCacheSurface(slot);
        g_textureIndexMap[resolved].surface = -1;
        g_textureIndexMap[resolved].references = 0;
    }
    return 0;
}

// @verified - d
std::int32_t ReleaseNamedTextureByName(const std::uint32_t *name) {
    NamedTextureCell *previous;
    NamedTextureCell *cell;
    const std::int32_t index = FindNamedTexture(name[0], name[1], &previous, &cell);
    if (index < 0)
        return -1;
    --cell->references;
    if (static_cast<std::int16_t>(cell->references) > 0)
        return 0;
    const std::int32_t result = ReleaseTextureIndex(index);
    ReleaseNamedTextureCell(previous, cell);
    return result;
}

// @verified - d
void DrawPolygonStrip(std::int32_t count, const NJS_POLYGON_VTX *vertices) {
    KMVERTEX0 vertex;
    dc::sdk::SetPolygonContextMode(2);
    kmSetVertexRenderState(g_ninjaCurrentContext);
    kmStartVertexStrip(&g_ninjaVertexBuffer);
    for (std::int32_t i = 0; i < count - 1; ++i, ++vertices) {
        vertex.ParamControlWord = KM_VERTEXPARAM_NORMAL;
        vertex.fX = vertices->x;
        vertex.fY = vertices->y;
        vertex.fZ = vertices->z;
        vertex.uBaseRGB.dwPacked = vertices->col;
        kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_00, sizeof(KMVERTEX0));
    }
    vertex.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
    vertex.fX = vertices->x;
    vertex.fY = vertices->y;
    vertex.fZ = vertices->z;
    vertex.uBaseRGB.dwPacked = vertices->col;
    kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_00, sizeof(KMVERTEX0));
}

// @verified - d
void DrawTransparentPolygonStrip(std::int32_t count, const NJS_POLYGON_VTX *vertices) {
    KMVERTEX0 vertex;
    dc::sdk::SetPolygonContextMode(7);
    kmSetVertexRenderState(g_ninjaCurrentContext);
    kmStartVertexStrip(&g_ninjaVertexBuffer);
    for (std::int32_t i = 0; i < count - 1; ++i, ++vertices) {
        vertex.ParamControlWord = KM_VERTEXPARAM_NORMAL;
        vertex.fX = vertices->x;
        vertex.fY = vertices->y;
        vertex.fZ = vertices->z;
        vertex.uBaseRGB.dwPacked = vertices->col;
        kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_01, sizeof(KMVERTEX0));
    }
    vertex.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
    vertex.fX = vertices->x;
    vertex.fY = vertices->y;
    vertex.fZ = vertices->z;
    vertex.uBaseRGB.dwPacked = vertices->col;
    kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_01, sizeof(KMVERTEX0));
}

// @verified - d
void DrawTextureStrip(std::int32_t count, const NJS_TEXTUREH_VTX *vertices, std::int32_t texture) {
    KMVERTEX3 vertex;
    g_ninjaCurrentContext->pTextureSurfaceDesc = &g_textureCacheSurfaces[texture].surface;
    dc::sdk::SetPolygonContextMode(0x12);
    kmSetVertexRenderState(g_ninjaCurrentContext);
    std::int32_t remaining = count - 1;
    kmStartVertexStrip(&g_ninjaVertexBuffer);
    vertex.uOffsetRGB.dwPacked = 0;
    for (; remaining != 0; --remaining, ++vertices) {
        vertex.ParamControlWord = KM_VERTEXPARAM_NORMAL;
        vertex.fX = vertices->x;
        vertex.fY = vertices->y;
        vertex.fZ = vertices->z;
        vertex.fU = vertices->u;
        vertex.fV = vertices->v;
        vertex.uBaseRGB.dwPacked = vertices->bcol;
        kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_03, sizeof(KMVERTEX3));
    }
    vertex.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
    vertex.fX = vertices->x;
    vertex.fY = vertices->y;
    vertex.fZ = vertices->z;
    vertex.fU = vertices->u;
    vertex.fV = vertices->v;
    vertex.uBaseRGB.dwPacked = vertices->bcol;
    kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_03, sizeof(KMVERTEX3));
}

// @verified - d
void DrawTransparentTextureStrip(std::int32_t count, const NJS_TEXTUREH_VTX *vertices, std::int32_t texture) {
    KMVERTEX3 vertex;
    g_ninjaCurrentContext->pTextureSurfaceDesc = &g_textureCacheSurfaces[texture].surface;
    dc::sdk::SetPolygonContextMode(0x17);
    kmSetVertexRenderState(g_ninjaCurrentContext);
    std::int32_t remaining = count - 1;
    kmStartVertexStrip(&g_ninjaVertexBuffer);
    vertex.uOffsetRGB.dwPacked = 0;
    for (; remaining != 0; --remaining, ++vertices) {
        vertex.ParamControlWord = KM_VERTEXPARAM_NORMAL;
        vertex.fX = vertices->x;
        vertex.fY = vertices->y;
        vertex.fZ = vertices->z;
        vertex.fU = vertices->u;
        vertex.fV = vertices->v;
        vertex.uBaseRGB.dwPacked = vertices->bcol;
        kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_03, sizeof(KMVERTEX3));
    }
    vertex.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
    vertex.fX = vertices->x;
    vertex.fY = vertices->y;
    vertex.fZ = vertices->z;
    vertex.fU = vertices->u;
    vertex.fV = vertices->v;
    vertex.uBaseRGB.dwPacked = vertices->bcol;
    kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_03, sizeof(KMVERTEX3));
}

// @verified - d
void DrawTextureHStrip(std::int32_t count, const NJS_TEXTUREH_VTX *vertices, std::int32_t texture) {
    KMVERTEX3 vertex;
    g_ninjaCurrentContext->pTextureSurfaceDesc = &g_textureCacheSurfaces[texture].surface;
    dc::sdk::SetPolygonContextMode(0x12);
    kmSetVertexRenderState(g_ninjaCurrentContext);
    std::int32_t remaining = count - 1;
    kmStartVertexStrip(&g_ninjaVertexBuffer);
    vertex.uOffsetRGB.dwPacked = 0;
    for (; remaining != 0; --remaining, ++vertices) {
        vertex.ParamControlWord = KM_VERTEXPARAM_NORMAL;
        vertex.fX = vertices->x;
        vertex.fY = vertices->y;
        vertex.fZ = vertices->z;
        vertex.fU = vertices->u;
        vertex.fV = vertices->v;
        vertex.uBaseRGB.dwPacked = vertices->bcol;
        vertex.uOffsetRGB.dwPacked = vertices->ocol;
        kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_03, sizeof(KMVERTEX3));
    }
    vertex.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
    vertex.fX = vertices->x;
    vertex.fY = vertices->y;
    vertex.fZ = vertices->z;
    vertex.fU = vertices->u;
    vertex.fV = vertices->v;
    vertex.uBaseRGB.dwPacked = vertices->bcol;
    vertex.uOffsetRGB.dwPacked = vertices->ocol;
    kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_03, sizeof(KMVERTEX3));
}

// @verified - d
void DrawTransparentTextureHStrip(std::int32_t count, const NJS_TEXTUREH_VTX *vertices, std::int32_t texture) {
    KMVERTEX3 vertex;
    g_ninjaCurrentContext->pTextureSurfaceDesc = &g_textureCacheSurfaces[texture].surface;
    dc::sdk::SetPolygonContextMode(0x1f);
    kmSetVertexRenderState(g_ninjaCurrentContext);
    std::int32_t remaining = count - 1;
    kmStartVertexStrip(&g_ninjaVertexBuffer);
    vertex.uOffsetRGB.dwPacked = 0;
    for (; remaining != 0; --remaining, ++vertices) {
        vertex.ParamControlWord = KM_VERTEXPARAM_NORMAL;
        vertex.fX = vertices->x;
        vertex.fY = vertices->y;
        vertex.fZ = vertices->z;
        vertex.fU = vertices->u;
        vertex.fV = vertices->v;
        vertex.uBaseRGB.dwPacked = vertices->bcol;
        vertex.uOffsetRGB.dwPacked = vertices->ocol;
        kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_03, sizeof(KMVERTEX3));
    }
    vertex.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
    vertex.fX = vertices->x;
    vertex.fY = vertices->y;
    vertex.fZ = vertices->z;
    vertex.fU = vertices->u;
    vertex.fV = vertices->v;
    vertex.uBaseRGB.dwPacked = vertices->bcol;
    vertex.uOffsetRGB.dwPacked = vertices->ocol;
    kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_03, sizeof(KMVERTEX3));
}

// @verified - d
void DrawTextureModifierStrip(std::int32_t count, const TextureModifierVertex *vertices, std::int32_t texture) {
    KMVERTEX11 vertex;
    g_ninjaCurrentContext->pTextureSurfaceDesc = &g_textureCacheSurfaces[texture].surface;
    dc::sdk::SetPolygonContextMode(0x12);
    kmSetVertexRenderState(g_ninjaCurrentContext);
    std::int32_t remaining = count - 1;
    kmStartVertexStrip(&g_ninjaVertexBuffer);
    for (; remaining != 0; --remaining, ++vertices) {
        vertex.ParamControlWord = KM_VERTEXPARAM_NORMAL;
        vertex.fX = vertices->x;
        vertex.fY = vertices->y;
        vertex.fZ = vertices->z;
        vertex.fU0m = vertices->u0;
        vertex.fV0m = vertices->v0;
        vertex.uBaseRGB0m.dwPacked = vertices->bcol0;
        vertex.uOffsetRGB0m.dwPacked = vertices->ocol0;
        vertex.fU1m = vertices->u0;
        vertex.fV1m = vertices->v0;
        vertex.uBaseRGB1m.dwPacked = vertices->bcol1;
        vertex.uOffsetRGB1m.dwPacked = vertices->ocol0;
        kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_11, sizeof(KMVERTEX11));
    }
    vertex.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
    vertex.fX = vertices->x;
    vertex.fY = vertices->y;
    vertex.fZ = vertices->z;
    vertex.fU0m = vertices->u0;
    vertex.fV0m = vertices->v0;
    vertex.uBaseRGB0m.dwPacked = vertices->bcol0;
    vertex.uOffsetRGB0m.dwPacked = vertices->ocol0;
    vertex.fU1m = vertices->u0;
    vertex.fV1m = vertices->v0;
    vertex.uBaseRGB1m.dwPacked = vertices->bcol0;
    vertex.uOffsetRGB1m.dwPacked = vertices->ocol0;
    kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_11, sizeof(KMVERTEX11));
}

#if SHENMUE_S2_GCC295
static KMVERTEXCONTEXT modifierVolumeFirstContext;
static KMVERTEXCONTEXT modifierVolumeLastContext;
static KMVERTEXCONTEXT modifierVolumeNormalContext;
static KMVERTEXCONTEXT modifierPolygonContext;

void InitializeModifierPolygonContext(KMVERTEXCONTEXT *context) {
    context->RenderState = 0x03f3ffff;
    context->ParamType = KM_POLYGON;
    context->ListType = KM_OPAQUE_POLYGON;
    context->ColorType = KM_PACKEDCOLOR;
    context->bUseSpecular = FALSE;
    context->UVFormat = KM_32BITUV;
    context->DepthMode = KM_GREATER;
    context->CullingMode = KM_NOCULLING;
    context->reserved00 = 0;
    context->ShadingMode = KM_NOTEXTUREGOURAUD;
    context->SelectModifier = KM_MODIFIER_A;
    context->bZWriteDisable = FALSE;
    context->SRCBlendingMode = KM_SRCALPHA;
    context->DSTBlendingMode = KM_INVSRCALPHA;
    context->bSRCSel = FALSE;
    context->bDSTSel = FALSE;
    context->FogMode = KM_NOFOG;
    context->bUseSpecular = FALSE;
    context->bUseAlpha = FALSE;
    context->ClampUV = KM_NOCLAMP;
    context->FilterMode = KM_POINT_SAMPLE;
    context->bSuperSample = FALSE;
    context->MipMapAdjust = KM_MIPMAP_D_ADJUST_1_00;
    context->TextureShadingMode = KM_MODULATE_ALPHA;
    context->pTextureSurfaceDesc = 0;
    context->bColorClamp = FALSE;
    context->PaletteBank = 0;
    context->fFaceColorAlpha = 1.0f;
    context->fFaceColorRed = 1.0f;
    context->fFaceColorGreen = 1.0f;
    context->fFaceColorBlue = 1.0f;
    context->fOffsetColorAlpha = 1.0f;
    context->fOffsetColorRed = 1.0f;
    context->fOffsetColorGreen = 1.0f;
    context->fOffsetColorBlue = 1.0f;
    kmProcessVertexRenderState(context);
    kmSetVertexRenderState(context);
    kmSetModifierRenderState(context);
}
#endif

// @verified - d
void InitializeModifierVolumeFirstContext(KMVERTEXCONTEXT *context) {
    context->RenderState = 0x03f3ffff;
    context->ParamType = KM_MODIFIERVOLUME;
    context->ListType = KM_OPAQUE_MODIFIER;
    context->ColorType = KM_PACKEDCOLOR;
    context->bUseSpecular = FALSE;
    context->UVFormat = KM_32BITUV;
    context->DepthMode = KM_GREATER;
    context->CullingMode = KM_NOCULLING;
    context->reserved00 = 0;
    context->ShadingMode = KM_NOTEXTUREGOURAUD;
    context->SelectModifier = KM_MODIFIER_A;
    context->bZWriteDisable = FALSE;
    context->SRCBlendingMode = KM_SRCALPHA;
    context->DSTBlendingMode = KM_INVSRCALPHA;
    context->bSRCSel = FALSE;
    context->bDSTSel = FALSE;
    context->FogMode = KM_NOFOG;
    context->bUseSpecular = FALSE;
    context->bUseAlpha = FALSE;
    context->ClampUV = KM_NOCLAMP;
    context->FilterMode = KM_POINT_SAMPLE;
    context->bSuperSample = FALSE;
    context->MipMapAdjust = KM_MIPMAP_D_ADJUST_1_00;
    context->TextureShadingMode = KM_MODULATE_ALPHA;
    context->pTextureSurfaceDesc = 0;
    context->bColorClamp = FALSE;
    context->PaletteBank = 0;
    context->fFaceColorAlpha = 1.0f;
    context->fFaceColorRed = 1.0f;
    context->fFaceColorGreen = 1.0f;
    context->fFaceColorBlue = 1.0f;
    context->fOffsetColorAlpha = 1.0f;
    context->fOffsetColorRed = 1.0f;
    context->fOffsetColorGreen = 1.0f;
    context->fOffsetColorBlue = 1.0f;
    context->ModifierInstruction = KM_MODIFIER_INCLUDE_FIRST_POLY;
    context->reserved01 = 0.0f;
    context->reserved02 = 0.0f;
    context->reserved03 = 639.0f;
    context->reserved04 = 479.0f;
    kmProcessVertexRenderState(context);
    kmSetVertexRenderState(context);
}

// @verified - d
void InitializeModifierVolumeLastContext(KMVERTEXCONTEXT *context) {
    context->RenderState = 0x03f3ffff;
    context->ParamType = KM_MODIFIERVOLUME;
    context->ListType = KM_OPAQUE_MODIFIER;
    context->ColorType = KM_PACKEDCOLOR;
    context->bUseSpecular = FALSE;
    context->UVFormat = KM_32BITUV;
    context->DepthMode = KM_GREATER;
    context->CullingMode = KM_NOCULLING;
    context->reserved00 = 0;
    context->ShadingMode = KM_NOTEXTUREGOURAUD;
    context->SelectModifier = KM_MODIFIER_A;
    context->bZWriteDisable = FALSE;
    context->SRCBlendingMode = KM_SRCALPHA;
    context->DSTBlendingMode = KM_INVSRCALPHA;
    context->bSRCSel = FALSE;
    context->bDSTSel = FALSE;
    context->FogMode = KM_NOFOG;
    context->bUseSpecular = FALSE;
    context->bUseAlpha = FALSE;
    context->ClampUV = KM_NOCLAMP;
    context->FilterMode = KM_POINT_SAMPLE;
    context->bSuperSample = FALSE;
    context->MipMapAdjust = KM_MIPMAP_D_ADJUST_1_00;
    context->TextureShadingMode = KM_MODULATE_ALPHA;
    context->pTextureSurfaceDesc = 0;
    context->bColorClamp = FALSE;
    context->PaletteBank = 0;
    context->fFaceColorAlpha = 1.0f;
    context->fFaceColorRed = 1.0f;
    context->fFaceColorGreen = 1.0f;
    context->fFaceColorBlue = 1.0f;
    context->fOffsetColorAlpha = 1.0f;
    context->fOffsetColorRed = 1.0f;
    context->fOffsetColorGreen = 1.0f;
    context->fOffsetColorBlue = 1.0f;
    context->ModifierInstruction = KM_MODIFIER_INCLUDE_LAST_POLY;
    context->reserved01 = 0.0f;
    context->reserved02 = 0.0f;
    context->reserved03 = 639.0f;
    context->reserved04 = 479.0f;
    kmProcessVertexRenderState(context);
    kmSetVertexRenderState(context);
}

// @verified - d
void InitializeModifierVolumeNormalContext(KMVERTEXCONTEXT *context) {
    context->RenderState = 0x03f3ffff;
    context->ParamType = KM_MODIFIERVOLUME;
    context->ListType = KM_OPAQUE_MODIFIER;
    context->ColorType = KM_PACKEDCOLOR;
    context->bUseSpecular = FALSE;
    context->UVFormat = KM_32BITUV;
    context->DepthMode = KM_GREATER;
    context->CullingMode = KM_NOCULLING;
    context->reserved00 = 0;
    context->ShadingMode = KM_NOTEXTUREGOURAUD;
    context->SelectModifier = KM_MODIFIER_A;
    context->bZWriteDisable = FALSE;
    context->SRCBlendingMode = KM_SRCALPHA;
    context->DSTBlendingMode = KM_INVSRCALPHA;
    context->bSRCSel = FALSE;
    context->bDSTSel = FALSE;
    context->FogMode = KM_NOFOG;
    context->bUseSpecular = FALSE;
    context->bUseAlpha = FALSE;
    context->ClampUV = KM_NOCLAMP;
    context->FilterMode = KM_POINT_SAMPLE;
    context->bSuperSample = FALSE;
    context->MipMapAdjust = KM_MIPMAP_D_ADJUST_1_00;
    context->TextureShadingMode = KM_MODULATE_ALPHA;
    context->pTextureSurfaceDesc = 0;
    context->bColorClamp = FALSE;
    context->PaletteBank = 0;
    context->fFaceColorAlpha = 1.0f;
    context->fFaceColorRed = 1.0f;
    context->fFaceColorGreen = 1.0f;
    context->fFaceColorBlue = 1.0f;
    context->fOffsetColorAlpha = 1.0f;
    context->fOffsetColorRed = 1.0f;
    context->fOffsetColorGreen = 1.0f;
    context->fOffsetColorBlue = 1.0f;
    context->ModifierInstruction = KM_MODIFIER_NORMAL_POLY;
    context->reserved01 = 0.0f;
    context->reserved02 = 0.0f;
    context->reserved03 = 639.0f;
    context->reserved04 = 479.0f;
    kmProcessVertexRenderState(context);
    kmSetVertexRenderState(context);
}

// @verified - d
void SetModifierVolumeFirstTexture(KMVERTEXCONTEXT *context, std::int32_t index) {
    context->RenderState = KM_PARAMTYPE | KM_LISTTYPE | KM_SHADINGMODE;
    context->ParamType = KM_MODIFIERVOLUME;
    context->ListType = KM_OPAQUE_MODIFIER;
    context->ShadingMode = KM_TEXTUREGOURAUD;
    context->pTextureSurfaceDesc = &g_textureCacheSurfaces[index].surface;
    context->ModifierInstruction = KM_MODIFIER_INCLUDE_FIRST_POLY;
    kmProcessVertexRenderState(context);
    kmSetVertexRenderState(context);
}

// @verified - d
void SetModifierVolumeLastTexture(KMVERTEXCONTEXT *context, std::int32_t index) {
    context->RenderState = KM_PARAMTYPE | KM_LISTTYPE | KM_SHADINGMODE;
    context->ParamType = KM_MODIFIERVOLUME;
    context->ListType = KM_OPAQUE_MODIFIER;
    context->ShadingMode = KM_TEXTUREGOURAUD;
    context->pTextureSurfaceDesc = &g_textureCacheSurfaces[index].surface;
    context->ModifierInstruction = KM_MODIFIER_INCLUDE_LAST_POLY;
    kmProcessVertexRenderState(context);
    kmSetVertexRenderState(context);
}

// @verified - d
void SetModifierVolumeNormalTexture(KMVERTEXCONTEXT *context, std::int32_t index) {
    context->RenderState = KM_PARAMTYPE | KM_LISTTYPE | KM_SHADINGMODE;
    context->ParamType = KM_MODIFIERVOLUME;
    context->ListType = KM_OPAQUE_MODIFIER;
    context->ShadingMode = KM_TEXTUREGOURAUD;
    context->pTextureSurfaceDesc = &g_textureCacheSurfaces[index].surface;
    context->ModifierInstruction = KM_MODIFIER_NORMAL_POLY;
    kmProcessVertexRenderState(context);
    kmSetVertexRenderState(context);
}

#if SHENMUE_S2_GCC295
void InitializeModifierVolumeContexts() {
    InitializeModifierPolygonContext(&modifierPolygonContext);
    SetModifierVolumeFirstTexture(&modifierVolumeFirstContext, 0);
    SetModifierVolumeLastTexture(&modifierVolumeLastContext, 0);
    SetModifierVolumeNormalTexture(&modifierVolumeNormalContext, 0);
}

struct ModifierTriangle {
    float ax, ay, az;
    float bx, by, bz;
    float cx, cy, cz;
};

static inline void SubmitModifierTriangle(KMVERTEX17 &vertex, const ModifierTriangle *triangle) {
    vertex.ParamControlWord = KM_VERTEXPARAM_NORMAL;
    vertex.fAX = triangle->ax;
    vertex.fAY = triangle->ay;
    vertex.fAZ = triangle->az;
    vertex.fBX = triangle->bx;
    vertex.fBY = triangle->by;
    vertex.fBZ = triangle->bz;
    vertex.fCX = triangle->cx;
    vertex.fCY = triangle->cy;
    vertex.fCZ = triangle->cz;
    kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_17, sizeof(KMVERTEX17));
}

void DrawModifierVolume(const ModifierTriangle *triangles, std::int32_t count) {
    KMVERTEX17 vertex;
    kmSetVertexRenderState(&modifierVolumeFirstContext);
    kmStartVertexStrip(&g_ninjaVertexBuffer);
    SubmitModifierTriangle(vertex, triangles);
    ++triangles;
    --count;
    kmSetVertexRenderState(&modifierVolumeNormalContext);
    kmStartVertexStrip(&g_ninjaVertexBuffer);
    while (count > 1) {
        SubmitModifierTriangle(vertex, triangles);
        ++triangles;
        --count;
    }
    kmSetVertexRenderState(&modifierVolumeLastContext);
    kmStartVertexStrip(&g_ninjaVertexBuffer);
    SubmitModifierTriangle(vertex, triangles);
}

struct ModifierPolygonVertex {
    float x, y, z;
    std::uint32_t bcol0, bcol1;
};

void DrawModifierPolygonStrip(std::int32_t count, const ModifierPolygonVertex *vertices) {
    KMVERTEX9 vertex;
    kmSetVertexRenderState(&modifierPolygonContext);
    kmSetModifierRenderState(&modifierPolygonContext);
    kmStartVertexStrip(&g_ninjaVertexBuffer);
    for (std::int32_t index = 0; index < count - 1; ++index, ++vertices) {
        vertex.ParamControlWord = KM_VERTEXPARAM_NORMAL;
        vertex.fX = vertices->x;
        vertex.fY = vertices->y;
        vertex.fZ = vertices->z;
        vertex.uBaseRGB0m.dwPacked = vertices->bcol0;
        vertex.uBaseRGB1m.dwPacked = vertices->bcol1;
        kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_09, sizeof(KMVERTEX9));
    }
    vertex.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
    vertex.fX = vertices->x;
    vertex.fY = vertices->y;
    vertex.fZ = vertices->z;
    vertex.uBaseRGB0m.dwPacked = vertices->bcol0;
    vertex.uBaseRGB1m.dwPacked = vertices->bcol1;
    kmSetVertex(&g_ninjaVertexBuffer, &vertex, KM_VERTEXTYPE_09, sizeof(KMVERTEX9));
}
#endif

} // namespace s2
} // namespace shenmue

#endif
