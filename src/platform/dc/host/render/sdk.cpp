#include "platform/dc/ninja.hpp"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" void *s2_host_map_texture_memory(unsigned bytes);
extern "C" int s2_host_upload_texture(unsigned address, unsigned width, unsigned height, unsigned type, const void *pixels, unsigned bytes);
extern "C" void s2_host_release_texture(unsigned address);
extern "C" int s2_host_set_display_mode(unsigned mode, unsigned format, unsigned dither, unsigned antiAlias);
extern "C" int s2_host_render_to_texture(unsigned address, unsigned width, unsigned height, unsigned format);
extern "C" unsigned hostTextureMemoryWords asm("__nj_texture_memory_size");
extern "C" void njSetPaletteMode(unsigned mode);
extern "C" void njSetPaletteData(int offset, int count, void *data);

namespace {
enum HostStatus { Success = 0, InvalidParameter = -1, OutOfMemory = -2, Unsupported = -3, InvalidSurface = -4, InvalidTextureType = -5 };
const unsigned VramBytes = 0x800000;
const unsigned TextureBankBytes = VramBytes / 2;
const unsigned InvalidTextureAddress = 0xffffffffU;
struct TextureBank {
    unsigned begin;
    unsigned end;
};
TextureBank textureBanks[2] = {{0, TextureBankBytes}, {TextureBankBytes, VramBytes}};
struct TextureBankSpace {
    unsigned total;
    unsigned largest;
    unsigned bestAddress;
    unsigned bestBytes;
};
unsigned VertexBase = 0x18000000;
unsigned VertexBytes = 0x400000;
struct TextureAllocation {
    unsigned address;
    unsigned bytes;
    unsigned type;
    KMSURFACEDESC *surface;
};
TextureAllocation textureAllocations[2048];
TextureAllocation textureViews[2048];

unsigned char *vram;
KMVERTEXCONTEXT currentContext;
alignas(32) KMDWORD globalParameters[16];
PKMDWORD vertexCursors[5], vertexStarts[5];
unsigned vertexCapacities[5];
#if SHENMUE_DC_HOST_S1
alignas(32) unsigned char directVertexList[0x400000];
#endif
KMCURRENTLISTSTATE listState;
KMVERTEXBUFFERPOINTER bufferBank;
PKMVERTEXBUFFERPOINTER bufferBanks[1];
KMPASSINFO passInfo;
int shadowStrength = -1;
int textureFilter;
unsigned displayMode, displayFormat, displayDither, displayAntiAlias;
unsigned globalClipWidth = 20, globalClipHeight = 15;
int pixelClip[4] = {0, 0, 639, 479};
unsigned autoSort = 1, latencyModel;
typedef void (*HostCallback)(void *);
HostCallback endOfVertexCallback, endOfRenderCallback;
void *endOfVertexParameter, *endOfRenderParameter;

unsigned SizeBits(unsigned size) {
    unsigned result = 0;
    while (size > 8) {
        size >>= 1;
        ++result;
    }
    return result;
}

bool ValidDimension(int size) {
    return size >= 8 && size <= 1024 && (size & (size - 1)) == 0;
}

unsigned MipTexels(unsigned width) {
    unsigned count = 1;
    while (width) {
        width >>= 1;
        count += width * width;
    }
    return count;
}

unsigned SmallVqCodebookBytes(unsigned width, bool mipmaps) {
    switch (width) {
    case 8:
    case 16:
        return 128;
    case 32:
        return mipmaps ? 512 : 256;
    case 64:
        return mipmaps ? 2048 : 1024;
    default:
        return 0;
    }
}

TextureAllocation *FindTexture(const KMSURFACEDESC *surface) {
    if (!surface)
        return 0;
    const unsigned address = static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(surface->pSurface));
    for (unsigned index = 0; index < 2048; ++index)
        if (textureAllocations[index].surface == surface && textureAllocations[index].address == address)
            return &textureAllocations[index];
    for (unsigned index = 0; index < 2048; ++index)
        if (textureViews[index].surface == surface && textureViews[index].address == address)
            return &textureViews[index];
    return 0;
}

TextureBankSpace GetTextureBankSpace(unsigned bank, unsigned requested) {
    const TextureBank range = textureBanks[bank];
    TextureBankSpace space = {0, 0, InvalidTextureAddress, InvalidTextureAddress};
    unsigned cursor = range.begin;
    for (;;) {
        unsigned nearest = range.end;
        unsigned after = range.end;
        for (unsigned index = 0; index < 2048; ++index) {
            const TextureAllocation &allocation = textureAllocations[index];
            if (allocation.surface && allocation.address >= cursor && allocation.address < nearest) {
                nearest = allocation.address;
                after = nearest + allocation.bytes;
            }
        }
        const unsigned bytes = nearest - cursor;
        space.total += bytes;
        if (bytes > space.largest)
            space.largest = bytes;
        if (bytes >= requested && bytes < space.bestBytes) {
            space.bestAddress = cursor;
            space.bestBytes = bytes;
        }
        if (nearest == range.end)
            return space;
        cursor = after;
    }
}

unsigned AllocateTextureBytes(unsigned bytes) {
    const TextureBankSpace first = GetTextureBankSpace(0, bytes);
    const TextureBankSpace second = GetTextureBankSpace(1, bytes);
    return first.largest < second.largest ? second.bestAddress : first.bestAddress;
}

void ResetTextureAllocations() {
    for (unsigned index = 0; index < 2048; ++index) {
        const TextureAllocation &allocation = textureAllocations[index];
        if (allocation.surface) {
            s2_host_release_texture(allocation.address);
        }
    }
    for (unsigned index = 0; index < 2048; ++index)
        if (textureViews[index].surface)
            s2_host_release_texture(textureViews[index].address);
    std::memset(textureAllocations, 0, sizeof(textureAllocations));
    std::memset(textureViews, 0, sizeof(textureViews));
}

