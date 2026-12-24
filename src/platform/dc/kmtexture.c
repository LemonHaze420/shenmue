#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define KM_TEXTURE_TYPE_MASK 0xff00
#define KM_CODEBOOK_SIZE 2048

enum {
    KM_TEXTURE_TWIDDLED = 0x100,
    KM_TEXTURE_TWIDDLED_MM = 0x200,
    KM_TEXTURE_VQ = 0x300,
    KM_TEXTURE_VQ_MM = 0x400,
    KM_TEXTURE_PALETTIZE4 = 0x500,
    KM_TEXTURE_PALETTIZE4_MM = 0x600,
    KM_TEXTURE_PALETTIZE8 = 0x700,
    KM_TEXTURE_PALETTIZE8_MM = 0x800,
    KM_TEXTURE_RECTANGLE = 0x900,
    KM_TEXTURE_STRIDE = 0xb00,
    KM_TEXTURE_TWIDDLED_RECTANGLE = 0xd00,
    KM_TEXTURE_BMP = 0xe00,
    KM_TEXTURE_BMP_MM = 0xf00,
    KM_TEXTURE_SMALLVQ = 0x1000,
    KM_TEXTURE_SMALLVQ_MM = 0x1100
};

typedef struct {
    KMDWORD deviceID;
    KMDWORD reserved[39];
    KMDWORD pixelDepth;
} KMHARDWARERESOURCE;

extern KMHARDWARERESOURCE *kmiHardwareResource;
extern const KMDWORD kmiCodebookSize[];
extern const KMDWORD kmiCodebookSizeMipmap[];
extern const KMDWORD kmiMipmapHeaderSize[];
extern const KMDWORD kmiVQSize[];
extern const KMDWORD kmiVQMipmapOffset[];
extern KMDWORD kmiGetTextureSizeIndex(KMDWORD width, KMDWORD height);
extern KMSTATUS kmiCopyToFrameBuffer(void *destination, const void *source, KMDWORD size);
extern KMSTATUS kmiCopyFromFrameBuffer(void *destination, const void *source, KMDWORD size);

KMDWORD kmiCalcTextureSize(KMSURFACEDESC *surface);
KMDWORD kmiCalcTwiddledTextureSize(KMSURFACEDESC *surface);
KMDWORD kmiCalcVQTextureSize(KMSURFACEDESC *surface);
KMDWORD kmiCalcPaletteTextureSize(KMSURFACEDESC *surface);
KMDWORD kmiCalcSmallVQTextureSize(KMSURFACEDESC *surface);

// @verified - d
KMSTATUS kmiSetTextureSurface(KMSURFACEDESC *surface, KMINT32 width, KMINT32 height, KMDWORD textureType) {
    KMSTATUS status = 0;
    KMDWORD type = textureType & KM_TEXTURE_TYPE_MASK;
    KMDWORD format = textureType & 0xff;

    if (type == KM_TEXTURE_SMALLVQ || type == KM_TEXTURE_SMALLVQ_MM)
        surface->SurfaceType = 3;
    else
        surface->SurfaceType = 2;
    if (type == KM_TEXTURE_PALETTIZE4 || type == KM_TEXTURE_PALETTIZE4_MM) {
        if (kmiHardwareResource->pixelDepth == 3)
            surface->BitDepth = 3;
        else
            surface->BitDepth = 1;
        surface->PixelFormat = 0x28000000;
    } else if (type == KM_TEXTURE_PALETTIZE8 || type == KM_TEXTURE_PALETTIZE8_MM) {
        if (kmiHardwareResource->pixelDepth == 3)
            surface->BitDepth = 3;
        else
            surface->BitDepth = 1;
        surface->PixelFormat = 0x30000000;
    } else {
        surface->BitDepth = 1;
        switch (format) {
        case 0: surface->PixelFormat = 0; break;
        case 1: surface->PixelFormat = 0x08000000; break;
        case 2: surface->PixelFormat = 0x10000000; break;
        case 3: surface->PixelFormat = 0x18000000; break;
        case 4: surface->PixelFormat = 0x20000000; break;
        default: status = 4; break;
        }
    }
    surface->Width = width;
    surface->Height = height;
    switch (width) {
    case 8:
    case 16:
    case 32:
    case 64:
    case 128:
    case 256:
    case 512:
    case 1024: break;
    default: status = 4; break;
    }
    switch (height) {
    case 8:
    case 16:
    case 32:
    case 64:
    case 128:
    case 256:
    case 512:
    case 1024: break;
    default: status = 4; break;
    }
    if (type != KM_TEXTURE_RECTANGLE && type != KM_TEXTURE_STRIDE && type != KM_TEXTURE_TWIDDLED_RECTANGLE && type != KM_TEXTURE_PALETTIZE4 &&
        type != KM_TEXTURE_PALETTIZE8 && width != height)
        status = 4;
    surface->fSurfaceFlags = 0;
    if (type == KM_TEXTURE_BMP_MM || type == KM_TEXTURE_TWIDDLED_MM || type == KM_TEXTURE_VQ_MM || type == KM_TEXTURE_SMALLVQ_MM ||
        type == KM_TEXTURE_PALETTIZE4_MM || type == KM_TEXTURE_PALETTIZE8_MM)
        surface->fSurfaceFlags |= 1;
    if (type == KM_TEXTURE_BMP || type == KM_TEXTURE_BMP_MM || type == KM_TEXTURE_TWIDDLED || type == KM_TEXTURE_TWIDDLED_MM ||
        type == KM_TEXTURE_TWIDDLED_RECTANGLE)
        surface->fSurfaceFlags |= 4;
    if (type == KM_TEXTURE_VQ || type == KM_TEXTURE_VQ_MM || type == KM_TEXTURE_SMALLVQ || type == KM_TEXTURE_SMALLVQ_MM)
        surface->fSurfaceFlags |= 12;
    if (type == KM_TEXTURE_STRIDE)
        surface->fSurfaceFlags |= 16;
    if (type == KM_TEXTURE_PALETTIZE4 || type == KM_TEXTURE_PALETTIZE4_MM || type == KM_TEXTURE_PALETTIZE8 || type == KM_TEXTURE_PALETTIZE8_MM)
        surface->fSurfaceFlags |= 36;
    kmiCalcTextureSize(surface);
    return status;
}

