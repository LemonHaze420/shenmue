#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

extern KMDWORD kmiLastTextureAddress asm("__Q27shenmue2s2.g_lastLoadedTexturePixels");

extern const KMDWORD kmiCodebookSize[7];
extern const KMDWORD kmiCodebookSizeMipmap[7];
extern KMSTATUS kmiFBfree(KMINT32 address);
extern KMSTATUS kmiFBSortQueue(void);
extern KMSTATUS kmiTXalloc(KMINT32 size, KMSURFACEDESC *surface);
extern KMSTATUS kmiABSalloc(KMINT32 size, KMSURFACEDESC *surface);
extern KMSTATUS kmiVQalloc(KMSURFACEDESC *surface);
extern KMSTATUS kmiVQFBfree(KMSURFACEDESC *surface);
extern KMSTATUS kmiFBgetfreemem(KMINT32 *frontFree, KMINT32 *backFree, KMINT32 *vqFree, KMINT32 *largest);
extern KMDWORD kmiGetTextureSizeIndex(KMDWORD width, KMDWORD height);
extern KMSTATUS kmiCopyToFrameBuffer(void *destination, const void *source, KMDWORD size);
extern KMSTATUS kmiCopyFromFrameBuffer(void *destination, const void *source, KMDWORD size);
extern void kmiGetVQTexture(KMBYTE *destination, KMDWORD source, KMDWORD width, KMDWORD mipmapped);
extern KMSTATUS kmiReLoadMipmap4BPP(KMSURFACEDESC *surface, KMBYTE *texture, KMINT32 width);
extern KMSTATUS kmiReLoadMipmap8BPP(KMSURFACEDESC *surface, KMBYTE *texture, KMINT32 width);
extern KMSTATUS kmiReLoadMipmap16BPP(KMSURFACEDESC *surface, KMBYTE *texture, KMINT32 width);
extern KMSTATUS kmiReLoadMipmapVQ(KMSURFACEDESC *surface, KMBYTE *texture, KMINT32 width);
extern KMSTATUS kmiSetTextureSurface(KMSURFACEDESC *surface, KMINT32 width, KMINT32 height, KMDWORD textureType);
extern KMSTATUS kmiFBGarbageCollect(void);
extern void kmiExecuteCallback(int index);
extern void kmiLoadSmallVQTexture(void *destination, const void *source, KMDWORD width, KMDWORD flags);
extern void kmiLoadMipmapTexture(KMBYTE *destination, const KMBYTE *source, KMDWORD width);
extern void kmiReadMipmapTexture(KMBYTE *destination, const KMBYTE *source, KMDWORD width);
extern void kmiCopyFromPVRMemory(void *, const void *, KMDWORD);
extern int kmiDMAtoTARequest(KMDWORD, KMDWORD *, KMDWORD, KMDWORD, volatile KMDWORD **);
extern void kmiWaitForFinishDMA(void);

// @verified - d
KMSTATUS kmSetStrideWidth(int width) {
    int stride = (width & 0x3e0) >> 5;
    kmiWriteRegister(228, (kmiReadRegister(228) & ~31) | stride);
    return 0;
}

// @verified - d
KMSTATUS kmCreateTextureSurface(KMSURFACEDESC *surface, KMINT32 width, KMINT32 height, KMDWORD format) {
    KMSTATUS status = kmiSetTextureSurface(surface, width, height, format);
    if (status) return status;
    if ((surface->SurfaceType & 0xffff) == 3) status = kmiVQalloc(surface);
    else status = kmiTXalloc(surface->dwTextureSize, surface);
    if (status == 3) kmiExecuteCallback(status);
    kmiLastTextureAddress = (KMDWORD)surface->pSurface + 0x4000000;
    return status;
}

// @verified - d
KMSTATUS kmCreateCombinedTextureSurface(KMSURFACEDESC *first, KMSURFACEDESC *second, KMINT32 width, KMINT32 height, KMDWORD format) {
    KMSTATUS status = kmiSetTextureSurface(first, width, height, format);
    if (status) return status;
    second->SurfaceType = first->SurfaceType;
    second->BitDepth = first->BitDepth;
    second->PixelFormat = first->PixelFormat;
    second->Width = first->Width;
    second->Height = first->Height;
    second->dwTextureSize = first->dwTextureSize;
    second->fSurfaceFlags = first->fSurfaceFlags;
    if ((first->SurfaceType & 0xffff) == 3) {
        if ((status = kmiVQalloc(first)) == 3) {
            kmiExecuteCallback(status);
        } else if ((status = kmiVQalloc(second)) == 3) {
            kmiVQFBfree(first);
            kmiExecuteCallback(status);
        }
    } else {
        if ((status = kmiTXalloc(first->dwTextureSize, first)) == 3) {
            kmiExecuteCallback(status);
        } else if ((status = kmiTXalloc(second->dwTextureSize, second)) == 3) {
            kmiFBfree(first->pSurface);
            kmiExecuteCallback(status);
        }
    }
    return status;
}