void ConfigureTextureBanks() {
    if (displayFormat != 0 || hostTextureMemoryWords > VramBytes / 4) {
        std::fprintf(stderr, "UNSUPPORTED texture bank configuration format=%u words=%08x\n", displayFormat, hostTextureMemoryWords);
        __builtin_trap();
    }
    const unsigned textureBytes = ((hostTextureMemoryWords + 7U) & ~7U) * 4U;
    const unsigned framebufferBytes = 640U * 480U * 2U;
    if (textureBytes > VramBytes - framebufferBytes * 2U) {
        std::fprintf(stderr, "UNSUPPORTED texture bank reservation words=%08x framebuffer=%u\n", hostTextureMemoryWords, framebufferBytes);
        __builtin_trap();
    }
    unsigned nativeBytes = (VramBytes - textureBytes - framebufferBytes * 2U) / 2U;
    if (nativeBytes > TextureBankBytes / 2U)
        nativeBytes = TextureBankBytes / 2U;
    nativeBytes = (nativeBytes + 31U) & ~31U;
    textureBanks[0] = {nativeBytes * 2U, TextureBankBytes};
    textureBanks[1] = {TextureBankBytes, VramBytes};
    const unsigned firstFree = textureBanks[0].end - textureBanks[0].begin;
    const unsigned secondFree = textureBanks[1].end - textureBanks[1].begin;
    const unsigned bank = firstFree < secondFree ? 1U : 0U;
    const unsigned pairedFramebuffers = ((framebufferBytes + 31U) & ~31U) * 2U;
    if (pairedFramebuffers > textureBanks[bank].end - textureBanks[bank].begin)
        __builtin_trap();
    textureBanks[bank].begin += pairedFramebuffers;
}

unsigned SurfaceTextureWord(const KMSURFACEDESC *surface) {
    const unsigned flags = surface->fSurfaceFlags;
    return (flags << 31) | ((flags & 8) << 27) | (surface->PixelFormat & 0x38000000U) | ((~flags & 4) << 24) | ((flags & 16) << 21) |
        (static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(surface->pSurface)) >> 3);
}

unsigned BlendBits(KMBLENDINGMODE mode, bool source) {
    const unsigned sourceValues[12] = {5, 4, 6, 2, 7, 3, 5, 3, 4, 2, 1, 0};
    const unsigned destinationValues[12] = {5, 4, 6, 2, 7, 3, 5, 3, 4, 2, 1, 0};
    return source ? sourceValues[mode] : destinationValues[mode];
}

void SetBits(KMDWORD &word, unsigned mask, unsigned value) {
    word = (word & ~mask) | (value & mask);
}

KMDWORD FloatBits(float value) {
    KMDWORD bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

int AppendVertexBytes(KMVERTEXBUFFDESC *descriptor, unsigned list, const void *data, unsigned bytes) {
    if (!descriptor || !data || list >= 5 || !descriptor->pCurrentPtr)
        return InvalidParameter;
    const std::uintptr_t start = reinterpret_cast<std::uintptr_t>(vertexStarts[list]);
    const std::uintptr_t current = reinterpret_cast<std::uintptr_t>(descriptor->pCurrentPtr[list]);
    if (current < start || current - start > vertexCapacities[list] || bytes > vertexCapacities[list] - (current - start))
        return OutOfMemory;
    std::memcpy(reinterpret_cast<void *>(current), data, bytes);
    descriptor->pCurrentPtr[list] = reinterpret_cast<PKMDWORD>(current + bytes);
    return Success;
}
} // namespace

extern "C" {
alignas(16) unsigned hostSystemConfiguration[24] asm("__nj_SystemConfigStruct_") = {};
KMVERTEXBUFFDESC hostVertexDescriptor asm("__nj_vertex_buffer_") = {};
unsigned *hostUserVertexBuffer asm("__nj_usr_vertex_buffer_ptr_") = 0;
unsigned hostUserVertexBufferBytes asm("__nj_usr_vertex_buffer_size_") = 0;
unsigned hostTextureMemoryWords asm("__nj_texture_memory_size") = VramBytes / 4;
KMVERTEXCONTEXT *g_ninjaCurrentContext = &currentContext;
}

static_assert(sizeof(KMSURFACEDESC) == 32, "native surface layout");
static_assert(sizeof(KMVERTEXBUFFDESC) == 32, "native vertex descriptor layout");
static_assert(sizeof(KMVERTEXCONTEXT) == 192, "native context layout");
static_assert(sizeof(vertexCursors) == 20, "native vertex pointer table");

namespace {
int DescribeTexture(Sint32 width, Sint32 height, KMTEXTURETYPE type, unsigned &bytes, unsigned &flags, unsigned &format) {
    const unsigned category = (type >> 8) & 255;
    const unsigned colour = type & 255;
    if ((colour > 2 && colour != 4) || (colour == 4 && category >= 5 && category <= 8) || category < 1 || category > 17 || category == 10 || category == 12 ||
        category == 14 || category == 15)
        return InvalidTextureType;
    if (category != 5 && category != 7 && category != 9 && category != 11 && category != 13 && width != height)
        return InvalidTextureType;
    if (category >= 16 && !SmallVqCodebookBytes(width, category == 17))
        return Unsupported;
    unsigned bits = 16, textureFlags = 0, extra = 0, codebook = 0, textureFormat = colour;
    switch (category) {
    case 1:
    case 13:
        textureFlags = 4;
        break;
    case 2:
        textureFlags = 5;
        extra = MipTexels(width) * 2 + 4;
        break;
    case 3:
        textureFlags = 12;
        bits = 2;
        codebook = 2048;
        extra = width == 8 ? 16 : 0;
        break;
    case 4:
        textureFlags = 13;
        bits = 2;
        codebook = 2048;
        extra = MipTexels(width / 2) + 10;
        break;
    case 5:
        textureFlags = 6;
        bits = 4;
        textureFormat = 5;
        break;
    case 6:
        textureFlags = 7;
        bits = 4;
        textureFormat = 5;
        extra = MipTexels(width) / 2 + 21;
        break;
    case 7:
        textureFlags = 6;
        bits = 8;
        textureFormat = 6;
        break;
    case 8:
        textureFlags = 7;
        bits = 8;
        textureFormat = 6;
        extra = MipTexels(width) + 10;
        break;
    case 9:
        break;
    case 11:
        textureFlags = 16;
        break;
    case 16:
        textureFlags = 12;
        bits = 2;
        codebook = SmallVqCodebookBytes(width, false);
        break;
    case 17:
        textureFlags = 13;
        bits = 2;
        codebook = SmallVqCodebookBytes(width, true);
        extra = MipTexels(width / 2) + 10;
        break;
    default:
        return InvalidTextureType;
    }
    bytes = (static_cast<unsigned>(width) * height * bits + 7) / 8 + extra + codebook;
    flags = textureFlags;
    format = textureFormat;
    return Success;
}
} // namespace

