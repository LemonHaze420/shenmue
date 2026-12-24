#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "gd_driver.h"
#include <sg_sytmr.h>

// @verified - d
Sint32 gdFsWaitCompleteReq(GDFS file) {
    Sint32 transferred = file->trnsed;
    Uint32 start = syTmrGetCount();
    do {
        file->wk->liftbl->execServer();
        switch (gdFsGetStat(file)) {
        case GDD_STAT_IDLE:
            return GDD_ERR_ILLREQ;
        case GDD_STAT_COMPLETE:
            return GDD_ERR_OK;
        case GDD_STAT_READ:
        case GDD_STAT_SEEK:
        case GDD_STAT_BUSY:
            if (transferred != file->trnsed) {
                start = syTmrGetCount();
                transferred = file->trnsed;
            }
            break;
        case GDD_STAT_ERR:
        case 0x40:
            return file->err;
        default:
            return GDD_ERR_FATAL;
        }
    } while (syTmrDiffCount(start, syTmrGetCount()) <= 15625000);
    return GDD_ERR_TOUT;
}

// @verified - d
GDFS gdFsReopenHn(GDFS file, Sint32 id, Sint32 fad, Sint32 size) {
    if (!file)
        return 0;
    if (file->wk->now_work == file)
        return 0;
    file->fid = id;
    file->fad = fad;
    file->fsize = size;
    file->fsctsize = (size + GDD_FS_SCTSIZE - 1) >> 11;
    file->ofs = 0;
    file->trnsed = 0;
    file->rsize = 0;
    file->trsize = 0;
    file->gdchn = 0;
    file->ex_errcode = 0;
    file->act = 0;
    file->trflag = 0;
    file->used = 1;
    file->stat = 0;
    file->err = 0;
    return file;
}

GDFS_DIRREC gdFsCreateDirhn(void *buffer, Sint32 capacity) {
    GDFS_DIRREC dir = buffer;
    dir->dir_num = 0;
    dir->max_ent = capacity;
    dir->dir_fad = 0;
    return dir;
}

Sint32 gdFsChangeDir(const char *name) {
    return gdFsLoadDir(name, 0);
}

void gdFsClose(GDFS file) {
    if (!file || !file->used)
        return;
    if (file->stat >= GDD_STAT_READ && file->stat <= GDD_STAT_BUSY)
        gdFsStopRd(file);
    file->used = 0;
}

Bool gdFsGetFileSize(GDFS file, Sint32 *result) {
    if (file && file->used) {
        *result = file->fsize;
        return 1;
    }
    return 0;
}

Bool gdFsGetFileSctSize(GDFS file, Sint32 *result) {
    if (file && file->used) {
        *result = file->fsctsize;
        return 1;
    }
    return 0;
}

Bool gdFsGetFileFad(GDFS file, Sint32 *result) {
    if (file && file->used) {
        *result = file->fad;
        return 1;
    }
    return 0;
}

Sint32 gdFsSeek(GDFS file, Sint32 count, Sint32 origin) {
    Sint32 size;
    if (!file || !file->used)
        return GDD_ERR_ILLHNDL;
    size = file->fsctsize;
    switch (origin) {
    case GDD_SEEK_SET:
        break;
    case GDD_SEEK_CUR:
        count += file->ofs;
        break;
    case GDD_SEEK_END:
        count += size;
        break;
    default:
        return GDD_ERR_SEEK;
    }
    if (count < 0 || count > size)
        return GDD_ERR_OFS;
    file->ofs = count;
    return 0;
}

Sint32 gdFsTell(GDFS file) {
    if (file && file->used)
        return file->ofs;
    return 0;
}

Sint32 gdFsCheckEof(GDFS file, Bool *eof) {
    if (!file || !file->used)
        return GDD_ERR_ILLHNDL;
    if (file->ofs >= file->fsctsize)
        *eof = 1;
    else
        *eof = 0;
    return 0;
}

Sint32 gdFsSetTmode(GDFS file, Sint32 mode) {
    if (file && file->used) {
        file->tmode = mode;
        return 0;
    }
    return GDD_ERR_ILLHNDL;
}

extern Sint32 gdFsReqRd(GDFS file, Sint32 count, void *dest);

