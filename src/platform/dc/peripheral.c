#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "peripheral.h"
#include "platform/dc/sh4_interrupt.h"

#include <sg_lcd.h>
#include <string.h>

extern unsigned char kdDevices[24][24];
extern Sint32 kdChains[];

typedef union {
    Uint32 words[14];
    struct {
        Uint32 sent;
        Uint32 received;
        Uint32 vblank;
        Uint32 dmaComplete;
        Uint32 sendFailed;
        Uint32 receiveFailed;
        Uint32 vblankOver;
        Uint32 errors[4];
        Uint16 sendLine[2];
        Uint16 receiveLine[2];
        Uint16 overruns[2];
    } stats;
} KdSystemInfo;
extern KdSystemInfo kdSystemInfo;
extern long syChainDeleteHandler(long chain);
extern Sint32 mpdrv_exit(void);

const unsigned char *kdGetDevice(unsigned port) {
    return kdDevices[port];
}

void kdExitSystem(void) {
    Uint32 mask = interruptMask();

    writeStatusRegister(readStatusRegister() | 0xf0);
    *(volatile Uint32 *)0xa05f6920 &= ~0x3000;
    syChainDeleteHandler(kdChains[3]);
    syChainDeleteHandler(kdChains[4]);
    syChainDeleteHandler(kdChains[2]);
    syChainDeleteHandler(kdChains[1]);
    mpdrv_exit();
    memset(kdDevices, 0, sizeof(kdDevices));
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
}

extern const PDS_PERIPHERALINFO *mpdrv_get_deviceinfo(Uint32 port);
extern Uint32 mpdrv_get_portstatus(Uint32 port);
extern Sint32 mpdrv_stat(Uint32 port, Sint32 request);
extern Sint32 mpdrv_ischanged(Uint32 port);
extern Sint32 mpdrv_recognize(Uint32 port);

// @verified - d
const PDS_PERIPHERALINFO *kdGetDeviceInfo(Uint32 port) {
    return mpdrv_get_deviceinfo(port);
}

// @verified - d
unsigned kdGetPortStatus(unsigned port) {
    return mpdrv_get_portstatus(port);
}

// @verified - d
Sint32 kdGetStatus(Uint32 port, Sint32 request) {
    return mpdrv_stat(port, request);
}

// @verified - d
Sint32 kdIsChanged(Uint32 port) {
    return mpdrv_ischanged(port);
}

// @verified - d
Sint32 kdRecognizeChanged(Uint32 port) {
    return mpdrv_recognize(port);
}

extern void mpdrv_nopcount(Sint32 value);
extern void mpdrv_timeout(Sint32 value);
extern void mpdrv_dreqcount(Sint32 value);
extern void mpdrv_speed(Sint32 value);
extern void mpdrv_debugmode(Sint32 value);
extern void mpdrv_swapmode(Sint32 value);
extern void mpdrv_optimize(Sint32 value);
extern void mpdrv_rootplay(Sint32 value);
extern void mpdrv_gunmode(Sint32 value);
extern void mpdrv_autoflash(Sint32 value);
extern Sint32 mpdrv_get_nopcount(void);
extern Sint32 mpdrv_get_timeout(void);
extern Sint32 mpdrv_get_dreqcount(void);
extern Sint32 mpdrv_get_speed(void);
extern Sint32 mpdrv_get_debugmode(void);
extern Sint32 mpdrv_get_swapmode(void);
extern Sint32 mpdrv_get_optimize(void);
extern Sint32 mpdrv_get_rootplay(void);
extern Sint32 mpdrv_get_gunmode(void);
extern Sint32 mpdrv_get_autoflash(void);

// @verified - d
Sint32 kdSetDriverMode(Uint32 mode, Sint32 value) {
    switch (mode) {
    case KD_NOPCOUNT: mpdrv_nopcount(value); break;
    case KD_TIMEOUT: mpdrv_timeout(value); break;
    case KD_DREQCOUNT: mpdrv_dreqcount(value); break;
    case KD_SPEED: mpdrv_speed(value); break;
    case KD_DEBUGMODE: mpdrv_debugmode(value); break;
    case KD_SWAPMODE: mpdrv_swapmode(value); break;
    case KD_OPTIMIZE: mpdrv_optimize(value); break;
    case KD_ROOTPLAY: mpdrv_rootplay(value); break;
    case KD_GUNMODE: mpdrv_gunmode(value); break;
    case KD_AUTOFLASH: mpdrv_autoflash(value); break;
    default: return -1;
    }
    return 0;
}

