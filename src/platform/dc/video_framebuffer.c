#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define DISPLAY_VGA 0x01
#define DISPLAY_INTERLACE 0x20
#define DISPLAY_SCAN_MASK 0x2c
#define DISPLAY_FILTER 0x42
#define IS_HALF_HEIGHT() ((kmiDeviceExtension.x24 & DISPLAY_VGA) == 0 && (kmiDeviceExtension.x24 & DISPLAY_SCAN_MASK) == DISPLAY_INTERLACE)
#define IS_FILTERED() ((kmiDeviceExtension.x24 & DISPLAY_FILTER) == DISPLAY_FILTER)

typedef struct {
    int readWidth;
    int readHeight;
    int readModulus;
    int horizontalScale;
    int verticalScale;
    int coefficient02;
    int coefficient1;
    int fieldSelect;
    int readEnable;
    int strip;
    int lineDouble;
    int dither;
    int packMode;
    int kValue;
    int alphaThreshold;
    int readDepth;
    int readConcat;
    int writeStride;
    int readBurst;
    int videoBurst;
    int writeBurst;
    int clipRight;
    int clipLeft;
    int clipBottom;
    int clipTop;
    int stripEnable;
    int stripSize;
    int clockDivide;
    int chromaThreshold;
} KMFRAMECONFIG;

// @verified - d
static void kmiSetVideoConfig(KMFRAMECONFIG config) {
    kmiDeviceExtension.x2b8 = (config.clipLeft & 0x7ff) | ((config.clipRight & 0x7ff) << 16);
    kmiDeviceExtension.x2bc = (config.clipTop & 0x7ff) | ((config.clipBottom & 0x7ff) << 16);
    kmiDeviceExtension.x2c0 = (config.readBurst & 0xf) | ((config.videoBurst & 0x1f) << 4) | ((config.writeBurst & 0xf) << 9);
    kmiDeviceExtension.x44 = config.readWidth;
    kmiDeviceExtension.x48 = config.readHeight;
    if ((int)kmiDeviceExtension.x58 > 0) {
        kmiDeviceExtension.x2c4 = (config.readWidth & 0x3ff) | (((config.readHeight - kmiDeviceExtension.x58) & 0x3ff) << 10) |
                                  ((config.readModulus & 0x3ff) << 20);
    } else {
        kmiDeviceExtension.x2c4 = (config.readWidth & 0x3ff) | ((config.readHeight & 0x3ff) << 10) | ((config.readModulus & 0x3ff) << 20);
    }
    kmiDeviceExtension.x300 = (config.coefficient02 & 0xff) | ((config.coefficient1 & 0xff) << 8);
    kmiDeviceExtension.x304 = (config.verticalScale & 0xffff) | ((config.horizontalScale & 1) << 16) | ((config.fieldSelect & 1) << 18);
    kmiDeviceExtension.x2c8 = config.writeStride & 0x1ff;
    kmiDeviceExtension.x2d0 = (config.packMode & 7) | ((config.dither & 1) << 3) | ((config.kValue & 0xff) << 8) | ((config.alphaThreshold & 0xff) << 16);
    kmiDeviceExtension.x2cc = (config.readEnable & 1) | ((config.lineDouble & 1) << 1) | ((config.readDepth & 3) << 2) | ((config.readConcat & 7) << 4) |
                              ((config.chromaThreshold & 0xff) << 8) | ((config.stripSize & 0x1f) << 16) | ((config.stripEnable & 1) << 22) |
                              ((config.clockDivide & 1) << 23);
}

