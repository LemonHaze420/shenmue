#include "shenmue_dc.h"

#define ENUM_VALUE(type, name) name
#include "s1/task/scen/sleep_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/tmex_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/disp_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/boot_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/calendar_dc.h"
#include <string.h>

uint8_t g_displayActNumber = 0;

uint8_t g_shouldSleep = 0;
int16_t g_sleepPromptWindowStartMinutes = 0;
int16_t g_sleepPromptWindowEndMinutes = 0;
int16_t g_forcedSleepWindowStartMinutes = 0;
int16_t g_forcedSleepWindowEndMinutes = 0;
shen_name g_homeAreaId = SHEN_ZERO;
int32_t g_homeSceneId = 0;
uint32_t g_requestedEntryPoint = 0;
int32_t g_needsDestroyForSleepPrompt = 1;
int8_t g_timedTransitionUpcoming = 0;
GameDateTime g_timedTransitionUpcomingTime = SHEN_ZERO;

int8_t g_scenarioTimedTransitionEnabled = false;
TimedTransitionEntry g_scenarioTimedTransitions[8] = SHEN_ZERO;
TimedTransitionEntry *g_activeTimedTransition = nullptr;
uint8_t g_scenarioTimedTransitionCount = 0;

void FinalizeSleepFlags(uint8_t *flags) {
    if (*flags & 0x20U) {
        if (GetScenarioFlagOrStat(0xb, 0x248)) {
            SetScenarioFlagOrStat(0xb, 0xb8, 1);
            *flags &= 0xdfU;
        }
        if (GetScenarioFlagOrStat(0xb, 0x249)) {
            SetScenarioFlagOrStat(0xb, 0xba, 1);
            *flags &= 0xdfU;
        }
    }
}

void SetShouldSleepFlag(uint8_t mode) {
    switch (mode) {
    case 0:
        g_shouldSleep |= 0x40U;
        break;
    case 1:
        g_shouldSleep &= 0xbfU;
        break;
    case 2:
        g_shouldSleep = 0;
        if (GetScenarioFlagOrStat(0xb, 0x249) && !GetScenarioFlagOrStat(0xb, 0xba))
            g_shouldSleep |= 0x20U;
        SetShouldSleepFlag(1);
        break;
    case 3:
        FinalizeSleepFlags(&g_shouldSleep);
        g_shouldSleep |= 0x1eU;
        TMEXUtilities(3);
        break;
    }
}

void InitializeHomeSleepSchedule() {
    g_shouldSleep = 0;
    g_sleepPromptWindowStartMinutes = 1350;
    g_sleepPromptWindowEndMinutes = 1360;
    g_forcedSleepWindowStartMinutes = 1410;
    g_forcedSleepWindowEndMinutes = 1919;
    g_homeAreaId = AREA_HOME;
    g_homeSceneId = g_sceneId;
    g_requestedEntryPoint = 3;
    g_needsDestroyForSleepPrompt = 1;
    SetShouldSleepFlag(2);
}

bool IsForcedSleepTransitionPending() {
    return (g_shouldSleep & 0x10U) && !(g_shouldSleep & 2U);
}

void InitFlags() {
    InitializeHomeSleepSchedule();
    SCEN_ResetTimedTransitions();
}

void PackTimedTransitionConditions(const int32_t *input, uint16_t *output);
bool HasMatchingTimedTransition(const TimedTransitionEntry *entry);

void SCEN_ResetTimedTransitions() {
    g_scenarioTimedTransitionEnabled = true;
    g_activeTimedTransition = nullptr;
    g_scenarioTimedTransitionCount = 0;
    g_timedTransitionUpcoming = -1;
    g_timedTransitionUpcomingTime.year = 0;
    g_timedTransitionUpcomingTime.month = 0;
    g_timedTransitionUpcomingTime.day = 0;
    g_timedTransitionUpcomingTime.hours = 0;
    g_timedTransitionUpcomingTime.minutes = 0;
    g_timedTransitionUpcomingTime.seconds = 0;
}

