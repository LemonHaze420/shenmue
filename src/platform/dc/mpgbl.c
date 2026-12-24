#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "mpdrv.h"

const Uint8 _mp_Per2APTable[MP_PORTS] = {
    0x20, 0x01, 0x02, 0x04, 0x08, 0x10,
    0x60, 0x41, 0x42, 0x44, 0x48, 0x50,
    0xa0, 0x81, 0x82, 0x84, 0x88, 0x90,
    0xe0, 0xc1, 0xc2, 0xc4, 0xc8, 0xd0
};
const Sint32 _mp_RootDeviceNo[MP_ROOTS] = {PDD_PORT_A0, PDD_PORT_B0, PDD_PORT_C0, PDD_PORT_D0};
const Uint32 _mp_MajorVersion = 1;
const Uint32 _mp_MinorVersion = 3;

MpDriver *mpdrvState;
MpDriver mpdrvWork;

#endif
