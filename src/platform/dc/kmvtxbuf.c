#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

extern int kmiDMAtoTARequest(KMDWORD, KMDWORD *, KMDWORD, KMDWORD, KMDWORD *);
extern int kmiQueryFinishDMA(KMDWORD);
extern void kmiSetTAEnvironment(KMDWORD, KMDWORD, KMDWORD, KMDWORD, KMDWORD, KMDWORD);
extern void kmiSetFrameBufferSize(KMDWORD, KMDWORD, KMDWORD);
extern void kmiFBinit(void);
extern KMDWORD kmiGetProfileInt(const char *section, const char *key, KMDWORD value);
extern KMDWORD kmiGlobalWork[16];
extern KMSTATUS kmCreateFrameBufferSurface(KMSURFACEDESC *surface, KMDWORD width, KMDWORD height, KMDWORD strip, KMDWORD clear);
extern KMSTATUS kmActivateFrameBuffer(KMSURFACEDESC *front, KMSURFACEDESC *back, KMDWORD strip, KMDWORD wait);

typedef struct {
    KMDWORD dwSize;
    KMDWORD flags;
    KMSURFACEDESC **ppSurfaceDescArray;
    KMDWORD nNumOfFrameBuffer;
    KMDWORD nWidth;
    KMDWORD nHeight;
    KMDWORD nBpp;
    KMDWORD nTextureMemorySize;
    KMVERTEXBUFFDESC *pBufferDesc;
    KMDWORD pVertexBuffer;
    KMDWORD nVertexBufferSize;
    KMFLOAT fBufferSize[5];
    KMDWORD x40[7];
    KMDWORD nDirectList;
} KMSYSTEMCONFIGSTRUCT;

#define SET_TA_ENVIRONMENT(pack) \
    { \
        kmiSetTAEnvironment(kmiDeviceExtension.x70 >> 7, kmiDeviceExtension.x74 >> 7, kmiDeviceExtension.x78 >> 7, kmiDeviceExtension.x7c >> 7, \
                     ~kmiSystemConfig.stripBuffer & (pack), 0); \
    }

static KMDWORD kmiSysConfigFlag = 0;
static KMDWORD kmiTABufferMode = 0;
static KMVERTEXBUFFERPOINTER *kmiBufferPointer[2];
static KMVERTEXBUFFERPOINTER kmiBasePointer[2];
static KMDWORD *kmiCurrentPointer[5];
static KMDWORD *kmiStartPointer[5];
static KMDWORD kmiTABufferAddress[2];
static KMDWORD kmiStartOffset[5];

KMSTATUS kmiAllocSysConfig(KMDWORD);
KMDWORD kmiChkActiveListType(KMDWORD, KMDWORD, KMDWORD, KMDWORD, KMDWORD);
KMDWORD kmiGetPackOBPParam(KMDWORD, KMDWORD, KMDWORD, KMDWORD, KMDWORD, KMDWORD);
void kmiCopyDummyGlobalData(KMDWORD);
void kmiGetNativeRegOBPSize(KMDWORD);
KMSTATUS kmiGetVertexBasePointer(KMDWORD, KMDWORD, KMDWORD, KMDWORD, KMDWORD, KMDWORD, KMDWORD);
KMDWORD kmiAddSysConfigFlag(KMDWORD);
KMDWORD kmiSetSysConfigFlag(KMDWORD);
KMDWORD kmiGetSysConfigFlag(void);

// @verified - d
KMDWORD **kmiGetDstVertexBuffer(void) {
    return &kmiCurrentVertexBuff[kmiCurrentListType];
}

