#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "kdapi.h"
#include "platform/dc/sh4_interrupt.h"

#define KD_INTERRUPT_STATUS (*(volatile Uint32 *)0xa05f6900)

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *kdgBuild = "\nkd Ver 1.48 Build:Oct 21 2000 19:30:06\n";
#else
const char *kdgBuild = "\nkd Ver 1.60 Build:Feb 20 2001 11:44:19\n";
#endif
const Uint32 kdgChLevel[4] = {0x38, 1, 0x40, 1};
const Uint32 kdgGunModeTimeout = 300;
const Uint8 kdgGunPortTable[4] = {PDD_PORT_A0, PDD_PORT_B0, PDD_PORT_C0, PDD_PORT_D0};
const char kdBusyMessage[] = "***FATAL ERROR:Cannot get semaphore!\n";
KdCallback kdCallbacks[48];
KdDevice kdDevices[24];
KdStatistics kdSystemInfo;
Sint32 kdChains[4];
void (*kdgHandler[32])(void);
void (*kdgErrFunc)(Sint32 source, Sint32 error, Uint32 frame, Uint32 info);
Sint32 (*kdgGunCallback)(void);
Sint32 kdgInitialized;
Uint8 kdgGunFrame[64];
Sint32 kdgDmaType;
Uint32 kdgDmaCount;
Uint32 kdgSendIndex;
Sint32 kdgGunLatchedPort;
Uint32 kdgGunReqPort;
Uint32 kdgGunReadPort;
Uint32 kdgGunPosition[2];
Uint8 kdgGunTrigger[4];
Uint8 kdgGunLastTrigger[4];
Uint32 kdgFlashFlag;
Uint32 kdgFlashCount;
Uint32 kdgBorder;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
Uint32 kdgSendTimeout;
Uint32 kdgTimeoutCount;
#endif

extern Sint32 mpdrv_set_command_direct(Uint32 port, Uint32 command, const Uint32 *data, Sint32 words, const void *extra, Sint32 extraWords);
extern Sint32 mpdrv_set_getlerr(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block);
extern const Uint8 *kdFunctionData(const PDS_PERIPHERALINFO *device, Uint32 function);
extern Uint32 syTmrGetCount(void);
extern Sint32 syTmrDiffCount(Uint32 from, Uint32 to);

// @verified - d
void kdExecGun(void) {
    Uint32 *frame;
    Uint32 port, function;

    if (kdgGunReadPort) {
        port = kdgGunReadPort - 1;
        frame = (Uint32 *)(((Uint32)kdgGunFrame & 0x1fffffe0) + 32);
        *(Uint32 *)((Uint32)frame | 0xa0000000) = (port << 16) | 0x80000200;
        kdgDmaType = 1;
        mpdrvState->registers->list = (Uint32)frame;
        mpdrvState->registers->start = 1;
        function = 1;
        mpdrv_set_command_direct(port * 6, 9, &function, 1, 0, 0);
        kdgGunReqPort = kdgGunReadPort;
    }
}

// @verified - d
void kdDmaEndHandler1(void *arg) {
    KD_INTERRUPT_STATUS = 0x1000;
}

// @verified - d
void kdVbOverHandler(void *arg) {
    kdSystemInfo.vblankOver++;
    kdSystemInfo.overruns[kdgSendIndex]++;
    KD_INTERRUPT_STATUS = 0x2000;
}

// @verified - d
void kdCopyDevices(void) {
    KdDevice *out = kdDevices;
    const MapleDevice *device = mpdrvState->devices;
    const Uint8 *in;
    Uint8 *to;
    int i;

    for (i = 0; i < 24; i++, out++, device++) {
        in = device->identity;
        to = out->identity;
        *to++ = *in++;
        *to++ = *in;
        *to++ = device->identity[2];
        *to = device->identity[3];
        out->type = device->type;
        to++;
        *to++ = device->capability[0];
        *to++ = device->capability[1];
        *to++ = device->capability[2];
        *to = device->capability[3];
        out->function = device->function;
    }
}

// @verified - d
Sint32 kdSetGetLastError(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block) {
    Sint32 request = mpdrv_set_getlerr(port, function, unit, phase, block);

    if (mpdrvState->pollDriver)
        kdRecvFrame();
    return request;
}

typedef struct {
    Uint16 partitions;
    Uint16 blockSize;
    Uint16 writeAccesses;
    Uint16 readAccesses;
    Uint16 removable;
} KdStorageInfo;

// @verified - d
Sint32 kdDevGetStorageInfo(KdStorageInfo *info, const PDS_PERIPHERALINFO *device) {
    const Uint8 *data = kdFunctionData(device, 2);

    if (!data)
        return -1;
    info->partitions = data[0] + 1;
    info->blockSize = (data[1] + 1) * 32;
    info->writeAccesses = data[2] >> 4;
    info->readAccesses = data[2] & 15;
    info->removable = (data[3] >> 7) & 1;
    return 0;
}

// @verified - d
Sint32 mpdrv_exit(void) {
    Uint32 start = syTmrGetCount();

    if (mpdrvState->registers->start & 1) {
        do {
            if (syTmrDiffCount(start, syTmrGetCount()) > 100000)
                break;
        } while (mpdrvState->registers->start & 1);
    }
    mpdrvState->registers->start = 0;
    mpdrvState->registers->enable = 0;
    mpdrvState->registers->trigger = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mpdrvState->registers->protection = 0x6155404f;
#else
    mpdrvState->registers->protection = 0x615540ff;
#endif
    mpdrvState->registers->system = 0xc3500000;
    mpdrvState->registers->list = 0x0cff0000;
    start = syTmrGetCount();
    if (mpdrvState->registers->start & 1) {
        do {
            if (syTmrDiffCount(start, syTmrGetCount()) > 17000)
                break;
        } while (mpdrvState->registers->start & 1);
    }
    return 0;
}

// @verified - d
Sint32 kdSetCallback(Uint32 port, void (*callback)(Uint32, Sint32, const Uint8 *, const PDS_PERIPHERALINFO *), Sint32 request) {
    int index = port * 2 + mpdrvState->callbackBank;
    KdCallback *entry = &kdCallbacks[index];

    entry->callback = callback;
    entry->request = request;
    entry->port = port;
    return 0;
}

#endif
