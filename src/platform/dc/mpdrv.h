#ifndef SHENMUE_DC_MPDRV_H
#define SHENMUE_DC_MPDRV_H

#include <sg_pad.h>

enum {
    MP_ROOTS = 4,
    MP_UNITS = 6,
    MP_PORTS = MP_ROOTS * MP_UNITS
};

enum {
    MP_IDLE,
    MP_DEVICE_REQUEST,
    MP_ALL_STATUS_REQUEST,
    MP_DEVICE_RESET,
    MP_DEVICE_KILL,
    MP_DEVICE_STATUS,
    MP_GET_CONDITION = 9,
    MP_GET_MEDIA_INFO,
    MP_BLOCK_READ,
    MP_BLOCK_WRITE,
    MP_GET_LAST_ERROR,
    MP_SET_CONDITION,
    MP_FT4_CONTROL,
    MP_AR_CONTROL,
    MP_TRANSMIT_AGAIN = 0xfc,
    MP_NO_RESPONSE = 0xff
};

typedef struct {
    Uint32 reserved0;
    Uint32 address;
    Uint32 reserved8[2];
    Uint32 select;
    Uint32 enable;
    Uint32 start;
    Uint32 reserved1c[25];
    Uint32 system;
    Uint32 reserved84[2];
    Uint32 protect;
} MpRegisters;

typedef struct {
    Uint8 current;
    Uint8 previous;
    Uint8 attached;
    Uint8 detached;
    Uint32 failures;
} MpRoot;

typedef struct {
    Uint8 connected;
    Uint8 wasConnected;
    Uint8 attached;
    Uint8 detached;
    Uint8 next;
    Uint8 previousNext;
    Uint8 command;
    Uint8 sentCommand;
    Uint8 code;
    Uint8 receiver;
    Uint8 sender;
    Uint8 words;
    Uint8 changed;
    Uint8 recognized;
    Uint32 *response;
    Uint32 function;
    Uint32 request;
    Uint32 sentRequest;
    Uint32 completedRequest;
    Uint32 failures;
    Uint32 reserved28;
} MpDevice;

typedef struct {
    char mark[4];
    MpRoot roots[MP_ROOTS];
    char deviceMark[4];
    MpDevice devices[MP_PORTS];
    char infoMark[4];
    PDS_PERIPHERALINFO info[MP_PORTS];
    char enableMark[4];
    char enabled[MP_PORTS];
    char statusMark[4];
    Uint32 gunMode;
    Uint32 activeGunMode;
    Uint32 reservedfb4[2];
    Uint32 autoFlash;
    Uint32 initialized;
    Uint32 sendBuffer;
    Uint32 receiveBuffer;
    Uint32 *command;
    Uint32 reservedfd0[2];
    Sint32 commandWords;
    Sint32 frameBytes;
    Uint32 request;
    char addressMark[4];
    Uint32 *receive[2][MP_PORTS];
    Uint32 *send[2];
    Uint32 *activeSend;
    Uint32 receiveBank;
    Uint32 sendBank;
    char timeoutMark[4];
    Uint32 timeout;
    Uint32 swapMode;
    Uint32 debugMode;
    Sint32 nopCount;
    Uint32 speed;
    char requestMark[4];
    Uint32 deviceRequestCount;
    Uint32 rootPlay;
    Sint32 optimize;
    Sint32 activeOptimize;
    Uint32 pollDriver;
    Uint32 reserved10ec;
    char functionMark[4];
    volatile MpRegisters *registers;
    char endMark[4];
} MpDriver;

extern MpDriver *mpdrvState;
extern const Uint8 _mp_Per2APTable[MP_PORTS];
extern const Sint32 _mp_RootDeviceNo[MP_ROOTS];

void mpdrv_dpf(const char *format, ...);
MpDevice *mpdrv_get_device(Uint32 port);
void mpdrv_swapmode(Uint32 mode);
void mpdrv_init_work(void);
Sint32 mpdrv_set_nop(Sint32 count);
Sint32 mpdrv_receive_root(Uint32 root);
Sint32 mpdrv_receive_port(Uint32 port, Uint32 root);
Sint32 mpdrv_set_getcond_ns(Uint32 port, Uint32 function);
Sint32 mpdrv_set_dreq_ns(Uint32 port);
Sint32 mpdrv_set_dkill_ns(Uint32 port);
Sint32 mpdrv_set_dreset_ns(Uint32 port);
Sint32 mpdrv_set_allstatreq_ns(Uint32 port);
Sint32 mpdrv_set_getminfo_ns(Uint32 port, Uint32 function, Uint32 unit);
Sint32 mpdrv_set_bread_ns(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block);
Sint32 mpdrv_set_bwrite_ns(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block, const void *data, Sint32 words);
Sint32 mpdrv_set_getlerr_ns(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block);
Sint32 mpdrv_set_transagain_ns(Uint32 port);
Sint32 mpdrv_set_arctrl_ns(Uint32 port, const void *control);
Sint32 mpdrv_set_ft4ctrl_ns(Uint32 port, const void *control);
Sint32 mpdrv_set_setcond_ns(Uint32 port, Uint32 function, const void *data, Sint32 words);
Sint32 mpdrv_set_end_ns(void);
Sint32 mpdrv_fill(Uint32 *destination, Uint32 value, Sint32 words);
Uint32 *mpdrv_physical_address(Uint32 *address);
void mpdrv_init_registers(void);
void mpdrv_swaplong(Uint32 *data, Uint32 words);

#endif
