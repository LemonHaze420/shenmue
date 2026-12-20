#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/npc_data_dc.hpp"

namespace shenmue {
namespace s2 {

struct NpcGlobalBranchTrigger {
    shen_name owner;
    std::uint32_t packedCondition, target, parameter;
};

extern NpcGlobalBranchTrigger npcGlobalBranchTriggers[16];
extern std::uint32_t npcPresentedTime, npcSimDeltaTime, npcSpecialMotionEpoch;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
extern std::uint32_t npcSpecialMotionFarCount;
#endif
extern std::int32_t npcScheduleSimulationActive, npcSimulationSinglePass, npcSimulationTime, npcSimulationStop;
extern float npcEndOfDayWeatherForecast;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
extern const std::int8_t npcOpcodeSizeDwords[56];
#else
extern const std::int8_t npcOpcodeSizeDwords[59];
#endif

inline std::int32_t NpcTimedCommandTime(const std::byte *command) {
    const std::uint32_t packed = *reinterpret_cast<const std::uint32_t *>(command + 4);
    const std::int32_t hour = (packed & 0xff00U) >> 8;
    return (hour * 3600 + (packed & 0xffU) * 60) * 2;
}

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::uint32_t GetNpcAreaRouteStoreCount();
#endif
NpcRouteSpline *GetNpcScriptRouteTable();
std::int32_t NpcRouteConditionsChanged(NpcRouteLiveEntry *entry);
void RebuildNpcRouteContextAfterReload(NpcRouteStateContextPrefix *context, std::int32_t slotFlags, float offset);
void SetNpcRouteSceneRotation(NpcRouteStateContextPrefix *context, shen_name name, const Vector3i *rotation);
void SetNpcRouteMoveFlags(NpcRouteStateContextPrefix *context, shen_name name, std::uint32_t flags);
std::int32_t InitializeNpcAreaMovement(shen_name name, NpcRouteStateContextPrefix *context, std::int32_t current, std::int32_t next);
void SetNpcRouteFollowing(NpcRouteStateContextPrefix *context, shen_name name, shen_name other, float distance);
void SetNpcScheduleSeedName(shen_name value, shen_name expected, std::int32_t index);
std::int32_t ComputeNpcAreaPointYaw(const NpcRouteSpline *routes, std::int32_t point);
std::int32_t StopNpcAreaRoute(NpcRouteLiveEntry *entry);
void InitializeNpcRouteEntries(std::byte **records, NpcRouteSpline *routes, std::int32_t reload);
const std::byte *FindNextNpcTimedCommand(const std::byte *cursor);
std::int32_t EvaluateNpcBranchCondition(NpcRouteLiveEntry *entry, std::uint32_t condition, std::uint32_t expected, std::int32_t currentTime);
void ResetNpcDeferredBranches();
void ClearNpcDeferredBranches(NpcRouteLiveEntry *entry);
void UpdateNpcRouteQueryState(NpcRouteLiveEntry *entry, std::int32_t moving);
bool AdvanceNpcTimedCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime);
void BeginNpcScheduleWait(NpcRouteLiveEntry *entry, std::int32_t currentTime);
bool BindNpcStateCallback(NpcRouteLiveEntry *entry, std::int32_t (*callback)(NpcRouteLiveEntry *));
void SimulateNpcMoveCommand(NpcRouteLiveEntry *entry, std::int32_t words);
std::int32_t NpcRouteCompletionCallback(NpcRouteLiveEntry *entry);
std::int32_t NpcAreaCompletionCallback(NpcRouteLiveEntry *entry);
std::int32_t NpcTimedCompletionCallback(NpcRouteLiveEntry *entry);
std::int32_t NpcClipCompletionCallback(NpcRouteLiveEntry *entry);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t NpcFixedHeightNullsub(NpcRouteLiveEntry *);
std::int32_t NpcForcedHeightNullsub(NpcRouteLiveEntry *);
#else
std::int32_t NpcFixedHeightCompletionCallback(NpcRouteLiveEntry *entry);
#endif
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool SelectNpcScheduleBranch(NpcRouteLiveEntry *entry, std::int32_t index);
#else
bool SelectNpcScheduleBranch(NpcRouteLiveEntry *entry, std::int32_t index, std::int32_t mode = 1);
#endif

} // namespace s2
} // namespace shenmue

#endif
