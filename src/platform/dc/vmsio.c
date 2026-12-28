#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "peripheral.h"

const Uint32 vmsPortTable[8] = {PDD_PORT_A1, PDD_PORT_A2, PDD_PORT_B1, PDD_PORT_B2, PDD_PORT_C1, PDD_PORT_C2, PDD_PORT_D1, PDD_PORT_D2};
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char vmsioBusyMessage[] = "***FATAL ERROR:Cannot get semaphore!\n";
#endif

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern Sint32 mpdrv_set_command(Uint32 port, Uint8 command, Uint32 function, Uint32 location, const void *data, Uint32 words);

// @verified - d
Sint32 vmsio_request(Uint32 port, Uint32 command, Uint32 function, Uint32 location, const void *data, Uint32 words) {
    return mpdrv_set_command(port, command, function, location, data, words);
}
#endif

#endif