const GameDateTime *GetUpcomingTimedTransitionTime() {
    if (g_timedTransitionUpcoming == -1)
        return nullptr;
    return &g_timedTransitionUpcomingTime;
}

void UpdateTimedTransitionSchedulerInternal() {
    const char *messages[3] = {"SA1091A003", "SA1091A006", "SA1091A013"};
    GameDateTime now;
    GameDateTime date;
    if (!g_scenarioTimedTransitionEnabled) {
        if (g_activeTimedTransition) {
            if (TimedTransitionConditionsMatch(g_activeTimedTransition) && !MAPCTRL_HasPendingModuleTransition())
                return;
            g_activeTimedTransition->state = ENUM_VALUE(TimedTransitionState, Queued);
            g_activeTimedTransition = nullptr;
        }
        return;
    }
    if (!g_activeTimedTransition) {
        int8_t index;
        TimedTransitionEntry *entry;
        int8_t dueCount = 0;
        uint32_t signature = 0;
        const int32_t count = ((int8_t)(g_scenarioTimedTransitionCount));
        entry = g_scenarioTimedTransitions;
        for (index = 0; index < count; ++index, ++entry) {
            if (entry->state == ENUM_VALUE(TimedTransitionState, Queued) && TimedTransitionConditionsMatch(entry)) {
                ++dueCount;
                signature = signature * 16U + ((uint32_t)(index)) + 1U;
                if (TimedTransitionInCurrentWindow(entry->startHHMM, entry->endHHMM) && !TMEX_IsTimedModeActive() && !IsForcedSleepTransitionPending() &&
                    !GetScenarioGlobalFlag(194)) {
                    entry->state = ENUM_VALUE(TimedTransitionState, WaitForPromptStart);
                    g_activeTimedTransition = entry;
                    break;
                }
            }
        }
        g_timedTransitionUpcoming = ((int8_t)(TimeUpdate(dueCount, signature)));
    } else if (IsForcedSleepTransitionPending()) {
        g_activeTimedTransition->state = ENUM_VALUE(TimedTransitionState, Queued);
        g_activeTimedTransition->state = ENUM_VALUE(TimedTransitionState, Queued);
        g_activeTimedTransition = nullptr;
        return;
    } else {
        switch (g_activeTimedTransition->state) {
        case ENUM_VALUE(TimedTransitionState, WaitForPromptStart):
            if (GetScenarioGlobalFlag(194) || !TimedTransitionConditionsMatch(g_activeTimedTransition) || MAPCTRL_HasPendingModuleTransition()) {
                g_activeTimedTransition->state = ENUM_VALUE(TimedTransitionState, Queued);
                g_activeTimedTransition = nullptr;
                return;
            }
            if (!SCNF_GetConversationBusyFlags() && TMEXUtilities(g_activeTimedTransition->flags & TimedTransitionCaptureCurrentArea ? 1 : 2))
                g_activeTimedTransition->state = ENUM_VALUE(TimedTransitionState, WaitForPromptResult);
            break;
        case ENUM_VALUE(TimedTransitionState, WaitForPromptResult):
            switch (TMEX_GetResult()) {
            case 0:
                g_activeTimedTransition->state = ENUM_VALUE(TimedTransitionState, StartMessage);
                break;
            case 1:
                g_activeTimedTransition->state = ENUM_VALUE(TimedTransitionState, WaitForPromptStart);
                break;
            case 2:
            case 3:
            case 4:
                if (!TimedTransitionConditionsMatch(g_activeTimedTransition) || MAPCTRL_HasPendingModuleTransition()) {
                    TMEXUtilities(3);
                    g_activeTimedTransition->state = ENUM_VALUE(TimedTransitionState, Queued);
                    g_activeTimedTransition = nullptr;
                }
                break;
            }
            break;
        case ENUM_VALUE(TimedTransitionState, StartMessage):
        case ENUM_VALUE(TimedTransitionState, StartMessageAlt):
            if (!SCNF_GetConversationBusyFlags()) {
                g_activeTimedTransition->state = ENUM_VALUE(TimedTransitionState, WaitForMessageEnd);
                if (g_activeTimedTransition->flags & TimedTransitionCaptureCurrentArea) {
                    CVWK_OpenSequenceVoice(messages[RandomInt() % 3]);
                } else if (g_activeTimedTransition->flags & TimedTransitionRollbackToPreviousDay2330) {
                    CVRS_BankUtility(1, "SA1101");
                    CVWK_OpenSequenceVoice("SA1101A008");
                } else {
                    CVWK_OpenSequenceVoice("SY07A003");
                }
            }
            break;
        case ENUM_VALUE(TimedTransitionState, WaitForMessageEnd):
            if (!CVWK_IsSlotActive(nullptr)) {
                g_activeTimedTransition->state = ENUM_VALUE(TimedTransitionState, StartFadeOut);
                SetFilmFade(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask, 1, 30);
                shenExecuteAICACommand(0xaa0, 1, 30);
                shenExecuteAICACommand(0xaa0, 2, 30);
                shenExecuteAICACommand(0xaa0, 3, 30);
            }
            break;
        case ENUM_VALUE(TimedTransitionState, StartFadeOut):
            if (!FILM_IsColourFadeActive(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask))
                g_activeTimedTransition->state = ENUM_VALUE(TimedTransitionState, CommitMapTransition);
            break;
        case ENUM_VALUE(TimedTransitionState, CommitMapTransition):
            if (g_activeTimedTransition->flags & TimedTransitionRollbackToPreviousDay2330) {
                shenGetCurrentDateTime(&now);
                CALE_GetPreviousDate(&now, &date);
                date.hours = 23;
                date.minutes = 30;
                date.seconds = 0;
                SetNewDateTime(&date);
            }
            if ((g_activeTimedTransition->flags & TimedTransitionUpdateMemoItem150) && !GetScenarioGlobalFlag(150))
                SetScenarioGlobalFlag(150, 1);
            DetermineActNum();
            TMEXUtilities(3);
            LoadGameModule(ENUM_VALUE(SystemModule, Map), g_activeTimedTransition->sceneId, g_activeTimedTransition->areaId,
                           ((uint32_t)(g_activeTimedTransition->entryId)));
            g_activeTimedTransition->flags |= TimedTransitionAreaScopedPrunable;
            g_activeTimedTransition = nullptr;
            break;
        default:
            break;
        }
    }
    if (MAPCTRL_HasPendingModuleTransition())
        TrimAreaScopedTimedTransitions(0);
}

