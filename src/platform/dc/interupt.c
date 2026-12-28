#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define TMU_TCNT0 (*(volatile KMDWORD *)0xffd8000c)
#define DMAC_CHCR2 (*(volatile KMDWORD *)0xffa0002c)
#define SB_ISTNRM (*(volatile KMDWORD *)0xa05f6900)
#define SB_ISTERR (*(volatile KMDWORD *)0xa05f6908)
#define PVR_REGISTER(offset) (*(volatile KMDWORD *)(0xa05f8000 + (offset)))

extern int kmiExecuteDMAChain(void);
extern int kmiDMAtoTARequest(KMDWORD destination, KMDWORD source, KMDWORD size, KMDWORD flags, KMDWORD **request);
extern void kmiFatalErrorEntry(KMDWORD code);

KMDWORD kmiSkipVSyncWait;
KMDWORD kmiRenderActive;
KMDWORD kmiRenderStarted;
KMDWORD kmiCurrentField;

KMDWORD kmiSoftwareField = 1;

void kmiFinishVertexTransfer(void);
int kmiAdjustParameterBuffer(int mode);

// @verified - d
int kmiHandlerDMA(void) {
    DMAC_CHCR2 &= ~3;
    SB_ISTNRM = 0x80000;
    kmiExecuteDMAChain();
    return 0;
}

// @verified - d
int kmiHandlerRender(void) {
    SB_ISTNRM = 7;
    kmiDeviceExtension.x20c = 0;
    kmiIntStatisticData.renderBusy = 0;
    kmiIntStatisticData.renderTime = kmiIntStatisticData.renderStart - TMU_TCNT0;
    if (kmiDeviceExtension.x37c) {
        kmiDeviceExtension.x37c = 0;
        kmiIntStatisticData.x18 = 0;
        PVR_REGISTER(0x48) = kmiDeviceExtension.x2d0;
        PVR_REGISTER(0x4c) = kmiDeviceExtension.x2c8;
        PVR_REGISTER(0x68) = kmiDeviceExtension.x2b8;
        PVR_REGISTER(0x6c) = kmiDeviceExtension.x2bc;
    } else {
        kmiDeviceExtension.x350[kmiDeviceExtension.x364] = 5;
    }
    kmiDeviceExtension.x2b4 |= 1;
    kmiRenderActive = 0;
    return 0;
}

// @verified - d
int kmiHandlerHBlank(void) {
    SB_ISTNRM = 0x20;
    kmiDeviceExtension.x2b4 |= 4;
    return 0;
}

// @verified - d
int kmiHandlerOpaque(void) {
    SB_ISTNRM = 0x80;
    kmiDeviceExtension.x370 |= 1;
    if (kmiDeviceExtension.x36c == kmiDeviceExtension.x370) kmiFinishVertexTransfer();
    return 0;
}

// @verified - d
int kmiHandlerOpaqueModifier(void) {
    SB_ISTNRM = 0x100;
    kmiDeviceExtension.x370 |= 2;
    if (kmiDeviceExtension.x36c == kmiDeviceExtension.x370) kmiFinishVertexTransfer();
    return 0;
}

// @verified - d
int kmiHandlerTranslucent(void) {
    SB_ISTNRM = 0x200;
    kmiDeviceExtension.x370 |= 4;
    if (kmiDeviceExtension.x36c == kmiDeviceExtension.x370) kmiFinishVertexTransfer();
    return 0;
}

// @verified - d
int kmiHandlerTranslucentModifier(void) {
    SB_ISTNRM = 0x400;
    kmiDeviceExtension.x370 |= 8;
    if (kmiDeviceExtension.x36c == kmiDeviceExtension.x370) kmiFinishVertexTransfer();
    return 0;
}

// @verified - d
int kmiHandlerPunchThrough(void) {
    SB_ISTNRM = 0x200000;
    kmiDeviceExtension.x370 |= 0x10;
    if (kmiDeviceExtension.x36c == kmiDeviceExtension.x370) kmiFinishVertexTransfer();
    return 0;
}

// @verified - d
int kmiHandlerYUV(void) {
    SB_ISTNRM = 0x40;
    kmiDeviceExtension.x2b4 |= 0x40;
    return 0;
}

// @verified - d
int kmiIsWaitingVSync(void) {
    int waiting;
    if (kmiDeviceExtension.x8 & 2) {
        kmiCurrentField = (PVR_REGISTER(0x10c) >> 10) & 1;
    } else {
        kmiSoftwareField = (kmiSoftwareField + 1) & 1;
        kmiCurrentField = kmiSoftwareField;
    }
    if ((kmiDeviceExtension.x24 & 4) && kmiCurrentField == 1) {
        waiting = 1;
    } else if ((int)--kmiDeviceExtension.x1e4 >= 0) {
        if (kmiSkipVSyncWait) {
            kmiSkipVSyncWait = waiting = 0;
        } else {
            waiting = 1;
        }
    } else {
        kmiDeviceExtension.x1e4 = kmiDeviceExtension.x1e8;
        waiting = 0;
    }
    return waiting;
}

