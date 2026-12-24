#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

KMDWORD kmiSurfaceReserved = 0;
KMDWORD kmiCurrentFrameBuffer = 0;
KMDWORD kmiRenderDirectFlag = 0;
KMDWORD kmiDummyOpaque[32] = {
    0x80040012, 0x00800000, 0x20800000, 0, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
    0xe0000000, 0, 0, 0x2edbe6ff, 0x3f800000, 0x3f800000, 0, 0,
    0xe0000000, 0x45000000, 0, 0x2edbe6ff, 0x3f800000, 0, 0x3f800000, 0,
    0xf0000000, 0, 0x45000000, 0x2edbe6ff, 0x3f800000, 0, 0, 0x3f800000
};

extern KMDWORD kmiGetSysConfigFlag(void);
extern KMSTATUS kmiAddSysConfigFlag(KMDWORD);
extern void kmiSetSysConfigFlag(KMDWORD);
extern KMSTATUS kmiAllocSysConfig(KMDWORD);
extern int kmiDMAtoTARequest(KMDWORD, KMDWORD *, KMDWORD, KMDWORD, KMDWORD *);
extern void kmiFlipVertexBuffer(KMDWORD);
extern void kmQueryFinishFlushVertexBuffer(void);
extern int kmSetPixelClipping(int, int, int, int);
extern void kmiSetOpaqueDummy(void);
void kmiReqRestOfDMA(KMDWORD);

// @verified - d
void kmiSetOpaqueDummy(void) {
    KMDWORD address = (KMDWORD)*kmiCurrentVertexBuff;
    KMDWORD *source = kmiDummyOpaque;
    KMDWORD i;
    volatile KMDWORD *queueAddressControl = (volatile KMDWORD *)0xff000038;
    KMDWORD area = address >> 24;
    *queueAddressControl++ = area;
    *queueAddressControl = area;
    address = (address & 0x3ffffff) | 0xe0000000;
    for (i = 0; i <= 3; ++i) {
        kmyMemCopy((void *)address, source, 32);
        asm volatile("pref @%0" : : "r"(address));
        address += 32;
        source += 8;
    }
    *kmiCurrentVertexBuff += 32;
}

// @verified - d
KMSTATUS kmActivateFrameBuffer(KMSURFACEDESC *front, KMSURFACEDESC *back, KMDWORD strip, KMDWORD wait) {
    KMSTATUS status = 0;
    if (front == 0 || back == 0) {
        status = 14;
        return status;
    }
    kmiSystemConfig.front = front;
    kmiSystemConfig.back = back;
    kmiSystemConfig.waitVsync = wait;
    kmiSystemConfig.stripBuffer = strip;
    kmiDeviceExtension.x38 = strip;
    if (kmiGetSysConfigFlag() == 0x80000000) {
        if (front->fSurfaceFlags != back->fSurfaceFlags) {
            status = 15;
            return status;
        }
        if (front->dwTextureSize != back->dwTextureSize) {
            status = 16;
            return status;
        }
        kmiDeviceExtension.x338[0] = (KMDWORD)front->pSurface;
        kmiDeviceExtension.x340 = 0;
        kmiDeviceExtension.x338[1] = (KMDWORD)back->pSurface;
        kmiDeviceExtension.x344 = 0;
        kmiWriteRegister(80, kmiDeviceExtension.x2d4);
        kmiWriteRegister(84, kmiDeviceExtension.x2d4);
        kmiWriteRegister(96, kmiDeviceExtension.x338[0]);
        kmiWriteRegister(100, kmiDeviceExtension.x338[1]);
        kmiDeviceExtension.x2d4 = kmiDeviceExtension.x338[0];
        kmiDeviceExtension.x2d8 = kmiDeviceExtension.x338[1];
        if (strip == 1) {
            kmiDeviceExtension.x21c = 0;
            kmiDeviceExtension.x220 = 0;
            kmiWriteRegister(80, kmiDeviceExtension.x2d4);
            kmiWriteRegister(84, kmiDeviceExtension.x2d8);
        } else {
            kmiWriteRegister(80, kmiDeviceExtension.x2d4);
            kmiWriteRegister(84, kmiDeviceExtension.x2d4);
        }
        kmiDeviceExtension.x2ac = 1;
        kmiDeviceExtension.x1ec = wait;
    } else if (kmiAddSysConfigFlag(0x800) == 0xb00) {
        kmiSetSysConfigFlag(0x80000000);
        status = kmiAllocSysConfig(kmiSystemConfig.config);
    }
    return status;
}

