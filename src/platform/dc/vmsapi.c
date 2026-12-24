#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "peripheral.h"
#include "sh4_interrupt.h"

typedef struct {
    unsigned char directoryEntry[32];
    unsigned int fileInfo[2];
    int port;
} BuFile;

typedef int (*BuCallback)(int port, int command, int result);

extern int vmsfs_c_init(unsigned drives);
extern int vmsfs_init(int drives, int count, void *work);
extern int vmsfs_c_exit(void);
extern int vmsfs_exit(void);
extern void vmsfs_c_synch(void);
extern int vmsfs_isready(void);
extern void vmsfs_c_execcallback(int port, int command, int result);
extern void vmsfs_c_setcompletecallback(BuCallback callback);
extern void vmsfs_c_setprogresscallback(BuCallback callback);
extern void vmsfs_c_setcallbackparam(void *param);
extern int vmsfs_ismount(int port);
extern int vmsfs_c_getstate(int port);
extern void vmsfs_c_setparam(int port, unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, unsigned f);
extern void vmsfs_c_setfunc(int port, int command);
extern void vmsfs_c_setvolume(int port, const void *volume);
extern void vmsfs_c_settime(int port, const void *time);
extern void vmsfs_c_setfname(int port, const char *name, const char *newName);
extern int vmsfs_getinfo(int port, void *info);
extern int vmsfs_diskfree(int port, int mode);
extern int vmsfs_findfirst(int port, void *entry);
extern int vmsfs_findnext(int port, void *entry);
extern int vmsfs_findfirst_ex(int port, void *entry, int mode);
extern int vmsfs_findnext_ex(int port, void *entry, int mode);
extern int vmsfs_xfind(int port, void *entry);
extern int vmsfs_fopen(int port, const char *name, BuFile *file);
extern int vmsfs_fcreate(int port, const char *name, int blocks, BuFile *file);
extern int vmsfs_xcreate(int port, const char *name, int blocks, BuFile *file);
extern int vmsfs_fsetparam(BuFile *file, unsigned short flags, unsigned char type);
extern int vmsfs_fisexist(int port, const char *name);
extern int vmsfs_fgetinfo(int port, const char *name, void *info);
extern int vmsfs_fgetsize(int port, const char *name);
extern int vmsfs_setwork(int port);
extern void vmsfs_setretry(int count);
extern void (*_vmsfs_dbg_out)(const char *, ...);
extern int vmsfs_unmount(int port);
extern int vmsfs_isformat(int port);
extern int buLastError[];
int buDriveMask;
void *buWork;
int buPreviousDrives;
int buCurrentDrives;
int buPendingMount;
int buPendingUnmount;

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
enum { BU_PROGRESS_COLUMNS = 20 };
#else
enum { BU_PROGRESS_COLUMNS = 24 };
#endif
int buInitializeFlag __attribute__((nocommon));
void (*_vmsfs_dbg_out)(const char *, ...) __attribute__((nocommon));
int buCapsFats[4] = {1, 2, 4, 8};
int buCapsDirs[4] = {13, 30, 60, 113};
int buProgMaxTbl[4][BU_PROGRESS_COLUMNS] = {
    {0, 17, 0, 285, 2, 0, 0, 2, 2, 0, 2, 0, 2, 2, 0, 256, 256, 2},
    {0, 30, 0, 570, 3, 0, 0, 3, 2, 0, 2, 0, 3, 3, 0, 512, 512, 2},
    {0, 57, 0, 1140, 2, 0, 0, 5, 2, 0, 2, 0, 5, 5, 0, 1024, 1024, 2},
    {0, 124, 0, 2295, 9, 0, 0, 9, 2, 0, 9, 0, 9, 9, 0, 2048, 2048, 9}
};

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char buBuild[] = "\nbu Ver 1.51 Build:Oct 21 2000 19:30:52\nVMS File System for Application(dynamic work alloc) ";
int buVersion = 0x10047;
#else
const char buBuild[] = "\nbu Ver 2.13 Build:Feb 20 2001 11:44:47\nVMS File System for Application(dynamic work alloc) ";
int buVersion = 0x20013;
#endif
const int buMaximumPort = 20;

