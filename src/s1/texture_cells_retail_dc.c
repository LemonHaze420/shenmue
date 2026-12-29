#include "shenmue_dc.h"

#ifdef _STRICT_UNION_
#define KMS_U0 u0.
#define KMS_U1 u1.
#define KMS_USIZE uSize.
#else
#define KMS_U0
#define KMS_U1
#define KMS_USIZE
#endif
#include "s1/texture_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/texture_dc.h"
#include "platform/dc/particles_dc.h"
#if defined(SHENMUE_S1_SHC)
#include "s1/pvr_decoder_dc.h"
#include <string.h>

int njCheckTextureFormatLow(KMSURFACEDESC *surface, int width, int height, unsigned type);
#endif

    int
    kmiFBallocEx(int bytes, KMSURFACEDESC *first, KMSURFACEDESC *second);
    int
    kmGarbageCollectTexture();

TextureCell g_textureCells[kTextureCellCount];
CachedTextureSurface g_cachedTextureSurfaceSlots[4];
TextureCell *g_textureCellStorage;
int32_t g_textureCellCapacity;
TextureCacheBlock g_textureCacheBlocks[kTextureCacheBlockCount];
TextureCacheBlock *g_textureCacheBlockStorage;
TextureCell *g_textureCellHead;
TextureCell *g_textureCellTail;
TextureCell *g_textureCellFree;
int32_t g_spriteTextureBank;
uint8_t g_textureCacheForceNew = 0;
uint8_t g_textureCacheState = 0;
uintptr_t g_textureCacheCursor = 0;
uintptr_t g_persistentTextureBase;
uint32_t g_persistentTextureBytes;
int32_t g_persistentTextureUsed;
KMSURFACEDESC g_persistentTextureSurface;
KMSURFACEDESC g_textureCachePartnerSurface = SHEN_ZERO;
uint32_t g_textureUploadCount;
uint32_t g_textureUploadFailureCount = 0;
uint32_t g_textureCacheBlockBytes;
int16_t g_textureCacheReadyBlocks;
int16_t g_textureCacheCapacity;

static uint32_t TextureDimensionBits(uint32_t dimension) {
#if defined(SHENMUE_S1_SHC)
    if (dimension == 8)
        dimension = 0;
    else if (dimension == 16)
        dimension = 1;
    else if (dimension == 32)
        dimension = 2;
    else if (dimension == 64)
        dimension = 3;
    else if (dimension == 128)
        dimension = 4;
    else if (dimension == 256)
        dimension = 5;
    else if (dimension == 512)
        dimension = 6;
    else if (dimension == 1024)
        dimension = 7;
    return dimension;
#else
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
#endif
}

void PublishTextureCell(TextureCell *cell) {
    uint32_t flags;
    const KMSURFACEDESC *surface = &(cell->surface);
    flags = surface->fSurfaceFlags;
    cell->tsp = (TextureDimensionBits(surface->KMS_U0 USize) << 3U) | TextureDimensionBits(surface->KMS_U1 VSize);
    cell->texture = ((flags & 2U) << 23U) | (((uint32_t)((flags & 1U) != 0)) << 31U) | ((flags & 8U) << 27U) | (surface->PixelFormat & 0x38000000U) |
        ((~flags & 4U) << 24U) | ((flags & 16U) << 21U) | (((uintptr_t)(surface->pSurface)) >> 3U);
#if defined(SHENMUE_S1_SHC)
    if (cell == &g_defaultTextureSurface)
        return;
#endif
    {
    NJS_TEXMEMLIST *bridge = &(g_textureMemory[cell->handle]);
    bridge->globalIndex = ((uint16_t)(cell->handle));
    bridge->tspparambuffer = cell->tsp;
    bridge->texparambuffer = cell->texture;
    bridge->count = 1;
    bridge->texinfo.texsurface.Type = surface->SurfaceType;
    bridge->texinfo.texsurface.BitDepth = surface->BitDepth;
    bridge->texinfo.texsurface.PixelFormat = surface->PixelFormat;
    bridge->texinfo.texsurface.nWidth = surface->KMS_U0 USize;
    bridge->texinfo.texsurface.nHeight = surface->KMS_U1 VSize;
    bridge->texinfo.texsurface.TextureSize = surface->KMS_USIZE dwTextureSize;
    bridge->texinfo.texsurface.fSurfaceFlags = surface->fSurfaceFlags;
    bridge->texinfo.texsurface.pSurface = surface->pSurface;
}
}

void InitializePvrTextureSlotStorage() {
    njInitTexture(g_textureMemory, kTextureCellCount);
    InitializeTextureCells(g_textureCells, kTextureCellCount);
    {
        int32_t referencesIndex;
        for (referencesIndex = 0; referencesIndex < kTextureCellCount; ++referencesIndex)
            g_textureReferences[referencesIndex] = 0;
    }
    g_spriteTextureBank = 0;
    InitializeTextureCacheBlocks(g_textureCacheBlocks, kTextureCacheBlockCount);
}