// @verified - d
KMSTATUS kmCreateVertexBuffer(KMVERTEXBUFFDESC *desc, KMDWORD opaque, KMDWORD opaqueModifier, KMDWORD translucent, KMDWORD translucentModifier) {
    KMDWORD size[4];
    KMDWORD opbSize[4];
    KMSTATUS status = 0;
    KMDWORD count = 2;
    KMDWORD mask, pack, total, i, extra, header;
    opbSize[0] = 0;
    opbSize[1] = 8;
    opbSize[2] = 16;
    opbSize[3] = 32;
    kmiSystemConfig.config = 1;
    if (kmiDeviceExtension.x8 & 64) opaque += 32;
    kmiSystemConfig.vertexBuffer = desc;
    kmiSystemConfig.listSize[0] = opaque;
    kmiSystemConfig.listSize[1] = opaqueModifier;
    kmiSystemConfig.listSize[2] = translucent;
    kmiSystemConfig.listSize[3] = translucentModifier;
    if (kmiGetSysConfigFlag() == 0x80000000) {
        mask = kmiChkActiveListType(opaque, opaqueModifier, translucent, translucentModifier, 0);
        desc->listMask = kmiDeviceExtension.x46c;
        kmiTABufferMode = 0;
        for (i = 0; i < 4; ++i) kmiStartOffset[i] = 0;
        pack = kmiGetPackOBPParam(opaque, opaqueModifier, translucent, translucentModifier, 0, 0);
        kmiGetNativeRegOBPSize(pack);
        total = opaque + opaqueModifier + translucent + translucentModifier;
        header = mask * 8 + 160;
        extra = total + header;
        size[0] = opaque;
        size[1] = opaqueModifier;
        size[2] = translucent;
        size[3] = translucentModifier;
        if (size[0]) size[0] -= 16;
        for (i = 1; i < 4; ++i) {
            if (size[i]) size[i] -= 16;
        }
        kmiSystemConfig.listSize[0] = size[0];
        kmiSystemConfig.listSize[1] = size[1];
        kmiSystemConfig.listSize[2] = size[2];
        kmiSystemConfig.listSize[3] = size[3];
        opaque = size[0];
        opaqueModifier = size[1];
        translucent = size[2];
        translucentModifier = size[3];
        if (kmiDeviceExtension.x348 == 1) count = 1;
        status = kmiGetVertexBasePointer(opaque, opaqueModifier, translucent, translucentModifier, 0, extra, count);
        if (status) return status;
        kmiSetFrameBufferSize(255, kmiSystemConfig.stripBuffer, kmiSystemConfig.request[0].height);
        if (total <= 0xffff) total = 0x10000;
        kmiSystemConfig.bufferSize = total * 4 + kmiSystemConfig.regionSize;
        if (kmiSystemConfig.bufferSize > 0x200000 - kmiSystemConfig.frameBufferSize) kmiSystemConfig.bufferSize = 0x200000 - kmiSystemConfig.frameBufferSize;
        status = kmiTAallocEx(kmiSystemConfig.bufferSize, &kmiTABufferAddress[0], &kmiTABufferAddress[1]);
        if (status) return status;
        do {
            kmiDeviceExtension.x45c = kmiSystemConfig.bufferSize;
        } while (0);
        SET_TA_ENVIRONMENT(pack);
        kmiCurrentPointer[0] = kmiBasePointer[0].pListBase[0];
        kmiCurrentPointer[1] = kmiBasePointer[0].pListBase[1];
        kmiCurrentPointer[2] = kmiBasePointer[0].pListBase[2];
        kmiCurrentPointer[3] = kmiBasePointer[0].pListBase[3];
        for (i = 0; i < 4; ++i) kmiStartPointer[i] = kmiCurrentPointer[i];
        kmiCurrentListState.ListType = 0;
        kmiCurrentListState.GlobalParamSize = 0;
        kmiCurrentListState.VertexType = 0;
        kmiCurrentListState.VertexBank = 0;
        kmiVertexBuff = kmiBasePointer[0].pListBase;
        kmiCurrentVertexBuff = kmiCurrentPointer;
        for (i = 0; i < count; ++i) kmiBufferPointer[i] = &kmiBasePointer[i];
        kmiCopyDummyGlobalData(count);
        for (i = 0; i < 4; ++i) kmiCurrentVertexBuff[i] += kmiStartOffset[i];
        desc->pCurrentPtr = kmiCurrentPointer;
        desc->pGlobalParam = kmiGlobalWork;
        desc->pCurrentListState = &kmiCurrentListState;
        desc->ppBuffer = kmiBufferPointer;
    } else if (kmiAddSysConfigFlag(0x100) == 0xb00) {
        kmiSetSysConfigFlag(0x80000000);
        status = kmiAllocSysConfig(kmiSystemConfig.config);
    }
    return status;
}

