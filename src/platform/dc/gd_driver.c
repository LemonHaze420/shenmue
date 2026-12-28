#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "gd_driver.h"

extern void gdGdcInitSystem(void);
extern Sint32 gdGdcReqCmd(Sint32 command, void *args);
extern Sint32 gdGdcReqDmaTrans(Sint32 handle, void *args);
extern Sint32 gdGdcGetCmdStat(Sint32 handle, Sint32 *status);
extern Sint32 gdGdcReadAbort(Sint32 handle);
extern Sint32 gdGdcGetDrvStat(Sint32 *status);
extern Sint32 gdGdcCheckDmaTrans(Sint32 handle, Sint32 *status);
extern void gdGdcExecServer(void);
extern void gdGdcReset(void);
extern void syCacheOCBI(void *address, Uint32 size);
extern void syCacheOCBP(void *address, Uint32 size);

enum {
    GD_PIOREAD = 16, GD_DMAREAD, GD_GETTOC2 = 19, GD_PLAY, GD_PLAY2, GD_PAUSE,
    GD_RELEASE, GD_INIT, GD_SEEK = 27, GD_DMAREAD_REQ, GD_GETSCD = 34, GD_SETMODE = 36, GD_GETVER = 40
};

static Sint32 init(void) {
    gdGdcInitSystem();
    return 1;
}

static Sint32 readDisc(Sint32 fad, Sint32 count, void *dest, Sint32 mode) {
    Sint32 args[4];
    Sint32 command, handle;
    args[0] = fad;
    args[1] = count;
    args[3] = 0;
    if (mode == GDD_FS_TMODE_DMA) {
        command = GD_DMAREAD;
        args[2] = (Uint32)dest & 0x1fffffff;
    } else if (mode == GDD_FS_TMODE_CPU) {
        command = GD_PIOREAD;
        args[2] = ((Uint32)dest & 0x1fffffff) | 0xa0000000;
    } else {
        return GDD_ERR_ILLTMODE;
    }
    handle = gdGdcReqCmd(command, args);
    if (handle && (((Sint32)dest >> 28) & 14) != 10) {
        if (!((Uint32)dest & 31))
            syCacheOCBI(dest, count * GDD_FS_SCTSIZE);
        else
            syCacheOCBP(dest, count * GDD_FS_SCTSIZE);
    }
    return handle;
}

static Sint32 readSectors(Sint32 fad, Sint32 count) {
    Sint32 args[2];
    args[0] = fad;
    args[1] = count;
    return gdGdcReqCmd(GD_DMAREAD_REQ, args);
}

static Sint32 transfer(Sint32 handle, void *dest, Sint32 bytes) {
    Sint32 args[2];
    Sint32 result;
    args[0] = (Sint32)dest;
    args[1] = bytes;
    result = gdGdcReqDmaTrans(handle, args);
    if (!result && bytes && (((Sint32)dest >> 28) & 15) != 10) {
        if (!((Uint32)dest & 31))
            syCacheOCBI(dest, bytes);
        else
            syCacheOCBP(dest, bytes);
    }
    return result;
}

// @verified - d
static Sint32 commandStatus(Sint32 handle, Sint32 *status) {
    Sint32 info[4], result;
    switch (gdGdcGetCmdStat(handle, info)) {
    case 0:
        result = GDD_STAT_IDLE;
        break;
    case 1:
        result = GDD_STAT_BUSY;
        status[0] = info[2];
        status[2] = info[3];
        break;
    case 2:
        result = GDD_STAT_COMPLETE;
        status[0] = info[2];
        break;
    case 3:
        result = 0x41;
        break;
    case 4:
        result = 0x43;
        break;
    case -1:
        result = GDD_STAT_ERR;
        status[1] = info[1];
        switch (info[0]) {
        case 0: status[0] = GDD_ERR_NOERR; break;
        case 1: status[0] = GDD_ERR_RECOVER; break;
        case 2: status[0] = GDD_ERR_NOTREADY; break;
        case 3: status[0] = GDD_ERR_MEDIA; break;
        case 4: status[0] = GDD_ERR_HWARE; break;
        case 5: status[0] = GDD_ERR_ILLREQ; break;
        case 6: status[0] = GDD_ERR_UNITATTENT; break;
        case 7: status[0] = GDD_ERR_PROTECT; break;
        case 11: status[0] = GDD_ERR_ABORT; break;
        case 16: status[0] = GDD_ERR_NOREADABLE; break;
        case 32: status[0] = -38; break;
        default: status[0] = GDD_ERR_UNDEF; break;
        }
        break;
    }
    return result;
}