// @verified - d
void kmiReqRestOfDMA(KMDWORD skip) {
    KMDWORD result;
    KMDWORD frame = kmiDeviceExtension.x360;
    KMDWORD *volatile *base = &kmiDeviceExtension.x384[0][frame];
    volatile KMDWORD *size = &kmiDeviceExtension.x3d4[0][frame];
    KMDWORD i;
    for (i = 0; i <= 4; ++i) {
        if (*size && skip != i) {
            if (kmiDeviceExtension.x438 == 1 && (i == 1 || i == 3)) {
                *kmiDeviceExtension.x43c = (*kmiDeviceExtension.x43c & 0xf0ffffff) | (i << 24);
                while (kmiDMAtoTARequest(0x10000000, kmiDeviceExtension.x43c, kmiDeviceExtension.x440, 16, &result) == 0x100) {}
            }
            while (kmiDMAtoTARequest(0x10000000, *base, *size + 32, 16, &result) == 0x100) {}
        }
        size += 4;
        base += 4;
    }
}

// @verified - d
void kmiFlipBufferIndex(void) {
    kmiCurrentFrameBuffer = (kmiCurrentFrameBuffer + 1) & 1;
}

// @verified - d
void kmiStartRenderTextureEntry(KMTEXTURERENDERPARAM *parameters) {
    KMDWORD bank, timeout;
    kmiDeviceExtension.x20c = 1;
    bank = kmiDeviceExtension.x368 & 1;
    if (kmiDeviceExtension.x8 & 16) {
        kmiWriteRegister(8, 2);
        kmiWriteRegister(8, 0);
    }
    kmiWriteRegister(44, kmiDeviceExtension.region[bank].x0);
    kmiWriteRegister(32, kmiDeviceExtension.region[bank].x14);
    kmiWriteRegister(96, parameters->address);
    kmiWriteRegister(72, parameters->writeControl);
    kmiWriteRegister(76, parameters->lineStride);
    kmiWriteRegister(104, parameters->clipX);
    kmiWriteRegister(108, parameters->clipY);
    kmiDeviceExtension.x374 = 0;
    timeout = 0;
    while (kmiDeviceExtension.x210) {
        kmiDeviceExtension.callback[7].function(kmiDeviceExtension.callback[7].arguments);
        if (kmiDeviceExtension.x374 > kmiDeviceExtension.x22c) {
            timeout = 1;
            break;
        }
    }
    if (timeout) {
        kmiWriteRegister(72, kmiDeviceExtension.x2d0);
        kmiWriteRegister(76, kmiDeviceExtension.x2c8);
        kmiWriteRegister(104, kmiDeviceExtension.x2b8);
        kmiWriteRegister(108, kmiDeviceExtension.x2bc);
        kmiDeviceExtension.x210 = 0;
        kmiDeviceExtension.x37c = 0;
        kmiFlipVertexBuffer(kmiCurrentFrameBuffer);
    } else {
        kmiWriteRegister(140, kmiDeviceExtension.x1b8);
        kmiWriteRegister(136, kmiDeviceExtension.x1b4 & ~15);
        kmiWriteRegister(20, 0xffffffff);
    }
}

// @verified - d
KMSTATUS kmiSetTextureRenderFormat(KMSURFACEDESC *surface) {
    KMDWORD format;
    if ((surface->fSurfaceFlags & 4) || surface->BitDepth != 1) return 4;
    switch (surface->PixelFormat & 0x38000000) {
    case 0:
        format = 3;
        break;
    case 0x08000000:
        format = 1;
        break;
    case 0x10000000:
        format = 2;
        break;
    }
    kmiTextureRenderParam.writeControl = (kmiDeviceExtension.x2d0 & ~7) | format;
    return 0;
}