// @verified - d
void kmiFlipVertexBuffer(KMDWORD bank) {
    KMDWORD i;
    if (kmiDeviceExtension.x348 != 1) kmiVertexBuff = kmiBasePointer[bank].pListBase;
    else kmiVertexBuff = kmiBasePointer[0].pListBase;
    kmiCurrentVertexBuff[0] = kmiVertexBuff[0];
    kmiCurrentVertexBuff[1] = kmiVertexBuff[1];
    kmiCurrentVertexBuff[2] = kmiVertexBuff[2];
    kmiCurrentVertexBuff[3] = kmiVertexBuff[3];
    kmiCurrentVertexBuff[4] = kmiVertexBuff[4];
    for (i = 0; i <= 4; ++i) kmiStartPointer[i] = kmiCurrentVertexBuff[i];
    kmiCurrentListState.VertexBank = bank & 1;
    for (i = 0; i <= 4; ++i) kmiCurrentVertexBuff[i] += kmiStartOffset[i];
}

// @verified - d
KMSTATUS kmFlushVertexBuffer(KMDWORD list) {
    KMDWORD *result;
    KMDWORD size = ((KMDWORD)kmiCurrentVertexBuff[list] - (KMDWORD)kmiStartPointer[list]) & ~3;
    while (kmiDMAtoTARequest(0x10000000, kmiStartPointer[list], size, 16, (KMDWORD *)&result) == 0x100) {}
    kmiCurrentVertexBuff[list] = kmiStartPointer[list] + kmiStartOffset[list];
    kmiDeviceExtension.x42c = *result;
    return 0;
}

// @verified - d
KMSTATUS kmQueryFinishFlushVertexBuffer(void) {
    if (kmiQueryFinishDMA(kmiDeviceExtension.x42c) != 1) return 13;
    return 0;
}

// @verified - d
KMSTATUS kmCreateTABuffer(KMVERTEXBUFFDESC *desc, KMDWORD bufferSize) {
    KMDWORD size[4];
    KMDWORD pack;
    KMSTATUS status;
    kmiSystemConfig.config = 2;
    kmiSystemConfig.vertexBuffer = desc;
    kmiSystemConfig.bufferSize = bufferSize;
    if (kmiGetSysConfigFlag() == 0x80000000) {
        kmiTABufferMode = 1;
        kmiDeviceExtension.x368 = kmiDeviceExtension.x360;
        kmiDeviceExtension.x350[kmiDeviceExtension.x360] = 2;
        kmiDeviceExtension.x210 = 0;
        kmiDeviceExtension.x378 = 1;
        size[0] = desc->listMask & 1;
        size[1] = desc->listMask & 2;
        size[2] = desc->listMask & 4;
        size[3] = desc->listMask & 8;
        kmiChkActiveListType(size[0], size[1], size[2], size[3], 0);
        pack = kmiGetPackOBPParam(size[0], size[1], size[2], size[3], 0, 1);
        kmiGetNativeRegOBPSize(pack);
        kmiSystemConfig.bufferSize >>= 1;
        kmiSetFrameBufferSize(255, kmiSystemConfig.stripBuffer, kmiSystemConfig.request[0].height);
        if (kmiSystemConfig.bufferSize > 0x200000 - kmiSystemConfig.frameBufferSize) kmiSystemConfig.bufferSize = 0x200000 - kmiSystemConfig.frameBufferSize;
        status = kmiTAallocEx(kmiSystemConfig.bufferSize, &kmiTABufferAddress[0], &kmiTABufferAddress[1]);
        if (status) return status;
        do {
            kmiDeviceExtension.x45c = kmiSystemConfig.bufferSize;
        } while (0);
        SET_TA_ENVIRONMENT(pack);
        kmiDeviceExtension.x210 = 1;
    } else if (kmiAddSysConfigFlag(0x100) == 0xb00) {
        kmiSetSysConfigFlag(0x80000000);
        status = kmiAllocSysConfig(kmiSystemConfig.config);
    }
    return status;
}

// @verified - d
KMSTATUS kmDiscardVertexBuffer(void) {
    int i;
    KMSTATUS status = kmiFBfreeEx(kmiTABufferAddress[0], kmiTABufferAddress[1]);
    if (status) return status;
    for (i = 0; i <= 4; ++i) kmiStartOffset[i] = 0;
    return 0;
}

// @verified - d
KMSTATUS kmChangeLatencyModel(KMDWORD model, KMDWORD flags) {
    kmiDeviceExtension.x374 = 0;
    while (kmiDeviceExtension.x210) {
        kmiDeviceExtension.callback[7].function(kmiDeviceExtension.callback[7].arguments);
        if (kmiDeviceExtension.x374 > 10) break;
    }
    kmiDeviceExtension.x348 = model;
    kmiDeviceExtension.x424 = flags;
    kmiDeviceExtension.x428 = flags & 15;
    kmiDeviceExtension.x350[0] = 0;
    kmiDeviceExtension.x350[1] = -1;
    kmiDeviceExtension.x350[2] = -1;
    kmiDeviceExtension.x350[3] = -1;
    kmiDeviceExtension.x360 = 0;
    kmiDeviceExtension.x364 = 0;
    kmiDeviceExtension.x368 = 0;
    return 0;
}

