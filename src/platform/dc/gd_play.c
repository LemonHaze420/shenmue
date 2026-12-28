#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "gd_driver.h"

typedef struct {
    Sint16 enabled;
    Sint16 flags;
    Sint32 fad;
    char name[16];
} GD_MOUNT_DIR;

#define GDD_ACT_PLAY 6
#define GDD_ACT_GETINFO 7
#define GDD_ACT_MODE_PLAY 8
#define GDD_ACT_REQSTAT 10
#define GDD_DRIVER_SETMODE_VERSION 0x10000
#define GDD_DA_TRACK 1
#define GDD_DA_SECTOR 2

extern GD_MOUNT_DIR *gdDiscRoot;
Sint32 gdPlayKind;
Sint32 gdPlayFirst;
Sint32 gdPlayLast;
Sint32 gdPlayRepeat;
Sint32 gdPlayFlags;
Sint32 gdPauseFlags;

// @verified - d
Sint32 gdFsReqDrvStatG(void) {
    GDFS file = gdFsReopenHn(gdg_fs_work->syshdl, 0, 0, 0);
    Uint32 mask;
    Sint32 command;
    if (!file)
        return GDD_ERR_BUSY;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    command = gdg_fs_work->dcf->subcode(1, 14, gdg_fs_work->sctbuf);
    if (command) {
        file->gdchn = command;
        file->stat = GDD_STAT_BUSY;
        file->act = GDD_ACT_REQSTAT;
        file->wk->now_work = file;
        gdg_fs_work->dcf->exec();
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    if (!command)
        return GDD_ERR_BUSY;
    return GDD_ERR_OK;
}

// @verified - d
void gdFsEntryErrFuncAllG(GDFS_ERRFUNC func, void *object) {
    Uint32 mask;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    gdg_fs_work->g_errcb = func;
    gdg_fs_work->g_errcb_1st = object;
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
}

// @verified - d
Sint32 gdFsDaPlayG(Sint32 first, Sint32 last, Sint32 repeat) {
    GDFS file;
    Uint32 mask;
    Sint32 command;
    if (gdDiscRoot->enabled == 1) {
        first -= 4;
        first += gdDiscRoot->flags;
        last -= 4;
        last += gdDiscRoot->flags;
    }
    if (first < 3)
        return GDD_ERR_BUSY;
    file = gdFsReopenHn(gdg_fs_work->syshdl, 0, 0, 0);
    if (!file)
        return GDD_ERR_BUSY;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    command = gdg_fs_work->dcf->play(first, last, repeat);
    if (command) {
        file->gdchn = command;
        file->stat = GDD_STAT_BUSY;
        if (gdg_fs_work->gdc_ver > GDD_DRIVER_SETMODE_VERSION) {
            gdg_fs_work->daplayed = 1;
            gdPlayKind = GDD_DA_TRACK;
            gdPlayFirst = first;
            gdPlayLast = last;
            gdPlayRepeat = repeat;
            file->fid = (Sint32)&gdPlayFlags;
            file->act = GDD_ACT_MODE_PLAY;
        } else {
            file->act = GDD_ACT_PLAY;
        }
        file->wk->now_work = file;
        gdg_fs_work->dcf->exec();
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    if (!command)
        return GDD_ERR_BUSY;
    return GDD_ERR_OK;
}

// @verified - d
Sint32 gdFsDaPlaySctG(Sint32 first, Sint32 last, Sint32 repeat) {
    GDFS file;
    Uint32 mask;
    Sint32 command;
    if (first < 45150)
        return GDD_ERR_BUSY;
    file = gdFsReopenHn(gdg_fs_work->syshdl, 0, 0, 0);
    if (!file)
        return GDD_ERR_BUSY;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    command = gdg_fs_work->dcf->playSectors(first, last, repeat);
    if (command) {
        file->gdchn = command;
        file->stat = GDD_STAT_BUSY;
        if (gdg_fs_work->gdc_ver > GDD_DRIVER_SETMODE_VERSION) {
            gdg_fs_work->daplayed = 1;
            gdPlayKind = GDD_DA_SECTOR;
            gdPlayFirst = first;
            gdPlayLast = last;
            gdPlayRepeat = repeat;
            file->fid = (Sint32)&gdPlayFlags;
            file->act = GDD_ACT_MODE_PLAY;
        } else {
            file->act = GDD_ACT_PLAY;
        }
        file->wk->now_work = file;
        gdg_fs_work->dcf->exec();
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    if (!command)
        return GDD_ERR_BUSY;
    return GDD_ERR_OK;
}

// @verified - d
Sint32 gdFsDaStopG(void) {
    GDFS file = gdFsReopenHn(gdg_fs_work->syshdl, 0, 0, 0);
    Uint32 mask;
    Sint32 command;
    if (!file)
        return GDD_ERR_BUSY;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    command = gdg_fs_work->dcf->pause();
    if (command) {
        file->gdchn = command;
        file->stat = GDD_STAT_BUSY;
        if (gdg_fs_work->daplayed && gdg_fs_work->gdc_ver > GDD_DRIVER_SETMODE_VERSION) {
            file->fid = (Sint32)&gdPauseFlags;
            file->act = GDD_ACT_MODE_PLAY;
        } else {
            file->act = GDD_ACT_PLAY;
        }
        file->wk->now_work = file;
        gdg_fs_work->dcf->exec();
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    if (!command)
        return GDD_ERR_BUSY;
    return GDD_ERR_OK;
}

// @verified - d
Sint32 gdFsDaPauseG(void) {
    GDFS file = gdFsReopenHn(gdg_fs_work->syshdl, 0, 0, 0);
    Uint32 mask;
    Sint32 command;
    if (!file)
        return GDD_ERR_BUSY;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    command = gdg_fs_work->dcf->pause();
    if (command) {
        file->gdchn = command;
        file->stat = GDD_STAT_BUSY;
        if (gdg_fs_work->daplayed && gdg_fs_work->gdc_ver > GDD_DRIVER_SETMODE_VERSION) {
            file->fid = (Sint32)&gdPauseFlags;
            file->act = GDD_ACT_MODE_PLAY;
        } else {
            file->act = GDD_ACT_PLAY;
        }
        file->wk->now_work = file;
        gdg_fs_work->dcf->exec();
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    if (!command)
        return GDD_ERR_BUSY;
    return GDD_ERR_OK;
}

// @verified - d
Sint32 gdFsDaReleaseG(Sint32 repeat) {
    GDFS file = gdFsReopenHn(gdg_fs_work->syshdl, 0, 0, 0);
    Uint32 mask;
    Sint32 command;
    if (!file)
        return GDD_ERR_BUSY;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    if (gdg_fs_work->daplayed && gdPlayFlags != gdPauseFlags)
        gdg_fs_work->daplayed = 0;
    if (gdg_fs_work->daplayed && gdg_fs_work->gdc_ver > GDD_DRIVER_SETMODE_VERSION) {
        if (gdPlayKind == GDD_DA_TRACK)
            command = gdg_fs_work->dcf->play(gdPlayFirst, gdPlayLast, gdPlayRepeat);
        else
            command = gdg_fs_work->dcf->playSectors(gdPlayFirst, gdPlayLast, gdPlayRepeat);
        if (command) {
            file->gdchn = command;
            file->stat = GDD_STAT_BUSY;
            file->fid = (Sint32)&gdPlayFlags;
            file->act = GDD_ACT_MODE_PLAY;
            file->wk->now_work = file;
            gdg_fs_work->dcf->exec();
        }
    } else {
        command = gdg_fs_work->dcf->resume(repeat);
        if (command) {
            file->gdchn = command;
            file->stat = GDD_STAT_BUSY;
            file->act = GDD_ACT_PLAY;
            file->wk->now_work = file;
            gdg_fs_work->dcf->exec();
        }
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    if (!command)
        return GDD_ERR_BUSY;
    return GDD_ERR_OK;
}

// @verified - d
Sint32 gdFsDaGetInfoG(GDFS_DAINFO *info) {
    GDFS file = gdFsReopenHn(gdg_fs_work->syshdl, 0, 0, 0);
    Uint32 mask;
    Sint32 command;
    if (!file)
        return GDD_ERR_BUSY;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    command = gdg_fs_work->dcf->subcode(0, 100, gdg_fs_work->sctbuf);
    if (command) {
        file->gdchn = command;
        file->stat = GDD_STAT_BUSY;
        file->act = GDD_ACT_GETINFO;
        file->fad = (Sint32)info;
        file->wk->now_work = file;
        gdg_fs_work->dcf->exec();
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    if (!command)
        return GDD_ERR_BUSY;
    return GDD_ERR_OK;
}

// @verified - d
Bool gdFsIsTrayOpenG(void) {
    Sint32 status;
    if (gdg_fs_work->istray == 1)
        return gdg_fs_work->istray;
    status = gdFsGetDrvStatG();
    if (status == 6) {
        gdg_fs_work->istray = 1;
        return 1;
    }
    if (!status)
        gdFsReqDrvStatG();
    return 0;
}

#endif
