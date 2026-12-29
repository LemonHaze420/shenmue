#include "shenmue_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/transitions_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/time_dc.h"
#include "s1/player_stats_dc.h"
#include <string.h>
#else
#include "s1/task/scen/state.h"
#endif

static const TimedHelpDestination kTimedHelpJU00 = {0x37, {'J', 'U', '0', '0'}, 0, 1};
static const TimedHelpDestination kTimedHelpJD00 = {0x36, {'J', 'D', '0', '0'}, 0, 2};
static const TimedHelpDestination kTimedHelpD000 = {0x35, {'D', '0', '0', '0'}, 0, 1};
static const TimedHelpDestination kTimedHelpMFSY = {0x39, {'M', 'F', 'S', 'Y'}, 0, 0};
static const TimedHelpDestination kTimedHelpJHD0 = {0x38, {'J', 'H', 'D', '0'}, 0, 2};
static const TimedHelpScheduleEntry kTimedHelpToJU00 = {&kTimedHelpJU00, {0, 0, 0, 0, 0, 5, 0, 0}, 0};
static const TimedHelpScheduleEntry kTimedHelpToJD00 = {&kTimedHelpJD00, {0, 0, 0, 0, 0, 10, 0, 0}, 0};
static const TimedHelpScheduleEntry kTimedHelpToD000 = {&kTimedHelpD000, {0, 0, 0, 0, 0, 15, 0, 0}, 0};
static const TimedHelpScheduleEntry kTimedHelpToMFSY = {&kTimedHelpMFSY, {0, 0, 0, 0, 0, 45, 0, 0}, 0};
static const TimedHelpScheduleEntry kTimedHelpToJHD0 = {&kTimedHelpJHD0, {0, 0, 0, 0, 0, 0, 0, 0}, 0};

typedef const TimedHelpScheduleEntry *const ScheduleRow[4];
static ScheduleRow kTimedHelpSchedule[] = {
    {nullptr, nullptr, nullptr, nullptr},
    {nullptr, &kTimedHelpToJU00, &kTimedHelpToJHD0, nullptr},
    {nullptr, &kTimedHelpToJU00, &kTimedHelpToJD00, &kTimedHelpToJHD0},
    {&kTimedHelpToD000, &kTimedHelpToJU00, &kTimedHelpToJD00, &kTimedHelpToJHD0},
    {&kTimedHelpToD000, &kTimedHelpToJU00, &kTimedHelpToJD00, &kTimedHelpToMFSY}
};

#if SHENMUE_IS_DC && SHENMUE_IS_S1
typedef struct TimedHelpScheduleWords {
    uint16_t words[5];
} TimedHelpScheduleWords;

typedef struct TimedHelpSelectorChoiceSet {
    TimedHelpSelectorChoice choice0;
    TimedHelpSelectorChoice choice1;
    TimedHelpSelectorChoice choice2;
    TimedHelpSelectorChoice choice3;
} TimedHelpSelectorChoiceSet;