#define QACR ((volatile KMDWORD *)0xff000038)
#define STORE_QUEUE_BASE 0xe0000000
#define TA_FIFO_AREA 0x10000000

static __inline__ void prefetch(KMDWORD address) {
    __asm__ volatile("pref @%0" : : "r"(address));
}

#define SELECT_STORE_QUEUE_AREA(area) \
    QACR[0] = (area) >> 24; \
    QACR[1] = (area) >> 24;

typedef struct {
    KMDWORD x0;
    KMDWORD x4;
    KMDWORD x8[9];
    KMDWORD x2c[5];
    KMDWORD x40[2];
    KMDWORD x48;
    KMDWORD x4c;
} KMPERFORMANCE;

static KMDWORD kmiEndOfList = 0;
static KMDWORD kmiObjectListSet = 0x40000000;
static KMDWORD kmiTextureEndOfList = 0;

// @verified - d
KMSTATUS kmFlipFrameBuffer(void) {
    KMDWORD bank, address;
    KMDWORD result;
    KMDWORD *volatile *base;
    volatile KMDWORD *size;
    if (kmiRenderDirectFlag == 0) {
        if (kmiDeviceExtension.x348 == 0) {
            kmiDeviceExtension.x350[kmiDeviceExtension.x360] = 1;
            kmiDeviceExtension.x378 = 1;
        } else {
            volatile KMPERFORMANCE *performance = (volatile KMPERFORMANCE *)&kmiDeviceExtension.x508;
            performance->x48 = *(volatile KMDWORD *)0xffd8000c;
            bank = kmiDeviceExtension.x360;
            kmiDeviceExtension.x368 = bank;
            kmiDeviceExtension.x210 = 1;
            kmiDeviceExtension.x370 = 0;
            kmiDeviceExtension.x36c = kmiDeviceExtension.x46c;
            kmiDeviceExtension.x378 = 1;
            performance->x4 = 0;
            kmiDeviceExtension.x350[bank] = 2;
            if (kmiDeviceExtension.x424 & 32) {
                SELECT_STORE_QUEUE_AREA(TA_FIFO_AREA);
                address = STORE_QUEUE_BASE;
                kmiMemCopy4((void *)address, &kmiEndOfList, 4);
                prefetch(address);
                kmiReqRestOfDMA(kmiDeviceExtension.x428);
            } else {
                base = &kmiDeviceExtension.x384[0][kmiDeviceExtension.x360];
                size = &kmiDeviceExtension.x3d4[0][kmiDeviceExtension.x360];
                size += kmiDeviceExtension.x428 * 4;
                base += kmiDeviceExtension.x428 * 4;
                while (kmiDMAtoTARequest(TA_FIFO_AREA, *base, *size + 32, 16, &result) == 0x100) {}
                kmiReqRestOfDMA(kmiDeviceExtension.x428);
            }
        }
    }
    kmiDeviceExtension.x374 = 0;
    bank = 0;
    while (kmiDeviceExtension.x378) {
        kmiDeviceExtension.callback[7].function(kmiDeviceExtension.callback[7].arguments);
        if (kmiDeviceExtension.x374 > kmiDeviceExtension.x22c + kmiDeviceExtension.x228 + 1) {
            bank = 1;
            break;
        }
    }
    if (bank) {
        kmiDeviceExtension.x20c = 0;
        kmiDeviceExtension.x374 = 0;
        bank = 0;
        while (kmiDeviceExtension.x378) {
            kmiDeviceExtension.callback[7].function(kmiDeviceExtension.callback[7].arguments);
            if (kmiDeviceExtension.x374 > 20) {
                bank = 1;
                break;
            }
        }
        if (bank) kmiFatalErrorEntry(4);
    }
    kmiDeviceExtension.x360++;
    kmiDeviceExtension.x360 &= 3;
    kmiDeviceExtension.x350[kmiDeviceExtension.x360] = 0;
    if (kmiDeviceExtension.x348 == 1 || kmiRenderDirectFlag == 1) {
        bank = kmiDeviceExtension.x360 & 1;
        RESET_TA(bank);
        kmiDeviceExtension.x370 = 0;
        kmiDeviceExtension.x36c = kmiDeviceExtension.x46c;
        if (kmiRenderDirectFlag) {
            kmiDeviceExtension.x368 = kmiDeviceExtension.x360;
            kmiDeviceExtension.x350[kmiDeviceExtension.x360] = 2;
            kmiDeviceExtension.x210 = 1;
            kmiDeviceExtension.x380 = 1;
        }
    }
    return 0;
}