// @verified - d
Sint32 kdGetDriverMode(Uint32 mode) {
    switch (mode) {
    case KD_NOPCOUNT: return mpdrv_get_nopcount();
    case KD_TIMEOUT: return mpdrv_get_timeout();
    case KD_DREQCOUNT: return mpdrv_get_dreqcount();
    case KD_SPEED: return mpdrv_get_speed();
    case KD_DEBUGMODE: return mpdrv_get_debugmode();
    case KD_SWAPMODE: return mpdrv_get_swapmode();
    case KD_OPTIMIZE: return mpdrv_get_optimize();
    case KD_ROOTPLAY: return mpdrv_get_rootplay();
    case KD_GUNMODE: return mpdrv_get_gunmode();
    case KD_AUTOFLASH: return mpdrv_get_autoflash();
    default: return -1;
    }
}

// @verified - d
const void *kdGetSystemInfo(void) {
    return &kdSystemInfo;
}

typedef struct {
    Uint8 state[0xfb0];
    Uint8 gunPorts;
    Uint8 reserved[11];
    Uint32 flashColour;
    Uint32 callbackBank;
    Uint8 transfer[0x124];
    Uint32 pollDriver;
} MapleDriver;

extern MapleDriver *mpdrvState;

typedef void (*KdHandler)(void);

extern long syChainAddHandler(short code, void (*handler)(void *), unsigned long priority, void *arg);
extern const Uint32 kdgChLevel[];
extern KdHandler kdgHandler[32];
typedef struct {
    Uint32 port;
    Sint32 request;
    void (*function)(Uint32 port, Sint32 request, const Uint8 *device, const PDS_PERIPHERALINFO *info);
} KdCallback;
extern KdCallback kdCallbacks[48];
extern Sint32 kdgDmaType;
extern Uint32 kdgDmaCount;
extern Uint32 kdgSendIndex;
extern Sint32 kdgGunLatchedPort;
extern Uint32 kdgGunReqPort;
extern Uint32 kdgGunReadPort;
extern Uint32 kdgFlashFlag;
extern Uint32 kdgBorder;
extern void (*kdgErrFunc)(Sint32 source, Sint32 error, Uint32 frame, Uint32 info);
extern Uint32 kdgFlashCount;
extern void kdExecGun(void);
extern void kdDmaEndHandler1(void *arg);
extern void kdVbOverHandler(void *arg);
extern Sint32 kdSendFrame(void);
Sint32 kdRecvFrame(void);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern Uint32 kdgSendTimeout;
extern Uint32 kdgTimeoutCount;
#endif
extern volatile Uint8 *mpSemaphoreAddress;

void kdVbInHandler(void *arg) {
    kdSystemInfo.stats.vblank++;
    kdSendFrame();
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (kdgSendTimeout > 60) {
        mpdrvState->callbackBank = 0;
        *mpSemaphoreAddress = 0;
        kdRecvFrame();
        kdgSendTimeout = 0;
        kdgTimeoutCount++;
    }
#endif
}

void kdDmaEndHandler0(void *arg) {
    int i;

    writeStatusRegister(readStatusRegister() | 0xf0);
    if (!kdgDmaType) {
        kdSystemInfo.stats.dmaComplete++;
        kdRecvFrame();
        kdExecGun();
        for (i = 0; i < 32; i++)
            if (kdgHandler[i])
                kdgHandler[i]();
    } else {
        kdgDmaType = 0;
        kdgDmaCount++;
    }
}

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void kdPollFrame(void) {
    kdDmaEndHandler0((void *)1);
    kdVbInHandler((void *)1);
}
#endif

