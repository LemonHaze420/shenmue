#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <string.h>

#include "mpdrv.h"

static volatile Uint32 mpSemaphore = 0;
volatile Uint8 *mpSemaphoreAddress = (volatile Uint8 *)&mpSemaphore;

extern const char mpdrvRootMasks[4];
Uint8 mpdrvConnectorDirections[16] = {0, 0, 1, 0, 2, 0, 0, 0, 3};
const char mpdrvBusyMessage[] = "***FATAL ERROR:Cannot get semaphore!\n";

#define MP_SYSTEM_MODE (*(volatile Uint32 *)0xa05f689c)

#define MP_SET_MARK(mark, a, b, c, d) \
    (mark)[3] = a; \
    (mark)[2] = b; \
    (mark)[1] = c; \
    (mark)[0] = d

typedef struct {
    Uint8 type[4];
    Uint8 reserved[3][4];
} MpInfoBytes;

typedef union {
    Uint32 value;
    Uint8 bytes[4];
} MpWord;

Sint32 mpdrv_check_connection(MpDevice *device, const Uint32 *response);
Sint32 mpdrv_receive_header(MpDevice *device, const Uint32 *response);
Sint32 mpdrv_receive_main(Uint32 root, PDS_PERIPHERALINFO *info, MpDevice *device, Uint32 *response);
Sint32 mpdrv_receive_unit(Uint32 address, const MpRoot *root, PDS_PERIPHERALINFO *info, MpDevice *device, Uint32 *response);
Sint32 mpdrv_receive_info(PDS_PERIPHERALINFO *info, const MpDevice *device, const Uint32 *response);
Sint32 mpdrv_clear_info(PDS_PERIPHERALINFO *info);

// @verified - d
void mpdrv_init_work(void) {
    int i;
    int j;
    int mode;
    int mask;
    char roots[4];

    mpdrvState->receiveBank = 0;
    mpdrvState->sendBank = 0;
    for (i = 0; i < MP_PORTS; ++i) {
        mpdrvState->receive[0][i] = (Uint32 *)(mpdrvState->receiveBuffer + i * 1024);
        mpdrvState->receive[1][i] = (Uint32 *)(mpdrvState->receiveBuffer + (i + MP_PORTS) * 1024);
    }
    mpdrvState->send[0] = (Uint32 *)mpdrvState->sendBuffer;
    mpdrvState->send[1] = (Uint32 *)(mpdrvState->sendBuffer + 0x3000);
    mpdrvState->command = mpdrvState->send[0];
    mpdrv_fill((Uint32 *)mpdrvState->roots, 0, sizeof(mpdrvState->roots) / 4);
    mpdrv_fill((Uint32 *)mpdrvState->devices, 0, sizeof(mpdrvState->devices) / 4);
    for (i = 0; i < MP_PORTS; ++i)
        mpdrv_clear_info(&mpdrvState->info[i]);
    for (i = 0; i < MP_PORTS; ++i)
        mpdrvState->enabled[i] = 0;
    memcpy(roots, mpdrvRootMasks, sizeof(roots));
    mode = MP_SYSTEM_MODE & 0xff;
    if (mode <= 1)
        mask = 7;
    else
        mask = 15;
    for (i = 0; i < MP_ROOTS; ++i) {
        if (roots[i] & mask) {
            mpdrvState->enabled[i * MP_UNITS] = 'R';
            for (j = 0; j < MP_UNITS - 1; ++j)
                mpdrvState->enabled[i * MP_UNITS + j + 1] = 'E';
        }
    }
    mpdrvState->timeout = 0xc3500000;
    mpdrvState->frameBytes = 0;
    mpdrvState->commandWords = 0;
    mpdrvState->request = 1;
    mpdrvState->debugMode = 0;
    mpdrvState->reserved10ec = 0;
    mpdrvState->pollDriver = 0;
    mpdrvState->nopCount = 5;
    mpdrvState->speed = 0;
    mpdrvState->deviceRequestCount = 10;
    mpdrvState->rootPlay = 5;
    mpdrvState->optimize = 0;
    mpdrvState->activeOptimize = 0;
    mpdrvState->gunMode = 0;
    mpdrvState->activeGunMode = 0;
    mpdrvState->autoFlash = 0;
    MP_SET_MARK(mpdrvState->mark, 'P', 'O', 'R', 'T');
    MP_SET_MARK(mpdrvState->deviceMark, 'D', 'E', 'V', ' ');
    MP_SET_MARK(mpdrvState->infoMark, 'I', 'N', 'F', 'O');
    MP_SET_MARK(mpdrvState->enableMark, 'E', 'N', 'B', 'L');
    MP_SET_MARK(mpdrvState->statusMark, 'S', 'T', 'A', 'T');
    MP_SET_MARK(mpdrvState->addressMark, 'R', 'A', 'D', 'R');
    MP_SET_MARK(mpdrvState->timeoutMark, 'T', 'O', 'U', 'T');
    MP_SET_MARK(mpdrvState->requestMark, 'D', 'R', 'Q', 'C');
    MP_SET_MARK(mpdrvState->functionMark, 'F', 'U', 'N', 'C');
    MP_SET_MARK(mpdrvState->endMark, 'E', 'N', 'D', ' ');
    mpdrv_swapmode(0);
    mpdrv_init_registers();
}

