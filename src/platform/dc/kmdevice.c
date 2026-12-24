#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

extern void kmiInitializeDriver(void);
extern void kmiInitializeHardware(void);
extern void kmiDiscardRenderPipeline(void);
extern void kmiResetBoard(void);
extern void kmiInitVGA(void);
extern void kmiInitNTSC(void);
extern void kmiInitPAL(void);
extern void kmiFBControl(KMDWORD width, KMDWORD height, KMDWORD bitDepth, KMDWORD interlace, KMDWORD antiAlias, KMDWORD dither);
extern void kmiSetTAEnvironment(KMDWORD, KMDWORD, KMDWORD, KMDWORD, KMDWORD, KMDWORD);
extern KMDWORD kmiGetProfileInt(const char *section, const char *key, KMDWORD value);

#define IS_USER_MODE() ((kmiDeviceExtension.x24 & 66) == 66)
#define USER_MODE_LINES() ((KMINT32)kmiDeviceExtension.x4dc[kmiDeviceExtension.x34])

#define SET_INTERLACE(interlace) \
    if ((kmiDeviceExtension.x24 & 1) == 0 && (kmiDeviceExtension.x24 & 44)) { \
        interlace = 1; \
    } else { \
        interlace = 0; \
    }

#define BLANK_SCREEN() \
    { \
        kmiWriteRegister(0x44, kmiDeviceExtension.x2cc & ~1); \
        kmiWriteRegister(0xe8, kmiDeviceExtension.x308 | 8); \
    }

// @verified - d
static void kmiSetVideoRegisters(void) {
    kmiWriteRegister(0x68, kmiDeviceExtension.x2b8);
    kmiWriteRegister(0x6c, kmiDeviceExtension.x2bc);
    kmiWriteRegister(0x5c, kmiDeviceExtension.x2c4);
    kmiWriteRegister(0x4c, kmiDeviceExtension.x2c8);
    kmiWriteRegister(0x118, kmiDeviceExtension.x300);
    kmiWriteRegister(0xf4, kmiDeviceExtension.x304);
    kmiWriteRegister(0x48, kmiDeviceExtension.x2d0);
    BLANK_SCREEN();
}

// @verified - d
void kmiWaitVlank(void) {
    KMDWORD count = kmiDeviceExtension.x374;

    while (count == kmiDeviceExtension.x374) {
    }
}

// @verified - d
KMSTATUS kmInitDevice(KMDWORD videoMode) {
    KMSTATUS status;

    kmiInitializeDriver();
    if (videoMode <= 2) {
        kmiDeviceExtension.x20 = kmiGetProfileInt("KAMUI", "VideoMode", videoMode & 3);
        kmiInitializeHardware();
        status = 0;
    } else {
        status = 2;
    }
    return status;
}

// @verified - d
KMSTATUS kmSetDisplayMode(KMDWORD displayMode, KMDWORD bitDepth, KMDWORD dither, KMDWORD antiAlias) {
    KMSTATUS status = 0;
    KMDWORD width, interlace;
    KMINT32 height;
    KMDWORD userMode[2];
    KMDWORD useDither, useAntiAlias;

    kmiDiscardRenderPipeline();
    displayMode = kmiGetProfileInt("KAMUI", "DisplayMode", displayMode);
    antiAlias = kmiGetProfileInt("KAMUI", "AntiAlias", antiAlias);
    dither = kmiGetProfileInt("KAMUI", "Dither", dither);
    kmiDeviceExtension.x20 = displayMode & 3;
    if ((displayMode & 66) == 66) {
        userMode[0] = displayMode;
        kmiDeviceExtension.callback[9].function(userMode);
        kmiDeviceExtension.x34 = userMode[1];
        if ((KMINT32)kmiDeviceExtension.x34 < 0 || (KMINT32)kmiDeviceExtension.x34 > 4) kmiDeviceExtension.x34 = 1;
    }
    switch (bitDepth) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
        break;
    default:
        status = 1;
        break;
    }
    useAntiAlias = antiAlias != 0;
    useDither = dither != 0;
    if (status == 0) {
        kmiDeviceExtension.x24 = displayMode;
        kmiDeviceExtension.x28 = bitDepth;
        kmiDeviceExtension.x2c = useDither;
        kmiDeviceExtension.x30 = useAntiAlias;
        if (kmiDeviceExtension.x24 == 1) {
            width = 640;
            height = 480;
            interlace = 0;
            kmiDeviceExtension.x324 = height;
        } else {
            SET_INTERLACE(interlace);
            width = (kmiDeviceExtension.x24 & 16) ? 640 : 320;
            if (kmiDeviceExtension.x24 & 32) {
                if (IS_USER_MODE()) {
                    height = USER_MODE_LINES();
                } else {
                    height = 480;
                }
                kmiDeviceExtension.x324 = height / 2;
            } else {
                if (IS_USER_MODE()) {
                    height = USER_MODE_LINES() / 2;
                } else {
                    height = 240;
                }
                kmiDeviceExtension.x324 = height;
            }
        }
        switch (kmiDeviceExtension.x20) {
        case 1:
            status = 0;
            kmiInitVGA();
            break;
        case 0:
            status = 0;
            kmiInitNTSC();
            break;
        case 2:
            status = 0;
            kmiInitPAL();
            break;
        default:
            status = 1;
            break;
        }
        kmiFBControl(width, height, bitDepth, interlace, useDither, useAntiAlias);
        kmiSetVideoRegisters();
    }
    return status;
}

