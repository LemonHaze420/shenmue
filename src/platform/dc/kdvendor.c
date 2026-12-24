#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

#include "kdapi.h"

extern Sint32 mpdrv_set_getcond_data(Uint32 port, Uint32 function, const void *data, Uint32 words);
extern Sint32 mpdrv_set_ft11ctrl(Uint32 port, Uint32 control);
extern Sint32 mpdrv_set_function_command(Uint32 port, Uint32 function, Sint8 command, const void *data, Uint32 words);
extern Sint32 mpdrv_set_vendor_command(Uint32 port, Sint8 command, Uint32 function, Uint32 location, const void *data, Uint32 words);

// @verified - d
Sint32 kdSetGetConditionData(Uint32 port, Uint32 function, const void *data, Uint32 words) {
    Sint32 request = mpdrv_set_getcond_data(port, function, data, words);

    if (mpdrvState->pollDriver)
        kdRecvFrame();
    return request;
}

// @verified - d
Sint32 kdSetFT11Control(Uint32 port, Uint32 control) {
    Sint32 request = mpdrv_set_ft11ctrl(port, control);

    if (mpdrvState->pollDriver)
        kdRecvFrame();
    return request;
}

// @verified - d
Sint32 kdSetFunctionCommand(Uint32 port, Uint32 function, Uint32 command, const void *data, Uint32 words) {
    Sint32 request = mpdrv_set_function_command(port, function, command, data, words);

    if (mpdrvState->pollDriver)
        kdRecvFrame();
    return request;
}

// @verified - d
Sint32 kdSetVendorCommand(Uint32 port, Uint32 command, Uint32 function, Uint32 location, const void *data, Uint32 words) {
    Sint32 request = mpdrv_set_vendor_command(port, command, function, location, data, words);

    if (mpdrvState->pollDriver)
        kdRecvFrame();
    return request;
}

#endif
