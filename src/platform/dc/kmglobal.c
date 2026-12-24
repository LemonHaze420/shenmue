#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

const char *kmBuild = "\nKAMUI Ver 1.11.0.1 Build:Sep  7 2000 17:34:18\n";

enum {
    PVR_BORDER_COL = 0x40,
    PVR_FB_W_CTRL = 0x48,
    PVR_FPU_CULL_VAL = 0x78,
    PVR_FOG_COL_RAM = 0xb0,
    PVR_FOG_COL_VERT = 0xb4,
    PVR_FOG_DENSITY = 0xb8,
    PVR_FOG_CLAMP_MAX = 0xbc,
    PVR_FOG_CLAMP_MIN = 0xc0,
    PVR_PAL_RAM_CTRL = 0x108,
    PVR_FOG_TABLE = 0x200,
    PVR_PALETTE = 0x1000
};

extern KMSTATUS (*kmiBackGroundPlaneFuncs[])(void **, KMDWORD, KMDWORD);
extern KMSTATUS kmiDiscardRenderPipeline(void);
extern void kmiResetBoard(void);
extern int kmiQueryFinishDMA(KMDWORD);

// @verified - d
int kmSetAlphaThreshold(int threshold) {
    KMDWORD control;
    if (threshold < 0) threshold = 0;
    if (threshold & 0x7fffff00) threshold = 255;
    kmiDeviceExtension.xa4 = threshold;
    control = (kmiDeviceExtension.x2d0 & 0xff00ffff) | ((threshold & 255) << 15);
    kmiDeviceExtension.x2d0 = control;
    kmiWriteRegister(PVR_FB_W_CTRL, control);
    return 0;
}

// @verified - d
int kmSetCullingRegister(float value) {
    union { float value; KMDWORD bits; } cull;
    cull.value = value;
    kmiWriteRegister(PVR_FPU_CULL_VAL, cull.bits & 0x7fffffff);
    return 0;
}

// @verified - d
int kmSetColorClampValue(KMDWORD maximum, KMDWORD minimum) {
    kmiWriteRegister(PVR_FOG_CLAMP_MAX, maximum);
    kmiWriteRegister(PVR_FOG_CLAMP_MIN, minimum);
    return 0;
}

// @verified - d
int kmSetFogTableColor(KMDWORD colour) {
    kmiWriteRegister(PVR_FOG_COL_RAM, colour);
    return 0;
}

// @verified - d
int kmSetFogVertexColor(KMDWORD colour) {
    kmiWriteRegister(PVR_FOG_COL_VERT, colour);
    return 0;
}

// @verified - d
int kmSetFogTable(float *table) {
    int i = 128;
    KMDWORD next = (int)(table[i - 1] * 255.0f) & 255;
    while (i) {
        KMDWORD low;
        --i;
        low = next;
        next = (int)(table[i] * 255.0f) & 255;
        low |= next << 8;
        low &= 0xffff;
        kmiWriteRegister(PVR_FOG_TABLE + 4 * i, low);
    }
    return 0;
}

// @verified - d
int kmSetFogDensity(KMDWORD density) {
    kmiWriteRegister(PVR_FOG_DENSITY, density);
    return 0;
}

// @verified - d
int kmSetPaletteMode(KMDWORD mode) {
    if (!(mode & ~3U)) {
        kmiDeviceExtension.xa0 = mode;
        kmiWriteRegister(PVR_PAL_RAM_CTRL, mode);
    }
    return 0;
}

// @verified - d
int kmSetPaletteData(const KMDWORD *palette) {
    int i;
    int count = 1024;
    for (i = 0; i < count; ++i)
        kmiWriteRegister(PVR_PALETTE + 4 * i, palette[i]);
    return 0;
}

// @verified - d
int kmSetPaletteBankData(int first, int count, const KMDWORD *palette) {
    int i;
    int end = first + count;
    int limit = 1024;
    /* An overrun stops before the last entry, while an exact fit includes it. */
    if (end > limit)
        --limit;
    else
        limit = end;
    end = limit;
    for (i = first; i < end; ++i)
        kmiWriteRegister(PVR_PALETTE + 4 * i, palette[i]);
    return 0;
}

// @verified - d
int kmSetBorderColor(KMDWORD colour) {
    kmiBorderColor = colour;
    kmiWriteRegister(PVR_BORDER_COL, colour);
    return 0;
}

#define SET_BACKGROUND_DIRTY() \
    do { \
        kmiDeviceExtension.x1c4 = 3; \
    } while (0)

// @verified - d
KMSTATUS kmSetBackGroundRenderState(KMVERTEXCONTEXT *context) {
    KMSTATUS status = 0;
    kmiDeviceExtension.x1bc = ((KMINT32)(context->fFaceColorAlpha * 255.0f) << 24) | ((KMINT32)(context->fFaceColorRed * 255.0f) << 16) |
                              ((KMINT32)(context->fFaceColorGreen * 255.0f) << 8) | (KMINT32)(context->fFaceColorBlue * 255.0f);
    kmiDeviceExtension.x1c0 = ((KMINT32)(context->fOffsetColorAlpha * 255.0f) << 24) | ((KMINT32)(context->fOffsetColorRed * 255.0f) << 16) |
                              ((KMINT32)(context->fOffsetColorGreen * 255.0f) << 8) | (KMINT32)(context->fOffsetColorBlue * 255.0f);
    do {
        kmiDeviceExtension.x1a4 = context->GBD_ISP;
        kmiDeviceExtension.x1a8 = context->GBD_TSP;
        kmiDeviceExtension.x1ac = context->GBD_TEX;
    } while (0);
    return status;
}