// @verified - d
KMDWORD kmiGetTextureSizeIndex(KMDWORD width, KMDWORD height) {
    KMINT32 size = (KMINT32)width < (KMINT32)height ? width : height;

    switch (size) {
    case 1: return 0;
    case 2: return 1;
    case 4: return 2;
    case 8: return 3;
    case 16: return 4;
    case 32: return 5;
    case 64: return 6;
    case 128: return 7;
    case 256: return 8;
    case 512: return 9;
    case 1024: return 10;
    default: return 3;
    }
}

// @verified - d
KMDWORD kmiCalcTextureSize(KMSURFACEDESC *surface) {
    KMDWORD size;

    if ((surface->SurfaceType & 0xffff) == 3)
        size = kmiCalcSmallVQTextureSize(surface);
    else if (surface->fSurfaceFlags & 8)
        size = kmiCalcVQTextureSize(surface);
    else if (surface->fSurfaceFlags & 32)
        size = kmiCalcPaletteTextureSize(surface);
    else
        size = kmiCalcTwiddledTextureSize(surface);
    surface->dwTextureSize = size;
    return size;
}

// @verified - d
KMDWORD kmiCalcTwiddledTextureSize(KMSURFACEDESC *surface) {
    KMDWORD width = surface->Width;
    KMDWORD height = surface->Height;
    KMDWORD size = width * height;
    KMDWORD level;

    if (surface->fSurfaceFlags & 1) {
        width >>= 1;
        height >>= 1;
        for (level = width < height ? width : height; level > 1; level >>= 1) {
            size += width * height;
            width >>= 1;
            height >>= 1;
        }
        if (width == height)
            size += 4;
        else
            size += width * height;
    }
    if (surface->BitDepth == 1)
        size *= 2;
    else
        size *= 4;
    return size;
}

// @verified - d
KMDWORD kmiCalcVQTextureSize(KMSURFACEDESC *surface) {
    KMDWORD width = surface->Width >> 1;
    KMDWORD height = surface->Height >> 1;
    KMDWORD size = width * height;
    KMDWORD level;

    if (surface->fSurfaceFlags & 1) {
        width = surface->Width >> 2;
        height = surface->Height >> 2;
        for (level = width < height ? width : height; level > 1; level >>= 1) {
            size += width * height;
            width >>= 1;
            height >>= 1;
        }
        if (width == height)
            size += 2;
        else
            size += width * height;
        size += 10;
    } else if (surface->Width == 8 && surface->Height == 8) {
        size += 16;
    }
    size += KM_CODEBOOK_SIZE;
    return size;
}