// @verified - d
KMINT32 kmGetCurrentVertexOffset(KMDWORD list) {
    return kmiCurrentVertexBuff[list] - kmiStartPointer[list];
}

// @verified - d
KMSTATUS kmChangeVertexOffset(KMDWORD list, KMDWORD offset) {
    kmiCurrentVertexBuff[list] = kmiStartPointer[list] + offset;
    return 0;
}

// @verified - d
KMSTATUS kmChangeVertexPCW(KMDWORD list, KMDWORD word, KMDWORD size) {
    kmiDstVertexBuffer = &kmiCurrentVertexBuff[list];
    kmyMemCopy(*kmiDstVertexBuffer, &word, 4);
    *kmiDstVertexBuffer += size;
    return 0;
}

// @verified - d
KMSTATUS kmSetSystemConfiguration(KMSYSTEMCONFIGSTRUCT *config) {
    KMFLOAT percent[5];
    KMDWORD size[5];
    KMDWORD active[5];
    KMDWORD taBuffer[2];
    KMDWORD stripBuffer, clear, waitVsync;
    KMDWORD i, pack, bufferSize, used;
    KMINT32 maximum;
    KMSTATUS status;
    KMFLOAT total = 0.0f;
    KMDWORD count = 2;
    KMDWORD largest;
    kmiFBinit();
    kmiDiscardRenderPipeline();
    kmiSystemConfig.config = 0;
    if (config->flags & 1) clear = 1;
    else clear = 0;
    if (config->flags & 32) waitVsync = 0;
    else waitVsync = 1;
    if (config->flags & 2) stripBuffer = 1;
    else stripBuffer = 0;
    if (config->flags & 0x100000) kmiDeviceExtension.x434 = 0;
    else kmiDeviceExtension.x434 = 1;
    kmiSetFrameBufferSize(255, stripBuffer, config->nHeight);
    if (!(config->flags & 0x10000)) {
        kmiTABufferMode = 0;
        if (config->flags & 16) {
            kmiDeviceExtension.x348 = 1;
            kmiDeviceExtension.x434 = 1;
        } else {
            kmiDeviceExtension.x348 = 0;
        }
        kmChangeLatencyModel(kmiDeviceExtension.x348, config->nDirectList);
        bufferSize = config->nVertexBufferSize;
        kmiDeviceExtension.x444 = config->pVertexBuffer;
        if (kmiDeviceExtension.x444 & 31) {
            bufferSize -= 32 - (kmiDeviceExtension.x444 & 31);
            kmiDeviceExtension.x444 = (kmiDeviceExtension.x444 + 31) & ~31;
        }
        if (kmiDeviceExtension.x348 == 0) bufferSize >>= 1;
        for (i = 0; i <= 4; ++i) size[i] = 0;
        for (i = 0; i <= 4; ++i) total += config->fBufferSize[i];
        if (total > 100.0f) {
            for (i = 0; i <= 4; ++i) percent[i] = config->fBufferSize[i] * 100.0f / total;
        } else {
            i = 0;
            do {
                percent[i] = config->fBufferSize[i];
            } while (++i <= 4);
        }
        for (i = 0; i <= 4; ++i) size[i] = (KMDWORD)(bufferSize * percent[i] / 100.0f) & ~7;
        if (kmiDeviceExtension.x8 & 64) {
            if (size[0] < 56) size[0] += 56;
        }
        used = 0;
        maximum = -1;
        for (i = 0; i <= 4; ++i) {
            used += size[i];
            if ((KMINT32)size[i] > maximum) {
                largest = i;
                maximum = size[i];
            }
        }
        if (used > bufferSize) {
            KMDWORD excess = used - bufferSize;
            size[largest] = (size[largest] - excess) & ~31;
        }
        if (size[0]) size[0] -= 16;
        for (i = 1; i <= 4; ++i) {
            if (size[i]) size[i] -= 16;
        }
        kmiSystemConfig.vertexBuffer = config->pBufferDesc;
        kmiSystemConfig.listSize[0] = size[0];
        kmiSystemConfig.listSize[1] = size[1];
        kmiSystemConfig.listSize[2] = size[2];
        kmiSystemConfig.listSize[3] = size[3];
        kmiSystemConfig.x14 = size[4];
        kmiChkActiveListType(size[0], size[1], size[2], size[3], size[4]);
        config->pBufferDesc->listMask = kmiDeviceExtension.x46c;
        for (i = 0; i <= 4; ++i) kmiStartOffset[i] = 0;
        pack = kmiGetPackOBPParam(size[0], size[1], size[2], size[3], size[4], 0);
        kmiGetNativeRegOBPSize(pack);
        if (kmiDeviceExtension.x348 == 1) count = 1;
        kmiGetVertexBasePointer(size[0], size[1], size[2], size[3], size[4], 0, count);
        kmiCurrentPointer[0] = kmiBasePointer[0].pListBase[0];
        kmiCurrentPointer[1] = kmiBasePointer[0].pListBase[1];
        kmiCurrentPointer[2] = kmiBasePointer[0].pListBase[2];
        kmiCurrentPointer[3] = kmiBasePointer[0].pListBase[3];
        kmiCurrentPointer[4] = kmiBasePointer[0].pListBase[4];
        for (i = 0; i <= 4; ++i) kmiStartPointer[i] = kmiCurrentPointer[i];
        kmiCurrentListState.ListType = 0;
        kmiCurrentListState.GlobalParamSize = 0;
        kmiCurrentListState.VertexType = 0;
        kmiCurrentListState.VertexBank = 0;
        kmiVertexBuff = kmiBasePointer[0].pListBase;
        kmiCurrentVertexBuff = kmiCurrentPointer;
        for (i = 0; i < count; ++i) kmiBufferPointer[i] = &kmiBasePointer[i];
        kmiCopyDummyGlobalData(count);
        for (i = 0; i <= 4; ++i) kmiCurrentVertexBuff[i] += kmiStartOffset[i];
    } else {
        kmiDeviceExtension.x434 = 1;
        kmiTABufferMode = 1;
        kmiDeviceExtension.x368 = kmiDeviceExtension.x360;
        kmiDeviceExtension.x350[kmiDeviceExtension.x360] = 2;
        kmiDeviceExtension.x210 = 0;
        kmiDeviceExtension.x378 = 1;
        active[0] = config->pBufferDesc->listMask & 1;
        active[1] = config->pBufferDesc->listMask & 2;
        active[2] = config->pBufferDesc->listMask & 4;
        active[3] = config->pBufferDesc->listMask & 8;
        active[4] = config->pBufferDesc->listMask & 16;
        kmiChkActiveListType(active[0], active[1], active[2], active[3], active[4]);
        pack = kmiGetPackOBPParam(active[0], active[1], active[2], active[3], active[4], 1);
        kmiGetNativeRegOBPSize(pack);
    }
    kmiSystemConfig.x5c = config->nTextureMemorySize;
    if (kmiSystemConfig.x5c & 7) kmiSystemConfig.x5c = (kmiSystemConfig.x5c + 7) & ~7;
    kmiSystemConfig.bufferSize = (kmiDeviceExtension.x18 - (kmiSystemConfig.x5c * 4 + kmiSystemConfig.frameBufferSize * 2)) >> 1;
    if (kmiGetProfileInt("HARDWARE", "EnableTexture16MB", 0) == 1) {
        if (kmiSystemConfig.bufferSize > 0x400000) kmiSystemConfig.bufferSize = 0x400000;
    } else {
        if (kmiSystemConfig.bufferSize > 0x200000) kmiSystemConfig.bufferSize = 0x200000;
    }
    if (kmiSystemConfig.bufferSize < kmiSystemConfig.regionSize) return 3;
    status = kmiTAallocEx(kmiSystemConfig.bufferSize, &taBuffer[0], &taBuffer[1]);
    if (status) return status;
    do {
        kmiDeviceExtension.x45c = kmiSystemConfig.bufferSize;
    } while (0);
    kmiSetTAEnvironment(kmiDeviceExtension.x70 >> 7, kmiDeviceExtension.x74 >> 7, kmiDeviceExtension.x78 >> 7, kmiDeviceExtension.x7c >> 7,
                        ~stripBuffer & pack, 0);
    if (config->flags & 0x10000) kmiDeviceExtension.x210 = 1;
    config->pBufferDesc->pCurrentPtr = kmiCurrentPointer;
    config->pBufferDesc->pGlobalParam = kmiGlobalWork;
    config->pBufferDesc->pCurrentListState = &kmiCurrentListState;
    config->pBufferDesc->ppBuffer = kmiBufferPointer;
    kmiSystemConfig.stripBuffer = stripBuffer;
    kmiDeviceExtension.x38 = stripBuffer;
    kmiSystemConfig.request[0].surface = config->ppSurfaceDescArray[0];
    kmiSystemConfig.request[0].width = config->nWidth;
    kmiSystemConfig.request[0].height = config->nHeight;
    kmiSystemConfig.request[0].clear = clear;
    kmiSystemConfig.request[1].surface = config->ppSurfaceDescArray[1];
    kmiSystemConfig.request[1].width = config->nWidth;
    kmiSystemConfig.request[1].height = config->nHeight;
    kmiSystemConfig.request[1].clear = clear;
    kmiSystemConfig.front = config->ppSurfaceDescArray[0];
    kmiSystemConfig.back = config->ppSurfaceDescArray[1];
    kmiSystemConfig.waitVsync = waitVsync;
    kmiSetSysConfigFlag(0x80000000);
    return kmiAllocSysConfig(kmiSystemConfig.config);
}

