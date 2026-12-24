#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

char kmiBtBuild[] =
    "\r\n"
    "COPYRIGHT        (C) NEC        Corporation 1998\r\n"
    "\r\n"
    "All rights reserved by NEC Corporation. This program must be\r\n"
    "used solely for the purpose for which it was furnished by NEC\r\n"
    "Corporation. No part of this program may be reproduced or\r\n"
    "disclosed to others, in any form, without the prior written\r\n"
    "permission of NEC Corporation.\r\n"
    "Use of copyright notice does not evidence publication of this\r\n"
    "program.\r\n"
    "\r\n"
    "Developed by \r\n"
    " * Semiconductor Solution Engineering Division\r\n"
    "   NEC Corpolation.\r\n"
    " * Home Multimedia Development Division\r\n"
    "   NEC Corpolation\r\n"
    " * Client Server Software Development Division\r\n"
    "   NEC Software,Ltd.\r\n";
volatile KMDEVICEEXTENSION *volatile kmiHardwareResource = 0;

// @verified - d
void kmiVerifyWriteRegister(KMDWORD address, KMDWORD value) {
    kmiWriteRegister(address, value);
}

// @verified - d
void kmiWaitAccurate(float milliseconds) {
    volatile KMDWORD i;
    for (i = 0; i < (KMINT32)(milliseconds * 2000.0f); ++i);
}

// @verified - d
void kmiFatalErrorEntry(KMDWORD error) {
    kmiDeviceExtension.callback[8].function((void *)error);
}

#endif