extern "C" int kmCreateTextureSurface(KMSURFACEDESC *surface, Sint32 width, Sint32 height, KMTEXTURETYPE type) {
    if (!surface || !ValidDimension(width) || !ValidDimension(height))
        return InvalidParameter;
    unsigned bytes = 0, flags = 0, format = 0;
    const int described = DescribeTexture(width, height, type, bytes, flags, format);
    if (described != Success)
        return described;
    const unsigned allocatedBytes = (bytes + 31) & ~31U;
    TextureAllocation *allocation = 0;
    for (unsigned index = 0; index < 2048; ++index)
        if (!textureAllocations[index].surface) {
            allocation = &textureAllocations[index];
            break;
        }
    if (!allocation)
        return OutOfMemory;
    if (!vram) {
        vram = static_cast<unsigned char *>(s2_host_map_texture_memory(VramBytes));
        if (reinterpret_cast<std::uintptr_t>(vram) != 0x04000000) {
            vram = 0;
            return OutOfMemory;
        }
    }
    const unsigned address = AllocateTextureBytes(allocatedBytes);
    if (address == InvalidTextureAddress)
        return OutOfMemory;
    std::memset(surface, 0, sizeof(*surface));
    surface->SurfaceType = 2;
    surface->BitDepth = 1;
    surface->PixelFormat = format << 27;
    surface->Width = width;
    surface->Height = height;
    surface->dwTextureSize = bytes;
    surface->fSurfaceFlags = flags;
    surface->pSurface = reinterpret_cast<PKMDWORD>(address);
    allocation->address = address;
    allocation->bytes = allocatedBytes;
    allocation->type = type;
    allocation->surface = surface;
    return Success;
}

extern "C" int kmLoadTexture(KMSURFACEDESC *surface, Uint32 *pixels, Uint32 option0, Uint32 option1) {
    TextureAllocation *allocation = FindTexture(surface);
    if (!allocation || !pixels)
        return InvalidSurface;
    if (option0 || option1)
        return Unsupported;
    void *const destination = vram + allocation->address;
    std::memcpy(destination, pixels, surface->dwTextureSize);
    return s2_host_upload_texture(allocation->address, surface->Width, surface->Height, allocation->type, destination, surface->dwTextureSize);
}

extern "C" int kmFreeTexture(KMSURFACEDESC *surface) {
    const unsigned address = static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(surface->pSurface));
    if ((surface->SurfaceType & 0xffffU) == 3U) {
        return Unsupported;
    }
    for (unsigned index = 0; index < 2048; ++index) {
        TextureAllocation &allocation = textureAllocations[index];
        if (allocation.surface && allocation.address == address) {
            s2_host_release_texture(address);
            std::memset(&allocation, 0, sizeof(allocation));
            return Success;
        }
    }
    for (unsigned index = 0; index < 2048; ++index) {
        TextureAllocation &view = textureViews[index];
        if (view.surface == surface && view.address == address) {
            s2_host_release_texture(address);
            std::memset(&view, 0, sizeof(view));
            return Success;
        }
    }
    return 7;
}

extern "C" int kmGetFreeTextureMem(KMUINT32 *total, KMUINT32 *largest) {
    if (!total || !largest)
        return InvalidParameter;
    const TextureBankSpace first = GetTextureBankSpace(0, 0);
    const TextureBankSpace second = GetTextureBankSpace(1, 0);
    *total = first.total + second.total;
    *largest = first.largest < second.largest ? second.largest : first.largest;
    return Success;
}

extern "C" int kmiFBallocEx(int bytes, KMSURFACEDESC *first, KMSURFACEDESC *second) {
    if (!first || !second || bytes <= 0)
        return InvalidParameter;
    TextureAllocation *allocation = 0;
    for (unsigned index = 0; index < 2048; ++index)
        if (!textureAllocations[index].surface) {
            allocation = &textureAllocations[index];
            break;
        }
    if (!allocation)
        return OutOfMemory;
    if (!vram) {
        vram = static_cast<unsigned char *>(s2_host_map_texture_memory(VramBytes));
        if (reinterpret_cast<std::uintptr_t>(vram) != 0x04000000) {
            vram = 0;
            return OutOfMemory;
        }
    }
    const unsigned allocatedBytes = (static_cast<unsigned>(bytes) * 2U + 31U) & ~31U;
    const unsigned address = AllocateTextureBytes(allocatedBytes);
    if (address == InvalidTextureAddress)
        return OutOfMemory;
    std::memset(first, 0, sizeof(*first));
    std::memset(second, 0, sizeof(*second));
    first->SurfaceType = second->SurfaceType = 2;
    first->dwTextureSize = second->dwTextureSize = static_cast<unsigned>(bytes);
    first->pSurface = second->pSurface = reinterpret_cast<PKMDWORD>(address / 2U);
    allocation->address = address;
    allocation->bytes = allocatedBytes;
    allocation->type = 0;
    allocation->surface = first;
    return Success;
}

