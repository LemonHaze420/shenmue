#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "peripheral.h"

typedef struct {
    Uint32 header;
    Uint8 code;
    Uint8 reserved[3];
    const Uint8 *data;
} KdResponse;

typedef struct {
    Uint16 year;
    Uint8 month;
    Uint8 day;
    Uint8 hour;
    Uint8 minute;
    Uint8 second;
    Uint8 weekday;
} PdTime;

typedef void (*PdTimerCallback)(Sint32 result, Uint32 param);
typedef void (*KdCallback)(Uint32 port, Sint32 request, const KdResponse *response, const Uint32 *status);

typedef struct {
    PdTime *time;
    Uint32 param;
    PdTimerCallback callback;
} PdTimer;

enum {
    TIMER_BUSY = -1,
    TIMER_NOT_READY = -2
};

PdTimer pdgTmr[8];
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char pdgTmrBuild[] = "\npdTmr Ver 1.06 Build:Oct 21 2000 19:30:33\n";
#else
const char pdgTmrBuild[] = "\npdTmr Ver 1.06 Build:Feb 20 2001 11:44:33\n";
#endif
const Uint8 pdgTmrNo[24] = {
    0xff, 0, 1, 0xff, 0xff, 0xff,
    0xff, 2, 3, 0xff, 0xff, 0xff,
    0xff, 4, 5, 0xff, 0xff, 0xff,
    0xff, 6, 7, 0xff, 0xff, 0xff
};
const Uint8 pdgWeekTblSet[7] = {6, 0, 1, 2, 3, 4, 5};
const Uint8 pdgWeekTblGet[7] = {1, 2, 3, 4, 5, 6, 0};

extern Sint32 pdTmrIsReady(Uint32 port);
extern void pdTmrSetTimeCallback(Uint32 port, Sint32 request, const KdResponse *response, const Uint32 *status);
extern Sint32 kdSetBlockWriteEx(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block, const void *data, Uint32 words, KdCallback callback);
extern Sint32 kdSetBlockReadEx(Uint32 port, Uint32 function, Uint32 unit, Uint32 phase, Uint32 block, KdCallback callback);

// @verified - d
Sint32 pdTmrSetTime(Uint32 port, PdTime *time, PdTimerCallback callback, Uint32 param) {
    PdTimer *timer = &pdgTmr[pdgTmrNo[port]];
    Uint32 packet[2];
    Uint8 *p;
    Sint32 result;
    timer->time = time;
    timer->param = param;
    timer->callback = callback;
    if (!pdTmrIsReady(port)) {
        result = TIMER_NOT_READY;
    } else {
        p = (Uint8 *)packet;
        *p++ = time->year & 0xff;
        *p++ = time->year >> 8;
        *p++ = time->month;
        *p++ = time->day;
        *p++ = time->hour;
        *p++ = time->minute;
        *p++ = time->second;
        *p++ = pdgWeekTblSet[time->weekday & 7];
        result = kdSetBlockWriteEx(port, 8, 0, 0, 0, packet, 2, pdTmrSetTimeCallback);
        result = result < 0 ? TIMER_BUSY : 0;
    }
    if (result < 0 && callback)
        callback(result, param);
    return 0;
}

// @verified - d
void pdTmrGetTimeCallback(Uint32 port, Sint32 request, const KdResponse *response, const Uint32 *status) {
    PdTimer *timer = &pdgTmr[pdgTmrNo[port]];
    const Uint8 *data;
    Sint32 result;
    if (!(*status & 4) || response->code != 8) {
        result = TIMER_NOT_READY;
    } else {
        data = response->data;
        data += 8;
        timer->time->year = data[1] * 256 + data[0];
        timer->time->month = data[2];
        timer->time->day = data[3];
        timer->time->hour = data[4];
        timer->time->minute = data[5];
        timer->time->second = data[6];
        if (timer->time->month == 2 && timer->time->day > 29)
            timer->time->day = 29;
        timer->time->weekday = pdgWeekTblGet[data[7] & 7];
        result = 0;
    }
    if (timer->callback)
        timer->callback(result, timer->param);
}

// @verified - d
Sint32 pdTmrGetTime(Uint32 port, PdTime *time, PdTimerCallback callback, Uint32 param) {
    PdTimer *timer = &pdgTmr[pdgTmrNo[port]];
    Sint32 result;
    timer->time = time;
    timer->param = param;
    timer->callback = callback;
    if (!pdTmrIsReady(port)) {
        result = TIMER_NOT_READY;
    } else {
        result = kdSetBlockReadEx(port, 8, 0, 0, 0, pdTmrGetTimeCallback);
        result = result < 0 ? TIMER_BUSY : 0;
    }
    if (result < 0 && callback)
        callback(result, param);
    return 0;
}

#endif