// @verified - d
KMDWORD kmiChkActiveListType(KMDWORD opaque, KMDWORD opaqueModifier, KMDWORD translucent, KMDWORD translucentModifier, KMDWORD punchThrough) {
    KMDWORD direct[5];
    KMDWORD count = 0;
    KMDWORD i;
    for (i = 0; i <= 4; ++i) direct[i] = 0;
    if (kmiDeviceExtension.x348 == 1) {
        if (kmiDeviceExtension.x424 == 32) direct[0] = 1;
        if (kmiDeviceExtension.x424 == 33) direct[1] = 1;
        if (kmiDeviceExtension.x424 == 34) direct[2] = 1;
        if (kmiDeviceExtension.x424 == 35) direct[3] = 1;
        if (kmiDeviceExtension.x424 == 36) direct[4] = 1;
    }
    opaque += direct[0];
    opaqueModifier += direct[1];
    translucent += direct[2];
    translucentModifier += direct[3];
    punchThrough += direct[4];
    kmiDeviceExtension.x46c = 0;
    if (opaque) {
        kmiDeviceExtension.x46c |= 1;
        ++count;
    }
    if (opaqueModifier) {
        kmiDeviceExtension.x46c |= 2;
        ++count;
    }
    if (translucent) {
        kmiDeviceExtension.x46c |= 4;
        ++count;
    }
    if (translucentModifier) {
        kmiDeviceExtension.x46c |= 8;
        ++count;
    }
    if (punchThrough) {
        kmiDeviceExtension.x46c |= 16;
        ++count;
    }
    return count;
}