int32_t BuildTimedHelpSelectorChoices(uint32_t mode, TimedHelpSelectorChoice *choices) {
    TimedHelpSelectorChoiceSet *set = (TimedHelpSelectorChoiceSet *)choices;
    int16_t step;
    int16_t bucket;
    int32_t band;
    GameDateTime now;
    bucket = 0;
    if (!GetAreaJumpEnabled())
        return 0;
    step = SCEN_GetCurrentScenarioStep();
    if (mode == 0) {
        if (step == 12)
            bucket = 1;
        else if (step == 13)
            bucket = 2;
        else if ((step >= 13 && step <= 61) || (step >= 81 && step <= 151) || (step >= 153 && step <= 162) || step >= 172)
            bucket = 3;
    }
    shenGetCurrentDateTime(&now);
    PopulateTimedHelpSelectorChoice(mode, bucket, &set->choice0, 0, now);
    PopulateTimedHelpSelectorChoice(mode, bucket, &set->choice2, 1, now);
    PopulateTimedHelpSelectorChoice(mode, bucket, &set->choice3, 2, now);
    PopulateTimedHelpSelectorChoice(mode, bucket, &set->choice1, 3, now);
    band = step <= 10 ? 1 : (step <= 19 ? 2 : 3);
    set->choice0.scenarioBand = band;
    set->choice1.scenarioBand = band;
    set->choice2.scenarioBand = band;
    set->choice3.scenarioBand = band;
    if (!set->choice0.enabled && !set->choice1.enabled && !set->choice2.enabled && !set->choice3.enabled)
        return 0;
    TIME_SetUpdateEnabled(0);
    return 1;
}
int32_t PopulateTimedHelpSelectorChoice(uint32_t mode, register int16_t bucket, TimedHelpSelectorChoice *choice, int8_t index, GameDateTime now) {
    static ScheduleRow *const tables[] = {kTimedHelpSchedule};
    ScheduleRow *const *selected;
    const uint8_t *mapId;
    const TimedHelpScheduleEntry *const *slot;
    if (now.hours >= 23) {
        choice->enabled = 0;
        *(uint16_t *)&choice->helpToken = 0xffff;
        choice->mapId = 0;
        choice->entryId = 0;
        return 0;
    }
    selected = &tables[mode];
    slot = (*selected)[bucket] + index;
    if (!*slot) {
        choice->enabled = 0;
        *(uint16_t *)&choice->helpToken = 0xffff;
        choice->mapId = 0;
        return 0;
    }
    choice->enabled = 1;
    choice->helpToken = (*selected)[bucket][index]->destination->helpToken;
    mapId = (const uint8_t *)(*selected)[bucket][index]->destination->mapId;
    choice->mapId = (mapId[3] << 24) | (mapId[2] << 16) | (mapId[1] << 8) | mapId[0];
    choice->entryId = (*selected)[bucket][index]->destination->entryId;
    *(TimedHelpScheduleWords *)choice->schedule = *(const TimedHelpScheduleWords *)(*selected)[bucket][index]->schedule;
    if (((int8_t)(choice->schedule[5])) > 0 && now.minutes + ((int8_t)(choice->schedule[5])) >= 60) {
        choice->schedule[4] = 1;
        ((int8_t *)choice->schedule)[5] -= 60;
    }
    return 1;
}

#else
int32_t PopulateTimedHelpSelectorChoice(uint32_t mode, int16_t bucket, TimedHelpSelectorChoice *choice, uint8_t index, int8_t hours, int8_t minutes) {
    const TimedHelpScheduleEntry *entry;
    int8_t travelMinutes;
    if (hours >= 23) {
        choice->enabled = 0;
        choice->mapId = 0;
        choice->helpToken = -1;
        choice->entryId = 0;
        return 0;
    }
    entry = mode == 0 ? kTimedHelpSchedule[bucket][index] : nullptr;
    if (!entry) {
        choice->enabled = 0;
        choice->mapId = 0;
        choice->helpToken = -1;
        return 0;
    }
    choice->enabled = 1;
    choice->helpToken = entry->destination->helpToken;
    memcpy(&choice->mapId, entry->destination->mapId, sizeof(choice->mapId));
    choice->entryId = entry->destination->entryId;
    memcpy(choice->schedule, entry->schedule, sizeof(choice->schedule));
    choice->scheduleWord = entry->scheduleWord;
    travelMinutes = ((int8_t)(choice->schedule[5]));
    if (travelMinutes > 0 && minutes + travelMinutes >= 60) {
        choice->schedule[4] = 1;
        choice->schedule[5] = ((uint8_t)(travelMinutes - 60));
    }
    return 1;
}

int32_t BuildTimedHelpSelectorChoices(uint32_t mode, TimedHelpSelectorChoice *choices) {
    int16_t bucket;
    uint16_t band;
    size_t index;
    if ((S1SettingsFlags_Get() & 8U) == 0)
        return 0;
    const int16_t step = g_currentScenarioStep;
    bucket = 0;
    if (mode == 0) {
        if (step == 12)
            bucket = 1;
        else if (step == 13)
            bucket = 2;
        else if (step != 152 && ((uint32_t)(step - 62)) > 18U && step > 12 && ((uint32_t)(step - 163)) > 8U)
            bucket = 3;
    }
    const int8_t hours = ((int8_t)(g_currentDateTime.hours));
    const int8_t minutes = ((int8_t)(g_currentDateTime.minutes));
    PopulateTimedHelpSelectorChoice(mode, bucket, &(choices[0]), 0, hours, minutes);
    PopulateTimedHelpSelectorChoice(mode, bucket, &(choices[2]), 1, hours, minutes);
    PopulateTimedHelpSelectorChoice(mode, bucket, &(choices[3]), 2, hours, minutes);
    PopulateTimedHelpSelectorChoice(mode, bucket, &(choices[1]), 3, hours, minutes);
    band = step > 10 ? (step <= 19 ? 2 : 3) : 1;
    set->choice0.scenarioBand = band;
    set->choice1.scenarioBand = band;
    set->choice2.scenarioBand = band;
    set->choice3.scenarioBand = band;
    if (!choices[0].enabled && !choices[1].enabled && !choices[2].enabled && !choices[3].enabled)
        return 0;
    if (g_timeValue)
        g_shouldTimeAdvance = 0;
    return 1;
}
#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
bool TimedTransitionConditionsMatch(const TimedTransitionEntry *entry) {
    if (!entry)
        return false;
    for (const uint16_t condition : entry->conditionWords) {
        if ((condition & 0x3fffU) == 1025U)
            return true;
        const uint32_t flagIndex = condition & 0x3fffU;
        const uint32_t expected = condition >> 14U;
        const uint32_t actual = flagIndex < 1024U ? ((g_shenmueFlags[flagIndex >> 3U] >> (flagIndex & 7U)) & 1U) : 0U;
        if (actual != expected)
            return false;
    }
    return false;
}

