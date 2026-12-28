#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <string.h>

extern unsigned char rfServers[2][3452];
extern void *rfCurrentServer;
extern void *rfPreviousServer;
extern int rfServerCount;
extern int rfSleep(int count);

// @verified - d
void rfInit(void) {
    memset(rfServers, 0, sizeof(rfServers));
    rfCurrentServer = 0;
    rfPreviousServer = 0;
    rfServerCount = 0;
}

// @verified - d
int rfSleepOnce(void) {
    return rfSleep(1);
}

#endif