// @verified - d
KMSTATUS kmCreateContiguousTextureSurface(KMSURFACEDESC *surface, KMINT32 count, KMINT32 width, KMINT32 height, KMDWORD format) {
    KMSTATUS status;
    KMDWORD *address;
    KMINT32 i, j;
    status = kmiSetTextureSurface(surface, width, height, format);
    if (status) return status;
    if ((surface->SurfaceType & 0xffff) == 3) return 4;
    if (count > 1) {
        for (i = 1; i < count; ++i) {
            surface[i].SurfaceType = surface->SurfaceType;
            surface[i].BitDepth = surface->BitDepth;
            surface[i].PixelFormat = surface->PixelFormat;
            surface[i].Width = surface->Width;
            surface[i].Height = surface->Height;
            surface[i].dwTextureSize = surface->dwTextureSize;
            surface[i].fSurfaceFlags = surface->fSurfaceFlags;
        }
    }
    status = kmiTXalloc(surface->dwTextureSize * count, surface);
    if (status == 3) {
        kmiExecuteCallback(status);
        return status;
    }
    address = surface->pSurface;
    kmiFBfree(address);
    for (i = 0; i < count; ++i) {
        surface[i].pSurface = address;
        status = kmiABSalloc(surface[i].dwTextureSize, &surface[i]);
        address += surface[i].dwTextureSize >> 2;
        if (status == 3) {
            for (j = 0; j < i; ++j) kmiFBfree(surface[i].pSurface);
            kmiExecuteCallback(3);
            return status;
        }
    }
    return status;
}

// @verified - d
KMSTATUS kmLoadTexture(KMSURFACEDESC *surface, KMDWORD *texture, KMBOOLEAN autoMipmap, KMBOOLEAN dither) {
    if (autoMipmap == 1 || dither == 1) return 4;
    if ((surface->SurfaceType & 0xffff) == 3) kmiLoadSmallVQTexture(surface->pSurface, texture, surface->Width, surface->fSurfaceFlags);
    else if ((surface->fSurfaceFlags & 45) == 5) kmiLoadMipmapTexture(surface->pSurface, texture, surface->Width);
    else kmiCopyToFrameBuffer(surface->pSurface, texture, surface->dwTextureSize);
    return 0;
}

// @verified - d
KMSTATUS kmLoadTextureBlock(KMSURFACEDESC *surface, KMDWORD *texture, KMDWORD block, KMDWORD blockSize) {
    KMDWORD header, offset, size, remain;
    if ((surface->SurfaceType & 0xffff) == 3) return 4;
    header = (surface->fSurfaceFlags & 45) == 5 ? 4 : 0;
    size = blockSize * 32;
    offset = block * size + header;
    remain = surface->dwTextureSize - offset;
    if (offset >= surface->dwTextureSize) return 12;
    if (remain > size) remain = size;
    kmiCopyToFrameBuffer((KMDWORD)surface->pSurface + offset, texture, remain);
    return 0;
}

// @verified - d
KMSTATUS kmLoadTexturePart(KMSURFACEDESC *surface, KMDWORD *texture, KMDWORD offset, KMDWORD size) {
    KMDWORD header, start, remain;
    start = offset & ~3;
    size &= ~3;
    if (size) {
        if ((surface->SurfaceType & 0xffff) == 3) return 4;
        header = (surface->fSurfaceFlags & 45) == 5 ? 4 : 0;
        start += header;
        remain = surface->dwTextureSize - start;
        if (start >= surface->dwTextureSize) return 7;
        if (remain > size) remain = size;
        kmiCopyToFrameBuffer((KMDWORD)surface->pSurface + start, texture, remain);
    }
    return 0;
}

// @verified - d
KMSTATUS kmLoadRectangleTexturePart(KMSURFACEDESC *surface, KMDWORD *texture, KMDWORD width, KMDWORD height, KMDWORD x, KMDWORD y, KMDWORD sourceX,
                                    KMDWORD sourceY, KMDWORD sourceWidth) {
    KMDWORD stride, line, i, destination;
    KMDWORD *source;
    if (surface->fSurfaceFlags & 45) return 4;
    stride = surface->Width * 2;
    line = width * 2;
    destination = stride * y + x * 2 + (KMDWORD)surface->pSurface;
    if (sourceWidth == 0) {
        source = texture;
        sourceWidth = line;
    } else {
        sourceWidth *= 2;
        source = texture + ((sourceWidth * sourceY + sourceX * 2) >> 2);
    }
    sourceWidth >>= 2;
    for (i = 0; i < height; ++i) {
        kmiCopyToFrameBuffer(destination, source, line);
        destination += stride;
        source += sourceWidth;
    }
    return 0;
}

