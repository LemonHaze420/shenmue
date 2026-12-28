#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define DISPLAY_VGA 0x01
#define DISPLAY_INTERLACE 0x20
#define DISPLAY_SCAN_MASK 0x2c
#define DISPLAY_FILTER 0x42
#define IS_FULL_TV() ((kmiDeviceExtension.x24 & DISPLAY_VGA) == 0 && (kmiDeviceExtension.x24 & DISPLAY_SCAN_MASK) != 0)
#define IS_FILTERED() ((kmiDeviceExtension.x24 & DISPLAY_FILTER) == DISPLAY_FILTER)

typedef struct {
    int hBlankStart;
    int hBlankEnd;
    int hCount;
    int vBlankStart;
    int vBlankEnd;
    int vCount;
    int hSyncWidth;
    int vSyncWidth;
    int broadPulseWidth;
    int equalizerWidth;
    int ntsc;
    int pal;
    int interlace;
    int hSyncOut;
    int vSyncOut;
    int blankPolarity;
    int blankVideo;
    int fieldMode;
    int hSyncPolarity;
    int vSyncPolarity;
    int masterHSync;
    int masterVSync;
    int reserved58;
    int spgVSyncPolarity;
    int syncDirection;
    int reserved64;
    int forceField2;
    int pixelDouble;
    int pclkDelay;
    int vBlankIn;
    int vBlankOut;
    int reserved7c[29];
    int vStart1;
    int vStart2;
    int hStart;
} KMDACCONFIG;

// @verified - d
void kmiDACControl(KMDACCONFIG config) {
    kmiDeviceExtension.x5c = config.hStart;
    kmiDeviceExtension.x60 = config.vStart1;
    kmiDeviceExtension.x64 = config.vStart2;
    kmiDeviceExtension.x2e4 = (config.masterVSync << 1) | config.masterHSync | (config.spgVSyncPolarity << 2) | (config.forceField2 << 3) |
                              (config.interlace << 4) | (config.syncDirection << 5) | (config.ntsc << 6) | (config.pal << 7) |
                              (config.hSyncPolarity << 8) | (config.vSyncPolarity << 9);
    kmiDeviceExtension.x2f0 = (config.hBlankEnd & 0x7ff) | ((config.hBlankStart & 0x7ff) << 16);
    kmiDeviceExtension.x2e8 = (config.hBlankEnd & 0x7ff) << 16;
    kmiDeviceExtension.x2f4 = (config.hCount & 0x7ff) | ((config.vCount & 0x7ff) << 16);
    kmiDeviceExtension.x2f8 = (config.vBlankEnd & 0x7ff) | ((config.vBlankStart & 0x7ff) << 16);
    kmiDeviceExtension.x2ec = (config.vBlankIn & 0x7ff) | ((config.vBlankOut & 0x7ff) << 16);
    kmiDeviceExtension.x2fc = (config.hSyncWidth & 0x7f) | ((config.vSyncWidth & 0xf) << 8) | ((config.broadPulseWidth & 0x3ff) << 12) |
                              ((config.equalizerWidth & 0x7f) << 22);
    kmiDeviceExtension.x308 = (config.hSyncOut & 1) | ((config.vSyncOut & 1) << 1) | ((config.blankPolarity & 1) << 2) |
                              ((config.blankVideo & 1) << 3) | ((config.fieldMode & 0xf) << 4) | ((config.pixelDouble & 1) << 8) |
                              ((config.pclkDelay & 0x3f) << 16);
    kmiDeviceExtension.x30c = kmiDeviceExtension.x5c + kmiDeviceExtension.x54;
    kmiDeviceExtension.x310 = (kmiDeviceExtension.x60 + kmiDeviceExtension.x58) | ((kmiDeviceExtension.x64 + kmiDeviceExtension.x58) << 16);
    if (kmiDeviceExtension.x4f0 != 1 && (kmiDeviceExtension.x8 & 2)) {
        while ((kmiReadRegister(0x10c) & 0x3ff) == 0) {
        }
        while (kmiReadRegister(0x10c) & 0x3ff) {
        }
    }
    kmiVerifyWriteRegister(0xe8, kmiDeviceExtension.x308 | 8);
    if (kmiDeviceExtension.x20 & 1) {
        kmiVerifyWriteRegister(0x44, 0x800000);
    } else {
        kmiVerifyWriteRegister(0x44, 0);
    }
    kmiVerifyWriteRegister(0x5c, 0);
    kmiVerifyWriteRegister(0xd0, kmiDeviceExtension.x2e4);
    kmiVerifyWriteRegister(0xd8, kmiDeviceExtension.x2f4);
    kmiVerifyWriteRegister(0xcc, kmiDeviceExtension.x2ec);
    kmiVerifyWriteRegister(0xd4, kmiDeviceExtension.x2f0);
    kmiVerifyWriteRegister(0xdc, kmiDeviceExtension.x2f8);
    kmiVerifyWriteRegister(0xe0, kmiDeviceExtension.x2fc);
    kmiVerifyWriteRegister(0xec, kmiDeviceExtension.x30c);
    kmiVerifyWriteRegister(0xf0, kmiDeviceExtension.x310);
    kmiVerifyWriteRegister(0xc8, kmiDeviceExtension.x2e8);
}

