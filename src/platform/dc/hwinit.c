#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define SB_SBREV (*(volatile KMDWORD *)0xa05f689c)


// @verified - d
int kmiInitializeDevice(void) {
    KMDWORD blend = 0x0dd18957;
    KMDWORD id, revision, color, clear;
    int i;
    kmiDeviceExtension.x318 = 0;
    id = kmiReadRegister(0);
    revision = kmiReadRegister(4);
    kmiDeviceExtension.x4 = 5;
    if (id != 0x17fd11db) {
        kmiDeviceExtension.x4 = 5;
    } else if (revision == 1) {
        kmiDeviceExtension.x4 = 5;
    } else if (revision > 16) {
        kmiDeviceExtension.x4 = 6;
        kmiDeviceExtension.x318 = 0x800408;
        blend = 0x15d1c951;
    }
    switch (SB_SBREV) {
    case 0:
        kmiDeviceExtension.x8 = 0;
        color = 0;
        break;
    case 1:
        kmiDeviceExtension.x8 = 1;
        color = 0;
        break;
    case 2:
        kmiDeviceExtension.x8 = 3;
        color = 0x101;
        break;
    case 4:
    case 5:
    case 6:
        kmiDeviceExtension.x8 = 0x7f;
        color = 0x10101;
        break;
    case 8:
        kmiDeviceExtension.x8 = 0x1f;
        color = 0x101;
        break;
    case 9:
        kmiDeviceExtension.x8 = 0xf;
        color = 0x101;
        break;
    default:
        kmiDeviceExtension.x8 = 0x8f;
        color = 0x101;
        break;
    }
    kmiWriteRegister(0xa8, blend);
    kmiWriteRegister(0xa0, 0x20);
    kmiWriteRegister(8, 0);
    kmiWriteRegister(0xe4, 3);
    kmiWriteRegister(0x48, 9);
    if (kmiDeviceExtension.x20 & 1) {
        kmiVerifyWriteRegister(0x44, 0x800000);
    } else {
        kmiVerifyWriteRegister(0x44, 0);
    }
    kmiWriteRegister(0x5c, 0);
    kmiWriteRegister(0x68, 0x2800000);
    kmiWriteRegister(0x6c, 0x1e00000);
    if (kmiDeviceExtension.x4 == 6) {
        kmiWriteRegister(0x110, 0x93f39);
        kmiWriteRegister(0x98, kmiDeviceExtension.x318);
    } else {
        kmiWriteRegister(0x110, 0x92039);
    }
    kmiWriteRegister(0x4c, 0xa0);
    kmiWriteRegister(0x74, 0);
    kmiWriteRegister(0x78, 0x3f800000);
    kmiWriteRegister(0x84, 0);
    kmiWriteRegister(0x30, color);
    kmiWriteRegister(0xb0, 0x7f7f7f);
    kmiWriteRegister(0xb4, 0x7f7f7f);
    kmiWriteRegister(0xc0, 0);
    kmiWriteRegister(0xbc, 0xffffffff);
    kmiWriteRegister(0x80, 7);
    kmiWriteRegister(0x88, 0x3727c5a0);
    kmiWriteRegister(0x8c, 0x1203000);
    kmiWriteRegister(0x74, 1);
    if (kmiDeviceExtension.x4 != 6) {
        for (;;) {
        }
    }
    if (kmiDeviceExtension.x4 == 6) {
        kmiWriteRegister(0x7c, 0x27df77);
    } else {
        kmiWriteRegister(0x7c, 0x7df77);
    }
    clear = 0;
    for (i = 0; i < 0x200000; ++i) kmiMemCopy4((void *)(i * 4 + 0xa5000000), &clear, 4);
    return 1;
}

// @verified - d
void kmiInitializeFog(void) {
    int i;
    kmiWriteRegister(0xb8, 0xff07);
    kmiWriteRegister(0xb4, 0x7f7f7f);
    kmiWriteRegister(0xb0, 0x7f7f7f);
    for (i = 0; i < 128; ++i) {
        KMDWORD density = (((254 - i) & 0xff) | (((255 - i) & 0xff) << 8)) & 0xffff;
        kmiWriteRegister(i * 4 + 0x200, density);
    }
}

// @verified - d
void kmiUnloadDevice(void) {
}

#endif