void SetSpriteTextureBank(int32_t bank) {
    g_spriteTextureBank = bank;
}

void ResetSpriteTextureBank() {
    g_spriteTextureBank = 0;
}

void ReleaseCachedTextureSurface(int32_t index) {
    CachedTextureSurface *slot = &g_cachedTextureSurfaceSlots[index];
    if (index >= 0 && index < 4 && slot->surface.pSurface)
        kmFreeTexture(&slot->surface);
}

void ReleaseCachedTextureSurfaces() {
    int32_t index = 0;
    do {
        ReleaseCachedTextureSurface(index);
    } while (++index < 4);
}

void InitializeTextureCells(TextureCell *cells, int32_t count) {
    int32_t index;
    g_textureCellStorage = cells;
    g_textureCellCapacity = count;
    g_textureUploadCount = 0;
    for (index = 0; index < count; ++index) {
        cells->handle = ((int16_t)(index));
        cells->allocationType = 0;
        cells->nameLow = 0xffffffff;
        cells->nameHigh = 0xffffffff;
        cells->next = cells + 1;
        ++cells;
    }
    (cells - 1)->next = nullptr;
    g_textureCellHead = nullptr;
    g_textureCellTail = nullptr;
    g_textureCellFree = g_textureCellStorage;
}

void ReleaseNonPersistentTextureCells() {
    TextureCell *cell;
    TextureCell *tail;
    TextureCell *head;
    TextureCell *free;
    int32_t count = 0;
    cell = g_textureCellHead;
    if (cell) {
        tail = nullptr;
        head = nullptr;
        free = g_textureCellFree;
        do {
            TextureCell *next = cell->next;
            if (cell->allocationType == 4) {
                if (!head)
                    head = cell;
                if (tail)
                    tail->next = cell;
                tail = cell;
                ++count;
            } else {
                if (cell->allocationType != 2)
                    kmFreeTexture(&cell->surface);
                cell->next = free;
                free = cell;
            }
            cell = next;
        } while (cell);
        if (tail)
            tail->next = nullptr;
        g_textureUploadCount = ((uint32_t)(count));
        g_textureCacheForceNew = 0;
        g_textureCellHead = head;
        g_textureCellTail = tail;
        g_textureCellFree = free;
    }
}

TextureCell *AllocateTextureCell() {
    TextureCell *cell = g_textureCellFree;
    if (!cell)
        return nullptr;
    if (!g_textureCellHead)
        g_textureCellHead = cell;
    else
        g_textureCellTail->next = cell;
    g_textureCellFree = cell->next;
    g_textureCellTail = cell;
    cell->next = nullptr;
    return cell;
}

TextureCell *FindTextureCell(uint32_t nameLow, uint32_t nameHigh) {
    TextureCell *cell;
    if (!g_textureCellHead)
        return nullptr;
    cell = g_textureCellHead;
    for (;;) {
        if (cell->nameLow == nameLow && cell->nameHigh == nameHigh)
            break;
        if (!cell->next)
            return nullptr;
        cell = cell->next;
    }
    return cell;
}

TextureCell *FindReusableTextureCell(uint32_t nameLow, uint32_t nameHigh) {
    TextureCell *cell;
    if (!g_textureCellHead)
        return nullptr;
    for (cell = g_textureCellHead; cell; cell = cell->next) {
        if (cell->allocationType != 2 && cell->nameLow == nameLow && cell->nameHigh == nameHigh)
            break;
    }
    return cell;
}

int32_t ReleaseTextureCell(TextureCell *cell) {
    TextureCell *current = g_textureCellHead;
    TextureCell *previous;
    if (current) {
        previous = nullptr;
        do {
            if (current == cell) {
                if (!previous)
                    g_textureCellHead = current->next;
                else
                    previous->next = current->next;
                if (!current->next)
                    g_textureCellTail = previous;
                current->next = g_textureCellFree;
                g_textureCellFree = current;
                return 1;
            }
            previous = current;
            current = current->next;
        } while (current);
    }
    return 0;
}

int32_t FreeTextureCell(int32_t handle) {
    int32_t status = 0;
    TextureCell *cell = &g_textureCellStorage[handle];
    if (!ReleaseTextureCell(cell))
        return -1;
    if (cell->allocationType != 2)
        status = kmFreeTexture(&cell->surface);
    if (status)
        return -2;
    cell->nameLow = 0xffffffff;
    cell->nameHigh = 0xffffffff;
    cell->allocationType = 0;
    --g_textureUploadCount;
    return 0;
}