// @verified - d
int kmiFBControl(int width, int height, int format, int strip, int dither, int filter) {
    KMFRAMECONFIG config;
    int depth[6], filtered[5], halved[5];
    int bits, lines, tileLines, extra, tiles;
    depth[0] = 16;
    depth[1] = 16;
    depth[2] = 16;
    depth[3] = 16;
    depth[4] = 24;
    depth[5] = 32;
    filtered[0] = 0x3de;
    filtered[1] = 0x3bf;
    filtered[2] = 0x3a2;
    filtered[3] = 0x387;
    filtered[4] = 0x36d;
    halved[0] = 0x7bd;
    halved[1] = 0x780;
    halved[2] = 0x745;
    halved[3] = 0x70f;
    halved[4] = 0x6db;
    bits = depth[format];
    kmiDeviceExtension.x4c = width;
    kmiDeviceExtension.x50 = height;
    if (IS_HALF_HEIGHT()) kmiDeviceExtension.x50 >>= 1;
    if (filter && (kmiDeviceExtension.x24 & DISPLAY_INTERLACE) == 0) {
        lines = 2;
    } else {
        lines = 1;
    }
    config.readEnable = 1;
    config.alphaThreshold = 0;
    config.kValue = 0;
    config.readConcat = 0;
    config.chromaThreshold = 0;
    config.stripSize = 0;
    config.stripEnable = 0;
    if (kmiDeviceExtension.x24 & DISPLAY_VGA) {
        config.clockDivide = 1;
        tileLines = 1;
        extra = 0;
    } else {
        config.clockDivide = 0;
        if (strip == 1) {
            tileLines = 2;
            extra = 0;
        } else {
            tileLines = 1;
            extra = 1;
        }
    }
    switch (bits) {
    case 16:
        if (format == 3) {
            config.packMode = 3;
            config.readDepth = 0;
        } else if (format == 0) {
            config.packMode = 1;
            config.readDepth = 1;
        } else if (format == 1) {
            config.packMode = 0;
            config.readDepth = 0;
        } else {
            config.packMode = 1;
            config.readDepth = 1;
        }
        config.dither = dither;
        break;
    case 24:
        config.packMode = 4;
        config.readDepth = 2;
        config.dither = 0;
        break;
    case 32:
        config.packMode = 6;
        config.readDepth = 3;
        config.dither = 0;
        break;
    }
    config.lineDouble = 0;
    config.strip = strip;
    config.fieldSelect = 0;
    config.writeStride = width * bits / 64;
    config.readWidth = width * bits / 32 - 1;
    if (strip == 1) {
        if (kmiDeviceExtension.x24 & DISPLAY_INTERLACE) {
            config.readHeight = height / 2;
            config.readModulus = width * bits / 32 + 1;
            kmiDeviceExtension.x21c = 0;
            kmiDeviceExtension.x220 = width * (bits / 8);
        } else {
            config.readHeight = height;
            kmiDeviceExtension.x21c = 0;
            kmiDeviceExtension.x220 = width * (bits / 8);
            config.readModulus = 1;
        }
    } else if (kmiDeviceExtension.x24 & DISPLAY_VGA) {
        config.readHeight = height;
        kmiDeviceExtension.x21c = 0;
        kmiDeviceExtension.x220 = width * (bits / 8);
        config.readModulus = 1;
    } else if (kmiDeviceExtension.x24 & DISPLAY_INTERLACE) {
        config.readHeight = height / 2;
        kmiDeviceExtension.x21c = 0;
        kmiDeviceExtension.x220 = width * (bits / 8);
        config.readModulus = width * bits / 32 + 1;
    } else {
        config.readHeight = height;
        kmiDeviceExtension.x21c = 0;
        kmiDeviceExtension.x220 = width * (bits / 8);
        config.readModulus = 1;
    }
    config.readHeight -= 1;
    if (filter) {
        kmiDeviceExtension.x6c |= 1;
        config.horizontalScale = 1;
        tiles = 2;
        config.readHeight -= 1;
        if (kmiDeviceExtension.x24 & DISPLAY_VGA) {
            config.verticalScale = 0x401;
        } else {
            switch (kmiDeviceExtension.x24 & ~0x13) {
            case 0x24:
            case 0x28:
            case 0x64:
            case 0x68:
                config.verticalScale = IS_FILTERED() ? filtered[kmiDeviceExtension.x34] : 0x401;
                config.readModulus = width * bits / 32 + 1;
                break;
            case 0:
            case 4:
            case 0x20:
            case 0x40:
            case 0x44:
            case 0x60:
                kmiDeviceExtension.x21c = 0;
                kmiDeviceExtension.x220 = 0;
                config.verticalScale = IS_FILTERED() ? halved[kmiDeviceExtension.x34] : 0x800;
                config.readModulus = 1;
                break;
            }
        }
    } else {
        config.horizontalScale = 0;
        if (IS_HALF_HEIGHT()) {
            config.verticalScale = IS_FILTERED() ? halved[kmiDeviceExtension.x34] : 0x800;
            kmiDeviceExtension.x21c = 0;
            kmiDeviceExtension.x220 = 0;
            config.readModulus = 1;
            config.readHeight -= 1;
        } else if (kmiDeviceExtension.x24 & DISPLAY_VGA) {
            config.verticalScale = 0x400;
        } else {
            if (kmiDeviceExtension.x24 & DISPLAY_INTERLACE) {
                config.verticalScale = IS_FILTERED() ? filtered[kmiDeviceExtension.x34] : 0x401;
                config.readHeight -= 1;
            } else if (IS_FILTERED()) {
                config.verticalScale = filtered[kmiDeviceExtension.x34];
                config.readHeight -= 1;
            } else {
                config.verticalScale = 0x400;
            }
        }
        tiles = 1;
    }
    config.coefficient02 = 0x40;
    config.coefficient1 = 0x80;
    kmiDeviceExtension.x460 = width / 32 * tiles;
    kmiDeviceExtension.x464 = height * lines * tileLines / 32 + extra;
    if (kmiDeviceExtension.x464 > 15) kmiDeviceExtension.x464 = 15;
    config.videoBurst = 9;
    config.readBurst = 6;
    if (bits == 16) {
        config.writeBurst = 8;
    } else {
        config.writeBurst = 11;
    }
    config.clipLeft = 0;
    config.clipRight = width - 1;
    config.clipTop = 0;
    if (IS_HALF_HEIGHT()) {
        config.clipBottom = height / 2 - 1;
    } else {
        config.clipBottom = height - 1;
    }
    kmiSetVideoConfig(config);
    kmiDeviceExtension.x40 = 0;
    kmiDeviceExtension.x3c = 0;
    return 0;
}

#endif
