#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "sh4_interrupt.h"

typedef struct {
    KMDWORD code;
    KMDWORD result;
} KMPALEXTARGUMENT;

extern volatile KMDEVICEEXTENSION *volatile kmiHardwareResource;
extern int kmSetBorderColor(KMDWORD color);
extern void kmiEnableVSyncInterrupt(KMDWORD enable);
extern void kmiEnableHSyncInterrupt(KMDWORD enable);

static void kmiDefaultEORCallback(void *arguments);
static void kmiDefaultVSyncCallback(void *arguments);
static void kmiDefaultHSyncCallback(void *arguments);
static void kmiDefaultTexOverflowCallback(void *arguments);
static void kmiDefaultStripOverRunCallback(void *arguments);
static void kmiDefaultEndOfVertexCallback(void *arguments);
static void kmiDefaultEndOfYUVCallback(void *arguments);
static void kmiDefaultWaitVsyncCallback(void *arguments);
static void kmiDefaultFatalErrorCallback(void *arguments);
static void kmiDefaultPALEXTCallback(void *arguments);

// @verified - d
void kmiInitCallback(void) {
    kmiDeviceExtension.x2b0 = 0;
    kmiDeviceExtension.callback[0].function = kmiDefaultEORCallback;
    kmiDeviceExtension.callback[0].arguments = 0;
    kmiDeviceExtension.callback[1].function = kmiDefaultVSyncCallback;
    kmiDeviceExtension.callback[1].arguments = 0;
    kmiDeviceExtension.callback[2].function = kmiDefaultHSyncCallback;
    kmiDeviceExtension.callback[2].arguments = 0;
    kmiDeviceExtension.callback[3].function = kmiDefaultTexOverflowCallback;
    kmiDeviceExtension.callback[3].arguments = 0;
    kmiDeviceExtension.callback[4].function = kmiDefaultStripOverRunCallback;
    kmiDeviceExtension.callback[4].arguments = 0;
    kmiDeviceExtension.callback[5].function = kmiDefaultEndOfVertexCallback;
    kmiDeviceExtension.callback[5].arguments = 0;
    kmiDeviceExtension.callback[6].function = kmiDefaultEndOfYUVCallback;
    kmiDeviceExtension.callback[6].arguments = 0;
    kmiDeviceExtension.callback[7].function = kmiDefaultWaitVsyncCallback;
    kmiDeviceExtension.callback[7].arguments = 0;
    kmiDeviceExtension.callback[8].function = kmiDefaultFatalErrorCallback;
    kmiDeviceExtension.callback[8].arguments = 0;
    kmiDeviceExtension.callback[9].function = kmiDefaultPALEXTCallback;
    kmiDeviceExtension.callback[9].arguments = 0;
}

// @verified - d
static void kmiResetCallback(KMDEVICEEXTENSION *device, KMDWORD index) {
    switch (index) {
    case 0:
        device->callback[0].function = kmiDefaultEORCallback;
        break;
    case 1:
        device->callback[1].function = kmiDefaultVSyncCallback;
        break;
    case 2:
        device->callback[2].function = kmiDefaultHSyncCallback;
        break;
    case 3:
        device->callback[3].function = kmiDefaultTexOverflowCallback;
        break;
    case 4:
        device->callback[4].function = kmiDefaultStripOverRunCallback;
        break;
    case 5:
        device->callback[5].function = kmiDefaultEndOfVertexCallback;
        break;
    case 6:
        device->callback[6].function = kmiDefaultEndOfYUVCallback;
        break;
    case 7:
        device->callback[7].function = kmiDefaultWaitVsyncCallback;
        break;
    case 8:
        device->callback[8].function = kmiDefaultFatalErrorCallback;
        break;
    }
}

// @verified - d
void kmiRegisterCallback(volatile KMDEVICEEXTENSION *device, KMDWORD index, PKMCALLBACKFUNC function, void *arguments) {
    KMDWORD mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    if (function) {
        device->callback[index].function = function;
        device->callback[index].arguments = arguments;
    } else {
        kmiResetCallback((KMDEVICEEXTENSION *)device, index);
    }
    if (index == 8) kmiResetCallback((KMDEVICEEXTENSION *)device, index);
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
}

// @verified - d
KMSTATUS kmSetEORCallback(PKMCALLBACKFUNC function, void *arguments) {
    kmiRegisterCallback(kmiHardwareResource, 0, function, arguments);
    return 0;
}

// @verified - d
KMSTATUS kmSetVSyncCallback(PKMCALLBACKFUNC function, void *arguments) {
    kmiEnableVSyncInterrupt(1);
    kmiRegisterCallback(kmiHardwareResource, 1, function, arguments);
    return 0;
}

// @verified - d
KMSTATUS kmSetHSyncCallback(PKMCALLBACKFUNC function, void *arguments) {
    kmiEnableHSyncInterrupt(function != 0);
    kmiRegisterCallback(kmiHardwareResource, 2, function, arguments);
    return 0;
}

