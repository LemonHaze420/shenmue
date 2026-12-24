#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define TMU_TCNT0 (*(volatile KMDWORD *)0xffd8000c)
#define SB_ISTNRM (*(volatile KMDWORD *)0xa05f6900)
#define SB_ISTERR (*(volatile KMDWORD *)0xa05f6908)
#define PVR_REGISTER(offset) (*(volatile KMDWORD *)(0xa05f8000 + (offset)))

#define SERVE_INTERRUPT(status, mask, handler) \
    if ((status) & (mask)) { \
        result = handler(); \
        if (result) kmiFatalErrorEntry(result); \
    }

extern KMDWORD kmiSkipVSyncWait;
extern KMDWORD kmiRenderActive;
extern KMDWORD kmiRenderStarted;
extern KMDWORD kmiCurrentField;

extern int kmiExCallBackFunc(PKMCALLBACKFUNC function, void *arguments);
extern void kmiFatalErrorEntry(KMDWORD code);
extern int kmiDMAHazardReset(void);
extern void kmiCreateRegionArray(KMDWORD tilesX, KMDWORD tilesY, KMDWORD pass, KMDWORD passes, KMDWORD bank, KMDWORD order);
extern int kmiIsWaitingVSync(void);
extern void kmiFlipFrameBuffer(void);
extern int kmiStartVertexDMA(void);
extern int kmiHandlerDMA(void);
extern int kmiHandlerRender(void);
extern int kmiHandlerHBlank(void);
extern int kmiHandlerOpaque(void);
extern int kmiHandlerOpaqueModifier(void);
extern int kmiHandlerTranslucent(void);
extern int kmiHandlerTranslucentModifier(void);
extern int kmiHandlerPunchThrough(void);
extern int kmiHandlerYUV(void);
extern int kmiHandlerParameterOverflow(void);
extern int kmiHandlerObjectOverflow(void);
extern int kmiRegisterPhIntHandler(int (*handler)(void));

int kmiPVRInterrupt(void);

// @verified - d
void kmiInitInterrupt(void) {
    KMDWORD i;
    kmiRegisterPhIntHandler(kmiPVRInterrupt);
    kmiDeviceExtension.x1f0 = 0;
    kmiDeviceExtension.x2b4 = 0;
    kmiDeviceExtension.x37c = 0;
    kmiDeviceExtension.x380 = 0;
    kmiIntStatisticData.renderBusy = 0;
    kmiIntStatisticData.x4 = 0;
    kmiIntStatisticData.x8 = 0;
    kmiIntStatisticData.xc = 0;
    kmiIntStatisticData.objectOverflowPending = 0;
    kmiIntStatisticData.parameterOverflowPending = 0;
    kmiIntStatisticData.x18 = 0;
    kmiIntStatisticData.objectOverflowCount = 0;
    kmiIntStatisticData.parameterOverflowCount = 0;
    kmiRenderActive = 0;
    kmiSkipVSyncWait = 0;
    for (i = 0; i <= 4; ++i) kmiIntStatisticData.x2c[i] = 0;
}

