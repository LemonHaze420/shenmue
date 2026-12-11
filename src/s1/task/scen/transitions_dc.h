#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCEN_TRANSITIONS_HPP)
#define SHENMUE_S1_TASK_SCEN_TRANSITIONS_HPP
#include "shenmue_dc.h"
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
#include "s1/task/scen/internal.h"
#endif
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#if SHENMUE_IS_DC && SHENMUE_IS_S1
struct TimedHelpSelectorChoice {
    int32_t enabled;
    uint32_t mapId;
    int16_t helpToken;
    uint16_t entryId;
    uint16_t scenarioBand;
    uint8_t schedule[8];
    uint16_t scheduleWord;
};
#endif


struct TimedHelpDestination {
    int16_t helpToken;
    char mapId[4];
    uint16_t reserved06;
    uint16_t entryId;
};


struct TimedHelpScheduleEntry {
    const TimedHelpDestination *destination;
    uint8_t schedule[8];
    uint16_t scheduleWord;
};

SHEN_INLINE constexpr TimedHelpDestination kTimedHelpJU00 = {0x37, {'J', 'U', '0', '0'}, 0, 1};

SHEN_INLINE constexpr TimedHelpDestination kTimedHelpJD00 = {0x36, {'J', 'D', '0', '0'}, 0, 2};

SHEN_INLINE constexpr TimedHelpDestination kTimedHelpD000 = {0x35, {'D', '0', '0', '0'}, 0, 1};

SHEN_INLINE constexpr TimedHelpDestination kTimedHelpJHD0 = {0x38, {'J', 'H', 'D', '0'}, 0, 2};

SHEN_INLINE constexpr TimedHelpScheduleEntry kTimedHelpToJU00 = {&kTimedHelpJU00, {0, 0, 0, 0, 0, 5, 0, 0}, 0};

SHEN_INLINE constexpr TimedHelpScheduleEntry kTimedHelpToJD00 = {&kTimedHelpJD00, {0, 0, 0, 0, 0, 10, 0, 0}, 0};

SHEN_INLINE constexpr TimedHelpScheduleEntry kTimedHelpToD000 = {&kTimedHelpD000, {0, 0, 0, 0, 0, 15, 0, 0}, 0};

SHEN_INLINE constexpr TimedHelpScheduleEntry kTimedHelpToJHD0 = {&kTimedHelpJHD0, {0, 0, 0, 0, 0, 0, 0, 0}, 0};

extern const SHEN_ARRAY(SHEN_CONST TimedHelpScheduleEntry *, 16, kTimedHelpSchedule);

#if SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t PopulateTimedHelpSelectorChoice(uint32_t mode, int16_t bucket, TimedHelpSelectorChoice *choice, int8_t index, struct GameDateTime now);
#else
int32_t PopulateTimedHelpSelectorChoice(uint32_t mode, int16_t bucket, TimedHelpSelectorChoice *choice, uint8_t index, int8_t hours, int8_t minutes);
#endif
int32_t BuildTimedHelpSelectorChoices(uint32_t mode, TimedHelpSelectorChoice *choices);

#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
#pragma pack(push, 1)
struct TimedTransitionEntry {
    TimedTransitionState state SHEN_DEFAULT({});
    uint8_t flags SHEN_DEFAULT({});
    uint8_t reserved02[2] = {};
    int8_t sceneId SHEN_DEFAULT({});
    int8_t entryId SHEN_DEFAULT({});
    uint8_t reserved06[2] = {};
    uint32_t areaId SHEN_DEFAULT({});
    uint16_t conditionWords[8] = {};
    int16_t startHHMM SHEN_DEFAULT({});
    int16_t endHHMM SHEN_DEFAULT({});
    shen_name boundAreaId SHEN_DEFAULT({});
};
#pragma pack(pop)






extern const SHEN_ARRAY(uint8_t, 13, kTimedTransitionMonthDays);

#endif

#endif