extern "C" void njCheckTextureFormatLow(KMSURFACEDESC *surface, int width, int height, unsigned type) {
    unsigned bytes = 0, flags = 0, format = 0;
    if (!surface || !ValidDimension(width) || !ValidDimension(height) || DescribeTexture(width, height, type, bytes, flags, format) != Success)
        return;
    const unsigned address = static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(surface->pSurface));
    TextureAllocation *view = 0;
    for (unsigned index = 0; index < 2048 && !view; ++index)
        if (textureViews[index].surface == surface)
            view = &textureViews[index];
    for (unsigned index = 0; index < 2048 && !view; ++index)
        if (!textureViews[index].surface)
            view = &textureViews[index];
    if (!view || address >= VramBytes)
        return;
    surface->SurfaceType = 2;
    surface->BitDepth = 1;
    surface->PixelFormat = format << 27;
    surface->Width = width;
    surface->Height = height;
    surface->dwTextureSize = bytes;
    surface->fSurfaceFlags = flags;
    view->address = address;
    view->bytes = (bytes + 31U) & ~31U;
    view->type = type;
    view->surface = surface;
}

extern "C" int kmGarbageCollectTexture() {
    return Success;
}

extern "C" int kmProcessVertexRenderState(KMVERTEXCONTEXT *context) {
    if (!context || context->ParamType < KM_POLYGON || context->ParamType > KM_SPRITE || context->ListType < KM_OPAQUE_POLYGON ||
        context->ListType > KM_PUNCHTHROUGH_POLYGON || context->SRCBlendingMode < KM_BOTHINVSRCALPHA || context->SRCBlendingMode > KM_ZERO ||
        context->DSTBlendingMode < KM_BOTHINVSRCALPHA || context->DSTBlendingMode > KM_ZERO)
        return InvalidParameter;
    const unsigned state = context->RenderState;
    KMDWORD &global = context->GLOBALPARAMBUFFER, &isp = context->ISPPARAMBUFFER, &tsp = context->TSPPARAMBUFFER;
    if (state & KM_PARAMTYPE)
        SetBits(global, 0xe0000000U, (context->ParamType == KM_SPRITE ? 5U : 4U) << 29);
    if (state & KM_LISTTYPE)
        SetBits(global, 0x07000000U, static_cast<unsigned>(context->ListType) << 24);
    if (state & KM_COLORTYPE)
        SetBits(global, 0x30U, static_cast<unsigned>(context->ColorType) << 4);
    if (state & KM_UVFORMAT) {
        SetBits(global, 1, static_cast<unsigned>(context->UVFormat));
        SetBits(isp, 1U << 22, static_cast<unsigned>(context->UVFormat) << 22);
    }
    if (state & KM_USERCLIPMODE)
        SetBits(global, 0x30000U, static_cast<unsigned>(context->UserClipMode) << 16);
    if (state & KM_DEPTHMODE)
        SetBits(isp, 0xe0000000U, static_cast<unsigned>(context->DepthMode) << 29);
    if (state & KM_CULLINGMODE)
        SetBits(isp, 0x18000000U, static_cast<unsigned>(context->CullingMode) << 27);
    if (state & KM_ZWRITEDISABLE)
        SetBits(isp, 1U << 26, static_cast<unsigned>(!!context->bZWriteDisable) << 26);
    if (state & KM_SHADINGMODE) {
        const unsigned texture = static_cast<unsigned>(context->ShadingMode) >> 1;
        const unsigned gouraud = static_cast<unsigned>(context->ShadingMode) & 1;
        SetBits(global, 10, (texture << 3) | (gouraud << 1));
        SetBits(isp, (1U << 25) | (1U << 23), (texture << 25) | (gouraud << 23));
    }
    if (state & KM_MODIFIER)
        SetBits(global, 1U << 7, static_cast<unsigned>(!!context->SelectModifier) << 7);
    if (state & KM_SRCBLENDINGMODE)
        SetBits(tsp, 7U << 29, BlendBits(context->SRCBlendingMode, true) << 29);
    if (state & KM_DSTBLENDINGMODE)
        SetBits(tsp, 7U << 26, BlendBits(context->DSTBlendingMode, false) << 26);
    if (state & KM_SRCSELECT)
        SetBits(tsp, 1U << 25, static_cast<unsigned>(!!context->bSRCSel) << 25);
    if (state & KM_DSTSELECT)
        SetBits(tsp, 1U << 24, static_cast<unsigned>(!!context->bDSTSel) << 24);
    if (state & KM_FOGMODE)
        SetBits(tsp, 3U << 22, static_cast<unsigned>(context->FogMode) << 22);
    if (state & KM_USESPECULAR) {
        SetBits(global, 4, static_cast<unsigned>(!!context->bUseSpecular) << 2);
        SetBits(isp, 1U << 24, static_cast<unsigned>(!!context->bUseSpecular) << 24);
    }
    if (state & KM_USEALPHA)
        SetBits(tsp, 1U << 20, static_cast<unsigned>(!!context->bUseAlpha) << 20);
    if (state & KM_IGNORETEXTUREALPHA)
        SetBits(tsp, 1U << 19, static_cast<unsigned>(!!context->bIgnoreTextureAlpha) << 19);
    if (state & KM_CLAMPUV)
        SetBits(tsp, 3U << 15, static_cast<unsigned>(context->ClampUV) << 15);
    if (state & KM_FLIPUV)
        SetBits(tsp, 3U << 17, static_cast<unsigned>(context->FlipUV) << 17);
    if (state & KM_FILTERMODE)
        SetBits(tsp, 3U << 13, static_cast<unsigned>(context->FilterMode) << 13);
    if (state & KM_SUPERSAMPLE)
        SetBits(tsp, 1U << 12, static_cast<unsigned>(!!context->bSuperSample) << 12);
    if (state & KM_MIPMAPDADJUST)
        SetBits(tsp, 15U << 8, context->MipMapAdjust << 8);
    if (state & KM_TEXTURESHADINGMODE)
        SetBits(tsp, 3U << 6, static_cast<unsigned>(context->TextureShadingMode) << 6);
    if (state & KM_COLORCLAMP)
        SetBits(tsp, 1U << 21, static_cast<unsigned>(!!context->bColorClamp) << 21);
    if (state & KM_DCALCEXACT)
        SetBits(isp, 1U << 20, static_cast<unsigned>(!!context->bDCalcExact) << 20);
    if ((global & 8) && context->pTextureSurfaceDesc) {
        const KMSURFACEDESC *surface = context->pTextureSurfaceDesc;
        context->TexturePARAMBUFFER = SurfaceTextureWord(surface);
        SetBits(tsp, 63, (SizeBits(surface->Width) << 3) | SizeBits(surface->Height));
        {
            const unsigned format = (surface->PixelFormat >> 27) & 7;
            if (format == 5)
                SetBits(context->TexturePARAMBUFFER, 63U << 21, context->PaletteBank << 21);
            else if (format == 6)
                SetBits(context->TexturePARAMBUFFER, 3U << 25, context->PaletteBank << 25);
        }
    }
    return Success;
}

