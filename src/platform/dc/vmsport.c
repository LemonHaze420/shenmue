#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "peripheral.h"
#include "vmsfile.h"

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char vmsportBusyMessage[] = "***FATAL ERROR:Cannot get semaphore!\n";
#endif

extern const Uint32 vmsPortTable[];
extern Sint32 kdIsChanged(Uint32 port);

extern const Uint8 *kdGetDevice(Uint32 port);

// @verified - d
Sint32 vmsio_ismount(int slot) {
    Uint32 port = vmsPortTable[slot];
    const Uint8 *device = kdGetDevice(port);
    const PDS_PERIPHERALINFO *info = kdGetDeviceInfo(port);
    if (*device && !kdIsChanged(port) && (info->type & PDD_DEVTYPE_STORAGE)) return 1;
    return 0;
}

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern Sint32 mpdrv_set_command(Uint32 port, Uint8 command, const Uint32 *function, Uint32 functionWords, const void *data, Uint32 words);

// @verified - d
Sint32 mpdrv_get_condition(Uint32 port, Uint32 function, const void *data, Uint32 words) {
    return mpdrv_set_command(port, 9, &function, 1, data, words);
}

// @verified - d
Sint32 mpdrv_control_camera(Uint32 port, const void *data) {
    Uint32 function = 0x800;
    return mpdrv_set_command(port, 17, &function, 1, data, 1);
}

// @verified - d
Sint32 mpdrv_set_function_command_ns(Uint32 port, Uint32 function, Sint8 command, const void *data, Uint32 words) {
    Uint32 header = function;
    return mpdrv_set_command(port, command, &header, 1, data, words);
}
#endif

#endif