void kdInitInterrupts(void) {
    kdChains[0] = syChainAddHandler(0x900, kdVbInHandler, kdgChLevel[0], 0);
    kdChains[1] = syChainAddHandler(0xa00, kdDmaEndHandler0, kdgChLevel[1], 0);
    kdChains[2] = syChainAddHandler(0xa00, kdDmaEndHandler1, kdgChLevel[2], 0);
    kdChains[3] = syChainAddHandler(0xa20, kdVbOverHandler, kdgChLevel[3], 0);
    kdgErrFunc = 0;
    kdgSendIndex = 0;
    kdgBorder = 0;
    kdgFlashFlag = 0;
    kdgGunReadPort = 0;
    kdgGunReqPort = 0;
    kdgGunLatchedPort = -1;
    kdgFlashCount = 0;
    kdgDmaType = 0;
    kdgDmaCount = 0;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    kdgSendTimeout = 0;
    kdgTimeoutCount = 0;
#endif
    kdSystemInfo.words[0] = 0;
    kdSystemInfo.words[1] = 0;
    kdSystemInfo.words[2] = 0;
    kdSystemInfo.words[3] = 0;
    kdSystemInfo.words[4] = 0;
    kdSystemInfo.words[5] = 0;
    kdSystemInfo.words[6] = 0;
    kdSystemInfo.words[7] = 0;
    kdSystemInfo.words[8] = 0;
    kdSystemInfo.words[9] = 0;
    kdSystemInfo.words[10] = 0;
    kdSystemInfo.words[11] = 0;
    kdSystemInfo.words[12] = 0;
    kdSystemInfo.words[13] = 0;
    memset(kdDevices, 0, sizeof(kdDevices));
    memset(kdCallbacks, 0, sizeof(kdCallbacks));
    memset(kdgHandler, 0, sizeof(kdgHandler));
}

extern Sint32 kdgInitialized;
extern Uint32 kdgGunPosition[2];
extern Sint32 mpdrv_frame_send(void);
extern void kdCopyDevices(void);

#define KD_IRQ_STATUS (*(volatile Uint32 *)0xa05f6908)
#define KD_LATCH (*(volatile Uint32 *)0xa05f80c4)
#define KD_VIDEO_BORDER (*(volatile Uint32 *)0xa05f8040)
#define KD_VIDEO_CONTROL (*(volatile Uint32 *)0xa05f80e8)
#define KD_VIDEO_SCAN (*(volatile Uint32 *)0xa05f810c)
#define KD_VIDEO_LINES (*(volatile Uint32 *)0xa05f80dc)

extern Sint32 mpdrv_init(void *send, Uint32 sendSize, void *receive, Uint32 receiveSize);
extern Sint32 mpdrv_init_ex(Sint32 *map, void **receive, void *send, Sint32 count);

// @verified - d
Sint32 kdInitSystem(void *receive, void *send) {
    Sint32 result;
    Uint32 mask = interruptMask();

    writeStatusRegister(readStatusRegister() | 0xf0);
    mpSemaphoreAddress = (volatile Uint8 *)((Uint32)mpSemaphoreAddress | 0xa0000000);
    kdInitInterrupts();
    result = mpdrv_init(send, 0xc000, receive, 0xc000);
    kdCopyDevices();
    kdgInitialized = 1;
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    return result;
}

// @verified - d
Sint32 kdInitSystemEx(Sint32 *map, void **receive, void *send, Sint32 count) {
    Sint32 result;
    Uint32 mask = interruptMask();

    writeStatusRegister(readStatusRegister() | 0xf0);
    mpSemaphoreAddress = (volatile Uint8 *)((Uint32)mpSemaphoreAddress | 0xa0000000);
    kdInitInterrupts();
    result = mpdrv_init_ex(map, receive, send, count);
    kdCopyDevices();
    kdgInitialized = 1;
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    return result;
}

typedef struct {
    Uint8 state[4];
    Uint8 code;
    Uint8 reserved[3];
    const Uint8 *data;
} KdDevice;

extern const Uint8 kdgGunPortTable[4];
extern Uint8 kdgGunTrigger[4];
extern Uint8 kdgGunLastTrigger[4];

// @verified - d
Sint32 kdScanGunTrigger(void) {
    int ports = mpdrvState->gunPorts;
    int gun;

    for (gun = 0; gun < 4; gun++) {
        if ((ports >> gun) & 1) {
            Uint32 port = kdgGunPortTable[gun];
            const KdDevice *device = (const KdDevice *)kdGetDevice(port);
            const PDS_PERIPHERALINFO *info = kdGetDeviceInfo(port);
            Uint8 changed;

            kdgGunLastTrigger[gun] = kdgGunTrigger[gun];
            if ((info->type & PDD_DEVTYPE_LIGHTGUN) && !device->state[2] && device->code == 8) {
                kdgGunTrigger[gun] = device->data[8] & 4;
                changed = kdgGunTrigger[gun] ^ kdgGunLastTrigger[gun];
                if (!kdgGunTrigger[gun] && changed)
                    return gun + 1;
            }
        }
    }
    return 0;
}