extern "C" int kmSetVertexRenderState(KMVERTEXCONTEXT *context) {
    if (!context || !hostVertexDescriptor.pCurrentListState || !hostVertexDescriptor.pGlobalParam)
        return InvalidParameter;
    KMDWORD *header = hostVertexDescriptor.pGlobalParam;
    std::memset(header, 0, 64);
    header[0] = context->GLOBALPARAMBUFFER;
    header[1] = context->ParamType == KM_MODIFIERVOLUME ? context->ModifierInstruction : context->ISPPARAMBUFFER;
    header[2] = context->TSPPARAMBUFFER;
    header[3] = context->TexturePARAMBUFFER;
    listState.ListType = static_cast<unsigned>(context->ListType);
    listState.GlobalParamSize = 32;
    if (context->ParamType == KM_SPRITE) {
        const float values[8] = {context->fFaceColorAlpha, context->fFaceColorRed, context->fFaceColorGreen, context->fFaceColorBlue,
            context->fOffsetColorAlpha, context->fOffsetColorRed, context->fOffsetColorGreen, context->fOffsetColorBlue};
        for (unsigned colour = 0; colour < 2; ++colour) {
            unsigned packed = 0;
            for (unsigned component = 0; component < 4; ++component) {
                const float value = values[colour * 4 + component];
                const unsigned channel = value <= 0 ? 0 : value >= 1 ? 255 : static_cast<unsigned>(value * 255.0f);
                packed = (packed << 8U) | channel;
            }
            header[4 + colour] = packed;
        }
    } else if (context->ColorType == KM_INTENSITY) {
        const bool offset = (header[0] & 4U) != 0;
        const unsigned face = offset ? 8 : 4;
        header[face] = FloatBits(context->fFaceColorAlpha);
        header[face + 1] = FloatBits(context->fFaceColorRed);
        header[face + 2] = FloatBits(context->fFaceColorGreen);
        header[face + 3] = FloatBits(context->fFaceColorBlue);
        if (offset) {
            listState.GlobalParamSize = 64;
            header[12] = FloatBits(context->fOffsetColorAlpha);
            header[13] = FloatBits(context->fOffsetColorRed);
            header[14] = FloatBits(context->fOffsetColorGreen);
            header[15] = FloatBits(context->fOffsetColorBlue);
        }
    }
    return Success;
}

extern "C" void njInitVertexBuffer(int opaque, int opaqueModifier, int transparent, int transparentModifier, int punchThrough) {
    if (*reinterpret_cast<volatile unsigned *>(0xa05f689cU) >= 8U) {
        ResetTextureAllocations();
        ConfigureTextureBanks();
    }
    const unsigned configured = hostSystemConfiguration[9] & 0x1fffffffU;
    if (configured >= 0x0c000000U && configured < 0x0d000000U) {
        VertexBase = configured;
        VertexBytes = 0x0d000000U - configured;
    }
    const int counts[5] = {opaque, opaqueModifier, transparent, transparentModifier, punchThrough};
    unsigned bytes[5], used = 0;
    for (unsigned index = 0; index < 5; ++index) {
        if (counts[index] < 0 && !(index == 0 && counts[index] == -1))
            __builtin_trap();
        if (counts[index] > static_cast<int>(VertexBytes / 4))
            __builtin_trap();
        bytes[index] = counts[index] > 0 ? (static_cast<unsigned>(counts[index]) * 4 + 31) & ~31U : 0;
        if (bytes[index] > VertexBytes - used)
            __builtin_trap();
        used += bytes[index];
    }
#if SHENMUE_DC_HOST_WHATS
    if (opaque == -1 && used) {
        const unsigned scale = VertexBytes / used;
        for (unsigned &capacity : bytes)
            capacity *= scale;
    }
#elif !SHENMUE_DC_HOST_S1
    if (opaque == -1)
        bytes[0] = VertexBytes - used;
#endif
    unsigned address = VertexBase;
    for (unsigned index = 0; index < 5; ++index) {
        vertexStarts[index] = vertexCursors[index] = reinterpret_cast<PKMDWORD>(address);
        bufferBank.pListBase[index] = vertexStarts[index];
        vertexCapacities[index] = bytes[index];
        address += bytes[index];
    }
#if SHENMUE_DC_HOST_S1
    if (opaque == -1) {
        vertexStarts[0] = vertexCursors[0] = reinterpret_cast<PKMDWORD>(directVertexList);
        bufferBank.pListBase[0] = vertexStarts[0];
        vertexCapacities[0] = sizeof(directVertexList);
    }
#endif
    bufferBanks[0] = &bufferBank;
    hostVertexDescriptor.pCurrentPtr = vertexCursors;
    hostVertexDescriptor.pGlobalParam = globalParameters;
    hostVertexDescriptor.pCurrentListState = &listState;
    hostVertexDescriptor.ppBuffer = bufferBanks;
    hostVertexDescriptor.pFirstPassPtr = vertexStarts;
    hostVertexDescriptor.nMaxBank = 1;
    hostVertexDescriptor.pPassInfo = &passInfo;
    passInfo.pVertexBuffer = reinterpret_cast<PKMDWORD>(VertexBase);
    passInfo.nVertexBufferSize = VertexBytes;
    listState.nMaxPass = 1;
    hostUserVertexBuffer = reinterpret_cast<unsigned *>(VertexBase);
    hostUserVertexBufferBytes = VertexBytes;
}