// @verified - d
int kmiCheckRenderBusy(void) {
    KMDWORD count, frames;
    int busy = 0, i;
    if (kmiDeviceExtension.x380) return 1;
    if (kmiDeviceExtension.x37c) {
        frames = kmiIntStatisticData.x18;
        ++frames;
        kmiIntStatisticData.x18 = frames;
        if (frames > 16) {
            PVR_REGISTER(0x48) = kmiDeviceExtension.x2d0;
            PVR_REGISTER(0x4c) = kmiDeviceExtension.x2c8;
            PVR_REGISTER(0x68) = kmiDeviceExtension.x2b8;
            PVR_REGISTER(0x6c) = kmiDeviceExtension.x2bc;
            kmiDeviceExtension.x20c = 0;
            kmiIntStatisticData.x18 = 0;
        }
        return busy = 1;
    }
    for (i = 0; i < 4; ++i) {
        if ((int)kmiDeviceExtension.x350[i] >= 0 && (kmiDeviceExtension.x350[i] & 1) == 0) {
            if (kmiDeviceExtension.x228 == 0) {
                if (kmiDeviceExtension.x350[i] == 4) {
                    kmiDeviceExtension.x350[i] = 5;
                    if (kmiDeviceExtension.x20c) ++kmiIntStatisticData.x8;
                    do {
                        kmiDeviceExtension.x20c = 0;
                    } while (0);
                    PVR_REGISTER(8) = 2;
                    PVR_REGISTER(8) = 0;
                    continue;
                }
                busy = kmiSkipVSyncWait = 1;
            } else {
                do {
                    kmiSkipVSyncWait = 1;
                } while (0);
                busy = 1;
                if (kmiDeviceExtension.x350[i] == 4) {
                    count = kmiIntStatisticData.renderBusy;
                    ++count;
                    kmiIntStatisticData.renderBusy = count;
                    if (count > kmiDeviceExtension.x228) {
                        do {
                            ++kmiIntStatisticData.x8;
                        } while (0);
                        PVR_REGISTER(0x44) = kmiDeviceExtension.x2cc & ~1;
                        PVR_REGISTER(8) = 6;
                        PVR_REGISTER(8) = 0;
                        PVR_REGISTER(0x44) = kmiDeviceExtension.x2cc;
                        kmiCreateRegionArray(kmiDeviceExtension.x460, kmiDeviceExtension.x464, 0, 1, 0, ~kmiDeviceExtension.x6c & 1);
                        kmiCreateRegionArray(kmiDeviceExtension.x460, kmiDeviceExtension.x464, 0, 1, 1, ~kmiDeviceExtension.x6c & 1);
                        kmiDeviceExtension.x350[i] = 5;
                        kmiDeviceExtension.x20c = 0;
                        ++kmiRenderActive;
                        kmiIntStatisticData.renderBusy = 0;
                    }
                }
            }
            if (kmiDeviceExtension.x350[i] == 2) {
                count = kmiIntStatisticData.x4;
                ++count;
                kmiIntStatisticData.x4 = count;
                if (count > kmiDeviceExtension.x22c) {
                    do {
                        ++kmiIntStatisticData.xc;
                    } while (0);
                    do {
                        kmiDMAHazardReset();
                        kmiDeviceExtension.x350[i] = -1;
                        kmiDeviceExtension.x210 = 0;
                    } while (0);
                    kmiIntStatisticData.x4 = 0;
                }
            }
        }
    }
    busy |= kmiDeviceExtension.x20c;
    return busy;
}

