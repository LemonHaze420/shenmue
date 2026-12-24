#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "peripheral.h"
#include "vmsfile.h"

enum { VMS_NO_DEVICE = -255, VMS_NOT_SUPPORTED = -222, VMS_DEVICE_CHANGED = -208, VMS_WRITE_ERROR = -192, VMS_FAILED = -65536 };
enum { MAPLE_ACK = 7, MAPLE_DATA = 8, MAPLE_FILE_ERROR = 251, MAPLE_RESEND = 252 };

typedef struct {
    Uint8 connected;
    Uint8 reserved1[3];
    Uint8 code;
    Uint8 reserved5[3];
    const Uint8 *data;
    Sint32 error;
} KdResponse;

typedef struct {
    Uint16 partitions;
    Uint16 blockSize;
    Uint16 writeAccesses;
    Uint16 readAccesses;
    Uint16 removable;
} KdStorageInfo;

extern const Uint32 vmsPortTable[8];
extern const VMDriver *vmsfsDriver;
extern int (*vmsioErrorHook)(int port, int block, Uint8 *code, Sint32 *error);
extern const KdResponse *kdGetDevice(Uint32 port);
extern Sint32 kdGetStatus(Uint32 port, Sint32 request);
extern Sint32 kdIsChanged(Uint32 port);
extern void kdRecognizeChanged(Uint32 port);
extern Sint32 kdSetGetMediaInfo(Uint32 port, Uint32 function, Uint32 unit);
extern Sint32 kdSetBlockWrite(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block, const void *data, Uint32 words);
extern Sint32 kdSetGetLastError(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block);
extern Sint32 kdDevGetStorageInfo(KdStorageInfo *info, const PDS_PERIPHERALINFO *device);
extern void vmsfb_sleep(void);
extern int vmsio_ismount(int port);

// @verified - d
int vmsio_get_media_info(int port, VMMediaInfo *media) {
    KdStorageInfo storage;
    Uint32 device = vmsPortTable[port];
    const KdResponse *response = kdGetDevice(device);
    const PDS_PERIPHERALINFO *info = kdGetDeviceInfo(device);
    const Uint8 *data;
    Sint32 request;

    if (response->connected && (info->type & PDD_DEVTYPE_STORAGE)) {
        kdRecognizeChanged(device);
retry:
        while (kdGetDevice(device), (request = kdSetGetMediaInfo(device, 2, 0)) < 0)
            vmsfb_sleep();
        while (!kdGetStatus(device, request))
            vmsfb_sleep();
        response = kdGetDevice(device);
        if (kdIsChanged(device)) {
            vmsfb_sleep();
            return VMS_DEVICE_CHANGED;
        }
        data = response->data + 8;
        switch (response->code) {
        case MAPLE_DATA: break;
        case MAPLE_RESEND: goto retry;
        default: return VMS_NO_DEVICE;
        }
        media->lastBlock = vmsfsDriver->getWord(data, 0);
        media->partition = vmsfsDriver->getWord(data, 2);
        media->rootBlock = vmsfsDriver->getWord(data, 4);
        media->fatBlock = vmsfsDriver->getWord(data, 6);
        media->fatBlocks = vmsfsDriver->getWord(data, 8);
        media->directoryBlock = vmsfsDriver->getWord(data, 10);
        media->directoryBlocks = vmsfsDriver->getWord(data, 12);
        media->hiddenBlock = vmsfsDriver->getWord(data, 16);
        media->hiddenBlocks = vmsfsDriver->getWord(data, 18);
        media->gameBlock = vmsfsDriver->getWord(data, 20);
        media->gameBlocks = 128;
        media->icon = data[14];
        media->sort = data[15];
        media->blockMask = 511;
        if (kdDevGetStorageInfo(&storage, kdGetDeviceInfo(device)) >= 0) {
            media->readPhases = storage.readAccesses;
            media->writePhases = storage.writeAccesses;
            media->readSize = 512 / storage.readAccesses;
            media->writeSize = 512 / storage.writeAccesses;
            return 0;
        }
    }
    vmsfb_sleep();
    return VMS_NO_DEVICE;
}