#define PEAK_USAGE (((volatile KMPERFORMANCE *)&kmiDeviceExtension.x508)->x2c)

#define UPDATE_BUFFER_USAGE(list) \
    if (*size[list] > PEAK_USAGE[list]) PEAK_USAGE[list] = *size[list];

#define SET_DUMMY_LIST(list) \
    { \
        parameter[0] = (parameter[0] & 0xf0ffffff) | ((list) << 24); \
        kmiMemCopy4(*base[list], parameter, 32); \
        kmiMemCopy4(*base[list] + 8, &kmiEndOfList, 4); \
        *size[list] = 32; \
    }

// @verified - d
KMSTATUS kmRender(KMDWORD mode) {
    KMDWORD *volatile *base[5];
    KMDWORD *size[5];
    KMDWORD parameter[8];
    KMDWORD address, frame;
    KMINT32 i;
    parameter[0] = 0x80000000;
    parameter[1] = 0;
    parameter[2] = 0x800400;
    parameter[3] = 0;
    parameter[4] = -1;
    parameter[5] = -1;
    parameter[6] = -1;
    parameter[7] = -1;
    if ((kmiDeviceExtension.x8 & 64) && kmiDeviceExtension.x4b4 && kmiDeviceExtension.x4bc && kmiDeviceExtension.x1c8) kmiSetOpaqueDummy();
    frame = kmiDeviceExtension.x360;
    base[0] = &kmiDeviceExtension.x384[0][frame];
    base[1] = &kmiDeviceExtension.x384[1][frame];
    base[2] = &kmiDeviceExtension.x384[2][frame];
    base[3] = &kmiDeviceExtension.x384[3][frame];
    base[4] = &kmiDeviceExtension.x384[4][frame];
    size[0] = (KMDWORD *)&kmiDeviceExtension.x3d4[0][frame];
    size[1] = (KMDWORD *)&kmiDeviceExtension.x3d4[1][frame];
    size[2] = (KMDWORD *)&kmiDeviceExtension.x3d4[2][frame];
    size[3] = (KMDWORD *)&kmiDeviceExtension.x3d4[3][frame];
    size[4] = (KMDWORD *)&kmiDeviceExtension.x3d4[4][frame];
    *base[0] = kmiVertexBuff[0];
    *base[1] = kmiVertexBuff[1];
    *base[2] = kmiVertexBuff[2];
    *base[3] = kmiVertexBuff[3];
    *base[4] = kmiVertexBuff[4];
    if (kmiDeviceExtension.x348 == 0) {
        for (i = 0; i <= 4; ++i) {
            if ((1 << i) & kmiDeviceExtension.x46c) {
                *size[i] = (kmiCurrentVertexBuff[i] - *base[i]) << 2;
                kmiMemCopy4(kmiCurrentVertexBuff[i], &kmiEndOfList, 4);
                kmiCurrentVertexBuff[i] += 8;
            }
        }
        for (i = 0; i <= 4; ++i) {
            if (!(kmiDeviceExtension.x46c & (1 << i))) *size[i] = 0;
        }
        for (i = 0; i <= 4; ++i) {
            if ((1 << i) & kmiDeviceExtension.x46c) {
                UPDATE_BUFFER_USAGE(i);
                if (*size[i] > kmiDeviceExtension.x4c8[i]) {
                    for (i = 0; i <= 4; ++i) {
                        if ((1 << i) & kmiDeviceExtension.x46c) SET_DUMMY_LIST(i);
                    }
                    kmiFatalErrorEntry(2);
                    break;
                }
            }
        }
    } else if (kmiDeviceExtension.x424 & 32) {
        for (i = 0; i <= 4; ++i) {
            if (i != kmiDeviceExtension.x428) {
                if (kmiDeviceExtension.x46c & (1 << i)) {
                    *size[i] = (kmiCurrentVertexBuff[i] - *base[i]) << 2;
                    kmiMemCopy4(kmiCurrentVertexBuff[i], &kmiEndOfList, 4);
                    kmiCurrentVertexBuff[i] += 8;
                    UPDATE_BUFFER_USAGE(i);
                    if (*size[i] > kmiDeviceExtension.x4c8[i]) {
                        for (i = 0; i <= 4; ++i) {
                            if (i != kmiDeviceExtension.x428 && ((1 << i) & kmiDeviceExtension.x46c)) {
                                SET_DUMMY_LIST(i);
                            } else {
                                *size[i] = 0;
                            }
                        }
                        kmiFatalErrorEntry(2);
                        break;
                    }
                } else {
                    *size[i] = 0;
                }
            }
        }
        if (kmiCurrentVertexBuff[kmiDeviceExtension.x428] == *base[kmiDeviceExtension.x428]) {
            SELECT_STORE_QUEUE_AREA(TA_FIFO_AREA);
            parameter[0] = (parameter[0] & 0xf0ffffff) | ((kmiDeviceExtension.x428 & 7) << 24);
            address = (KMDWORD)kmiCurrentVertexBuff[kmiDeviceExtension.x428];
            address = (address & 0x3ffffff) | STORE_QUEUE_BASE;
            kmiMemCopy4((void *)address, parameter, 32);
            prefetch(address);
        }
    } else {
        kmQueryFinishFlushVertexBuffer();
        for (i = 0; i <= 4; ++i) {
            *size[i] = (kmiCurrentVertexBuff[i] - *base[i]) << 2;
            kmiMemCopy4(kmiCurrentVertexBuff[i], &kmiEndOfList, 4);
            kmiCurrentVertexBuff[i] += 8;
            if (!((1 << i) & kmiDeviceExtension.x46c)) *size[i] = 0;
            if ((1 << i) & kmiDeviceExtension.x46c) {
                UPDATE_BUFFER_USAGE(i);
                if (*size[i] > kmiDeviceExtension.x4c8[i]) {
                    for (i = 0; i <= 4; ++i) {
                        if ((1 << i) & kmiDeviceExtension.x46c) {
                            SET_DUMMY_LIST(i);
                        } else {
                            *size[i] = 0;
                        }
                    }
                    kmiFatalErrorEntry(2);
                    break;
                }
            }
        }
    }
    kmiRenderDirectFlag = 0;
    kmiFlipBufferIndex();
    kmiFlipVertexBuffer(kmiCurrentFrameBuffer);
    return 0;
}

