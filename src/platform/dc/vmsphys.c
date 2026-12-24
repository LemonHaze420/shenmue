#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "vmsfile.h"

enum {
    BU_MOUNT = 1,
    BU_FORMAT = 3,
    BU_CLOSE = 4,
    BU_DELETE = 7,
    BU_RENAME = 8,
    BU_SET_ATTRIBUTE = 10,
    BU_READ_DISK_IMAGE = 15,
    BU_DELETE_EX = 17,
    BU_CONNECT = 18
};

enum { VM_FILE = 0x33, VM_EXECUTABLE = 0xcc };
enum { VM_CHAIN_END = 0xfffa, VM_FREE_BLOCK = 0xfffc, VM_BAD_BLOCK = 0xffff };

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern const int buProgMaxTbl[4][20];
#else
extern const int buProgMaxTbl[4][24];
#endif
extern const int buCapsFats[4];
extern const int buCapsDirs[4];
VMMediaInfo vmsfsMediaInfo[8];
VMDriver vmsfsDriverWork;
VMDriver *vmsfsDriver;
int vmsfsMediaState[8];
VMFile vmsfsFiles[8];
int vmsfsFileCount;
int vmsfsFileError;
int vmsfsDriveCount;
char vmsfsMessage[512];
unsigned char vmsfsFormatBuffer[8][512];
unsigned char vmsfsConnectBuffer[512];
VMVolume vmsfsVolumes[8];

extern void (*_vmsfs_dbg_out)(const char *, ...);

typedef struct {
    int state;
    int progress;
    unsigned command;
    unsigned parameters[29];
} VMRequest;
extern VMRequest buVmsCmd[8];
int vmsfs_find_directory_block(int port, unsigned short value);

extern unsigned short vmsfs_getword_big(const void *data, int offset);
extern unsigned short vmsfs_getword_little(const void *data, int offset);
extern void vmsfs_setword_big(void *data, int offset, unsigned short value);
extern void vmsfs_setword_little(void *data, int offset, unsigned short value);
extern int buIsFormat(int port);
extern int vmsfs_c_progress(int port, unsigned command, int count, int total);
extern void vmsio_init(void);
extern void vmsio_exit(void);
extern int vmsio_isready(int port);
extern int vmsio_ismount(int port);
extern int vmsio_block_read(int port, int block, void *data);
extern void vmsfs_setretry(int count);
extern int vmsfs_mediainfo_retry(int port, VMMediaInfo *media);
extern int vmsfs_read_retry(int port, int block, void *data);
extern int vmsfs_write_retry(int port, int block, const void *data);

int vmsfs_mount2(int port);
int vmsfs_unmount(int port);
int vmsfs_command22(int port, unsigned mode);
int vmsfs_command23(int port, unsigned mode, unsigned *data, unsigned count);
int vmsfs_diskfree(int port, int executable);
int vmsfs_isformat(int port);
int vmsfs_delete_entry(int port, const char *name);
int vmsfs_find_unused_block(int port);
int vmsfs_find_used_block(int port, int first);
unsigned char *vmsfs_find_entry_by_block(int port, int block);
int vmsfs_check_fat(int port);
int vmsfs_read_directory(int port);
int vmsfs_write_directory_entry(int port);
int vmsfs_write_directory(int port);
int vmsfs_name_length(const char *name);
int vmsfs_name_equal(const char *first, const char *second);
void vmsfs_unpack_entry(const unsigned char *data, VMDirectoryEntry *entry);
int vmsfs_find_entry(int port, const char *name, VMDirectoryEntry *entry);
int vmsfs_find_executable(int port, VMDirectoryEntry *entry);
int vmsfs_find_free_entry(int port);
int vmsfs_read_root(int port);
int vmsfs_write_root(int port);
int vmsfs_read_fat(int port);
int vmsfs_write_fat(int port);
int vmsfs_find_fat_area(int port);
int vmsfs_flush_fat(int port);
int vmsfs_find_block(int port, unsigned short value);
int vmsfs_allocate_block(int port);
int vmsfs_check_unowned(int port, unsigned short block);
void vmsfs_set_chain(int port, int block, unsigned short value);
unsigned short vmsfs_next_block(int port, int block);
int vmsfs_mount_filesystem(int port);
unsigned char *vmsfs_directory_entry(int port, int index);
void vmsfs_mark_directory(int port, int index);
VMFile *vmsfs_open_handle(int port);
void vmsfs_close_handle(VMFile *file);
int vmsfs_validate_name(int port, const char *name);
int vmsfs_check_chain(int port, const char *name);
unsigned char vmsfs_to_bcd(unsigned value);
unsigned short vmsfs_from_bcd(unsigned value);
void vmsfs_pack_time(unsigned char *data, const unsigned char *time);
void vmsfs_unpack_time(unsigned char *time, const unsigned char *data);
int vmsfs_check_media(VMVolume *volume);
int vmsfs_fwrite1(VMFile *file, const unsigned char *data);
int vmsfs_xwrite1(VMFile *file, const unsigned char *data);
int vmsfs_read_block(VMFile *file, unsigned char *data);

static __inline__ void beginTransfer(int port, int count) {
    VMVolume *volume = &vmsfsVolumes[port];
    volume->operation = 1;
    volume->progress = count;
}

#define DEFINE_COMMAND_START(name, command) \
    static __inline__ void name(int port) { \
        VMVolume *volume = &vmsfsVolumes[port]; \
        volume->operation = 1; \
        volume->progress = buProgMaxTbl[volume->type][command]; \
    }

DEFINE_COMMAND_START(beginMount, BU_MOUNT)
DEFINE_COMMAND_START(beginFormat, BU_FORMAT)
DEFINE_COMMAND_START(beginClose, BU_CLOSE)
DEFINE_COMMAND_START(beginDelete, BU_DELETE)
DEFINE_COMMAND_START(beginRename, BU_RENAME)
DEFINE_COMMAND_START(beginSetAttribute, BU_SET_ATTRIBUTE)
DEFINE_COMMAND_START(beginReadDiskImage, BU_READ_DISK_IMAGE)
DEFINE_COMMAND_START(beginDeleteEx, BU_DELETE_EX)
DEFINE_COMMAND_START(beginConnect, BU_CONNECT)

static __inline__ void reportProgress(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    VMRequest *request = &buVmsCmd[port];
    vmsfs_c_progress(port, request->command, volume->operation++, volume->progress);
}

// @verified - d
int vmsfs_dpf(const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    vsprintf(vmsfsMessage, format, arguments);
    va_end(arguments);
    if (_vmsfs_dbg_out)
        _vmsfs_dbg_out(vmsfsMessage);
}

// @verified - d
void vmsfs_setdevicetype(int type) {
    int bigEndian = type & 1;
    vmsfsDriver->bigEndian = bigEndian;
    if (bigEndian == 1) {
        vmsfsDriver->getWord = vmsfs_getword_big;
        vmsfsDriver->setWord = vmsfs_setword_big;
    } else {
        vmsfsDriver->getWord = vmsfs_getword_little;
        vmsfsDriver->setWord = vmsfs_setword_little;
    }
}

int vmsfs_init_work_new(int capacity, int drives, void *work);
int vmsfs_init_work_normal(int capacity, int drives, void *work);

// @verified - d
int vmsfs_init(int capacity, int drives, void *work) {
    int i;
    unsigned bit;

    vmsfsDriver = &vmsfsDriverWork;
    for (i = 0; i < 8; ++i)
        vmsfsMediaState[i] = 0;
    vmsfsDriverWork.bigEndian = 0;
    vmsfsDriverWork.driveType = 0;
    vmsfsDriverWork.singleWork = 0;
    vmsfsDriverWork.getWord = 0;
    vmsfsDriverWork.setWord = 0;
    memset(vmsfsVolumes, 0, sizeof(VMVolume) * 8);
    vmsfs_setdevicetype(0);
    vmsfsDriveCount = 0;
    for (i = 0, bit = 1; i < 8; ++i, bit <<= 1) {
        if (drives & bit)
            ++vmsfsDriveCount;
    }
    if (work) {
        vmsfs_init_work_normal(capacity, drives, work);
        vmsfsDriver->singleWork = 0;
    } else {
        vmsfs_init_work_new(capacity, drives, work);
        vmsfsDriver->singleWork = 1;
    }
    vmsfsFileCount = 8;
    vmsfsFileError = 0;
    vmsfs_setretry(10);
    memset(vmsfsFiles, 0, sizeof(VMFile) * vmsfsFileCount);
    vmsio_init();
    return 0;
}

// @verified - d
int vmsfs_init_work_new(int capacity, int drives, void *work) {
    switch (capacity) {
    case 15:
        vmsfsDriver->driveType = 0;
        break;
    case 33:
        vmsfsDriver->driveType = 1;
        break;
    case 65:
        vmsfsDriver->driveType = 2;
        break;
    case 122:
        vmsfsDriver->driveType = 3;
        break;
    default:
        return -256;
    }
    return 0;
}