// @verified - d
Sint32 mpdrv_set_nop(Sint32 count) {
    Uint32 *command;
    int i;

    mpdrvState->command += mpdrvState->commandWords;
    command = mpdrvState->command;
    for (i = 0; i < count; ++i)
        *command++ = 0x700;
    mpdrvState->commandWords = count;
    mpdrvState->frameBytes += count * 4;
    return 0;
}

// @verified - d
Sint32 mpdrv_set_command(Uint32 port, Uint8 command, const Uint32 *data, Sint32 words, const void *extra, Sint32 extraWords) {
    Uint32 *packet;
    Sint32 total;
    Sint32 commandWords;
    Sint32 address;
    Uint32 rootAddress;
    Uint32 channel;
    Uint32 root;
    Uint32 request;
    int i;

    if (mpdrvState->devices[port].command)
        return -1;
    mpdrvState->devices[port].command = command;
    total = words + extraWords;
    commandWords = total + 3;
    address = _mp_Per2APTable[port];
    rootAddress = address & 0xc0;
    channel = rootAddress >> 6;
    root = channel & 3;
    if (mpdrvState->nopCount > 0 && mpdrvState->commandWords > 0 && root == ((*(Sint32 *)mpdrvState->command >> 16) & 3))
        mpdrv_set_nop(mpdrvState->nopCount);
    mpdrvState->command += mpdrvState->commandWords;
    packet = mpdrvState->command;
    *packet++ = (root << 16) | (total & 0xff);
    *packet++ = (Uint32)mpdrv_physical_address(mpdrvState->receive[mpdrvState->receiveBank][port]);
    {
        const Sint32 *source = (const Sint32 *)data;
        if (mpdrvState->swapMode == 1) {
            *packet++ = (command << 24) | (address << 16) | (rootAddress << 8) | (total & 0xff);
            for (i = 0; i < words; ++i)
                *packet++ = *source++;
        } else {
            *packet++ = (total << 24) | (rootAddress << 16) | (address << 8) | command;
            for (i = 0; i < words; ++i, ++packet) {
                Sint32 value = *source++;
                *packet = ((value << 24) & 0xff000000) | ((value << 8) & 0xff0000) | ((value >> 8) & 0xff00) | ((value >> 24) & 0xff);
            }
        }
    }
    if (mpdrvState->swapMode == 1) {
        const Sint8 *source = extra;
        for (i = 0; i < extraWords; ++i) {
            *packet++ = ((source[0] << 24) & 0xff000000) | ((source[1] << 16) & 0xff0000) | ((source[2] << 8) & 0xff00) | (source[3] & 0xff);
            source += 4;
        }
    } else {
        const Uint32 *source = extra;
        for (i = 0; i < extraWords; ++i)
            *packet++ = *source++;
    }
    mpdrvState->commandWords = commandWords;
    mpdrvState->frameBytes += commandWords * 4;
    mpdrvState->devices[port].request = request = mpdrvState->request;
    mpdrvState->request = (request + 1) & 0x7fffffff;
    if (!mpdrvState->request)
        mpdrvState->request = 1;
    return mpdrvState->devices[port].request;
}

