#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "mpdrv.h"

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#define MP_DMA_PROTECT 0x6155404f
#else
#define MP_DMA_PROTECT 0x615540ff
#endif

extern MpDriver mpdrvWork;
extern volatile Uint8 *mpSemaphoreAddress;

// @verified - d
Sint32 mpdrv_init(Uint32 send, Uint32 sendSize, Uint32 receive, Uint32 receiveSize) {
    int root;

    mpdrvState = &mpdrvWork;
    mpdrvState->sendBuffer = send;
    mpdrvState->receiveBuffer = receive;
    if (mpdrvState->sendBuffer & 31)
        mpdrvState->sendBuffer = (mpdrvState->sendBuffer + 32) & ~31;
    if (mpdrvState->receiveBuffer & 31)
        mpdrvState->receiveBuffer = (mpdrvState->receiveBuffer + 32) & ~31;
    mpdrvState->sendBuffer |= 0xa0000000;
    mpdrvState->receiveBuffer |= 0xa0000000;
    mpdrv_init_work();
    for (root = 0; root < MP_ROOTS; ++root) {
        if (mpdrvState->enabled[_mp_RootDeviceNo[root]])
            mpdrv_set_dreq_ns(_mp_RootDeviceNo[root]);
    }
    mpdrv_set_end_ns();
    mpdrvState->initialized = 1;
    mpdrvState->registers->protect = MP_DMA_PROTECT;
    mpdrvState->registers->select = 0;
    mpdrvState->registers->system = mpdrvState->timeout | mpdrvState->speed;
    mpdrvState->registers->enable = 1;
    return 0;
}

// @verified - d
Sint32 mpdrv_init_ex(const Sint32 *ports, const Uint32 *receive, Uint32 send, Sint32 count) {
    int i;
    int root;
    Uint32 port;

    mpdrvState = &mpdrvWork;
    mpdrvState->sendBuffer = send;
    mpdrvState->receiveBuffer = (Uint32)receive;
    if (mpdrvState->sendBuffer & 31)
        mpdrvState->sendBuffer = (mpdrvState->sendBuffer + 32) & ~31;
    if (mpdrvState->receiveBuffer & 31)
        mpdrvState->receiveBuffer = (mpdrvState->receiveBuffer + 32) & ~31;
    mpdrvState->sendBuffer |= 0xa0000000;
    mpdrvState->receiveBuffer |= 0xa0000000;
    mpdrv_init_work();
    for (i = 0; i < MP_PORTS; ++i) {
        mpdrvState->receive[0][i] = 0;
        mpdrvState->receive[1][i] = 0;
    }
    for (i = 0; i < count; ++i) {
        Uint32 address = receive[i];
        if (address & 31) {
            address += 32;
            address &= ~31;
        }
        address |= 0xa0000000;
        port = ports[i];
        mpdrvState->receive[0][port] = (Uint32 *)address;
        mpdrvState->receive[1][port] = (Uint32 *)(address + 1024);
    }
    mpdrvState->send[0] = (Uint32 *)mpdrvState->sendBuffer;
    mpdrvState->send[1] = (Uint32 *)(mpdrvState->sendBuffer + count * 1024);
    mpdrvState->command = mpdrvState->send[0];
    for (i = 0; i < MP_PORTS; ++i)
        mpdrvState->enabled[i] = 0;
    for (i = 0; i < count; ++i) {
        port = ports[i];
        switch (port) {
        case PDD_PORT_A0:
        case PDD_PORT_B0:
        case PDD_PORT_C0:
        case PDD_PORT_D0:
            mpdrvState->enabled[port] = 'r';
            break;
        default:
            mpdrvState->enabled[port] = 'e';
            break;
        }
    }
    for (root = 0; root < MP_ROOTS; ++root) {
        if (mpdrvState->enabled[_mp_RootDeviceNo[root]])
            mpdrv_set_dreq_ns(_mp_RootDeviceNo[root]);
    }
    mpdrv_set_end_ns();
    mpdrvState->initialized = 1;
    mpdrvState->registers->protect = MP_DMA_PROTECT;
    mpdrvState->registers->select = 0;
    mpdrvState->registers->system = mpdrvState->timeout | mpdrvState->speed;
    mpdrvState->registers->enable = 1;
    return 0;
}

// @verified - d
Sint32 mpdrv_set_frame(void) {
    int port;
    MpDevice *device = mpdrvState->devices;
    PDS_PERIPHERALINFO *info = mpdrvState->info;
    Uint32 function;

    if (mpdrvState->activeOptimize > 0)
        mpdrv_set_nop(mpdrvState->activeOptimize);
    for (port = 0; port < MP_PORTS; ++port, ++device, ++info) {
        if (mpdrvState->enabled[port] && !device->command) {
            switch (device->next) {
            case MP_IDLE:
            case MP_NO_RESPONSE:
                break;
            case MP_DEVICE_REQUEST: mpdrv_set_dreq_ns(port); break;
            case MP_ALL_STATUS_REQUEST: mpdrv_set_allstatreq_ns(port); break;
            case MP_DEVICE_RESET: mpdrv_set_dreset_ns(port); break;
            case MP_DEVICE_KILL: mpdrv_set_dkill_ns(port); break;
            case MP_GET_CONDITION:
                function = info->type;
                if (function & PDD_DEVTYPE_CONTROLLER)
                    function = PDD_DEVTYPE_CONTROLLER;
                mpdrv_set_getcond_ns(port, function);
                break;
            case MP_GET_MEDIA_INFO:
            case MP_BLOCK_READ:
            case MP_BLOCK_WRITE:
            case MP_GET_LAST_ERROR:
                break;
            }
        }
    }
    mpdrv_set_end_ns();
    return 0;
}

// @verified - d
Sint32 mpdrv_frame_unlock(void) {
    mpdrvState->initialized = 1;
    *mpSemaphoreAddress = 0;
    return 0;
}

// @verified - d
Sint32 mpdrv_frame_receive(void) {
    int root;
    int unit;

    for (root = 0; root < MP_ROOTS; ++root) {
        if (mpdrvState->enabled[_mp_RootDeviceNo[root]]) {
            mpdrv_receive_root(root);
            for (unit = 0; unit < MP_UNITS; ++unit) {
                if (mpdrvState->enabled[root * MP_UNITS + unit])
                    mpdrv_receive_port(root * MP_UNITS + unit, root);
            }
        }
    }
    return 0;
}

#endif
