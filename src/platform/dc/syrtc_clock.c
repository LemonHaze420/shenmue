#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "syrtc_internal.h"

#define SYRTC_AICA_HI ((void *)0xa0710000)
#define SYRTC_AICA_LO ((void *)0xa0710004)
#define SYRTC_AICA_WRITE ((void *)0xa0710008)
#define SYRTC_MOON_EPOCH 0x5cb417d1
#define SYRTC_MOON_PERIOD 2551423
#define SYRTC_DAY_SECONDS 86400

long syG2Read(void *src, void *dst, unsigned long size, long count, long srcinc, long dstinc);
long syG2Write(void *src, void *dst, unsigned long size, long count, long srcinc, long dstinc);

// @verified - d
unsigned long syRtcGetAndCheckCount(unsigned long count) {
    unsigned long value[2];
    unsigned long result;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    unsigned long *latest = &result;
#endif
    long i;
    long error;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    *latest = count;
#else
    result = count;
#endif
    for (i = 0; i < 2; i++) {
        if (syRtcAicaGetCount(&value[i]) != 0) {
            value[i] = count;
        }
    }
    error = 0;
    for (i = 0; i < 1; i++) {
        if (value[i] != value[i + 1]) {
            error = 1;
            break;
        }
    }
    if (error == 0) {
        result = value[0];
    }
    return result;
}

// @verified - d
unsigned long syRtcGetCountForce(void) {
    unsigned long prev;
    unsigned long count;
    long done;
    long retry;
    long i;
    done = 0;
    retry = 0;
    do {
        if (syRtcAicaGetCount(&prev) == 0) {
            done = 1;
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    } while (done == 0 && retry < 50);
#else
    } while (done == 0 && retry++ < 50);
#endif
    if (done == 0) {
        return -1;
    }
    done = 0;
    retry = 0;
    do {
        for (i = 0; i < 3; i++) {
            if (syRtcAicaGetCount(&count) != 0) {
                break;
            }
            if (prev != count) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                prev = count;
#endif
                break;
            }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            prev = count;
#endif
        }
        if (i == 3) {
            done = 1;
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    } while (done == 0 && retry < 50);
#else
    } while (done == 0 && retry++ < 50);
#endif
    return count;
}

// @verified - d
long syRtcAicaGetCount(unsigned long *count) {
    unsigned long value[2];
    if (syG2Read(SYRTC_AICA_HI, value, 4, 2, 1, 1) != 0) {
        return -1;
    }
    *count = (value[0] << 16) | (value[1] & 0xffff);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    syRtcDbgWriteLog(value[0]);
    syRtcDbgWriteLog(value[1]);
#endif
    return 0;
}

long syRtcAicaSetWriteFlag(void) {
    short flag;
    flag = 1;
    syG2Write(&flag, SYRTC_AICA_WRITE, 4, 1, 0, 0);
    return 0;
}

long syRtcAicaSetDateLo(unsigned long count) {
    long units;
    units = 1;
    syG2Write(&count, SYRTC_AICA_LO, 4, units, 0, 0);
    return 0;
}

long syRtcAicaSetDateHi(unsigned long count) {
    long units;
    units = 1;
    syG2Write(&count, SYRTC_AICA_HI, 4, units, 0, 0);
    return 0;
}

unsigned char syRtcMakeDayOfWeek(unsigned short year, unsigned char month, unsigned char day) {
    if (month <= 2) {
        year--;
        month += 12;
    }
    return (year + year / 4 - 15 + (13 * month + 8) / 5 + day) % 7;
}

unsigned char syRtcMakeAgeOfMoon(SYRTCDATE *date) {
    unsigned long count;
    unsigned long phase;
    syRtcDateToCount(date, &count);
    if (count >= SYRTC_MOON_EPOCH) {
        phase = (count - SYRTC_MOON_EPOCH) % SYRTC_MOON_PERIOD;
    } else {
        phase = (SYRTC_MOON_EPOCH - count) % SYRTC_MOON_PERIOD;
        phase = SYRTC_MOON_PERIOD - phase;
    }
    return phase / SYRTC_DAY_SECONDS;
}

void syRtcDbgSetLogAddr(unsigned long *addr, unsigned long *max) {
    if (sygRtcStat & SYRTC_MODE_DEBUG) {
        sygRtcDbgLogAddr = addr;
        sygRtcDbgLogMax = max;
    }
}

void syRtcDbgWriteLog(unsigned long value) {
    if (sygRtcStat & SYRTC_MODE_DEBUG) {
        if (sygRtcDbgLogAddr < sygRtcDbgLogMax) {
            *sygRtcDbgLogAddr = value;
            sygRtcDbgLogAddr++;
        }
    }
}

#endif
