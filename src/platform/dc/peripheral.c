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

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern const PDS_PERIPHERALINFO *mpdrv_get_deviceinfo(Uint32 port);
extern Uint32 mpdrv_get_portstatus(Uint32 port);

const PDS_PERIPHERALINFO *kdGetDeviceInfo(Uint32 port) {
    return mpdrv_get_deviceinfo(port);
}

unsigned kdGetPortStatus(unsigned port) {
    return mpdrv_get_portstatus(port);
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

const void *kdGetSystemInfo(void) {
    return &kdSystemInfo;
}
#endif

typedef struct {
    Uint8 state[0xfc0];
    Uint32 callbackBank;
    Uint8 transfer[0x124];
    Uint32 pollDriver;
} MapleDriver;

extern MapleDriver *mpdrvState;

typedef void (*KdHandler)(void);

extern long syChainAddHandler(short code, void (*handler)(void *), unsigned long priority, void *arg);
extern Uint32 kdgChLevel[];
extern KdHandler kdgHandler[32];
extern Uint8 kdCallbacks[24][24];
extern Sint32 kdgDmaType;
extern Uint32 kdgDmaCount;
extern Uint32 kdgSendIndex;
extern Sint32 kdgGunLatchedPort;
extern Uint32 kdgGunReqPort;
extern Uint32 kdgGunReadPort;
extern Uint32 kdgFlashFlag;
extern Uint32 kdgBorder;
extern void (*kdgErrFunc)(Sint32 source, Sint32 error, Uint32 frame, Uint32 info);
extern KdHandler kdgGunCallback;
extern void kdExecGun(void);
extern void kdDmaEndHandler1(void *arg);
extern void kdVbOverHandler(void *arg);
extern Sint32 kdSendFrame(void);
extern void kdRecvFrame(void);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern Uint32 kdgSendTimeout;
extern Uint32 kdgTimeoutCount;
extern volatile Uint8 *mpSemaphoreAddress;
#endif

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
    kdgGunCallback = 0;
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
extern const Uint8 *kdFunctionData(const PDS_PERIPHERALINFO *device, Uint32 function);

static __inline__ Sint32 kdPollRequest(Sint32 request) {
    if (mpdrvState->pollDriver)
        kdRecvFrame();
    return request;
}

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern Sint32 mpdrv_set_dreq(Uint32 port);
extern Sint32 mpdrv_set_allstatreq(Uint32 port);
extern Sint32 mpdrv_set_dreset(Uint32 port);
extern Sint32 mpdrv_set_dkill(Uint32 port);
extern Sint32 mpdrv_set_getcond(Uint32 port, Uint32 function);
extern Sint32 mpdrv_set_bread(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block);

Sint32 kdSetDeviceRequest(Uint32 port) {
    return kdPollRequest(mpdrv_set_dreq(port));
}

Sint32 kdSetAllStatusRequest(Uint32 port) {
    return kdPollRequest(mpdrv_set_allstatreq(port));
}

Sint32 kdSetDeviceReset(Uint32 port) {
    return kdPollRequest(mpdrv_set_dreset(port));
}

Sint32 kdSetDeviceKill(Uint32 port) {
    return kdPollRequest(mpdrv_set_dkill(port));
}

Sint32 kdSetGetCondition(Uint32 port, Uint32 function) {
    return kdPollRequest(mpdrv_set_getcond(port, function));
}

Sint32 kdSetBlockRead(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block) {
    Sint32 request = mpdrv_set_bread(port, function, unit, phase, block);

    if (mpdrvState->pollDriver)
        kdRecvFrame();
    return request;
}
#endif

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

static __inline__ Sint32 kdGetFunctionWord(Uint32 *info, const PDS_PERIPHERALINFO *device, Uint32 function) {
    const Uint8 *data = kdFunctionData(device, function);

    if (data) {
        *info = ((Uint32)data[0] << 24) | ((Uint32)data[1] << 16) | ((Uint32)data[2] << 8) | data[3];
        return 0;
    }
    return -1;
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

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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

Sint32 kdDevGetGunInfo(Uint32 *info, const PDS_PERIPHERALINFO *device) {
    return kdGetFunctionWord(info, device, 32);
}

Sint32 kdDevGetVibrationInfo(Uint32 *info, const PDS_PERIPHERALINFO *device) {
    const Uint8 *data = kdFunctionData(device, 0x100);

    if (!data)
        return -1;
    info[0] = data[0];
    info[1] = data[1];
    return 0;
}
#else
extern Sint32 kdDevGetLCDInfo(KdLcdInfo *info, const PDS_PERIPHERALINFO *device);
extern Sint32 kdDevGetTimerInfo(Uint8 *info, const PDS_PERIPHERALINFO *device);
#endif

extern const Uint8 pdgLcdNo[];
extern Uint32 pdgVmsWork[8][48];
extern Sint32 kdSetBlockWrite(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block, void *data, Uint32 words);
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
extern Uint8 pdgLeftTrigger[24], pdgRightTrigger[24];
extern void kdInitSystem(void *receive, void *send);
extern void kdInitSystemEx(Sint32 *map, void **receive, void *send, Sint32 count);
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

void pdExecPeripheralServer(void) {
    pdExecPeripheralServerUser();
}

#endif
