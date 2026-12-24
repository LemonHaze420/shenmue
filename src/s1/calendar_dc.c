#include "shenmue_dc.h"
#include "s1/calendar_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/game_display_dc.h"
#include "s1/task/time_dc.h"

int8_t g_calendarAdditionalHolidayCount = 0;

void CALE_GetPreviousDate(const GameDateTime *source, GameDateTime *destination) {
    destination->day = source->day;
    destination->month = source->month;
    destination->year = source->year;
    if (((int8_t)(--destination->day)) < 1) {
        if (((int8_t)(--destination->month)) < 1) {
            destination->month = 12;
            if (((int8_t)(--destination->year)) < 0)
                destination->year = 99;
        }
        destination->day = !(destination->year & 3U) && destination->month == 2 ? 29 :
#if SHENMUE_IS_S1
                                                                                  ((int8_t)(kDaysInMonth[((int8_t)(destination->month))]));
#else
                                                                                  kClockDaysInMonth[((int8_t)(destination->month))];
#endif
    }
}

#if SHENMUE_IS_S1
static void ApplyCalendarDate(Character *character, CalendarWork *work);
#endif

void CALE_Allocate(Character *character) {
#if !SHENMUE_IS_S1
    int32_t digits;
#endif
    CalendarWork *const work = ((CalendarWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_CALE), sizeof(CalendarWork), CALE_Callback)));
    GAME_Allocate(character);
#if SHENMUE_IS_S1
    CALE_Callback(character, work);
#else
    GAME_Disable(character);
    shenGetCurrentDateTime(&work->date);
    g_calendarAdditionalHolidayCount = 0;
    if (((int8_t)(work->date.year)) >= 85)
        g_calendarAdditionalHolidayCount = 1;
    if (((int8_t)(work->date.year)) >= 89)
        g_calendarAdditionalHolidayCount = 2;
    if (((int8_t)(work->date.year)) >= 96)
        g_calendarAdditionalHolidayCount = 3;
    digits = ((uint8_t)(CALE_IsHoliday(work))) * 10;
    work->dayPosition.y = 0.0059999996f;
    work->dayPosition.z = 0.018f;
    if (((int8_t)(work->date.day)) > 9) {
        work->dayPosition.x = -0.02f;
        GAME_StageCharacterNode(character, kCalendarDigitNodes[((int8_t)(work->date.day)) / 10 + digits], &work->dayPosition, 1.0f, nullptr);
        work->dayPosition.x = 0.02f;
        GAME_StageCharacterNode(character, kCalendarDigitNodes[((int8_t)(work->date.day)) % 10 + digits], &work->dayPosition, 1.0f, nullptr);
    } else {
        work->dayPosition.x = 0.0f;
        GAME_StageCharacterNode(character, kCalendarDigitNodes[((int8_t)(work->date.day)) + digits], &work->dayPosition, 1.0f, nullptr);
    }
    work->phasePosition.x = 0.0f;
    work->phasePosition.y = -0.049999998f;
    work->phasePosition.z = 0.018f;
    GAME_StageCharacterNode(character, kCalendarPhaseNodes[CALE_GetPhase(&work->date)], &work->phasePosition, 1.0f, nullptr);
#endif
}

void CALE_Callback(Character *character, void *payload) {
    GameDateTime current;
#if !SHENMUE_IS_S1
    int32_t digits;
#endif
#if !SHENMUE_IS_S1
    CalendarWork *const work = ((CalendarWork *)(payload));
#endif

    shenGetCurrentDateTime(&current);
#if SHENMUE_IS_S1
    if (!CALE_HasDateChanged(&((CalendarWork *)(payload))->date, &current))
        return;
    ApplyCalendarDate(character, ((CalendarWork *)(payload)));
#else
    if (!CALE_HasDateChanged(&work->date, &current))
        return;
    GAME_Disable(character);
    shenGetCurrentDateTime(&work->date);
    g_calendarAdditionalHolidayCount = 0;
    if (((int8_t)(work->date.year)) >= 85)
        g_calendarAdditionalHolidayCount = 1;
    if (((int8_t)(work->date.year)) >= 89)
        g_calendarAdditionalHolidayCount = 2;
    if (((int8_t)(work->date.year)) >= 96)
        g_calendarAdditionalHolidayCount = 3;
    digits = CALE_IsHoliday(work) * 10;
    if (((int8_t)(work->date.day)) > 9) {
        work->dayPosition.x = -0.02f;
        GAME_StageCharacterNode(character, kCalendarDigitNodes[((int8_t)(work->date.day)) / 10 + digits], &work->dayPosition, 1.0f, nullptr);
        work->dayPosition.x = 0.02f;
        GAME_StageCharacterNode(character, kCalendarDigitNodes[((int8_t)(work->date.day)) % 10 + digits], &work->dayPosition, 1.0f, nullptr);
    } else {
        work->dayPosition.x = 0.0f;
        GAME_StageCharacterNode(character, kCalendarDigitNodes[((int8_t)(work->date.day)) + digits], &work->dayPosition, 1.0f, nullptr);
    }
    GAME_StageCharacterNode(character, kCalendarPhaseNodes[CALE_GetPhase(&work->date)], &work->phasePosition, 1.0f, nullptr);
#endif
}

