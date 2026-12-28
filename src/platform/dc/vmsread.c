#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "peripheral.h"
#include "vmsfile.h"

enum { VMSIO_ERR_NOCARD = -255, VMSIO_ERR_CHANGED = -208, VMSIO_ERR_DEVICE = -65536 };

typedef struct {
    Uint32 header;
    Uint8 code;
    Uint8 reserved[3];
    Uint8 *data;
} VMResponse;

typedef struct {
    int state;
    int progress;
    unsigned command;
    unsigned parameters[29];
} VMRequest;

extern VMRequest buVmsCmd[8];
extern const Uint32 vmsPortTable[];
extern int vmsfsRetryCount;
int (*vmsioErrorHook)(int port, int block, Uint8 *code, Sint32 *error) = 0;
extern const VMResponse *kdGetDevice(Uint32 port);
extern int vmsfs_c_progress(int port, unsigned command, int count, int total);
int vmsio_block_read(int port, int block, void *data);

// @verified - d
int vmsfs_setretry(int count) {
    return vmsfsRetryCount = count;
}

static __inline__ void vmsfs_report_progress(int port) {
    VMVolume *volume = &vmsfsVolumes[port];
    VMRequest *request = &buVmsCmd[port];
    vmsfs_c_progress(port, request->command, volume->operation++, volume->progress);
}

// @verified - d
int vmsfs_read_retry(int port, int block, void *data) {
    int retries = vmsfsRetryCount;
    VMVolume *volume = &vmsfsVolumes[port];
    int result;
    do {
        result = vmsio_block_read(port, block, data);
        if (result == 0)
            break;
        if (result == VMSIO_ERR_CHANGED)
            return VMSIO_ERR_NOCARD;
        volume->progress++;
    } while (--retries != -1 || vmsfsRetryCount == -1);
    vmsfs_report_progress(port);
    switch (result) {
    case 0:
        return 0;
    case VMSIO_ERR_NOCARD:
        return VMSIO_ERR_NOCARD;
    default:
        return VMSIO_ERR_DEVICE;
    }
}

// @verified - d
void vmsio_init(void) {
    vmsioErrorHook = 0;
}

// @verified - d
void vmsio_exit(void) {
}

extern Sint32 vmsio_ismount(int port);
extern void vmsfb_sleep(void);
extern Sint32 kdIsChanged(Uint32 port);
extern Sint32 kdGetStatus(Uint32 port, Sint32 request);
extern Sint32 kdSetBlockRead(Uint32 port, Uint32 function, Uint32 partition, Uint32 phase, Uint32 block);
extern void vmsfs_memcpyl(void *target, const void *source, int size);

// @verified - d
int vmsio_block_read(int slot, int block, void *data) {
    int i;
    VMVolume *volume = &vmsfsVolumes[slot];
    Uint32 port;
    const VMResponse *response;
    Uint8 *target;
    Uint8 *source;
    Sint32 request;
    int phase;
    if (!vmsio_ismount(slot)) {
        vmsfb_sleep();
        return VMSIO_ERR_NOCARD;
    }
    port = vmsPortTable[slot];
    kdGetDevice(port);
    target = data;
    for (i = 0, phase = 0; i < volume->media->readPhases; i++, phase++) {
    retry:
        while (1) {
            if (kdIsChanged(port))
                return VMSIO_ERR_CHANGED;
            request = kdSetBlockRead(port, PDD_DEVTYPE_STORAGE, 0, phase, block);
            if (request >= 0)
                break;
            vmsfb_sleep();
        }
        while (!kdGetStatus(port, request))
            vmsfb_sleep();
        response = kdGetDevice(port);
        if (kdIsChanged(port))
            return VMSIO_ERR_CHANGED;
        source = response->data;
        switch (response->code) {
        case 0xfc:
            goto retry;
        case 0xfb:
            return VMSIO_ERR_DEVICE;
        case 8:
            break;
        default:
            return VMSIO_ERR_NOCARD;
        }
        vmsfs_memcpyl(target, source + 12, volume->media->readSize);
        target += volume->media->readSize;
    }
    return 0;
}

// @verified - d
int vmsfs_compare_block(const unsigned char *first, const unsigned char *second) {
    int result = 0;
    int i;
    for (i = 0; i < 512; i++, first++, second++) {
        if (*first != *second)
            result = -1;
    }
    return result;
}

// @verified - d
int vmsio_isready(int slot) {
    Uint32 port = vmsPortTable[slot];
    const Uint8 *device = (const Uint8 *)kdGetDevice(port);
    const PDS_PERIPHERALINFO *info = kdGetDeviceInfo(port);
    if (*device && (info->type & PDD_DEVTYPE_STORAGE))
        return 1;
    return 0;
}

#endif