void ResolveModelTextureIds(const NJS_TEXNAME *records, int32_t count, int32_t *textureIds) {
    int32_t index;
    for (index = 0; index < count; ++index, ++records) {
        const uint32_t *name = ((const uint32_t *)(records->filename));
        const uint32_t high = name[1];
        const uint32_t low = name[0];
        TextureCell *cell = FindTextureCell(low, high);
        if (cell)
            textureIds[index] = cell->handle;
        else
            textureIds[index] = -1;
    }
}

void CopyModelTextureIds(const int32_t *source, int32_t count, int32_t *textureIds) {
    int32_t index;
    if (!source)
        return;
    for (index = 0; index < count; ++index, ++source) {
        if (*source >= 0)
            textureIds[index] = *source;
        else
            textureIds[index] = -1;
    }
}

void InitializeTextureCacheBlocks(TextureCacheBlock *blocks, int32_t count) {
    int32_t index;
    TextureCacheBlock *block = blocks;
    for (index = 0; index < count; ++index) {
        block->index = ((int16_t)(index));
        block->used = 0;
        block->cell = nullptr;
        ++block;
    }
    g_textureCacheForceNew = 0;
    g_textureCacheState = 0;
    g_textureCacheBlockStorage = blocks;
    g_textureCacheBlockBytes = kTextureCacheBlockBytes;
    g_textureCacheReadyBlocks = 0;
    g_textureCacheCapacity = ((int16_t)(count));
    g_textureCacheCursor = 0;
    g_persistentTextureBytes = 0;
    g_persistentTextureBase = 0;
}

static int32_t AllocatePersistentTextureSurface(int32_t bytes, KMSURFACEDESC *surface) {
    int32_t status = kmiFBallocEx(bytes / 2, surface, &g_textureCachePartnerSurface);
    if (!status) {
        uintptr_t address;
        uintptr_t bank;
        surface->KMS_USIZE dwTextureSize = ((uint32_t)(bytes)) / 2U;
        address = ((uintptr_t)(surface->pSurface));
        bank = 0;
        if (address >= 0x400000U) {
            address -= 0x400000U;
            bank = 4;
        }
        g_persistentTextureBase = (address & ~((uintptr_t)(3))) * 2U + (address & 3U) + bank;
        surface->pSurface = ((Uint32 *)(g_persistentTextureBase));
    }
    return status;
}

int32_t ReservePersistentTextureMemory(uint32_t bytes) {
    int32_t status;
    if (g_persistentTextureBase)
        return -1;
    bytes = (bytes + 0x7ffU) & ~0x7ffU;
    if (((int32_t)(bytes)) > ((int32_t)(kTextureCacheArenaLimit - g_persistentTextureBytes)))
        return -1;
    status = AllocatePersistentTextureSurface(((int32_t)(bytes)), &g_persistentTextureSurface);
    if (status)
        return status;
    g_persistentTextureBytes += bytes;
    g_persistentTextureUsed = 0;
    return status;
}

#if defined(SHENMUE_S1_SHC)
static PvrHeader g_textureUploadHeader;

#pragma inline(ReadTexturePayload)
static const uint32_t *ReadTexturePayload(const uint32_t *payload) {
    char name[5];
    const char *cursor = (const char *)payload;
    int32_t hasIndex = 0;
    name[0] = *cursor++;
    name[1] = *cursor++;
    name[2] = *cursor++;
    name[3] = *cursor;
    name[4] = 0;
    if (!strcmp(name, "GBIX"))
        hasIndex = 1;
    if (hasIndex == 1) {
        memcpy(&g_textureUploadHeader, payload + 3, sizeof(g_textureUploadHeader));
        payload += 7;
    } else {
        memcpy(&g_textureUploadHeader, payload, sizeof(g_textureUploadHeader));
        payload += 4;
    }
    if (g_textureUploadHeader.dataFormat == 0x0a)
        g_textureUploadHeader.dataFormat = 0x09;
    return payload;
}

#pragma inline(PublishNamedTextureCell)
static int32_t PublishNamedTextureCell(TextureCell *cell, uint32_t nameLow, uint32_t nameHigh, int16_t allocationType) {
    PublishTextureCell(cell);
    cell->nameLow = nameLow;
    cell->nameHigh = nameHigh;
    cell->allocationType = allocationType;
    g_textureNameLow[cell->handle] = nameLow;
    g_textureNameHigh[cell->handle] = nameHigh;
    return cell->handle;
}

