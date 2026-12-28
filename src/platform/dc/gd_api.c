#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "gd_driver.h"

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *gdFsgBuild = "\ngdFs Ver 1.11 Build:Oct 21 2000 19:30:22\n";
#else
const char *gdFsgBuild = "\ngdFs Ver 1.12 Build:Feb 20 2001 11:45:09\n";
#endif

extern Sint32 gdFsInitG(Sint32 handles, void *work, Sint32 entries, void *buffer, GDFS_LIF *api);
extern Sint32 gdFsReinitG(void);
extern void gdFsFinishG(void);
extern Sint32 gdFsSetGlobalErrG(Sint32 error);
extern Sint32 gdFsReadWG(Sint32 fad, Sint32 count, void *dest);
extern Sint32 gdFsLoadDirG(const char *name, GDFS_DIRREC dir);
extern Sint32 gdFsLoadDirFastG(const char *name, GDFS_DIRREC dir);
extern Sint32 gdFsSetDirG(GDFS_DIRREC dir);
extern Sint32 gdFsGetDirInfoG(const char *name, GDFS_DIRINFO *info);
extern GDFS gdFsGetWorkHnG(void);
extern GDFS gdFsGetSysHnG(void);
extern GDFS gdFsOpenG(const char *name, GDFS_DIRREC dir);
extern GDFS gdFsOpenFastG(const char *name, GDFS_DIRREC dir);
extern GDFS gdFsOpenRangeG(Sint32 start, Sint32 count);
extern void gdFsExecServerG(void);
extern Sint32 gdFsGetGlobalErrG(void);
extern Sint32 gdFsGetTocG(Sint32 format, void *dest);
extern Sint32 gdFsGetDrvStatG(void);
extern Sint32 gdFsReqDrvStatG(void);
extern Sint32 gdFsDaPlayG(Sint32 first, Sint32 last, Sint32 repeat);
extern Sint32 gdFsDaPlaySctG(Sint32 first, Sint32 last, Sint32 repeat);
extern Sint32 gdFsDaStopG(void);
extern Sint32 gdFsDaPauseG(void);
extern Sint32 gdFsDaReleaseG(Sint32 repeat);
extern Sint32 gdFsDaGetInfoG(GDFS_DAINFO *info);
extern void gdFsEntryErrFuncAllG(GDFS_ERRFUNC func, void *object);
extern Bool gdFsIsTrayOpenG(void);

GDFS_LIF *gdg_fs_lif = 0;

const GDFS_LIF gdg_fs_lif_tbl = {
    {0, 0, 0},
    gdFsInitG, gdFsReinitG, gdFsFinishG, gdFsSetGlobalErrG,
    gdFsReadWG, gdFsLoadDirG, gdFsLoadDirFastG, gdFsSetDirG,
    gdFsGetDirInfoG, gdFsGetWorkHnG, gdFsGetSysHnG, gdFsCreateHnG,
    gdFsOpenG, gdFsOpenFastG, gdFsOpenRangeG, gdFsExecServerG,
    gdFsGetGlobalErrG, gdFsGetTocG, gdFsGetDrvStatG, gdFsReqDrvStatG,
    gdFsDaPlayG, gdFsDaPlaySctG, gdFsDaStopG, gdFsDaPauseG,
    gdFsDaReleaseG, gdFsDaGetInfoG, gdFsEntryErrFuncAllG, gdFsIsTrayOpenG
};

const Sint32 gdg_fs_pvd_fad = 45166;

Sint32 gdFsReadW(Sint32 fad, Sint32 count, void *dest) {
    if (gdg_fs_lif)
        return gdg_fs_lif->readW(fad, count, dest);
    return 0;
}

Sint32 gdFsSetGlobalErr(Sint32 error) {
    if (gdg_fs_lif)
        return gdg_fs_lif->setGlobalErr(error);
    return 0;
}

Sint32 gdFsGetGlobalErr(void) {
    if (gdg_fs_lif)
        return gdg_fs_lif->getGlobalErr();
    return 0;
}

Sint32 gdFsInitOvl(Sint32 handles, void *work, Sint32 entries, void *buffer) {
    gdg_fs_lif = (GDFS_LIF *)&gdg_fs_lif_tbl;
    return gdg_fs_lif->init(handles, work, entries, buffer, gdg_fs_lif);
}