// @verified - d
KMSTATUS kmSetBackGroundPlane(void **vertex, KMDWORD type, KMDWORD size) {
    KMSTATUS status = kmiBackGroundPlaneFuncs[type](vertex, type, size);
    kmiDeviceExtension.backGroundPlane[0] &= 0xfff00000;
    return status;
}

// @verified - d
KMSTATUS kmSetAutoSortMode(KMBOOLEAN enable) {
    KMSTATUS status;
    if (kmiDeviceExtension.x1c8 == enable) {
        SET_BACKGROUND_DIRTY();
        if (enable == 1) kmiDeviceExtension.x1c8 = 0;
        else kmiDeviceExtension.x1c8 = 1;
    }
    return status;
}

// @verified - d
KMSTATUS kmSetGlobalClipping(KMDWORD width, KMDWORD height) {
    KMSTATUS status;
    kmiDeviceExtension.x1cc = 1;
    kmiDeviceExtension.x1d0 = width;
    kmiDeviceExtension.x1d4 = height;
    status = 0;
    SET_BACKGROUND_DIRTY();
    return status;
}

// @verified - d
KMSTATUS kmSetPixelClipping(KMINT32 minimumX, KMINT32 minimumY, KMINT32 maximumX, KMINT32 maximumY) {
    if (minimumX > maximumX || minimumY > maximumY) return 0xdddd;
    if (maximumX > 2047) maximumX = 2047;
    if (maximumY > 2047) maximumY = 2047;
    if (kmiDeviceExtension.x28 == 4) {
        minimumX = (minimumX + 1) & ~1;
        minimumY = (minimumY + 1) & ~1;
        maximumX &= ~1;
        maximumY &= ~1;
    }
    minimumX = (minimumX & 2047) | ((maximumX & 2047) << 16);
    kmiDeviceExtension.x2b8 = minimumX;
    minimumX = (minimumY & 2047) | ((maximumY & 2047) << 16);
    kmiDeviceExtension.x2bc = minimumX;
    return 0;
}

// @verified - d
KMSTATUS kmSetUserClipLevelAdjust(KMDWORD adjust, KMDWORD *lines) {
    KMDWORD offset, control, height, mode, lineCount;
    if (kmiDeviceExtension.x3c == 1) {
        lineCount = kmiDeviceExtension.x40;
        lineCount *= 8;
        offset = lineCount * kmiDeviceExtension.x2c8;
        kmiDeviceExtension.x21c -= offset;
        kmiDeviceExtension.x220 -= offset;
    }
    switch (adjust) {
    case 0:
        kmiDeviceExtension.x40 = 0;
        break;
    case 1:
        mode = kmiDeviceExtension.x24 & 1;
        if (mode == 1 || (kmiDeviceExtension.x24 & 32)) kmiDeviceExtension.x40 = 16;
        else kmiDeviceExtension.x40 = 8;
        offset = kmiDeviceExtension.x40;
        offset *= 8;
        offset *= kmiDeviceExtension.x2c8;
        kmiDeviceExtension.x21c += offset;
        kmiDeviceExtension.x220 += offset;
        break;
    }
    control = kmiDeviceExtension.x2c4 & 0xfff003ff;
    height = kmiDeviceExtension.x48;
    if ((KMINT32)kmiDeviceExtension.x40 < (KMINT32)kmiDeviceExtension.x58) height -= kmiDeviceExtension.x58;
    else height -= kmiDeviceExtension.x40;
    if (height + kmiDeviceExtension.x58 > kmiDeviceExtension.x48) height = kmiDeviceExtension.x48 - kmiDeviceExtension.x40;
    if (kmiDeviceExtension.x48 < height) kmiDeviceExtension.x48 = height;
    kmiDeviceExtension.x2c4 = control | ((height & 0x3ff) << 10);
    kmiWriteRegister(68, 0);
    kmiWriteRegister(92, kmiDeviceExtension.x2c4);
    kmiWriteRegister(68, kmiDeviceExtension.x2cc);
    kmiDeviceExtension.x3c = adjust;
    if (lines) *lines = kmiDeviceExtension.x40;
    return 0;
}

// @verified - d
KMSTATUS kmSetForwardClipping(void) {
    return 120;
}

// @verified - d
KMSTATUS kmResetRenderer(void) {
    kmiDiscardRenderPipeline();
    kmiResetBoard();
    return 0;
}

// @verified - d
KMSTATUS kmUseAnotherModifier(KMDWORD parameter) {
    KMSTATUS status = 11;
    if (parameter & 1) {
        kmiDeviceExtension.x1d8 = 1;
        kmiDeviceExtension.x1dc = parameter;
        status = 0;
    } else {
        kmiDeviceExtension.x1d8 = 0;
    }
    kmiDeviceExtension.x1c4 = 3;
    return status;
}

// @verified - d
KMSTATUS kmSetWaitVsyncCount(KMDWORD count) {
    kmiDeviceExtension.x1e8 = count - 1;
    return 0;
}

// @verified - d
KMSTATUS kmGetGunTriggerPos(KMDWORD *x, KMDWORD *y) {
    KMDWORD position = kmiReadRegister(196);
    *x = position & 0x3ff;
    *y = (position >> 16) & 0x3ff;
    return 0;
}

// @verified - d
KMSTATUS kmQueryFinishLastTextureDMA(void) {
    KMDWORD finished = 1;
    if (kmiDeviceExtension.x434 != 1 || !finished) {
        if (kmiQueryFinishDMA(kmiDeviceExtension.x430) != 1) return 17;
    }
    return 0;
}

#endif