// @verified - d
KMSTATUS kmBlankScreen(KMDWORD blank) {
    if (blank == 1) {
        BLANK_SCREEN();
        kmiWriteRegister(0x44, kmiDeviceExtension.x2cc);
    } else {
        kmiWriteRegister(0x44, kmiDeviceExtension.x2cc & ~1);
        kmiWriteRegister(0xe8, kmiDeviceExtension.x308);
        kmiWriteRegister(0x44, kmiDeviceExtension.x2cc);
    }
    return 0;
}

// @verified - d
KMSTATUS kmChangeDisplayFilterMode(KMDWORD dither, KMDWORD antiAlias) {
    KMDWORD width, height, interlace;
    KMDWORD bitsPerPixel[6];
    KMDWORD useDither, useAntiAlias;

    bitsPerPixel[0] = 16;
    bitsPerPixel[1] = 16;
    bitsPerPixel[2] = 16;
    bitsPerPixel[3] = 16;
    bitsPerPixel[4] = 24;
    bitsPerPixel[5] = 32;
    kmiDiscardRenderPipeline();
    if (antiAlias) {
        useAntiAlias = 1;
    } else {
        useAntiAlias = 0;
    }
    if (dither) {
        useDither = 1;
    } else {
        useDither = 0;
    }
    kmiDeviceExtension.x2c = useDither;
    kmiDeviceExtension.x30 = useAntiAlias;
    if (kmiDeviceExtension.x24 == 1) {
        width = 640;
        height = 480;
        interlace = 0;
    } else {
        SET_INTERLACE(interlace);
        width = (kmiDeviceExtension.x24 & 16) ? 640 : 320;
        height = (kmiDeviceExtension.x24 & 32) ? 480 : 240;
    }
    kmiWaitVlank();
    kmiFBControl(width, height, kmiDeviceExtension.x28, interlace, useDither, useAntiAlias);
    kmiSetVideoRegisters();
    kmiWriteRegister(0x44, kmiDeviceExtension.x2cc & ~1);
    kmiWriteRegister(0xe8, kmiDeviceExtension.x308);
    kmiWriteRegister(0x44, kmiDeviceExtension.x2cc);
    kmiResetBoard();
    kmiSetTAEnvironment(kmiDeviceExtension.x70 >> 7, kmiDeviceExtension.x74 >> 7, kmiDeviceExtension.x78 >> 7, kmiDeviceExtension.x7c >> 7,
        kmiDeviceExtension.x6c, 0);
    kmiDeviceExtension.x2ac = 1;
    kmiWaitVlank();
    return 0;
}

// @verified - d
KMSTATUS kmStopDisplayFrameBuffer(void) {
    BLANK_SCREEN();
    kmiDiscardRenderPipeline();
    kmiResetBoard();
    BLANK_SCREEN();
    kmiWaitVlank();
    kmiDeviceExtension.x2ac = 1;
    return 0;
}

// @verified - d
KMSTATUS kmAdjustDisplayCenter(KMINT32 x, KMINT32 y) {
    KMSTATUS status = 0;
    KMDWORD size, lines;

    if (x + (KMINT32)kmiDeviceExtension.x5c > 10) {
        if (kmiDeviceExtension.x54 != x) {
            kmiDeviceExtension.x54 = x;
            kmiDeviceExtension.x30c = kmiDeviceExtension.x5c + kmiDeviceExtension.x54;
            kmiWriteRegister(0xec, kmiDeviceExtension.x30c);
        }
    } else {
        status = 18;
    }
    if ((KMINT32)kmiDeviceExtension.x60 + y > 0 || (KMINT32)kmiDeviceExtension.x64 + y > 0) {
        if (kmiDeviceExtension.x58 != y) {
            kmiDeviceExtension.x310 = (y + kmiDeviceExtension.x60) | ((kmiDeviceExtension.x64 + y) << 16);
            kmiWriteRegister(0xf0, kmiDeviceExtension.x310);
            size = kmiDeviceExtension.x2c4 & 0xfff003ff;
            if (y > 0) {
                lines = kmiDeviceExtension.x48;
                if ((KMINT32)kmiDeviceExtension.x40 < y) {
                    lines -= y;
                } else {
                    lines -= kmiDeviceExtension.x40;
                }
                if (lines + y > kmiDeviceExtension.x48) lines = kmiDeviceExtension.x48 - kmiDeviceExtension.x40;
                if (kmiDeviceExtension.x48 < lines) kmiDeviceExtension.x48 = lines;
            } else if (kmiDeviceExtension.x24 & 1) {
                lines = 478;
            } else if (IS_USER_MODE()) {
                lines = USER_MODE_LINES() / 2 - 2;
            } else {
                lines = 238;
            }
            kmiDeviceExtension.x58 = y;
            kmiDeviceExtension.x2c4 = ((lines & 0x3ff) << 10) | size;
            kmiWriteRegister(0x44, kmiDeviceExtension.x2cc & ~1);
            kmiWriteRegister(0x5c, kmiDeviceExtension.x2c4);
            kmiWriteRegister(0x44, kmiDeviceExtension.x2cc);
        }
    } else {
        status = 18;
    }
    return status;
}

#endif