// @verified - d
void kmiFlipFrameBuffer(void) {
    int i;
    for (i = 0; i < 4; ++i) {
        if (kmiDeviceExtension.x350[i] == 5 || (int)kmiDeviceExtension.x350[i] == -3) {
            kmiDeviceExtension.x350[i] = 7;
            if ((kmiDeviceExtension.x24 & 1) == 0 && (kmiDeviceExtension.x24 & 0x2c) == 0x20) {
                PVR_REGISTER(0x50) = kmiDeviceExtension.x338[0] + kmiDeviceExtension.x21c;
                PVR_REGISTER(0x54) = kmiDeviceExtension.x338[1] + kmiDeviceExtension.x220;
            } else if (kmiDeviceExtension.x38 != 1) {
                PVR_REGISTER(0x50) = kmiDeviceExtension.x338[i & 1] + kmiDeviceExtension.x21c;
                PVR_REGISTER(0x54) = kmiDeviceExtension.x338[i & 1] + kmiDeviceExtension.x220;
            }
            if ((int)kmiDeviceExtension.x350[i] != -3 && kmiDeviceExtension.x2ac == 1) {
                PVR_REGISTER(0xe8) = kmiDeviceExtension.x308;
                PVR_REGISTER(0x44) = kmiDeviceExtension.x2cc;
                kmiDeviceExtension.x2ac = 0;
            }
            break;
        }
    }
}

// @verified - d
int kmiStartVertexDMA(void) {
    KMDWORD *request;
    int i, bank;
    for (i = 0; i < 4; ++i) {
        if (kmiDeviceExtension.x350[i] == 1 && kmiDeviceExtension.x210 == 0) {
            kmiDeviceExtension.x210 = 1;
            kmiDeviceExtension.x350[i] = 2;
            kmiDeviceExtension.x368 = i;
            bank = i & 1;
            kmiIntStatisticData.transferStart = TMU_TCNT0;
            PVR_REGISTER(8) = 1;
            PVR_REGISTER(8) = 0;
            PVR_REGISTER(0x124) = kmiDeviceExtension.region[bank].x8;
            PVR_REGISTER(0x12c) = kmiDeviceExtension.region[bank].xc;
            PVR_REGISTER(0x128) = kmiDeviceExtension.region[bank].x14;
            PVR_REGISTER(0x130) = kmiDeviceExtension.region[bank].x18;
            PVR_REGISTER(0x164) = kmiDeviceExtension.region[bank].x10;
            PVR_REGISTER(0x144) = 0x80000000;
            PVR_REGISTER(0x144);
            kmiDeviceExtension.x36c = 0;
            kmiDeviceExtension.x370 = 0;
            kmiIntStatisticData.x4 = 0;
            if (kmiDeviceExtension.x3d4[0][i]) {
                kmiDeviceExtension.x36c |= 1;
                if (kmiDMAtoTARequest(0x10000000, (KMDWORD)kmiDeviceExtension.x384[0][i], kmiDeviceExtension.x3d4[0][i] + 32, 16, &request) == 0x100) return 0;
            }
            if (kmiDeviceExtension.x3d4[1][i]) {
                kmiDeviceExtension.x36c |= 2;
                if (kmiDeviceExtension.x438 == 1) {
                    *kmiDeviceExtension.x43c = (*kmiDeviceExtension.x43c & 0xf0ffffff) | 0x1000000;
                    if (kmiDMAtoTARequest(0x10000000, (KMDWORD)kmiDeviceExtension.x43c, kmiDeviceExtension.x440, 16, &request) == 0x100) return 0;
                }
                if (kmiDMAtoTARequest(0x10000000, (KMDWORD)kmiDeviceExtension.x384[1][i], kmiDeviceExtension.x3d4[1][i] + 32, 16, &request) == 0x100) return 0;
            }
            if (kmiDeviceExtension.x3d4[2][i]) {
                kmiDeviceExtension.x36c |= 4;
                if (kmiDMAtoTARequest(0x10000000, (KMDWORD)kmiDeviceExtension.x384[2][i], kmiDeviceExtension.x3d4[2][i] + 32, 16, &request) == 0x100) return 0;
            }
            if (kmiDeviceExtension.x3d4[3][i]) {
                kmiDeviceExtension.x36c |= 8;
                if (kmiDeviceExtension.x438 == 1) {
                    *kmiDeviceExtension.x43c = (*kmiDeviceExtension.x43c & 0xf0ffffff) | 0x3000000;
                    if (kmiDMAtoTARequest(0x10000000, (KMDWORD)kmiDeviceExtension.x43c, kmiDeviceExtension.x440, 16, &request) == 0x100) return 0;
                }
                if (kmiDMAtoTARequest(0x10000000, (KMDWORD)kmiDeviceExtension.x384[3][i], kmiDeviceExtension.x3d4[3][i] + 32, 16, &request) == 0x100) return 0;
            }
            if (kmiDeviceExtension.x3d4[4][i]) {
                kmiDeviceExtension.x36c |= 0x10;
                if (kmiDMAtoTARequest(0x10000000, (KMDWORD)kmiDeviceExtension.x384[4][i], kmiDeviceExtension.x3d4[4][i] + 32, 16, &request) == 0x100) return 0;
            }
            break;
        }
    }
    return 1;
}