// @verified - d
int vmsio_block_write(int port, int block, const unsigned char *data) {
    Uint8 code;
    Sint32 error;
    const KdResponse *response;
    Uint32 device;
    const Uint8 *source;
    Sint32 request;
    int i, phase, size;
    VMVolume *volume = &vmsfsVolumes[port];

    if (!vmsio_ismount(port)) {
        vmsfb_sleep();
        return VMS_NO_DEVICE;
    }
    device = vmsPortTable[port];
    kdGetDevice(device);
    source = data;
    size = volume->media->writeSize;
    for (i = 0, phase = 0; i < volume->media->writePhases; i++, phase++) {
retry:
        while (1) {
            if (kdIsChanged(device))
            return VMS_DEVICE_CHANGED;
            request = kdSetBlockWrite(device, 2, 0, phase, block, source, size / 4);
            if (request >= 0)
                break;
            vmsfb_sleep();
        }
        while (!kdGetStatus(device, request))
            vmsfb_sleep();
        response = kdGetDevice(device);
        if (kdIsChanged(device))
            return VMS_DEVICE_CHANGED;
        switch (response->code) {
        case MAPLE_ACK: break;
        case MAPLE_RESEND: goto retry;
        default: return VMS_NO_DEVICE;
        }
        source += size;
    }

retryError:
    while (1) {
        if (kdIsChanged(device))
            return VMS_DEVICE_CHANGED;
        request = kdSetGetLastError(device, 2, 0, phase, block);
        if (request >= 0)
            break;
        vmsfb_sleep();
    }
    while (!kdGetStatus(device, request))
        vmsfb_sleep();
    response = kdGetDevice(device);
    if (kdIsChanged(device))
        return VMS_DEVICE_CHANGED;
    if (!vmsioErrorHook || !vmsioErrorHook(port, block, &code, &error)) {
        code = response->code;
        error = response->error;
    }
    switch (code) {
    case MAPLE_ACK: return 0;
    case MAPLE_FILE_ERROR: return VMS_WRITE_ERROR;
    case MAPLE_RESEND: goto retryError;
    default: return VMS_NO_DEVICE;
    }
}

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern Sint32 kdSetFunctionCommand(Uint32 port, Uint32 function, Sint8 command, const void *data, Uint32 words);

// @verified - d
Sint32 vmsio_bank_request(Uint32 device, Uint32 write, Uint32 extended, Uint32 select, Uint32 bank) {
    Uint32 packet;
    Sint8 *out = (Sint8 *)&packet;

    *out++ = write ? -1 : 0;
    *out++ = extended ? -1 : 0;
    *out++ = select ? -1 : 0;
    *out++ = bank;
    return kdSetFunctionCommand(device, 2, 31, &packet, 1);
}

#define IS_BANK_PRODUCT(name) ((name)[0] == 'B' && (name)[1] == 'A' && (name)[2] == 'N' && (name)[3] == 'K')

// @verified - d
int vmsio_set_media(int port, unsigned mode) {
    Uint32 device = vmsPortTable[port];
    const KdResponse *response = kdGetDevice(device);
    const PDS_PERIPHERALINFO *info = kdGetDeviceInfo(device);
    const Sint8 *data;
    Sint32 request;
    Sint32 bank;

    if (response->connected && (info->type & PDD_DEVTYPE_STORAGE)) {
        kdRecognizeChanged(device);
        data = info->product_name;
        if (!IS_BANK_PRODUCT(data))
            return 0;
retry:
        while (kdGetDevice(device), (request = vmsio_bank_request(device, 0, 0, 1, mode)) < 0)
            vmsfb_sleep();
        while (!kdGetStatus(device, request))
            vmsfb_sleep();
        response = kdGetDevice(device);
        if (kdIsChanged(device)) {
            vmsfb_sleep();
            return VMS_DEVICE_CHANGED;
        }
        data = (const Sint8 *)response->data + 8;
        switch (response->code) {
        case MAPLE_DATA: bank = data[3]; break;
        case MAPLE_FILE_ERROR: return VMS_NOT_SUPPORTED;
        case MAPLE_RESEND: goto retry;
        default: return VMS_NO_DEVICE;
        }
        if (bank != mode)
            return VMS_FAILED;
        return 0;
    }
    vmsfb_sleep();
    return VMS_NO_DEVICE;
}