bool TimedTransitionInCurrentWindow(const TimedTransitionEntry &entry) {
    if (entry.startHHMM == -1)
        return entry.endHHMM == -1;
    int32_t current = 100 * ((int8_t)(g_currentDateTime.hours)) + ((int8_t)(g_currentDateTime.minutes));
    int32_t end = entry.endHHMM;
    if (end <= entry.startHHMM) {
        const int32_t originalEnd = end;
        end += 2400;
        if (current < originalEnd)
            current += 2400;
    }
    return entry.startHHMM <= current && current <= end;
}

bool TimedTransitionScenarioBusy() {
    if (g_pCVWK) {
        {
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(g_pCVWK->slots) / sizeof(g_pCVWK->slots[0]); ++arrayIndex0) {
        const CVWKRuntimeSlot *slot = &g_pCVWK->slots[arrayIndex0];

            if ((*slot).callback && (*slot).stateOrOwner >= 0)
                return true;
        
    }
}
    }
    return g_scenarioFunctionWork && ((g_scenarioFunctionWork->flags >> 17U) & 1U) != 0;
}

void CancelActiveTimedTransition() {
    if (g_activeTimedTransition)
        g_activeTimedTransition->state = Queued;
    g_activeTimedTransition = nullptr;
}

void TrimAreaScopedTimedTransitions(bool retainCurrentArea) {
    uint8_t removed = 0;
    { uint8_t index = 0;
for (; index < g_scenarioTimedTransitionCount; ++index) {
        const TimedTransitionEntry &entry = g_scenarioTimedTransitions[index];
        if ((entry.flags & TimedTransitionAreaScopedPrunable) == 0)
            continue;
        if (!retainCurrentArea || entry.boundAreaId.name != g_areaId)
            ++removed;
    }
}
    g_scenarioTimedTransitionCount = removed < g_scenarioTimedTransitionCount ? ((uint8_t)(g_scenarioTimedTransitionCount - removed)) : 0;
}

void RollTimedTransitionDateBackTo2330() {
    GameDateTime date = g_currentDateTime;
    if (date.day > 1) {
        --date.day;
    } else {
        if (date.month > 1) {
            --date.month;
        } else {
            date.month = 12;
            date.year = date.year > 0 ? ((uint8_t)(date.year - 1U)) : 99U;
        }
        date.day = date.month == 2 && (date.year & 3U) == 0 ? 29U : kTimedTransitionMonthDays[date.month];
    }
    date.hours = 23;
    date.minutes = 30;
    date.seconds = 0;
    SetNewDateTime(&(date));
}