Sint32 gdFsRead(GDFS file, Sint32 count, void *dest) {
    Sint32 result, retry, delay;
    Bool aligned;
    if ((Uint32)dest & 31)
        aligned = 0;
    else
        aligned = 1;
    for (retry = 0; retry < 20000; retry++) {
        if (aligned == 1)
            result = gdFsReqRd32(file, count, dest);
        else
            result = gdFsReqRd(file, count, dest);
        if (result || !count || file->ofs >= file->fsctsize)
            break;
        for (delay = 50000; delay > 0; delay--)
            ;
    }
    if (retry == 20000)
        return GDD_ERR_TOUT;
    if (result < 0)
        return result;
    return gdFsWaitCompleteReq(file);
}

Sint32 gdFsReqRd(GDFS file, Sint32 count, void *dest) {
    Sint32 start, end, channel;
    Uint32 mask;
    if (!file || !file->used)
        return GDD_ERR_ILLHNDL;
    if (file->wk->now_work)
        return 0;
    start = file->fad + file->ofs;
    end = file->fad + file->fsctsize;
    if (start >= end) {
        file->trnsed = 0;
        file->stat = GDD_STAT_COMPLETE;
        return 0;
    }
    if (start + count > end)
        count = end - start;
    if (!count) {
        file->trnsed = 0;
        file->stat = GDD_STAT_COMPLETE;
        return 0;
    }
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    channel = file->wk->dcf->read(start, count, dest, 0);
    if (channel) {
        file->gdchn = channel;
        file->rsize = count;
        file->stat = GDD_STAT_READ;
        file->trflag = 1;
        file->act = 1;
        file->trnsed = 0;
        file->wk->now_work = file;
        file->wk->dcf->exec();
    } else {
        file->stat = GDD_STAT_COMPLETE;
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    if (channel)
        return count;
    return 0;
}

Sint32 gdFsReqRd32(GDFS file, Sint32 count, void *dest) {
    Sint32 start, end, channel;
    Uint32 mask;
    if (!file || !file->used)
        return GDD_ERR_ILLHNDL;
    if (file->wk->now_work)
        return 0;
    if ((Uint32)dest & 31)
        return GDD_ERR_32ALIGN;
    start = file->fad + file->ofs;
    end = file->fad + file->fsctsize;
    if (start >= end) {
        file->trnsed = 0;
        file->stat = GDD_STAT_COMPLETE;
        return 0;
    }
    if (start + count > end)
        count = end - start;
    if (!count) {
        file->trnsed = 0;
        file->stat = GDD_STAT_COMPLETE;
        return 0;
    }
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    channel = file->wk->dcf->read(start, count, dest, file->tmode);
    if (channel) {
        file->gdchn = channel;
        file->rsize = count;
        file->stat = GDD_STAT_READ;
        file->trflag = 1;
        file->act = 1;
        file->trnsed = 0;
        file->wk->now_work = file;
        file->wk->dcf->exec();
    } else {
        file->stat = GDD_STAT_COMPLETE;
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    if (channel)
        return count;
    return 0;
}

Sint32 gdFsReqGdRd(GDFS file, Sint32 count) {
    Sint32 start, end, channel;
    Uint32 mask;
    if (!file || !file->used)
        return GDD_ERR_ILLHNDL;
    if (file->wk->now_work)
        return 0;
    start = file->fad + file->ofs;
    end = file->fad + file->fsctsize;
    if (start >= end) {
        file->trnsed = 0;
        file->stat = GDD_STAT_COMPLETE;
        return 0;
    }
    if (start + count > end)
        count = end - start;
    if (!count) {
        file->trnsed = 0;
        file->stat = GDD_STAT_COMPLETE;
        return 0;
    }
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    channel = file->wk->dcf->readSectors(start, count);
    if (channel) {
        file->wk->now_work = file;
        file->gdchn = channel;
        file->rsize = count;
        file->stat = GDD_STAT_READ;
        file->trflag = 1;
        file->act = 4;
        file->trsize = 0;
        file->trnsed = 0;
        file->wk->dcf->exec();
    } else {
        file->stat = GDD_STAT_COMPLETE;
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    if (channel)
        return count;
    return 0;
}

Sint32 gdFsTrans32(GDFS file, Sint32 bytes, void *dest) {
    Uint32 mask;
    Sint32 result, code;
    if (!file || !file->used)
        return GDD_ERR_ILLHNDL;
    if ((Uint32)dest & 31)
        return GDD_ERR_32ALIGN;
    if (bytes & 31)
        return GDD_ERR_SIZE;
    if (file->act != 4)
        return GDD_ERR_NOTREAD;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    code = file->wk->dcf->transfer(file->gdchn, dest, bytes);
    if (!code) {
        file->trflag = 1;
        file->trsize = bytes;
        file->trnsed = 0;
        file->wk->dcf->exec();
        result = 0;
    } else {
        result = code == -1 ? GDD_ERR_SIZEOVER : GDD_ERR_BUSY;
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    return result;
}

Sint32 gdFsGetTransStat(GDFS file) {
    if (file && file->used)
        return file->trflag;
    return GDD_ERR_ILLHNDL;
}

Sint32 gdFsMovePickup(GDFS file) {
    Sint32 channel, sector;
    Uint32 mask;
    if (!file || !file->used)
        return GDD_ERR_ILLHNDL;
    if (file->wk->now_work)
        return GDD_ERR_BUSY;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    sector = file->fad + file->ofs;
    channel = file->wk->dcf->seek(sector);
    if (channel) {
        file->gdchn = channel;
        file->stat = GDD_STAT_SEEK;
        file->act = 2;
        file->wk->now_work = file;
        file->wk->dcf->exec();
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    if (channel)
        return gdFsWaitCompleteReq(file);
    return GDD_ERR_BUSY;
}

Sint32 gdFsGetStat(GDFS file) {
    if (file && file->used)
        return file->stat;
    return GDD_ERR_ILLHNDL;
}

Sint32 gdFsGetNumRd(GDFS file) {
    if (file && file->used)
        return file->trnsed;
    return 0;
}

Sint32 gdFsStopRd(GDFS file) {
    Uint32 start, mask, savedMask;
    Sint32 result;
    if (!file || !file->used)
        return GDD_ERR_ILLHNDL;
    if (file->stat != GDD_STAT_READ && file->stat != GDD_STAT_BUSY) {
        file->stat = GDD_STAT_IDLE;
        return GDD_ERR_OK;
    }
    if (file->wk->now_work != file)
        return GDD_ERR_BUSY;
    start = syTmrGetCount();
    while (file->gdchn_wait != 1) {
        if (file->stat != GDD_STAT_READ && file->stat != GDD_STAT_BUSY) {
            file->stat = GDD_STAT_IDLE;
            return GDD_ERR_OK;
        }
        if (syTmrDiffCount(start, syTmrGetCount()) > 15625000)
            return GDD_ERR_TOUT;
        file->wk->liftbl->execServer();
    }
    start = syTmrGetCount();
    while (syTmrDiffCount(start, syTmrGetCount()) < 1563)
        ;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    do {
        if (file->stat != GDD_STAT_READ && file->stat != GDD_STAT_BUSY) {
            file->stat = GDD_STAT_IDLE;
            result = GDD_ERR_OK;
            break;
        }
        if (file->wk->now_work != file) {
            result = GDD_ERR_BUSY;
            break;
        }
        file->wk->dcf->abort(file->gdchn);
        file->act = 3;
        savedMask = mask << 4;
        writeStatusRegister((readStatusRegister() & ~0xf0) | savedMask);
        return gdFsWaitCompleteReq(file);
    } while (0);
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    return result;
}

Sint32 gdFsGetErrStat(GDFS file) {
    if (file && file->used)
        return file->err;
    return 0;
}

void gdFsEntryRdEndFunc(GDFS file, GDFS_FUNC callback, void *arg) {
    Uint32 mask;
    if (!file || !file->used)
        return;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    file->rdendcb = callback;
    file->rdcb_1st = arg;
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
}

void gdFsEntryTrEndFunc(GDFS file, GDFS_FUNC callback, void *arg) {
    Uint32 mask;
    if (!file || !file->used)
        return;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    file->trendcb = callback;
    file->trcb_1st = arg;
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
}

void gdFsEntryErrFunc(GDFS file, GDFS_ERRFUNC callback, void *arg) {
    Uint32 mask;
    if (!file || !file->used)
        return;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    file->errcb = callback;
    file->errcb_1st = arg;
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
}

#endif