// @verified - d
void kmRenderDirect(void) {
    kmiDeviceExtension.x378 = 1;
    kmiDeviceExtension.x380 = 0;
    kmiRenderDirectFlag = 1;
}

#define WAIT_FLAG(flag, limit) \
    kmiDeviceExtension.x374 = 0; \
    timeout = 0; \
    while (kmiDeviceExtension.flag) { \
        kmiDeviceExtension.callback[7].function(kmiDeviceExtension.callback[7].arguments); \
        if (kmiDeviceExtension.x374 > kmiDeviceExtension.limit) { \
            timeout = 1; \
            break; \
        } \
    }

// @verified - d
KMSTATUS kmRenderTexture(KMSURFACEDESC *surface) {
    KMDWORD endOfList[8];
    KMDWORD parameter[8];
    KMDWORD render, bank, frame, timeout, clipX, clipY, address, i, background;
    KMDWORD *volatile *base;
    volatile KMDWORD *size;
    KMSTATUS status;
    parameter[0] = 0x80000000;
    parameter[1] = 0;
    parameter[2] = 0x800400;
    parameter[3] = 0;
    parameter[4] = -1;
    parameter[5] = -1;
    parameter[6] = -1;
    parameter[7] = -1;
    if (kmiDeviceExtension.x348 == 1) {
        SELECT_STORE_QUEUE_AREA(TA_FIFO_AREA);
        parameter[0] = (parameter[0] & 0xf0ffffff) | ((kmiDeviceExtension.x428 & 7) << 24);
        address = (KMDWORD)kmiCurrentVertexBuff[kmiDeviceExtension.x428];
        address = (address & 0x3ffffff) | STORE_QUEUE_BASE;
        kmiMemCopy4((void *)address, parameter, 32);
        prefetch(address);
    }
    status = kmiSetTextureRenderFormat(surface);
    if (status) {
        kmiFlipVertexBuffer(kmiCurrentFrameBuffer);
        return status;
    }
    if (surface->fSurfaceFlags & 16) kmiTextureRenderParam.lineStride = (kmiReadRegister(228) * 8) & 255;
    else kmiTextureRenderParam.lineStride = surface->Width >> 2;
    kmiTextureRenderParam.address = (KMDWORD)surface->pSurface | 0x1000000;
    frame = kmiDeviceExtension.x360;
    bank = frame & 1;
    base = &kmiDeviceExtension.x384[0][frame];
    size = &kmiDeviceExtension.x3d4[0][frame];
    if (kmiDeviceExtension.x348 == 0) {
        WAIT_FLAG(x210, x22c);
        if (timeout) {
            kmiDeviceExtension.x37c = 0;
            kmiDeviceExtension.x210 = 0;
            kmiFlipVertexBuffer(kmiCurrentFrameBuffer);
            return -1;
        }
    }
    kmiDeviceExtension.x384[0][frame] = kmiVertexBuff[0];
    kmiDeviceExtension.x384[1][frame] = kmiVertexBuff[1];
    kmiDeviceExtension.x384[2][frame] = kmiVertexBuff[2];
    kmiDeviceExtension.x384[3][frame] = kmiVertexBuff[3];
    kmiDeviceExtension.x384[4][frame] = kmiVertexBuff[4];
    for (i = 0; i <= 4; ++i) {
        *size = (kmiCurrentVertexBuff[i] - *base) << 2;
        if (kmiDeviceExtension.x348 == 0 || i != kmiDeviceExtension.x428) {
            if (kmiDeviceExtension.x46c & (1 << i)) {
                kmiMemCopy4(kmiCurrentVertexBuff[i], &kmiTextureEndOfList, 4);
                kmiCurrentVertexBuff[i] += 8;
                if (*size > kmiDeviceExtension.x4c8[i]) kmiFatalErrorEntry(2);
            }
        }
        size += 4;
        base += 4;
    }
    background = kmiDeviceExtension.x1b8;
    WAIT_FLAG(x20c, x228);
    if (timeout) {
        kmiDeviceExtension.x210 = 0;
        kmiFlipVertexBuffer(kmiCurrentFrameBuffer);
        return -1;
    }
    kmiDeviceExtension.x37c = 1;
    kmiDeviceExtension.x210 = 1;
    if (kmiDeviceExtension.x348 == 0) RESET_TA(bank);
    WAIT_FLAG(x20c, x228);
    if (timeout) {
        kmiDeviceExtension.x37c = 0;
        kmiFlipVertexBuffer(kmiCurrentFrameBuffer);
        return -2;
    }
    kmiDeviceExtension.x368 = frame;
    kmiDeviceExtension.x36c = kmiDeviceExtension.x46c;
    kmiDeviceExtension.x370 = 0;
    if (kmiDeviceExtension.x348 == 0) {
        kmiReqRestOfDMA(255);
    } else {
        SELECT_STORE_QUEUE_AREA(TA_FIFO_AREA);
        address = (KMDWORD)kmiCurrentVertexBuff[kmiDeviceExtension.x428];
        address = (address & 0x3ffffff) | STORE_QUEUE_BASE;
        kmiMemCopy4((void *)address, &kmiTextureEndOfList, 4);
        prefetch(address);
        kmiReqRestOfDMA(kmiDeviceExtension.x428);
    }
    clipX = kmiDeviceExtension.x2b8;
    clipY = kmiDeviceExtension.x2bc;
    kmSetPixelClipping(0, 0, surface->Width > kmiDeviceExtension.x4c ? kmiDeviceExtension.x4c : surface->Width - 1,
                       surface->Height > kmiDeviceExtension.x50 ? kmiDeviceExtension.x50 : surface->Height - 1);
    kmiTextureRenderParam.clipX = kmiDeviceExtension.x2b8;
    kmiTextureRenderParam.clipY = kmiDeviceExtension.x2bc;
    kmiDeviceExtension.x2b8 = clipX;
    kmiDeviceExtension.x2bc = clipY;
    kmiStartRenderTextureEntry(&kmiTextureRenderParam);
    kmiDeviceExtension.x1b8 = background;
    kmiFlipVertexBuffer(kmiCurrentFrameBuffer);
    if (kmiDeviceExtension.x348 == 1) {
        WAIT_FLAG(x20c, x228);
        if (timeout) {
            kmiDeviceExtension.x37c = 0;
            return -3;
        }
        RESET_TA(bank);
    }
    kmiRenderDirectFlag = 0;
    kmiDeviceExtension.x288 = render;
    return 0;
}