bool TimedTransitionConditionsMatch(const TimedTransitionEntry *entry) {
    const TimedTransitionCondition *condition;
    int8_t count;
    int8_t matched;
    bool result;
    if (!entry)
        return false;
    condition = (const TimedTransitionCondition *)entry->conditionWords;
    result = false;
    count = 0;
    matched = 0;
    while (condition->flag != 1025) {
        ++count;
        if (GetScenarioGlobalFlag(condition->flag) == condition->expected)
            ++matched;
        ++condition;
    }
    if (matched == count)
        result = true;
    return result;
}

bool TimedTransitionInCurrentWindow(int16_t start, int16_t end) {
    GameDateTime now;
    int32_t current;
    int32_t originalEnd;
    if (start == -1)
        return end == -1;

    shenGetCurrentDateTime(&now);
    current = 100 * ((int8_t)(now.hours)) + ((int8_t)(now.minutes));
    originalEnd = end;
    if (end <= start) {
        end = ((int16_t)(end + 2400));
        if (current < originalEnd)
            current += 2400;
    }
    return start <= current && current <= end;
}

int32_t TimeUpdate(int8_t count, uint32_t signature) {
    int16_t nearest;
    int8_t selected;
    GameDateTime now;
    int16_t current;
    int8_t remaining;
    int8_t upcoming;
    selected = -1;
    if (!count)
        return -1;
    nearest = 16384;

    shenGetCurrentDateTime(&now);
    current = ((int16_t)(100 * ((int8_t)(now.hours)) + ((int8_t)(now.minutes))));
    for (remaining = 0; remaining < count; ++remaining) {
        const int8_t index = ((int8_t)((signature & 15U) - 1U));
        int16_t start = g_scenarioTimedTransitions[index].startHHMM;
        int16_t end = g_scenarioTimedTransitions[index].endHHMM;
        if (start < current && end <= current) {
            start = ((int16_t)(start + 2400));
            end = ((int16_t)(end + 2400));
        }
        upcoming = 0;
        if (start > current)
            upcoming = 1;
        else if (end > current)
            upcoming = 1;
        if (upcoming && nearest > start) {
            selected = index;
            nearest = start;
        }
        signature >>= 4U;
    }
    if (((int8_t)(g_timedTransitionUpcoming)) != selected) {
        shenGetCurrentDateTime(&g_timedTransitionUpcomingTime);
        if (nearest >= 2400) {
            IncrementDateTimeByDays(&(g_timedTransitionUpcomingTime), 1);
            nearest = ((int16_t)(nearest - 2400));
        }
        g_timedTransitionUpcomingTime.hours = ((uint8_t)(nearest / 100));
        g_timedTransitionUpcomingTime.minutes = ((uint8_t)(nearest % 100));
        g_timedTransitionUpcomingTime.seconds = 0;
    }
    return selected;
}

