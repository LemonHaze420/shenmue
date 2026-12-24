#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

typedef struct {
    KMDWORD xc;
    KMDWORD x10;
    KMDWORD x14;
    KMDWORD x18;
    KMDWORD x1c;
    KMDWORD x20;
} KMTAMETRICS;

typedef struct {
    KMDWORD x0;
    KMDWORD x4[5];
    KMDWORD x18[5];
    KMDWORD x2c;
    KMDWORD x30;
} KMLISTMETRICS;

typedef struct {
    KMDWORD x0;
    KMDWORD x4;
    KMDWORD x8;
    KMDWORD xc;
    KMDWORD x10;
    KMDWORD x14;
} KMFRAMEMETRICS;

typedef struct {
    KMTAMETRICS ta[2];
    KMDWORD x30[2];
    KMDWORD x38[2];
    KMFRAMEMETRICS frame;
    KMDWORD x58[5];
    KMDWORD x6c[4];
    KMLISTMETRICS list;
} KMINTERNALSYSTEMMETRICS;

typedef struct {
    KMDWORD x0;
    KMDWORD x4;
    KMDWORD x8[7];
    KMDWORD x24[2];
    KMDWORD x2c[5];
    KMDWORD x40[2];
    KMDWORD x48;
    KMDWORD x4c;
} KMPERFORMANCE;

typedef struct {
    KMDWORD x0[135];
    KMDWORD x21c[2];
} KMFIELDOFFSETS;

extern void kmiWaitVlank(void);

#define FIELD_OFFSETS ((volatile KMFIELDOFFSETS *)&kmiDeviceExtension)
#define BUFFER_POINTERS ((volatile KMDWORD *)&kmiDeviceExtension.x384)
#define PERFORMANCE ((volatile KMPERFORMANCE *)&kmiDeviceExtension.x508)

// @verified - d
KMSTATUS kmfSetVertexBufferBaseAddress(KMDWORD base, KMDWORD size) {
    kmiDeviceExtension.x444 = base;
    kmiDeviceExtension.x448 = size;
    return 0;
}

// @verified - d
KMSTATUS kmfGetInternalSystemMetrics(KMINTERNALSYSTEMMETRICS *metrics) {
    int i;

    for (i = 0; i <= 1; ++i) {
        metrics->ta[1 - i].xc = kmiDeviceExtension.region[i].x14;
        metrics->ta[1 - i].x10 = kmiDeviceExtension.region[i].x8;
        metrics->ta[1 - i].x14 = kmiDeviceExtension.region[i].x0;
        metrics->ta[1 - i].x18 = kmiDeviceExtension.region[i].x18;
        metrics->ta[1 - i].x1c = kmiDeviceExtension.region[i].xc;
        metrics->ta[1 - i].x20 = PERFORMANCE->x24[i];
        metrics->x38[1 - i] = FIELD_OFFSETS->x21c[i];
    }
    if (kmiDeviceExtension.x348 == 0) {
        metrics->x30[0] = kmiDeviceExtension.x338[kmiDeviceExtension.x360 & 1];
        metrics->x30[1] = kmiDeviceExtension.x338[(kmiDeviceExtension.x360 & 1) ^ 1];
    } else {
        metrics->x30[1] = kmiDeviceExtension.x338[kmiDeviceExtension.x360 & 1];
        metrics->x30[0] = kmiDeviceExtension.x338[(kmiDeviceExtension.x360 & 1) ^ 1];
    }
    metrics->frame.x0 = kmiDeviceExtension.x2b8;
    metrics->frame.x4 = kmiDeviceExtension.x2bc;
    metrics->frame.x8 = PERFORMANCE->x8[0];
    metrics->frame.xc = PERFORMANCE->x8[1];
    metrics->frame.x10 = PERFORMANCE->x8[5];
    metrics->frame.x14 = PERFORMANCE->x8[6];
    for (i = 0; i <= 4; ++i) {
        metrics->x58[i] = BUFFER_POINTERS[i * 4];
        metrics->x6c[i] = BUFFER_POINTERS[i * 4 + 1];
        metrics->list.x4[i] = kmiDeviceExtension.x4c8[i];
        metrics->list.x18[i] = PERFORMANCE->x2c[i];
    }
    metrics->list.x2c = PERFORMANCE->x4c;
    metrics->list.x30 = PERFORMANCE->x40[1];
    return 0;
}