uint8_t TimeUpdate(uint8_t dueCount, uint32_t signature) {
    uint8_t result = 0xff;
    if (!dueCount)
        return 0xff;
    int16_t nearest = 16384;
    const int16_t current =
        ((int16_t)(100 * ((int8_t)(g_currentDateTime.hours)) + ((int8_t)(g_currentDateTime.minutes))));
    { uint8_t remaining = ((int8_t)(dueCount)) > 0 ? dueCount : 0;
for (; remaining; --remaining) {
        const int8_t index = ((int8_t)((signature & 0xfU) - 1U));
        int16_t start = g_scenarioTimedTransitions[index].startHHMM;
        int16_t end = g_scenarioTimedTransitions[index].endHHMM;
        if (start < current && end <= current) {
            end += 2400;
            start += 2400;
        }
        if ((start > current || end > current) && nearest > start) {
            nearest = start;
            result = ((uint8_t)(index));
        }
        signature >>= 4U;
    }
}
    if (g_timedTransitionUpcoming != result) {
        GameDateTime &upcoming = g_timedTransitionUpcomingTime;
        upcoming.dayOfWeek = g_currentDateTime.dayOfWeek;
        upcoming.seconds = g_currentDateTime.seconds;
        upcoming.year = g_currentDateTime.year;
        upcoming.month = g_currentDateTime.month;
        upcoming.day = g_currentDateTime.day;
        upcoming.hours = g_currentDateTime.hours;
        upcoming.minutes = g_currentDateTime.minutes;
        if (nearest >= 2400) {
            const int32_t monthDays = (g_currentDateTime.year & 3U) != 0 || g_currentDateTime.month != 2 ?
                ((int8_t)(kTimedTransitionMonthDays[((int8_t)(g_currentDateTime.month))])) :
                29;
            upcoming.day = ((uint8_t)(g_currentDateTime.day + 1U));
            if (((int8_t)(upcoming.day)) > monthDays) {
                upcoming.day = 1;
                upcoming.month = ((uint8_t)(g_currentDateTime.month + 1U));
                if (((int8_t)(upcoming.month)) > 12) {
                    upcoming.month = 1;
                    const uint8_t year = ((uint8_t)(g_currentDateTime.year + 1U));
                    upcoming.year = ((int8_t)(year)) > 99 ? 0 : year;
                }
            }
            RecalculateDayInTheWeek(&upcoming);
            nearest -= 2400;
        }
        upcoming.seconds = 0;
        upcoming.hours = ((uint8_t)(nearest / 100));
        upcoming.minutes = ((uint8_t)(nearest % 100));
    }
    return result;
}

bool TimedTransitionCallbacksPending() {
    {
    size_t arrayIndex1;
    for (arrayIndex1 = 0; arrayIndex1 < sizeof(g_pCVWK->slots) / sizeof(g_pCVWK->slots[0]); ++arrayIndex1) {
        const CVWKRuntimeSlot *slot = &g_pCVWK->slots[arrayIndex1];

        if ((*slot).callback)
            return true;
    
    }
}
    return false;
}

void ClearTimedTransitionPrompt() {
    DestroyTMEX();
    shenRefreshUI();
    UI_ResetConversationDetailsState();
    sondExecuteAICACommand(0x30babU, 0, 0);
    SetStatOrNotebookFlag(SHENMUE_FLAG_EV_STOP_ACTIVE, false);
    SetStatOrNotebookFlag(SHENMUE_FLAG_SLEEP_TRANSITION_MODAL_ACTIVE, false);
    g_TMEX_Flag = 5;
    g_tmex_val = 0;
    g_TMEX_CurrentMode = 0;
    g_tmexValHigh = 0;
}