// @verified - d
KMSTATUS kmLoadYUVTexture(KMSURFACEDESC *surface, KMDWORD *texture, KMINT32 width, KMINT32 height, KMDWORD format, KMBOOLEAN wait) {
    KMDWORD count, size, yuv420, single, columns, rows;
    volatile KMDWORD *result;
    int status;
    KMDWORD value;
    if ((KMDWORD)texture & 31) return 7;
    if ((surface->fSurfaceFlags & 45) || !(surface->PixelFormat & 0x18000000)) return 4;
    switch (format) {
    case 6:
        yuv420 = 0;
        break;
    case 3:
        yuv420 = 1;
        break;
    default:
        return 4;
    }
    if ((KMDWORD)(width - 1) > 63) return 4;
    if ((KMDWORD)(height - 1) > 63) return 4;
    count = width * height;
    if ((int)count > 1) {
        single = 1;
        columns = width - 1;
        rows = height - 1;
    } else {
        single = 0;
        columns = (surface->Width >> 4) - 1;
        rows = (surface->Height >> 4) - 1;
    }
    if (yuv420 == 0) {
        if (single == 0) size = (columns + 1) * 384 * (rows + 1);
        else size = count * 384;
    } else {
        if (single == 0) size = (columns + 1) * 512 * (rows + 1);
        else size = count * 512;
    }
    value = yuv420 << 24 | single << 16 | (rows & 63) << 8 | (columns & 63);
    kmiWriteRegister(0x14c, value);
    value = (KMDWORD)surface->pSurface & 0xfffff8;
    kmiWriteRegister(0x148, value);
    do {
        status = kmiDMAtoTARequest(0x10800000, texture, size, 24, &result);
        single = *result;
    } while (status == 256);
    if (status) return 8;
    if (wait == 1) kmiWaitForFinishDMA();
    return 0;
}

// @verified - d
KMSTATUS kmLoadVQCodebook(KMSURFACEDESC *surface, KMDWORD *texture) {
    KMSTATUS status = 0;
    KMDWORD size, index;
    if ((surface->SurfaceType & 0xffff) == 3) {
        index = kmiGetTextureSizeIndex(surface->Width, surface->Width);
        if (surface->fSurfaceFlags & 1) size = kmiCodebookSizeMipmap[index];
        else size = kmiCodebookSize[index];
        kmiCopyToFrameBuffer(surface->pSurface, texture, size);
    } else if (surface->fSurfaceFlags & 8) {
        kmiCopyToFrameBuffer(surface->pSurface, texture, 2048);
    } else {
        status = 4;
    }
    return status;
}

// @verified - d
KMSTATUS kmFreeTexture(KMSURFACEDESC *surface) {
    KMSTATUS status;
    if ((surface->SurfaceType & 0xffff) == 3) status = kmiVQFBfree(surface);
    else status = kmiFBfree(surface->pSurface);
    return status;
}

// @verified - d
KMSTATUS kmGetFreeTextureMem(KMDWORD *total, KMDWORD *largest) {
    KMDWORD free, vq, small, block;
    KMSTATUS status = kmiFBgetfreemem(&free, &vq, &small, &block);
    *total = free + vq + small;
    *largest = block;
    return status;
}

// @verified - d
KMSTATUS kmReLoadMipmap(KMSURFACEDESC *surface, KMDWORD *texture, KMINT32 level) {
    KMSTATUS status;
    if (surface->PixelFormat == 0x28000000 && (surface->fSurfaceFlags & 1)) status = kmiReLoadMipmap4BPP(surface, texture, level);
    else if (surface->PixelFormat == 0x30000000 && (surface->fSurfaceFlags & 1)) status = kmiReLoadMipmap8BPP(surface, texture, level);
    else if ((surface->SurfaceType & 0xffff) == 3 || (surface->fSurfaceFlags & 8)) status = kmiReLoadMipmapVQ(surface, texture, level);
    else if ((surface->fSurfaceFlags & 5) == 5) status = kmiReLoadMipmap16BPP(surface, texture, level);
    else status = 4;
    return status;
}

// @verified - d
KMSTATUS kmGetTexture(KMDWORD *texture, KMSURFACEDESC *surface) {
    if ((surface->SurfaceType & 3) == 1) kmiCopyFromPVRMemory(texture, surface->pSurface, surface->dwTextureSize);
    else if ((surface->SurfaceType & 0xffff) == 3) kmiGetVQTexture(texture, surface->pSurface, surface->Width, surface->fSurfaceFlags);
    else if ((surface->fSurfaceFlags & 45) == 5) kmiReadMipmapTexture(texture, surface->pSurface, surface->Width);
    else kmiCopyFromFrameBuffer(texture, surface->pSurface, surface->dwTextureSize);
    return 0;
}

// @verified - d
KMSTATUS kmGarbageCollectTexture(void) {
    kmiFBSortQueue();
    return kmiFBGarbageCollect();
}

#endif
