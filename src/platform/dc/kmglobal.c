#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

const char *kmBuild = "\nKAMUI Ver 1.11.0.1 Build:Sep  7 2000 17:34:18\n";

typedef unsigned int KMWord;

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

typedef struct {
    KMWord display[0xa0 / 4];
    KMWord paletteMode;
    KMWord alphaThreshold;
    KMWord rendering[(0x2d0 - 0xa8) / 4];
    KMWord frameWriteControl;
} KMDeviceExtension;

extern KMDeviceExtension kmiDeviceExtension;
extern KMWord kmiBorderColor;
extern int kmiWriteRegister(KMWord address, KMWord value);

int kmSetAlphaThreshold(int threshold) {
    if (threshold < 0) threshold = 0;
    if (threshold & 0x7fffff00) threshold = 255;
    kmiDeviceExtension.alphaThreshold = threshold;
    kmiDeviceExtension.frameWriteControl =
        (kmiDeviceExtension.frameWriteControl & 0xff00ffff) | ((threshold & 255) << 15);
    kmiWriteRegister(PVR_FB_W_CTRL, kmiDeviceExtension.frameWriteControl);
    return 0;
}

int kmSetCullingRegister(float value) {
    union { float value; KMWord bits; } cull;
    cull.value = value;
    kmiWriteRegister(PVR_FPU_CULL_VAL, cull.bits & 0x7fffffff);
    return 0;
}

int kmSetColorClampValue(KMWord maximum, KMWord minimum) {
    kmiWriteRegister(PVR_FOG_CLAMP_MAX, maximum);
    kmiWriteRegister(PVR_FOG_CLAMP_MIN, minimum);
    return 0;
}

int kmSetFogTableColor(KMWord colour) {
    kmiWriteRegister(PVR_FOG_COL_RAM, colour);
    return 0;
}

int kmSetFogVertexColor(KMWord colour) {
    kmiWriteRegister(PVR_FOG_COL_VERT, colour);
    return 0;
}

int kmSetFogTable(float *table) {
    int i = 128;
    KMWord next = (int)(table[i - 1] * 255.0f) & 255;
    while (i) {
        KMWord low;
        --i;
        low = next;
        next = (int)(table[i] * 255.0f) & 255;
        low |= next << 8;
        low &= 0xffff;
        kmiWriteRegister(PVR_FOG_TABLE + 4 * i, low);
    }
    return 0;
}

int kmSetFogDensity(KMWord density) {
    kmiWriteRegister(PVR_FOG_DENSITY, density);
    return 0;
}

int kmSetPaletteMode(KMWord mode) {
    if (!(mode & ~3U)) {
        kmiDeviceExtension.paletteMode = mode;
        kmiWriteRegister(PVR_PAL_RAM_CTRL, mode);
    }
    return 0;
}

int kmSetPaletteData(const KMWord *palette) {
    int i;
    int count = 1024;
    for (i = 0; i < count; ++i)
        kmiWriteRegister(PVR_PALETTE + 4 * i, palette[i]);
    return 0;
}

int kmSetPaletteBankData(int first, int count, const KMWord *palette) {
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

int kmSetBorderColor(KMWord colour) {
    kmiBorderColor = colour;
    kmiWriteRegister(PVR_BORDER_COL, colour);
    return 0;
}

#endif
