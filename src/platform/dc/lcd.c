#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "peripheral.h"

#include <sg_lcd.h>

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char pdgLcdBuild[] = "\npdLcd Ver 1.04 Build:Oct 21 2000 19:30:29\n";
#else
const char pdgLcdBuild[] = "\npdLcd Ver 1.04 Build:Feb 20 2001 11:44:31\n";
#endif

const Uint8 pdgLcdDirections[16] = {
    PDD_LCD_DIRECTION_FLIP, PDD_LCD_DIRECTION_NORMAL, PDD_LCD_DIRECTION_LEFT, PDD_LCD_DIRECTION_RIGHT,
    PDD_LCD_DIRECTION_NORMAL, PDD_LCD_DIRECTION_FLIP, PDD_LCD_DIRECTION_RIGHT, PDD_LCD_DIRECTION_LEFT,
    PDD_LCD_DIRECTION_RIGHT, PDD_LCD_DIRECTION_LEFT, PDD_LCD_DIRECTION_FLIP, PDD_LCD_DIRECTION_NORMAL,
    PDD_LCD_DIRECTION_LEFT, PDD_LCD_DIRECTION_RIGHT, PDD_LCD_DIRECTION_NORMAL, PDD_LCD_DIRECTION_FLIP
};

const Uint8 pdgLcdNo[24] = {
    0xff, 0, 1, 0xff, 0xff, 0xff,
    0xff, 2, 3, 0xff, 0xff, 0xff,
    0xff, 4, 5, 0xff, 0xff, 0xff,
    0xff, 6, 7, 0xff, 0xff, 0xff
};

const Uint8 pdgLcdRootPort[24] = {
    PDD_PORT_A0, PDD_PORT_A0, PDD_PORT_A0, PDD_PORT_A0, PDD_PORT_A0, PDD_PORT_A0,
    PDD_PORT_B0, PDD_PORT_B0, PDD_PORT_B0, PDD_PORT_B0, PDD_PORT_B0, PDD_PORT_B0,
    PDD_PORT_C0, PDD_PORT_C0, PDD_PORT_C0, PDD_PORT_C0, PDD_PORT_C0, PDD_PORT_C0,
    PDD_PORT_D0, PDD_PORT_D0, PDD_PORT_D0, PDD_PORT_D0, PDD_PORT_D0, PDD_PORT_D0
};

void pdLcdInit(void) {
}

Sint32 pdLcdGetDirection(Uint32 port) {
    const PDS_PERIPHERALINFO *root = kdGetDeviceInfo(pdgLcdRootPort[port]);
    const PDS_PERIPHERALINFO *lcd = kdGetDeviceInfo(port);
    int connector;

    switch (port) {
    case PDD_PORT_A2:
    case PDD_PORT_B2:
    case PDD_PORT_C2:
    case PDD_PORT_D2:
        connector = 1;
        break;
    default:
        connector = 0;
        break;
    }
    return pdgLcdDirections[root->connector_dir[connector] * 4 + lcd->connector_dir[0]];
}

void pdLcdExit(void) {
}

#endif