void buExecServer(void);
int buMount(int port);
int buConnect(int port);
int buStat(int port);

void buInterruptHandler(void) {
    buExecServer();
}

int buInit(int drives, int count, void *work, void (*callback)(void)) {
    int result;
    unsigned mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    buDriveMask = count;
    buWork = work;
    buPreviousDrives = 0;
    buCurrentDrives = 0;
    buPendingMount = 0;
    buPendingUnmount = 0;
    vmsfs_c_init(count);
    result = vmsfs_init(drives, count, work);
    kdSetHandler(20, buExecServer);
    if (!result && callback)
        callback();
    buInitializeFlag = 1;
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    return result;
}

void buDisableServer(void) {
    unsigned mask = interruptMask();
    writeStatusRegister(readStatusRegister() | 0xf0);
    kdSetHandler(20, 0);
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
}

int buExitForce(void) {
    buInitializeFlag = 0;
    kdSetHandler(20, 0);
    vmsfs_c_exit();
    return vmsfs_exit();
}

int buExit(void) {
    int i;
    for (i = 0; i < 8; i++) {
        if (vmsfs_c_getstate(i))
            return -1;
    }
    return buExitForce();
}

void buExecServer(void) {
    int (*mount)(int);
    int i, bit, idle, changed;
    if (!buInitializeFlag)
        return;
    mount = buWork ? buMount : buConnect;
    vmsfs_c_synch();
    buPreviousDrives = buCurrentDrives;
    buCurrentDrives = vmsfs_isready() & buDriveMask;
    idle = 0;
    for (i = 0, bit = 1; i < 8; i++, bit <<= 1) {
        if (buStat(i) == 0)
            idle |= bit;
    }
    changed = (buCurrentDrives ^ buPreviousDrives) & buCurrentDrives;
    for (i = 0, bit = 1; i < 8; i++, bit <<= 1) {
        if (changed & bit) {
            if (idle & bit) {
                mount(i);
                buPendingMount &= ~bit;
            } else {
                buPendingMount |= bit;
            }
        }
        if ((idle & bit) && (buPendingMount & bit)) {
            mount(i);
            buPendingMount &= ~bit;
        }
    }
    changed = (buCurrentDrives ^ buPreviousDrives) & buPreviousDrives;
    for (i = 0, bit = 1; i < 8; i++, bit <<= 1) {
        if (changed & bit) {
            if (idle & bit) {
                vmsfs_c_execcallback(i, 2, 0);
                buPendingUnmount &= ~bit;
            } else {
                buPendingUnmount |= bit;
            }
        }
        if ((idle & bit) && (buPendingUnmount & bit)) {
            vmsfs_c_execcallback(i, 2, 0);
            buPendingUnmount &= ~bit;
        }
    }
}

void buSetCompleteCallback(BuCallback callback) {
    vmsfs_c_setcompletecallback(callback);
}

void buSetProgressCallback(BuCallback callback) {
    vmsfs_c_setprogresscallback(callback);
}

void buSetCallbackParam(void *param) {
    vmsfs_c_setcallbackparam(param);
}

int buGetVersion(void) {
    return buVersion;
}

int buIsReady(int port) {
    return vmsfs_ismount(port);
}

int buMount(int port) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, 0, 0, 0, 0, 0);
    vmsfs_c_setfunc(port, 1);
    return 0;
}

int buConnect(int port) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, 0, 0, 0, 0, 0);
    vmsfs_c_setfunc(port, 18);
    return 0;
}

int buRemount(int port) {
    return buMount(port);
}

int buUnmount(int port) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_unmount(port);
}

int buIsFormat(int port) {
    return vmsfs_isformat(port);
}