// @verified - d
int vmsfs_init_work_normal(int capacity, int drives, void *work) {
    VMVolume *volume = vmsfsVolumes;
    unsigned char *buffer;
    int fats, size, directories;
    int i;
    unsigned bit;

    switch (capacity) {
    case 15:
        vmsfsDriver->driveType = 0;
        fats = buCapsFats[0];
        directories = buCapsDirs[0];
        break;
    case 33:
        vmsfsDriver->driveType = 1;
        fats = buCapsFats[1];
        directories = buCapsDirs[1];
        break;
    case 65:
        vmsfsDriver->driveType = 2;
        fats = buCapsFats[2];
        directories = buCapsDirs[2];
        break;
    case 122:
        vmsfsDriver->driveType = 3;
        fats = buCapsFats[3];
        directories = buCapsDirs[3];
        break;
    default:
        return -256;
    }
    buffer = work;
    size = capacity * 512 + 32;
    for (i = 0, bit = 1; i < 8; ++i, bit <<= 1, ++volume) {
        if (bit & drives) {
            volume->connected = 1;
            volume->port = i;
            volume->media = &vmsfsMediaInfo[i];
            volume->rootLoaded = 0;
            volume->fatLoaded = 0;
            volume->directoryLoaded = 0;
            volume->work = buffer;
            volume->root = buffer + 32;
            volume->fat = buffer + 32 + 512;
            volume->directory = buffer + 32 + (fats + 1) * 512;
            volume->mounted = 0;
            volume->ready = 0;
            volume->rootBlocks = 1;
            volume->fatBlocks = fats;
            volume->directoryBlocks = directories;
            volume->headerSize = 32;
            memset(volume->reserved, 0, sizeof(volume->reserved));
            memset(volume->directoryDirty, 0, sizeof(volume->directoryDirty));
            memset(volume->work, 'G', 32);
            memset(volume->root, 'S', 32);
            memset(volume->fat, 'F', 32);
            memset(volume->directory, 'D', 32);
            buffer += size;
        }
    }
    return 0;
}

// @verified - d
int vmsfs_resetwork(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    memset(volume, 0, sizeof(VMVolume));
    volume->media = &vmsfsMediaInfo[port];
    return 0;
}

// @verified - d
int vmsfs_setwork(int port, unsigned char *work, int size) {
    VMVolume *volume;
    int fats, directories;

    if (!vmsfsDriver->singleWork)
        return -256;
    if (!work)
        return -256;
    volume = &vmsfsVolumes[port];
    switch (volume->type) {
    case 0:
        fats = buCapsFats[0];
        directories = buCapsDirs[0];
        break;
    case 1:
        fats = buCapsFats[1];
        directories = buCapsDirs[1];
        break;
    case 2:
        fats = buCapsFats[2];
        directories = buCapsDirs[2];
        break;
    case 3:
        fats = buCapsFats[3];
        directories = buCapsDirs[3];
        break;
    default:
        return -256;
    }
    if ((fats + directories + 1) * 512 + 32 > size)
        return -256;
    volume->connected = 1;
    volume->port = port;
    volume->media = &vmsfsMediaInfo[port];
    volume->rootLoaded = 0;
    volume->fatLoaded = 0;
    volume->directoryLoaded = 0;
    volume->work = work;
    volume->root = work + 32;
    volume->fat = work + 32 + 512;
    volume->directory = work + 32 + (fats + 1) * 512;
    volume->rootBlocks = 1;
    volume->fatBlocks = fats;
    volume->directoryBlocks = directories;
    volume->headerSize = 32;
    memset(volume->reserved, 0, sizeof(volume->reserved));
    memset(volume->directoryDirty, 0, sizeof(volume->directoryDirty));
    memset(volume->work, 'G', 32);
    memset(volume->root, 'S', 32);
    memset(volume->fat, 'F', 32);
    memset(volume->directory, 'D', 32);
    volume->media->userBlocks = volume->media->hiddenBlock;
    volume->mounted = 1;
    volume->ready = 1;
    return 0;
}

// @verified - d
int vmsfs_exit(void) {
    memset(vmsfsVolumes, 0, sizeof(VMVolume) * 8);
    vmsio_exit();
    return 0;
}

// @verified - d
int vmsfs_isready(void) {
    int i, bit, drives = 0;
    for (i = 0, bit = 1; i < 8; ++i, bit <<= 1) {
        if (vmsio_isready(i))
            drives |= bit;
    }
    return drives;
}

// @verified - d
int vmsfs_ismount(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    if (vmsio_ismount(port) && volume->mounted)
        return 1;
    return 0;
}

// @verified - d
int vmsfs_mount(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    int result;

    if (vmsfsDriver->singleWork == 1)
        return vmsfs_mount2(port);
    if (!vmsfsVolumes[port].connected)
        return -255;
    beginMount(port);
    reportProgress(port);
    if (vmsfs_mediainfo_retry(port, volume->media) < 0) {
        volume->ready = 0;
        volume->mounted = 0;
        return -255;
    }
    result = vmsfs_check_media(volume);
    if (result < 0)
        return -125;
    volume->media->userBlocks = volume->media->hiddenBlock;
    volume->ready = 1;
    volume->mounted = 1;
    result = 0;
    volume->rootLoaded = result;
    volume->fatLoaded = result;
    volume->directoryLoaded = result;
    return vmsfs_mount_filesystem(port);
}

// @verified - d
int vmsfs_connect(int port) {
    VMVolume *volume = &vmsfsVolumes[port];

    volume->media = &vmsfsMediaInfo[port];
    beginConnect(port);
    reportProgress(port);
    if (vmsfs_mediainfo_retry(port, volume->media) < 0) {
        volume->ready = 0;
        volume->mounted = 0;
        return -255;
    }
    if (vmsfs_check_media(volume) < 0)
        return -125;
    volume->media->userBlocks = volume->media->hiddenBlock;
    if (vmsio_block_read(port, 0, vmsfsConnectBuffer) < 0)
        return -255;
    volume->ready = 1;
    volume->rootLoaded = 0;
    volume->fatLoaded = 0;
    volume->directoryLoaded = 0;
    switch (volume->type) {
    case 0:
        return 15;
    case 1:
        return 33;
    case 2:
        return 65;
    case 3:
        return 122;
    }
    return -125;
}

// @verified - d
int vmsfs_mount2(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    if (!vmsfsVolumes[port].connected)
        return -255;
    beginMount(port);
    reportProgress(port);
    return vmsfs_mount_filesystem(port);
}

// @verified - d
int vmsfs_unmount(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    if (!vmsfsVolumes[port].connected)
        return -255;
    volume->ready = 0;
    volume->mounted = 0;
    volume->rootLoaded = 0;
    volume->fatLoaded = 0;
    volume->directoryLoaded = 0;
    volume->type = 0;
    return 0;
}

