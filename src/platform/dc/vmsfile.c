#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "vmsfile.h"

extern int vmsfs_device_present(int port);
extern int vmsfs_unmount(int port);
extern int vmsfs_checkmedia(int port);
extern int buIsFormat(int port);
extern int vmsfs_write_root(int port);

int vmsfs_getvolume(int port, unsigned char *label) {
    VMVolume *volume = &vmsfsVolumes[port];
    int i;

    if (!vmsfsVolumes[port].connected)
        return -255;
    if (!vmsfs_device_present(port)) {
        vmsfs_unmount(port);
        return -255;
    }
    if (!vmsfs_checkmedia(port))
        return -255;
    if (!vmsfsVolumes[port].mounted)
        return -255;
    if (buIsFormat(port) < 0)
        return -253;
    for (i = 0; i < 32; ++i)
        *label++ = volume->root[16 + i];
    return 0;
}

int vmsfs_setvolume(int port, const unsigned char *label) {
    VMVolume *volume = &vmsfsVolumes[port];
    int i;

    if (!vmsfsVolumes[port].connected)
        return -255;
    if (!vmsfs_device_present(port)) {
        vmsfs_unmount(port);
        return -255;
    }
    if (!vmsfs_checkmedia(port))
        return -255;
    if (!vmsfsVolumes[port].mounted)
        return -255;
    if (buIsFormat(port) < 0)
        return -253;
    for (i = 0; i < 32; ++i)
        volume->root[16 + i] = 0;
    for (i = 0; i < 32; ++i)
        volume->root[16 + i] = *label++;
    return vmsfs_write_root(port);
}

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

typedef struct {
    unsigned char inUse;
    unsigned char flags;
    unsigned short attributes;
    unsigned mode;
    unsigned reserved[8];
    int port;
    int directoryIndex;
    unsigned blocksWritten;
    unsigned blocksLeft;
    unsigned firstBlock;
    unsigned lastBlock;
    unsigned nextBlock;
} VMFile;

enum { BU_SAVE_FILE = 12, BU_WRITE_DISK_IMAGE = 16 };
extern const int buProgMaxTbl[4][24];
static unsigned char vmVerifyBuffers[8][2048];

extern int vmsfs_write_retry(int port, int block, const unsigned char *data);
extern int vmsfs_fgetsize(int port, const char *name);
extern int vmsfs_fopen(int port, const char *name, VMFile **handle);
extern int vmsfs_fclose(VMFile *handle, int mode);
extern int vmsfs_read_block(VMFile *handle, unsigned char *data);
extern int vmsfs_fseek(VMFile *handle, unsigned offset, int mode);
extern int vmsfs_diskfree(int port, int executable);
extern int vmsfs_fcreate(int port, const char *name, const void *time, VMFile **handle);
extern int vmsfs_xcreate(int port, const char *name, const void *time, VMFile **handle);
extern int vmsfs_fwrite1(VMFile *file, const unsigned char *data);
extern int vmsfs_xwrite1(VMFile *file, const unsigned char *data);
extern int vmsfs_command23(int port, unsigned mode, unsigned data, unsigned count);
extern int vmsfs_command22(int port, unsigned mode);
extern int vmsfs_compare_block(const unsigned char *first, const unsigned char *second);

int vmsfs_write_disk_image(int port, const unsigned char *data) {
    VMVolume *volume = &vmsfsVolumes[port];
    const unsigned char *buffer = data;
    int block;
    int result;

    VMVolume *request = &vmsfsVolumes[port];
    request->operation = 1;
    request->progress = buProgMaxTbl[request->type][BU_WRITE_DISK_IMAGE];
    for (block = 0; block < *volume->lastBlock + 1; ++block) {
        result = vmsfs_write_retry(port, block, buffer);
        if (result < 0)
            return result;
        buffer += 512;
    }
    return 0;
}

int vmsfs_load_file(int port, const char *name, unsigned char *data, unsigned count) {
    unsigned char *buffer;
    int result;
    VMVolume *volume;
    VMFile *handle;
    unsigned i;

    if (count == 0) {
        int size = vmsfs_fgetsize(port, name);
        if (size < 0)
            return size;
        count = size;
    }
    result = vmsfs_fopen(port, name, &handle);
    if (result < 0)
        return result;

    buffer = data;
    volume = &vmsfsVolumes[port];
    volume->operation = 1;
    volume->progress = count;
    for (i = 0; i < count; ++i) {
        result = vmsfs_read_block(handle, buffer);
        if (result < 0)
            goto close;
        buffer += 512;
    }
    result = 0;
close:
    vmsfs_fclose(handle, 0);
    return result;
}

static int vmsfs_save_file_verify(int port, const char *name, const unsigned char *data, unsigned count, const void *time, unsigned flags);
static int vmsfs_save_exec_file_verify(int port, const char *name, const unsigned char *data, unsigned count, const void *time, unsigned flags);