int buFormatDisk(int port, const void *volume, int mode, const void *date, unsigned flags) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)volume, mode, (unsigned)date, flags, 0);
    vmsfs_c_setvolume(port, volume);
    vmsfs_c_settime(port, date);
    vmsfs_c_setfunc(port, 3);
    return 0;
}

int buGetDiskInfo(int port, void *info) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_getinfo(port, info);
}

int buGetDiskFree(int port, int mode) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_diskfree(port, mode);
}

int buFindFirstFile(int port, void *entry) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_findfirst(port, entry);
}

int buFindNextFile(int port, void *entry) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_findnext(port, entry);
}

int buFindFirstFileEx(int port, void *entry, int mode) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_findfirst_ex(port, entry, mode);
}

int buFindNextFileEx(int port, void *entry, int mode) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_findnext_ex(port, entry, mode);
}

int buFindExecFile(int port, void *entry) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_xfind(port, entry);
}

int buOpenFile(int port, const char *name, BuFile *file) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_fopen(port, name, file);
}

int buCreateFile(int port, const char *name, int blocks, BuFile *file) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_fcreate(port, name, blocks, file);
}

int buCreateExecFile(int port, const char *name, int blocks, BuFile *file) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_xcreate(port, name, blocks, file);
}

int buSetFileParam(BuFile *file, unsigned short flags, unsigned char type) {
    if (vmsfs_c_getstate(file->port))
        return -1;
    return vmsfs_fsetparam(file, flags, type);
}

int buCloseFile(BuFile *file) {
    int port = file->port;
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, (unsigned)file, 1, 0, 0, 0, 0);
    vmsfs_c_setfunc(port, 4);
    return 0;
}

int buReadFile(BuFile *file, void *data, int blocks) {
    int port = file->port;
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, (unsigned)file, (unsigned)data, blocks, 0, 0, 0);
    vmsfs_c_setfunc(port, 5);
    return 0;
}

int buWriteFile(BuFile *file, void *data, int blocks) {
    int port = file->port;
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, (unsigned)file, (unsigned)data, blocks, 0, 0, 0);
    vmsfs_c_setfunc(port, 6);
    return 0;
}

int buDeleteFile(int port, const char *name) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)name, 0, 0, 0, 0);
    vmsfs_c_setfname(port, name, name);
    vmsfs_c_setfunc(port, 7);
    return 0;
}

int buDeleteFileEx(int port, const char *name, int mode) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)name, mode, 0, 0, 0);
    vmsfs_c_setfunc(port, 17);
    return 0;
}

int buSetFileAttr(int port, const char *name, unsigned short flags, unsigned char type) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)name, flags, type, 0, 0);
    vmsfs_c_setfname(port, name, name);
    vmsfs_c_setfunc(port, 10);
    return 0;
}

int buIsExistFile(int port, const char *name) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_fisexist(port, name);
}

int buGetFileInfo(int port, const char *name, void *info) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_fgetinfo(port, name, info);
}

int buStat(int port) {
    if (vmsfs_c_getstate(port))
        return -1;
    return 0;
}

int buGetLastError(int port) {
    if (vmsfs_c_getstate(port))
        return -1;
    return buLastError[port];
}

int buRenameFile(int port, const char *name, const char *newName) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)name, (unsigned)newName, 0, 0, 0);
    vmsfs_c_setfname(port, name, newName);
    vmsfs_c_setfunc(port, 8);
    return 0;
}

int buGetFileSize(int port, const char *name) {
    if (vmsfs_c_getstate(port))
        return -1;
    return vmsfs_fgetsize(port, name);
}

int buDefragDisk(int port, void *buffer) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)buffer, 0, 0, 0, 0);
    vmsfs_c_setfunc(port, 9);
    return 0;
}

int buLoadFile(int port, const char *name, void *data, int blocks) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)name, (unsigned)data, blocks, 0, 0);
    vmsfs_c_setfname(port, name, name);
    vmsfs_c_setfunc(port, 11);
    return 0;
}

