#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "gd_driver.h"

Sint32 gdFsReadWG(Sint32 fad, Sint32 count, void *dest) {
    GDFS file = gdFsReopenHn(gdg_fs_work->syshdl, 0, fad, count * GDD_FS_SCTSIZE);
    if (!file)
        return GDD_ERR_BUSY;
    return gdFsRead(file, count, dest);
}

Sint32 gdFsInit(Sint32 handles, void *work, Sint32 entries, void *buffer) {
    return gdFsInitOvl(handles, work, entries, buffer);
}

Sint32 gdFsLoadDirG(const char *name, GDFS_DIRREC dir);

Sint32 gdFsLoadDirFastG(const char *name, GDFS_DIRREC dir) {
    return gdFsLoadDirG(name, dir);
}

Sint32 gdFsGetGlobalErrG(void) {
    return gdg_fs_work->errstat;
}

GDFS gdFsGetWorkHnG(void) {
    return gdg_fs_work->now_work;
}

GDFS gdFsGetSysHnG(void) {
    return gdg_fs_work->syshdl;
}

typedef struct {
    Sint16 enabled;
    Sint16 flags;
    Sint32 fad;
    char name[16];
} GD_MOUNT_DIR;

/* Q subchannel data includes the index after the public audio fields. */
typedef struct {
    GDFS_DAINFO info;
    Sint32 index;
} GD_AUDIO_SUBCODE;

GD_MOUNT_DIR gdMountDirectory;
GD_MOUNT_DIR *gdDiscRoot;
GDFS_WORK *gdg_fs_work = 0;
long gdSyncHandler = 0;
long gdDmaHandler = 0;
Sint8 gdVersion[32];
Sint32 gdReadSpeed, gdStandby, gdRetries;
extern const Sint16 gdDefaultTransfer;
const char gdPathSeparators[] = "/\\";
const char gdVolumeId[] = "CD001";

extern long syChainAddHandler(short code, void (*func)(void *), unsigned long pri, void *arg);
extern void syChainDeleteHandler(long id);
extern void gdGdcG1DmaEnd(GDFS_FUNC callback, void *arg);
extern void gdFsCopy(const void *source, void *dest, Sint32 size);
extern Sint32 gdFsCompare(const char *a, const char *b, Sint32 count);
extern Sint32 gdFsNameLength(const char *name, const char *stop);
extern Sint32 gdFsParseRecord(const void *record, GDFS_DIRREC_ENT *entry);
extern Sint32 gdFsFindRecord(const char *name, GDFS_DIRREC dir, Sint32 flag);
extern Sint32 gdFsDecodeAudio(void *sector, GD_AUDIO_SUBCODE *audio);
Sint32 gdFsGetDirInfoG(const char *name, GDFS_DIRINFO *info);

// @verified - d
Sint32 gdFsReadInt(const void *data) {
    const Uint8 *bytes = data;

    return bytes[0] | (bytes[1] << 8) | (bytes[2] << 16) | (bytes[3] << 24);
}

// @verified - d
Sint32 gdFsIsVolume(const void *data) {
    const char *id = gdVolumeId;
    const char *sector = (const char *)data + 1;
    int i;

    for (i = 0; i < 5; i++) {
        if (*id++ != *sector++)
            return 0;
    }
    return 1;
}

// @verified - d
Sint32 gdFsSetGlobalErrG(Sint32 error) {
    gdg_fs_work->errstat = error;
    return 1;
}

// @verified - d
void gdFsSetParent(GDFS_DIRREC dir) {
    if (dir && dir->dir_num > 1)
        dir->dirrec_tbl[1].fad = dir->dirrec_tbl[0].fad;
}