// @verified - d
int vmsfs_fgetinfo(int port, const char *name, VMFileInfo *info) {
    VMVolume *volume = &vmsfsVolumes[port];
    VMDirectoryEntry entry;

    if (!vmsfsVolumes[port].connected)
        return -255;
    if (!vmsio_isready(port)) {
        vmsfs_unmount(port);
        return -255;
    }
    if (!vmsio_ismount(port))
        return -255;
    if (!vmsfsVolumes[port].mounted)
        return -255;
    if (buIsFormat(port) < 0)
        return -253;
    if (vmsfs_find_entry(port, name, &entry) < 0)
        return -251;
    info->bytes = (volume->media->blockMask + 1) * entry.blocks;
    info->blocks = entry.blocks;
    info->executable = entry.type;
    info->flags = entry.flags;
    info->headerOffset = entry.headerOffset;
    if (entry.type == VM_EXECUTABLE)
        info->executable = 1;
    else
        info->executable = 0;
    vmsfs_unpack_time(info->time, entry.time);
    return 0;
}

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
// @verified - d
int vmsfs_format(int port, const unsigned char *label, int icon, const unsigned char *time, int full) {
    VMVolume *volume = &vmsfsVolumes[port];
    unsigned char packedTime[8];
    const unsigned char *source;
    unsigned char *buffer;
    int i, result, fatBlock, directoryBlock;

    if (!vmsfsVolumes[port].connected)
        return -255;
    if (full)
        beginFormat(port);
    else {
        VMVolume *request = &vmsfsVolumes[port];
        request->operation = 1;
        request->progress = buProgMaxTbl[request->type][BU_FORMAT] / 10;
    }
    if (!vmsio_ismount(port))
        return -255;
    if (!vmsfsVolumes[port].mounted)
        return -255;
    buffer = vmsfsFormatBuffer[port];
    memset(volume->root, 0, 512);
    result = vmsfs_write_retry(port, volume->media->rootBlock, volume->root);
    if (result < 0) {
        if (result == -192)
            return -127;
        return -255;
    }
    if (vmsfs_mediainfo_retry(port, volume->media) < 0)
        return -255;
    if (vmsfs_check_media(volume) < 0)
        return -125;
    volume->media->userBlocks = volume->media->hiddenBlock;
    memset(volume->root, 0, 512);
    memset(volume->root + 16, ' ', 32);
    source = label;
    for (i = 0; i < 32; ++i)
        volume->root[16 + i] = *source++;
    vmsfs_pack_time(packedTime, time);
    for (i = 0; i < 8; ++i)
        volume->root[48 + i] = packedTime[i];
    fatBlock = volume->media->fatBlock;
    directoryBlock = volume->media->directoryBlock;
    vmsfsDriver->setWord(volume->root, 0x42, volume->media->partition);
    volume->root[0x4e] = icon;
    volume->root[0x4f] = 0;
    vmsfsDriver->setWord(volume->root, 0x40, volume->media->lastBlock);
    vmsfsDriver->setWord(volume->root, 0x4a, directoryBlock);
    vmsfsDriver->setWord(volume->root, 0x46, fatBlock);
    vmsfsDriver->setWord(volume->root, 0x4c, volume->media->directoryBlocks);
    vmsfsDriver->setWord(volume->root, 0x48, volume->media->fatBlocks);
    vmsfsDriver->setWord(volume->root, 0x50, volume->media->hiddenBlock);
    vmsfsDriver->setWord(volume->root, 0x52, volume->media->hiddenBlocks);
    vmsfsDriver->setWord(volume->root, 0x54, volume->media->gameBlock);
    vmsfsDriver->setWord(volume->root, 0x56, volume->media->gameBlocks);
    vmsfsDriver->setWord(volume->root, 0x44, volume->media->lastBlock);
    memset(buffer, 0, 512);
    for (i = 0; i < volume->media->lastBlock; ++i) {
        if (full)
            result = vmsfs_write_retry(port, i, buffer);
        else
            result = 0;
        switch (result) {
        case -255:
            return -255;
        case -192:
            vmsfs_set_chain(port, i, VM_BAD_BLOCK);
            break;
        default:
            vmsfs_set_chain(port, i, VM_FREE_BLOCK);
            break;
        }
    }
    memset(volume->directory, 0, volume->media->directoryBlocks * 512);
    vmsfs_write_directory_entry(port);
    vmsfs_set_chain(port, volume->media->rootBlock, VM_CHAIN_END);
    for (i = 0; i < volume->media->fatBlocks; ++i)
        vmsfs_set_chain(port, volume->media->fatBlock + i, VM_CHAIN_END);
    vmsfs_set_chain(port, volume->media->rootBlock, VM_CHAIN_END);
    for (i = 0; i < volume->media->fatBlocks; ++i)
        vmsfs_set_chain(port, volume->media->fatBlock + i, VM_CHAIN_END);
    vmsfs_flush_fat(port);
    memset(volume->root, 0x55, 16);
    vmsfs_write_root(port);
    memset(volume->root, 0, 16);
    volume->fatLoaded = 0;
    volume->directoryLoaded = 0;
    volume->rootLoaded = 0;
    return vmsfs_mount_filesystem(port);
}
#else
// @verified - d
int vmsfs_format(int port, const unsigned char *label, int icon, const unsigned char *time, int full) {
    VMVolume *volume = &vmsfsVolumes[port];
    unsigned char packedTime[8];
    unsigned previousMode;
    const unsigned char *source;
    unsigned char *buffer;
    int i, result, fatBlock, directoryBlock;

    if (!vmsfsVolumes[port].connected)
        return -255;
    if (full)
        beginFormat(port);
    else {
        VMVolume *request = &vmsfsVolumes[port];
        request->operation = 1;
        request->progress = buProgMaxTbl[request->type][BU_FORMAT] / 10;
    }
    if (!vmsio_ismount(port))
        return -255;
    if (!vmsfsVolumes[port].mounted)
        return -255;
    buffer = vmsfsFormatBuffer[port];
    vmsfs_command23(port, 0, &previousMode, 0);
    vmsfs_command22(port, 1);
    memset(volume->root, 0, 512);
    result = vmsfs_write_retry(port, volume->media->rootBlock, volume->root);
    if (result < 0) {
        if (result == -192) {
            vmsfs_command22(port, previousMode);
            return -127;
        }
        vmsfs_command22(port, previousMode);
        return -255;
    }
    if (vmsfs_mediainfo_retry(port, volume->media) < 0) {
        vmsfs_command22(port, previousMode);
        return -255;
    }
    if (vmsfs_check_media(volume) < 0) {
        vmsfs_command22(port, previousMode);
        return -125;
    }
    volume->media->userBlocks = volume->media->hiddenBlock;
    memset(volume->root, 0, 512);
    memset(volume->root + 16, ' ', 32);
    source = label;
    for (i = 0; i < 32; ++i)
        volume->root[16 + i] = *source++;
    vmsfs_pack_time(packedTime, time);
    for (i = 0; i < 8; ++i)
        volume->root[48 + i] = packedTime[i];
    fatBlock = volume->media->fatBlock;
    directoryBlock = volume->media->directoryBlock;
    vmsfsDriver->setWord(volume->root, 0x42, volume->media->partition);
    volume->root[0x4e] = icon;
    volume->root[0x4f] = 0;
    vmsfsDriver->setWord(volume->root, 0x40, volume->media->lastBlock);
    vmsfsDriver->setWord(volume->root, 0x4a, directoryBlock);
    vmsfsDriver->setWord(volume->root, 0x46, fatBlock);
    vmsfsDriver->setWord(volume->root, 0x4c, volume->media->directoryBlocks);
    vmsfsDriver->setWord(volume->root, 0x48, volume->media->fatBlocks);
    vmsfsDriver->setWord(volume->root, 0x50, volume->media->hiddenBlock);
    vmsfsDriver->setWord(volume->root, 0x52, volume->media->hiddenBlocks);
    vmsfsDriver->setWord(volume->root, 0x54, volume->media->gameBlock);
    vmsfsDriver->setWord(volume->root, 0x56, volume->media->gameBlocks);
    vmsfsDriver->setWord(volume->root, 0x44, volume->media->lastBlock);
    memset(buffer, 0, 512);
    for (i = 0; i < volume->media->lastBlock; ++i) {
        if (full)
            result = vmsfs_write_retry(port, i, buffer);
        else
            result = 0;
        switch (result) {
        case -255:
            vmsfs_command22(port, previousMode);
            return -255;
        case -192:
            vmsfs_set_chain(port, i, VM_BAD_BLOCK);
            break;
        default:
            vmsfs_set_chain(port, i, VM_FREE_BLOCK);
            break;
        }
    }
    memset(volume->directory, 0, volume->media->directoryBlocks * 512);
    vmsfs_write_directory_entry(port);
    vmsfs_set_chain(port, volume->media->rootBlock, VM_CHAIN_END);
    for (i = 0; i < volume->media->fatBlocks; ++i)
        vmsfs_set_chain(port, volume->media->fatBlock + i, VM_CHAIN_END);
    vmsfs_set_chain(port, volume->media->rootBlock, VM_CHAIN_END);
    for (i = 0; i < volume->media->fatBlocks; ++i)
        vmsfs_set_chain(port, volume->media->fatBlock + i, VM_CHAIN_END);
    vmsfs_flush_fat(port);
    memset(volume->root, 0x55, 16);
    vmsfs_write_root(port);
    memset(volume->root, 0, 16);
    volume->fatLoaded = 0;
    volume->directoryLoaded = 0;
    volume->rootLoaded = 0;
    vmsfs_command22(port, previousMode);
    return vmsfs_mount_filesystem(port);
}
#endif

int vmsfs_find_block_down(int port, unsigned short value, int first, int last);

// @verified - d
int vmsfs_find_directory_block(int port, unsigned short value) {
    VMVolume *volume = &vmsfsVolumes[port];
    int root, fats, first, last, result;

    root = volume->media->rootBlock;
    fats = volume->media->fatBlocks;
    first = root;
    first -= fats;
    first -= volume->media->directoryBlocks;
    last = root - fats - 1;
    result = vmsfs_find_block_down(port, value, first, last);
    if (result > 0)
        return result;
    first = volume->media->hiddenBlock;
    last = first + volume->media->hiddenBlocks - 1;
    result = vmsfs_find_block_down(port, value, first, last);
    if (result > 0)
        return result;
    return -1;
}

// @verified - d
int vmsfs_find_block_down(int port, unsigned short value, int first, int last) {
    VMVolume *volume = &vmsfsVolumes[port];
    int block;
    for (block = last; block >= first; --block) {
        if (vmsfsDriver->getWord(volume->fat, block * 2) == value)
            return block;
    }
    return -1;
}

// @verified - d
int vmsfs_find_block_up(int port, unsigned short value) {
    VMVolume *volume = &vmsfsVolumes[port];
    int block;
    for (block = 0; block < 128; ++block) {
        if (vmsfsDriver->getWord(volume->fat, block * 2) == value)
            return block;
    }
    return -1;
}

typedef struct {
    unsigned char label[32];
    unsigned short totalBlocks;
    unsigned short userBlocks;
    unsigned short freeBlocks;
    unsigned short filesFree;
    unsigned short gameBlocks;
    unsigned short gameFree;
    unsigned short blockSize;
    unsigned short icon;
    unsigned char time[8];
} VMDiskInfo;

