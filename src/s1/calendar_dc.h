#if !defined(__cplusplus) && !defined(SHENMUE_S1_CALENDAR_DC_HPP)
#define SHENMUE_S1_CALENDAR_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/date_time_dc.h"
#include "s1/task/char_dc.h"

#define COMPONENT_CALE ((shen_name)(SHEN_NAME4('C', 'A', 'L', 'E')))
extern const int32_t kCalendarDigitNodes[20];
extern const int32_t kCalendarMonthNodes[5];
extern const int32_t kCalendarPhaseNodes[6];
extern const int8_t kCalendarHolidayMonths[10];
extern const int8_t kCalendarHolidayDays[10];
extern const int8_t kCalendarAdditionalHolidayMonths[3];
extern const int8_t kCalendarAdditionalHolidayDays[3];

struct CalendarPhaseMonth {
    int8_t previousMonth;
    int8_t dayAtMonthStart;
    int8_t nextMonth;
    int8_t boundaryDay;
};
SHEN_INLINE constexpr SHEN_ARRAY(CalendarPhaseMonth, 372, kCalendarPhaseMonths) = {SHEN_ARRAY_BEGIN{11, 21, 12, 10}, {12, 23, 1, 9}, {1, 21, 2, 10},
    {2, 23, 3, 9}, {3, 23, 4, 9}, {4, 24, 5, 7}, {5, 25, 6, 7}, {6, 26, 7, 6}, {7, 27, 8, 4}, {8, 28, 9, 4}, {9, 29, 10, 2}, {10, 30, 11, 2}, {12, 2, 1, 29},
    {1, 4, 2, 28}, {2, 2, 3, 29}, {3, 4, 4, 28}, {4, 4, 5, 28}, {5, 5, 6, 26}, {6, 6, 18, 26}, {18, 7, 7, 24}, {7, 7, 8, 23}, {8, 9, 9, 23}, {9, 10, 10, 21},
    {10, 11, 11, 21}, {11, 12, 12, 19}, {12, 14, 1, 18}, {1, 13, 2, 18}, {2, 15, 3, 16}, {3, 16, 4, 16}, {4, 17, 5, 14}, {5, 18, 6, 14}, {6, 19, 7, 12},
    {7, 21, 8, 11}, {8, 21, 9, 11}, {9, 22, 10, 9}, {10, 23, 11, 9}, {11, 24, 12, 8}, {12, 1, 1, 6}, {1, 24, 2, 8}, {2, 25, 3, 6}, {3, 26, 4, 5}, {4, 28, 5, 4},
    {5, 28, 6, 3}, {6, 30, 7, 2}, {8, 2, 9, 30}, {9, 2, 10, 30}, {10, 3, 11, 28}, {11, 4, 12, 28}, {12, 5, 1, 27}, {1, 6, 2, 25}, {2, 5, 3, 27}, {3, 6, 4, 25},
    {4, 7, 5, 24}, {5, 9, 17, 23}, {17, 9, 6, 22}, {6, 11, 7, 20}, {7, 13, 8, 19}, {8, 13, 9, 19}, {9, 14, 10, 17}, {10, 15, 11, 17}, {11, 16, 12, 16},
    {12, 17, 1, 15}, {1, 15, 2, 16}, {2, 17, 3, 15}, {3, 17, 4, 14}, {4, 19, 5, 12}, {5, 20, 6, 12}, {6, 21, 7, 10}, {7, 23, 8, 8}, {8, 24, 9, 8},
    {9, 25, 10, 6}, {10, 26, 11, 6}, {11, 27, 12, 5}, {12, 28, 1, 4}, {1, 27, 2, 4}, {2, 29, 3, 3}, {3, 29, 4, 3}, {5, 1, 6, 30}, {6, 2, 7, 30}, {7, 3, 8, 28},
    {8, 5, 9, 26}, {9, 6, 10, 26}, {10, 7, 11, 24}, {11, 8, 12, 24}, {12, 9, 1, 23}, {1, 10, 2, 21}, {2, 9, 3, 23}, {3, 10, 15, 22}, {15, 10, 4, 21},
    {4, 12, 5, 20}, {5, 12, 6, 19}, {6, 14, 7, 18}, {7, 15, 8, 16}, {8, 16, 9, 15}, {9, 18, 10, 14}, {10, 18, 11, 13}, {11, 20, 12, 12}, {12, 21, 1, 10},
    {1, 20, 2, 12}, {2, 21, 3, 11}, {3, 21, 4, 11}, {4, 22, 5, 9}, {5, 23, 6, 9}, {6, 24, 7, 7}, {7, 26, 8, 6}, {8, 26, 9, 5}, {9, 28, 10, 3}, {10, 29, 11, 3},
    {12, 1, 1, 31}, {1, 2, 20, 25}, {2, 1, 3, 31}, {3, 2, 4, 30}, {4, 2, 5, 29}, {5, 4, 6, 28}, {6, 4, 7, 28}, {7, 5, 8, 26}, {8, 7, 20, 25}, {20, 7, 9, 24},
    {9, 9, 10, 23}, {10, 9, 11, 22}, {11, 11, 12, 20}, {12, 13, 1, 19}, {1, 12, 2, 19}, {2, 14, 3, 18}, {3, 14, 4, 17}, {4, 16, 5, 16}, {5, 16, 6, 16},
    {6, 17, 7, 14}, {7, 19, 8, 13}, {8, 19, 9, 12}, {9, 21, 10, 11}, {10, 21, 11, 11}, {11, 22, 12, 9}, {12, 24, 1, 8}, {1, 22, 2, 9}, {2, 24, 3, 7},
    {3, 25, 4, 7}, {4, 26, 5, 5}, {5, 27, 6, 5}, {6, 28, 7, 3}, {7, 30, 8, 2}, {9, 0, 10, 31}, {10, 2, 11, 30}, {11, 2, 12, 30}, {12, 3, 1, 28}, {1, 5, 2, 27},
    {2, 3, 3, 28}, {3, 5, 4, 26}, {4, 6, 5, 26}, {5, 7, 17, 24}, {17, 8, 6, 23}, {6, 10, 7, 22}, {7, 11, 8, 21}, {8, 11, 9, 20}, {9, 13, 10, 19},
    {10, 13, 11, 19}, {11, 14, 12, 18}, {12, 15, 1, 16}, {1, 14, 2, 18}, {2, 15, 3, 16}, {3, 16, 4, 15}, {4, 18, 5, 14}, {5, 18, 6, 13}, {6, 20, 7, 11},
    {7, 22, 8, 10}, {8, 22, 9, 9}, {9, 24, 10, 8}, {10, 24, 11, 8} SHEN_ARRAY_END};
struct CalendarWork {
    Vector3 dayPosition;
#if SHENMUE_IS_DEMO
    Vector3 phasePosition;
#endif
    GameDateTime date;
    SHEN_BYTE retained[6];
};
#if SHENMUE_IS_DEMO


#else


#endif

extern int8_t g_calendarAdditionalHolidayCount;
void CALE_Allocate(Character *character);
void CALE_Callback(Character *character, void *payload);
uint8_t CALE_HasDateChanged(const GameDateTime *first, const GameDateTime *second);
int32_t CALE_IsHoliday(const CalendarWork *work);
int32_t CALE_GetPhase(const GameDateTime *date);
void CALE_GetPreviousDate(const GameDateTime *source, GameDateTime *destination);

#endif

#endif