// @verified - d
KMDWORD kmiGetPackOBPParam(KMDWORD opaque, KMDWORD opaqueModifier, KMDWORD translucent, KMDWORD translucentModifier, KMDWORD punchThrough,
                           KMDWORD direct) {
    KMDWORD opbSize[4];
    KMDWORD pack, opaqueCode, modifierCode, translucentCode, translucentModifierCode, punchThroughCode;
    opbSize[0] = 0;
    opbSize[1] = 8;
    opbSize[2] = 16;
    opbSize[3] = 32;
    pack = kmiDeviceExtension.x6c & 255;
    translucentCode = 0;
    opaqueCode = 0;
    modifierCode = opaqueModifier ? 1 : 0;
    translucentModifierCode = translucentModifier ? 1 : 0;
    punchThroughCode = punchThrough ? 2 : 0;
    if (direct == 1) {
        opaqueCode = opaque ? 2 : 0;
        translucentCode = translucent ? 2 : 0;
    } else {
        if (opaque) opaqueCode = 3;
        if (translucent) translucentCode = 3;
        if (opaque && translucent) {
            if (opaque < translucent) opaqueCode = 2;
            else translucentCode = 2;
        }
    }
    if (kmiDeviceExtension.x348 == 1) {
        if (kmiDeviceExtension.x424 == 32) opaqueCode = 3;
        if (kmiDeviceExtension.x424 == 33) modifierCode = 2;
        if (kmiDeviceExtension.x424 == 34) translucentCode = 3;
        if (kmiDeviceExtension.x424 == 35) translucentModifierCode = 2;
        if (kmiDeviceExtension.x424 == 36) punchThroughCode = 3;
    }
    pack |= 0x10000 | (opaqueCode << 17) | ((modifierCode << 19) & 0x180000) | ((translucentCode << 21) & 0x600000) |
            ((translucentModifierCode << 23) & 0x1800000) | ((punchThroughCode << 25) & 0x6000000);
    if (kmiDeviceExtension.x8 & 32) kmiDeviceExtension.x468 = modifierCode && translucentCode && punchThroughCode;
    return pack;
}

