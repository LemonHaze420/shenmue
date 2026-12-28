#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

const KMDWORD kmiCodebookSize[7] = {0, 0, 0, 0x80, 0x80, 0x100, 0x400};
const KMDWORD kmiCodebookSizeMipmap[7] = {0, 0, 0, 0x80, 0x80, 0x200, 0x800};
const KMDWORD kmiMipmapOffset16BPP[11] = {6, 8, 0x10, 0x30, 0xb0, 0x2b0, 0xab0, 0x2ab0, 0xaab0, 0x2aab0, 0xaaab0};
const KMDWORD kmiMipmapSize16BPP[11] = {2, 8, 0x20, 0x80, 0x200, 0x800, 0x2000, 0x8000, 0x20000, 0x80000, 0x200000};
const KMDWORD kmiMipmapHeaderSize[11] = {0, 0, 0, 0xac, 0x2ac, 0xaac, 0x2aac, 0xaaac, 0x2aaac, 0xaaaac, 0x2aaaac};
const KMDWORD kmiMipmapParity[11] = {0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0};
const KMDWORD kmiVQSize[11] = {0, 1, 4, 0x10, 0x40, 0x100, 0x400, 0x1000, 0x4000, 0x10000, 0x40000};
const KMDWORD kmiVQMipmapOffset[11] = {1, 2, 6, 0x16, 0x56, 0x156, 0x556, 0x1556, 0x5556, 0x15556, 0x55556};
const KMDWORD kmiMipmapOffset8BPP[11] = {3, 4, 8, 0x18, 0x58, 0x158, 0x558, 0x1558, 0x5558, 0x15558, 0x55558};
const KMDWORD kmiMipmapSize8BPP[11] = {1, 4, 0x10, 0x40, 0x100, 0x400, 0x1000, 0x4000, 0x10000, 0x40000, 0x100000};
const KMDWORD kmiMipmapOffset4BPP[11] = {1, 2, 4, 0xc, 0x2c, 0xac, 0x2ac, 0xaac, 0x2aac, 0xaaac, 0x2aaac};
const KMDWORD kmiMipmapSize4BPP[11] = {1, 2, 8, 0x20, 0x80, 0x200, 0x800, 0x2000, 0x8000, 0x20000, 0x80000};
#define STORE_BLOCK(buffer, address, destination, size) \
    { \
        (address) = destination; \
        kmyPurgeCache(buffer); \
        kmyPurgeCache((buffer) + 32); \
        kmiCopyToFrameBuffer(address, buffer, size); \
    }

#define LOAD_OFFSET_BLOCK(buffer, base, offset, size) \
    { \
        KMBYTE *block = (KMBYTE *)(base); \
        kmiCopyFromFrameBuffer(buffer, block + (offset), size); \
    }

#define STORE_OFFSET_BLOCK(buffer, address, base, displacement, offset, size) \
    { \
        (address) = (KMBYTE *)(base); \
        (address) += (displacement); \
        (address) += (offset); \
        kmyPurgeCache(buffer); \
        kmyPurgeCache((buffer) + 32); \
        kmiCopyToFrameBuffer(address, buffer, size); \
    }

#define COPY_BYTES(destination, offset, source, count) \
    for (i = 0; i < (count); ++i) (destination)[(offset) + i] = *(source)++;

// @verified - d
void kmiGetVQTexture(KMBYTE *destination, KMDWORD source, KMDWORD width, KMDWORD mipmapped) {
    KMDWORD flags = mipmapped;
    KMDWORD address = source;
    KMBYTE *output = destination;
    KMDWORD level = kmiGetTextureSizeIndex(width, width);
    KMDWORD codebookSize, indexSize;
    if (flags & 1) {
        codebookSize = kmiCodebookSizeMipmap[level];
        indexSize = kmiVQMipmapOffset[level] + 10;
    } else {
        codebookSize = kmiCodebookSize[level];
        indexSize = kmiVQSize[level];
    }
    kmiCopyFromFrameBuffer(output, address, codebookSize);
    address += 0x800;
    kmiCopyFromFrameBuffer(output + codebookSize, address, indexSize);
}

#if !defined(SHENMUE_TARGET_S2_DC_US)
// @verified - d
void kmiGetVQTextureStub0(void) {}

// @verified - d
void kmiGetVQTextureStub1(void) {}
#endif