void UpdateTimedTransitionSchedulerInternal() {
    MapControlData *const control =
        g_mapControlTask && g_mapControlTask->task_data_ptr ? ((MapControlData *)(g_mapControlTask->task_data_ptr)) : nullptr;
    TimedTransitionEntry *const entry = g_activeTimedTransition;
    if (!g_scenarioTimedTransitionEnabled) {
        if (entry && (!TimedTransitionConditionsMatch(entry) || (control->flags & 1U) != 0))
            CancelActiveTimedTransition();
        return;
    }

    if (!entry) {
        uint8_t dueCount = 0;
        uint32_t dueSignature = 0;
        const int32_t tmexMode = ((int32_t)(g_TMEX_CurrentMode));
        { uint8_t index = 0;
for (; index < g_scenarioTimedTransitionCount; ++index) {
            TimedTransitionEntry &queued = g_scenarioTimedTransitions[index];
            if (queued.state != Queued || !TimedTransitionConditionsMatch(&queued))
                continue;
            ++dueCount;
            dueSignature = index + 16U * dueSignature + 1U;
            if (!TimedTransitionInCurrentWindow(queued))
                continue;
            if (tmexMode <= 0 && (g_shouldSleep & 0x12U) != 0x10U && (g_shenmueFlags[0x0c2U >> 3U] & (1U << (0x0c2U & 7U))) == 0) {
                queued.state = WaitForPromptStart;
                g_activeTimedTransition = &queued;
                break;
            }
        }
}
        g_timedTransitionUpcoming = TimeUpdate(dueCount, dueSignature);
    } else if ((g_shouldSleep & 0x12U) == 0x10U) {
        CancelActiveTimedTransition();
        return;
    } else {
        switch (entry->state) {
        case WaitForPromptStart:
            if ((g_shenmueFlags[24] & 4U) != 0 || !TimedTransitionConditionsMatch(entry) || (control->flags & 1U) != 0) {
                CancelActiveTimedTransition();
                return;
            }
            if (!TimedTransitionScenarioBusy()) {
                const TMEXUtilityMode mode = (entry->flags & TimedTransitionCaptureCurrentArea) != 0 ? OpenTimed : OpenSleep;
                if (TMEXUtilities(((uint32_t)(mode))) != 0)
                    g_activeTimedTransition->state = WaitForPromptResult;
            }
            break;
        case WaitForPromptResult: {
            const int8_t result = ((int8_t)(g_tmex_val));
            if (result == 0) {
                entry->state = StartMessage;
            } else if (result == 1) {
                entry->state = WaitForPromptStart;
            } else if (((uint32_t)(result - 2)) <= 2U && (!TimedTransitionConditionsMatch(entry) || (control->flags & 1U) != 0)) {
                ClearTimedTransitionPrompt();
                g_activeTimedTransition->state = Queued;
                g_activeTimedTransition = nullptr;
            }
            break;
        }
        case StartMessage:
        case StartMessageAlt:
            if (!TimedTransitionScenarioBusy()) {
                entry->state = WaitForMessageEnd;
                if ((entry->flags & TimedTransitionCaptureCurrentArea) != 0) {
                    constexpr std::array<const char *, 3> messages{{"SA1091A003", "SA1091A006", "SA1091A013"}};
                    g_EnvPrngSeed = LcgStep(g_EnvPrngSeed);
                    ProcessSubtitleFile(messages[((g_EnvPrngSeed >> 16U) & 0x7fffU) % messages.size()], 0, 0, nullptr);
                } else if ((entry->flags & TimedTransitionRollbackToPreviousDay2330) != 0) {
                    LoadAudioFile_Wrapper(1, "SA1101");
                    ProcessSubtitleFile("SA1101A008", 0, 0, nullptr);
                } else {
                    ProcessSubtitleFile("SY07A003", 0, 0, nullptr);
                }
            }
            break;
        case WaitForMessageEnd:
            if (!TimedTransitionCallbacksPending()) {
                g_activeTimedTransition->state = StartFadeOut;
                ctrlSetCurrentFilmFade();
            }
            break;
        case StartFadeOut:
            if (!g_NumFramesProcessed) {
                const auto *const film =
                    ((const FilmColourInterpolation *)(((const uint8_t *)(control->filmTask->task_data_ptr)) + 4));
                if (film->remainingFrames == 0)
                    g_activeTimedTransition->state = CommitMapTransition;
            }
            break;
        case CommitMapTransition:
            if ((g_activeTimedTransition->flags & TimedTransitionRollbackToPreviousDay2330) != 0)
                RollTimedTransitionDateBackTo2330();
            if ((entry->flags & TimedTransitionUpdateMemoItem150) != 0 && (g_shenmueFlags[18] & 0x40U) == 0)
                SetStatOrNotebookFlag(SHENMUE_FLAG_JOMO_A01124_INE_EVENT_DONE, true);
            DetermineActNum();
            ClearTimedTransitionPrompt();
            control->flags |= 1U;
            control->module = Map;
            control->sceneId = g_activeTimedTransition->sceneId;
            control->areaId = g_activeTimedTransition->areaId;
            control->entryPoint = ((uint32_t)(g_activeTimedTransition->entryId));
            g_skyScroll.shouldOverrideClearColour = 1;
            if (g_shouldUseTemporaryClearColour) {
                g_skyScroll.overrideClearColour = (((uint32_t)(g_temporaryClearColour.red)) << 24U) |
                    (((uint32_t)(g_temporaryClearColour.green)) << 16U) | (((uint32_t)(g_temporaryClearColour.blue)) << 8U) |
                    ((uint32_t)(g_temporaryClearColour.alpha));
            } else {
                g_skyScroll.overrideClearColour = 0xff000000U;
            }
            g_activeTimedTransition->flags |= TimedTransitionAreaScopedPrunable;
            g_activeTimedTransition = nullptr;
            break;
        default:
            break;
        }
    }

    if ((control->flags & 1U) != 0)
        TrimAreaScopedTimedTransitions(false);
}