void TrimAreaScopedTimedTransitions(int8_t mode) {
    int32_t index;
    int32_t removed = 0;
    int8_t count = ((int8_t)(g_scenarioTimedTransitionCount));
    const TimedTransitionEntry *entry = g_scenarioTimedTransitions;
    for (index = 0; index < count; ++index, ++entry) {
        int8_t keep = 0;
        switch (mode) {
        case 0:
            if (entry->flags & TimedTransitionAreaScopedPrunable)
                ++removed;
            else
                keep = 1;
            break;
        case 1:
            if (!(entry->flags & TimedTransitionAreaScopedPrunable))
                keep = 1;
            else if (SHEN_NAME_VALUE(entry->boundAreaId) == g_areaId)
                keep = 1;
            else
                ++removed;
            break;
        }
        if (keep)
            continue;
    }
    g_scenarioTimedTransitionCount = ((uint8_t)(count - removed));
    if (((int8_t)(g_scenarioTimedTransitionCount)) < 0)
        g_scenarioTimedTransitionCount = 0;
}

int32_t RegisterTimedMapTransition(const TimedTransitionParameters *parameters) {
    int32_t index;
    TimedTransitionEntry *entry;
    int32_t result = -1;
    if (((int8_t)(g_scenarioTimedTransitionCount)) < 8) {
        TrimAreaScopedTimedTransitions(1);
        index = ((int8_t)(g_scenarioTimedTransitionCount));
        entry = &(g_scenarioTimedTransitions[index]);
        entry->state = ENUM_VALUE(TimedTransitionState, Queued);
        entry->flags = ((uint8_t)(parameters->flags));
        entry->sceneId = ((int8_t)(parameters->sceneId));
        entry->entryId = ((int8_t)(parameters->entryId));
        entry->areaId = parameters->areaId;
        SHEN_NAME_VALUE(entry->boundAreaId) = entry->flags & TimedTransitionCaptureCurrentArea ? g_areaId : 0;
        if (parameters->conditionOffset != -1)
            PackTimedTransitionConditions(((const int32_t *)(parameters->conditionOffset)), entry->conditionWords);
        else {
            ((TimedTransitionCondition *)entry->conditionWords)->flag = TIMED_TRANSITION_END >> 2;
            ((TimedTransitionCondition *)entry->conditionWords)->expected = 0;
        }
        if (parameters->timeRange != -1) {
            entry->startHHMM = ((int16_t)(parameters->timeRange / 10000));
            entry->endHHMM = ((int16_t)(parameters->timeRange % 10000));
        } else {
            entry->startHHMM = -1;
            entry->endHHMM = -1;
        }
        if (!HasMatchingTimedTransition(entry) && ((int8_t)(g_scenarioTimedTransitionCount)) < 8) {
            result = ((int8_t)(g_scenarioTimedTransitionCount));
            ++g_scenarioTimedTransitionCount;
        }
    }
    return result;
}

