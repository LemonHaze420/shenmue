#include "shenmue_dc.h"
#include "s1/calendar_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/game_display_dc.h"
#include "s1/task/time_dc.h"

static const CalendarPhaseMonth kCalendarPhaseMonths[372] = {{11, 21, 12, 10}, {12, 23, 1, 9}, {1, 21, 2, 10},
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
    {7, 22, 8, 10}, {8, 22, 9, 9}, {9, 24, 10, 8}, {10, 24, 11, 8}};

int8_t g_calendarAdditionalHolidayCount = 0;

#if SHENMUE_IS_S1
static void ApplyCalendarDate(Character *character, CalendarWork *work);
#endif

uint8_t CALE_HasDateChanged(const GameDateTime *first, const GameDateTime *second) {
    if (((int8_t)(first->dayOfWeek)) != ((int8_t)(second->dayOfWeek)) || ((int8_t)(first->day)) != ((int8_t)(second->day)) ||
        ((int8_t)(first->month)) != ((int8_t)(second->month)))
        return 1;
    return 0;
}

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
    digits = ((uint8_t)(CALE_IsHoliday(work))) * 10;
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
    work->dayPosition.x = 0.0442999974f;
    if (((int8_t)(work->date.month)) == 12) {
        work->dayPosition.y = -0.0012999999f;
        GAME_StageCharacterNode(character, kCalendarMonthNodes[0], &work->dayPosition, 1.0f, nullptr);
    } else if (((int8_t)(work->date.month)) >= 1 && ((int8_t)(work->date.month)) <= 4) {
        work->dayPosition.y = 0.0029999998f;
        GAME_StageCharacterNode(character, kCalendarMonthNodes[((int8_t)(work->date.month))], &work->dayPosition, 1.0f, nullptr);
    }
    work->dayPosition.x = 0.044099998f;
    work->dayPosition.y = 0.0468f;
    {
        const int32_t yearNode = work->date.year == 86 ? 266 : 267;
        GAME_StageCharacterNode(character, yearNode, &work->dayPosition, 1.0f, nullptr);
    }
    work->dayPosition.x = -0.045199998f;
    work->dayPosition.y = 0.0385f;
    GAME_StageCharacterNode(character, kCalendarPhaseNodes[CALE_GetPhase(&work->date)], &work->dayPosition, 1.0f, nullptr);
}

#endif

int32_t CALE_IsHoliday(const CalendarWork *work) {
    int16_t index;
    int32_t count;
    int16_t day;
    GameDateTime previous;
    if (!work->date.dayOfWeek)
        return 1;
    for (index = 0; index < 10; ++index) {
        if (work->date.month == kCalendarHolidayMonths[index] && work->date.day == kCalendarHolidayDays[index])
            return 1;
    }
    for (index = 0, count = g_calendarAdditionalHolidayCount; index < count; ++index) {
        if (work->date.month == kCalendarAdditionalHolidayMonths[index] && work->date.day == kCalendarAdditionalHolidayDays[index])
            return 1;
    }
    day = (int16_t)((float)(work->date.year - 80) * 0.242194f - (float)((work->date.year - 80) / 4) + 20.8431f);
    if (work->date.month == 3 && work->date.day == day)
        return 1;
    day = (int16_t)((float)(work->date.year - 80) * 0.242194f - (float)((work->date.year - 80) / 4) + 23.248798f);
    if (work->date.month == 9 && work->date.day == day)
        return 1;

    CALE_GetPreviousDate(&work->date, &previous);
    RecalculateDayInTheWeek(&previous);
    if (!previous.dayOfWeek) {
        for (index = 0; index < 10; ++index) {
            if (previous.month == kCalendarHolidayMonths[index] && previous.day == kCalendarHolidayDays[index])
                return 1;
        }
        for (index = 0, count = g_calendarAdditionalHolidayCount; index < count; ++index) {
            if (previous.month == kCalendarAdditionalHolidayMonths[index] && previous.day == kCalendarAdditionalHolidayDays[index])
                return 1;
        }
        day = (int16_t)((float)(previous.year - 80) * 0.242194f - (float)((previous.year - 80) / 4) + 20.8431f);
        if (previous.month == 3 && previous.day == day)
            return 1;
        day = (int16_t)((float)(previous.year - 80) * 0.242194f - (float)((previous.year - 80) / 4) + 23.248798f);
        if (previous.month == 9 && previous.day == day)
            return 1;
    }
    return 0;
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
        int16_t yearOffset = (date->year - 86) * (12 * sizeof(CalendarPhaseMonth));
        entry = &((const CalendarPhaseMonth *)((const int8_t *)kCalendarPhaseMonths + yearOffset))[date->month - 1];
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
        return (day + month) % 6;
    }
    return 0;
}

const int32_t kCalendarDigitNodes[20] = {256, 257, 258, 259, 260, 261, 262, 263, 264, 265, 292, 293, 294, 295, 296, 297, 298, 299, 300, 301};
#if SHENMUE_IS_S1
const int32_t kCalendarMonthNodes[5] = {364, 365, 366, 367, 368};
#endif
const int8_t kCalendarHolidayMonths[10] = {1, 1, 2, 4, 5, 5, 9, 10, 11, 11};
const int8_t kCalendarHolidayDays[10] = {1, 15, 11, 29, 3, 5, 15, 10, 3, 23};
const int8_t kCalendarAdditionalHolidayMonths[3] = {5, 12, 7};
const int8_t kCalendarAdditionalHolidayDays[3] = {4, 23, 20};
const int32_t kCalendarPhaseNodes[6] = {329, 332, 333, 330, 328, 331};
#endif