// @verified - d
int vmsfs_getinfo(int port, VMDiskInfo *info) {
    VMVolume *volume = &vmsfsVolumes[port];
    unsigned char time[8];
    int i, freeBlocks;

    if (!vmsfsVolumes[port].connected)
        return -255;
    if (!vmsio_isready(port)) {
        vmsfs_unmount(port);
        return -255;
    }
    if (!vmsio_ismount(port))
        return -255;
    if (!vmsfsVolumes[port].mounted)
        return -255;
    if (buIsFormat(port) < 0)
        return -253;
    for (i = 0; i < 32; ++i)
        info->label[i] = volume->root[16 + i];
    for (i = 0; i < 8; ++i)
        time[i] = volume->root[48 + i];
    vmsfs_unpack_time(info->time, time);
    info->totalBlocks = volume->media->lastBlock + 1;
    info->userBlocks = volume->media->userBlocks;
    freeBlocks = vmsfs_diskfree(port, 0);
    info->filesFree = freeBlocks;
    info->freeBlocks = freeBlocks;
    info->gameBlocks = volume->media->gameBlocks;
    info->gameFree = vmsfs_diskfree(port, 1);
    info->blockSize = volume->media->blockMask + 1;
    info->icon = volume->root[0x4e];
    return 0;
}

// @verified - d
int vmsfs_diskfree(int port, int executable) {
    VMVolume *volume = &vmsfsVolumes[port];
    int i, count;

    if (!vmsfsVolumes[port].connected)
        return -255;
    if (!vmsio_isready(port)) {
        vmsfs_unmount(port);
        return -255;
    }
    if (!vmsio_ismount(port))
        return -255;
    if (!vmsfsVolumes[port].mounted)
        return -255;
    if (buIsFormat(port) < 0)
        return -253;
    count = 0;
    if (executable == 1) {
        for (i = 0; i < volume->media->gameBlocks; ++i) {
            if (vmsfs_next_block(port, i) != VM_FREE_BLOCK)
                break;
        }
        count = i;
    } else {
        for (i = 0; i < volume->media->userBlocks; ++i) {
            if (vmsfs_next_block(port, i) == VM_FREE_BLOCK)
                ++count;
        }
    }
    return count;
}

// @verified - d
int vmsfs_sysdiskfree(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    int i, count;

    if (!vmsfsVolumes[port].connected)
        return -255;
    if (!vmsio_isready(port)) {
        vmsfs_unmount(port);
        return -255;
    }
    if (!vmsio_ismount(port))
        return -255;
    if (!vmsfsVolumes[port].mounted)
        return -255;
    if (buIsFormat(port) < 0)
        return -253;
    count = 0;
    for (i = 0; i < (volume->media->blockMask + 1) * volume->media->fatBlocks / 2; ++i) {
        if (vmsfs_next_block(port, i) == VM_FREE_BLOCK)
            ++count;
    }
    return count;
}

#define REQUIRE_CONNECTED(port) \
    if (!vmsfsVolumes[port].connected) \
        return -255; \
    if (!vmsio_isready(port)) { \
        vmsfs_unmount(port); \
        return -255; \
    }

#define REQUIRE_MOUNTED(port) \
    if (!vmsio_ismount(port)) \
        return -255; \
    if (!vmsfsVolumes[port].mounted) \
        return -255; \
    if (buIsFormat(port) < 0) \
        return -253;

// @verified - d
int vmsfs_fopen(int port, const char *name, VMFile **handle) {
    VMDirectoryEntry entry;
    VMFile *file;
    int block;

    *handle = 0;
    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    if (vmsfs_validate_name(port, name) < 0)
        return -249;
    if (vmsfs_check_chain(port, name) < 0)
        return -191;
    file = vmsfs_open_handle(port);
    if (!file)
        return -249;
    vmsfsFileError = vmsfs_find_entry(port, name, &entry);
    if (vmsfsFileError < 0) {
        vmsfs_close_handle(file);
        return -251;
    }
    file->mode = 0;
    file->blocksLeft = entry.blocks;
    block = entry.firstBlock;
    file->firstBlock = block;
    file->nextBlock = block;
    file->port = port;
    file->attributes = entry.headerOffset;
    file->flags = entry.flags;
    *handle = file;
    return 0;
}

// @verified - d
int vmsfs_xcreate(int port, const char *name, const unsigned char *time, VMFile **handle) {
    VMVolume *volume = &vmsfsVolumes[port];
    VMDirectoryEntry entry;
    VMFile *file;
    char *destination;
    int index;

    *handle = 0;
    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    if (!volume->media->gameBlocks)
        return -248;
    if (vmsfs_validate_name(port, name) < 0)
        return -248;
    if (vmsfs_find_entry(port, name, &entry) >= 0)
        return -250;
    if (vmsfs_find_executable(port, &entry) >= 0)
        return -247;
    if (vmsfs_next_block(port, 0) != VM_FREE_BLOCK)
        return -248;
    index = vmsfs_find_free_entry(port);
    if (index < 0)
        return -248;
    vmsfs_directory_entry(port, index);
    file = vmsfs_open_handle(port);
    if (!file)
        return -249;
    file->executable = 1;
    file->mode = 2;
    file->directoryIndex = index;
    file->firstBlock = VM_BAD_BLOCK;
    file->blocksWritten = 0;
    file->port = port;
    file->attributes = 1;
    file->flags = 0;
    destination = file->name;
    while (*name)
        *destination++ = *name++;
    *destination = 0;
    vmsfs_pack_time(file->time, time);
    *handle = file;
    return 0;
}

// @verified - d
int vmsfs_fcreate(int port, const char *name, const unsigned char *time, VMFile **handle) {
    VMDirectoryEntry entry;
    VMFile *file;
    char *destination;
    int index;

    *handle = 0;
    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    if (vmsfs_validate_name(port, name) < 0)
        return -248;
    if (vmsfs_find_entry(port, name, &entry) >= 0) {
        index = vmsfs_delete_entry(port, name);
        if (index < 0)
            return index;
    }
    index = vmsfs_find_free_entry(port);
    if (index < 0)
        return -248;
    vmsfs_directory_entry(port, index);
    file = vmsfs_open_handle(port);
    if (!file)
        return -249;
    file->executable = 0;
    file->mode = 1;
    file->directoryIndex = index;
    file->firstBlock = VM_BAD_BLOCK;
    file->blocksWritten = 0;
    file->port = port;
    file->attributes = 0;
    file->flags = 0;
    destination = file->name;
    while (*name)
        *destination++ = *name++;
    *destination = 0;
    vmsfs_pack_time(file->time, time);
    *handle = file;
    return 0;
}

// @verified - d
int vmsfs_fsetparam(VMFile *file, unsigned short attributes, unsigned char flags) {
    if (!file)
        return -256;
    REQUIRE_CONNECTED(file->port)
    REQUIRE_MOUNTED(file->port)
    file->attributes = attributes;
    file->flags = flags;
    return 0;
}

// @verified - d
int vmsfs_fclose(VMFile *file, int progress) {
    unsigned char *entry;
    int port, i;
    int type, result;

    if (!file)
        return -256;
    result = 0;
    if (!vmsfsVolumes[file->port].connected)
        goto done;
    if (!vmsio_ismount(file->port))
        goto done;
    if (!vmsfsVolumes[file->port].mounted)
        goto done;
    if (!vmsio_isready(file->port)) {
        vmsfs_unmount(file->port);
        goto done;
    }
    if (buIsFormat(file->port) < 0)
        goto done;
    port = file->port;
    if (file->mode) {
        if (progress)
            beginClose(port);
        entry = vmsfs_directory_entry(port, file->directoryIndex);
        type = file->executable == 1 ? VM_EXECUTABLE : VM_FILE;
        entry[0] = type;
        entry[1] = file->flags;
        vmsfsDriver->setWord(entry, 2, file->firstBlock);
        vmsfsDriver->setWord(entry, 24, file->blocksWritten);
        vmsfsDriver->setWord(entry, 26, file->attributes);
        for (i = 0; i < 12; ++i)
            entry[4 + i] = file->name[i];
        for (i = 0; i < 8; ++i)
            entry[16 + i] = file->time[i];
        vmsfs_mark_directory(port, file->directoryIndex);
        result = vmsfs_write_directory(port);
        if (result < 0)
            goto done;
        vmsfs_flush_fat(port);
    }
    result = 0;
done:
    vmsfs_close_handle(file);
    return result;
}

// @verified - d
int vmsfs_fwrite(VMFile *file, const unsigned char *data, int blocks) {
    int (*write)(VMFile *, const unsigned char *);
    const unsigned char *buffer;
    int i, result;

    if (!file)
        return -256;
    if (!vmsfsVolumes[file->port].connected)
        return -255;
    switch (file->mode) {
    case 1:
        write = vmsfs_fwrite1;
        break;
    case 2:
        write = vmsfs_xwrite1;
        break;
    default:
        return -245;
    }
    buffer = data;
    beginTransfer(file->port, blocks);
    for (i = 0; i < blocks; ++i) {
        result = write(file, buffer);
        if (result < 0)
            return result;
        buffer += 512;
    }
    return 0;
}