// @verified - d
KMSTATUS kmRenderTextureDirect(KMSURFACEDESC *surface) {
    KMDWORD bank, timeout, clipX, clipY;
    KMSTATUS status = kmiSetTextureRenderFormat(surface);
    if (status) {
        kmiFlipVertexBuffer(kmiCurrentFrameBuffer);
        return status;
    }
    kmiTextureRenderParam.lineStride = surface->Width >> 2;
    kmiTextureRenderParam.address = (KMDWORD)surface->pSurface | 0x1000000;
    bank = kmiDeviceExtension.x360;
    WAIT_FLAG(x210, x22c);
    if (timeout) return;
    WAIT_FLAG(x20c, x228);
    if (timeout) {
        kmiDeviceExtension.x20c = 0;
        return;
    }
    kmiDeviceExtension.x37c = 1;
    clipX = kmiDeviceExtension.x2b8;
    clipY = kmiDeviceExtension.x2bc;
    kmSetPixelClipping(0, 0, surface->Width > kmiDeviceExtension.x4c ? kmiDeviceExtension.x4c : surface->Width,
                       surface->Height > kmiDeviceExtension.x50 ? kmiDeviceExtension.x50 : surface->Height);
    kmiTextureRenderParam.clipX = kmiDeviceExtension.x2b8;
    kmiTextureRenderParam.clipY = kmiDeviceExtension.x2bc;
    kmiDeviceExtension.x2b8 = clipX;
    kmiDeviceExtension.x2bc = clipY;
    kmiStartRenderTextureEntry(&kmiTextureRenderParam);
    WAIT_FLAG(x20c, x228);
    if (timeout) {
        kmiDeviceExtension.x37c = 0;
        return;
    }
    bank &= 1;
    RESET_TA(bank);
    kmiDeviceExtension.x370 = 0;
    kmiDeviceExtension.x36c = kmiDeviceExtension.x46c;
    kmiDeviceExtension.x368 = kmiDeviceExtension.x360;
    kmiDeviceExtension.x210 = 1;
    kmiDeviceExtension.x380 = 1;
    kmiDeviceExtension.x350[kmiDeviceExtension.x360] = 2;
    return 0;
}

// @verified - d
KMSTATUS kmSetFramebufferTexture(KMSURFACEDESC *surface) {
    KMDWORD width, height;
    if (kmiDeviceExtension.x20 == 1) {
        width = 640;
        height = 480;
    } else {
        width = kmiDeviceExtension.x24 & 16 ? 640 : 320;
        height = kmiDeviceExtension.x24 & 32 ? 480 : 240;
    }
    switch (kmiDeviceExtension.x28) {
    case 0:
        surface->BitDepth = 1;
        surface->PixelFormat = 0x08000000;
        break;
    case 1:
    case 3:
        surface->BitDepth = 1;
        surface->PixelFormat = 0;
        break;
    case 2:
    case 4:
    case 5:
    default:
        return 4;
    }
    surface->SurfaceType = 2;
    surface->Width = 1024;
    surface->Height = 1024;
    surface->dwTextureSize = width * height * 2;
    surface->fSurfaceFlags = 16;
    surface->pSurface = (KMDWORD *)(kmiDeviceExtension.x338[kmiCurrentFrameBuffer] * 8);
    return 0;
}

#endif