// @verified - d
Sint32 mpdrv_set_command_direct(Uint32 port, Uint8 command, const Uint32 *data, Sint32 words, const void *extra, Sint32 extraWords) {
    Uint32 *packet;
    Sint32 total;
    Sint32 commandWords;
    Sint32 address;
    Uint32 rootAddress;
    Uint32 channel;
    Uint32 root;
    int i;

    total = words + extraWords;
    commandWords = total + 3;
    address = _mp_Per2APTable[port];
    rootAddress = address & 0xc0;
    channel = rootAddress >> 6;
    root = channel & 3;
    if (mpdrvState->nopCount > 0 && mpdrvState->commandWords > 0 && root == ((*(Sint32 *)mpdrvState->command >> 16) & 3))
        mpdrv_set_nop(mpdrvState->nopCount);
    mpdrvState->command += mpdrvState->commandWords;
    packet = mpdrvState->command;
    *packet++ = (root << 16) | (total & 0xff);
    *packet++ = (Uint32)mpdrv_physical_address(mpdrvState->receive[mpdrvState->receiveBank][port]);
    {
        const Sint32 *source = (const Sint32 *)data;
        if (mpdrvState->swapMode == 1) {
            *packet++ = (command << 24) | (address << 16) | (rootAddress << 8) | (total & 0xff);
            for (i = 0; i < words; ++i)
                *packet++ = *source++;
        } else {
            *packet++ = (total << 24) | (rootAddress << 16) | (address << 8) | command;
            for (i = 0; i < words; ++i, ++packet) {
                Sint32 value = *source++;
                *packet = ((value << 24) & 0xff000000) | ((value << 8) & 0xff0000) | ((value >> 8) & 0xff00) | ((value >> 24) & 0xff);
            }
        }
    }
    if (mpdrvState->swapMode == 1) {
        const Sint8 *source = extra;
        for (i = 0; i < extraWords; ++i) {
            *packet++ = ((source[0] << 24) & 0xff000000) | ((source[1] << 16) & 0xff0000) | ((source[2] << 8) & 0xff00) | (source[3] & 0xff);
            source += 4;
        }
    } else {
        const Uint32 *source = extra;
        for (i = 0; i < extraWords; ++i)
            *packet++ = *source++;
    }
    mpdrvState->commandWords = commandWords;
    mpdrvState->frameBytes += commandWords * 4;
    return 0;
}

#define MP_SET_CONTROL(code) \
    mpdrvState->command += mpdrvState->commandWords; \
    *mpdrvState->command = (root << 16) | (code); \
    mpdrvState->commandWords = 1; \
    mpdrvState->frameBytes += 4

// @verified - d
Sint32 mpdrv_set_reset(Uint32 root) {
    MP_SET_CONTROL(0x300);
    return 0;
}

// @verified - d
Sint32 mpdrv_set_occupy(Uint32 root) {
    MP_SET_CONTROL(0x200);
    return 0;
}

// @verified - d
Sint32 mpdrv_set_release(Uint32 root) {
    MP_SET_CONTROL(0x400);
    return 0;
}

// @verified - d
Sint32 mpdrv_receive_root(Uint32 root) {
    MpRoot *status = &mpdrvState->roots[root];
    MpWord word = {*mpdrvState->receive[1 - mpdrvState->receiveBank][_mp_RootDeviceNo[root]]};
    Uint8 *bytes = word.bytes;
    Uint8 current;
    Sint32 result;

    if (word.value == 0xffffff00 || word.value == 0xffffffff) {
        status->failures++;
        if (status->failures > mpdrvState->rootPlay) {
            current = 0;
            result = -1;
        } else {
            return 0;
        }
    } else {
        if (mpdrvState->swapMode == 1) {
            bytes = word.bytes;
            bytes++;
        } else {
            bytes = word.bytes;
            bytes++;
            bytes++;
        }
        current = *bytes;
        result = 0;
        status->failures = 0;
    }
    status->previous = status->current;
    status->current = current;
    status->attached = (status->previous ^ current) & current;
    status->detached = (status->current | status->previous) ^ status->current;
    return result;
}

