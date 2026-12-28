#pragma once

#include "peripheral.h"

typedef struct {
    volatile Uint32 reserved0;
    volatile Uint32 list;
    volatile Uint32 reserved8[2];
    volatile Uint32 trigger;
    volatile Uint32 enable;
    volatile Uint32 start;
    volatile Uint32 reserved1c[25];
    volatile Uint32 system;
    volatile Uint32 status;
    volatile Uint32 reserved88;
    volatile Uint32 protection;
} MapleRegisters;

typedef struct {
    Uint8 identity[4];
    Uint8 reserved4[4];
    Uint8 capability[4];
    Uint8 reservedc[4];
    Uint32 type;
    Uint32 function;
    Uint8 reserved18[20];
} MapleDevice;

typedef struct {
    Uint8 state[0x28];
    MapleDevice devices[24];
    Uint8 queue[0xb74];
    Uint32 gunColor;
    Uint32 callbackBank;
    Uint8 transfer[0x124];
    Uint32 pollDriver;
    Uint8 reserved[8];
    MapleRegisters *registers;
} MapleState;

typedef struct {
    Uint32 port;
    Sint32 request;
    void (*callback)(Uint32 port, Sint32 request, const Uint8 *device, const PDS_PERIPHERALINFO *info);
} KdCallback;

typedef struct {
    Uint8 identity[4];
    Uint8 capability[4];
    Uint32 type;
    Uint32 function;
    Uint8 reserved[8];
} KdDevice;

typedef struct {
    Uint32 sent;
    Uint32 received;
    Uint32 vblank;
    Uint32 dmaComplete;
    Uint32 sendFailed;
    Uint32 receiveFailed;
    Uint32 vblankOver;
    Uint32 errors[4];
    Uint16 sendLine[2];
    Uint16 receiveLine[2];
    Uint16 overruns[2];
} KdStatistics;

extern MapleState *mpdrvState;
extern KdCallback kdCallbacks[48];
extern KdDevice kdDevices[24];
extern KdStatistics kdSystemInfo;
extern Uint32 kdgSendIndex;
extern Sint32 kdRecvFrame(void);
extern Sint32 kdGetStatus(Uint32 port, Sint32 request);
