#ifndef SHENMUE_DC_PERIPHERAL_H
#define SHENMUE_DC_PERIPHERAL_H

#include <sg_pad.h>

enum {
    KD_OPTIMIZE = 0,
    KD_NOPCOUNT,
    KD_TIMEOUT,
    KD_SPEED,
    KD_DREQCOUNT,
    KD_SWAPMODE,
    KD_DEBUGMODE,
    KD_ROOTPLAY,
    KD_GUNMODE,
    KD_AUTOFLASH
};

void kdExitSystem(void);
const PDS_PERIPHERALINFO *kdGetDeviceInfo(Uint32 port);
Sint32 kdSetDriverMode(Uint32 mode, Sint32 value);
Sint32 kdGetDriverMode(Uint32 mode);
void kdSetHandler(Sint32 index, void (*handler)(void));
void kdGetGunPosition(Sint32 *x, Sint32 *y);
Sint32 kdGetGunLatchedPort(void);
void kdSetGunTrigger(Uint32 port);
void kdSetGunCallback(Sint32 (*func)(void));

#endif