// @verified - d
Sint32 mpdrv_receive_port(Uint32 port, Uint32 root) {
    MpRoot *status = &mpdrvState->roots[root];
    MpDevice *device = &mpdrvState->devices[port];
    PDS_PERIPHERALINFO *info = &mpdrvState->info[port];
    Uint32 *response = mpdrvState->receive[1 - mpdrvState->receiveBank][port];
    Uint32 unit;
    Sint32 result;

    device->wasConnected = device->connected;
    device->previousNext = device->next;
    if (device->sentRequest) {
        device->completedRequest = device->sentRequest;
        device->sentRequest = 0;
    }
    unit = _mp_Per2APTable[port] & 0x1f;
    if (unit)
        result = mpdrv_receive_unit(unit, status, info, device, response);
    else
        result = mpdrv_receive_main(root, info, device, response);
    if (device->sentCommand)
        device->response = mpdrvState->receive[1 - mpdrvState->receiveBank][port];
    if (device->recognized) {
        device->changed = 0;
        device->recognized = 0;
    }
    device->changed |= device->attached;
    device->changed |= device->detached;
    return result;
}

// @verified - d
Sint32 mpdrv_check_connection(MpDevice *device, const Uint32 *response) {
    if (device->sentCommand == MP_DEVICE_REQUEST) {
        if (device->code == MP_DEVICE_STATUS)
            device->connected = 1;
        else
            device->connected = 0;
    } else {
        if (device->code == 0 || device->code == MP_NO_RESPONSE)
            device->connected = 0;
        else
            device->connected = 1;
    }
    return 0;
}

// @verified - d
Sint32 mpdrv_clear_header(MpDevice *device) {
    device->words = 0xff;
    device->sender = 0xff;
    device->receiver = 0xff;
    device->code = 0xff;
    device->function = -1;
    return 0;
}

// @verified - d
Sint32 mpdrv_receive_header(MpDevice *device, const Uint32 *response) {
    MpWord word = {*response++};

    if (mpdrvState->swapMode == 1) {
        Uint8 *source = word.bytes;
        Uint8 *destination = &device->words;
        *destination-- = *source++;
        *destination-- = *source++;
        *destination-- = *source++;
        *destination-- = *source++;
    } else {
        Uint8 *source = word.bytes;
        Uint8 *destination = &device->code;
        *destination++ = *source++;
        *destination++ = *source++;
        *destination++ = *source++;
        *destination++ = *source++;
    }
    if (device->code == MP_NO_RESPONSE)
        device->function = -1;
    else if (device->code < 0xe0)
        device->function = 0;
    else
        device->function = *response;
    return 0;
}

// @verified - d
Sint32 mpdrv_receive_main(Uint32 root, PDS_PERIPHERALINFO *info, MpDevice *device, Uint32 *response) {
    mpdrv_receive_header(device, response);
    mpdrv_check_connection(device, response);
    device->attached = device->connected & (device->wasConnected ^ device->connected);
    device->detached = (device->connected | device->wasConnected) ^ device->connected;
    if (mpdrvState->swapMode == 1 && device->code != MP_NO_RESPONSE && device->code)
        mpdrv_swaplong(response, (*response & 0xff) + 1);
    if (device->connected)
        device->next = MP_GET_CONDITION;
    else
        device->next = MP_DEVICE_REQUEST;
    if (device->attached) {
        info->is_root = 1;
        mpdrv_receive_info(info, device, response);
    }
    if (device->detached)
        mpdrv_clear_info(info);
    return 0;
}