/* A verified save reopens the file and reads each 512-byte block into the port's work area. */
static __inline__ int saveBlocks(int port, const char *name, const unsigned char *data, unsigned count,
                                 const void *time, unsigned flags, int executable, int verify) {
    int result;
    VMFile *file;
    unsigned mode;
    const unsigned char *source;
    VMVolume *volume;
    unsigned i;

    if (!verify && !executable) {
        int existing;
        result = vmsfs_diskfree(port, 0);
        existing = vmsfs_fgetsize(port, name);
        if (existing > 0)
            result += existing;
        if (result < 0)
            return result;
        if ((unsigned)result < count)
            return -252;
        if (flags & 0x80000000U)
            return vmsfs_save_file_verify(port, name, data, count, time, flags);
    }
    if (!verify && executable) {
        int available = vmsfs_diskfree(port, 1);
        if (available < 0)
            return available;
        if ((unsigned)available < count)
            return -252;
        if (flags & 0x80000000U)
            return vmsfs_save_exec_file_verify(port, name, data, count, time, flags);
    }

    if (executable)
        result = vmsfs_xcreate(port, name, time, &file);
    else
        result = vmsfs_fcreate(port, name, time, &file);
    if (result < 0)
        return result;

    file->flags = flags;
    source = data;
    volume = &vmsfsVolumes[port];
    volume->operation = 1;
    volume->progress = count * (verify ? 2 : 1) + buProgMaxTbl[volume->type][BU_SAVE_FILE];
    vmsfs_command23(port, 0, (unsigned)&mode, 0);
    vmsfs_command22(port, 1);
    for (i = 0; i < count; ++i) {
        if (executable)
            result = vmsfs_xwrite1(file, source);
        else
            result = vmsfs_fwrite1(file, source);
        if (result < 0)
            goto close;
        source += 512;
    }

    if (verify) {
        vmsfs_fclose(file, 0);
        result = vmsfs_fopen(port, name, &file);
        if (result < 0) {
            vmsfs_command22(port, mode);
            return result;
        }
        source = data;
        for (i = 0; i < count; ++i) {
            result = vmsfs_read_block(file, vmVerifyBuffers[port]);
            if (result < 0)
                goto close;
            if (vmsfs_compare_block(vmVerifyBuffers[port], source)) {
                result = -240;
                goto close;
            }
            source += 512;
        }
    }
    result = 0;
close:
    vmsfs_fclose(file, 0);
    vmsfs_command22(port, mode);
    return result;
}

int vmsfs_save_file(int port, const char *name, unsigned data, unsigned count, const void *time, unsigned flags) {
    return saveBlocks(port, name, (const unsigned char *)data, count, time, flags, 0, 0);
}

static int vmsfs_save_file_verify(int port, const char *name, const unsigned char *data, unsigned count, const void *time, unsigned flags) {
    return saveBlocks(port, name, data, count, time, flags, 0, 1);
}

int vmsfs_save_exec_file(int port, const char *name, unsigned data, unsigned count, const void *time, unsigned flags) {
    return saveBlocks(port, name, (const unsigned char *)data, count, time, flags, 1, 0);
}

static int vmsfs_save_exec_file_verify(int port, const char *name, const unsigned char *data, unsigned count, const void *time, unsigned flags) {
    return saveBlocks(port, name, data, count, time, flags, 1, 1);
}

int vmsfs_load_file_ex(int port, const char *name, unsigned char *data, unsigned offset, unsigned count) {
    unsigned char *buffer;
    int result;
    VMVolume *volume;
    VMFile *handle;
    unsigned i;

    if (count == 0) {
        int size = vmsfs_fgetsize(port, name);
        if (size < 0)
            return size;
        count = size - offset;
    }
    result = vmsfs_fopen(port, name, &handle);
    if (result < 0)
        return result;

    buffer = data;
    volume = &vmsfsVolumes[port];
    volume->operation = 1;
    volume->progress = count;
    vmsfs_fseek(handle, offset, 0);
    for (i = 0; i < count; ++i) {
        result = vmsfs_read_block(handle, buffer);
        if (result < 0)
            goto close;
        buffer += 512;
    }
    result = 0;
close:
    vmsfs_fclose(handle, 0);
    return result;
}

typedef struct {
    unsigned reserved;
    int type;
    unsigned short headerOffset;
    unsigned char flags;
    unsigned char padding;
    int firstBlock;
    char name[16];
    unsigned char time[8];
    int blocks;
} VMDirectoryEntry;

typedef struct {
    unsigned bytes;
    unsigned short blocks;
    unsigned char executable;
    unsigned char flags;
    unsigned short headerOffset;
    unsigned char time[8];
} VMFileInfo;