extern "C" void njInitSystem(int mode, int frame, int count) {
    autoSort = 1;
    if (frame != 0) {
        std::fprintf(stderr, "UNSUPPORTED native display format %d\n", frame);
        __builtin_trap();
    }
    ResetTextureAllocations();
    textureBanks[0] = {0, TextureBankBytes};
    textureBanks[1] = {TextureBankBytes, VramBytes};
    std::memset(&currentContext, 0, sizeof(currentContext));
#if SHENMUE_DC_HOST_S1
    currentContext.RenderState = 0x03f3ffffU;
    currentContext.ColorType = KM_FLOATINGCOLOR;
    currentContext.DepthMode = KM_GREATEREQUAL;
    currentContext.CullingMode = KM_CULLSMALL;
    currentContext.ShadingMode = KM_NOTEXTUREGOURAUD;
    currentContext.SRCBlendingMode = KM_SRCALPHA;
    currentContext.DSTBlendingMode = KM_INVSRCALPHA;
    currentContext.FogMode = KM_NOFOG;
    currentContext.MipMapAdjust = 4;
    currentContext.TextureShadingMode = KM_MODULATE_ALPHA;
    currentContext.fFaceColorAlpha = currentContext.fFaceColorRed = currentContext.fFaceColorGreen = currentContext.fFaceColorBlue = 1;
    currentContext.fOffsetColorAlpha = 1;
#else
    currentContext.RenderState = 0xffffffffU;
    currentContext.ParamType = KM_POLYGON;
    currentContext.DepthMode = KM_GREATEREQUAL;
    currentContext.CullingMode = KM_CULLSMALL;
    currentContext.SRCBlendingMode = KM_ONE;
    currentContext.DSTBlendingMode = KM_ZERO;
    currentContext.FogMode = KM_NOFOG;
    currentContext.MipMapAdjust = 4;
    currentContext.TextureShadingMode = KM_MODULATE;
    currentContext.fFaceColorAlpha = currentContext.fFaceColorRed = currentContext.fFaceColorGreen = currentContext.fFaceColorBlue = 1;
#endif
    g_ninjaCurrentContext = &currentContext;
    displayMode = static_cast<unsigned>(mode);
    displayFormat = 0;
    hostSystemConfiguration[1] = 0;
    hostTextureMemoryWords = VramBytes / 4;
    hostSystemConfiguration[7] = VramBytes / 4;
    hostSystemConfiguration[9] = VertexBase;
    hostSystemConfiguration[10] = VertexBytes / 4;
    hostSystemConfiguration[23] = 0;
    if (s2_host_set_display_mode(mode, 0, 0, 0) != 0 || count <= 0)
        __builtin_trap();
    kmProcessVertexRenderState(&currentContext);
    kmSetVertexRenderState(&currentContext);
}

extern "C" int kmfSetVertexBufferBaseAddress(void *memory, unsigned offset) {
    if ((reinterpret_cast<std::uintptr_t>(memory) & 31) || offset >= VertexBytes)
        return InvalidParameter;
    const unsigned address = static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(memory)) & 0x1fffffffU;
    hostSystemConfiguration[9] = address + offset;
    hostUserVertexBuffer = reinterpret_cast<unsigned *>(address + offset);
    return Success;
}

extern "C" int kmfGetInternalSystemMetrics(unsigned *metrics) {
    if (!metrics)
        return InvalidParameter;
    std::memset(metrics, 0, 50 * sizeof(unsigned));
    for (unsigned index = 0; index < 5; ++index) {
        metrics[10 + index] =
            static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(vertexCursors[index]) - reinterpret_cast<std::uintptr_t>(vertexStarts[index]));
        metrics[15 + index] = vertexCapacities[index];
    }
    return Success;
}

extern "C" int kmChangeLatencyModel(unsigned model, unsigned flags) {
    if (model > 1)
        return InvalidParameter;
    latencyModel = model;
    hostSystemConfiguration[1] = (hostSystemConfiguration[1] & ~0x30U) | (model ? 0x10U : 0) | (flags & 0x20U);
    return Success;
}

extern "C" void kmiDiscardRenderPipeline() {
    for (unsigned index = 0; index < 5; ++index)
        vertexCursors[index] = vertexStarts[index];
    listState.flags = 0;
}

extern "C" int kmSetCheapShadowMode(int strength) {
    if (strength > 255)
        return InvalidParameter;
    shadowStrength = strength;
    return Success;
}

extern "C" int kmSetUserClipping(KMVERTEXBUFFDESC *descriptor, unsigned list, int left, int top, int right, int bottom) {
    if (left < 0 || top < 0 || right < left || bottom < top || right > 63 || bottom > 31)
        return InvalidParameter;
    const unsigned packet[8] = {
        0x20000000U, 0, 0, 0, static_cast<unsigned>(left), static_cast<unsigned>(top), static_cast<unsigned>(right), static_cast<unsigned>(bottom)};
    return AppendVertexBytes(descriptor, list, packet, sizeof(packet));
}

extern "C" void njTextureFilterMode(int mode) {
    if (mode < 0 || mode > 3)
        __builtin_trap();
    textureFilter = mode;
    g_ninjaCurrentContext->FilterMode = static_cast<KMFILTERMODE>(mode);
    g_ninjaCurrentContext->RenderState = KM_FILTERMODE;
    kmProcessVertexRenderState(g_ninjaCurrentContext);
}