// @verified - d
Sint32 mpdrv_receive_unit(Uint32 address, const MpRoot *root, PDS_PERIPHERALINFO *info, MpDevice *device, Uint32 *response) {
    Uint8 unit = address;

    mpdrv_receive_header(device, response);
    device->attached = 0;
    device->detached = 0;
    if (root->attached & unit) {
        device->next = MP_DEVICE_REQUEST;
        device->connected = 0;
        device->failures++;
    }
    if (root->detached & unit) {
        device->next = MP_DEVICE_KILL;
        device->connected = 0;
        device->detached = 1;
        device->failures = 0;
    }
    if (root->current & unit) {
        if (device->sentCommand == 0) {
            if (device->connected)
                device->next = 0;
        } else if (device->sentCommand == MP_DEVICE_REQUEST) {
            if (device->code == MP_DEVICE_STATUS) {
                device->attached = 1;
                device->connected = 1;
                device->next = 0;
            } else {
                device->failures++;
                if (device->failures > mpdrvState->deviceRequestCount) {
                    device->connected = 0;
                    device->next = 0xff;
                    device->failures = 0;
                } else {
                    device->next = MP_DEVICE_REQUEST;
                }
            }
        } else if (device->sentCommand == MP_DEVICE_KILL) {
            device->detached = 1;
            device->connected = 0;
            device->next = 0xff;
            device->failures = 0;
        } else if (device->sentCommand) {
            device->next = 0;
        }
    } else {
        device->next = 0xff;
        device->connected = 0;
    }
    if (device->connected && device->sentCommand && mpdrvState->swapMode == 1 && *response != 0xffffffff && *response != 0xffffff00)
        mpdrv_swaplong(response, (*response & 0xff) + 1);
    if (device->attached) {
        info->is_root = 0;
        mpdrv_receive_info(info, device, response);
    }
    if (device->detached) {
        info->is_root = 0;
        mpdrv_clear_info(info);
    }
    return 0;
}

// @verified - d
Sint32 mpdrv_receive_info(PDS_PERIPHERALINFO *info, const MpDevice *device, const Uint32 *response) {
    const Sint8 *source = (const Sint8 *)response;
    int i;

    source += 4;
    info->type = (source[0] << 24) | ((Uint8)source[1] << 16) | ((Uint8)source[2] << 8) | (Uint8)source[3];
    source += 4;
    for (i = 0; i < 4; ++i)
        ((MpInfoBytes *)info)->reserved[0][i] = *source++;
    for (i = 0; i < 4; ++i)
        ((MpInfoBytes *)info)->reserved[1][i] = *source++;
    for (i = 0; i < 4; ++i)
        ((MpInfoBytes *)info)->reserved[2][i] = *source++;
    info->area_code = *source++;
    if (info->is_root) {
        info->connector_dir[0] = *source & 3;
        info->connector_dir[1] = (*source >> 2) & 3;
    } else {
        info->connector_dir[0] = mpdrvConnectorDirections[*source & 15];
        info->connector_dir[1] = 0;
    }
    if (mpdrvState->swapMode == 1) {
        for (i = 0; i < 31; ++i)
            info->product_name[i] = *source++;
        info->product_name[31] = 0;
    } else {
        source++;
        for (i = 0; i < 30; ++i)
            info->product_name[i] = *source++;
        info->product_name[30] = 0;
        info->product_name[31] = 0;
    }
    for (i = 0; i < 60; ++i)
        info->license[i] = *source++;
    info->license[60] = 0;
    info->stdby_pow = (source[1] << 8) | (Uint8)source[0];
    info->max_pow = (source[3] << 8) | (Uint8)source[2];
    return 0;
}

// @verified - d
Sint32 mpdrv_clear_info(PDS_PERIPHERALINFO *info) {
    int i;

    mpdrv_fill((Uint32 *)info, 0, sizeof(PDS_PERIPHERALINFO) / 4);
    info->product_name[0] = '(';
    info->product_name[1] = 'n';
    info->product_name[2] = 'o';
    info->product_name[3] = 'n';
    info->product_name[4] = 'e';
    info->product_name[5] = ')';
    for (i = 6; i < 31; ++i)
        info->product_name[i] = ' ';
    info->product_name[31] = 0;
    return 0;
}

