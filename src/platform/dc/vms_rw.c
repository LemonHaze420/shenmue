#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "vmsfile.h"
#include "vmscmd.h"

enum { VMS_NO_DEVICE = -255, VMS_NOT_SUPPORTED = -222, VMS_DEVICE_CHANGED = -208, VMS_WRITE_ERROR = -192, VMS_FAILED = -65536 };

int vmsfsRetryCount;

extern int vmsio_get_media_info(int port, VMMediaInfo *media);
extern int vmsio_block_write(int port, int block, const unsigned char *data);

static __inline__ void countAttempt(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    volume->progress++;
}

static __inline__ void reportProgress(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    BuRequest *request = &buVmsCmd[port];
    vmsfs_c_progress(port, request->command, volume->operation++, volume->progress);
}

// @verified - d
int vmsfs_mediainfo_retry(int port, VMMediaInfo *media) {
    int retries = vmsfsRetryCount;
    int result;

    do {
        result = vmsio_get_media_info(port, media);
        if (!result)
            break;
        if (result == VMS_DEVICE_CHANGED)
            return VMS_NO_DEVICE;
        countAttempt(port);
    } while (--retries != -1 || vmsfsRetryCount == -1);
    reportProgress(port);

    switch (result) {
    case 0: return 0;
    case VMS_NO_DEVICE: return VMS_NO_DEVICE;
    default: return VMS_FAILED;
    }
}

// @verified - d
int vmsfs_write_retry(int port, int block, const unsigned char *data) {
    int retries = vmsfsRetryCount;
    int result;

    do {
        result = vmsio_block_write(port, block, data);
        if (!result)
            break;
        if (result == VMS_DEVICE_CHANGED)
            return VMS_NO_DEVICE;
        countAttempt(port);
    } while (--retries != -1 || vmsfsRetryCount == -1);
    reportProgress(port);

    switch (result) {
    case 0: return 0;
    case VMS_WRITE_ERROR: return VMS_WRITE_ERROR;
    case VMS_NO_DEVICE: return VMS_NO_DEVICE;
    default: return VMS_FAILED;
    }
}

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern int vmsio_set_media(int port, unsigned mode);
extern int vmsio_restore(int port, unsigned mode);
extern int vmsio_preserve(int port, unsigned *mode, unsigned *data, unsigned *flags);

// @verified - d
int vmsfs_set_media(int port, unsigned mode) {
    int retries = vmsfsRetryCount;
    int result;

    do {
        result = vmsio_set_media(port, mode);
        if (!result)
            break;
        if (result == VMS_DEVICE_CHANGED)
            return VMS_NO_DEVICE;
    } while (--retries != -1 || vmsfsRetryCount == -1);

    switch (result) {
    case 0: return 0;
    case VMS_NOT_SUPPORTED: return VMS_NOT_SUPPORTED;
    case VMS_NO_DEVICE: return VMS_NO_DEVICE;
    default: return VMS_FAILED;
    }
}

// @verified - d
int vmsfs_restore(int port, unsigned mode) {
    int retries = vmsfsRetryCount;
    int result;

    do {
        result = vmsio_restore(port, mode);
        if (!result)
            break;
        if (result == VMS_DEVICE_CHANGED)
            return VMS_NO_DEVICE;
    } while (--retries != -1 || vmsfsRetryCount == -1);

    switch (result) {
    case 0: return 0;
    case VMS_NO_DEVICE: return VMS_NO_DEVICE;
    default: return VMS_FAILED;
    }
}

// @verified - d
int vmsfs_preserve(int port, unsigned *mode, unsigned *data, unsigned *flags) {
    int retries = vmsfsRetryCount;
    int result;

    do {
        result = vmsio_preserve(port, mode, data, flags);
        if (!result)
            break;
        if (result == VMS_DEVICE_CHANGED)
            return VMS_NO_DEVICE;
    } while (--retries != -1 || vmsfsRetryCount == -1);

    switch (result) {
    case 0: return 0;
    case VMS_NO_DEVICE: return VMS_NO_DEVICE;
    default: return VMS_FAILED;
    }
}
#endif

#endif