extern "C" int kmStartVertexStrip(KMVERTEXBUFFDESC *descriptor) {
    if (!descriptor || !descriptor->pCurrentListState || !descriptor->pGlobalParam)
        return InvalidParameter;
    return AppendVertexBytes(descriptor, descriptor->pCurrentListState->ListType, descriptor->pGlobalParam, descriptor->pCurrentListState->GlobalParamSize);
}

extern "C" int kmSetVertex(KMVERTEXBUFFDESC *descriptor, const void *vertices, int type, int bytes) {
    if (!descriptor || !descriptor->pCurrentListState || type < 0 || type > 17 || bytes < 0 || (bytes & 31))
        return InvalidParameter;
    descriptor->pCurrentListState->VertexType = type;
    return AppendVertexBytes(descriptor, descriptor->pCurrentListState->ListType, vertices, static_cast<unsigned>(bytes));
}

extern "C" int kmSetGlobalClipping(unsigned width, unsigned height) {
    if (!width || width > 64 || !height || height > 32)
        return InvalidParameter;
    globalClipWidth = width;
    globalClipHeight = height;
    return Success;
}

extern "C" int kmSetPixelClipping(int left, int top, int right, int bottom) {
    if (left < 0 || top < 0 || right < left || bottom < top)
        return InvalidParameter;
    pixelClip[0] = left;
    pixelClip[1] = top;
    pixelClip[2] = right;
    pixelClip[3] = bottom;
    return Success;
}

extern "C" int kmSetDisplayMode(unsigned mode, int format, unsigned dither, unsigned antiAlias) {
    const int result = s2_host_set_display_mode(mode, static_cast<unsigned>(format), dither, antiAlias);
    if (result)
        return result;
    displayMode = mode;
    displayFormat = format;
    displayDither = dither;
    displayAntiAlias = antiAlias;
    return Success;
}

extern "C" int kmChangeDisplayFilterMode(unsigned format, unsigned dither, unsigned antiAlias) {
    return kmSetDisplayMode(displayMode, static_cast<int>(format), dither, antiAlias);
}

extern "C" int kmRenderTexture(KMSURFACEDESC *surface) {
    if (!FindTexture(surface))
        return InvalidSurface;
    return s2_host_render_to_texture(
        static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(surface->pSurface)), surface->Width, surface->Height, surface->PixelFormat);
}

extern "C" int kmSetPaletteMode(unsigned mode) {
    if (mode > 3)
        return InvalidParameter;
    njSetPaletteMode(mode);
    return Success;
}

extern "C" int kmSetPaletteData(const unsigned *colours) {
    if (!colours)
        return InvalidParameter;
    njSetPaletteData(0, 1024, const_cast<unsigned *>(colours));
    return Success;
}

extern "C" int kmSetEndOfVertexCallback(HostCallback callback, void *parameter) {
    endOfVertexCallback = callback;
    endOfVertexParameter = parameter;
    return Success;
}

extern "C" int kmSetEORCallback(HostCallback callback, void *parameter) {
    endOfRenderCallback = callback;
    endOfRenderParameter = parameter;
    return Success;
}

extern "C" int kmSetHSyncCallback(HostCallback, void *) {
    return Unsupported;
}
extern "C" int kmSetHSyncLine(unsigned) {
    return Unsupported;
}
extern "C" int kmGetCurrentScanline(int *) {
    return Unsupported;
}
extern "C" int kmSetAutoSortMode(int enabled) {
    if (enabled != 0 && enabled != 1)
        return InvalidParameter;
    autoSort = static_cast<unsigned>(enabled);
    return Success;
}
extern "C" int kmUseAnotherModifier(Uint32 enabled) {
    if (enabled > 1)
        return InvalidParameter;
    passInfo.nDirectTransferList = (passInfo.nDirectTransferList & ~0x80U) | (enabled ? 0x80U : 0);
    return Success;
}
extern "C" int kmResetRenderer() {
    kmiDiscardRenderPipeline();
    return Success;
}
extern "C" int kmSetSystemConfiguration(void *configuration) {
    if (!configuration)
        return InvalidParameter;
#if SHENMUE_DC_HOST_S1
    if (configuration != hostSystemConfiguration || hostSystemConfiguration[23] != 0x20)
        return Unsupported;
    hostTextureMemoryWords = hostSystemConfiguration[7];
    int counts[5];
    for (unsigned list = 0; list < 5; ++list) {
        float percentage;
        std::memcpy(&percentage, &hostSystemConfiguration[11 + list], sizeof(percentage));
        counts[list] = static_cast<int>(static_cast<float>(hostSystemConfiguration[10]) * percentage / 100.0f);
    }
    if (!counts[0])
        counts[0] = -1;
    njInitVertexBuffer(counts[0], counts[1], counts[2], counts[3], counts[4]);
    return Success;
#else
    return Unsupported;
#endif
}

#if SHENMUE_DC_HOST_S1
namespace {
NJS_TEXMEMLIST *hostTextureList;
Uint32 hostTextureListCount;
}

extern "C" void njInitTexture(NJS_TEXMEMLIST *memory, Uint32 count) {
    hostTextureList = memory;
    hostTextureListCount = count;
}

#if SHENMUE_DC_HOST_WHATS
static KMSURFACEDESC *TextureSurface(NJS_TEXMEMLIST &entry) {
    static_assert(offsetof(NJS_TEXSURFACE, pVirtual) == sizeof(KMSURFACEDESC));
    static_assert(offsetof(NJS_TEXSURFACE, pSurface) == offsetof(KMSURFACEDESC, pSurface));
    return reinterpret_cast<KMSURFACEDESC *>(&entry.texinfo.texsurface);
}

extern "C" void njSetTextureInfo(NJS_TEXINFO *info, Uint16 *pixels, Sint32 type, Sint32 width, Sint32 height) {
    *info = {};
    info->texaddr = pixels;
    info->texsurface.Type = type;
    info->texsurface.nWidth = width;
    info->texsurface.nHeight = height;
}

extern "C" void njSetTextureName(NJS_TEXNAME *name, void *data, Uint32 index, Uint32 attributes) {
    *name = {data, attributes, index};
}