#if SHENMUE_IS_S1

static void ApplyCalendarDate(Character *character, CalendarWork *work) {
    int32_t digits;
    GAME_Disable(character);
    shenGetCurrentDateTime(&work->date);
    g_calendarAdditionalHolidayCount = 0;
    if (((int8_t)(work->date.year)) >= 85)
        g_calendarAdditionalHolidayCount = 1;
    if (((int8_t)(work->date.year)) >= 89)
        g_calendarAdditionalHolidayCount = 2;
    if (((int8_t)(work->date.year)) >= 96)
        g_calendarAdditionalHolidayCount = 3;
    digits = ((uint8_t)(CALE_IsHoliday(work))) * 10;
    work->dayPosition.y = 0.0143f;
    work->dayPosition.z = 0.0176f;
    if (((int8_t)(work->date.day)) > 9) {
        work->dayPosition.x = -0.018199999f;
        GAME_StageCharacterNode(character, kCalendarDigitNodes[((int8_t)(work->date.day)) / 10 + digits], &work->dayPosition, 1.0f, nullptr);
        work->dayPosition.x = 0.0138f;
        GAME_StageCharacterNode(character, kCalendarDigitNodes[((int8_t)(work->date.day)) % 10 + digits], &work->dayPosition, 1.0f, nullptr);
    } else {
        work->dayPosition.x = 0.0f;
        GAME_StageCharacterNode(character, kCalendarDigitNodes[((int8_t)(work->date.day)) + digits], &work->dayPosition, 1.0f, nullptr);
    }
    work->dayPosition.x = 0.044299997f;
    if (((int8_t)(work->date.month)) == 12) {
        work->dayPosition.y = -0.0012999999f;
        GAME_StageCharacterNode(character, kCalendarMonthNodes[0], &work->dayPosition, 1.0f, nullptr);
    } else if (((int8_t)(work->date.month)) >= 1 && ((int8_t)(work->date.month)) <= 4) {
        work->dayPosition.y = 0.0029999998f;
        GAME_StageCharacterNode(character, kCalendarMonthNodes[((int8_t)(work->date.month))], &work->dayPosition, 1.0f, nullptr);
    }
    work->dayPosition.x = 0.044099998f;
    work->dayPosition.y = 0.0468f;
    GAME_StageCharacterNode(character, ((int8_t)(work->date.year)) == 86 ? 266 : 267, &work->dayPosition, 1.0f, nullptr);
    work->dayPosition.x = -0.045199998f;
    work->dayPosition.y = 0.0385f;
    GAME_StageCharacterNode(character, kCalendarPhaseNodes[CALE_GetPhase(&work->date)], &work->dayPosition, 1.0f, nullptr);
}

#endif

uint8_t CALE_HasDateChanged(const GameDateTime *first, const GameDateTime *second) {
    if (((int8_t)(first->dayOfWeek)) != ((int8_t)(second->dayOfWeek)) || ((int8_t)(first->day)) != ((int8_t)(second->day)) ||
        ((int8_t)(first->month)) != ((int8_t)(second->month)))
        return 1;
    return 0;
}

