#ifndef SHENMUE_DC_SYRTC_INTERNAL_H
#define SHENMUE_DC_SYRTC_INTERNAL_H

#define SYRTC_BASE_YEAR 1950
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

extern volatile unsigned long sygRtcCount;
extern volatile long sygRtcChain;
extern volatile unsigned long sygRtcStat;
extern unsigned long *sygRtcDbgLogAddr;
extern unsigned long *sygRtcDbgLogMax;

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
void syRtcDbgWriteLog(unsigned long value);

#endif