// @verified - d
void kmiFinishVertexTransfer(void) {
    if ((int)kmiDeviceExtension.x350[kmiDeviceExtension.x368] != -1) {
        KMDWORD end, i;
        KMDWORD *source;
        if (kmiDeviceExtension.x37c == 0) {
            kmiDeviceExtension.x2b4 |= 0x20;
            kmiDeviceExtension.x350[kmiDeviceExtension.x368] = 3;
        }
        if (kmiDeviceExtension.x8 & 1) {
            end = PVR_REGISTER(0x138);
        } else {
            end = kmiDeviceExtension.region[kmiDeviceExtension.x368 & 1].x18;
        }
        kmiIntStatisticData.parameterEnd[kmiDeviceExtension.x368 & 1] = PVR_REGISTER(0x138);
        kmiDeviceExtension.x1b8 = (kmiDeviceExtension.x1b0 & 0xff000000) |
                                  (((end - kmiDeviceExtension.region[kmiDeviceExtension.x368 & 1].x14) & 0x7ffffc) << 1);
        source = (KMDWORD *)kmiDeviceExtension.backGroundPlane;
        end += 0xa5000000;
        for (i = 0; i < 48; ++i) {
            *(volatile KMDWORD *)end = *source++;
            end += 4;
        }
    }
    kmiDeviceExtension.x210 = 0;
    kmiIntStatisticData.transferTime = kmiIntStatisticData.transferStart - TMU_TCNT0;
}

// @verified - d
int kmiAdjustParameterBuffer(int mode) {
    int i;
    switch (mode) {
    case 0:
        for (i = 0; i < 2; ++i) {
            if (kmiDeviceExtension.region[i].x18 + 0x2000 < kmiDeviceExtension.region[i].x8 - 0xc0) {
                kmiDeviceExtension.region[i].x18 += 0x2000;
                kmiDeviceExtension.region[i].xc = kmiDeviceExtension.region[i].x18 + 0xc0;
                kmiIntStatisticData.parameterOverflowPending = 0;
            } else if (kmiIntStatisticData.parameterOverflowPending) {
                kmiFatalErrorEntry(3);
            }
        }
        break;
    case 1:
        for (i = 0; i < 2; ++i) {
            if (kmiDeviceExtension.region[i].xc - 0x800 > kmiDeviceExtension.region[i].x14 + 0x140) {
                if (kmiIntStatisticData.parameterEnd[i] < kmiDeviceExtension.region[i].xc - 0x800) {
                    kmiDeviceExtension.region[i].xc -= 0x800;
                    kmiDeviceExtension.region[i].x18 = kmiDeviceExtension.region[i].xc - 0xc0;
                }
                kmiIntStatisticData.objectOverflowPending = 0;
            } else if (kmiIntStatisticData.objectOverflowPending > 10) {
                kmiFatalErrorEntry(3);
            }
        }
        break;
    }
    return 0;
}

// @verified - d
int kmiHandlerParameterOverflow(void) {
    SB_ISTERR = 4;
    ++kmiIntStatisticData.parameterOverflowCount;
    kmiDeviceExtension.x350[kmiDeviceExtension.x368] = -3;
    if (kmiDeviceExtension.x4b0 == 1) {
        ++kmiIntStatisticData.parameterOverflowPending;
        kmiAdjustParameterBuffer(0);
    }
    return 0;
}

// @verified - d
int kmiHandlerObjectOverflow(void) {
    SB_ISTERR = 8;
    ++kmiIntStatisticData.objectOverflowCount;
    if (kmiDeviceExtension.x4b0 == 1) {
        ++kmiIntStatisticData.objectOverflowPending;
        kmiAdjustParameterBuffer(1);
    }
    return 0;
}

#endif
