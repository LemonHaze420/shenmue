#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCEN_SLEEP_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_SCEN_SLEEP_RETAIL_DC_HPP
#include "shenmue_dc.h"
#include "common/types_dc.h"
#include "s1/date_time_dc.h"
#include <stddef.h>

#if SHENMUE_IS_DC && SHENMUE_IS_S1

enum SHEN_ENUM_CLASS TimedTransitionState SHEN_ENUM_BASE(uint8_t) {
    Queued = 5,
    WaitForPromptStart = 7,
    WaitForPromptResult = 8,
    StartMessage = 11,
    WaitForMessageEnd = 12,
    StartMessageAlt = 13,
    StartFadeOut = 14,
    CommitMapTransition = 15
};
struct TimedTransitionEntry {
    TimedTransitionState state;
    uint8_t flags;
    SHEN_BYTE retained02[2];
    int8_t sceneId;
    int8_t entryId;
    SHEN_BYTE retained06[2];
    uint32_t areaId;
    uint16_t conditionWords[8];
    int16_t startHHMM;
    int16_t endHHMM;
    shen_name boundAreaId;
};
struct TimedTransitionParameters {
    uint32_t mode;
    uint32_t sceneId;
    uint32_t areaId;
    uint32_t entryId;
    int32_t conditionOffset;
    int32_t timeRange;
    uint32_t flags;
};






enum { TIMED_TRANSITION_END = 0x1004 };

typedef struct TimedTransitionCondition {
    int16_t flag : 14;
    int16_t expected : 2;
} TimedTransitionCondition;

#define AREA_HOME ((shen_name)(SHEN_NAME4('J', 'O', 'M', 'O')))
#define SLEEP_AREA_JHD0 ((shen_name)(SHEN_NAME4('J', 'H', 'D', '0')))
#define SLEEP_AREA_YDB1 ((shen_name)(SHEN_NAME4('Y', 'D', 'B', '1')))
#define SLEEP_AREA_JU00 ((shen_name)(SHEN_NAME4('J', 'U', '0', '0')))
#define SLEEP_AREA_JD00 ((shen_name)(SHEN_NAME4('J', 'D', '0', '0')))
#if defined(SHENMUE_S1_SHC)
struct PlayerSleepSchedule {
    uint8_t flags;
    int16_t promptStartMinutes;
    int16_t promptEndMinutes;
    int16_t transitionStartMinutes;
    int16_t transitionEndMinutes;
    shen_name area;
    int32_t scene;
    uint32_t entry;
};

extern PlayerSleepSchedule g_playerSleepSchedule;
#define g_shouldSleep (g_playerSleepSchedule.flags)
#define g_sleepPromptWindowStartMinutes (g_playerSleepSchedule.promptStartMinutes)
#define g_sleepPromptWindowEndMinutes (g_playerSleepSchedule.promptEndMinutes)
#define g_forcedSleepWindowStartMinutes (g_playerSleepSchedule.transitionStartMinutes)
#define g_forcedSleepWindowEndMinutes (g_playerSleepSchedule.transitionEndMinutes)
#define g_homeAreaId (g_playerSleepSchedule.area)
#define g_homeSceneId (g_playerSleepSchedule.scene)
#define g_requestedEntryPoint (g_playerSleepSchedule.entry)
#else
extern uint8_t g_shouldSleep;
extern int16_t g_sleepPromptWindowStartMinutes;
extern int16_t g_sleepPromptWindowEndMinutes;
extern int16_t g_forcedSleepWindowStartMinutes;
extern int16_t g_forcedSleepWindowEndMinutes;
extern shen_name g_homeAreaId;
extern int32_t g_homeSceneId;
extern uint32_t g_requestedEntryPoint;
#endif
uint8_t DetermineActNum() noexcept;
extern int32_t g_needsDestroyForSleepPrompt;
extern int8_t g_timedTransitionUpcoming;
extern GameDateTime g_timedTransitionUpcomingTime;
const GameDateTime *GetUpcomingTimedTransitionTime();
extern int8_t g_scenarioTimedTransitionEnabled;
extern TimedTransitionEntry g_scenarioTimedTransitions[8];
void TrimAreaScopedTimedTransitions(int8_t mode);
bool TimedTransitionConditionsMatch(const TimedTransitionEntry *entry);
bool TimedTransitionInCurrentWindow(int16_t start, int16_t end);
int32_t RegisterTimedMapTransition(const TimedTransitionParameters *parameters);
int32_t TimeUpdate(int8_t count, uint32_t signature);
extern TimedTransitionEntry *g_activeTimedTransition;
extern uint8_t g_scenarioTimedTransitionCount;

void SetShouldSleepFlag(uint8_t mode);
void InitializeHomeSleepSchedule();
void FinalizeSleepFlags(uint8_t *flags);
void SCEN_ResetTimedTransitions();
void InitFlags();

#endif

#endif
