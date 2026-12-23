#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "common/legacy_types.hpp"
#include "common/types.hpp"
#define SHENMUE_PLAYER_ARRAY(type, name, count) type name[count]
#define SHENMUE_PLAYER_NOEXCEPT

namespace shenmue {
namespace s2 {

struct NativePlayerStats {
    std::uint32_t savedFlags;
    std::uint32_t statFlags[4];
    std::uint32_t retained;
    std::int32_t cash;
    std::int32_t segaCoins;
    std::uint16_t alternateHealth, defaultHealth, reactionCameraScale, assistScale;
    std::uint32_t gameConfigurationFlags;
    std::uint16_t contextActionMode;
    std::uint8_t optionA, optionB, actionState;
};
typedef char NativePlayerStatsSizeCheck[sizeof(NativePlayerStats) == 0x34 ? 1 : -1];
typedef char PlayerCashOffsetCheck[offsetof(NativePlayerStats, cash) == 0x18 ? 1 : -1];
typedef char PlayerConfigurationOffsetCheck[offsetof(NativePlayerStats, gameConfigurationFlags) == 0x28 ? 1 : -1];
typedef char PlayerActionStateOffsetCheck[offsetof(NativePlayerStats, actionState) == 0x30 ? 1 : -1];
struct ArcadeStatistics {
    std::uint32_t highScore;
    std::uint32_t games;
    std::uint32_t time;
};
typedef char ArcadeStatisticsSizeCheck[sizeof(ArcadeStatistics) == 12 ? 1 : -1];
extern NativePlayerStats g_nativePlayerStats;
bool vfCheckSkillFlag(shen_name flag);
std::int32_t GetPlayerStats(std::int32_t index);
void SetPlayerStat(std::int32_t index, std::uint32_t value);
extern std::int32_t g_transferredYen;
extern std::uint8_t g_fightActive, g_fightUiActive;
extern SHENMUE_PLAYER_ARRAY(std::uint32_t, g_minigameScores, 26);
std::uint32_t GetSavedMinigameScore(std::uint32_t index) SHENMUE_PLAYER_NOEXCEPT;
void SetSavedMinigameScore(std::uint32_t index, std::uint32_t score) SHENMUE_PLAYER_NOEXCEPT;
extern SHENMUE_PLAYER_ARRAY(std::uint8_t, g_playerRetainedResetWords, 16);
extern SHENMUE_PLAYER_ARRAY(std::int16_t, g_playerRetainedResetStorage, 512);
extern std::int16_t g_playerResetCounter;
extern ArcadeStatistics g_arcadeStatistics[4];
extern std::int16_t g_playerSaveSelections[3];
extern std::uint16_t g_playerSelectionCounter;
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
extern std::uint8_t g_scenarioTalkOccurrences[512];
#endif
void RecordScenarioTalkGroup(std::int32_t index);
void RecordRecentScenarioTalk(std::int32_t index);
void RecordScenarioTalkOccurrence(std::uint16_t index);
#endif
extern std::uint32_t g_savedFrameCounter[2];
extern std::uint8_t g_retainedPlayerFlags[2];
extern std::uint32_t g_qronSceneChange[7];
extern std::uint8_t g_vfMotnNibbles[16];
extern float g_gameProgress;
extern std::uint32_t g_currentGameFlags, g_completedGameCount;
extern std::uint32_t g_mgOtoshidamaFlag;
void SetMGOTOSIDAMA(std::int32_t bit, std::int32_t enabled);
std::uint32_t GetMGOTOSIDAMA();
void ResetNativePlayerStats();
void ResetPlayerSaveSelections();
void ResetRetainedBattleState();
void ResetSavedFrameCounter();
void ResetRetainedPlayerFlags();
void ResetQronSceneChange();
void vfMotnNibbleSet(std::uint8_t code, std::int32_t value);
void SetGameCompletionState(float progress, std::uint32_t flags, std::uint32_t completed);

struct CombatStatistics {
    SHENMUE_PLAYER_ARRAY(std::byte, retainedPrefix, 0x168);
    std::int16_t sentinel;
    SHENMUE_PLAYER_ARRAY(std::byte, retainedCounters, 0x262);
    std::int32_t stepElapsedSeconds;
    SHENMUE_PLAYER_ARRAY(std::byte, retainedTail, 0x3fc);
    SHENMUE_PLAYER_ARRAY(std::uint8_t, scenarioTalkOccurrences, 512);
    SHENMUE_PLAYER_ARRAY(std::byte, retainedBattleHead, 0x1d8);
    SHENMUE_PLAYER_ARRAY(std::uint16_t, performedMoves, 128);
    SHENMUE_PLAYER_ARRAY(std::uint16_t, receivedMoves, 128);
    SHENMUE_PLAYER_ARRAY(std::uint32_t, vfBattleBestTimes, 32);
    SHENMUE_PLAYER_ARRAY(std::uint8_t, vfBattleResults, 32);
    std::uint16_t streak;
    SHENMUE_PLAYER_ARRAY(std::byte, retainedBattleTail, 0x90);
    std::uint16_t memoOpenCount;
    SHENMUE_PLAYER_ARRAY(std::byte, retainedTailEnd, 0x128);
};
typedef char CombatStatisticsSizeCheck[sizeof(CombatStatistics) == 0x1000 ? 1 : -1];
typedef char CombatStatisticsSentinelOffsetCheck[offsetof(CombatStatistics, sentinel) == 0x168 ? 1 : -1];
typedef char CombatStatisticsMemoOpenCountOffsetCheck[offsetof(CombatStatistics, memoOpenCount) == 0xed6 ? 1 : -1];
typedef char CombatStatisticsTalkOffsetCheck[offsetof(CombatStatistics, scenarioTalkOccurrences) == 0x7cc ? 1 : -1];
typedef char CombatStatisticsMoveOffsetCheck[offsetof(CombatStatistics, performedMoves) == 0xba4 && offsetof(CombatStatistics, receivedMoves) == 0xca4 ? 1 : -1];
typedef char CombatStatisticsStreakOffsetCheck[offsetof(CombatStatistics, streak) == 0xe44 ? 1 : -1];
typedef char CombatStatisticsBattleOffsetCheck[offsetof(CombatStatistics, vfBattleBestTimes) == 0xda4 && offsetof(CombatStatistics, vfBattleResults) == 0xe24 ? 1 : -1];
typedef char CombatStatisticsStepElapsedOffsetCheck[offsetof(CombatStatistics, stepElapsedSeconds) == 0x3cc ? 1 : -1];
extern CombatStatistics g_combatStatistics;
void InitializeCombatStatistics(CombatStatistics *statistics);
struct StepDebugTiming {
    std::uint32_t stepElapsedFrames;
    std::uint32_t stepDebugFrames;
    std::int32_t stepElapsedSeconds;
    std::uint32_t stepRangeElapsedFrames;
};
struct StepDebugRange {
    std::int32_t previousStoryStep;
    std::int32_t stepRangeStart;
    std::int32_t stepRangeEnd;
};
typedef char StepDebugTimingSizeCheck[sizeof(StepDebugTiming) == 0x10 ? 1 : -1];
typedef char StepDebugRangeSizeCheck[sizeof(StepDebugRange) == 0xc ? 1 : -1];
extern StepDebugTiming g_stepDebugTiming;
extern StepDebugRange g_stepDebugRange;
#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t GetStepCounterSlot(std::int32_t step);
#else
std::int32_t GetStepCounterSlot();
#endif
void ResetStepTiming(std::int32_t step);

} // namespace s2
} // namespace shenmue

#undef SHENMUE_PLAYER_ARRAY
#undef SHENMUE_PLAYER_NOEXCEPT

#endif