int buSaveFile(int port, const char *name, void *data, int blocks, const void *date, unsigned flags) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)name, (unsigned)data, blocks, (unsigned)date, flags);
    vmsfs_c_setfname(port, name, name);
    vmsfs_c_settime(port, date);
    vmsfs_c_setfunc(port, 12);
    return 0;
}

int buSaveExecFile(int port, const char *name, void *data, int blocks, const void *date, unsigned flags) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)name, (unsigned)data, blocks, (unsigned)date, flags);
    vmsfs_c_setfname(port, name, name);
    vmsfs_c_settime(port, date);
    vmsfs_c_setfunc(port, 13);
    return 0;
}

int buLoadFileEx(int port, const char *name, void *data, int firstBlock, int blocks) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)name, (unsigned)data, firstBlock, blocks, 0);
    vmsfs_c_setfname(port, name, name);
    vmsfs_c_setfunc(port, 14);
    return 0;
}

int buRewriteExecFile(int port, const char *name, void *data, int firstBlock, int blocks) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)name, (unsigned)data, firstBlock, blocks, 0);
    vmsfs_c_setfname(port, name, name);
    vmsfs_c_setfunc(port, 20);
    return 0;
}

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int buRewriteFile(int port, const char *name, void *data, int firstBlock, int blocks) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)name, (unsigned)data, firstBlock, blocks, 0);
    vmsfs_c_setfname(port, name, name);
    vmsfs_c_setfunc(port, 24);
    return 0;
}

#endif

int buReadDiskImage(int port, void *data) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)data, 0, 0, 0, 0);
    vmsfs_c_setfunc(port, 15);
    return 0;
}

int buWriteDiskImage(int port, void *data) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)data, 0, 0, 0, 0);
    vmsfs_c_setfunc(port, 16);
    return 0;
}

void buSetPrintFunc(void (*print)(const char *, ...)) {
    _vmsfs_dbg_out = print;
}

void buSetRetryCount(int count) {
    vmsfs_setretry(count);
}

int buMountDisk(int port) {
    int result = vmsfs_setwork(port);
    if (!result)
        result = buMount(port);
    return result;
}

int buUnmountDisk(int port) {
    return buUnmount(port);
}

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int buCommand23(int port, void *data, int mode) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)data, mode, 0, 0, 0);
    vmsfs_c_setfunc(port, 23);
    return 0;
}

int buCommand21(int port, void *data) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)data, 0, 0, 0, 0);
    vmsfs_c_setfunc(port, 21);
    return 0;
}

int buCommand22(int port, void *data) {
    if (vmsfs_c_getstate(port))
        return -1;
    vmsfs_c_setparam(port, port, (unsigned)data, 0, 0, 0, 0);
    vmsfs_c_setfunc(port, 22);
    return 0;
}

const Uint8 buVmsPorts[16] = { 1, 2, 7, 8, 13, 14, 19, 20 };

int buGetBankCount(int port) {
    const PDS_PERIPHERALINFO *device = kdGetDeviceInfo(buVmsPorts[port]);
    if ((Uint8)device->product_name[0] != 'B')
        return 1;
    if ((Uint8)device->product_name[1] != 'A')
        return 1;
    if ((Uint8)device->product_name[2] != 'N')
        return 1;
    if ((Uint8)device->product_name[3] == 'K')
        return 4;
    return 1;
}

int buIsMultiBank(int port) {
    if (buGetBankCount(port) == 4)
        return 1;
    return 0;
}

int buIsVisualMemory(int port) {
    const PDS_PERIPHERALINFO *device = kdGetDeviceInfo(buVmsPorts[port]);
    const Uint32 functions = PDD_DEVTYPE_STORAGE | PDD_DEVTYPE_LCD | PDD_DEVTYPE_TIMER;
    if ((device->type & functions) == functions)
        return 1;
    return 0;
}
#endif

#endif