// @verified - d
KMSTATUS kmSetHSyncLine(KMINT32 line) {
    KMINT32 start = kmiDeviceExtension.x60 + kmiDeviceExtension.x58;
    KMINT32 total;
    KMDWORD value;
    KMDWORD fullHeight;
    if (!(kmiDeviceExtension.x24 & 1) && (kmiDeviceExtension.x24 & 44)) total = kmiDeviceExtension.x2f4 >> 17;
    else total = kmiDeviceExtension.x2f4 >> 16;
    fullHeight = 1;
    if (!(kmiDeviceExtension.x24 & 1) || !fullHeight) {
        if (kmiDeviceExtension.x24 & 32) line /= 2;
    }
    line += start;
    if (line < 0) line += total;
    if (line > total) line = total;
    if (line < 0) line = 0;
    line &= 0x3ff;
    value = (kmiDeviceExtension.x2e8 & 0x3ff0000) | line;
    kmiDeviceExtension.x2e8 = value;
    kmiWriteRegister(200, value);
    return 0;
}

// @verified - d
KMSTATUS kmGetCurrentScanline(KMINT32 *scanline) {
    KMDWORD status;
    KMINT32 line, start, height, total;
    KMFLOAT scale;
    if (kmiDeviceExtension.x8 & 2) {
        status = kmiReadRegister(0x10c);
        line = status & 0x3ff;
    } else {
        line = 0;
    }
    scale = 1.0f;
    start = kmiDeviceExtension.x60 + kmiDeviceExtension.x58;
    if (kmiDeviceExtension.x24 & 1) {
        height = 480;
    } else if (!(kmiDeviceExtension.x24 & 1) && (kmiDeviceExtension.x24 & 44)) {
        if (kmiDeviceExtension.x24 & 32) {
            height = 480;
            scale = 1.0f;
            start *= 2;
        } else {
            start *= 2;
            scale = 0.5f;
            height = 240;
        }
    } else {
        height = 240;
    }
    total = kmiDeviceExtension.x2f4 >> 16;
    if (!(kmiDeviceExtension.x24 & 1) && (kmiDeviceExtension.x24 & 44) && (status & 0x40000)) ++line;
    line -= start;
    line = (KMINT32)((KMFLOAT)line * scale);
    if (line <= height) *scanline = line;
    else *scanline = line - total;
    return 0;
}

// @verified - d
KMSTATUS kmSetTexOverflowCallback(PKMCALLBACKFUNC function, void *arguments) {
    kmiRegisterCallback(kmiHardwareResource, 3, function, arguments);
    return 0;
}

// @verified - d
KMSTATUS kmSetStripOverRunCallback(PKMCALLBACKFUNC function, void *arguments) {
    kmiRegisterCallback(kmiHardwareResource, 4, function, arguments);
    return 0;
}

// @verified - d
KMSTATUS kmSetEndOfVertexCallback(PKMCALLBACKFUNC function, void *arguments) {
    kmiRegisterCallback(kmiHardwareResource, 5, function, arguments);
    return 0;
}

// @verified - d
KMSTATUS kmSetEndOfYUVCallback(PKMCALLBACKFUNC function, void *arguments) {
    kmiRegisterCallback(kmiHardwareResource, 6, function, arguments);
    return 0;
}

// @verified - d
KMSTATUS kmSetWaitVsyncCallback(PKMCALLBACKFUNC function, void *arguments) {
    kmiRegisterCallback(kmiHardwareResource, 7, function, arguments);
    return 0;
}

// @verified - d
KMSTATUS kmfSetFatalErrorCallback(PKMCALLBACKFUNC function) {
    kmiRegisterCallback(kmiHardwareResource, 8, function, 0);
    return 0;
}

// @verified - d
KMSTATUS kmSetPALEXTCallback(PKMCALLBACKFUNC function) {
    kmiRegisterCallback(kmiHardwareResource, 9, function, 0);
    return 0;
}

// @verified - d
static void kmiDefaultEORCallback(void *arguments) {}

// @verified - d
static void kmiDefaultVSyncCallback(void *arguments) {}

// @verified - d
static void kmiDefaultHSyncCallback(void *arguments) {}

// @verified - d
static void kmiDefaultTexOverflowCallback(void *arguments) {}

// @verified - d
static void kmiDefaultStripOverRunCallback(void *arguments) {}

// @verified - d
static void kmiDefaultEndOfVertexCallback(void *arguments) {}

// @verified - d
static void kmiDefaultEndOfYUVCallback(void *arguments) {}

// @verified - d
static void kmiDefaultWaitVsyncCallback(void *arguments) {}

// @verified - d
static void kmiDefaultFatalErrorCallback(void *arguments) {
    KMDWORD color;
    switch ((KMDWORD)arguments) {
    case 1:
        color = 0xff0000ff;
        break;
    case 2:
        color = 0xffff0000;
        break;
    case 3:
        color = 0xff00ff00;
        break;
    case 4:
        color = 0xffff00ff;
        break;
    }
    kmSetBorderColor(color | kmiBorderColor);
}

// @verified - d
static void kmiDefaultPALEXTCallback(void *arguments) {
    ((KMPALEXTARGUMENT *)arguments)->result = 1;
}

#endif