// @verified - d
void kmiInitPAL(void) {
    KMDACCONFIG config;
    config.hCount = 0x35f;
    config.hBlankStart = 0x8d;
    config.hBlankEnd = 0x34b;
    config.hSyncWidth = 63;
    if (IS_FULL_TV()) {
        config.vCount = 0x270;
    } else {
        config.vCount = 0x138;
    }
    if (IS_FILTERED()) {
        if (IS_FULL_TV()) {
            config.vBlankStart = 44;
            config.vBlankEnd = 0x26c;
        } else {
            config.vBlankStart = 22;
            config.vBlankEnd = 0x134;
        }
        if (kmiDeviceExtension.x24 & DISPLAY_INTERLACE) {
            config.vBlankIn = 0x134;
        } else {
            config.vBlankIn = 0x136;
        }
    } else {
        if (IS_FULL_TV()) {
            config.vBlankStart = 44;
            config.vBlankEnd = 0x26c;
        } else {
            config.vBlankStart = 22;
            config.vBlankEnd = 0x134;
        }
        if (kmiDeviceExtension.x24 & DISPLAY_INTERLACE) {
            config.vBlankIn = 0x134;
        } else {
            config.vBlankIn = 0x136;
        }
    }
    config.vBlankOut = 21;
    if (IS_FULL_TV()) {
        config.broadPulseWidth = 0x16a;
        config.equalizerWidth = 31;
        config.vSyncWidth = 5;
    } else {
        config.broadPulseWidth = 0x31f;
        config.equalizerWidth = 15;
        config.vSyncWidth = 3;
    }
    if (IS_FULL_TV()) {
        config.interlace = 1;
    } else {
        config.interlace = 0;
    }
    config.hSyncOut = 0;
    config.vSyncOut = 0;
    config.blankPolarity = 0;
    config.blankVideo = 0;
    if (IS_FULL_TV()) {
        config.fieldMode = 0;
    } else {
        config.fieldMode = 2;
    }
    if (kmiDeviceExtension.x4 == 6) {
        config.pclkDelay = 22;
    } else {
        config.pclkDelay = 63;
    }
    if (kmiDeviceExtension.x24 & 0x10) {
        config.pixelDouble = 0;
    } else {
        config.pixelDouble = 1;
    }
    config.ntsc = 0;
    config.pal = 1;
    config.hSyncPolarity = 1;
    config.vSyncPolarity = 0;
    config.masterHSync = 0;
    config.masterVSync = 0;
    config.reserved58 = 0;
    config.spgVSyncPolarity = 0;
    config.forceField2 = 0;
    config.syncDirection = 0;
    config.reserved64 = 240;
    config.hStart = 0xae;
    if (IS_FILTERED()) {
        int start[5];
        start[0] = 42;
        start[1] = 38;
        start[2] = 34;
        start[3] = 30;
        start[4] = 26;
        config.vStart2 = start[kmiDeviceExtension.x34];
        if (IS_FULL_TV()) {
            config.vStart1 = config.vStart2 - 1;
        } else {
            config.vStart1 = config.vStart2;
        }
        kmiDeviceExtension.x324 = (int)kmiDeviceExtension.x4dc[kmiDeviceExtension.x34] / 2;
    } else {
        if (IS_FULL_TV()) {
            config.vStart1 = 45;
            config.vStart2 = 46;
        } else {
            config.vStart1 = 46;
            config.vStart2 = 46;
        }
        kmiDeviceExtension.x324 = 240;
    }
    kmiDeviceExtension.x31c = config.vBlankStart / 2 + kmiDeviceExtension.x324;
    kmiDeviceExtension.x320 = config.vBlankStart;
    kmiDACControl(config);
}