// @verified - d
KMDWORD kmiCalcPaletteTextureSize(KMSURFACEDESC *surface) {
    KMDWORD width = surface->Width;
    KMDWORD height = surface->Height;
    KMDWORD size = width * height;
    KMDWORD level;

    if (surface->fSurfaceFlags & 1) {
        width >>= 1;
        height >>= 1;
        for (level = width < height ? width : height; level > 1; level >>= 1) {
            size += width * height;
            width >>= 1;
            height >>= 1;
        }
        if (width == height)
            size += 1;
        else
            size += width * height;
        if (surface->PixelFormat == 0x28000000)
            size += 43;
        else
            size += 11;
    }
    if (surface->PixelFormat == 0x28000000 && size != 1)
        size >>= 1;
    return size;
}

// @verified - d
KMDWORD kmiCalcSmallVQTextureSize(KMSURFACEDESC *surface) {
    KMDWORD baseWidth = surface->Width;
    KMDWORD width = baseWidth >> 1;
    KMDWORD baseHeight = surface->Height;
    KMDWORD height = baseHeight >> 1;
    KMDWORD size = width * height;
    KMDWORD index = kmiGetTextureSizeIndex(baseWidth, baseHeight);
    KMDWORD level;

    if (surface->fSurfaceFlags & 1) {
        width = baseWidth >> 2;
        height = baseHeight >> 2;
        for (level = width < height ? width : height; level > 1; level >>= 1) {
            size += width * height;
            width >>= 1;
            height >>= 1;
        }
        if (width == height)
            size += 2;
        else
            size += width * height;
        size += 10;
        size += kmiCodebookSizeMipmap[index];
    } else {
        size += kmiCodebookSize[index];
    }
    return size;
}

// @verified - d
void kmiLoadMipmapTexture(KMBYTE *destination, const KMBYTE *source, KMDWORD width) {
    KMDWORD index;

    destination += 4;
    index = kmiGetTextureSizeIndex(width, width);
    kmiCopyToFrameBuffer(destination, source, kmiMipmapHeaderSize[index] + 4);
}

// @verified - d
void kmiReadMipmapTexture(KMBYTE *destination, const KMBYTE *source, KMDWORD width) {
    KMDWORD index;

    source += 4;
    index = kmiGetTextureSizeIndex(width, width);
    kmiCopyFromFrameBuffer(destination, source, kmiMipmapHeaderSize[index]);
}

// @verified - d
void kmiLoadVQTexture(void *destination, const void *source, KMDWORD width, KMDWORD flags) {
    const KMBYTE *input = source;
    KMBYTE *output = destination;
    KMDWORD index = kmiGetTextureSizeIndex(width, width);
    KMDWORD size;

    if (flags & 1) {
        size = kmiVQMipmapOffset[index] + KM_CODEBOOK_SIZE + 10;
    } else {
        size = kmiVQSize[index] + KM_CODEBOOK_SIZE;
        if (width == 8)
            size += 16;
    }
    kmiCopyToFrameBuffer(output, input, size);
}

// @verified - d
void kmiReadVQTexture(void *destination, const void *source, KMDWORD width, KMDWORD flags) {
    const KMBYTE *input = source;
    KMBYTE *output = destination;
    KMDWORD index = kmiGetTextureSizeIndex(width, width);
    KMDWORD size;

    if (flags & 1) {
        size = kmiVQMipmapOffset[index] + KM_CODEBOOK_SIZE + 10;
    } else {
        size = kmiVQSize[index] + KM_CODEBOOK_SIZE;
        if (width == 8)
            size += 16;
    }
    kmiCopyFromFrameBuffer(output, input, size);
}

// @verified - d
void kmiLoadSmallVQTexture(void *destination, const void *source, KMDWORD width, KMDWORD flags) {
    const KMBYTE *input = source;
    KMBYTE *output = destination;
    KMDWORD index = kmiGetTextureSizeIndex(width, width);
    KMDWORD codebookSize, indexSize;

    if (flags & 1) {
        codebookSize = kmiCodebookSizeMipmap[index];
        indexSize = kmiVQMipmapOffset[index] + 10;
    } else {
        codebookSize = kmiCodebookSize[index];
        indexSize = kmiVQSize[index];
    }
    kmiCopyToFrameBuffer(output, input, codebookSize);
    input += codebookSize;
    kmiCopyToFrameBuffer(output + KM_CODEBOOK_SIZE, input, indexSize);
}

#endif
