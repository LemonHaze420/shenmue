#ifndef SHENMUE_DC_GD_DRIVER_H
#define SHENMUE_DC_GD_DRIVER_H

#include <sg_gd.h>
#include "sh4_interrupt.h"

struct GDS_FS_LIF {
    Sint32 reserved[3];
    Sint32 (*init)(Sint32 handles, void *work, Sint32 entries, void *buffer, GDFS_LIF *api);
    Sint32 (*reinit)(void);
    void (*finish)(void);
    Sint32 (*setGlobalErr)(Sint32 error);
    Sint32 (*readW)(Sint32 fad, Sint32 count, void *dest);
    Sint32 (*loadDir)(const char *name, GDFS_DIRREC dir);
    Sint32 (*loadDirFast)(const char *name, GDFS_DIRREC dir);
    Sint32 (*setDir)(GDFS_DIRREC dir);
    Sint32 (*getDirInfo)(const char *name, GDFS_DIRINFO *info);
    GDFS (*getWorkHn)(void);
    GDFS (*getSysHn)(void);
    GDFS (*createHn)(GDFS file, Sint32 id, Sint32 fad, Sint32 size);
    GDFS (*open)(const char *name, GDFS_DIRREC dir);
    GDFS (*openFast)(const char *name, GDFS_DIRREC dir);
    GDFS (*openRange)(Sint32 start, Sint32 count);
    void (*execServer)(void);
    Sint32 (*getGlobalErr)(void);
    Sint32 (*getToc)(Sint32 format, void *dest);
    Sint32 (*getDrvStat)(void);
    Sint32 (*reqDrvStat)(void);
    Sint32 (*daPlay)(Sint32 first, Sint32 last, Sint32 repeat);
    Sint32 (*daPlaySct)(Sint32 first, Sint32 last, Sint32 repeat);
    Sint32 (*daStop)(void);
    Sint32 (*daPause)(void);
    Sint32 (*daRelease)(Sint32 repeat);
    Sint32 (*daGetInfo)(GDFS_DAINFO *info);
    void (*entryErrFuncAll)(GDFS_ERRFUNC func, void *object);
    Bool (*isTrayOpen)(void);
};

struct GDS_DCF {
    Sint32 (*init)(void);
    Sint32 (*read)(Sint32 fad, Sint32 count, void *dest, Sint32 mode);
    Sint32 (*readSectors)(Sint32 fad, Sint32 count);
    Sint32 (*transfer)(Sint32 handle, void *dest, Sint32 bytes);
    Sint32 (*status)(Sint32 handle, Sint32 *status);
    Sint32 (*abort)(Sint32 handle);
    Sint32 (*seek)(Sint32 fad);
    Sint32 (*initDisc)(void);
    Sint32 (*driveStatus)(Sint32 *status);
    Sint32 (*transferStatus)(Sint32 handle, Sint32 *status);
    Sint32 (*play)(Sint32 first, Sint32 last, Sint32 repeat);
    Sint32 (*playSectors)(Sint32 first, Sint32 last, Sint32 repeat);
    Sint32 (*pause)(void);
    Sint32 (*resume)(Sint32 repeat);
    Sint32 (*toc)(Sint32 session, void *dest);
    Sint32 (*subcode)(Sint32 format, Sint32 bytes, void *dest);
    Sint32 (*exec)(void);
    void (*reset)(void);
    Sint32 (*setMode)(Sint32 speed, Sint32 standby, Sint32 readFlags, Sint32 retries);
    Sint32 (*version)(void *dest);
};

GD_DCF *gdFsGetGdDcf(void);
GDFS gdFsReopenHn(GDFS file, Sint32 id, Sint32 fad, Sint32 size);
Sint32 gdFsWaitCompleteReq(GDFS file);
Sint32 gdFsReadWG(Sint32 fad, Sint32 count, void *dest);
void gdFsExecServerG(void);

extern GDFS_WORK *gdg_fs_work;
GDFS gdFsCreateHnG(GDFS file, Sint32 id, Sint32 fad, Sint32 size);
Sint32 gdFsGetTocG(Sint32 session, void *dest);
Sint32 gdFsGetDrvStatG(void);

#endif
