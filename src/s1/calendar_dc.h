#if !defined(__cplusplus) && !defined(SHENMUE_S1_CALENDAR_DC_HPP)
#define SHENMUE_S1_CALENDAR_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/date_time_dc.h"
#include "s1/task/char_dc.h"

#define COMPONENT_CALE ((shen_name)(SHEN_NAME4('C', 'A', 'L', 'E')))
extern const int32_t kCalendarDigitNodes[20];
#if SHENMUE_IS_S1
extern const int32_t kCalendarMonthNodes[5];
#endif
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

struct CalendarWork {
    Vector3 dayPosition;
#if SHENMUE_IS_DEMO
    Vector3 phasePosition;
#endif
    GameDateTime date;
    SHEN_BYTE retained[6];
};

extern int8_t g_calendarAdditionalHolidayCount;
void CALE_Allocate(Character *character);
void CALE_Callback(Character *character, void *payload);
uint8_t CALE_HasDateChanged(const GameDateTime *first, const GameDateTime *second);
int32_t CALE_IsHoliday(const CalendarWork *work);
int32_t CALE_GetPhase(const GameDateTime *date);
void CALE_GetPreviousDate(const GameDateTime *source, GameDateTime *destination);

#endif

#endif
