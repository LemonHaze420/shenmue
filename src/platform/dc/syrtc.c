#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define SYRTC_AICA_HI ((void *)0xa0710000)
#define SYRTC_AICA_LO ((void *)0xa0710004)
#define SYRTC_AICA_WRITE ((void *)0xa0710008)
#define SYRTC_CHAIN_VBLANK 0x900
#define SYRTC_CHAIN_PRIORITY 92
#define SYRTC_BASE_YEAR 1950
#define SYRTC_MOON_EPOCH 0x5cb417d1
#define SYRTC_MOON_PERIOD 2551423
#define SYRTC_DAY_SECONDS 86400
#define SYRTC_MODE_FORCE 1
#define SYRTC_MODE_SERVER 2
#define SYRTC_MODE_DEBUG 8

typedef struct {
    unsigned short year;
    unsigned char month;
    unsigned char day;
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    unsigned char dayofweek;
    unsigned char ageofmoon;
} SYRTCDATE;

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *const sygRtcBuild = "\nsyRtc Ver 1.02 Build:Oct 21 2000 19:30:49\n";
#else
const char *const sygRtcBuild = "\nsyRtc Ver 1.03 Build:Feb 20 2001 11:44:44\n";
#endif
volatile unsigned long sygRtcCount;
volatile long sygRtcChain;
volatile unsigned long sygRtcStat;
unsigned long *sygRtcDbgLogAddr;
unsigned long *sygRtcDbgLogMax;

long syChainAddHandler(short code, void (*func)(void), unsigned long pri, void *arg);
long syChainDeleteHandler(long chain);
long syG2Read(void *src, void *dst, unsigned long size, long count, long srcinc, long dstinc);
long syG2Write(void *src, void *dst, unsigned long size, long count, long srcinc, long dstinc);

void syRtcExecServer(void);
long syRtcDateToCount(SYRTCDATE *date, unsigned long *count);
long syRtcCountToDate(unsigned long count, SYRTCDATE *date);
unsigned long syRtcGetAndCheckCount(unsigned long count);
unsigned long syRtcGetCountForce(void);
long syRtcAicaGetCount(unsigned long *count);
long syRtcAicaSetWriteFlag(void);
long syRtcAicaSetDateLo(unsigned long count);
long syRtcAicaSetDateHi(unsigned long count);
unsigned char syRtcMakeDayOfWeek(unsigned short year, unsigned char month, unsigned char day);
unsigned char syRtcMakeAgeOfMoon(SYRTCDATE *date);

long syRtcInit(void) {
    sygRtcCount = syRtcGetCountForce();
    sygRtcStat = 0;
    syRtcExecServer();
    sygRtcChain = syChainAddHandler(SYRTC_CHAIN_VBLANK, syRtcExecServer, SYRTC_CHAIN_PRIORITY, 0);
    return 0;
}

void syRtcFinish(void) {
    sygRtcCount = 0;
    syChainDeleteHandler(sygRtcChain);
}

void syRtcExecServer(void) {
    if (!(sygRtcStat & SYRTC_MODE_FORCE)) {
        sygRtcCount = syRtcGetAndCheckCount(sygRtcCount);
    }
    if (sygRtcStat & SYRTC_MODE_SERVER) {
        sygRtcCount = syRtcGetCountForce();
    }
}

unsigned long syRtcGetDate(SYRTCDATE *date) {
    unsigned long count;
    if (sygRtcStat & SYRTC_MODE_FORCE) {
        count = syRtcGetCountForce();
        syRtcCountToDate(count, date);
        sygRtcCount = count;
    } else {
        syRtcCountToDate(sygRtcCount, date);
    }
    date->dayofweek = syRtcMakeDayOfWeek(date->year, date->month, date->day);
    date->ageofmoon = syRtcMakeAgeOfMoon(date);
    return sygRtcStat;
}

