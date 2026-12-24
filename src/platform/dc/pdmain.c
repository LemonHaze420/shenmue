#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "peripheral.h"

#include <string.h>

PDS_PERIPHERAL pdPeripherals[24];
Sint32 pdgKaedeInitFlag;
Uint32 pdgEnableSupport;
Sint32 pdgLogic;
Uint32 pdgGunMode;
Sint32 pdgPerError[24];
Uint8 pdgThOn, pdgThOff;
const Sint32 pdGunPorts[4] = {PDD_PORT_A0, PDD_PORT_B0, PDD_PORT_C0, PDD_PORT_D0};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char pdgBuild[] = "\npd Ver 1.50 Build:Oct 21 2000 19:31:03\n";
#else
const char pdgBuild[] = "\npd Ver 1.50 Build:Feb 20 2001 11:44:55\n";
#endif
const Sint32 pdgGunHandlerNo = 10;
const Sint32 pdgAutoServer = 1;

extern void pdResetPeripheral(PDS_PERIPHERAL *peripheral);

const PDS_PERIPHERAL *pdGetPeripheral(Uint32 port) {
    return pdPeripherals + port;
}

void pdExitPeripheral(void) {
    int port;

    if (pdgKaedeInitFlag)
        kdExitSystem();
    memset(pdPeripherals, 0, sizeof(pdPeripherals));
    for (port = 0; port < 24; port++) {
        pdResetPeripheral(pdPeripherals + port);
        pdgPerError[port] = 0;
    }
}

Sint32 pdGetPeripheralError(Uint32 port) {
    return pdgPerError[port];
}

const PDS_PERIPHERALINFO *pdGetPeripheralInfo(Uint32 port) {
    return kdGetDeviceInfo(port);
}

void pdSetMode(Sint32 mode) {
    kdSetDriverMode(KD_SWAPMODE, mode);
}

Sint32 pdGetMode(void) {
    return kdGetDriverMode(KD_SWAPMODE);
}

void pdSetOptimize(Uint32 count) {
    kdSetDriverMode(KD_OPTIMIZE, count);
}

Uint32 pdGetOptimize(void) {
    return kdGetDriverMode(KD_OPTIMIZE);
}

void pdSetThreshold(Uint8 on, Uint8 off) {
    pdgThOn = on;
    pdgThOff = off;
}

void pdGunEnter(Uint32 portbit) {
    if (portbit) {
        kdSetDriverMode(KD_GUNMODE, portbit);
        kdSetDriverMode(KD_AUTOFLASH, -1);
        pdgGunMode = portbit;
    }
}

void pdGunLeave(void) {
    kdSetDriverMode(KD_GUNMODE, 0);
    kdSetDriverMode(KD_AUTOFLASH, 0);
    kdSetHandler(10, 0);
    pdgGunMode = 0;
}

Sint32 pdGunCheck(void) {
    return kdGetDriverMode(KD_GUNMODE);
}

void pdGunGetPosition(Sint32 *x, Sint32 *y) {
    kdGetGunPosition(x, y);
}

void pdGunSetFlashColor(Uint32 color) {
    kdSetDriverMode(KD_AUTOFLASH, color);
}

Uint32 pdGunGetFlashColor(void) {
    return kdGetDriverMode(KD_AUTOFLASH);
}

Sint32 pdGunGetLatchedPort(void) {
    Sint32 port = kdGetGunLatchedPort();
    if (port > 0)
        port = pdGunPorts[port];
    return port;
}

void pdGunSetTrigger(Uint32 port) {
    switch (port) {
    case PDD_PORT_A0: kdSetGunTrigger(0); break;
    case PDD_PORT_B0: kdSetGunTrigger(1); break;
    case PDD_PORT_C0: kdSetGunTrigger(2); break;
    case PDD_PORT_D0: kdSetGunTrigger(3); break;
    }
}

void pdGunSetCallback(Sint32 (*func)(void)) {
    kdSetGunCallback(func);
}

#endif