void PackTimedTransitionConditions(const int32_t *input, uint16_t *output) {
    int32_t count = 0;
    TimedTransitionCondition *condition = (TimedTransitionCondition *)output;
    if (!input) {
        condition->flag = TIMED_TRANSITION_END >> 2;
        condition->expected = 0;
    }
    while (*input != -1) {
        if (count++ < 7) {
            condition->flag = *input++;
            condition->expected = *input++;
            ++condition;
        }
    }
    condition->flag = TIMED_TRANSITION_END >> 2;
    condition->expected = 0;
}

int32_t TimedTransitionConditionCount(const TimedTransitionEntry *entry) {
    int32_t count = 0;
    while ((((int16_t)(entry->conditionWords[count])) >> 2) != 1025)
        ++count;
    return count;
}

bool HasMatchingTimedTransition(const TimedTransitionEntry *entry) {
    int32_t index;
    for (index = 0; index < ((int8_t)(g_scenarioTimedTransitionCount)); ++index) {
        const TimedTransitionEntry *existing = &(g_scenarioTimedTransitions[index]);
        if (entry->sceneId != existing->sceneId || entry->areaId != existing->areaId || entry->entryId != existing->entryId)
            continue;
        if (TimedTransitionConditionCount(entry) == TimedTransitionConditionCount(existing) &&
            !memcmp(entry->conditionWords, existing->conditionWords, (TimedTransitionConditionCount(entry) + 1) * sizeof(uint16_t)) &&
            entry->startHHMM == existing->startHHMM && entry->endHHMM == existing->endHHMM)
            return true;
    }
    return false;
}

void Script_TimedTransitionUtils(ScenarioContext *context, void *params) {
    int32_t result;
    result = -1;
    switch (((const TimedTransitionParameters *)(params))->mode) {
    case TIMED_TRANSITION_SET_ENABLED:
        if (((const TimedTransitionParameters *)(params))->sceneId)
            g_scenarioTimedTransitionEnabled = 1;
        else
            g_scenarioTimedTransitionEnabled = 0;
        result = g_scenarioTimedTransitionEnabled;
        break;
    case TIMED_TRANSITION_GET_ENABLED:
        result = g_scenarioTimedTransitionEnabled;
        break;
    case TIMED_TRANSITION_REGISTER:
        result = RegisterTimedMapTransition(((const TimedTransitionParameters *)(params)));
        break;
    }
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(result)));
}

uint8_t DetermineActNum() noexcept {
    uint32_t area = 0;
    {
    uint32_t shift = 0;
    for (; shift < 32; shift += 8) {
        uint32_t letter = (g_areaId >> shift) & 0xffU;
        if (letter >= 'a' && letter <= 'z')
            letter -= 'a' - 'A';
        area |= letter << shift;
    }
    }
    g_displayActNumber = area == SHEN_NAME4('J', 'O', 'M', 'O') ? 1 :
        area == SHEN_NAME4('J', 'H', 'D', '0')                  ? 2 :
        area == SHEN_NAME4('Y', 'D', 'B', '1')                  ? 3 :
                                                                  0;
    return g_displayActNumber;
}

void SCEN_UpdateTimedTransitionScheduler() {
    UpdateTimedTransitionSchedulerInternal();
}

#endif
