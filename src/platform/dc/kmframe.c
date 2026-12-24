#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

static KMDWORD kmiFrameBufferIndex = 0;

extern KMDWORD kmiGetSysConfigFlag(void);
extern KMSTATUS kmiAddSysConfigFlag(KMDWORD);
extern void kmiCopyToPVRMemory(void *, const void *, KMDWORD);

void kmiSetFrameBufferSize(KMDWORD format, KMDWORD strip, KMDWORD height);

// @verified - d
KMSTATUS kmCreateFrameBufferSurface(KMSURFACEDESC *surface, KMDWORD width, KMDWORD height, KMDWORD strip, KMDWORD clear) {
    KMDWORD line[640], i;
    KMDWORD depth[6];
    KMSTATUS status;
    depth[0] = 1;
    depth[1] = 1;
    depth[2] = 1;
    depth[3] = 1;
    depth[4] = 2;
    depth[5] = 3;
    kmiSystemConfig.request[kmiFrameBufferIndex].surface = surface;
    kmiSystemConfig.request[kmiFrameBufferIndex].width = width;
    kmiSystemConfig.request[kmiFrameBufferIndex].height = height;
    kmiSystemConfig.stripBuffer = strip;
    kmiSystemConfig.request[kmiFrameBufferIndex].clear = clear;
    kmiFrameBufferIndex = (kmiFrameBufferIndex + 1) & 1;
    kmiDeviceExtension.x38 = strip;
    if (kmiSystemConfig.config) kmiSetFrameBufferSize(255, strip, height);
    if (kmiGetSysConfigFlag() == 0x80000000) {
        status = kmiFBalloc(kmiSystemConfig.frameBufferSize, surface);
        if (status) return status;
        surface->SurfaceType = 1;
        surface->BitDepth = depth[kmiDeviceExtension.x28];
        surface->PixelFormat = kmiDeviceExtension.x28;
        surface->Width = kmiSystemConfig.width;
        surface->Height = kmiSystemConfig.height;
        if (strip == 1) surface->fSurfaceFlags = strip;
        else surface->fSurfaceFlags = 0;
        if (clear == 1) {
            KMDWORD j;
            for (j = 0; j < 640; ++j) line[j] = 0;
            for (i = 0; i < surface->dwTextureSize; i += 2560) kmiCopyToPVRMemory((char *)surface->pSurface + i, line, 2560);
        }
    } else {
        kmiAddSysConfigFlag(0x200);
    }
    return 0;
}

// @verified - d
void kmiSetFrameBufferSize(KMDWORD format, KMDWORD strip, KMDWORD height) {
    KMDWORD bits[6];
    KMDWORD width;
    bits[0] = 16;
    bits[1] = 16;
    bits[2] = 16;
    bits[3] = 16;
    bits[4] = 24;
    bits[5] = 32;
    if (kmiDeviceExtension.x20 == 1) width = 640;
    else width = kmiDeviceExtension.x24 & 16 ? 640 : 320;
    if (strip == 1) {
        height = (height + 31) & ~31;
        kmiDeviceExtension.x2cc = (kmiDeviceExtension.x2cc & 0xffa0ffff) | (strip << 22) | ((((height >> 2) & 0xf8) << 16) >> 3);
    } else if (kmiDeviceExtension.x20 == 1) {
        height = 480;
    } else if ((kmiDeviceExtension.x24 & 1) == 0 && (kmiDeviceExtension.x24 & 44) == 32) {
        height = 240;
    } else if (kmiDeviceExtension.x24 & 32) {
        if ((kmiDeviceExtension.x24 & 66) == 66) height = kmiDeviceExtension.x4dc[kmiDeviceExtension.x34];
        else height = 480;
    } else {
        if ((kmiDeviceExtension.x24 & 98) == 66) height = (int)kmiDeviceExtension.x4dc[kmiDeviceExtension.x34] / 2;
        else height = 240;
    }
    kmiSystemConfig.width = width;
    kmiSystemConfig.height = height;
    if (format != 255) kmiSystemConfig.stride = bits[format] >> 3;
    else kmiSystemConfig.stride = bits[kmiDeviceExtension.x28] >> 3;
    kmiSystemConfig.frameBufferSize = kmiSystemConfig.width * kmiSystemConfig.height * kmiSystemConfig.stride;
}

#endif