// @verified - d
int vmsio_restore(int port, unsigned mode) {
    Uint32 device = vmsPortTable[port];
    const KdResponse *response = kdGetDevice(device);
    const PDS_PERIPHERALINFO *info = kdGetDeviceInfo(device);
    const Sint8 *data;
    Sint32 request;
    Uint32 extended;

    if (response->connected && (info->type & PDD_DEVTYPE_STORAGE)) {
        kdRecognizeChanged(device);
        data = info->product_name;
        if (!IS_BANK_PRODUCT(data))
            return 0;
retry:
        while (kdGetDevice(device), (request = vmsio_bank_request(device, 1, mode, 0, 0)) < 0)
            vmsfb_sleep();
        while (!kdGetStatus(device, request))
            vmsfb_sleep();
        response = kdGetDevice(device);
        if (kdIsChanged(device)) {
            vmsfb_sleep();
            return VMS_DEVICE_CHANGED;
        }
        data = (const Sint8 *)response->data + 8;
        switch (response->code) {
        case MAPLE_DATA: extended = (Uint8)data[1]; break;
        case MAPLE_FILE_ERROR: return VMS_FAILED;
        case MAPLE_RESEND: goto retry;
        default: return VMS_NO_DEVICE;
        }
        mode = mode ? 255 : 0;
        if (extended != mode)
            return VMS_FAILED;
        return 0;
    }
    vmsfb_sleep();
    return VMS_NO_DEVICE;
}

// @verified - d
int vmsio_preserve(int port, unsigned *mode, unsigned *extended, unsigned *banks) {
    Uint32 device = vmsPortTable[port];
    const KdResponse *response = kdGetDevice(device);
    const PDS_PERIPHERALINFO *info = kdGetDeviceInfo(device);
    const Sint8 *data;
    Sint32 request;
    int bank, bankCount, isExtended;

    if (response->connected && (info->type & PDD_DEVTYPE_STORAGE)) {
        kdRecognizeChanged(device);
        data = info->product_name;
        if (!IS_BANK_PRODUCT(data)) {
            if (mode)
                *mode = 0;
            if (extended)
                *extended = 0;
            if (banks)
                *banks = 1;
            return 0;
        }
retry:
        while (kdGetDevice(device), (request = vmsio_bank_request(device, 0, 0, 0, 0)) < 0)
            vmsfb_sleep();
        while (!kdGetStatus(device, request))
            vmsfb_sleep();
        response = kdGetDevice(device);
        if (kdIsChanged(device)) {
            vmsfb_sleep();
            return VMS_DEVICE_CHANGED;
        }
        data = (const Sint8 *)response->data + 8;
        switch (response->code) {
        case MAPLE_DATA:
            isExtended = data[1] != 0;
            bankCount = data[2] + 1;
            bank = data[3];
            break;
        case MAPLE_FILE_ERROR: return VMS_FAILED;
        case MAPLE_RESEND: goto retry;
        default: return VMS_NO_DEVICE;
        }
        if (mode)
            *mode = bank;
        if (extended)
            *extended = isExtended;
        if (banks)
            *banks = bankCount;
        return 0;
    }
    vmsfb_sleep();
    return VMS_NO_DEVICE;
}
#endif

#endif