Sint32 gdFsCheckCommand(void) {
    Sint32 data[3], transferred, status, result, channel;
    GD_AUDIO_SUBCODE audio;
    GDFS file;
    Sint16 action;
    gdg_fs_work->f_svr = 1;
    file = gdg_fs_work->now_work;
    channel = file ? file->gdchn : 0;
    status = gdg_fs_work->dcf->status(channel, data);
    if (file) {
        switch (status) {
        case GDD_STAT_IDLE:
        case GDD_STAT_COMPLETE:
            action = file->act;
            gdg_fs_work->now_work = 0;
            file->stat = status;
            file->gdchn = 0;
            file->act = 0;
            if (status != GDD_STAT_COMPLETE)
                break;
            if (action == 1) {
                file->trnsed = data[0];
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                file->ofs += file->rsize;
                file->trflag = 2;
#else
                file->trflag = 2;
                if ((Uint32)file->trnsed != ((Uint32)file->rsize << 11)) {
                    file->stat = GDD_STAT_ERR;
                    file->err = GDD_ERR_READ;
                    file->ex_errcode = 0;
                    goto error;
                }
                file->ofs += file->rsize;
#endif
                if (file->rdendcb)
                    file->rdendcb(file->rdcb_1st);
            } else if (action == 3) {
                file->trflag = 2;
            } else if (action == 4) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                if (data[0] != file->trsize) {
                    file->stat = GDD_STAT_ERR;
                    file->err = GDD_ERR_READ;
                    file->ex_errcode = 0;
                    goto error;
                }
#endif
                file->trnsed = file->trsize;
                file->ofs += file->rsize;
                file->trflag = 2;
            } else if (action == 7) {
                if (gdFsDecodeAudio(gdg_fs_work->sctbuf, &audio)) {
                    file->stat = GDD_STAT_ERR;
                    file->err = GDD_ERR_READ;
                    file->ex_errcode = 0;
                    goto error;
                }
                ((GDFS_DAINFO *)file->fad)->track = audio.info.track;
                ((GDFS_DAINFO *)file->fad)->min = audio.info.min;
                ((GDFS_DAINFO *)file->fad)->sec = audio.info.sec;
                ((GDFS_DAINFO *)file->fad)->frame = audio.info.frame;
                ((GDFS_DAINFO *)file->fad)->fad = audio.info.fad & 0xffffff;
            } else if (action == 8) {
                result = gdg_fs_work->dcf->setMode((Sint32)&gdReadSpeed, (Sint32)&gdStandby,
                                                   file->fid, (Sint32)&gdRetries);
                if (result) {
                    file->gdchn = result;
                    file->stat = GDD_STAT_BUSY;
                    file->act = 6;
                    gdg_fs_work->now_work = file;
                } else {
                    file->stat = GDD_STAT_ERR;
                    file->err = GDD_ERR_RECOVER;
                    file->ex_errcode = 0;
                    *(Sint32 *)file->fid = 0;
                    goto error;
                }
            }
            break;
        case 0x41:
            result = gdg_fs_work->dcf->transferStatus(file->gdchn, &transferred);
            if (!result) {
                if (transferred > 0)
                    file->trflag = 0;
                else
                    file->trflag = 2;
                file->trnsed = file->trsize;
            } else if (result == 1) {
                file->trnsed = transferred;
            }
            break;
        case GDD_STAT_BUSY:
            file->gdchn_wait = data[2];
            if (file->act == 1)
                file->trnsed = data[0];
            break;
        case 0x43:
            break;
        case GDD_STAT_ERR:
        case 0x40:
            file->stat = status;
            file->err = data[0];
            file->ex_errcode = data[1];
            file->gdchn = 0;
            gdg_fs_work->now_work = 0;
            if (file->err == GDD_ERR_NOTREADY) {
                if (file->ex_errcode == 0x3a) {
                    result = gdFsGetDrvStatG();
                    if (result == 6 || !result)
                        file->err = GDD_ERR_TRAYOPEND;
                } else if (file->ex_errcode == 0x104) {
                    file->err = GDD_ERR_CHECKBUSY;
                }
            }
        error:
            if (file->err == GDD_ERR_TRAYOPEND || file->err == GDD_ERR_UNITATTENT)
                gdg_fs_work->istray = 1;
            if (gdg_fs_work->g_errcb)
                gdg_fs_work->g_errcb(gdg_fs_work->g_errcb_1st, file->err);
            if (file->errcb)
                file->errcb(file->errcb_1st, file->err);
            break;
        default:
            file->stat = status & 255;
            file->gdchn = 0;
            gdg_fs_work->now_work = 0;
            break;
        }
    }
    gdg_fs_work->f_svr = 0;
    return status;
}

