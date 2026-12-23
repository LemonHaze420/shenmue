#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "syrtc_internal.h"

#define SYRTC_CHAIN_VBLANK 0x900
#define SYRTC_CHAIN_PRIORITY 92
#define SYRTC_MODE_FORCE 1
#define SYRTC_MODE_SERVER 2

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

#if !SHENMUE_S2_GCC295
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
#endif

#endif