// @verified - d
void kmiInitNTSC(void) {
    KMDACCONFIG config;
    config.hCount = 0x359;
    if (IS_FULL_TV()) {
        config.vCount = 0x20c;
    } else {
        config.vCount = 0x106;
    }
    config.hBlankStart = 0x7e;
    config.hBlankEnd = 0x345;
    if (IS_FULL_TV()) {
        config.vBlankStart = 36;
        config.vBlankEnd = 0x204;
    } else {
        config.vBlankStart = 18;
        config.vBlankEnd = 0x102;
    }
    config.hSyncWidth = 63;
    if (kmiDeviceExtension.x24 & DISPLAY_INTERLACE) {
        config.vBlankIn = 0x104;
        config.vBlankOut = 21;
    } else {
        config.vBlankIn = 0x102;
        config.vBlankOut = 21;
    }
    if (IS_FULL_TV()) {
        config.vSyncWidth = 6;
    } else {
        config.vSyncWidth = 3;
    }
    if (IS_FULL_TV()) {
        config.broadPulseWidth = 0x16c;
    } else {
        config.broadPulseWidth = 0x319;
    }
    if (IS_FULL_TV()) {
        config.equalizerWidth = 31;
    } else {
        config.equalizerWidth = 15;
    }
    config.ntsc = 1;
    config.pal = 0;
    if (IS_FULL_TV()) {
        config.interlace = 1;
    } else {
        config.interlace = 0;
    }
    config.hSyncOut = 0;
    config.vSyncOut = 0;
    config.blankPolarity = 0;
    config.blankVideo = 0;
    config.fieldMode = 0;
    if (kmiDeviceExtension.x4 == 6) {
        config.pclkDelay = 22;
    } else {
        config.pclkDelay = 31;
    }
    if (kmiDeviceExtension.x24 & 0x10) {
        config.pixelDouble = 0;
    } else {
        config.pixelDouble = 1;
    }
    config.hSyncPolarity = 1;
    config.vSyncPolarity = 0;
    config.masterHSync = 0;
    config.masterVSync = 0;
    config.reserved58 = 0;
    config.spgVSyncPolarity = 0;
    config.forceField2 = 0;
    config.hStart = 0xa4;
    config.reserved64 = 0x1e0;
    config.syncDirection = 0;
    if (IS_FULL_TV()) {
        config.vStart1 = 18;
        config.vStart2 = 18;
    } else {
        config.vStart1 = 17;
        config.vStart2 = 18;
    }
    kmiDeviceExtension.x324 = 240;
    kmiDeviceExtension.x31c = config.vBlankStart / 2 + kmiDeviceExtension.x324;
    kmiDeviceExtension.x320 = config.vBlankStart;
    kmiDACControl(config);
}

// @verified - d
void kmiInitVGA(void) {
    KMDACCONFIG config;
    config.hCount = 0x359;
    config.vCount = 0x20c;
    config.hBlankStart = 0x7e;
    config.hBlankEnd = 0x345;
    config.vBlankStart = 40;
    config.vBlankEnd = 0x208;
    config.hSyncWidth = 63;
    config.vSyncWidth = 3;
    config.broadPulseWidth = 0x319;
    config.equalizerWidth = 15;
    config.vBlankIn = 0x208;
    config.vBlankOut = 21;
    config.hSyncOut = 0;
    config.vSyncOut = 0;
    config.blankPolarity = 0;
    config.blankVideo = 0;
    config.fieldMode = 0;
    if (kmiDeviceExtension.x4 == 6) {
        config.pclkDelay = 22;
    } else {
        config.pclkDelay = 31;
    }
    config.pixelDouble = 0;
    config.ntsc = 0;
    config.pal = 0;
    config.interlace = 0;
    config.hSyncPolarity = 1;
    config.vSyncPolarity = 0;
    config.masterHSync = 0;
    config.masterVSync = 0;
    config.reserved58 = 0;
    config.spgVSyncPolarity = 0;
    config.forceField2 = 0;
    config.syncDirection = 0;
    config.reserved64 = 0x1e0;
    config.hStart = 0xa8;
    config.vStart1 = 40;
    config.vStart2 = 40;
    kmiDeviceExtension.x324 = 0x1e0;
    kmiDeviceExtension.x31c = config.vBlankStart + kmiDeviceExtension.x324;
    kmiDeviceExtension.x320 = config.vBlankStart;
    kmiDACControl(config);
}

// @verified - d
int kmiEnableVSyncInterrupt(void) {
    return 1;
}

// @verified - d
int kmiEnableHSyncInterrupt(void) {
    return 1;
}

#endif