// @verified - d
KMSTATUS kmiReLoadMipmap4BPP(KMSURFACEDESC *surface, KMBYTE *texture, KMINT32 width) {
    KMBYTE buffer[16];
    KMBYTE *source;
    KMBYTE *address;
    KMDWORD offset, size;
    KMINT32 i;
    KMDWORD level = kmiGetTextureSizeIndex(width, width);
    if (width <= 4) {
        kmiCopyFromFrameBuffer(buffer, (KMBYTE *)surface->pSurface, 16);
        source = texture;
        if (width == 1) {
            buffer[1] = *source;
        } else if (width == 2) {
            COPY_BYTES(buffer, 2, source, 2)
        } else {
            COPY_BYTES(buffer, 4, source, 8)
        }
        STORE_BLOCK(buffer, address, (KMBYTE *)surface->pSurface, 16)
    } else {
        LOAD_OFFSET_BLOCK(buffer, (KMBYTE *)surface->pSurface - 12, kmiMipmapOffset4BPP[level], 16)
        source = texture;
        COPY_BYTES(buffer, 12, source, 4)
        STORE_OFFSET_BLOCK(buffer, address, surface->pSurface, -12, offset = kmiMipmapOffset4BPP[level], 16)
        size = kmiMipmapSize4BPP[level];
        if (size != 16) {
            address = (KMBYTE *)surface->pSurface;
            address += 4;
            kmiCopyToFrameBuffer(address + offset, texture + 4, size - 16);
        }
        LOAD_OFFSET_BLOCK(buffer, (KMBYTE *)surface->pSurface - 12, kmiMipmapOffset4BPP[level + 1], 16)
        source = texture + kmiMipmapSize4BPP[level] - 12;
        COPY_BYTES(buffer, 0, source, 12)
        STORE_OFFSET_BLOCK(buffer, address, surface->pSurface, -12, kmiMipmapOffset4BPP[level + 1], 16)
    }
    return 0;
}

// @verified - d
KMSTATUS kmiReLoadMipmap8BPP(KMSURFACEDESC *surface, KMBYTE *texture, KMINT32 width) {
    KMBYTE buffer[8];
    KMBYTE *source;
    KMBYTE *address;
    KMDWORD offset, size;
    KMINT32 i;
    KMDWORD level = kmiGetTextureSizeIndex(width, width);
    if (width <= 2) {
        kmiCopyFromFrameBuffer(buffer, (KMBYTE *)surface->pSurface, 8);
        if (width == 1) {
            buffer[3] = *texture;
        } else {
            source = texture;
            COPY_BYTES(buffer, 4, source, 4)
        }
        STORE_BLOCK(buffer, texture, (KMBYTE *)surface->pSurface, 8)
    } else {
        size = kmiMipmapSize8BPP[level];
        source = texture;
        kmiCopyToFrameBuffer((KMBYTE *)surface->pSurface + kmiMipmapOffset8BPP[level], source, size);
    }
    return 0;
}

// @verified - d
KMSTATUS kmiReLoadMipmap16BPP(KMSURFACEDESC *surface, KMBYTE *texture, KMINT32 width) {
    KMBYTE buffer[16];
    KMBYTE *source;
    KMBYTE *address;
    KMDWORD offset, size;
    KMINT32 i;
    KMDWORD level = kmiGetTextureSizeIndex(width, width);
    if (width <= 2) {
        kmiCopyFromFrameBuffer(buffer, (KMBYTE *)surface->pSurface, 16);
        if (width == 1) {
            source = texture;
            COPY_BYTES(buffer, 6, source, 2)
        } else {
            source = texture;
            COPY_BYTES(buffer, 8, source, 8)
        }
        STORE_BLOCK(buffer, texture, (KMBYTE *)surface->pSurface, 16)
    } else {
        size = kmiMipmapSize16BPP[level];
        source = texture;
        kmiCopyToFrameBuffer((KMBYTE *)surface->pSurface + kmiMipmapOffset16BPP[level], source, size);
    }
    return 0;
}

// @verified - d
KMSTATUS kmiReLoadMipmapVQ(KMSURFACEDESC *surface, KMBYTE *texture, KMINT32 width) {
    KMBYTE buffer[16];
    KMBYTE *source;
    KMBYTE *address;
    KMDWORD offset, size;
    KMINT32 i;
    KMDWORD level = kmiGetTextureSizeIndex(width, width);
    if (width != 1) {
        if (width <= 4) {
            kmiCopyFromFrameBuffer(buffer, (KMBYTE *)surface->pSurface + 0x800, 16);
            source = texture;
            if (width == 2) {
                buffer[1] = *source;
            } else {
                COPY_BYTES(buffer, 2, source, 4)
            }
            STORE_OFFSET_BLOCK(buffer, address, surface->pSurface, 0x800, 0, 16)
        } else {
            LOAD_OFFSET_BLOCK(buffer, (KMBYTE *)surface->pSurface + 0x7fa, kmiVQMipmapOffset[level - 1], 16)
            source = texture;
            COPY_BYTES(buffer, 6, source, 10)
            STORE_OFFSET_BLOCK(buffer, address, surface->pSurface, 0x7fa, offset = kmiVQMipmapOffset[level - 1], 16)
            size = kmiVQSize[level];
            if (size != 16) {
                address = (KMBYTE *)surface->pSurface;
                address += 0x80a;
                kmiCopyToFrameBuffer(address + offset, texture + 10, size - 16);
            }
            LOAD_OFFSET_BLOCK(buffer, (KMBYTE *)surface->pSurface + 0x7fa, kmiVQMipmapOffset[level], 16)
            source = texture + kmiVQSize[level] - 6;
            COPY_BYTES(buffer, 0, source, 6)
            STORE_OFFSET_BLOCK(buffer, address, surface->pSurface, 0x7fa, kmiVQMipmapOffset[level], 16)
        }
    }
    return 0;
}

#endif