// @verified - d
Sint32 mpdrv_set_getcond_ns(Uint32 port, Uint32 function) {
    Uint32 data[1];

    data[0] = function;
    return mpdrv_set_command(port, MP_GET_CONDITION, data, 1, 0, 0);
}

// @verified - d
Sint32 mpdrv_set_dreq_ns(Uint32 port) {
    return mpdrv_set_command(port, MP_DEVICE_REQUEST, 0, 0, 0, 0);
}

// @verified - d
Sint32 mpdrv_set_dkill_ns(Uint32 port) {
    return mpdrv_set_command(port, MP_DEVICE_KILL, 0, 0, 0, 0);
}

// @verified - d
Sint32 mpdrv_set_dreset_ns(Uint32 port) {
    return mpdrv_set_command(port, MP_DEVICE_RESET, 0, 0, 0, 0);
}

// @verified - d
Sint32 mpdrv_set_allstatreq_ns(Uint32 port) {
    return mpdrv_set_command(port, MP_ALL_STATUS_REQUEST, 0, 0, 0, 0);
}

// @verified - d
Sint32 mpdrv_set_getminfo_ns(Uint32 port, Uint32 function, Uint32 unit) {
    Uint32 data[2];

    data[0] = function;
    data[1] = unit << 24;
    return mpdrv_set_command(port, MP_GET_MEDIA_INFO, data, 2, 0, 0);
}

// @verified - d
Sint32 mpdrv_set_bread_ns(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block) {
    Uint32 data[2];

    data[0] = function;
    data[1] = (unit << 24) | (phase << 16) | block;
    return mpdrv_set_command(port, MP_BLOCK_READ, data, 2, 0, 0);
}

// @verified - d
Sint32 mpdrv_set_bwrite_ns(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block, const void *source, Sint32 words) {
    Uint32 data[2];

    data[0] = function;
    data[1] = (unit << 24) | (phase << 16) | block;
    return mpdrv_set_command(port, MP_BLOCK_WRITE, data, 2, source, words);
}

// @verified - d
Sint32 mpdrv_set_getlerr_ns(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block) {
    Uint32 data[2];

    data[0] = function;
    data[1] = (unit << 24) | (phase << 16) | block;
    return mpdrv_set_command(port, MP_GET_LAST_ERROR, data, 2, 0, 0);
}

// @verified - d
Sint32 mpdrv_set_transagain_ns(Uint32 port) {
    return mpdrv_set_command(port, MP_TRANSMIT_AGAIN, 0, 0, 0, 0);
}

// @verified - d
Sint32 mpdrv_set_arctrl_ns(Uint32 port, const void *control) {
    Uint32 data[1];

    data[0] = 32;
    return mpdrv_set_command(port, MP_AR_CONTROL, data, 1, control, 1);
}

// @verified - d
Sint32 mpdrv_set_ft4ctrl_ns(Uint32 port, const void *control) {
    Uint32 data[1];

    data[0] = 16;
    return mpdrv_set_command(port, MP_FT4_CONTROL, data, 1, control, 1);
}

// @verified - d
Sint32 mpdrv_set_setcond_ns(Uint32 port, Uint32 function, const void *source, Sint32 words) {
    Uint32 data[1];

    data[0] = function;
    return mpdrv_set_command(port, MP_SET_CONDITION, data, 1, source, words);
}

// @verified - d
Sint32 mpdrv_set_end_ns(void) {
    *mpdrvState->command |= 0x80000000;
    return 0;
}

// @verified - d
Sint32 mpdrv_fill(Uint32 *destination, Uint32 value, Sint32 words) {
    int i;

    for (i = 0; i < words; ++i)
        *destination++ = value;
    return words;
}

// @verified - d
Uint32 *mpdrv_physical_address(Uint32 *address) {
    return (Uint32 *)((Uint32)address & 0x0fffffff);
}

// @verified - d
Uint32 *mpdrv_virtual_address(Uint32 *address) {
    return address;
}

// @verified - d
void mpdrv_init_registers(void) {
    mpdrvState->registers = (volatile MpRegisters *)0xa05f6c00;
}

const char mpdrvRootMasks[4] = {1, 2, 4, 8};

#endif
