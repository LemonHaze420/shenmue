#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

#include "vmsfile.h"

extern int vmsfs_fgetinfo(int port, const char *name, VMFileInfo *info);
extern int vmsfs_check_chain(int port, const char *name);
extern int vmsfs_write_retry(int port, int block, const unsigned char *data);

static __inline__ void beginTransfer(int port, unsigned count) {
    VMVolume *volume = &vmsfsVolumes[port];
    volume->operation = 1;
    volume->progress = count;
}

// @verified - d
int vmsfs_rewrite_exec_file(int port, const char *name, unsigned data, unsigned offset, unsigned count) {
    VMFileInfo info;
    const unsigned char *buffer;
    int result;
    unsigned i;
    VMVolume *volume = &vmsfsVolumes[port];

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

    for (i = 0; i < count; ++i) {
        result = vmsfs_write_retry(port, offset + i, buffer);
        if (result < 0)
            return result;
        buffer += 512;
    }
    return 0;
}

#endif
