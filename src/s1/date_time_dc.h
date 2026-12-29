#if !defined(__cplusplus) && !defined(SHENMUE_S1_DATE_TIME_HPP)
#define SHENMUE_S1_DATE_TIME_HPP

#include "shenmue_dc.h"
#include <stdbool.h>
#include <stdint.h>

#pragma pack(push, 1)
struct GameDateTime {
    int8_t year;
    int8_t month;
    int8_t day;
    int8_t dayOfWeek;
    int8_t hours;
    int8_t minutes;
    int8_t seconds;
    uint8_t reserved;
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    uint16_t ticks;
#endif
};
#pragma pack(pop)

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

extern GameDateTime g_clockDates[4];
#define g_currentDateTime (g_clockDates[0])
#define g_temporaryDateTime (g_clockDates[1])
#define g_maximumDateTime (g_clockDates[2])
#define g_dateTimeIncrements (g_clockDates[3])
#else
extern GameDateTime g_currentDateTime;
#endif

#endif