#define COPY_DUMMY_GLOBAL_DATA(list) \
    if (kmiDeviceExtension.x348 == 0 || kmiDeviceExtension.x424 != 32 + (list)) { \
        for (i = 0; i < count; ++i) kmiMemCopy4(kmiBasePointer[i].pListBase[list], parameter, 32); \
        kmiStartOffset[list] = 8; \
    }

// @verified - d
void kmiCopyDummyGlobalData(KMDWORD count) {
    KMDWORD parameter[8];
    KMDWORD i;
    parameter[0] = 0x80000000;
    parameter[1] = 0;
    parameter[2] = 0x800400;
    parameter[3] = 0;
    parameter[4] = -1;
    parameter[5] = -1;
    parameter[6] = -1;
    parameter[7] = -1;
    if (kmiDeviceExtension.x46c & 1) COPY_DUMMY_GLOBAL_DATA(0);
    if (kmiDeviceExtension.x46c & 2) {
        parameter[0] = 0x81000000;
        COPY_DUMMY_GLOBAL_DATA(1);
    }
    if (kmiDeviceExtension.x46c & 4) {
        parameter[0] = 0x82000000;
        COPY_DUMMY_GLOBAL_DATA(2);
    }
    if (kmiDeviceExtension.x46c & 8) {
        parameter[0] = 0x83000000;
        COPY_DUMMY_GLOBAL_DATA(3);
    }
    if (kmiDeviceExtension.x46c & 16) {
        parameter[0] = 0x84000000;
        COPY_DUMMY_GLOBAL_DATA(4);
    }
}

// @verified - d
void kmiGetNativeRegOBPSize(KMDWORD pack) {
    KMDWORD opbSize[4];
    KMDWORD opaque, opaqueModifier, translucent, translucentModifier, punchThrough, tiles;
    opbSize[0] = 0;
    opbSize[1] = 8;
    opbSize[2] = 16;
    opbSize[3] = 32;
    opaque = (pack >> 17) & 3;
    opaqueModifier = (pack >> 19) & 3;
    translucent = (pack >> 21) & 3;
    translucentModifier = (pack >> 23) & 3;
    punchThrough = (pack >> 25) & 3;
    tiles = kmiDeviceExtension.x460 * kmiDeviceExtension.x464;
    if (kmiDeviceExtension.x8 & 32) {
        if (kmiDeviceExtension.x468) tiles *= 4;
        else tiles *= 2;
    }
    kmiSystemConfig.regionSize =
        ((opbSize[opaque] + opbSize[opaqueModifier] + opbSize[translucent] + opbSize[translucentModifier] + opbSize[punchThrough]) * 4 + 24) * tiles;
}

#define SET_VERTEX_BASE_POINTER(list, size) \
    if (kmiDeviceExtension.x348 == 1 && kmiDeviceExtension.x424 == 32 + (list)) { \
        kmiBasePointer[i].pListBase[list] = (KMDWORD *)0x10000000; \
    } else if (size) { \
        kmiBasePointer[i].pListBase[list] = (KMDWORD *)base[i] + offset; \
        offset = (offset + (size) + 23) & ~7; \
    } else { \
        kmiBasePointer[i].pListBase[list] = 0; \
    }

// @verified - d
KMSTATUS kmiGetVertexBasePointer(KMDWORD opaque, KMDWORD opaqueModifier, KMDWORD translucent, KMDWORD translucentModifier, KMDWORD punchThrough,
                                 KMDWORD size, KMDWORD count) {
    KMDWORD base[2];
    KMDWORD i;
    KMDWORD offset = 0;
    kmiDeviceExtension.x4c8[0] = opaque * 4;
    kmiDeviceExtension.x4c8[1] = opaqueModifier * 4;
    kmiDeviceExtension.x4c8[2] = translucent * 4;
    kmiDeviceExtension.x4c8[3] = translucentModifier * 4;
    kmiDeviceExtension.x4c8[4] = punchThrough * 4;
    base[0] = kmiDeviceExtension.x444;
    for (i = 0; i < count; ++i) {
        {
            KMDWORD rest;
            do {
                rest = base[i] & 31;
            } while (0);
            if (rest) base[i] = (base[i] + 31) & ~31;
        }
        SET_VERTEX_BASE_POINTER(0, opaque);
        SET_VERTEX_BASE_POINTER(1, opaqueModifier);
        SET_VERTEX_BASE_POINTER(2, translucent);
        SET_VERTEX_BASE_POINTER(3, translucentModifier);
        SET_VERTEX_BASE_POINTER(4, punchThrough);
        base[1] = base[0] + offset * 4;
        offset = 0;
    }
    return 0;
}

