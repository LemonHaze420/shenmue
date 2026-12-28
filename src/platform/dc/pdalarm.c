#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "peripheral.h"

extern Sint32 pdTmrIsReady(Uint32 port);
extern Sint32 kdSetSetCondition(Uint32 port, Uint32 function, const void *data, Uint32 words);

/* The VMU buzzer belongs to the timer function. */
Sint32 pdTmrAlarm(Uint32 port, const Uint8 *packet) {
    Uint32 parameters;
    Uint8 *p;

    if (!pdTmrIsReady(port))
        return -2;
    p = (Uint8 *)&parameters;
    *p++ = packet[0];
    *p++ = packet[1];
    *p++ = packet[2];
    *p++ = packet[3];
    if (kdSetSetCondition(port, 8, &parameters, 1) < 0)
        return -1;
    return 0;
}

#endif