extern "C" Sint32 njLoadTexture(NJS_TEXLIST *textures) {
    for (Uint32 i = 0; i < textures->nbTexture; ++i) {
        const auto &name = textures->textures[i];
        const auto *info = static_cast<const NJS_TEXINFO *>(name.filename);
        if (name.texaddr >= hostTextureListCount || !info)
            return InvalidParameter;
        auto &entry = hostTextureList[name.texaddr];
        if (entry.count)
            return InvalidSurface;
        auto *surface = TextureSurface(entry);
        const auto &source = info->texsurface;
        int status = kmCreateTextureSurface(surface, source.nWidth, source.nHeight, static_cast<KMTEXTURETYPE>(source.Type));
        if (status != Success)
            return status;
        status = kmLoadTexture(surface, static_cast<Uint32 *>(info->texaddr));
        if (status != Success) {
            kmFreeTexture(surface);
            return status;
        }
        entry.globalIndex = name.texaddr;
        entry.tspparambuffer = (SizeBits(surface->Width) << 3) | SizeBits(surface->Height);
        entry.texparambuffer = SurfaceTextureWord(surface) | ((surface->fSurfaceFlags & 2U) << 23);
        entry.count = 1;
    }
    return Success;
}

extern "C" Sint32 njReLoadTextureNumG(Uint32 index, void *pixels, Uint32, Uint32 lod) {
    if (index >= hostTextureListCount || !hostTextureList[index].count || lod)
        return InvalidParameter;
    return kmLoadTexture(TextureSurface(hostTextureList[index]), static_cast<Uint32 *>(pixels));
}

extern "C" Sint32 njSetTexture(NJS_TEXLIST *textures) {
    if (!textures->nbTexture || textures->textures->texaddr >= hostTextureListCount)
        return InvalidParameter;
    const auto &entry = hostTextureList[textures->textures->texaddr];
    SetBits(g_ninjaCurrentContext->TSPPARAMBUFFER, 63, entry.tspparambuffer);
    g_ninjaCurrentContext->TexturePARAMBUFFER = entry.texparambuffer;
    return Success;
}

extern "C" Sint32 njReleaseTextureNumG(Uint32 index) {
    if (index >= hostTextureListCount || !hostTextureList[index].count)
        return InvalidSurface;
    auto &entry = hostTextureList[index];
    const int status = kmFreeTexture(TextureSurface(entry));
    if (status == Success)
        entry = {};
    return status;
}

extern "C" void njReleaseTextureAll() {
    for (Uint32 i = 0; i < hostTextureListCount; ++i)
        if (hostTextureList[i].count)
            njReleaseTextureNumG(i);
}

extern "C" void njReleaseCacheTextureAll() {
    kmGarbageCollectTexture();
}
#endif

extern "C" void njDrawTextureH(NJS_TEXTUREH_VTX *vertices, int count, int texture, int flags) {
    const unsigned parameter = flags ? 0x0210000eU : 0x0008000eU;
    const unsigned list = flags ? 2U : 0U;
    NJS_TEXMEMLIST *entry = nullptr;
    for (Uint32 index = 0; hostTextureList && index < hostTextureListCount; ++index) {
        if (hostTextureList[index].globalIndex == static_cast<Uint32>(texture)) {
            entry = &hostTextureList[index];
            break;
        }
    }
    if (!entry || !vertices || count < 1)
        return;
    KMVERTEXCONTEXT *const context = g_ninjaCurrentContext;
    context->GLOBALPARAMBUFFER = (context->GLOBALPARAMBUFFER & 0xfdffff00U) | (parameter & 0x020000ffU);
    context->TSPPARAMBUFFER = (context->TSPPARAMBUFFER & 0xffe7ffc0U) | (parameter & 0x00180000U) | (entry->tspparambuffer & 63U);
    context->TexturePARAMBUFFER = entry->texparambuffer;
    const unsigned header[8] = {static_cast<unsigned>(context->GLOBALPARAMBUFFER), static_cast<unsigned>(context->ISPPARAMBUFFER),
        static_cast<unsigned>(context->TSPPARAMBUFFER), static_cast<unsigned>(context->TexturePARAMBUFFER)};
    if (AppendVertexBytes(&hostVertexDescriptor, list, header, sizeof(header)) != Success)
        return;
    for (int index = 0; index < count; ++index) {
        unsigned packet[8];
        packet[0] = index + 1 == count ? 0xf0000000U : 0xe0000000U;
        std::memcpy(&packet[1], &vertices[index], sizeof(NJS_TEXTUREH_VTX));
        if (AppendVertexBytes(&hostVertexDescriptor, list, packet, sizeof(packet)) != Success)
            return;
    }
}
#endif

extern "C" int s2_host_get_vertex_list(unsigned index, const void **data, unsigned *bytes) {
    if (index >= 5 || !data || !bytes)
        return InvalidParameter;
    *data = vertexStarts[index];
    *bytes = static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(vertexCursors[index]) - reinterpret_cast<std::uintptr_t>(vertexStarts[index]));
    return Success;
}
extern "C" void s2_host_reset_vertex_lists() {
    kmiDiscardRenderPipeline();
}
extern "C" void s2_host_renderer_callbacks(unsigned phase) {
    if (phase == 0 && endOfVertexCallback)
        endOfVertexCallback(endOfVertexParameter);
    if (phase == 1 && endOfRenderCallback)
        endOfRenderCallback(endOfRenderParameter);
}
extern "C" int s2_host_shadow_strength() {
    return shadowStrength;
}
extern "C" unsigned s2_host_auto_sort() {
    return autoSort;
}
extern "C" void s2_host_get_pixel_clip(int *rectangle) {
    rectangle[0] = pixelClip[0];
    rectangle[1] = pixelClip[1];
    rectangle[2] = pixelClip[2];
    rectangle[3] = pixelClip[3];
}

extern "C" void s2_host_get_global_clip(unsigned *width, unsigned *height) {
    *width = globalClipWidth;
    *height = globalClipHeight;
}