#define RETURN_ERROR(status) \
    do { \
        if (status) return status; \
    } while (0)

// @verified - d
KMSTATUS kmiAllocSysConfig(KMDWORD config) {
    KMSTATUS status;
    KMDWORD i;
    KMDWORD count = 2;
    if (config == 1) {
        status = kmCreateVertexBuffer(kmiSystemConfig.vertexBuffer, kmiSystemConfig.listSize[0], kmiSystemConfig.listSize[1],
                                      kmiSystemConfig.listSize[2], kmiSystemConfig.listSize[3]);
        RETURN_ERROR(status);
    }
    if (config == 2) {
        status = kmCreateTABuffer(kmiSystemConfig.vertexBuffer, kmiSystemConfig.bufferSize);
        RETURN_ERROR(status);
    }
    if (kmiSystemConfig.request[0].surface == kmiSystemConfig.request[1].surface) count = 1;
    for (i = 0; i < count; ++i) {
        status = kmCreateFrameBufferSurface(kmiSystemConfig.request[i].surface, kmiSystemConfig.request[i].width, kmiSystemConfig.request[i].height,
                                            kmiSystemConfig.stripBuffer, kmiSystemConfig.request[i].clear);
        RETURN_ERROR(status);
    }
    status = kmActivateFrameBuffer(kmiSystemConfig.front, kmiSystemConfig.back, kmiSystemConfig.stripBuffer, kmiSystemConfig.waitVsync);
    RETURN_ERROR(status);
    if (kmiDeviceExtension.x348 == 1 || kmiTABufferMode == 1) {
        KMDWORD bank;
        kmiDeviceExtension.x368 = kmiDeviceExtension.x360;
        kmiDeviceExtension.x350[kmiDeviceExtension.x360] = 0;
        kmiDeviceExtension.x378 = 1;
        bank = kmiDeviceExtension.x360 & 1;
        RESET_TA(bank);
        kmiDeviceExtension.x370 = 0;
        kmiDeviceExtension.x36c = kmiDeviceExtension.x46c;
    }
    return status;
}

// @verified - d
KMDWORD kmiAddSysConfigFlag(KMDWORD flag) {
    do {
        kmiSysConfigFlag |= flag;
    } while (0);
    return kmiSysConfigFlag;
}

// @verified - d
KMDWORD kmiSetSysConfigFlag(KMDWORD flag) {
    do {
        kmiSysConfigFlag = flag;
    } while (0);
    return kmiSysConfigFlag;
}

// @verified - d
KMDWORD kmiGetSysConfigFlag(void) {
    return kmiSysConfigFlag;
}

// @verified - d
void kmiDiscardRenderPipeline(void) {
    kmiDeviceExtension.x350[0] = 0;
    kmiDeviceExtension.x350[1] = -1;
    kmiDeviceExtension.x350[2] = -1;
    kmiDeviceExtension.x350[3] = -1;
    kmiDeviceExtension.x360 = 0;
    kmiDeviceExtension.x364 = 0;
    kmiDeviceExtension.x368 = 0;
    kmiDeviceExtension.x374 = 0;
    while (kmiDeviceExtension.x20c) {
        kmiDeviceExtension.callback[7].function(kmiDeviceExtension.callback[7].arguments);
        if (kmiDeviceExtension.x374 > 10) break;
    }
    if (kmiDeviceExtension.x348 == 0) {
        kmiDeviceExtension.x374 = 0;
        while (kmiDeviceExtension.x210) {
            kmiDeviceExtension.callback[7].function(kmiDeviceExtension.callback[7].arguments);
            if (kmiDeviceExtension.x374 > 10) break;
        }
    }
    kmiDeviceExtension.x210 = 0;
    kmiDeviceExtension.x20c = 0;
}

#endif