static int32_t LoadTextureCellSurface(const uint32_t *payload, int32_t handle) {
    uint32_t format;
    register const uint32_t *pixels = ReadTexturePayload(payload);
    format = g_textureUploadHeader.pixelFormat | ((uint32_t)g_textureUploadHeader.dataFormat << 8U);
    if (kmCreateTextureSurface(&g_textureCellStorage[handle].surface, (int16_t)g_textureUploadHeader.width,
                             (int16_t)g_textureUploadHeader.height, format) != 0) {
        ++g_textureUploadFailureCount;
        return -1;
    }
    kmLoadTexture(&g_textureCellStorage[handle].surface, (uint32_t *)pixels, 0, 0);
    ++g_textureUploadCount;
    return 0;
}

int32_t AdmitDirectTexture(const uint32_t *texture) {
    TextureCell *cell;
    uint32_t nameLow;
    uint32_t nameHigh;
    texture += 2;
    nameLow = *texture++;
    nameHigh = *texture++;
    if (*texture != SHEN_NAME_VALUE(TEXTURE_PVR)) {
        while (*texture != SHEN_NAME_VALUE(TEXTURE_GBIX)) {
            ++texture;
            if (*texture == SHEN_NAME_VALUE(TEXTURE_PVR))
                break;
        }
    }
    cell = FindReusableTextureCell(nameLow, nameHigh);
    if (cell)
        return cell->handle;
    cell = AllocateTextureCell();
    if (!cell)
        return -1;
    if (LoadTextureCellSurface(texture, cell->handle) == -1)
        return -1;
    return PublishNamedTextureCell(cell, nameLow, nameHigh, 1);
}

static int32_t LoadCachedTextureCellSurface(const uint32_t *payload, int32_t handle) {
    uint32_t format;
    register const uint32_t *pixels = ReadTexturePayload(payload);
    format = g_textureUploadHeader.pixelFormat | ((uint32_t)g_textureUploadHeader.dataFormat << 8U);
    g_textureCellStorage[handle].surface.pSurface = (Uint32 *)g_textureCacheCursor;
    njCheckTextureFormatLow(&g_textureCellStorage[handle].surface, (int16_t)g_textureUploadHeader.width,
                             (int16_t)g_textureUploadHeader.height, format);
    g_textureCacheCursor = (g_textureCacheCursor +
        g_textureCellStorage[handle].surface.KMS_USIZE dwTextureSize + 0x7ffU) & ~(uintptr_t)0x7ff;
    kmLoadTexture(&g_textureCellStorage[handle].surface, (uint32_t *)pixels, 0, 0);
    ++g_textureUploadCount;
    return 0;
}

int32_t AdmitCachedTexture(const uint32_t *texture) {
    TextureCell *cell;
    uint32_t nameLow;
    uint32_t nameHigh;
    texture += 2;
    nameLow = *texture++;
    nameHigh = *texture++;
    if (*texture != SHEN_NAME_VALUE(TEXTURE_PVR)) {
        while (*texture != SHEN_NAME_VALUE(TEXTURE_GBIX)) {
            ++texture;
            if (*texture == SHEN_NAME_VALUE(TEXTURE_PVR))
                break;
        }
    }
    if (!g_textureCacheForceNew) {
        cell = FindReusableTextureCell(nameLow, nameHigh);
        if (cell)
            return cell->handle;
    }
    cell = AllocateTextureCell();
    if (!cell)
        return -1;
    if (LoadCachedTextureCellSurface(texture, cell->handle) == -1)
        return -1;
    return PublishNamedTextureCell(cell, nameLow, nameHigh, 2);
}

int32_t AdmitPersistentTexture(const uint32_t *texture) {
    TextureCell *cell;
    uint32_t nameLow;
    uint32_t nameHigh;
    texture += 2;
    nameLow = *texture++;
    nameHigh = *texture++;
    if (*texture != SHEN_NAME_VALUE(TEXTURE_PVR)) {
        while (*texture != SHEN_NAME_VALUE(TEXTURE_GBIX)) {
            ++texture;
            if (*texture == SHEN_NAME_VALUE(TEXTURE_PVR))
                break;
        }
    }
    cell = AllocateTextureCell();
    if (!cell)
        return -1;
    g_textureCacheCursor = g_persistentTextureBase + (uintptr_t)g_persistentTextureUsed;
    if (LoadCachedTextureCellSurface(texture, cell->handle) == -1)
        return -1;
    g_persistentTextureUsed = (int32_t)(g_textureCacheCursor - g_persistentTextureBase);
    if (g_persistentTextureUsed > (int32_t)(g_persistentTextureSurface.KMS_USIZE dwTextureSize * 2U))
        return -2;
    return PublishNamedTextureCell(cell, nameLow, nameHigh, 4);
}
#endif

#if SHENMUE_IS_S1
uint32_t GetTextureUploadCount() {
    return g_textureUploadCount;
}
#endif

#if SHENMUE_IS_S1
void TEXTURE_NoOp_0() {
}
#endif

#endif