// @verified - d
int vmsfs_fwrite1(VMFile *file, const unsigned char *data) {
    int port, block, result;

    if (!vmsio_isready(file->port)) {
        vmsfs_unmount(file->port);
        return -255;
    }
    REQUIRE_MOUNTED(file->port)
    port = file->port;
    block = vmsfs_allocate_block(port);
    if (block < 0)
        return -252;
    result = vmsfs_write_retry(port, block, data);
    if (result < 0) {
        if (result == -255)
            return result;
        do {
            vmsfs_set_chain(port, block, VM_BAD_BLOCK);
            block = vmsfs_find_block(port, VM_FREE_BLOCK);
            if (block < 0)
                return -252;
        } while (vmsfs_write_retry(port, block, data));
    }
    vmsfs_set_chain(port, block, VM_CHAIN_END);
    if (file->firstBlock == VM_BAD_BLOCK)
        file->lastBlock = file->firstBlock = (short)block;
    else {
        vmsfs_set_chain(port, file->lastBlock, block);
        file->lastBlock = (short)block;
    }
    ++file->blocksWritten;
    return 0;
}

// @verified - d
int vmsfs_xwrite1(VMFile *file, const unsigned char *data) {
    VMVolume *volume = &vmsfsVolumes[file->port];
    int port, block, result;

    if (!vmsio_isready(file->port)) {
        vmsfs_unmount(file->port);
        return -255;
    }
    REQUIRE_MOUNTED(file->port)
    port = file->port;
    block = file->blocksWritten;
    if (vmsfs_next_block(port, block) != VM_FREE_BLOCK)
        return -252;
    if (file->blocksWritten >= volume->media->gameBlocks)
        return -252;
    result = vmsfs_write_retry(port, block, data);
    if (result < 0)
        return result;
    vmsfs_set_chain(port, block, VM_CHAIN_END);
    if (file->firstBlock == VM_BAD_BLOCK)
        file->lastBlock = file->firstBlock = (short)block;
    else {
        vmsfs_set_chain(port, file->lastBlock, block);
        file->lastBlock = (short)block;
    }
    ++file->blocksWritten;
    return 0;
}

// @verified - d
int vmsfs_fread(VMFile *file, unsigned char *data, int blocks) {
    unsigned char *buffer;
    int i, result;

    if (!file)
        return -256;
    if (!vmsfsVolumes[file->port].connected)
        return -255;
    buffer = data;
    beginTransfer(file->port, blocks);
    for (i = 0; i < blocks; ++i) {
        result = vmsfs_read_block(file, buffer);
        if (result < 0)
            return result;
        buffer += 512;
    }
    return 0;
}

// @verified - d
int vmsfs_read_block(VMFile *file, unsigned char *data) {
    int port, block, result;

    if (!vmsio_isready(file->port)) {
        vmsfs_unmount(file->port);
        return -255;
    }
    REQUIRE_MOUNTED(file->port)
    port = file->port;
    if (file->nextBlock == VM_CHAIN_END) {
        if (file->blocksLeft)
            return -65536;
        return 0;
    }
    if (!file->blocksLeft)
        return 0;
    if (file->nextBlock == VM_FREE_BLOCK)
        return -191;
    if (file->nextBlock == VM_BAD_BLOCK)
        return -191;
    block = file->nextBlock;
    result = vmsfs_read_retry(port, block, data);
    if (result < 0)
        return result;
    file->nextBlock = vmsfs_next_block(port, block);
    return --file->blocksLeft;
}

// @verified - d
int vmsfs_fisexist(int port, const char *name) {
    VMDirectoryEntry entry;
    int index;

    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    index = vmsfs_find_entry(port, name, &entry);
    if (index >= 0)
        return 0;
    return -251;
}

// @verified - d
int vmsfs_findfirst(int port, char *name) {
    VMVolume *volume = &vmsfsVolumes[port];
    unsigned char *entry;
    int i, j, found;

    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    volume->findIndex = 0;
    entry = vmsfs_directory_entry(port, 0);
    found = 0;
    for (i = 0; i < volume->media->userBlocks; ++i, entry += 32) {
        if (*entry == VM_FILE || *entry == VM_EXECUTABLE) {
            found = 1;
            break;
        }
        ++volume->findIndex;
    }
    if (!found)
        return -251;
    for (j = 0; j < 12; ++j)
        name[j] = entry[4 + j];
    name[12] = 0;
    ++volume->findIndex;
    return 0;
}

// @verified - d
int vmsfs_findnext(int port, char *name) {
    VMVolume *volume = &vmsfsVolumes[port];
    unsigned char *entry;
    int i, j, found;

    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    entry = vmsfs_directory_entry(port, volume->findIndex);
    found = 0;
    for (i = volume->findIndex; i < volume->media->userBlocks; ++i, entry += 32) {
        ++volume->findIndex;
        if (*entry == VM_FILE || *entry == VM_EXECUTABLE) {
            found = 1;
            break;
        }
    }
    if (!found)
        return -251;
    for (j = 0; j < 12; ++j)
        name[j] = entry[4 + j];
    name[12] = 0;
    return 0;
}

// @verified - d
int vmsfs_findfirst_ex(int port, char *name, VMFileInfo *info) {
    VMVolume *volume = &vmsfsVolumes[port];
    VMDirectoryEntry entry;
    unsigned char *data;
    int i, j, found;

    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    volume->findIndex = 0;
    data = vmsfs_directory_entry(port, 0);
    found = 0;
    for (i = 0; i < volume->media->userBlocks; ++i, data += 32) {
        if (*data == VM_FILE || *data == VM_EXECUTABLE) {
            found = 1;
            break;
        }
        ++volume->findIndex;
    }
    if (!found)
        return -251;
    for (j = 0; j < 12; ++j)
        name[j] = data[4 + j];
    name[12] = 0;
    ++volume->findIndex;
    vmsfs_unpack_entry(data, &entry);
    info->bytes = (volume->media->blockMask + 1) * entry.blocks;
    info->blocks = entry.blocks;
    info->executable = entry.type;
    info->flags = entry.flags;
    info->headerOffset = entry.headerOffset;
    if (entry.type == VM_EXECUTABLE)
        info->executable = 1;
    else
        info->executable = 0;
    vmsfs_unpack_time(info->time, entry.time);
    return 0;
}

// @verified - d
int vmsfs_findnext_ex(int port, char *name, VMFileInfo *info) {
    VMVolume *volume = &vmsfsVolumes[port];
    VMDirectoryEntry entry;
    unsigned char *data;
    int i, j, found;

    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    data = vmsfs_directory_entry(port, volume->findIndex);
    found = 0;
    for (i = volume->findIndex; i < volume->media->userBlocks; ++i, data += 32) {
        ++volume->findIndex;
        if (*data == VM_FILE || *data == VM_EXECUTABLE) {
            found = 1;
            break;
        }
    }
    if (!found)
        return -251;
    for (j = 0; j < 12; ++j)
        name[j] = data[4 + j];
    name[12] = 0;
    vmsfs_unpack_entry(data, &entry);
    info->bytes = (volume->media->blockMask + 1) * entry.blocks;
    info->blocks = entry.blocks;
    info->executable = entry.type;
    info->flags = entry.flags;
    info->headerOffset = entry.headerOffset;
    if (entry.type == VM_EXECUTABLE)
        info->executable = 1;
    else
        info->executable = 0;
    vmsfs_unpack_time(info->time, entry.time);
    return 0;
}