uint32_t RegisterTimedTransition(const TimedTransitionParameters &parameters) {
    if (g_scenarioTimedTransitionCount >= g_scenarioTimedTransitions.size()) {
        return 0xffffffffU;
    }
    TrimAreaScopedTimedTransitions(true);
    const uint8_t index = g_scenarioTimedTransitionCount;
    TimedTransitionEntry &entry = g_scenarioTimedTransitions[index];
    entry.state = Queued;
    entry.flags = ((uint8_t)(parameters.flags));
    entry.sceneId = ((int8_t)(parameters.sceneId));
    entry.entryId = ((int8_t)(parameters.entryId));
    entry.areaId = parameters.areaId;
    entry.boundAreaId.name = (entry.flags & TimedTransitionCaptureCurrentArea) != 0 ? g_areaId : 0U;

    size_t conditionIndex = 0;
    const uint8_t *conditionData = parameters.conditionOffset != -1 && parameters.conditionOffset != 0 ?
        ScenarioPointer<const uint8_t>(((uint32_t)(parameters.conditionOffset))) :
        nullptr;
    while (conditionData) {
        int32_t terminator = 0;
        memcpy(&terminator, conditionData, sizeof(terminator));
        if (terminator == -1)
            break;
        if (conditionIndex < 7) {
            uint16_t flag = 0;
            uint16_t expected = 0;
            memcpy(&flag, conditionData, sizeof(flag));
            memcpy(&expected, conditionData + 4, sizeof(expected));
            entry.conditionWords[conditionIndex++] = ((uint16_t)((flag & 0x3fffU) | (expected << 14U)));
        }
        conditionData += 8;
    }
    entry.conditionWords[conditionIndex] = 1025U;
    if (parameters.timeRange == -1) {
        entry.startHHMM = -1;
        entry.endHHMM = -1;
    } else {
        entry.startHHMM = ((int16_t)(parameters.timeRange / 10000));
        entry.endHHMM = ((int16_t)(parameters.timeRange % 10000));
    }
    { uint8_t existingIndex = 0;
for (; existingIndex < index; ++existingIndex) {
        const TimedTransitionEntry &existing = g_scenarioTimedTransitions[existingIndex];
        if (entry.sceneId != existing.sceneId || entry.areaId != existing.areaId || entry.entryId != existing.entryId)
            continue;
        size_t entryConditionCount = 0;
        while ((entry.conditionWords[entryConditionCount] & 0x3fffU) != 1025U)
            ++entryConditionCount;
        size_t existingConditionCount = 0;
        while ((existing.conditionWords[existingConditionCount] & 0x3fffU) != 1025U)
            ++existingConditionCount;
        if (entryConditionCount == existingConditionCount &&
            memcmp(entry.conditionWords, existing.conditionWords, (entryConditionCount + 1U) * sizeof(entry.conditionWords[0])) == 0 &&
            entry.startHHMM == existing.startHHMM && entry.endHHMM == existing.endHHMM) {
            return 0xffffffffU;
        }
    }
}
    ++g_scenarioTimedTransitionCount;
    return index;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
namespace shenmue::s1 {

void SCEN_ResetTimedTransitions() {
    g_scenarioTimedTransitionEnabled = true;
    g_activeTimedTransition = nullptr;
    g_scenarioTimedTransitionCount = 0;
    g_timedTransitionUpcoming = 0xff;
    g_timedTransitionUpcomingTime.year = 0;
    g_timedTransitionUpcomingTime.month = 0;
    g_timedTransitionUpcomingTime.day = 0;
    g_timedTransitionUpcomingTime.hours = 0;
    g_timedTransitionUpcomingTime.minutes = 0;
    g_timedTransitionUpcomingTime.seconds = 0;
}

void SCEN_UpdateTimedTransitionScheduler() {
    UpdateTimedTransitionSchedulerInternal();
}

} // namespace shenmue::s1
#endif

#if (!(SHENMUE_IS_DC && SHENMUE_IS_S1))
const SHEN_ARRAY(uint8_t, 13, kTimedTransitionMonthDays) = {SHEN_ARRAY_BEGIN 31, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 SHEN_ARRAY_END};
#endif