int32_t CALE_IsHoliday(const CalendarWork *work) {
    int16_t index;
    int32_t count;
    int16_t day;
    GameDateTime previous;
    int32_t previousYears;
    if (!work->date.dayOfWeek)
        return 1;
    for (index = 0; index < 10; ++index) {
        if (((int8_t)(work->date.month)) == kCalendarHolidayMonths[index] && ((int8_t)(work->date.day)) == kCalendarHolidayDays[index])
            return 1;
    }
    count = g_calendarAdditionalHolidayCount;
    for (index = 0; index < count; ++index) {
        if (((int8_t)(work->date.month)) == kCalendarAdditionalHolidayMonths[index] && ((int8_t)(work->date.day)) == kCalendarAdditionalHolidayDays[index])
            return 1;
    }
    day = ((int16_t)(((int32_t)(((float)(((int8_t)(work->date.year)) - 80)) * 0.242194f - ((float)((((int8_t)(work->date.year)) - 80) / 4)) + 20.8431f))));
    if (work->date.month == 3 && ((int8_t)(work->date.day)) == day)
        return 1;
    day = ((int16_t)(((int32_t)(((float)(((int8_t)(work->date.year)) - 80)) * 0.242194f - ((float)((((int8_t)(work->date.year)) - 80) / 4)) + 23.248798f))));
    if (work->date.month == 9 && ((int8_t)(work->date.day)) == day)
        return 1;

    CALE_GetPreviousDate(&work->date, &previous);
    RecalculateDayInTheWeek(&previous);
    if (previous.dayOfWeek)
        return 0;
    for (index = 0; index < 10; ++index) {
        if (((int8_t)(previous.month)) == kCalendarHolidayMonths[index] && ((int8_t)(previous.day)) == kCalendarHolidayDays[index])
            return 1;
    }
    count = g_calendarAdditionalHolidayCount;
    for (index = 0; index < count; ++index) {
        if (((int8_t)(previous.month)) == kCalendarAdditionalHolidayMonths[index] && ((int8_t)(previous.day)) == kCalendarAdditionalHolidayDays[index])
            return 1;
    }
    previousYears = ((int8_t)(previous.year)) - 80;
    day = ((int16_t)(((int32_t)(((float)(previousYears)) * 0.242194f - ((float)(previousYears / 4)) + 20.8431f))));
    if (previous.month == 3 && ((int8_t)(previous.day)) == day)
        return 1;
#if MATCHING
    day = ((int16_t)(((int32_t)(((float)(*(&previousYears))) * 0.242194f - ((float)(*(&previousYears) / 4)) + 23.248798f))));
#else
    day = ((int16_t)(((int32_t)(((float)(previousYears)) * 0.242194f - ((float)(previousYears / 4)) + 23.248798f))));
#endif
    return previous.month == 9 && ((int8_t)(previous.day)) == day;
}

int32_t CALE_GetPhase(const GameDateTime *date) {
    const CalendarPhaseMonth *entry;
    int32_t previousMonth;
    int32_t dayAtMonthStart;
    int32_t nextMonth;
    int32_t boundaryDay;
    int32_t month;
    int32_t day;
    if (((int8_t)(date->year)) + 1900 >= 1986) {
    entry = &((const CalendarPhaseMonth *)((const int8_t *)kCalendarPhaseMonths + ((int16_t)((((int8_t)(date->year)) - 86) * 48))))[((int8_t)(date->month)) - 1];
    previousMonth = entry->previousMonth;
    dayAtMonthStart = entry->dayAtMonthStart;
    nextMonth = entry->nextMonth;
    boundaryDay = entry->boundaryDay;
    if (((int8_t)(date->day)) < boundaryDay) {
        month = previousMonth;
        if (dayAtMonthStart || date->day != 1) {
            day = ((int8_t)(date->day)) + dayAtMonthStart - 1;
        } else {
            --month;
            day = 30;
        }
    } else {
        month = nextMonth;
        day = ((int8_t)(date->day)) - boundaryDay + 1;
    }
    if (month > 12)
        month -= 12;
    return (month + day) % 6;
    }
    return 0;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kCalendarDigitNodes[20] = {256, 257, 258, 259, 260, 261, 262, 263, 264, 265, 292, 293, 294, 295, 296, 297, 298, 299, 300, 301};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kCalendarMonthNodes[5] = {364, 365, 366, 367, 368};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kCalendarPhaseNodes[6] = {329, 332, 333, 330, 328, 331};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int8_t kCalendarHolidayMonths[10] = {1, 1, 2, 4, 5, 5, 9, 10, 11, 11};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int8_t kCalendarHolidayDays[10] = {1, 15, 11, 29, 3, 5, 15, 10, 3, 23};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int8_t kCalendarAdditionalHolidayMonths[3] = {5, 12, 7};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int8_t kCalendarAdditionalHolidayDays[3] = {4, 23, 20};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint8_t kClockDaysInMonth[13] = {31, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
#endif

const uint8_t kDaysInMonth[13] = {31, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
