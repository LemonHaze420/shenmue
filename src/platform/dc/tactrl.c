#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

extern int kmiCopyToPVRMemory(KMDWORD destination, const void *source, KMDWORD size);
extern void kmiInitializeDMA(void);

KMDWORD kmiObjectListSize[4] = {0, 8, 16, 32};

void kmiResetTA(void);

// @verified - d
KMDWORD kmiGetRegionObjectSize(KMDWORD tiles) {
    return (kmiObjectListSize[kmiDeviceExtension.x4b4] + kmiObjectListSize[kmiDeviceExtension.x4b8] + kmiObjectListSize[kmiDeviceExtension.x4bc] +
            kmiObjectListSize[kmiDeviceExtension.x4c0] + kmiObjectListSize[kmiDeviceExtension.x4c4]) * 4 * tiles;
}

// @verified - d
void kmiSetTARegisters(KMDWORD tilesX, KMDWORD tilesY, KMDWORD bank) {
    KMDWORD value;
    kmiWriteRegister(0x124, kmiDeviceExtension.region[bank].x8);
    kmiWriteRegister(0x12c, kmiDeviceExtension.region[bank].xc);
    kmiWriteRegister(0x128, kmiDeviceExtension.region[bank].x14);
    kmiWriteRegister(0x130, kmiDeviceExtension.region[bank].x18);
    value = ((tilesY - 1) << 16) - 1;
    value += tilesX;
    kmiWriteRegister(0x13c, value);
    value = (kmiDeviceExtension.x4b4 & 3) | ((kmiDeviceExtension.x4b8 & 3) << 4) | ((kmiDeviceExtension.x4bc & 3) << 8) | ((kmiDeviceExtension.x4c0 & 3) << 12);
    if (kmiDeviceExtension.x4 == 6) {
        value |= (kmiDeviceExtension.x4b0 & 1) << 20;
        value |= (kmiDeviceExtension.x4c4 & 3) << 16;
    } else {
        value |= (kmiDeviceExtension.x4b0 & 1) << 16;
    }
    kmiWriteRegister(0x140, value);
    kmiWriteRegister(0x144, 0x80000000);
}

// @verified - d
KMDWORD kmiCreateDummyTranslucentObject(KMDWORD address, KMDWORD base) {
    volatile KMDWORD *object = (volatile KMDWORD *)(address | 0xa5000000);
    object[0] = (((address - base) >> 2) + 2) | 0x80200000;
    object[1] = 0xf0000000;
    object += 2;
    object[0] = 0x800000;
    object[1] = 0x24900000;
    object[2] = 0;
    ((volatile KMFLOAT *)object)[3] = 0.0f;
    ((volatile KMFLOAT *)object)[4] = 0.0f;
    ((volatile KMFLOAT *)object)[5] = 1.0e-10f;
    object[6] = 0x80ff0000;
    ((volatile KMFLOAT *)object)[7] = 0.0f;
    ((volatile KMFLOAT *)object)[8] = 1280.0f;
    ((volatile KMFLOAT *)object)[9] = 1.0e-10f;
    object[10] = 0x8000ff00;
    ((volatile KMFLOAT *)object)[11] = 2560.0f;
    ((volatile KMFLOAT *)object)[12] = 0.0f;
    ((volatile KMFLOAT *)object)[13] = 1.0e-10f;
    object[14] = 0x800000ff;
    return address;
}

// @verified - d
void kmiCreateDummyRegionforAvoidCacheBug(KMDWORD address) {
    KMDWORD region[6];
    region[0] = 0x10000000;
    region[1] = 0x80000000;
    region[2] = 0x80000000;
    region[3] = 0x80000000;
    region[4] = 0x80000000;
    region[5] = 0x80000000;
    kmiCopyToPVRMemory(address, region, 24);
}

// @verified - d
void kmiInitializeTA(void) {
    kmiResetTA();
    kmiInitializeDMA();
    kmiDeviceExtension.x44c = 0x800000;
    kmiDeviceExtension.x454 = 0x600000;
    kmiDeviceExtension.x458 = kmiDeviceExtension.x454;
    kmiDeviceExtension.region[0].base = kmiDeviceExtension.x44c >> 1;
    kmiDeviceExtension.region[1].base = 0;
    kmiDeviceExtension.x4b0 = 1;
}

// @verified - d
void kmiResetTA(void) {
    kmiWriteRegister(8, 1);
    kmiWriteRegister(8, 0);
}

#endif