extern int vmsfs_find_entry(int port, const char *name, VMDirectoryEntry *entry);
extern void *vmsfs_directory_entry(int port, int index);
extern int vmsfs_next_block(int port, int block);
extern int vmsfs_check_chain(int port, const char *name);
extern int vmsfs_fgetinfo(int port, const char *name, VMFileInfo *info);

int vmsfs_scanfile(int port, const char *name, unsigned short *blocks) {
    VMDirectoryEntry entry;
    int index, block, i, result;

    index = vmsfs_find_entry(port, name, &entry);
    if (index < 0)
        return -251;
    vmsfs_directory_entry(port, index);
    block = entry.firstBlock;
    *blocks++ = block;
    for (i = 0; i < entry.blocks; ++i) {
        block = vmsfs_next_block(port, block);
        *blocks++ = block;
    }
    result = vmsfs_check_chain(port, name);
    if (result < 0)
        return result;
    return index;
}

static __inline__ void beginTransfer(int port, unsigned count) {
    VMVolume *volume = &vmsfsVolumes[port];
    volume->operation = 1;
    volume->progress = count;
}

int vmsfs_rewrite_exec_file(int port, const char *name, unsigned data, unsigned offset, unsigned count) {
    VMFileInfo info;
    unsigned previousMode;
    const unsigned char *buffer;
    int result;
    unsigned i;

    buffer = (const unsigned char *)data;
    beginTransfer(port, count);
    result = vmsfs_fgetinfo(port, name, &info);
    if (result < 0)
        return result;
    if (info.executable != 1)
        return -245;
    if (offset >= info.blocks)
        return -256;
    if (count > info.blocks)
        return -256;
    if (offset + count > info.blocks)
        return -256;
    result = vmsfs_check_chain(port, name);
    if (result < 0)
        return result;

    vmsfs_command23(port, 0, (unsigned)&previousMode, 0);
    vmsfs_command22(port, 0);
    for (i = 0; i < count; ++i) {
        result = vmsfs_write_retry(port, offset + i, buffer);
        if (result < 0)
            goto restore;
        buffer += 512;
    }
restore:
    vmsfs_command22(port, previousMode);
    return result;
}

int vmsfs_rewrite_block(VMFile *file, const unsigned char *data) {
    enum { EndOfChain = 0xfffa, FreeBlock = 0xfffc, InvalidBlock = 0xffff };
    int port, block, result;

    if (!vmsfs_device_present(file->port)) {
        vmsfs_unmount(file->port);
        return -255;
    }
    if (!vmsfs_checkmedia(file->port))
        return -255;
    if (!vmsfsVolumes[file->port].mounted)
        return -255;
    if (buIsFormat(file->port) < 0)
        return -253;

    port = file->port;
    if (file->nextBlock == EndOfChain) {
        if (file->blocksLeft)
            return -65536;
        return 0;
    }
    if (!file->blocksLeft)
        return 0;
    if (file->nextBlock == FreeBlock)
        return -191;
    if (file->nextBlock == InvalidBlock)
        return -191;

    block = file->nextBlock;
    result = vmsfs_write_retry(port, block, data);
    if (result < 0)
        return result;
    file->nextBlock = vmsfs_next_block(port, block);
    return --file->blocksLeft;
}

int vmsfs_rewrite_file(int port, const char *name, unsigned data, unsigned offset, unsigned count) {
    VMFileInfo info;
    VMFile *file;
    unsigned previousMode;
    const unsigned char *buffer;
    int result;
    unsigned i;

    beginTransfer(port, count);
    result = vmsfs_fgetinfo(port, name, &info);
    if (result < 0)
        return result;
    if (info.executable)
        return -245;
    if (count == 0) {
        result = vmsfs_fgetsize(port, name);
        if (result < 0)
            return result;
        count = result - offset;
    }
    if (offset >= info.blocks)
        return -256;
    if (count > info.blocks)
        return -256;
    if (offset + count > info.blocks)
        return -256;
    result = vmsfs_check_chain(port, name);
    if (result < 0)
        return result;
    result = vmsfs_fopen(port, name, &file);
    if (result < 0)
        return result;

    vmsfs_command23(port, 0, (unsigned)&previousMode, 0);
    vmsfs_command22(port, 0);
    vmsfs_fseek(file, offset, 0);
    buffer = (const unsigned char *)data;
    beginTransfer(port, count);
    for (i = 0; i < count; ++i) {
        result = vmsfs_rewrite_block(file, buffer);
        if (result < 0)
            goto close;
        buffer += 512;
    }
close:
    vmsfs_fclose(file, 0);
    vmsfs_command22(port, previousMode);
    /* The native data-file path reports success once it has reached cleanup. */
    return 0;
}

#endif

#endif