static Sint32 abortRead(Sint32 handle) {
    return gdGdcReadAbort(handle);
}

static Sint32 seek(Sint32 fad) {
    Sint32 args[2];
    args[0] = fad;
    args[1] = 0;
    return gdGdcReqCmd(GD_SEEK, args);
}

static Sint32 initDisc(void) {
    return gdGdcReqCmd(GD_INIT, 0);
}

static Sint32 driveStatus(Sint32 *status) {
    if (gdGdcGetDrvStat(status) == 1)
        return 0;
    return 1;
}

static Sint32 transferStatus(Sint32 handle, Sint32 *status) {
    return gdGdcCheckDmaTrans(handle, status);
}

static Sint32 play(Sint32 first, Sint32 last, Sint32 repeat) {
    Sint32 args[4];
    args[0] = first;
    args[1] = last;
    args[2] = repeat;
    args[3] = 0;
    return gdGdcReqCmd(GD_PLAY, args);
}

static Sint32 playSectors(Sint32 first, Sint32 last, Sint32 repeat) {
    Sint32 args[4];
    args[0] = first;
    args[1] = last;
    args[2] = repeat;
    args[3] = 0;
    return gdGdcReqCmd(GD_PLAY2, args);
}

static Sint32 pauseDisc(void) {
    return gdGdcReqCmd(GD_PAUSE, 0);
}

static Sint32 resumeDisc(Sint32 repeat) {
    Sint32 args[2];
    args[0] = repeat;
    args[1] = 0;
    return gdGdcReqCmd(GD_RELEASE, args);
}

static Sint32 getToc(Sint32 session, void *dest) {
    Sint32 args[2];
    args[0] = session;
    args[1] = (Sint32)dest;
    return gdGdcReqCmd(GD_GETTOC2, args);
}

static Sint32 getSubcode(Sint32 format, Sint32 bytes, void *dest) {
    Sint32 args[4];
    args[0] = format;
    args[1] = bytes;
    args[2] = (Sint32)dest;
    args[3] = 0;
    return gdGdcReqCmd(GD_GETSCD, args);
}

static Sint32 execServer(void) {
    gdGdcExecServer();
    return 1;
}

static void reset(void) {
    gdGdcReset();
}

static Sint32 setMode(Sint32 speed, Sint32 standby, Sint32 readFlags, Sint32 retries) {
    Sint32 args[4];
    args[0] = speed;
    args[1] = standby;
    args[2] = readFlags;
    args[3] = retries;
    return gdGdcReqCmd(GD_SETMODE, args);
}

static Sint32 getVersion(void *dest) {
    Sint32 args[2];
    args[0] = (Sint32)dest;
    args[1] = 0;
    return gdGdcReqCmd(GD_GETVER, args);
}

static const GD_DCF gdDriver = {
    init, readDisc, readSectors, transfer, commandStatus, abortRead, seek, initDisc,
    driveStatus, transferStatus, play, playSectors, pauseDisc, resumeDisc, getToc, getSubcode,
    execServer, reset, setMode, getVersion
};

GD_DCF *gdFsGetGdDcf(void) {
    return (GD_DCF *)&gdDriver;
}

#endif