Sint32 gdFsReinit(void) {
    if (gdg_fs_lif)
        return gdg_fs_lif->reinit();
    return GDD_ERR_INIT;
}

void gdFsFinish(void) {
    if (gdg_fs_lif) {
        gdg_fs_lif->finish();
        gdg_fs_lif = 0;
    }
}

GDFS gdFsCreateHn(GDFS file, Sint32 id, Sint32 fad, Sint32 size) {
    if (gdg_fs_lif)
        return gdg_fs_lif->createHn(file, id, fad, size);
    return 0;
}

Sint32 gdFsLoadDir(const char *name, GDFS_DIRREC dir) {
    if (gdg_fs_lif)
        return gdg_fs_lif->loadDir(name, dir);
    return 0;
}

Sint32 gdFsLoadDirFast(const char *name, GDFS_DIRREC dir) {
    if (gdg_fs_lif)
        return gdg_fs_lif->loadDirFast(name, dir);
    return 0;
}

Sint32 gdFsSetDir(GDFS_DIRREC dir) {
    if (gdg_fs_lif)
        return gdg_fs_lif->setDir(dir);
    return 0;
}

Sint32 gdFsGetDirInfo(const char *name, GDFS_DIRINFO *info) {
    if (gdg_fs_lif)
        return gdg_fs_lif->getDirInfo(name, info);
    return 0;
}

GDFS gdFsOpen(const char *name, GDFS_DIRREC dir) {
    if (gdg_fs_lif)
        return gdg_fs_lif->open(name, dir);
    return 0;
}

GDFS gdFsOpenFast(const char *name, GDFS_DIRREC dir) {
    if (gdg_fs_lif)
        return gdg_fs_lif->openFast(name, dir);
    return 0;
}

GDFS gdFsOpenRange(Sint32 start, Sint32 count) {
    if (gdg_fs_lif)
        return gdg_fs_lif->openRange(start, count);
    return 0;
}

GDFS gdFsGetWorkHn(void) {
    if (gdg_fs_lif)
        return gdg_fs_lif->getWorkHn();
    return 0;
}

GDFS gdFsGetSysHn(void) {
    if (gdg_fs_lif)
        return gdg_fs_lif->getSysHn();
    return 0;
}

void gdFsExecServer(void) {
    if (gdg_fs_lif)
        gdg_fs_lif->execServer();
}

void gdFsEntryErrFuncAll(GDFS_ERRFUNC func, void *object) {
    if (gdg_fs_lif)
        gdg_fs_lif->entryErrFuncAll(func, object);
}

Sint32 gdFsGetToc(Sint32 format, void *dest) {
    if (gdg_fs_lif)
        return gdg_fs_lif->getToc(format, dest);
    return 0;
}

Sint32 gdFsGetDrvStat(void) {
    if (gdg_fs_lif)
        return gdg_fs_lif->getDrvStat();
    return 0;
}

Sint32 gdFsReqDrvStat(void) {
    if (gdg_fs_lif)
        return gdg_fs_lif->reqDrvStat();
    return 0;
}

Sint32 gdFsDaPlay(Sint32 first, Sint32 last, Sint32 repeat) {
    if (gdg_fs_lif)
        return gdg_fs_lif->daPlay(first, last, repeat);
    return 0;
}

Sint32 gdFsDaPlaySct(Sint32 first, Sint32 last, Sint32 repeat) {
    if (gdg_fs_lif)
        return gdg_fs_lif->daPlaySct(first, last, repeat);
    return 0;
}

Sint32 gdFsDaStop(void) {
    if (gdg_fs_lif)
        return gdg_fs_lif->daStop();
    return 0;
}

Sint32 gdFsDaPause(void) {
    if (gdg_fs_lif)
        return gdg_fs_lif->daPause();
    return 0;
}

Sint32 gdFsDaRelease(Sint32 repeat) {
    if (gdg_fs_lif)
        return gdg_fs_lif->daRelease(repeat);
    return 0;
}

Sint32 gdFsDaGetInfo(GDFS_DAINFO *info) {
    if (gdg_fs_lif)
        return gdg_fs_lif->daGetInfo(info);
    return 0;
}

Bool gdFsIsTrayOpen(void) {
    if (gdg_fs_lif)
        return gdg_fs_lif->isTrayOpen();
    return 0;
}

#endif