extern Sint32 mpdrv_frame_lock(void);
extern void mpdrv_frame_receive(void);
extern void mpdrv_frame_unlock(void);
extern Sint32 (*kdgGunCallback)(void);

// @verified - d
Sint32 kdRecvFrame(void) {
    Sint32 result;
    Uint32 mask = interruptMask();
    int i;
    KdCallback *callback;

    writeStatusRegister(readStatusRegister() | 0xf0);
    result = mpdrv_frame_lock();
    if (result == -2) {
        mpdrvState->pollDriver = 1;
        writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
        return result;
    }
    if (result >= 0) {
        mpdrv_frame_receive();
        kdSystemInfo.stats.receiveLine[kdgSendIndex] =
            (KD_VIDEO_SCAN & 0x3ff) + kdSystemInfo.stats.overruns[kdgSendIndex] * (KD_VIDEO_LINES & 0x3ff);
        kdCopyDevices();
        mpdrv_frame_unlock();
        if (mpdrv_get_gunmode()) {
            if (!kdgGunCallback || kdgGunCallback())
                kdgGunReadPort = kdScanGunTrigger();
            if (mpdrvState->flashColour && kdgGunReadPort) {
                kdgBorder = KD_VIDEO_BORDER;
                KD_VIDEO_BORDER = mpdrvState->flashColour;
                KD_VIDEO_CONTROL |= 8;
                kdgFlashFlag = 1;
                kdgFlashCount++;
            }
        }
        callback = kdCallbacks;
        for (i = 0; i < 48; i++, callback++) {
            if (callback->function && kdGetStatus(callback->port, callback->request)) {
                void (*function)(Uint32, Sint32, const Uint8 *, const PDS_PERIPHERALINFO *) = callback->function;
                Uint32 port;
                Sint32 request;
                const Uint8 *device;

                callback->function = 0;
                port = callback->port;
                request = callback->request;
                device = kdGetDevice(port);
                function(port, request, device, kdGetDeviceInfo(callback->port));
            }
        }
        mpdrvState->pollDriver = 0;
        kdgSendIndex ^= 1;
        kdSystemInfo.stats.received++;
    } else if (kdgErrFunc) {
        kdgErrFunc(2, -8, kdSystemInfo.stats.vblank, result);
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    return result;
}

Sint32 kdSendFrame(void) {
    Sint32 result;

    if (!kdgInitialized)
        return 0;
    kdgGunLatchedPort = kdgGunReqPort - 1;
    kdgGunReqPort = 0;
    if (kdgGunReadPort) {
        kdgGunPosition[0] = KD_LATCH & 0x3ff;
        kdgGunPosition[1] = ((Sint32)KD_LATCH >> 16) & 0x3ff;
    }
    kdgGunReadPort = 0;
    if (kdgFlashFlag) {
        KD_VIDEO_BORDER = kdgBorder;
        KD_VIDEO_CONTROL &= ~8;
        kdgFlashFlag = 0;
    }

    if (KD_IRQ_STATUS & 0xf00) {
        if (KD_IRQ_STATUS & 0x800) {
            kdSystemInfo.stats.errors[0]++;
            if (kdgErrFunc)
                kdgErrFunc(1, -2, kdSystemInfo.stats.vblank, KD_IRQ_STATUS);
        }
        if (KD_IRQ_STATUS & 0x400) {
            kdSystemInfo.stats.errors[1]++;
            if (kdgErrFunc)
                kdgErrFunc(1, -3, kdSystemInfo.stats.vblank, KD_IRQ_STATUS);
        }
        if (KD_IRQ_STATUS & 0x200) {
            kdSystemInfo.stats.errors[2]++;
            if (kdgErrFunc)
                kdgErrFunc(1, -4, kdSystemInfo.stats.vblank, KD_IRQ_STATUS);
        }
        if (KD_IRQ_STATUS & 0x100) {
            kdSystemInfo.stats.errors[3]++;
            if (kdgErrFunc)
                kdgErrFunc(1, -5, kdSystemInfo.stats.vblank, KD_IRQ_STATUS);
        }
        KD_IRQ_STATUS = 0xf00;
        kdRecvFrame();
        result = mpdrv_frame_send();
        if (result >= 0)
            kdCopyDevices();
        else if (kdgErrFunc)
            kdgErrFunc(1, -6, kdSystemInfo.stats.vblank, result);
    } else {
        result = mpdrv_frame_send();
        if (result >= 0) {
            kdgDmaType = 0;
            kdSystemInfo.stats.overruns[kdgSendIndex] = 0;
            kdSystemInfo.stats.sendLine[kdgSendIndex] = KD_VIDEO_SCAN & 0x3ff;
            kdCopyDevices();
            kdSystemInfo.stats.sent++;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            kdgSendTimeout = 0;
#endif
        } else {
            kdRecvFrame();
            kdSystemInfo.stats.sendFailed++;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            kdgSendTimeout++;
#endif
            if (kdgErrFunc)
                kdgErrFunc(1, -7, kdSystemInfo.stats.vblank, result);
        }
    }
    return result;
}

extern Sint32 mpdrv_set_arctrl(Uint32 port, Uint32 control);
extern Sint32 mpdrv_set_ft4ctrl(Uint32 port, Uint32 control);
extern Sint32 mpdrv_set_setcond(Uint32 port, Uint32 function, const void *data, Uint32 words);
extern Sint32 mpdrv_set_transagain(Uint32 port);
extern Sint32 mpdrv_set_hreset(Uint32 port);
extern void mpdrv_get_version(Uint32 *major, Uint32 *minor);

static __inline__ Sint32 kdPollRequest(Sint32 request) {
    if (mpdrvState->pollDriver)
        kdRecvFrame();
    return request;
}

extern Sint32 mpdrv_set_dreq(Uint32 port);
extern Sint32 mpdrv_set_allstatreq(Uint32 port);
extern Sint32 mpdrv_set_dreset(Uint32 port);
extern Sint32 mpdrv_set_dkill(Uint32 port);
extern Sint32 mpdrv_set_getcond(Uint32 port, Uint32 function);
extern Sint32 mpdrv_set_bread(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block);
extern Sint32 mpdrv_set_getminfo(Uint32 port, Uint32 function, Uint32 unit);
extern Sint32 mpdrv_set_bwrite(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block, const void *data, Uint32 words);

// @verified - d
Sint32 kdSetDeviceRequest(Uint32 port) {
    return kdPollRequest(mpdrv_set_dreq(port));
}

// @verified - d
Sint32 kdSetAllStatusRequest(Uint32 port) {
    return kdPollRequest(mpdrv_set_allstatreq(port));
}

// @verified - d
Sint32 kdSetDeviceReset(Uint32 port) {
    return kdPollRequest(mpdrv_set_dreset(port));
}

// @verified - d
Sint32 kdSetDeviceKill(Uint32 port) {
    return kdPollRequest(mpdrv_set_dkill(port));
}

// @verified - d
Sint32 kdSetGetCondition(Uint32 port, Uint32 function) {
    return kdPollRequest(mpdrv_set_getcond(port, function));
}

// @verified - d
Sint32 kdSetGetMediaInfo(Uint32 port, Uint32 function, Uint32 unit) {
    return kdPollRequest(mpdrv_set_getminfo(port, function, unit));
}

// @verified - d
Sint32 kdSetBlockRead(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block) {
    Sint32 request = mpdrv_set_bread(port, function, unit, phase, block);

    if (mpdrvState->pollDriver)
        kdRecvFrame();
    return request;
}

// @verified - d
Sint32 kdSetBlockWrite(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block, const void *data, Uint32 words) {
    Sint32 request = mpdrv_set_bwrite(port, function, unit, phase, block, data, words);

    if (mpdrvState->pollDriver)
        kdRecvFrame();
    return request;
}

Sint32 kdSetARControl(Uint32 port, Uint32 control) {
    return kdPollRequest(mpdrv_set_arctrl(port, control));
}

Sint32 kdSetFT4Control(Uint32 port, Uint32 control) {
    return kdPollRequest(mpdrv_set_ft4ctrl(port, control));
}

Sint32 kdSetSetCondition(Uint32 port, Uint32 function, const void *data, Uint32 words) {
    return kdPollRequest(mpdrv_set_setcond(port, function, data, words));
}

Sint32 kdSetTransmitAgain(Uint32 port) {
    return kdPollRequest(mpdrv_set_transagain(port));
}

Sint32 kdSetResetPattern(Uint32 port) {
    return kdPollRequest(mpdrv_set_hreset(port));
}

void kdGetVersion(Uint32 *major, Uint32 *minor) {
    mpdrv_get_version(major, minor);
}

// @verified - d
const Uint8 *kdFunctionData(const PDS_PERIPHERALINFO *device, Uint32 function) {
    int bit;
    Uint32 mask;
    int index = 0;
    const Uint32 *data = &device->reserved[0];
    Uint32 type = device->type;

    for (bit = 0, mask = 0x80000000; bit < 32; bit++, mask >>= 1) {
        if (type & mask) {
            if (function == mask)
                return (const Uint8 *)data;
            index++;
            data = &device->reserved[index];
        }
    }
    return 0;
}

static __inline__ Sint32 kdGetFunctionWord(Uint32 *info, const PDS_PERIPHERALINFO *device, Uint32 function) {
    const Uint8 *data = kdFunctionData(device, function);

    if (data) {
        *info = ((Uint32)data[0] << 24) | ((Uint32)data[1] << 16) | ((Uint32)data[2] << 8) | data[3];
        return 0;
    }
    return -1;
}

// @verified - d
Sint32 kdDevGetControllerInfo(Uint32 *info, const PDS_PERIPHERALINFO *device) {
    return kdGetFunctionWord(info, device, 1);
}

Sint32 kdDevGetSIPInfo(Uint32 *info, const PDS_PERIPHERALINFO *device) {
    return kdGetFunctionWord(info, device, 16);
}

typedef struct {
    Uint16 partitions;
    Uint16 blockSize;
    Uint16 writeAccesses;
    Uint8 orientation;
    Uint8 monochrome;
} KdLcdInfo;

// @verified - d
Sint32 kdDevGetLCDInfo(KdLcdInfo *info, const PDS_PERIPHERALINFO *device) {
    const Uint8 *data = kdFunctionData(device, 4);

    if (!data)
        return -1;
    info->partitions = data[0] + 1;
    info->blockSize = (data[1] + 1) * 32;
    info->writeAccesses = data[2] >> 4;
    info->orientation = (data[3] >> 6) & 3;
    info->monochrome = (data[3] >> 5) & 1;
    return 0;
}

// @verified - d
Sint32 kdDevGetTimerInfo(Uint8 *info, const PDS_PERIPHERALINFO *device) {
    const Uint8 *data = kdFunctionData(device, 8);

    if (!data)
        return -1;
    info[0] = data[0];
    info[1] = data[1];
    info[2] = data[2];
    info[3] = data[3];
    return 0;
}

// @verified - d
Sint32 kdDevGetGunInfo(Uint32 *info, const PDS_PERIPHERALINFO *device) {
    return kdGetFunctionWord(info, device, 32);
}

// @verified - d
Sint32 kdDevGetVibrationInfo(Uint32 *info, const PDS_PERIPHERALINFO *device) {
    const Uint8 *data = kdFunctionData(device, 0x100);

    if (!data)
        return -1;
    info[0] = data[0];
    info[1] = data[1];
    return 0;
}

// @verified - d
void kdGetGunPosition(Sint32 *x, Sint32 *y) {
    *x = kdgGunPosition[0];
    *y = kdgGunPosition[1];
}

// @verified - d
Sint32 kdGetGunLatchedPort(void) {
    return kdgGunLatchedPort;
}

// @verified - d
void kdSetGunTrigger(Uint32 port) {
    kdgGunReadPort = port + 1;
}

// @verified - d
void kdSetGunCallback(Sint32 (*callback)(void)) {
    kdgGunCallback = callback;
}

// @verified - d
void kdSetHandler(Sint32 index, void (*handler)(void)) {
    if ((Uint32)index >= 32)
        return;
    kdgHandler[index] = handler;
}

extern const Uint8 pdgLcdNo[];
Uint32 pdgVmsWork[8][48];
Uint8 pdgLeftTrigger[24], pdgRightTrigger[24];

extern void pdVmsLcdBlt(void *dst, const void *src, Uint32 flag);

Sint32 pdVmsLcdWrite(Uint32 port, void *data, Uint32 flag) {
    Uint32 *work;
    Uint32 words;

    if (!pdVmsLcdIsReady(port))
        return PDD_LCDERR_NO_LCD;
    work = pdgVmsWork[pdgLcdNo[port]];
    pdVmsLcdBlt(work, data, flag);
    words = sizeof(pdgVmsWork[0]) / sizeof(Uint32);
    if (kdSetBlockWrite(port, PDD_DEVTYPE_LCD, 0, 0, 0, work, words) < 0)
        return PDD_LCDERR_BUSY;
    return PDD_LCDERR_OK;
}

Sint32 pdVmsLcdWrite1(Uint32 port, void *data) {
    Uint32 words;

    if (!pdVmsLcdIsReady(port))
        return PDD_LCDERR_NO_LCD;
    words = sizeof(pdgVmsWork[0]) / sizeof(Uint32);
    if (kdSetBlockWrite(port, PDD_DEVTYPE_LCD, 0, 0, 0, data, words) < 0)
        return PDD_LCDERR_BUSY;
    return PDD_LCDERR_OK;
}

Sint32 pdVmsLcdIsReady(Uint32 port) {
    KdLcdInfo info;
    const PDS_PERIPHERALINFO *device = kdGetDeviceInfo(port);

    if (kdDevGetLCDInfo(&info, device) < 0)
        return 0;
    if (device->type != (PDD_DEVTYPE_STORAGE | PDD_DEVTYPE_LCD | PDD_DEVTYPE_TIMER))
        return 0;
    if (info.partitions != 1)
        return 0;
    if (info.blockSize != 192)
        return 0;
    if (info.writeAccesses != 1)
        return 0;
    if (info.orientation)
        return 0;
    if (info.monochrome)
        return 0;
    return 1;
}

extern void pdVmsLcdBltAsmFlipH(void *dst, const void *src);
extern void pdVmsLcdBltAsmFlipV(void *dst, const void *src);
extern void pdVmsLcdBltAsmFlipHV(void *dst, const void *src);
extern void pdVmsLcdBltAsm(void *dst, const void *src);

void pdVmsLcdBlt(void *dst, const void *src, Uint32 flag) {
    switch (flag) {
    case PDD_LCD_FLAG_HFLIP: pdVmsLcdBltAsmFlipH(dst, src); break;
    case PDD_LCD_FLAG_VFLIP: pdVmsLcdBltAsmFlipV(dst, src); break;
    case PDD_LCD_FLAG_HVFLIP: pdVmsLcdBltAsmFlipHV(dst, src); break;
    default: pdVmsLcdBltAsm(dst, src); break;
    }
}

typedef struct {
    Uint32 header;
    Uint8 code;
    Uint8 reserved[3];
    const Uint8 *data;
} KdResponse;

typedef struct {
    Uint16 year;
    Uint8 month;
    Uint8 day;
    Uint8 hour;
    Uint8 minute;
    Uint8 second;
    Uint8 weekday;
} PdTime;

typedef void (*PdTimerCallback)(Sint32 result, Uint32 param);

typedef struct {
    PdTime *time;
    Uint32 param;
    PdTimerCallback callback;
} PdTimer;

extern PdTimer pdgTmr[];
extern const Uint8 pdgTmrNo[];

enum {
    TIMER_NOT_READY = -2,
    TIMER_INVALID = -3
};

Sint32 pdTmrIsReady(Uint32 port) {
    Uint8 info[4];
    if (kdDevGetTimerInfo(info, kdGetDeviceInfo(port)) < 0)
        return 0;
    return 1;
}

void pdTmrSetTimeCallback(Uint32 port, Sint32 request, const KdResponse *response, const Uint32 *status) {
    Sint32 result;
    PdTimer *timer;

    if (*status & 4) {
        switch (response->code) {
        case 7: result = 0; break;
        case 0xfc: result = TIMER_INVALID; break;
        case 0: /* No response. */
        default: result = TIMER_NOT_READY; break;
        }
    } else {
        result = TIMER_NOT_READY;
    }
    timer = &pdgTmr[pdgTmrNo[port]];
    if (timer->callback)
        timer->callback(result, timer->param);
}

extern PDS_PERIPHERAL pdPeripherals[24];
extern Sint32 pdgLogic;
extern Sint32 pdgKaedeInitFlag;
extern Uint32 pdgEnableSupport;
extern Uint32 pdgGunMode;
extern Sint32 pdgPerError[24];
extern Uint8 pdgThOn, pdgThOff;
extern void pdResetPeripheral(PDS_PERIPHERAL *peripheral);

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void pdSetIntFunction(void (*handler)(void)) {
    kdSetHandler(5, handler);
}
#endif

void pdInitPeripheral(Sint32 logic, void *receive, void *send) {
    int port;

    pdgLogic = logic;
    pdgKaedeInitFlag = 0;
    pdgEnableSupport = 1;
    pdgGunMode = 0;
    memset(pdPeripherals, 0, sizeof(pdPeripherals));
    if (send && receive) {
        pdgKaedeInitFlag = 1;
        kdInitSystem(receive, send);
    }
    for (port = 0; port < 24; port++) {
        pdPeripherals[port].info = (PDS_PERIPHERALINFO *)kdGetDeviceInfo(port);
        pdResetPeripheral(pdPeripherals + port);
        pdgPerError[port] = 0;
        pdgLeftTrigger[port] = 0;
        pdgRightTrigger[port] = 0;
    }
    pdgThOn = 0xc0;
    pdgThOff = 0xa0;
}

void pdInitPeripheralEx(Sint32 logic, Sint32 *map, void **receive, void *send, Sint32 count) {
    int port;

    pdgLogic = logic;
    pdgKaedeInitFlag = 0;
    pdgEnableSupport = 1;
    pdgGunMode = 0;
    memset(pdPeripherals, 0, sizeof(pdPeripherals));
    if (send && receive) {
        pdgKaedeInitFlag = 1;
        kdInitSystemEx(map, receive, send, count);
    }
    for (port = 0; port < 24; port++) {
        pdPeripherals[port].info = (PDS_PERIPHERALINFO *)kdGetDeviceInfo(port);
        pdResetPeripheral(pdPeripherals + port);
        pdgPerError[port] = 0;
        pdgLeftTrigger[port] = 0;
        pdgRightTrigger[port] = 0;
    }
    pdgThOn = 0xc0;
    pdgThOff = 0xa0;
}

extern Uint32 pdSwapButtons(Uint32 support);

// @verified - d
void pdReadPort(PDS_PERIPHERAL *peripheral, const KdResponse *response, Uint32 port) {
    const Uint8 *data = response->data;
    Uint32 on, high;

    data += 8;
    on = data[0];
    high = (data[1] << 8) | 0xffff0000;
    on |= high;
    if (data[3] >= pdgThOn) {
        on &= ~PDD_DGT_TL;
        pdgLeftTrigger[port] = 1;
    } else if (data[3] <= pdgThOff) {
        on |= PDD_DGT_TL;
        pdgLeftTrigger[port] = 0;
    } else if (pdgLeftTrigger[port]) {
        on &= ~PDD_DGT_TL;
    }
    if (data[2] >= pdgThOn) {
        on &= ~PDD_DGT_TR;
        pdgRightTrigger[port] = 1;
    } else if (data[2] <= pdgThOff) {
        on |= PDD_DGT_TR;
        pdgRightTrigger[port] = 0;
    } else if (pdgRightTrigger[port]) {
        on &= ~PDD_DGT_TR;
    }
    if (!pdgLogic)
        on = ~on;
    peripheral->on = on;
    peripheral->r = peripheral->support & PDD_DEV_SUPPORT_AR ? data[2] : 0;
    peripheral->l = peripheral->support & PDD_DEV_SUPPORT_AL ? data[3] : 0;
    peripheral->x1 = peripheral->support & PDD_DEV_SUPPORT_AX1 ? data[4] - 128 : 0;
    peripheral->y1 = peripheral->support & PDD_DEV_SUPPORT_AY1 ? data[5] - 128 : 0;
    peripheral->x2 = peripheral->support & PDD_DEV_SUPPORT_AX2 ? data[6] - 128 : 0;
    peripheral->y2 = peripheral->support & PDD_DEV_SUPPORT_AY2 ? data[7] - 128 : 0;
}

// @verified - d
void pdReadController(PDS_PERIPHERAL *peripheral, PDS_PERIPHERALINFO *info) {
    Uint32 support;

    if ((info->type & PDD_DEVTYPE_CONTROLLER) && kdDevGetControllerInfo(&support, info) < 0) {
        peripheral->id = peripheral->support = 0;
        return;
    }
    if (kdGetDriverMode(KD_SWAPMODE) == 1)
        peripheral->support = pdSwapButtons(support);
    else
        peripheral->support = support;
    peripheral->id = peripheral->support;
    peripheral->name = info->product_name;
}

// @verified - d
Uint32 pdGetResponseError(Uint32 port, Sint32 request, const KdResponse *response) {
    switch (response->code) {
    case 0xfc: return 0xff0000fc;
    case 0:
    case 5:
    case 6:
    case 8:
    case 0xff: return 0;
    default: return 0xff000000;
    }
}

void pdExecPeripheralServer(void) {
    pdExecPeripheralServerUser();
}

#endif
