#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <sg_xpt.h>

extern Sint32 mpdrv_set_reset(Uint32 port);
extern void rfSleepOnce(void);

// @verified - d
Sint32 mpdrv_set_hreset_ns(Uint32 port) {
    return mpdrv_set_reset(port);
}

// @verified - d
Sint32 mpdrv_set_hreset(Uint32 port) {
    return mpdrv_set_hreset_ns(port);
}

// @verified - d
void vmsfb_sleep(void) {
    rfSleepOnce();
}

#endif