// @verified - d
int vmsfs_delete_entry(int port, const char *name) {
    VMDirectoryEntry entry;
    unsigned char *data;
    int index, block, next, i;

    index = vmsfs_find_entry(port, name, &entry);
    if (index < 0)
        return -251;
    data = vmsfs_directory_entry(port, index);
    if (!vmsfs_check_chain(port, name)) {
        block = entry.firstBlock;
        for (i = 0; i < entry.blocks; ++i) {
            next = vmsfs_next_block(port, block);
            vmsfs_set_chain(port, block, VM_FREE_BLOCK);
            block = next;
        }
    }
    memset(data, 0, 32);
    vmsfs_mark_directory(port, index);
    return 0;
}

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
// @verified - d
int vmsfs_fdelete(int port, const char *name) {
    int result;

    beginDelete(port);
    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    if (vmsfs_validate_name(port, name) < 0) 
        return -245;
    result = vmsfs_delete_entry(port, name);
    if (result < 0)
        return result;
    result = vmsfs_write_directory(port);
    if (result < 0)
        return result;
    return vmsfs_flush_fat(port);
}
#else
// @verified - d
int vmsfs_fdelete(int port, const char *name) {
    unsigned previousMode;
    int result;

    beginDelete(port);
    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    if (vmsfs_validate_name(port, name) < 0) {
        result = -245;
        goto restore;
    }
    vmsfs_command23(port, 0, &previousMode, 0);
    vmsfs_command22(port, 1);
    result = vmsfs_delete_entry(port, name);
    if (result < 0)
        goto restore;
    result = vmsfs_write_directory(port);
    if (result < 0)
        goto restore;
    result = vmsfs_flush_fat(port);
restore:
    vmsfs_command22(port, previousMode);
    return result;
}
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
// @verified - d
int vmsfs_fdelete_ex(int port, const char **names, int count) {
    int i, result, failed;

    beginDeleteEx(port);
    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    for (i = 0; i < count; ++i) {
        if (vmsfs_validate_name(port, names[i]) < 0)
            return -246;
    }
    failed = 0;
    for (i = 0; i < count; ++i) {
        result = vmsfs_delete_entry(port, names[i]);
        if (result < 0)
            failed = 1;
    }
    result = vmsfs_write_directory(port);
    if (result < 0)
        return result;
    result = vmsfs_flush_fat(port);
    if (result < 0)
        return result;
    if (failed)
        return -246;
    return 0;
}
#else
// @verified - d
int vmsfs_fdelete_ex(int port, const char **names, int count) {
    unsigned previousMode;
    int i, result, failed;

    beginDeleteEx(port);
    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    for (i = 0; i < count; ++i) {
        if (vmsfs_validate_name(port, names[i]) < 0)
            return -246;
    }
    failed = 0;
    for (i = 0; i < count; ++i) {
        result = vmsfs_delete_entry(port, names[i]);
        if (result < 0)
            failed = 1;
    }
    vmsfs_command23(port, 0, &previousMode, 0);
    vmsfs_command22(port, 1);
    result = vmsfs_write_directory(port);
    if (result < 0)
        goto restore;
    result = vmsfs_flush_fat(port);
    if (result < 0)
        goto restore;
    if (failed)
        result = -246;
restore:
    vmsfs_command22(port, previousMode);
    return result;
}
#endif

// @verified - d
int vmsfs_frename(int port, const char *name, const char *replacement) {
    VMDirectoryEntry entry;
    unsigned char *data;
    int index, i;

    beginRename(port);
    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    if (vmsfs_validate_name(port, name) < 0)
        return -245;
    index = vmsfs_find_entry(port, name, &entry);
    if (index < 0)
        return -251;
    if (vmsfs_find_entry(port, replacement, &entry) >= 0)
        return -250;
    data = vmsfs_directory_entry(port, index);
    for (i = 0; i < 12; ++i)
        data[4 + i] = replacement[i];
    vmsfs_mark_directory(port, index);
    return vmsfs_write_directory(port);
}

// @verified - d
int vmsfs_fsettime(int port, const char *name, const unsigned char *time) {
    unsigned char packedTime[8];
    VMDirectoryEntry entry;
    unsigned char *data;
    int index, i;

    beginSetAttribute(port);
    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    if (vmsfs_validate_name(port, name) < 0)
        return -245;
    index = vmsfs_find_entry(port, name, &entry);
    if (index < 0)
        return -251;
    data = vmsfs_directory_entry(port, index);
    vmsfs_pack_time(packedTime, time);
    for (i = 0; i < 8; ++i)
        data[16 + i] = packedTime[i];
    vmsfs_mark_directory(port, index);
    return vmsfs_write_directory(port);
}

// @verified - d
int vmsfs_fgettime(int port, const char *name, unsigned char *time) {
    VMDirectoryEntry entry;
    unsigned char packedTime[8];
    unsigned char *data;
    int index, i;

    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    if (vmsfs_validate_name(port, name) < 0)
        return -245;
    index = vmsfs_find_entry(port, name, &entry);
    if (index < 0)
        return -251;
    data = vmsfs_directory_entry(port, index);
    for (i = 0; i < 8; ++i)
        packedTime[i] = data[16 + i];
    vmsfs_unpack_time(time, packedTime);
    return 0;
}

// @verified - d
int vmsfs_fsetattr(int port, const char *name, unsigned mask, unsigned char flags) {
    VMDirectoryEntry entry;
    unsigned char *data;
    int index;

    beginSetAttribute(port);
    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    if (vmsfs_validate_name(port, name) < 0)
        return -245;
    index = vmsfs_find_entry(port, name, &entry);
    if (index < 0)
        return -251;
    data = vmsfs_directory_entry(port, index);
    data[1] = flags;
    vmsfs_mark_directory(port, index);
    return vmsfs_write_directory(port);
}

// @verified - d
int vmsfs_fgetsize(int port, const char *name) {
    VMDirectoryEntry entry;

    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    if (vmsfs_validate_name(port, name) < 0)
        return -245;
    if (vmsfs_find_entry(port, name, &entry) < 0)
        return -251;
    return entry.blocks;
}

// @verified - d
int vmsfs_xfind(int port, char *name) {
    VMDirectoryEntry entry;
    int i;

    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    if (vmsfs_find_executable(port, &entry) < 0)
        return -251;
    for (i = 0; i < 12; ++i)
        name[i] = entry.name[i];
    name[12] = 0;
    return 0;
}

// @verified - d
int vmsfs_isformat(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    int i;

    REQUIRE_CONNECTED(port)
    if (!vmsio_ismount(port))
        return -255;
    if (!vmsfsVolumes[port].mounted)
        return -255;
    for (i = 0; i < 16; ++i) {
        if (volume->root[i] != 0x55) {
            volume->fatLoaded = 0;
            volume->directoryLoaded = 0;
            return -253;
        }
    }
    if (vmsfsMediaState[port])
        return -253;
    return 0;
}

// @verified - d
int vmsfs_stat(void) {
    return 0;
}

// @verified - d
int vmsfs_find_unused_block(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    int block, value;

    for (block = 0; block < volume->media->userBlocks; ++block) {
        value = vmsfsDriver->getWord(volume->fat, block * 2);
        if (value != VM_FREE_BLOCK && value != VM_BAD_BLOCK)
            return block;
    }
    return -1;
}

// @verified - d
int vmsfs_find_used_block(int port, int first) {
    VMVolume *volume = &vmsfsVolumes[port];
    int block;

    for (block = volume->media->userBlocks - 1; block >= first; --block) {
        if (vmsfsDriver->getWord(volume->fat, block * 2) == VM_FREE_BLOCK)
            return block;
    }
    return -1;
}

// @verified - d
unsigned char *vmsfs_find_entry_by_block(int port, int block) {
    VMVolume *volume = &vmsfsVolumes[port];
    unsigned char *entry = volume->directory;
    int i;

    for (i = 0; i < volume->media->userBlocks; ++i, entry += 32) {
        if (*entry && vmsfsDriver->getWord(entry, 2) == block)
            return entry;
    }
    return 0;
}

// @verified - d
int vmsfs_check_fat(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    int i, block;

    for (i = 0; i < volume->media->lastBlock + 1; ++i) {
        block = vmsfs_next_block(port, i);
        switch (block) {
        case VM_CHAIN_END:
        case VM_FREE_BLOCK:
        case VM_BAD_BLOCK:
            break;
        default:
            if (i < volume->media->userBlocks) {
                if (block >= volume->media->userBlocks)
                    return -1;
            } else {
                if (block >= volume->media->lastBlock + 1)
                    return -1;
            }
            break;
        }
    }
    return 0;
}

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
// @verified - d
int vmsfs_xdefrag(int port, unsigned char *buffer) {
    VMVolume *volume = &vmsfsVolumes[port];
    char name[16];
    unsigned char *entry;
    int used, unused, previous, result, i;

    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    if (!volume->media->gameBlocks)
        return -245;
    result = vmsfs_xfind(port, name);
    if (!result)
        return -245;
    if (vmsfs_check_fat(port) < 0)
        return -245;
    for (;;) {
        used = vmsfs_find_unused_block(port);
        if (used < 0)
            break;
        unused = vmsfs_find_used_block(port, used + 1);
        if (unused < 0)
            break;
        result = vmsfs_read_retry(port, used, buffer);
        if (result < 0)
            return result;
        result = vmsfs_write_retry(port, unused, buffer);
        if (result < 0)
            return result;
        previous = vmsfs_find_block(port, used);
        if (previous > 0)
            vmsfs_set_chain(port, previous, unused);
        else {
            entry = vmsfs_find_entry_by_block(port, used);
            vmsfsDriver->setWord(entry, 2, unused);
        }
        vmsfs_set_chain(port, unused, vmsfs_next_block(port, used));
        vmsfs_set_chain(port, used, VM_FREE_BLOCK);
    }
    for (i = 0; i < 256; ++i)
        volume->directoryDirty[i] = 1;
    result = vmsfs_write_directory(port);
    if (result < 0)
        return result;
    return vmsfs_flush_fat(port);
}
#else
// @verified - d
int vmsfs_xdefrag(int port, unsigned char *buffer) {
    VMVolume *volume = &vmsfsVolumes[port];
    char name[16];
    unsigned previousMode;
    unsigned char *entry;
    int used, unused, previous, result, i;

    REQUIRE_CONNECTED(port)
    REQUIRE_MOUNTED(port)
    if (!volume->media->gameBlocks)
        return -245;
    result = vmsfs_xfind(port, name);
    if (!result)
        return -245;
    if (vmsfs_check_fat(port) < 0)
        return -245;
    vmsfs_command23(port, 0, &previousMode, 0);
    vmsfs_command22(port, 1);
    for (;;) {
        used = vmsfs_find_unused_block(port);
        if (used < 0)
            break;
        unused = vmsfs_find_used_block(port, used + 1);
        if (unused < 0)
            break;
        result = vmsfs_read_retry(port, used, buffer);
        if (result < 0)
            goto restore;
        result = vmsfs_write_retry(port, unused, buffer);
        if (result < 0)
            goto restore;
        previous = vmsfs_find_block(port, used);
        if (previous > 0)
            vmsfs_set_chain(port, previous, unused);
        else {
            entry = vmsfs_find_entry_by_block(port, used);
            vmsfsDriver->setWord(entry, 2, unused);
        }
        vmsfs_set_chain(port, unused, vmsfs_next_block(port, used));
        vmsfs_set_chain(port, used, VM_FREE_BLOCK);
    }
    for (i = 0; i < 256; ++i)
        volume->directoryDirty[i] = 1;
    result = vmsfs_write_directory(port);
    if (result < 0)
        goto restore;
    result = vmsfs_flush_fat(port);
restore:
    vmsfs_command22(port, previousMode);
    return result;
}
#endif