long syRtcSetDate(SYRTCDATE *date) {
    unsigned long count;
    unsigned long now;
    long result;
    syRtcDateToCount(date, &count);
    result = syRtcAicaSetWriteFlag();
    if (result == 0) {
        result = syRtcAicaSetDateLo(count & 0xffff);
    }
    if (result == 0) {
        result = syRtcAicaSetDateHi(count >> 16);
    }
    if (result != 0) {
        return result;
    }
    now = syRtcGetCountForce();
    if (now == count || now == count + 1) {
        sygRtcCount = now;
        return 0;
    }
    return -1;
}

void syRtcSetServerMode(unsigned long mode) {
    sygRtcStat = mode;
}

unsigned long syRtcGetStat(void) {
    return sygRtcStat;
}

long syRtcCompareDate(SYRTCDATE *date1, SYRTCDATE *date2) {
    unsigned long count1;
    unsigned long count2;
    syRtcDateToCount(date1, &count1);
    syRtcDateToCount(date2, &count2);
    if (count1 == count2) {
        return 0;
    }
    return count1 > count2 ? 1 : -1;
}

long syRtcDateToCount(SYRTCDATE *date, unsigned long *count) {
    unsigned long days[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    unsigned long year;
    unsigned long total;
    year = date->year - SYRTC_BASE_YEAR;
    total = year * 365 + (year + 2) / 4;
    if (((year + 2) & 3) == 0 && date->month <= 2) {
        total--;
    }
    total += days[date->month - 1];
    total += date->day - 1;
    *count = ((total * 24 + date->hour) * 60 + date->minute) * 60 + date->second;
}

long syRtcCountToDate(unsigned long count, SYRTCDATE *date) {
    unsigned long days[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    unsigned long minute;
    unsigned long day;
    unsigned long hour;
    unsigned long year;
    unsigned long leap;
    unsigned long month;
    {
        unsigned char *ps = &date->second;
        unsigned char *pm;
        unsigned char *ph;
        minute = count / 60;
        *ps = count - minute * 60;
        pm = &date->minute;
        ph = &date->hour;
        hour = minute / 60;
        *pm = minute - hour * 60;
        day = hour / 24;
        *ph = hour - day * 24;
    }
    year = day / 365;
    day -= year * 365;
    leap = (year + 1) / 4;
    if (leap <= day) {
        day -= leap;
        date->year = year + SYRTC_BASE_YEAR;
    } else {
        day += 365;
        day -= (year + 1) / 4;
        date->year = year + SYRTC_BASE_YEAR - 1;
        if ((date->year & 3) == 0) {
            day++;
        }
    }
    month = 1;
    if ((date->year & 3) == 0) {
        if (day >= 31) {
            for (month = 2; month < 12; month++) {
                if (day < days[month] + 1) {
                    break;
                }
            }
        }
    } else {
        for (month = 1; month < 12; month++) {
            if (day < days[month]) {
                break;
            }
        }
    }
    date->month = month;
    {
        unsigned char *pd = &date->day;
        day -= days[month - 1];
        *pd = day + 1;
        if ((date->year & 3) == 0 && date->month > 2) {
            *pd = day;
        }
    }
    date->dayofweek = syRtcMakeDayOfWeek(date->year, date->month, date->day);
    date->ageofmoon = syRtcMakeAgeOfMoon(date);
}

unsigned long syRtcGetAndCheckCount(unsigned long count) {
    unsigned long value[2];
    unsigned long result;
    long i;
    long error;
    result = count;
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
    } while (done == 0 && retry++ < 50);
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
                prev = count;
                break;
            }
        }
        if (i == 3) {
            done = 1;
        }
    } while (done == 0 && retry++ < 50);
    return count;
}

long syRtcAicaGetCount(unsigned long *count) {
    unsigned long value[2];
    if (syG2Read(SYRTC_AICA_HI, value, 4, 2, 1, 1) != 0) {
        return -1;
    }
    *count = (value[0] << 16) | (value[1] & 0xffff);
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