// @verified - d
void kmiStartRender(void) {
    int i, bank;
    for (i = 0; i < 4; ++i) {
        if (kmiDeviceExtension.x350[i] == 3 && kmiDeviceExtension.x20c == 0) {
            bank = i & 1;
            if (kmiDeviceExtension.x1c4 & (bank + 1)) {
                kmiCreateRegionArray(kmiDeviceExtension.x460, kmiDeviceExtension.x464, 0, 1, bank, ~kmiDeviceExtension.x6c & 1);
                kmiDeviceExtension.x1c4 = ~(bank + 1) & kmiDeviceExtension.x1c4 & 3;
            }
            kmiDeviceExtension.x20c = 1;
            kmiDeviceExtension.x350[i] = 4;
            if (kmiDeviceExtension.x8 & 16) {
                PVR_REGISTER(8) = 2;
                PVR_REGISTER(8) = 0;
            }
            PVR_REGISTER(0x2c) = kmiDeviceExtension.region[bank].x0;
            PVR_REGISTER(0x20) = kmiDeviceExtension.region[bank].x14;
            if (kmiDeviceExtension.x38 != 1) {
                if ((kmiDeviceExtension.x24 & 1) == 0 && (kmiDeviceExtension.x24 & 0x2c) == 0x20) {
                    PVR_REGISTER(0x60) = kmiDeviceExtension.x338[kmiCurrentField];
                } else {
                    PVR_REGISTER(0x60) = kmiDeviceExtension.x338[bank];
                }
            }
            PVR_REGISTER(0x8c) = kmiDeviceExtension.x1b8;
            PVR_REGISTER(0x88) = kmiDeviceExtension.x1b4 & ~15;
            PVR_REGISTER(0x68) = kmiDeviceExtension.x2b8;
            PVR_REGISTER(0x6c) = kmiDeviceExtension.x2bc;
            PVR_REGISTER(0x4c) = kmiDeviceExtension.x2c8;
            PVR_REGISTER(0x48) = kmiDeviceExtension.x2d0;
            kmiIntStatisticData.renderBusy = 0;
            if ((kmiDeviceExtension.x24 & ~18) == 0x20) {
                if (kmiCurrentField == 0) PVR_REGISTER(0xf4) = kmiDeviceExtension.x304 | 0x20000;
                else PVR_REGISTER(0xf4) = kmiDeviceExtension.x304 | 0x60000;
            }
            kmiIntStatisticData.renderStart = TMU_TCNT0;
            kmiDeviceExtension.x364 = i;
            kmiRenderStarted = 1;
            PVR_REGISTER(0x14) = 0xffffffff;
            break;
        }
    }
}

// @verified - d
int kmiHandlerVBlank(void) {
    SB_ISTNRM = 8;
    kmiDeviceExtension.x2b4 |= 2;
    ++kmiDeviceExtension.x374;
    if (kmiIsWaitingVSync() == 0 && kmiCheckRenderBusy() == 0) {
        kmiFlipFrameBuffer();
        if (kmiStartVertexDMA() == 0) return 1;
        kmiStartRender();
        kmiDeviceExtension.x378 = 0;
    }
    return 0;
}

// @verified - d
int kmiHandlerStripOverrun(void) {
    SB_ISTERR = 2;
    if (kmiRenderStarted == 0) kmiDeviceExtension.x2b4 |= 16;
    kmiRenderStarted = 0;
    return 0;
}

// @verified - d
int kmiPVRInterrupt(void) {
    KMDWORD status;
    int i, result;
    status = SB_ISTNRM;
    SERVE_INTERRUPT(status, 8, kmiHandlerVBlank);
    SERVE_INTERRUPT(status, 0x20, kmiHandlerHBlank);
    SERVE_INTERRUPT(status, 4, kmiHandlerRender);
    SERVE_INTERRUPT(status, 0x80000, kmiHandlerDMA);
    SERVE_INTERRUPT(status, 0x40, kmiHandlerYUV);
    SERVE_INTERRUPT(status, 0x80, kmiHandlerOpaque);
    SERVE_INTERRUPT(status, 0x100, kmiHandlerOpaqueModifier);
    SERVE_INTERRUPT(status, 0x200, kmiHandlerTranslucent);
    SERVE_INTERRUPT(status, 0x400, kmiHandlerTranslucentModifier);
    SERVE_INTERRUPT(status, 0x200000, kmiHandlerPunchThrough);
    status = SB_ISTERR;
    SERVE_INTERRUPT(status, 4, kmiHandlerParameterOverflow);
    SERVE_INTERRUPT(status, 8, kmiHandlerObjectOverflow);
    SERVE_INTERRUPT(status, 2, kmiHandlerStripOverrun);
    for (i = 0; i < 10; ++i) {
        if (kmiDeviceExtension.x2b4 & (1 << i)) {
            kmiDeviceExtension.x2b4 &= ~(1 << i);
            kmiExCallBackFunc(kmiDeviceExtension.callback[i].function, kmiDeviceExtension.callback[i].arguments);
        }
    }
    return 0;
}

#endif