// @verified - d
int vmsfs_read_directory(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    int blocks = volume->media->directoryBlocks;
    int block = (unsigned short)volume->media->directoryBlock;
    int next, i, result;

    for (i = 0; i < blocks; ++i) {
        result = vmsfs_read_retry(port, block, volume->directory + i * 512);
        if (result < 0)
            return result;
        next = vmsfs_next_block(port, block);
        if (next == VM_CHAIN_END)
            return 0;
        block = next;
    }
    return 0;
}

// @verified - d
int vmsfs_write_directory_entry(int port) {
    unsigned short first, block, next;
    VMVolume *volume = &vmsfsVolumes[port];
    int blocks, i, result;

    first = volume->media->directoryBlock;
    blocks = volume->media->directoryBlocks;

    block = first;
    for (i = 0; i < blocks; ++i) {
        next = vmsfs_next_block(port, block);
        vmsfs_set_chain(port, block, VM_FREE_BLOCK);
        if (next == VM_CHAIN_END)
            break;
        if (next == VM_FREE_BLOCK)
            break;
        block = next;
    }
    block = first;
    for (i = 0; i < blocks; ++i) {
        while ((result = vmsfs_write_retry(port, block, volume->directory + i * 512))) {
            if (result == -255)
                return result;
            vmsfs_set_chain(port, block, VM_BAD_BLOCK);
            block = vmsfs_find_directory_block(port, VM_FREE_BLOCK);
        }
        if (!i)
            first = block;
        vmsfs_set_chain(port, block, VM_CHAIN_END);
        if (i != blocks - 1) {
            next = vmsfs_find_directory_block(port, VM_FREE_BLOCK);
            vmsfs_set_chain(port, block, next);
            block = next;
        }
    }
    if (first != volume->media->directoryBlock) {
        vmsfsDriver->setWord(volume->root, 0x4a, first);
        vmsfs_flush_fat(port);
        vmsfs_write_root(port);
    }
    return 0;
}

// @verified - d
int vmsfs_write_directory(int port) {
    int blocks, moved;
    VMVolume *volume = &vmsfsVolumes[port];
    unsigned short first = volume->media->directoryBlock;
    int block, previous, next, replacement, i, result;

    blocks = volume->media->directoryBlocks;
    block = first;
    moved = 0;
    for (i = 0; i < blocks; ++i) {
        if (volume->directoryDirty[i]) {
            while ((result = vmsfs_write_retry(port, block, volume->directory + i * 512))) {
                if (result == -255)
                    return result;
                moved = 1;
                next = vmsfs_next_block(port, block);
                vmsfs_set_chain(port, block, VM_BAD_BLOCK);
                replacement = vmsfs_find_directory_block(port, VM_FREE_BLOCK);
                if (replacement < 0)
                    return -252;
                vmsfs_set_chain(port, replacement, next);
                if (!i)
                    vmsfsDriver->setWord(volume->root, 0x4a, replacement);
                else
                    vmsfs_set_chain(port, previous, replacement);
                previous = block;
                block = replacement;
            }
            next = vmsfs_next_block(port, block);
            previous = block;
            block = next;
            volume->directoryDirty[i] = 0;
        } else {
            next = vmsfs_next_block(port, block);
            previous = block;
            block = next;
        }
    }
    if (moved) {
        result = vmsfs_flush_fat(port);
        if (result < 0)
            return result;
        result = vmsfs_write_root(port);
        if (result < 0)
            return result;
    }
    return 0;
}

// @verified - d
int vmsfs_name_length(const char *name) {
    int i, length = 0;

    for (i = 0; i < 12; ++i, ++name) {
        if (*name)
            ++length;
        else
            break;
    }
    return length;
}

// @verified - d
int vmsfs_name_equal(const char *first, const char *second) {
    int i, length = vmsfs_name_length(first);

    if (length != vmsfs_name_length(second))
        return 0;
    for (i = 0; i < length; ++i) {
        if (first[i] != second[i])
            return 0;
    }
    return 1;
}

// @verified - d
void vmsfs_unpack_entry(const unsigned char *data, VMDirectoryEntry *entry) {
    int i;

    entry->type = data[0];
    for (i = 0; i < 12; ++i)
        entry->name[i] = data[4 + i];
    entry->name[12] = 0;
    for (i = 0; i < 8; ++i)
        entry->time[i] = data[16 + i];
    entry->firstBlock = vmsfsDriver->getWord(data, 2);
    entry->blocks = vmsfsDriver->getWord(data, 24);
    entry->flags = data[1];
    entry->headerOffset = vmsfsDriver->getWord(data, 26);
}

// @verified - d
int vmsfs_find_entry(int port, const char *name, VMDirectoryEntry *entry) {
    VMVolume *volume = &vmsfsVolumes[port];
    unsigned char *data = volume->directory;
    int i;

    for (i = 0; i < volume->media->userBlocks; ++i, data += 32) {
        switch (*data) {
        case 0:
            break;
        case VM_FILE:
        case VM_EXECUTABLE:
            if (vmsfs_name_equal(name, (const char *)data + 4)) {
                vmsfs_unpack_entry(data, entry);
                return i;
            }
            break;
        }
    }
    return -1;
}

// @verified - d
int vmsfs_find_executable(int port, VMDirectoryEntry *entry) {
    VMVolume *volume = &vmsfsVolumes[port];
    unsigned char *data = volume->directory;
    int i;

    for (i = 0; i < volume->media->userBlocks; ++i, data += 32) {
        if (*data == VM_EXECUTABLE) {
            vmsfs_unpack_entry(data, entry);
            return i;
        }
    }
    return -1;
}

// @verified - d
int vmsfs_find_free_entry(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    unsigned char *data = volume->directory;
    int i;

    for (i = 0; i < volume->media->userBlocks; ++i, data += 32) {
        if (!*data)
            return i;
    }
    return -1;
}

// @verified - d
int vmsfs_read_root(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    return vmsfs_read_retry(port, volume->media->rootBlock, volume->root);
}

// @verified - d
int vmsfs_write_root(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    return vmsfs_write_retry(port, volume->media->rootBlock, volume->root);
}

// @verified - d
int vmsfs_read_fat(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    int blocks = volume->media->fatBlocks;
    int i, result;

    for (i = 0; i < blocks; ++i) {
        result = vmsfs_read_retry(port, volume->media->fatBlock + i, volume->fat + i * 512);
        if (result < 0)
            return result;
    }
    return 0;
}

// @verified - d
int vmsfs_write_fat(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    int blocks = volume->media->fatBlocks;
    int i, result;

    for (i = 0; i < blocks; ++i) {
        result = vmsfs_write_retry(port, volume->media->fatBlock + i, volume->fat + i * 512);
        if (result < 0) {
            vmsfs_set_chain(port, volume->media->fatBlock + i, VM_BAD_BLOCK);
            return result;
        }
        vmsfs_set_chain(port, volume->media->fatBlock + i, VM_CHAIN_END);
    }
    return 0;
}

// @verified - d
int vmsfs_find_fat_area(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    int first = volume->media->hiddenBlock;
    int last = first + volume->media->hiddenBlocks - 1;
    int blocks = volume->media->fatBlocks;
    int start, block, i;

    for (;;) {
        start = vmsfs_find_block_down(port, VM_FREE_BLOCK, first, last);
        if (start < 0)
            return -1;
        for (i = 0; i < blocks; ++i) {
            block = start - i;
            if (vmsfs_next_block(port, block) != VM_FREE_BLOCK) {
                last = block - 1;
                break;
            }
        }
        if (i == blocks)
            return start - blocks + 1;
    }
}