void gdFsExecServerG(void) {
    gdg_fs_work->dcf->exec();
    if (gdg_fs_work->now_work)
        gdFsCheckCommand();
}

static void gdFsOnDma(void *work) {
    GDFS file = ((GDFS_WORK *)work)->now_work;
    GDFS_FUNC func = 0;
    void *arg = 0;
    if (file && file->trendcb) {
        func = file->trendcb;
        arg = file->trcb_1st;
    }
    gdGdcG1DmaEnd(func, arg);
}

static void gdFsOnSync(void *work) {
    if (((GDFS_WORK *)work)->f_svr != 1)
        gdFsExecServerG();
}

static __inline__ Sint32 gdFsSystemCommand(GDFS file, Sint32 command) {
    file->gdchn = command;
    file->stat = GDD_STAT_BUSY;
    file->wk->now_work = file;
    return gdFsWaitCompleteReq(file);
}

// @verified - d
Sint32 gdFsGetTocG(Sint32 session, void *dest) {
    GDFS file = gdFsReopenHn(gdg_fs_work->syshdl, 0, 0, 0);
    Sint32 command;
    Uint32 mask;
    if (!file)
        return GDD_ERR_BUSY;
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    command = gdg_fs_work->dcf->toc(session, dest);
    if (command) {
        file->gdchn = command;
        file->stat = GDD_STAT_BUSY;
        file->wk->now_work = file;
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    if (command)
        return gdFsWaitCompleteReq(file);
    return GDD_ERR_BUSY;
}

Sint32 gdFsReadDirectory(Uint8 *buffer, Sint32 fad, GDFS_DIRREC dir, Sint32 size) {
    GDFS_DIRREC_ENT *entry = dir->dirrec_tbl;
    Sint32 count, capacity, length, result;
    Uint8 *record;
    if (dir->dir_fad == fad)
        return GDD_ERR_OK;
    dir->dir_fad = fad;
    count = 0;
    capacity = dir->max_ent;
    while (size > 0) {
        result = gdFsReadWG(fad, 1, buffer);
        if (result) {
            dir->dir_fad = 0;
            return result;
        }
        record = buffer;
        do {
            if (count >= capacity)
                break;
            length = gdFsParseRecord(record, entry);
            if (!length)
                break;
            if (!count && entry->fsize != size)
                size = entry->fsize;
            record += length;
            entry++;
            count++;
        } while (record < buffer + GDD_FS_SCTSIZE);
        if (count >= capacity)
            break;
        size -= GDD_FS_SCTSIZE;
        fad++;
    }
    dir->dir_num = count;
    if (count == capacity && size) {
        if (size != GDD_FS_SCTSIZE) {
            dir->dir_fad = 0;
            return GDD_ERR_DIROVER;
        }
        if (record < buffer + GDD_FS_SCTSIZE && *record) {
            dir->dir_fad = 0;
            return GDD_ERR_DIROVER;
        }
    }
    return GDD_ERR_OK;
}

/* ISO path-table records contain an eight-byte header followed by an even-padded directory name. */
static __inline__ Sint32 gdFsPathRecordSize(const Uint8 *entry) {
    Sint32 length = *entry;
    Sint32 padding = *entry & 1;
    Sint32 overhead = 8 + padding;
    return length + overhead;
}

Sint32 gdFsSearchPath(Uint8 *buffer, Sint32 fad, Sint32 size, const char *path) {
    Uint32 index, parent;
    Sint32 length, used;
    Uint8 *cursor, *entry;
    Uint16 id;
    entry = buffer;
    index = 1;
    parent = 1;
    used = 0;
    cursor = entry + GDD_FS_SCTSIZE;
    length = 0;
    ++path;
    do {
        Sint32 bytes;
        entry = cursor;
        if (cursor >= buffer + GDD_FS_SCTSIZE || cursor + gdFsPathRecordSize(cursor) >= buffer + GDD_FS_SCTSIZE) {
            /* Keep the split record immediately before the next sector. */
            Uint8 *start = cursor - GDD_FS_SCTSIZE;
            Sint32 left = buffer - start;
            entry = buffer - left;
            gdFsCopy(cursor, entry, left);
            if (gdFsReadWG(fad, 1, buffer))
                return 0;
            ++fad;
            cursor = entry;
        }
        gdFsCopy(entry + 6, &id, 2);
        if (id == parent && (index == 1 || (*entry == length &&
            gdFsCompare((char *)entry + 8, path, length)))) {
            parent = index;
            path += length;
            if (!*path)
                return gdFsReadInt(entry + 2);
            if (index != 1)
                ++path;
            length = gdFsNameLength(path, gdPathSeparators);
        }
        ++index;
        bytes = gdFsPathRecordSize(entry);
        used += bytes;
        cursor += bytes;
    } while (used < size);
    return 0;
}

Sint32 gdFsSearchMountedPath(Uint8 *buffer, Sint32 fad, Sint32 size, const char *path, const char *prefix) {
    Uint32 index, parent;
    Sint32 length, used;
    Uint8 *cursor, *entry;
    Uint16 id;
    Sint32 mounted = 1, prefixLength = 0;
    const char *p = prefix;
    while (*p++)
        ++prefixLength;
    index = 1;
    parent = 1;
    used = 0;
    cursor = entry = buffer + GDD_FS_SCTSIZE;
    length = 0;
    ++path;
    do {
        Sint32 bytes;
        entry = cursor;
        if (cursor >= buffer + GDD_FS_SCTSIZE || cursor + gdFsPathRecordSize(cursor) >= buffer + GDD_FS_SCTSIZE) {
            /* Keep the split record immediately before the next sector. */
            Uint8 *start = cursor - GDD_FS_SCTSIZE;
            Sint32 left = buffer - start;
            entry = buffer - left;
            gdFsCopy(cursor, entry, left);
            if (gdFsReadWG(fad, 1, buffer))
                return 0;
            ++fad;
            cursor = entry;
        }
        gdFsCopy(entry + 6, &id, 2);
        if (id == parent) {
            if (index != 1) {
                const char *component;
                Sint32 count;
                if (mounted == 1) {
                    count = prefixLength;
                    component = prefix;
                } else {
                    count = length;
                    component = path;
                }
                if (*entry != count || !gdFsCompare((char *)entry + 8, component, count))
                    goto next;
                if (!mounted)
                    path += length;
                if (!*path)
                    return gdFsReadInt(entry + 2);
                if (mounted == 1)
                    mounted = 0;
                else if (index != 1)
                    ++path;
                length = gdFsNameLength(path, gdPathSeparators);
            }
            parent = index;
        }
    next:
        ++index;
        bytes = gdFsPathRecordSize(entry);
        used += bytes;
        cursor += bytes;
    } while (used < size);
    return 0;
}

Sint32 gdFsSetDirG(GDFS_DIRREC dir) {
    GDFS_DIRREC current = gdg_fs_work->curdir;
    Sint32 capacity = current->max_ent;
    Sint32 count = dir->dir_num;
    Sint32 n = count < capacity ? count : capacity;
    GDFS_DIRREC_ENT *source;
    GDFS_DIRREC_ENT *dest;
    Sint32 i;
    current->dir_fad = dir->dir_fad;
    i = 0;
    source = dir->dirrec_tbl;
    dest = current->dirrec_tbl;
    for (; i < n; i++)
        gdFsCopy(source++, dest++, sizeof(GDFS_DIRREC_ENT));
    current->dir_num = i;
    if (capacity < count)
        return GDD_ERR_DIROVER;
    return GDD_ERR_OK;
}

Sint32 gdFsGetDirInfoG(const char *name, GDFS_DIRINFO *info) {
    GDFS_DIRREC_ENT *entry;
    Sint32 id = gdFsFindRecord(name, gdg_fs_work->curdir, 0);
    if (!id)
        return GDD_ERR_NOTFOUND;
    entry = gdg_fs_work->curdir->dirrec_tbl;
    entry += id - 1;
    info->fad = entry->fad + 150;
    info->fsize = entry->fsize;
    info->flag = entry->flag;
    return GDD_ERR_OK;
}

Sint32 gdFsMount(void) {
    Sint32 cmd, status[2], result, fad, size, i;
    GDFS file;
    GDFS_DIRINFO info;
    Uint32 number;
    const char *boot, *source;
    char *name;
    Sint32 value, tocError = 0;
    Uint32 mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    if (!gdSyncHandler)
        gdSyncHandler = syChainAddHandler(0x900, gdFsOnSync, 0x50, gdg_fs_work);
    if (!gdDmaHandler)
        gdDmaHandler = syChainAddHandler(0xa40, gdFsOnDma, 0x10, gdg_fs_work);

    file = gdFsReopenHn(gdg_fs_work->syshdl, 0, 0, 0);
    if (!file) {
        value = GDD_ERR_RESET;
        goto done;
    }
    cmd = gdg_fs_work->dcf->initDisc();
    if (!cmd) {
        value = GDD_ERR_RESET;
        goto done;
    }
    result = gdFsSystemCommand(file, cmd);
    if (!gdg_fs_work->dcf->driveStatus(status))
        goto driveError;
    if (result) {
        if (result == GDD_ERR_NOTREADY && status[0] == 6)
            value = GDD_ERR_TRAYOPEND;
        else
            value = result;
        goto done;
    }
    if (status[1] != 0x80)
        goto mediaError;

    file = gdFsReopenHn(gdg_fs_work->syshdl, 0, 0, 0);
    if (!file) {
        value = GDD_ERR_RESET;
        goto done;
    }
    gdg_fs_work->gdc_ver = 0;
    cmd = gdg_fs_work->dcf->version(gdVersion);
    if (cmd) {
        result = gdFsSystemCommand(file, cmd);
        if (!result) {
            GDFS_WORK *work = gdg_fs_work;
            value = gdVersion[12] - '0';
            work->gdc_ver |= value << 16;
            number = gdVersion[14] - '0';
            work->gdc_ver |= number << 8;
            work->gdc_ver |= gdVersion[15] - '0';
        }
    }

    /* The TOC error takes precedence after releasing the interrupt mask. */
    gdFsGetTocG(1, gdg_fs_work->sctbuf);
    number = gdg_fs_work->sctbuf[2] & 0xffffff;
    if (number != 45150)
        tocError = -51;
    result = gdFsReadWG(45166, 1, gdg_fs_work->sctbuf);
    if (result) {
        value = GDD_ERR_MOUNT;
        goto done;
    }
    if (!gdFsIsVolume(gdg_fs_work->sctbuf)) {
        value = GDD_ERR_DISC;
        goto done;
    }
    gdg_fs_work->pathtbl_fad = gdFsReadInt((Uint8 *)gdg_fs_work->sctbuf + 140) + 150;
    gdg_fs_work->pathtbl_size = gdFsReadInt((Uint8 *)gdg_fs_work->sctbuf + 132);

    boot = (const char *)0x8c0080f0;
    gdDiscRoot = &gdMountDirectory;
    gdDiscRoot->enabled = boot[12];
    if (gdDiscRoot->enabled == 1) {
        gdDiscRoot->flags = boot[13];
        gdDiscRoot->fad = 0;
        name = gdDiscRoot->name;
        source = boot;
        for (i = 0; i < 12 && *source != ' '; i++)
            *name++ = *source++;
        *name = 0;
    }
    fad = gdFsReadInt((Uint8 *)gdg_fs_work->sctbuf + 158);
    fad += 150;
    size = gdFsReadInt((Uint8 *)gdg_fs_work->sctbuf + 166);
    gdg_fs_work->curdir->dir_fad = 0;
    result = gdFsReadDirectory((Uint8 *)gdg_fs_work->sctbuf, fad, gdg_fs_work->curdir, size);
    if (result == GDD_ERR_DIROVER)
        goto overflow;
    if (result) {
        value = GDD_ERR_MOUNT;
        goto done;
    }
    if (!gdg_fs_work->curdir->dir_num) {
        value = GDD_ERR_DISC;
        goto done;
    }
    if (gdDiscRoot->enabled == 1) {
        do {
            if (gdFsGetDirInfoG(gdDiscRoot->name, &info))
                goto lookupError;
        } while (0);
        gdDiscRoot->fad = info.fad;
        result = gdFsReadDirectory((Uint8 *)gdg_fs_work->sctbuf, gdDiscRoot->fad, gdg_fs_work->curdir, 1);
        if (result == GDD_ERR_DIROVER)
            goto overflow;
        if (result) {
            value = GDD_ERR_MOUNT;
            goto done;
        }
        if (!gdg_fs_work->curdir->dir_num) {
            value = GDD_ERR_DISC;
            goto done;
        }
        gdFsSetParent(gdg_fs_work->curdir);
    }
    gdg_fs_work->f_init = 1;
    value = GDD_ERR_OK;

done:
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    if (tocError)
        goto tocFailure;
    return value;

overflow:
    value = result;
    goto done;
lookupError:
    value = GDD_ERR_MOUNT;
    goto done;
mediaError:
    value = GDD_ERR_DISC;
    goto done;
driveError:
    value = GDD_ERR_RESET;
    goto done;
tocFailure:
    return tocError;
}

static __inline__ GDFS nextHandle(GDFS file) {
    return (GDFS)((Uint8 *)file + 96);
}

static __inline__ void gdFsInitHandles(void) {
    Sint32 i;
    GDFS file;
    for (i = 0, file = gdg_fs_work->hndlist; i < gdg_fs_work->max_open + 1; i++, file = nextHandle(file)) {
        file->used = 0;
        file->wk = gdg_fs_work;
    }
    gdg_fs_work->syshdl = gdg_fs_work->hndlist;
    gdg_fs_work->hndtbl = (GDFS)((Uint8 *)gdg_fs_work->hndlist + 96);
    gdFsCreateHnG(gdg_fs_work->syshdl, 0, 0, 0);
}

Sint32 gdFsInitG(Sint32 handles, void *work, Sint32 entries, void *buffer, GDFS_LIF *api) {
    GD_DCF *dcf;
    Uint32 mask;
    if (gdg_fs_work && gdg_fs_work->f_init == 1)
        return GDD_ERR_OK;
    if ((Uint32)work & 31)
        return GDD_ERR_32ALIGN;
    dcf = gdFsGetGdDcf();
    dcf->init();
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    gdg_fs_work = work;
    gdg_fs_work->f_init = 0;
    gdg_fs_work->f_svr = 0;
    gdg_fs_work->max_open = handles;
    gdg_fs_work->curdir = gdFsCreateDirhn(buffer, entries);
    gdg_fs_work->dcf = dcf;
    gdg_fs_work->now_work = 0;
    gdg_fs_work->daplayed = 0;
    gdg_fs_work->g_errcb = 0;
    gdg_fs_work->istray = 0;
    gdg_fs_work->liftbl = api;
    gdFsInitHandles();
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    return gdFsMount();
}

static __inline__ void gdFsCloseHandles(void) {
    Sint32 i;
    GDFS file;
    for (i = 0, file = gdg_fs_work->hndlist; i < gdg_fs_work->max_open + 1; file = nextHandle(file), i++)
        gdFsClose(file);
}

Sint32 gdFsReinitG(void) {
    Uint32 mask;
    if (!gdg_fs_work)
        return GDD_ERR_INIT;
    gdFsCloseHandles();
    mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    gdg_fs_work->dcf->init();
    gdg_fs_work->f_init = 0;
    gdg_fs_work->f_svr = 0;
    gdg_fs_work->now_work = 0;
    gdg_fs_work->daplayed = 0;
    gdg_fs_work->istray = 0;
    gdFsInitHandles();
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    return gdFsMount();
}

void gdFsFinishG(void) {
    if (gdSyncHandler)
        syChainDeleteHandler(gdSyncHandler);
    if (gdDmaHandler)
        syChainDeleteHandler(gdDmaHandler);
    gdSyncHandler = 0;
    gdDmaHandler = 0;
    gdFsCloseHandles();
    gdg_fs_work = 0;
}

Sint32 gdFsLoadDirG(const char *name, GDFS_DIRREC dir) {
    Sint32 fad, size, index, result;
    GDFS_DIRREC_ENT *entry;
    if (!dir)
        dir = gdg_fs_work->curdir;
    if (*name == '/' || *name == '\\') {
        if (gdDiscRoot->enabled == 1)
            index = gdFsSearchMountedPath((Uint8 *)gdg_fs_work->sctbuf + 64, gdg_fs_work->pathtbl_fad,
                                          gdg_fs_work->pathtbl_size, name, gdDiscRoot->name);
        else
            index = gdFsSearchPath((Uint8 *)gdg_fs_work->sctbuf + 64, gdg_fs_work->pathtbl_fad,
                                   gdg_fs_work->pathtbl_size, name);
        if (!index)
            return GDD_ERR_NOTFOUND;
        fad = index + 150;
        size = GDD_FS_SCTSIZE;
    } else {
        index = gdFsFindRecord(name, gdg_fs_work->curdir, 0);
        if (!index)
            return GDD_ERR_NOTFOUND;
        entry = gdg_fs_work->curdir->dirrec_tbl;
        entry += index - 1;
        if (!(entry->flag & 2))
            return GDD_ERR_NOTDIR;
        fad = entry->fad + 150;
        size = entry->fsize;
    }
    result = gdFsReadDirectory((Uint8 *)gdg_fs_work->sctbuf, fad, dir, size);
    if (gdDiscRoot->enabled == 1 && gdDiscRoot->fad == fad && (!result || result == GDD_ERR_DIROVER))
        gdFsSetParent(dir);
    return result;
}

// @verified - d
GDFS gdFsCreateHnG(GDFS file, Sint32 id, Sint32 fad, Sint32 size) {
    if (file->used)
        return 0;
    file->fid = id;
    file->fad = fad;
    file->fsize = size;
    file->fsctsize = (size + GDD_FS_SCTSIZE - 1) >> 11;
    file->ofs = 0;
    file->trnsed = 0;
    file->rsize = 0;
    file->trsize = 0;
    file->rdendcb = 0;
    file->trendcb = 0;
    file->errcb = 0;
    file->gdchn = 0;
    file->gdchn_wait = 0;
    file->ex_errcode = 0;
    file->act = 0;
    file->trflag = 0;
    file->used = 1;
    file->tmode = gdDefaultTransfer;
    file->stat = 0;
    file->err = 0;
    return file;
}

// @verified - d
GDFS gdFsOpenG(const char *name, GDFS_DIRREC dir) {
    Sint32 i, id;
    GDFS file;
    if (!dir)
        dir = gdg_fs_work->curdir;
    id = gdFsFindRecord(name, dir, 0);
    if (!id) {
        gdFsSetGlobalErrG(GDD_ERR_NOTFOUND);
        return 0;
    }
    for (i = 0, file = gdg_fs_work->hndtbl; i < gdg_fs_work->max_open; i++, file = nextHandle(file)) {
        if (!file->used) {
            GDFS_DIRREC_ENT *entry = dir->dirrec_tbl;
            entry += id - 1;
            gdFsCreateHnG(file, id, entry->fad + 150, entry->fsize);
            gdFsSetGlobalErrG(GDD_ERR_OK);
            return file;
        }
    }
    gdFsSetGlobalErrG(GDD_ERR_NOHNDL);
    return 0;
}

// @verified - d
GDFS gdFsOpenFastG(const char *name, GDFS_DIRREC dir) {
    return gdFsOpenG(name, dir);
}

// @verified - d
GDFS gdFsOpenRangeG(Sint32 start, Sint32 count) {
    Sint32 i;
    GDFS file;
    if (start < 45150) {
        gdFsSetGlobalErrG(GDD_ERR_ILLREQ);
        return 0;
    }
    for (i = 0, file = gdg_fs_work->hndtbl; i < gdg_fs_work->max_open; i++, file = nextHandle(file)) {
        if (!file->used) {
            gdFsCreateHnG(file, 0, start, count * GDD_FS_SCTSIZE);
            gdFsSetGlobalErrG(GDD_ERR_OK);
            return file;
        }
    }
    gdFsSetGlobalErrG(GDD_ERR_NOHNDL);
    return 0;
}

// @verified - d
Sint32 gdFsGetDrvStatG(void) {
    Sint32 status[2];

    if (!gdg_fs_work->dcf->driveStatus(status))
        return -1;
    return status[0];
}

const Sint16 gdDefaultTransfer = 1;

#endif