// @verified - d
KMSTATUS kmfSetTimeOutCount(KMDWORD x22c, KMDWORD x228) {
    kmiDeviceExtension.x22c = x22c;
    kmiDeviceExtension.x228 = x228;
    if (x228 == 0) {
        kmiDeviceExtension.x8 |= 16;
    } else {
        switch (*(volatile KMDWORD *)0xa05f689c) {
        case 4:
        case 5:
        case 6:
        case 8:
            kmiDeviceExtension.x8 |= 16;
            break;
        case 0:
        case 9:
        default:
            kmiDeviceExtension.x8 &= ~16;
            break;
        }
    }
    return 0;
}

// @verified - d
KMSTATUS kmfInitializeYUVConverter(KMSURFACEDESC *surface, KMDWORD format, KMDWORD separate, KMDWORD width, KMDWORD height) {
    KMDWORD control = format == 3 ? 0x1000000 : 0;

    if (separate == 0) {
        control |= ((height - 1) & 63) << 8;
    } else {
        KMDWORD blocks = ((height - 1) & 63) << 8;
        KMDWORD field = 0x10000 | blocks;

        control |= field;
    }
    kmiWriteRegister(0x14c, control | ((width - 1) & 63));
    kmiWriteRegister(0x148, (KMDWORD)surface->pSurface);
    return 0;
}

// @verified - d
KMSTATUS kmfSetCommonModifier(KMDWORD address, KMDWORD size) {
    if (size == 0) {
        kmiDeviceExtension.x438 = 0;
    } else {
        kmiDeviceExtension.x438 = 1;
        if ((address & 31) || (size & 31)) {
            kmiDeviceExtension.x438 = 0;
            return 7;
        }
        kmiDeviceExtension.x43c = (KMDWORD *)address;
        kmiDeviceExtension.x440 = size;
    }
    return 0;
}

// @verified - d
KMSTATUS kmfSetVirticalFilterMode(KMDWORD mode) {
    KMDWORD oddLine = kmiDeviceExtension.x60, evenLine = kmiDeviceExtension.x64;
    KMDWORD lines = kmiDeviceExtension.x48;
    KMDWORD size = kmiDeviceExtension.x2c4 & 0xfff003ff;
    KMDWORD scale = kmiDeviceExtension.x304;
    KMDWORD vertical = scale & 0xffff;
    KMINT32 height;

    switch (mode) {
    case 0:
        vertical &= 0xff00;
        break;
    case 1:
        break;
    case 2:
        if ((kmiDeviceExtension.x24 & 3) == 0 && (kmiDeviceExtension.x24 & 32)) {
            height = 432;
            if ((kmiDeviceExtension.x24 & 1) || (kmiDeviceExtension.x24 & 44) != 32) {
                vertical = 0x78000 / height;
                oddLine += (480 - height) / 4;
                evenLine += (480 - height) / 4;
                lines = ((KMDWORD)height >> 1) - 2;
            }
        }
        break;
    }
    scale = (scale & 0xffff0000) | vertical;
    oddLine = (oddLine + kmiDeviceExtension.x58) | ((kmiDeviceExtension.x58 + evenLine) << 16);
    size |= (lines & 0x3ff) << 10;
    kmiWaitVlank();
    kmiWriteRegister(0x44, kmiDeviceExtension.x2cc & ~1);
    kmiWriteRegister(0xe8, kmiDeviceExtension.x308 | 8);
    kmiWriteRegister(0xf0, oddLine);
    kmiWriteRegister(0x5c, size);
    kmiWriteRegister(0xf4, scale);
    kmiDeviceExtension.x2ac = 1;
    return 0;
}

// @verified - d
KMSTATUS kmfSetNoWaitVSyncAtDisplayModeChange(KMDWORD noWait) {
    kmiDeviceExtension.x4f0 = noWait;
    return 0;
}

#endif