// @verified - d
int vmsfs_flush_fat(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    int moved = 0;
    int block, i;

    for (;;) {
        switch (vmsfs_write_fat(port)) {
        case -255:
            return -255;
        case -192:
            block = vmsfs_find_fat_area(port);
            if (block < 0)
                return -192;
            volume->media->fatBlock = block;
            vmsfsDriver->setWord(volume->root, 0x46, block);
            for (i = 0; i < volume->media->fatBlocks; ++i)
                vmsfs_set_chain(port, volume->media->fatBlock + i, VM_CHAIN_END);
            moved = 1;
            break;
        case 0:
        default:
            if (moved)
                vmsfs_write_root(port);
            return 0;
        }
    }
}

// @verified - d
int vmsfs_find_block(int port, unsigned short value) {
    VMVolume *volume = &vmsfsVolumes[port];
    int block;

    for (block = volume->media->userBlocks - 1; block >= 0; --block) {
        if (vmsfsDriver->getWord(volume->fat, block * 2) == value)
            return block;
    }
    return -1;
}

// @verified - d
int vmsfs_allocate_block(int port) {
    int block;

    for (;;) {
        block = vmsfs_find_block(port, VM_FREE_BLOCK);
        if (block < 0)
            return -1;
        if (vmsfs_check_unowned(port, block) >= 0)
            return block;
        vmsfs_set_chain(port, block, VM_CHAIN_END);
    }
}

// @verified - d
int vmsfs_check_unowned(int port, unsigned short block) {
    VMVolume *volume = &vmsfsVolumes[port];
    unsigned char *entry;
    int i;

    for (i = 0; i < volume->media->userBlocks; ++i) {
        entry = vmsfs_directory_entry(port, i);
        if (*entry == VM_FILE || *entry == VM_EXECUTABLE) {
            if (block == vmsfsDriver->getWord(entry, 2))
                return -1;
        }
    }
    return block;
}

// @verified - d
void vmsfs_set_chain(int port, int block, unsigned short value) {
    VMVolume *volume = &vmsfsVolumes[port];
    if (block <= volume->media->lastBlock)
        vmsfsDriver->setWord(volume->fat, block * 2, value);
}

// @verified - d
unsigned short vmsfs_next_block(int port, int block) {
    VMVolume *volume = &vmsfsVolumes[port];
    return vmsfsDriver->getWord(volume->fat, block * 2);
}

// @verified - d
int vmsfs_mount_filesystem(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    int result;

    vmsfsMediaState[port] = 0;
    if (!volume->rootLoaded) {
        result = vmsfs_read_root(port);
        if (result < 0)
            return result;
    }
    if (vmsfs_isformat(port) < 0)
        return 0;
    if (!volume->fatLoaded) {
        result = vmsfs_read_fat(port);
        if (result < 0) {
            if (result != -65536)
                return result;
            vmsfsMediaState[port] = 1;
            return 0;
        }
    }
    if (!volume->directoryLoaded) {
        result = vmsfs_read_directory(port);
        if (result < 0) {
            if (result != -65536)
                return result;
            vmsfsMediaState[port] = 1;
            return 0;
        }
    }
    volume->rootLoaded = 1;
    volume->fatLoaded = 1;
    volume->directoryLoaded = 1;
    return 0;
}

// @verified - d
unsigned char *vmsfs_directory_entry(int port, int index) {
    VMVolume *volume = &vmsfsVolumes[port];
    return volume->directory + index * 32;
}

// @verified - d
void vmsfs_mark_directory(int port, int index) {
    VMVolume *volume = &vmsfsVolumes[port];
    volume->directoryDirty[index >> 4] = 1;
}

// @verified - d
VMFile *vmsfs_open_handle(int port) {
    VMFile *file = vmsfsFiles;
    int i;

    for (i = 0; i < vmsfsFileCount; ++i, ++file) {
        if (!file->inUse) {
            file->inUse = 1;
            file->index = i;
            return file;
        }
    }
    vmsfsFileError = -249;
    return 0;
}

// @verified - d
void vmsfs_close_handle(VMFile *file) {
    memset(file, 0, sizeof(VMFile));
}

// @verified - d
int vmsfs_validate_name(int port, const char *name) {
    return 0;
}

// @verified - d
int vmsfs_check_chain(int port, const char *name) {
    VMVolume *volume = &vmsfsVolumes[port];
    VMDirectoryEntry entry;
    int index, block, next, i;

    index = vmsfs_find_entry(port, name, &entry);
    if (index < 0)
        return -251;
    vmsfs_directory_entry(port, index);
    block = entry.firstBlock;
    if (block >= volume->media->userBlocks)
        return -191;
    for (i = 0; i < entry.blocks; ++i) {
        next = vmsfs_next_block(port, block);
        if (i == entry.blocks - 1) {
            if (next != VM_CHAIN_END)
                return -191;
        } else {
            if (next == block)
                return -191;
            if (next == VM_CHAIN_END)
                return -191;
            if (next == VM_FREE_BLOCK)
                return -191;
            if (next == VM_BAD_BLOCK)
                return -191;
            if (next >= volume->media->userBlocks)
                return -191;
        }
        block = next;
    }
    return 0;
}

// @verified - d
unsigned char vmsfs_to_bcd(unsigned value) {
    return (value / 10 << 4) + value % 10;
}

// @verified - d
unsigned short vmsfs_from_bcd(unsigned value) {
    unsigned high = value >> 4;
    unsigned low = value & 15;
    return high * 10 + low;
}

typedef struct {
    unsigned short year;
    unsigned char month;
    unsigned char day;
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    unsigned char weekday;
} VMTime;

static const unsigned char vmsfsPackWeekday[8] = { 6, 0, 1, 2, 3, 4, 5, 255 };
static const unsigned char vmsfsUnpackWeekday[8] = { 1, 2, 3, 4, 5, 6, 0, 255 };

// @verified - d
void vmsfs_pack_time(unsigned char *data, const unsigned char *source) {
    const VMTime *time = (const VMTime *)source;
    *data++ = vmsfs_to_bcd(time->year / 100);
    *data++ = vmsfs_to_bcd(time->year % 100);
    *data++ = vmsfs_to_bcd(time->month);
    *data++ = vmsfs_to_bcd(time->day);
    *data++ = vmsfs_to_bcd(time->hour);
    *data++ = vmsfs_to_bcd(time->minute);
    *data++ = vmsfs_to_bcd(time->second);
    *data = vmsfsPackWeekday[time->weekday & 7];
}

// @verified - d
void vmsfs_unpack_time(unsigned char *destination, const unsigned char *data) {
    VMTime *time = (VMTime *)destination;
    time->year = vmsfs_from_bcd(data[0]) * 100 + vmsfs_from_bcd(data[1]);
    time->month = vmsfs_from_bcd(data[2]);
    time->day = vmsfs_from_bcd(data[3]);
    time->hour = vmsfs_from_bcd(data[4]);
    time->minute = vmsfs_from_bcd(data[5]);
    time->second = vmsfs_from_bcd(data[6]);
    time->weekday = vmsfsUnpackWeekday[data[7] & 7];
}

// @verified - d
int vmsfs_check_media(VMVolume *volume) {
    VMMediaInfo *media = volume->media;

    if (media->lastBlock < 1 || media->lastBlock > 2047)
        return -1;
    if (media->lastBlock != media->rootBlock)
        return -1;
    if (media->fatBlock < 0 || media->fatBlock >= media->lastBlock)
        return -1;
    if (media->directoryBlock < 0 || media->directoryBlock >= media->lastBlock)
        return -1;
    if (media->gameBlock < 0 || media->gameBlock > media->lastBlock)
        return -1;
    if (media->gameBlocks < 0 || media->gameBlocks > media->lastBlock)
        return -1;
    if (!vmsfsDriver->singleWork) {
        if (volume->fatBlocks < media->fatBlocks)
            return -1;
        if (volume->directoryBlocks < media->directoryBlocks)
            return -1;
    }
    switch (media->lastBlock) {
    case 255:
        volume->type = 0;
        break;
    case 511:
        volume->type = 1;
        break;
    case 1023:
        volume->type = 2;
        break;
    case 2047:
        volume->type = 3;
        break;
    default:
        return -1;
    }
    return 0;
}

// @verified - d
int vmsfs_read_disk_image(int port, unsigned char *data) {
    VMVolume *volume = &vmsfsVolumes[port];
    unsigned char *buffer = data;
    int block, result;

    beginReadDiskImage(port);
    for (block = 0; block < volume->media->lastBlock + 1; ++block) {
        result = vmsfs_read_retry(port, block, buffer);
        if (result < 0)
            return result;
        buffer += 512;
    }
    return 0;
}

// @verified - d
int vmsfs_fseek(VMFile *file, unsigned offset, int mode) {
    int port = file->port;
    unsigned i;

    file->nextBlock = file->firstBlock;
    for (i = 0; i < offset; ++i) {
        if (file->nextBlock == VM_CHAIN_END) {
            if (file->blocksLeft)
                return -65536;
            return 0;
        }
        if (!file->blocksLeft)
            return -65536;
        file->nextBlock = vmsfs_next_block(port, file->nextBlock);
        --file->blocksLeft;
    }
    return file->blocksLeft;
}
#endif
