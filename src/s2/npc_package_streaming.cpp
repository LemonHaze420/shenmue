#include "enhancements/misc_mods.hpp"
#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/npc_data_dc.hpp"
#include "s2/npc_area_route.hpp"
#include "s2/npc_schedule_dc.hpp"
#include "s2/character_dc.hpp"
#include "s2/event_character_model_dc.hpp"
#include "s2/pak_dc.hpp"
#include "s2/motion_work_dc.hpp"
#include "s2/motion_registry_dc.hpp"
#include "s2/map_control_dc.hpp"
#include "s2/scenario_dc.hpp"
#include "s2/hand_dc.hpp"
#include "s2/character_alpha_dc.hpp"
#include "s2/character_control_dc.hpp"
#include "s2/character_state_flags_dc.hpp"
#include "s2/model_dc.hpp"
#include "s2/model_image_component_dc.hpp"
#include "s2/party_companion.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#include "s2/face_controller_dc.hpp"
#include "s2/face_eye_control_dc.hpp"
#endif
#include "s2/math.hpp"
#include <cmath>
#include "platform/dc/sdk.hpp"
#include "platform/dc/am2_vector.hpp"
#define SHENMUE_NPC_NULL 0
#define SHENMUE_NPC_NOEXCEPT
#define SHENMUE_NPC_SIGNED(value) static_cast<std::int32_t>(value)
#include "s2/player_state_dc.hpp"
#include "s2/player_ground_state_dc.hpp"
#include "s2/door_control_dc.hpp"
#include "s2/camera_dc.hpp"
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#include "s2/field_depth_dc.hpp"
#endif
#include "s2/weather_dc.hpp"
#include "s2/date_time.hpp"
#include "s2/scenario_flags_dc.hpp"
#include "s2/motion_ground_dc.hpp"
#include "platform/dc/matrix.hpp"
#include "s2/qron_dc.hpp"
#include "s2/character_placement_dc.hpp"
#include "common/matrix_stack.hpp"
#include <cfloat>
#include <cstring>
#include "s2/file_loader_dc.hpp"
#include "s2/hlib.hpp"
#include "s2/startup_assets_dc.hpp"
#include <cstdio>
#include "s2/frame_dc.hpp"
#include "s2/load_title_dc.hpp"
#include "s2/scene_state_dc.hpp"
#include "s2/texture_dc.hpp"
#include "s2/field_collision_dc.hpp"
#include "s2/field_query_dc.hpp"
#define SHENMUE_NPC_EPSILON FLT_EPSILON
#include "s2/motion_node_dc.hpp"
#else
#include "enhancements/misc_mods.hpp"
#include "s2/npc_package.hpp"

#include "s2/archive_data.hpp"
#include "s2/character.hpp"
#include "s2/camera.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/door.hpp"
#include "s2/face.hpp"
#include "s2/field_collision.hpp"
#include "s2/frame_pacing.hpp"
#include "s2/game_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/hand.hpp"
#include "s2/legacy_draw.hpp"
#include "s2/load_title.hpp"
#include "s2/map_control.hpp"
#include "s2/math.hpp"
#include "s2/matrix_stack.hpp"
#include "s2/model_component.hpp"
#include "s2/pak.hpp"
#include "s2/motion_work.hpp"
#include "s2/motion_pose.hpp"
#include "s2/mt7.hpp"
#include "s2/npc_area_route.hpp"
#include "s2/player.hpp"
#include "s2/system_modules.hpp"
#include "s2/weather.hpp"
#include "s2/world_render.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#include "s2/npc_package_internal.hpp"
#endif

namespace shenmue {
namespace s2 {

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

using namespace npc_package_detail;

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)
namespace npc_package_detail {

std::int32_t npcLoadFromPak(shen_name name);
void ReleaseNpcTransitionHumanPackages();
std::int32_t npcLoadHuman(shen_name packageName, shen_name characterName, bool fromHumans);
void NpcRegistryTask_Callback(void *);
std::uint32_t ReadU32(const std::byte *source);
void npcSetupHumans();
void ReleaseNpcRouteStream(NpcRouteLiveEntry &entry, NpcRouteRuntimeRecord &runtime, bool clearPackageAlias);
void BeginNpcRouteStreamOut(NpcRouteLiveEntry &entry, NpcRouteRuntimeRecord &runtime);
bool IsInsideNpcNoSpawnRadius(const Vector3 &position, float radius);
bool RequestNpcStreamLoad(NpcRouteLiveEntry &entry);
std::int32_t MeasureNpcStreamCost(NpcRouteLiveEntry &entry, bool reload);
void UpdateNpcStreamFade(NpcRouteLiveEntry &entry);

} // namespace npc_package_detail

std::uint64_t IsNpcRouteLoadedOrVisible(shen_name character);
std::int32_t QueryNpcRouteLiveState(shen_name character);
bool CanNpcEnterScenario(shen_name character);
bool BeginNpcSpecialMotion(shen_name character);
bool EndNpcSpecialMotion(shen_name character);
bool RequestNpcSpecialMotionTarget(shen_name character, const Vector3 *target);
bool ResetNpcSpecialMotionTarget(shen_name character);
bool RequestNpcSpecialMotionLookTarget(shen_name character, const Vector3 *target);
bool ResetNpcSpecialMotionLookTarget(shen_name character);
bool QueryNpcSceneCheck(shen_name character);
std::uint64_t IsNpcSceneMotionPlaying(shen_name character);
std::uint64_t QueryNpcSceneMotionPlaying(shen_name character);
std::uint64_t QueryNpcCameraMotionProfile(shen_name character, std::uint8_t mask);
bool NpcWait();
std::int32_t npcGetPosFor(shen_name character, Vector3 *position);
NpcRouteLiveEntry *WarmStartNpcRoute(shen_name character);
std::int64_t EV_CheckWarmStartNpcRoute(shen_name character);
std::int64_t EV_ForceLoadNpc(shen_name character);
std::uint64_t EV_npcStreamOrLoadHuman(shen_name character);
void ResumeNpcMotionAfterUnlock(NpcRouteLiveEntry &entry);
std::int64_t EV_npcLockUnlock(shen_name character);
std::int64_t EV_npcFree(shen_name character);
void EVT_UTL_LoadNPCChara_Callback_1(void *);
void EVT_UTL_LoadNPCChara_Callback_2(void *taskData);
shen_name npcFindAreaPointOccupant(shen_name owner);
std::int64_t EV_ResetFreeTalkFlags();
std::uint64_t CountNpcLiveStreams();
std::uint64_t IsNpcLoadedOrVisible(shen_name character);
std::uint64_t SetNpcRouteControlHold(shen_name character, std::int32_t enabled);
std::int64_t EV_npcUnknownFunc(shen_name character);
std::int64_t EV_npcUpdateFlags(shen_name character);
std::uint32_t GetNpcScriptRouteCompletion(shen_name character);
std::int32_t npcReleaseUnusedStreams();
std::int32_t PrepareNpcAllFromArray();
std::uint64_t GetNpcNewLoadState();
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;

NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT;

void CoreNPCTask();
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void UpdateNpcStreamThrottle(std::int32_t forceForecast);
std::int32_t GetBtlStatus(Character *character);
void *vfmaGetTaskParam();
#endif

#if SHENMUE_DC_HOST
std::int32_t IsPlayerControlEnabled();
#else
bool IsPlayerControlEnabled();
#endif

Character *ctrlGetRootNode();

std::int32_t MeasureNpcStreamCost(NpcRouteLiveEntry *entry);

std::int32_t MeasureNpcReloadStreamCost(NpcRouteLiveEntry *entry);

std::int32_t RequestNpcStreamLoad(NpcRouteLiveEntry *entry);

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void BindNpcRouteCharacter(NpcRouteLiveEntry *entry);
#else
void BindNpcRouteCharacter(NpcRouteLiveEntry *entry, std::int32_t rebinding);
#endif

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void npcSetAlphaOnOff(Character *character, std::int32_t enabled);
#endif
std::int32_t BeginNpcRouteStreamOut(NpcRouteLiveEntry *entry, std::int32_t forced);

std::int32_t UpdateNpcStreamFade(NpcRouteLiveEntry *entry);

void ReleaseNpcRouteStream(NpcRouteLiveEntry *entry);

void UpdateStreamedNpcMotion(NpcRouteLiveEntry *entry);

std::int32_t NpcAreaCompletionCallback(NpcRouteLiveEntry *entry);

std::int32_t InterpretNpcAreaCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime);

std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;

NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT;

void SetNpcRouteScenePosition(NpcRouteStateContextPrefix *context, shen_name name, const Vector3 *position);

void TickNpcRouteSlices(std::int32_t currentTime);

void SetNpcSavedDateTimeFlag();

std::int32_t NpcAreaCompletionCallback(NpcRouteLiveEntry *entry);

std::int32_t InterpretNpcAreaCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime);

std::int32_t npcLoadHuman(shen_name packageName, shen_name characterName, std::uint32_t flags);

bool ResumeNpcTimedMotion(NpcRouteLiveEntry *entry);

void NpcRouteCollisionNullsub(void *);

std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;

NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT;

std::int32_t NpcAreaCompletionCallback(NpcRouteLiveEntry *entry);

std::int32_t InterpretNpcAreaCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime);

std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;

NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT;

void SetNpcRouteScenePosition(NpcRouteStateContextPrefix *context, shen_name name, const Vector3 *position);

void TickNpcRouteSlices(std::int32_t currentTime);

void SetNpcSavedDateTimeFlag();

std::int32_t NpcAreaCompletionCallback(NpcRouteLiveEntry *entry);

std::int32_t InterpretNpcAreaCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime);

std::int32_t npcLoadHuman(shen_name packageName, shen_name characterName, std::uint32_t flags);

bool ResumeNpcTimedMotion(NpcRouteLiveEntry *entry);

void NpcRouteCollisionNullsub(void *);

std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;

NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT;

std::int32_t NpcAreaCompletionCallback(NpcRouteLiveEntry *entry);

std::int32_t InterpretNpcAreaCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime);

std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;

NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT;

void SetNpcRouteScenePosition(NpcRouteStateContextPrefix *context, shen_name name, const Vector3 *position);

void TickNpcRouteSlices(std::int32_t currentTime);

void SetNpcSavedDateTimeFlag();

std::int32_t NpcAreaCompletionCallback(NpcRouteLiveEntry *entry);

std::int32_t InterpretNpcAreaCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime);

std::int32_t npcLoadHuman(shen_name packageName, shen_name characterName, std::uint32_t flags);

bool ResumeNpcTimedMotion(NpcRouteLiveEntry *entry);

void NpcRouteCollisionNullsub(void *);

std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;

NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT;

void SetNpcSavedDateTimeFlag();

std::int32_t NpcAreaCompletionCallback(NpcRouteLiveEntry *entry);

std::int32_t InterpretNpcAreaCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime);

std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;

NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT;

void SetNpcRouteScenePosition(NpcRouteStateContextPrefix *context, shen_name name, const Vector3 *position);

void TickNpcRouteSlices(std::int32_t currentTime);

std::int32_t NpcAreaCompletionCallback(NpcRouteLiveEntry *entry);

std::int32_t InterpretNpcAreaCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime);

std::int32_t npcLoadHuman(shen_name packageName, shen_name characterName, std::uint32_t flags);

bool ResumeNpcTimedMotion(NpcRouteLiveEntry *entry);

void NpcRouteCollisionNullsub(void *);

bool IsNpcRouteContextMoving(const NpcRouteStateContextPrefix *context);

void ResetNpcRouteContext(NpcRouteStateContextPrefix *context);

bool IsNpcRouteContextMoving(const NpcRouteStateContextPrefix *context);

std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;

NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT;

std::int32_t NpcAreaCompletionCallback(NpcRouteLiveEntry *entry);

std::int32_t InterpretNpcAreaCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime);

std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;

NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT;

void SetNpcRouteScenePosition(NpcRouteStateContextPrefix *context, shen_name name, const Vector3 *position);

bool IsInsideNpcNoSpawnRadius(const Vector3 *position, float radius);

void TickNpcRouteSlices(std::int32_t currentTime);

std::int32_t NpcAreaCompletionCallback(NpcRouteLiveEntry *entry);

std::int32_t InterpretNpcAreaCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime);

std::int32_t npcLoadHuman(shen_name packageName, shen_name characterName, std::uint32_t flags);

void SetNpcRouteMotionState(NpcRouteStateContextPrefix *context, shen_name name, std::int32_t operation);

void RestartNpcAreaRouteContext(Character *character, NpcRouteStateContextPrefix *context);

bool RequestNpcRouteMotion(Character *character, NpcRouteStateContextPrefix *context, std::int32_t explicitRequest);

void BindNpcRouteMotionWork(NpcRouteStateContextPrefix *context, shen_name name, MotionWork *work);

void BindNpcRouteAppliedMovement(NpcRouteStateContextPrefix *context, shen_name name);

bool ResumeNpcTimedMotion(NpcRouteLiveEntry *entry);

void NpcRouteCollisionNullsub(void *);

void ReleaseNpcTransitionHumanPackages();

std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;

NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT;

void ReleaseNpcTransitionHumanPackages();

bool IsOfThisVisibilityType(const Character *character, CharaVisibilityMode mode);

void EV_SetCharDisplay(Character *character, CharaVisibilityMode mode, std::int32_t enabled);

std::int32_t NpcAreaCompletionCallback(NpcRouteLiveEntry *entry);

std::int32_t InterpretNpcAreaCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime);

std::int32_t npcLoadHuman(shen_name packageName, shen_name characterName, std::uint32_t flags);

void SetNpcRouteMotionState(NpcRouteStateContextPrefix *context, shen_name name, std::int32_t operation);

void RestartNpcAreaRouteContext(Character *character, NpcRouteStateContextPrefix *context);

bool RequestNpcRouteMotion(Character *character, NpcRouteStateContextPrefix *context, std::int32_t explicitRequest);

void BindNpcRouteMotionWork(NpcRouteStateContextPrefix *context, shen_name name, MotionWork *work);

void BindNpcRouteAppliedMovement(NpcRouteStateContextPrefix *context, shen_name name);

bool ResumeNpcTimedMotion(NpcRouteLiveEntry *entry);

void NpcRouteCollisionNullsub(void *);

void SetNpcRouteScenePosition(NpcRouteStateContextPrefix *context, shen_name name, const Vector3 *position);

bool IsInsideNpcNoSpawnRadius(const Vector3 *position, float radius);

void TickNpcRouteSlices(std::int32_t currentTime);

std::int32_t TickNpcRouteStateContext(NpcRouteStateContextPrefix *state);

bool FindNpcIntersectionInScene(Vector3 &position, std::uint32_t moveFlags);

bool MoveForNpcInData(NpcRouteLiveEntry *entry, shen_name area, std::int32_t apply);

std::int32_t TickNpcRouteStair(Character *character, NpcRouteStateContextPrefix *context);

NpcAreaRouteState *GetNpcAreaPointRouteState(std::int32_t point);

shen_name GetNpcAreaPointOwnerName(std::int32_t point);

shen_name GetNpcAreaPointAreaName(std::int32_t point);

void ResumeNpcScheduleMotion(NpcRouteLiveEntry *entry);

const Vector3 *GetNpcAreaPointPosition(std::int32_t point);

std::uint32_t GetNpcAreaPointMoveFlags(std::int32_t point);

std::int32_t ResumeNpcRouteAfterSceneChange(shen_name name);

std::int32_t UpdateNpcSpecialRouteQueryState(NpcRouteLiveEntry *entry);

std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;

std::int32_t npcLoadHuman(shen_name packageName, shen_name characterName, std::uint32_t flags);

void SetNpcRouteMotionState(NpcRouteStateContextPrefix *context, shen_name name, std::int32_t operation);

bool ResumeNpcTimedMotion(NpcRouteLiveEntry *entry);

void NpcRouteCollisionNullsub(void *);

std::uint16_t RemapNpcMotionForRig(std::int32_t rig, std::uint16_t motion);

std::int32_t npcPositionQueryMode = 0;

std::int32_t UpdateNpcSpecialRouteQueryState(NpcRouteLiveEntry *entry);

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
static const std::uint16_t npcWalkingMotions[15] = {
    0xf03e, 0xf05e, 0xf07e, 0xf084, 0xf09e, 0xf0d1, 0xf060, 0xf086, 0xf084, 0xf078, 0xf058, 0xf084, 0xf084, 0xf0a4, 0xf0a6};
#else
static const std::uint16_t npcWalkingMotions[15] = {
#include "s2/npc_walking_motions.inc"
};
#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
static const std::uint16_t npcRunningMotions[15] = {
    0xf006, 0xf006, 0xf006, 0xf006, 0xf006, 0xf006, 0xf006, 0xf006, 0xf006, 0xf006, 0xf006, 0xf006, 0xf006, 0xf006, 0xf006};
#else
static const std::uint16_t npcRunningMotions[15] = {
#include "s2/npc_running_motions.inc"
};
#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
static const std::uint16_t npcSeatedMotions[6][3][3] = {0xe108, 0x803d, 0xe108, 0x803d, 0xe108, 0xe391, 0xe392, 0xe392, 0xe391, 0x8012, 0xe0f1, 0x8009, 0xe101,
    0xe101, 0xe101, 0x8024, 0xe0df, 0xe0f2, 0xe0e3, 0xe0e3, 0xe0e3, 0xe108, 0xe0f5, 0xe0f5, 0xe0e4, 0xe0e4, 0xe392, 0xe0e3, 0xe0e3, 0xe0e3, 0xe0f5, 0xe0f5,
    0xe0f5, 0xe0e4, 0xe0e4, 0xe0e4, 0xe0f7, 0xe107, 0xe108, 0xe392, 0xe391, 0xe392, 0xe107, 0xe0f7, 0xe107, 0xe101, 0xe101, 0xe0f2, 0xe0f0, 0xe0f0, 0xe0f0,
    0xe0f6, 0xe0f6, 0xe0f6};
#else
static const std::uint16_t npcSeatedMotions[6][3][3] = {0xe108, 0x8036, 0xe108, 0x8036, 0xe108, 0xe380, 0xe381, 0xe381, 0xe380, 0x800f, 0xe0f1, 0x8009, 0xe101,
    0xe101, 0xe101, 0x801f, 0xe0df, 0xe0f2, 0xe0e3, 0xe0e3, 0xe0e3, 0xe108, 0xe0f5, 0xe0f5, 0xe0e4, 0xe0e4, 0xe381, 0xe0e3, 0xe0e3, 0xe0e3, 0xe0f5, 0xe0f5,
    0xe0f5, 0xe0e4, 0xe0e4, 0xe0e4, 0xe0f7, 0xe107, 0xe108, 0xe381, 0xe380, 0xe381, 0xe107, 0xe0f7, 0xe107, 0xe101, 0xe101, 0xe0f2, 0xe0f0, 0xe0f0, 0xe0f0,
    0xe0f6, 0xe0f6, 0xe0f6};
#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
static const std::uint16_t npcLeaningMotions[6][3][3] = {0x8033, 0x8032, 0x802e, 0x8034, 0x802f, 0x8034, 0x8030, 0x8030, 0x8031, 0x8001, 0x8001, 0x8004, 0x8004,
    0x8004, 0x8003, 0x8003, 0x8002, 0x8002, 0x8034, 0x8034, 0x8034, 0x8031, 0x8031, 0x8031, 0x8030, 0x8030, 0x8030, 0x8034, 0x8034, 0x8034, 0x8031, 0x8031,
    0x8031, 0x8030, 0x8030, 0x8030, 0x8034, 0x8034, 0x8034, 0x8034, 0x8034, 0x8034, 0x8018, 0x8018, 0x8018, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003,
    0x8018, 0x8018, 0x8018};
#else
static const std::uint16_t npcLeaningMotions[6][3][3] = {0x802c, 0x802b, 0x8027, 0x802d, 0x8028, 0x802d, 0x8029, 0x8029, 0x802a, 0x8001, 0x8001, 0x8004, 0x8004,
    0x8004, 0x8003, 0x8003, 0x8002, 0x8002, 0x802d, 0x802d, 0x802d, 0x802a, 0x802a, 0x802a, 0x8029, 0x8029, 0x8029, 0x802d, 0x802d, 0x802d, 0x802a, 0x802a,
    0x802a, 0x8029, 0x8029, 0x8029, 0x802d, 0x802d, 0x802d, 0x802d, 0x802d, 0x802d, 0x8014, 0x8014, 0x8014, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003,
    0x8014, 0x8014, 0x8014};
#endif

std::int32_t npcLastHumanLoadResult;

void ResumeNpcScheduleMotion(NpcRouteLiveEntry *entry);

std::uint16_t ResolveNpcAreaAnimation(NpcAreaRouteState *state, NpcRouteLiveEntry *entry);

void ApplyNpcAreaMotion(NpcRouteLiveEntry *entry, std::uint16_t motion);

void NpcRouteCollisionNullsub(void *);

extern std::int32_t npcCloudyState;

std::uint16_t RemapNpcMotionForRig(std::int32_t rig, std::uint16_t motion);

std::int32_t TickNpcRouteStateContext(NpcRouteStateContextPrefix *context);

std::int32_t TickNpcAreaRouteState(NpcRouteLiveEntry *entry);

std::int32_t ResumeNpcRouteAfterSceneChange(shen_name name);

const Vector3 *GetNpcAreaPointPosition(std::int32_t point);

std::uint32_t GetNpcAreaPointMoveFlags(std::int32_t point);

bool InitializeNpcAreaRoute(NpcRouteLiveEntry *entry);

bool mtwkSetDrawOverrideData(MotionWork *work, const Matrix4x4 *frame);

void RestartNpcAreaRouteContext(Character *character, NpcRouteStateContextPrefix *context);

bool RequestNpcRouteMotion(Character *character, NpcRouteStateContextPrefix *context, std::int32_t explicitRequest);

std::int32_t TickNpcRouteStair(Character *character, NpcRouteStateContextPrefix *context);

std::uint16_t ResolveNpcAreaAnimation(NpcAreaRouteState *state, NpcRouteLiveEntry *entry);

void ApplyNpcAreaMotion(NpcRouteLiveEntry *entry, std::uint16_t motion);

extern DateTime npcCurrentDateTime;

extern std::uint32_t npcCurrentSeconds, npcRouteBuildCount;

extern std::int32_t npcCrowdPhase, npcReloadPassStarted;

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
extern std::int32_t npcWaitBypassActive, npcWaitSawLoadFailure;
extern std::uint32_t npcWaitFrames;
#endif

extern float npcStreamThrottle, npcStreamThrottleWithBias, npcHalfHourWeatherForecast;

extern Vector3 npcPlayerPosition;

Vector3 npcPlayerCenter = {};

float npcPlayerDisplacement = 0.0f, npcPlayerRadius = 0.0f, npcCurrentRain = 0.0f;

std::int32_t npcPlayerSearchRequested = 0, npcCloudyState = 0;

shen_name npcNearbyDoor;

void mtwkSetEnvironmentEnabled(MotionWork *work, std::uint32_t enabled);

void PrepareNpcAreaRoutes();

void DrawNpcTransitions();

std::uint32_t hasPendingNpcScheduleSeeds;

#if SHENMUE_IS_DC && SHENMUE_IS_S2
const std::byte *pendingNpcScheduleSeeds = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
DateTime npcSavedDateTime;
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t UpdateNpcViewVisibility(NpcRouteLiveEntry *entry);
NpcRouteLiveEntry *GetNpcRouteEntryByIndex(std::int32_t index);
shen_name npcFindAreaPointOccupant(shen_name owner);
std::int32_t AcquireNpcTimedMotionSlot(NpcRouteLiveEntry *entry);
std::int32_t IsNpcRegistryTaskActive() SHENMUE_NPC_NOEXCEPT;
std::uint32_t GetNpcNewLoadState() SHENMUE_NPC_NOEXCEPT;
CharacterDrawCallback mtwkAssignDrawCallback(Character *character, CharacterDrawCallback callback);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t SetNpcStreamLifecycleState(NpcRouteLiveEntry *entry, std::int32_t mode);
#endif
std::int32_t ReplaceNpcStateCallback(NpcRouteLiveEntry *entry, std::int32_t (*callback)(NpcRouteLiveEntry *));
bool npcExists(shen_name name);
bool IsNpcRouteMoving(shen_name name);
std::int32_t GetNpcRouteAvoidanceSide(shen_name name);
std::int32_t QueryNpcRouteLiveState(shen_name name);
bool QueryNpcSceneCheck(shen_name name);
std::int32_t AcquireNpcRuntimeEntryForScript(shen_name name, NpcRouteLiveEntry **result);
bool BeginNpcSpecialMotion(shen_name name);
std::int32_t BeginNpcFollowingMotion(shen_name name);
std::int32_t StopNpcFollowingMotion(shen_name name);
std::int32_t SetNpcSpecialRouteQueryPaused(shen_name name, std::int32_t enabled);
bool IsNpcSpecialTargetWithinRange(Character *character, const NpcRouteLiveEntry *entry);
bool CheckNpcSpecialMotionTarget(shen_name name, Character *character);
bool EndNpcSpecialMotion(shen_name name);
bool RequestNpcSpecialMotionTarget(shen_name name, const Vector3 *target);
bool ResetNpcSpecialMotionTarget(shen_name name);
bool RequestNpcSpecialMotionLookTarget(shen_name name, const Vector3 *target);
bool ResetNpcSpecialMotionLookTarget(shen_name name);
std::int32_t npcGetPosFor(shen_name name, Vector3 *position);
std::int32_t GetNpcRestingMotion(const Character *character);
std::uint16_t SelectNpcWalkingMotion(const Character *character);
std::uint16_t SelectNpcRunningMotion(const Character *character);
std::uint16_t SelectNpcStairDescendingMotion(Character *character);
std::uint16_t SelectNpcStairAlternateMotion(Character *character);
std::int32_t GetNpcProfileImageType(Character *character, std::int32_t age, std::int32_t sex, std::int32_t *type);
std::int32_t SelectNpcProfileMotion(Character *character, std::int32_t age, std::int32_t sex, std::int32_t profile);
std::int32_t SelectNpcLeaningProfileMotion(Character *character, std::int32_t age, std::int32_t sex, std::int32_t profile);
std::int32_t SelectNpcRecliningProfileMotion(Character *character, std::int32_t age, std::int32_t sex, std::int32_t profile);
std::int32_t GetNpcRunCapability(Character *character);
bool QueryNpcCameraMotionProfile(shen_name name, std::uint32_t flags);
bool IsNpcSceneMotionPlaying(shen_name name);
std::uint32_t EV_NPC_NewLoadSw(std::uint32_t state) SHENMUE_NPC_NOEXCEPT;
bool QueryNpcSceneMotionPlaying(shen_name name);
std::int32_t GetScenarioFollowEligibility(shen_name name);
std::uint32_t IsNpcRouteActive(shen_name name);
NpcRouteLiveEntry *WarmStartNpcRoute(shen_name name);
std::int32_t EV_CheckWarmStartNpcRoute(shen_name name);
std::int32_t PrepareNpcRouteReload(shen_name name);
std::int32_t IsNpcRouteReloadPrepared(shen_name name);
void ResumeNpcMotionAfterUnlock(NpcRouteLiveEntry *entry);
std::int32_t EV_npcLockUnlock(shen_name name);
std::int32_t EV_npcUpdateFlags(shen_name name);
std::int32_t EV_npcUnknownFunc(shen_name name);
std::uint32_t SetNpcRouteControlHold(shen_name name, std::int32_t enabled);
std::int32_t GetNpcScriptRouteCompletion(shen_name name);
void NpcRegistryTask_Callback(void *);
std::int32_t npcReleasePak(shen_name name);
std::int32_t EV_ResetFreeTalkFlags();
std::int32_t npcReleaseUnusedStreams();
std::int32_t PrepareNpcAllFromArray();
std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;
std::int32_t EV_ForceLoadNpc(shen_name name);
std::int32_t EV_npcStreamOrLoadHuman(shen_name name);
std::int32_t ReleaseNpcForRouteReload(shen_name name);
std::int32_t ReleaseNpcForRouteReloadAndStoreCount(shen_name name);
std::int32_t IsNpcRouteLoadedOrVisible(shen_name name) SHENMUE_NPC_NOEXCEPT;
std::int32_t EV_npcFree(shen_name name);
std::int32_t NpcWait() SHENMUE_NPC_NOEXCEPT;
std::int32_t CountNpcLiveStreams() SHENMUE_NPC_NOEXCEPT;
bool CanNpcEnterScenario(shen_name name);
void SaveNpcDateTime();
NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT;
bool SetNpcRouteYaw(shen_name name, std::int32_t yaw);
void PlaceNpcOutsideDoor(NpcRouteLiveEntry *entry);
void CoreNPCTask();
std::int32_t ReleaseNpcScriptRouteSlot(shen_name name);
std::int32_t CreateScriptNpcRouteSlot(shen_name name);
void ResetNpcEntryToAreaPoint(NpcRouteLiveEntry *entry);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::uint32_t GetNpcAreaPointAttachmentFlag(std::int32_t point);
#endif
std::int32_t MeasureNpcStreamCost(NpcRouteLiveEntry *entry);
std::int32_t MeasureNpcReloadStreamCost(NpcRouteLiveEntry *entry);
std::int32_t RequestNpcStreamLoad(NpcRouteLiveEntry *entry);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void BindNpcRouteCharacter(NpcRouteLiveEntry *entry);
#else
void BindNpcRouteCharacter(NpcRouteLiveEntry *entry, std::int32_t rebinding);
#endif
std::int32_t BeginNpcRouteStreamOut(NpcRouteLiveEntry *entry, std::int32_t forced);
std::int32_t UpdateNpcStreamFade(NpcRouteLiveEntry *entry);
void ReleaseNpcRouteStream(NpcRouteLiveEntry *entry);
void ComputeNpcTargetRotation(const Vector3 *position, const Vector3 *target, Vector3i *rotation);
std::int32_t TickNpcSpecialMotion(NpcRouteLiveEntry *entry);
void ReleaseNpcTimedMotion(NpcRouteLiveEntry *entry);
void UpdateStreamedNpcMotion(NpcRouteLiveEntry *entry);
void ApplyNpcCommandMotion(NpcRouteLiveEntry *entry, std::int32_t opcode);
std::int32_t QueueNpcMotionAttachment(NpcRouteLiveEntry *entry, std::uint16_t motion, std::int32_t flags, std::int32_t slot);
void ClearNpcMotionAttachment(NpcRouteLiveEntry *entry, std::int32_t slot);
void CaptureNpcMotionAttachmentFrame(NpcRouteLiveEntry *entry, NpcMotionAttachment *attachment);
void RequestNpcMotionAttachmentRegion(NpcRouteLiveEntry *entry, const NpcMotionAttachment *attachment, std::uint32_t region);
void EvaluateNpcMotionAttachments(NpcRouteLiveEntry *entry);
std::uint32_t SelectNpcRandomMotionAttachment(NpcRouteLiveEntry *entry);
void UpdateNpcMotionAttachments(NpcRouteLiveEntry *entry);
NpcRouteStateContextPrefix *FindNpcRouteStateContext(shen_name name);
std::int32_t BranchNpcIfWeekday(NpcRouteLiveEntry *entry);
std::int32_t BranchNpcIfWeekend(NpcRouteLiveEntry *entry);
void ClearNpcScheduleSeeds();
bool IsNpcScheduleSeedName(shen_name name);
void RestoreNpcScheduleSeedPayload(const void *payload);
#else
shen_name npcFindAreaPointOccupant(shen_name owner);
std::int64_t npcSetDoorAnswerMode(shen_name character, std::int32_t enabled);
std::uint64_t GetNpcNewLoadState();
std::int32_t QueryNpcRouteLiveState(shen_name character);
bool QueryNpcSceneCheck(shen_name character);
bool BeginNpcSpecialMotion(shen_name character);
bool EndNpcSpecialMotion(shen_name character);
bool RequestNpcSpecialMotionTarget(shen_name character, const Vector3 *target);
bool ResetNpcSpecialMotionTarget(shen_name character);
bool RequestNpcSpecialMotionLookTarget(shen_name character, const Vector3 *target);
bool ResetNpcSpecialMotionLookTarget(shen_name character);
std::int32_t npcGetPosFor(shen_name character, Vector3 *position);
std::int64_t MarkNpcRoutePartyControl(shen_name character);
std::int64_t ClearNpcRoutePartyControl(shen_name character);
std::uint64_t QueryNpcCameraMotionProfile(shen_name character, std::uint8_t mask);
void NpcRegistryTask_Nullsub(void *);
bool EnqueueNpcRegistryTask(std::uint8_t nextFunctionIndex);
bool PublishNpcRegistryTask();
bool npcIsNpcTaskActive();
std::uint64_t IsNpcSceneMotionPlaying(shen_name character);
std::uint64_t QueryNpcSceneMotionPlaying(shen_name character);
NpcRouteLiveEntry *WarmStartNpcRoute(shen_name character);
std::int64_t EV_CheckWarmStartNpcRoute(shen_name character);
std::int64_t npcWarmStartHumanRoute(shen_name character);
void ResumeNpcMotionAfterUnlock(NpcRouteLiveEntry &entry);
std::int64_t npcSetLock(shen_name character, std::int32_t preserveMotion);
std::int64_t EV_npcLockUnlock(shen_name character);
std::int64_t EV_ReleaseNpcLockPreservingMotion(shen_name character);
std::int64_t EV_npcUpdateFlags(shen_name character);
std::int64_t EV_npcUnknownFunc(shen_name character);
std::uint64_t SetNpcRouteControlHold(shen_name character, std::int32_t enabled);
std::uint32_t GetNpcScriptRouteCompletion(shen_name character);
std::int32_t SetNpcStreamLifecycleState(NpcRouteLiveEntry &entry, std::int32_t mode);
bool RequestNpcStreamOut(NpcRouteLiveEntry &entry, std::int32_t type);
bool CanRevealNpcStream(const NpcRouteLiveEntry &entry);
bool HasNpcRuntimeEntry(shen_name character);
std::int64_t EV_ResetFreeTalkFlags();
std::int64_t ResetNpcColdStreams();
std::uint64_t SetNpcColdResetMode(std::uint32_t mode);
std::int32_t npcReleaseUnusedStreams();
std::int32_t PrepareNpcAllFromArray();
void EV_ReconfigureNpcRoutesForStoryStep();
std::int64_t EV_ForceLoadNpc(shen_name character);
std::uint64_t EV_npcStreamOrLoadHuman(shen_name character);
std::uint64_t IsNpcRouteLoadedOrVisible(shen_name character);
std::int64_t EV_npcFree(shen_name character);
void EV_SetAreaNpcLoadContext(const shen_name *characters, HLib::Task *startupTask, bool visible, bool lowQualityHands);
void SetAreaNpcLowQualityHands(bool enabled);
void SetAreaNpcCharactersVisible(bool enabled);
void AssignAreaNpcLoadContext(const shen_name *characters, HLib::Task *startupTask);
void ResetConditionalNpcLoads();
std::uint32_t AreConditionalNpcLoadsPending();
HLib::Task *QueueConditionalNpcLoads(const ConditionalNpcLoadEntry *entries);
void AssignGenericNpcLoadContext(const shen_name *characters, HLib::Task *startupTask);
void SetGenericNpcLowQualityHands(bool enabled);
void ResetGenericEventNpcLoadState();
HLib::Task *Queue_EVT_UTL_LoadNPCChara(const shen_name *characters, HLib::Task *startupTask);
void ResetCompiledEventNpcLoadState();
HLib::Task *Queue_EVT_UTL_LoadNPCChara_3(const shen_name *characters, HLib::Task *startupTask);
void EVT_UTL_LoadNPCChara_Callback_1(void *);
void EnableAuthoredCharacterFlagsAndDisplay(shen_name character);
void EVT_UTL_LoadNPCChara_Callback_2(void *taskData);
std::uint32_t npcReleaseStreamsNearDoor(const Vector3 *point, float radius);
bool NpcWait();
void FreeNpcRegistryTask();
std::int32_t npcSetAreaName(shen_name area, const Vector3 *center, float radius, std::int32_t enabled);
std::uint64_t CountNpcLiveStreams();
std::uint64_t IsNpcLoadedOrVisible(shen_name character);
std::uint64_t IsNpcUsingHumansAfs(shen_name character);
std::int64_t EV_ForceLoadNpcFromHumans(shen_name character);
std::uint64_t EV_npcStreamOrLoadHumanFromHumans(shen_name character);
bool CanNpcEnterScenario(shen_name character);

namespace npc_package_detail {

std::int32_t npcLoadFromPak(shen_name name);
bool npcReleasePak(shen_name name);
bool npcReleaseReadyPak(shen_name name);
void ReleaseNpcTransitionHumanPackages();
void ReleaseReadyNpcTransitionHumanPackages();
bool IsNpcGloballyBlocked(const NpcRouteLiveEntry &entry);
std::int32_t npcLoadHuman(shen_name packageName, shen_name characterName, bool fromHumans);
void NpcRegistryTask_Callback(void *);
std::uint16_t ReadU16(const std::byte *source);
std::uint32_t ReadU32(const std::byte *source);
void ReleaseNativeNpcHumanPackages();
void FreeNativeNpcHumans();
bool AllocateNPCH();
void npcSetupHumans();
std::int16_t FindNpcHumanPackageIndex(shen_name name);
void ReleaseNpcRouteStream(NpcRouteLiveEntry &entry, NpcRouteRuntimeRecord &runtime, bool clearPackageAlias);
void BeginNpcRouteStreamOut(NpcRouteLiveEntry &entry, NpcRouteRuntimeRecord &runtime);
bool PublishExistingNpcCharacter(NpcRouteLiveEntry &entry, NpcRouteRuntimeRecord &runtime, Character *character);
bool EnsureNpcRouteStreamReady(NpcRouteLiveEntry &entry, NpcRouteRuntimeRecord &runtime);
float NpcDistanceXZ(const Vector3 &first, const Vector3 &second);
bool IsInsideNpcNoSpawnRadius(const Vector3 &position, float radius);
std::int32_t AdjustedNpcStreamTarget();
bool RequestNpcStreamLoad(NpcRouteLiveEntry &entry);
std::int32_t MeasureNpcStreamCost(NpcRouteLiveEntry &entry, bool reload);
void RankNpcStreamEntry(NpcRouteLiveEntry &entry, std::uint8_t &slotFlags, const Vector3 &cameraPosition);
void UpdateNpcStreamFade(NpcRouteLiveEntry &entry);
void EvaluateNpcMotionAttachments(NpcRouteLiveEntry &entry);
void UpdateNpcMotionAttachments(NpcRouteLiveEntry &entry);
bool CheckNpcCachedVisibility(NpcRouteLiveEntry &entry, const Vector3 &position, float radius);
void UpdateNpcFrameCulling(NpcRouteLiveEntry &entry);
std::int32_t FindConditionalNpcLoadSlot(shen_name name);
void ConditionalNpcLoadCheckCallback(void *data);
void ConditionalNpcLoadCallback(void *data);

} // namespace npc_package_detail
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
CharacterDrawCallback mtwkAssignDrawCallback(Character *character, CharacterDrawCallback callback) {
    if (character) {
        const CharacterDrawCallback previous = character->collisionCheck;
        character->collisionCheck = callback;
        return previous;
    }
    return 0;
}
#endif

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

std::uint64_t GetNpcNewLoadState() {
    return npcNewLoadState;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// @verified - p
std::uint64_t QueryNpcSceneMotionPlaying(shen_name character) {
    if (!npcRegistryTask.current)
        return 0;
    return IsNpcSceneMotionPlaying(character);
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

namespace npc_package_detail {

std::int32_t npcLoadFromPak(shen_name name) {
    if (!npcHumanIndex)
        return -1;
    const std::uint32_t *const names = reinterpret_cast<const std::uint32_t *>(npcHumanIndex + 4);
    for (std::int32_t index = 0; index < npcHumanCount; ++index)
        if (names[index] == name.name)
            return index;
    return -1;
}

bool npcReleasePak(shen_name name) {
    const std::int32_t index = npcLoadFromPak(name);
    if (index < 0)
        return false;
    NpcHumanPakSlot &slot = npcHumanSlots[index];
    if (slot.state == NpcHumanPakState::Empty || slot.state == NpcHumanPakState::Requested) {
        slot.state = NpcHumanPakState::Empty;
        return false;
    }
    if (slot.state != NpcHumanPakState::Ready && slot.state != NpcHumanPakState::Attached)
        return false;
    DestroyPakFileAFS(slot.pak);
    slot.pak = nullptr;
    slot.state = NpcHumanPakState::Empty;
    return true;
}

bool npcReleaseReadyPak(shen_name name) {
    const std::int32_t index = npcLoadFromPak(name);
    if (index < 0 || npcHumanSlots[index].state != NpcHumanPakState::Ready)
        return false;
    NpcHumanPakSlot &slot = npcHumanSlots[index];
    DestroyPakFileAFS(slot.pak);
    slot.pak = nullptr;
    slot.state = NpcHumanPakState::Empty;
    return true;
}

void ReleaseNpcTransitionHumanPackages() {
    for (NpcRouteResetGroupHeader *group = npcRouteResetGroup; group->area.name;) {
        NpcRouteResetEntry *entry = reinterpret_cast<NpcRouteResetEntry *>(group + 1);
        for (; entry->character.name; ++entry) {
            if (group->area.name != npcLoadedArea.name)
                continue;
            npcReleasePak(entry->character);
            entry->nodeOffset = 0;
        }
        group = reinterpret_cast<NpcRouteResetGroupHeader *>(reinterpret_cast<std::byte *>(entry) + 4);
    }
    for (NpcTransitionRuntimeSlot &slot : npcTransitionRuntimeSlots) {
        if (!slot.character.name)
            continue;
        npcReleasePak(slot.character);
        slot.node = nullptr;
    }
}

void ReleaseReadyNpcTransitionHumanPackages() {
    for (NpcRouteResetGroupHeader *group = npcRouteResetGroup; group->area.name;) {
        NpcRouteResetEntry *entry = reinterpret_cast<NpcRouteResetEntry *>(group + 1);
        for (; entry->character.name; ++entry) {
            if (group->area.name == npcLoadedArea.name && npcReleaseReadyPak(entry->character))
                entry->nodeOffset = 0;
        }
        group = reinterpret_cast<NpcRouteResetGroupHeader *>(reinterpret_cast<std::byte *>(entry) + 4);
    }
    for (NpcTransitionRuntimeSlot &slot : npcTransitionRuntimeSlots) {
        if (slot.character.name && npcReleaseReadyPak(slot.character))
            slot.node = nullptr;
    }
}

bool IsNpcGloballyBlocked(const NpcRouteLiveEntry &entry) {
    if (entry.stateContext.flags & 1U) {
        if ((entry.stateContext.flags & 0x300U) || (entry.stateContext.routeFlags & 0x10U))
            return false;
        if (!(entry.flags & 0x4000000U))
            return true;
    }
    return (static_cast<std::uint8_t>(entry.recordBase[0x0b]) & 0x10U) != 0;
}

std::int32_t npcLoadHuman(shen_name packageName, shen_name characterName, bool fromHumans) {
    if (!npcHumanSlots)
        return 0;
    const std::int32_t index = npcLoadFromPak(packageName);
    if (index < 0)
        return -1;
    NpcHumanPakSlot &slot = npcHumanSlots[index];
    if (slot.state == NpcHumanPakState::Attached)
        return 1;
    if (slot.state == NpcHumanPakState::Ready) {
        const std::int32_t readiness = GetPakReadiness(slot.pak);
        if (readiness < 0) {
            npcReleasePak(packageName);
            return -6;
        }
        if (!readiness)
            return 0;
        MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
        Character *const character = scenFindChara(control ? control->scenarioTask : nullptr, characterName);
        if (!character) {
            npcReleasePak(packageName);
            return -5;
        }
        char filename[9] = {};
        std::memcpy(filename, &characterName.name, 4);
        std::memcpy(filename + 4, ".bin", 5);
        AttachScenarioFreeTalkCharacter(character, FileLoaderView(slot.pak, filename, HAND_BANK_EXTENSION));
        slot.state = NpcHumanPakState::Attached;
        return 1;
    }
    if (slot.state == NpcHumanPakState::Empty)
        slot.state = NpcHumanPakState::Requested;
    if (slot.state != NpcHumanPakState::Requested)
        return -8;
    if (PakLoadWait())
        return 0;
    const std::uint32_t *const names = reinterpret_cast<const std::uint32_t *>(npcHumanIndex + 4);
    const std::int32_t requested = static_cast<std::int32_t>(names[index + npcHumanCount] + 3096U);
    if (!requested) {
        slot.state = NpcHumanPakState::Empty;
        return -2;
    }
    const std::uint64_t size = static_cast<std::uint64_t>(static_cast<std::int64_t>(requested));
    std::uint64_t totalFree;
    std::uint64_t fragmentation;
    HLib::TryGetFreeHeapStats(&totalFree, &fragmentation);
    if (size > totalFree) {
        slot.state = NpcHumanPakState::Empty;
        return -4;
    }
    if (!npcHumansInUse || !npcHasCachedPak) {
        HLib::AnalyzeFreeHeap(&totalFree, &npcLargestDynamicBlock, &fragmentation);
        npcLargestDynamicBlock = npcLargestDynamicBlock > 65536U ? npcLargestDynamicBlock - 65536U : 0;
        if (totalFree < 3862528U)
            npcLargestDynamicBlock = 0;
        HLib::AnalyzeFreeList(&totalFree, &npcLargestSceneBlock, &fragmentation);
        npcLargestSceneBlock = npcLargestSceneBlock > 65536U ? npcLargestSceneBlock - 65536U : 0;
        if (totalFree < 1572864U)
            npcLargestSceneBlock = 0;
        npcHasCachedPak = true;
    }
    if (size > npcLargestDynamicBlock || size > npcLargestSceneBlock) {
        slot.state = NpcHumanPakState::Empty;
        return -3;
    }
    slot.pak = RequestPakFromAfs(npcHumansAfs, index * 2, static_cast<std::int16_t>(index * 2 + 1), fromHumans ? 1U : 0U);
    if (slot.pak) {
        slot.state = NpcHumanPakState::Ready;
        npcHasCachedPak = false;
    }
    return 0;
}
void NpcRegistryTask_Callback(void *) {
    if (HLib::GetCurrentTask() != npcRegistryTask.current) {
        HLib::DestroyCurrentTask();
        return;
    }
    npcHumansInUse = 1;
    npcHasCachedPak = false;
    TickNpcRouteLiveEntries();
    DrawNpcTransitions();
    npcHumansInUse = 0;
}

std::uint16_t ReadU16(const std::byte *source) {
    std::uint16_t value{};
    std::memcpy(&value, source, sizeof(value));
    return value;
}

std::uint32_t ReadU32(const std::byte *source) {
    std::uint32_t value{};
    std::memcpy(&value, source, sizeof(value));
    return value;
}

void ReleaseNativeNpcHumanPackages() {
    if (npcHumanIndex && npcHumanSlots) {
        const std::uint32_t *const names = reinterpret_cast<const std::uint32_t *>(npcHumanIndex + 4);
        for (std::int32_t index = 0; index < npcHumanCount; ++index)
            npcReleasePak(shen_name{names[index]});
    }
    npcHasCachedPak = false;
}

void FreeNativeNpcHumans() {
    ReleaseNativeNpcHumanPackages();
    HLib::FreeTaskData(npcHumanSlots);
    HLib::FreeTaskData(npcHumanIndex);
    npcHumanSlots = nullptr;
    npcHumanIndex = nullptr;
    npcHumanCount = 0;
    npcHasCachedPak = false;
}

// Native AllocateNPCH (npcInitData): HUMANS.idx and one pack slot per human, kept for the act.
bool AllocateNPCH() {
    char directory[32];
    std::snprintf(directory, sizeof(directory), "scene/%02d/npc", g_loadedActNumber);
    std::uint32_t indexSize = 0;
    void *indexData = LoadLegacySceneFile(directory, "HUMANS.idx", NPC_HUMAN_INDEX_MEMORY, &indexSize);
    if (!indexData)
        return false;
    npcHumanIndex = static_cast<std::byte *>(indexData);
    if (indexSize < 4) {
        FreeNativeNpcHumans();
        return false;
    }
    npcHumanCount = static_cast<std::int32_t>(ReadU32(npcHumanIndex));
    if (npcHumanCount <= 0 || 4ULL + static_cast<std::uint64_t>(npcHumanCount) * 8U > indexSize) {
        FreeNativeNpcHumans();
        return false;
    }
    npcHumanSlots = static_cast<NpcHumanPakSlot *>(HLib::AllocateTaskData(sizeof(NpcHumanPakSlot) * npcHumanCount, NPC_HUMAN_SLOT_MEMORY));
    if (!npcHumanSlots) {
        FreeNativeNpcHumans();
        return false;
    }
    HLib::SetTaskDataMotionFlag(npcHumanIndex);
    HLib::SetTaskDataMotionFlag(npcHumanSlots);
    for (std::int32_t index = 0; index < npcHumanCount; ++index) {
        npcHumanSlots[index].state = NpcHumanPakState::Empty;
        npcHumanSlots[index].pak = nullptr;
    }
    return true;
}

// Native npcSetupHumans (npc_Callback_Enqueue): each map mounts HUMANS.afs and empties every pack slot.
void npcSetupHumans() {
    if (!npcHumanSlots)
        return;
    char directory[32];
    std::snprintf(directory, sizeof(directory), "scene/%02d/npc", g_actNumber);
    npcHumansAfs = MountPakAfs(directory, "HUMANS.afs");
    SetupPakSpace(1024);
    for (std::int32_t index = 0; index < npcHumanCount; ++index) {
        npcHumanSlots[index].state = NpcHumanPakState::Empty;
        npcHumanSlots[index].pak = nullptr;
    }
}

std::int16_t FindNpcHumanPackageIndex(shen_name name) {
    for (std::size_t index = 0; index < npcSchedule.humanPackages.size(); ++index) {
        if (npcSchedule.humanPackages[index].name != name.name)
            continue;
        if (index > static_cast<std::size_t>((std::numeric_limits<std::int16_t>::max)())) {
            return -1;
        }
        return static_cast<std::int16_t>(index);
    }
    return -1;
}

void ReleaseNpcRouteStream(NpcRouteLiveEntry &entry, NpcRouteRuntimeRecord &runtime, bool clearPackageAlias) {
    npcReleasePak(ReadNpcLiveField<shen_name>(entry, npcLoadHumanNameOffset));
    npcActiveStreamCost -= entry.streamCost;
    if (entry.flags & 0x10U) {
        entry.liveState = entry.previousLiveState;
        entry.flags &= ~0x00004010U;
        entry.specialMotionPhase = 0;
    }
    entry.flags &= ~0xa2000017U;
    entry.node = nullptr;
    entry.motionWork = nullptr;
    if (entry.flags & 0x400U)
        static_cast<NpcTimedMotionSlot *>(entry.timedMotionHandle)->character = nullptr;
    npcSlotFlags[entry.poolIndex] &= ~1U;
    entry.streamRouteChangeKind = 0;
    entry.field335 = 0;
    if (entry.stateContext.flags & 0x101U) {
        entry.stateContext.flags &= 0xff9efbffU;
        entry.stateContext.motionWork = nullptr;
    }
    entry.loadHumanResult = 8;
    runtime.character = nullptr;
    runtime.packageAlias = {};
    runtime.streamState = NpcHumanStreamState::Inactive;
    if (clearPackageAlias) {
        const shen_name noAlias{};
        WriteNpcLiveField(entry, npcLoadHumanNameOffset, noAlias);
    }
}

void BeginNpcRouteStreamOut(NpcRouteLiveEntry &entry, NpcRouteRuntimeRecord &runtime) {
    if (runtime.streamState == NpcHumanStreamState::Inactive && !runtime.character && !entry.node) {
        return;
    }
    entry.flags &= ~NRSF_Live;
    entry.flags |= NRSF_FadeOut;
    runtime.streamState = NpcHumanStreamState::ReleasePending;
}

bool PublishExistingNpcCharacter(NpcRouteLiveEntry &entry, NpcRouteRuntimeRecord &runtime, Character *character) {
    if (!character)
        return false;
    MotionWork *const motionWork =
#if SHENMUE_IS_DC
charFindMotionwork
#else
FindMotionWork
#endif
(character);
    if (!motionWork)
        return false;
    const std::uint32_t streamFlags = entry.flags;
    entry.node = character;
    entry.motionWork = motionWork;
    runtime.character = character;
    runtime.streamState = NpcHumanStreamState::Live;
    entry.flags &= ~(NRSF_Requested | NRSF_FadeOut | NRSF_StartHidden);
    entry.flags |= NRSF_Live;
    npcSlotFlags[entry.poolIndex] |= 1U;
    entry.streamRouteChangeKind = 0;
    entry.streamRadius = 0.30000001f;
    InitializeStreamedNpcRoute(entry);
    // HandleCharaStates -> UpdateStreamedNpcMotion publishes the MTWK update bit;
    // StreamNpcCharacters then applies its two explicit hidden-entry gates.
    motionWork->runtime.callbackFlags |= 1U;
    SetFaceFlagsForChara_0(character, (streamFlags & (NRSF_AbstractActive | NRSF_StartHidden)) != NRSF_StartHidden);
    if (entry.name.name == SHEN_NAME(SIN_)) {
        SetLowQualityHands(character);
        SetCharacterHandRegionEnabled(character, 0, true, 1);
        SetCharacterHandRegionEnabled(character, 1, true, 1);
        SetCharacterType(character, CharacterTypeStencilShadow);
    }
    const bool startHidden = (streamFlags & (NRSF_AbstractActive | NRSF_ForceHidden)) == 0 && (streamFlags & NRSF_StartHidden) != 0;
    if ((streamFlags & NRSF_ForceHidden) != 0 || startHidden) {
        character->renderFlags &= ~CRF_All;
        if (CharacterControlModel *const control = FindCharacterControlModel(character)) {
            control->flags &= ~CCMF_VoxelSweep;
        }
        if (startHidden)
            entry.flags |= NRSF_LoadedHidden;
    }
    const std::int8_t loaded = 1;
    WriteNpcLiveField(entry, npcLoadHumanResultOffset, loaded);
    BindNpcRouteCharacter(entry.name, character);
    return true;
}

bool EnsureNpcRouteStreamReady(NpcRouteLiveEntry &entry, NpcRouteRuntimeRecord &runtime) {
    const shen_name alias = ReadNpcLiveField<shen_name>(entry, npcLoadHumanNameOffset);
    runtime.packageAlias = alias;
    const std::int32_t result = npcLoadHuman(alias, entry.name, (entry.flags & NRSF_UseHumansAfs) != 0);
    npcLastHumanLoadResult = result;
    WriteNpcLiveField(entry, npcLoadHumanResultOffset, static_cast<std::int8_t>(result));
    if (!result) {
        runtime.streamState = NpcHumanStreamState::Requested;
        return false;
    }
    entry.streamRouteChangeKind = 0;
    if (result < 0) {
        runtime.streamState = NpcHumanStreamState::Missing;
        return false;
    }
    return PublishExistingNpcCharacter(entry, runtime, ctrlGetScenarioChara(entry.name));
}

float NpcDistanceXZ(const Vector3 &first, const Vector3 &second) {
    const float x = first.x - second.x;
    const float z = first.z - second.z;
    return std::sqrt(x * x + z * z);
}

bool IsInsideNpcNoSpawnRadius(const Vector3 &position, float radius) {
    std::int32_t remaining = npcRegistryTask.areaCount;
    for (const NpcNoSpawnArea &area : npcRegistryTask.areas) {
        if (!remaining || !area.name.name)
            break;
        if (area.radius + radius > NpcDistanceXZ(area.center, position))
            return true;
        --remaining;
    }
    return false;
}

std::int32_t AdjustedNpcStreamTarget() {
    std::int32_t target = npcPoolTarget;
#if SHENMUE_MODS_ENABLED && SHENMUE_ENHANCEMENT_MISC_MODS_DRAW_DISTANCE
    if (mods::Enabled(mods::Id::DrawDistance))
        target = std::max(target, 100);
#endif
    if (npcPoolMinimum != -1 && npcPoolMinimum <= target)
        return std::max(npcPoolMinimum, target - static_cast<std::int32_t>(static_cast<float>(target) * npcCrowdDensityScale * 0.5f));
    return target;
}

bool RequestNpcStreamLoad(NpcRouteLiveEntry &entry) {
    NpcRouteRuntimeRecord &runtime = *GetNpcRuntimeRecord(entry);
    npcLastHumanLoadResult = 0;
    if (!entry.streamRouteChangeKind && (entry.flags & 2U)) {
        npcLastHumanLoadResult = 1;
        return true;
    }
    if (!entry.streamRouteChangeKind && (entry.flags & 4U)) {
        entry.streamRouteChangeKind = 0;
        entry.field335 = 0;
        entry.flags = (entry.flags & ~0x1006U) | 2U;
        runtime.streamState = NpcHumanStreamState::Live;
        if (!(entry.flags & 0x80000000U))
            npcSetAlphaOnOff(entry.node, true);
        npcLastHumanLoadResult = 1;
        return true;
    }
    if (!entry.streamRouteChangeKind) {
        if (!npcNewLoadState && (entry.flags & 0x1000U)) {
            entry.flags &= ~1U;
            return true;
        }
        if (AdjustedNpcStreamTarget() <= npcActiveStreamCost && !(entry.flags & 8U))
            return true;
        entry.flags |= 1U;
        entry.field342 = 0;
        npcActiveStreamCost += entry.streamCost;
        entry.streamRouteChangeKind = 1;
    }
    if (entry.streamRouteChangeKind != 1)
        return false;
    if (EnsureNpcRouteStreamReady(entry, runtime))
        return true;
    if (runtime.streamState == NpcHumanStreamState::Missing) {
        entry.streamRouteChangeKind = 0;
        entry.flags &= ~1U;
        npcActiveStreamCost -= entry.streamCost;
        npcWaitSawLoadFailure = true;
    }
    return false;
}

std::int32_t MeasureNpcStreamCost(NpcRouteLiveEntry &entry, bool reload) {
    if (entry.flags & (reload ? 3U : 7U))
        return entry.streamCost;
    if ((entry.flags & 0x20800028U) || (!npcColdResetMode && IsNpcGloballyBlocked(entry)))
        return 0;
    Vector3 floor = entry.localPosition;
    if (entry.flags & 0x2000U)
        entry.localPosition.y = entry.forcedY;
    else if (!FindNpcIntersectionInScene(floor, entry.packedMoveFlags) && !(entry.flags & 0x1000000U))
        return 0;
    if (reload) {
        if ((entry.stateContext.flags & 1U) && IsInsideNpcNoSpawnRadius(entry.localPosition, 0.40000001f))
            return 0;
        std::int8_t countdown = static_cast<std::int8_t>(entry.streamingCountdown);
        if (countdown) {
            --countdown;
            entry.streamingCountdown = static_cast<std::uint16_t>((entry.streamingCountdown & 0xff00U) | static_cast<std::uint8_t>(countdown));
            if (countdown > 0)
                return 0;
            entry.streamingCountdown &= 0xff00U;
        }
        entry.flags |= 0x1000U;
        RequestNpcStreamLoad(entry);
    }
    return entry.streamCost;
}

void RankNpcStreamEntry(NpcRouteLiveEntry &entry, std::uint8_t &slotFlags, const Vector3 &cameraPosition) {
    Vector3 position;
    if (std::abs(entry.localPosition.y) >= 0.00000011920929f)
        position = TransformNpcPoint(entry.localPosition);
    else
        position = {cameraPosition.x - entry.localPosition.x, cameraPosition.y - entry.localPosition.y, cameraPosition.z - entry.localPosition.z};
    position.z += 4.5f;
    const float first = std::sqrt(position.x * position.x + position.y * position.y + position.z * position.z);
    position.z += npcStreamThrottleWithBias;
    float distance = first + std::sqrt(position.x * position.x + position.y * position.y + position.z * position.z);
    if (distance >= 50.0f)
        slotFlags &= ~2U;
    else
        slotFlags |= 2U;
    if (entry.streamDistanceBias != 0.0f)
        distance = std::fmax(0.0f, distance - entry.streamDistanceBias);
    const float key = (entry.flags & 0x200U) ? 0.0f : distance + 0.0099999998f;
    NpcRouteLiveEntry *insertion = &entry;
    if (entry.previous) {
        if (entry.previous->streamSortKey <= key && entry.next) {
            for (NpcRouteLiveEntry *cursor = entry.next; cursor && cursor->streamSortKey < key; cursor = cursor->next)
                insertion = cursor;
        } else {
            for (NpcRouteLiveEntry *cursor = entry.previous; cursor && key < cursor->streamSortKey; cursor = cursor->previous)
                insertion = cursor;
        }
    } else {
        for (NpcRouteLiveEntry *cursor = entry.next; cursor && cursor->streamSortKey < key; cursor = cursor->next)
            insertion = cursor;
    }
    entry.streamSortKey = key;
    if (insertion == &entry || insertion->next == &entry)
        return;
    if (entry.previous)
        entry.previous->next = entry.next;
    else
        npcCrowdHead = entry.next;
    if (entry.next)
        entry.next->previous = entry.previous;
    entry.next = insertion->next;
    entry.previous = insertion;
    if (entry.next)
        entry.next->previous = &entry;
    insertion->next = &entry;
}

void UpdateNpcStreamFade(NpcRouteLiveEntry &entry) {
    if (!IsOfThisVisibilityType(entry.node, 5))
        entry.field335 = 15;
    if (!entry.field335) {
        npcSetAlphaOnOff(entry.node, false);
        ++entry.field335;
    } else if (entry.field335 == 15) {
        ReleaseNpcRouteStream(entry, *GetNpcRuntimeRecord(entry), false);
    } else if (std::abs(entry.node->alpha) >= 0.00000011920929f) {
        npcSetAlphaOnOff(entry.node, false);
    } else
        entry.field335 = 15;
}

void EvaluateNpcMotionAttachments(NpcRouteLiveEntry &entry) {
    for (NpcMotionAttachment &attachment : entry.motionAttachments) {
        if (!attachment.motion) {
            attachment.flags = 0;
            continue;
        }
        attachment.frame = -12.0f;
        for (std::uint32_t region = 1; region < 5; ++region) {
            if (!(attachment.flags & (1U << region)) || !mtwkSetRegionFlag(entry.motionWork, 72, 1, static_cast<MotionRegion>(region)) ||
                mtwkGetAnimationId(entry.motionWork, static_cast<MotionRegion>(region)) != attachment.motion)
                continue;
            attachment.frame = mtwkGetFrame(entry.motionWork, static_cast<MotionRegion>(region));
            if (mtwkSetRegionFlag(entry.motionWork, 68, 1, static_cast<MotionRegion>(region)))
                attachment.frame -= 12.0f;
            break;
        }
    }
    bool completed[3]{};
    for (std::uint32_t region = 1; region < 5; ++region) {
        std::int32_t selected = -1;
        for (std::int32_t slot = 0; slot < 3; ++slot) {
            const NpcMotionAttachment &attachment = entry.motionAttachments[slot];
            if (attachment.motion && !(attachment.flags & 0x40U) && (attachment.flags & (1U << region))) {
                selected = slot;
                break;
            }
        }
        if (selected == -1) {
            mtwkRequestRegionDetach(entry.motionWork, static_cast<MotionRegion>(region));
            continue;
        }
        const NpcMotionAttachment &attachment = entry.motionAttachments[selected];
        std::uint16_t active = mtwkGetAnimationId(entry.motionWork, static_cast<MotionRegion>(region));
        if (!mtwkSetRegionFlag(entry.motionWork, 72, 1, static_cast<MotionRegion>(region)))
            active = 0;
        const std::uint16_t queued = mtwkGetQueuedAnimationId(entry.motionWork, static_cast<MotionRegion>(region));
        if ((!active && !queued) || (active && active != attachment.motion) || (queued && queued != attachment.motion)) {
            const MotnSequence *const sequence = FindLoadedMotionSequence(attachment.motion);
            const float last = sequence ? static_cast<float>(sequence->frameCount) - 1.0f : -1.0f;
            if (last < 0.0f)
                continue;
            float frame = (attachment.frame + 12.0f) * mtwkGetSpeed(entry.motionWork, static_cast<MotionRegion>(region));
            if (attachment.flags & 0x20U) {
                while (frame > last)
                    frame -= last;
            } else
                frame = std::fmin(last, frame);
            mtwkRequestMotion(entry.motionWork, attachment.motion, static_cast<MotionRegion>(region));
            mtwkSetRegionEvalTime(entry.motionWork, frame, static_cast<MotionRegion>(region));
            mtwkSetRequestedRootMode(entry.motionWork, 1);
            mtwkSetFrameTime(entry.motionWork, 12, static_cast<MotionRegion>(region));
        } else if (!(attachment.flags & 0x20U) && mtwkSetRegionFlag(entry.motionWork, 65, 1, static_cast<MotionRegion>(region))) {
            mtwkRequestRegionDetach(entry.motionWork, static_cast<MotionRegion>(region));
            completed[selected] = true;
        }
    }
    for (std::int32_t slot = 0; slot < 3; ++slot)
        if (completed[slot])
            ClearNpcMotionAttachment(entry, slot);
}

void UpdateNpcMotionAttachments(NpcRouteLiveEntry &entry) {
    if (entry.controlFlags & 0x20U)
        return;
    if (!entry.node) {
        entry.idleCounter = 0;
        return;
    }
    if (mtwkSetExtraFlag(entry.motionWork, 60, 1))
        return;
    NpcMotionAttachment &first = entry.motionAttachments[0];
    if ((entry.controlFlags & 0x10U) || (entry.flags & 0x100000U))
        first.flags |= 0x40U;
    if (npcCrowdDensityScale >= 0.15f) {
        const std::uint16_t rain = RemapNpcMotionForRig(GetCharacterBoneId(entry.node), 0xe353);
        if ((first.motion && first.motion != rain) || (!first.motion && !(entry.flags & 0x10U)))
            SetNpcMotionAttachment(entry, rain, 40, 0);
    } else if (first.motion && !(entry.flags & 0x10U))
        ClearNpcMotionAttachment(entry, 0);
    if (entry.controlFlags & 3U) {
        mtwkRequestRegionDetach(entry.motionWork, MotionRegion::LowerBody);
        if (entry.controlFlags & 1U) {
            ClearNpcMotionAttachment(entry, 0);
            ClearNpcMotionAttachment(entry, 1);
            ClearNpcMotionAttachment(entry, 2);
        }
    } else {
        EvaluateNpcMotionAttachments(entry);
        if ((entry.controlFlags & 4U) && !entry.motionAttachments[2].motion) {
            if (++entry.idleCounter <= 90)
                return;
            if (IncrementSharedPrngFloat() * 3.0f <= 1.0f && !SetNpcMotionAttachment(entry, 32861, 20, 2))
                ClearNpcMotionAttachment(entry, 2);
        }
    }
    entry.idleCounter = 0;
}

// @verified - p
bool CheckNpcCachedVisibility(NpcRouteLiveEntry &entry, const Vector3 &position, float radius) {
    if (entry.node->field99)
        return (entry.node->field99 & 1U) != 0;
    if (!camCtrlIsInsideHorizontalDepthRect(position, IsCharacterMirroredForDraw(entry.node) ? 5.0f : 0.60000002f))
        return false;
    const bool visible = camCtrlCheckPosition(position, radius);
    entry.node->field99 = visible ? 3 : 2;
    return visible;
}

void UpdateNpcFrameCulling(NpcRouteLiveEntry &entry) {
    if (!entry.node)
        return;
    mtwkSetCulled(entry.motionWork, false);
    if (npcUsePositionCullCallback) {
        if ((entry.flags & 0x1058U) || (entry.stateContext.flags & 1U) || (static_cast<std::uint8_t>(entry.recordBase[0x0b]) & 0x20U))
            return;
        if (CheckNpcCachedVisibility(entry, GetCharacterWorldPosition(entry.node), 0.60000002f))
            return;
        mtwkSetCulled(entry.motionWork, true);
        entry.node->renderFlags &= ~CRF_InRange;
        entry.node->position = {};
        return;
    }
    if ((entry.flags & 0x10U) || (entry.routeMotionState != 16 && !(entry.flags & 0x8000U)))
        return;
    Vector3 position = GetCharacterWorldPosition(entry.node);
    if (!CheckNpcCachedVisibility(entry, position, 0.40000001f)) {
        mtwkSetCulled(entry.motionWork, true);
        entry.node->renderFlags &= ~CRF_InRange;
        entry.node->position = {};
    } else {
        if (!mtwkGetAnimationId(entry.motionWork, MotionRegion::LowerBody))
            return;
        position = TransformNpcPoint(position);
        if (position.x * position.x + position.y * position.y + position.z * position.z <= 729.0f)
            return;
        mtwkSetCulled(entry.motionWork, true);
        entry.node->renderFlags |= CRF_InRange;
    }
    const std::uint16_t counter = static_cast<std::uint16_t>((entry.field2d8 >> 16) + 1);
    entry.field2d8 = (entry.field2d8 & ~0xffff0000ULL) | (static_cast<std::uint64_t>(counter) << 16);
}
} // namespace npc_package_detail

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

std::int32_t SetNpcStreamLifecycleState(NpcRouteLiveEntry &entry, std::int32_t mode) {
    if (entry.loadHumanResult < 0)
        entry.loadHumanResult = 8;
    if (entry.flags & 8U)
        return 2;
    if (entry.flags & NRSF_Pinned)
        return 3;
    if (!(entry.flags & 7U))
        return 4;
    FlushQueuedLegacyDrawPasses();
    if (!mode || (mode == 2 && (entry.flags & 1U))) {
        ReleaseNpcRouteStream(entry, *GetNpcRuntimeRecord(entry), false);
        return 1;
    }
    if (mode != 1)
        return 1;
    const std::int32_t pending = entry.flags & 1U;
    if (pending)
        ReleaseNpcRouteStream(entry, *GetNpcRuntimeRecord(entry), false);
    if ((entry.flags & 0x1aU) == 2) {
        entry.field335 = 0;
        entry.flags = (entry.flags & ~6U) | 4U;
    }
    if (entry.flags & 4U)
        UpdateNpcStreamFade(entry);
    return pending;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

bool RequestNpcStreamOut(NpcRouteLiveEntry &entry, std::int32_t type) {
    if (!(entry.flags & 2U) || (entry.flags & 0x18U))
        return false;
    entry.flags = (entry.flags & ~6U) | 4U;
    if (type == 1)
        entry.flags |= 0x20000000U;
    else if (type == 2)
        entry.flags |= 0x22000000U;
    entry.field335 = 0;
    return true;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

bool CanRevealNpcStream(const NpcRouteLiveEntry &entry) {
    if (entry.streamRadius + npcPlayerRadius > NpcDistanceXZ(npcPlayerCenter, entry.streamCenter))
        return false;
    if (entry.streamCost == 1)
        return true;
    if (IsInsideNpcNoSpawnRadius(entry.streamCenter, entry.streamRadius))
        return false;
    std::int32_t cost = npcActiveStreamCost - entry.streamCost;
    for (const NpcRouteLiveEntry *other = npcCrowdHead; other && cost; other = other->next) {
        if (other == &entry || !(other->flags & 7U))
            continue;
        cost -= other->streamCost;
        if (!(other->flags & 0x80000041U) && other->streamCost != 1 && (!(other->flags & 0x8000000U) || !(entry.flags & 0x8000000U)) &&
            std::abs(entry.localPosition.y - other->localPosition.y) <= 1.8f &&
            other->streamRadius + entry.streamRadius > NpcDistanceXZ(other->streamCenter, entry.streamCenter))
            return false;
    }
    return true;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

bool HasNpcRuntimeEntry(shen_name character) {
    return FindActiveNpcEntry(character) != nullptr;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t npcViewCullingEnabled = 0;
#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool SelectNpcScheduleBranch(NpcRouteLiveEntry *entry, std::int32_t index);
#else
bool SelectNpcScheduleBranch(NpcRouteLiveEntry *entry, std::int32_t index, std::int32_t mode);
#endif

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void ClearNpcViewCullFlag(NpcRouteLiveEntry *entry) {
    if (entry->node)
        SetCharacterUnknownFlag(entry->node, 0);
}

std::int32_t CheckNpcCachedVisibility(NpcRouteLiveEntry *entry, const Vector3 &position, float radius) {
    std::int32_t visible = 0;
    std::uint8_t flags = GetCharaFlag(entry->node);
    if (flags)
        visible = flags & 1U;
    else {
        const float extent = IsCharacterMirroredForDraw(entry->node) ? 5.0f : 0.60000002f;
        if (camCtrlIsInsideHorizontalDepthRect(position, extent)) {
            flags |= 2U;
            if (camCtrlCheckPosition(position, radius)) {
                flags |= 1U;
                visible = 1;
            }
            SetCharaFlag(entry->node, flags);
        }
    }
    return visible;
}
#endif

std::int32_t UpdateNpcViewVisibility(NpcRouteLiveEntry *entry) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (entry->node) {
        SetCharacterUnknownFlag(entry->node, 0);
        if (!npcViewCullingEnabled)
            return 1;
        if (entry->flags & 0x1058U)
            return 1;
        Vector3 position;
        GetCharacterWorldPosition(entry->node, &position);
        if (camCtrlIsInsideDepthScaledRect(position, 1.6f))
            return 1;
        SetCharacterUnknownFlag(entry->node, 1);
    }
    return 0;
#else
    if (!entry->node)
        return 1;
    SetCharacterUnknownFlag(entry->node, 0);
    if (entry->flags & 0x10U)
        return 1;
    if (entry->routeMotionState != 16 && !(entry->flags & 0x8000U))
        return 1;
    Vector3 position;
    GetCharacterWorldPosition(entry->node, &position);
    if (CheckNpcCachedVisibility(entry, position, 0.40000001f)) {
        if (!mtwkGetAnimationId(entry->motionWork, static_cast<MotionRegion>(0)))
            return 1;
        Matrix4x4::TransformPoint(position, position);
        if (!(position.x * position.x + position.y * position.y + position.z * position.z > 729.0f))
            goto visible;
        SetCharacterUnknownFlag(entry->node, 1);
        EV_SetCharDisplay(entry->node, static_cast<CharaVisibilityMode>(5), 1);
    } else {
        SetCharacterUnknownFlag(entry->node, 1);
        EV_SetCharDisplay(entry->node, static_cast<CharaVisibilityMode>(5), 0);
        position.x = position.y = position.z = 0.0f;
        SetCharacterPositionDelta(entry->node, &position);
    }
    ++entry->visibilityCullCount;
    return 0;
visible:
    return 1;
#endif
}

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t UpdateNpcPositionVisibility(NpcRouteLiveEntry *entry) {
    if (!entry->node)
        return 1;
    SetCharacterUnknownFlag(entry->node, 0);
    const NpcRouteStateContextPrefix *const context = &entry->stateContext;
    if ((entry->flags & 0x1058U) || (context->flags & 1U) || (static_cast<std::uint8_t>(entry->scriptRecord[11]) & 0x20U))
        return 1;
    Vector3 position;
    GetCharacterWorldPosition(entry->node, &position);
    if (CheckNpcCachedVisibility(entry, position, 0.60000002f))
        return 1;
    SetCharacterUnknownFlag(entry->node, 1);
    EV_SetCharDisplay(entry->node, static_cast<CharaVisibilityMode>(5), 0);
    position.x = position.y = position.z = 0.0f;
    SetCharacterPositionDelta(entry->node, &position);
    return 0;
}

std::int32_t AdjustedNpcStreamTarget() {
    if (npcPoolMinimum == -1 || npcPoolMinimum > npcPoolTarget)
        return npcPoolTarget;
    std::int32_t target = npcPoolTarget - static_cast<std::int32_t>(static_cast<float>(npcPoolTarget) * npcCurrentRain * 0.5f);
    if (target < npcPoolMinimum)
        target = npcPoolMinimum;
    return target;
}

std::int32_t CanRevealNpcStream(NpcRouteLiveEntry *entry) {
    if (CalculatePlanarDistanceBetweenPoints(&npcPlayerCenter, &entry->streamCenter) < npcPlayerRadius + entry->streamRadius)
        return 0;
    if (entry->streamCost == 1)
        return 1;
    if (IsInsideNpcNoSpawnRadius(&entry->streamCenter, entry->streamRadius))
        return 0;
    std::int32_t cost = npcActiveStreamCost - entry->streamCost;
    for (NpcRouteLiveEntry *other = npcCrowdHead; other && cost; other = other->next) {
        if (other == entry || !(other->flags & 7U))
            continue;
        cost -= other->streamCost;
        if (!(other->flags & 0x80000041U) && other->streamCost != 1 && (!(other->flags & 0x8000000U) || !(entry->flags & 0x8000000U)) &&
            std::fabs(entry->localPosition.y - other->localPosition.y) <= 1.8f &&
            CalculatePlanarDistanceBetweenPoints(&other->streamCenter, &entry->streamCenter) < other->streamRadius + entry->streamRadius)
            return 0;
    }
    return 1;
}
#endif

NpcRouteLiveEntry *GetNpcRouteEntryByIndex(std::int32_t index) {
    return reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage) + index;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
bool SetNpcRouteYaw(shen_name name, std::int32_t yaw) {
    NpcRouteLiveEntry *entry;
    if ((entry = FindNpcRouteEntry(name)) == 0)
        return false;
    entry->rotation.y = yaw;
    return true;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
shen_name npcFindAreaPointOccupant(shen_name owner) {
    const std::uint32_t area = npcLoadedArea & 0xffffU;
    for (std::int32_t point = 0; point < npcScheduleAreaPointCount; ++point) {
        if (GetNpcAreaPointOwnerName(point) != owner || static_cast<std::uint16_t>(GetNpcAreaPointAreaName(point)) != area)
            continue;
        const NpcRouteLiveEntry *entry = reinterpret_cast<const NpcRouteLiveEntry *>(npcEntryStorage);
        for (std::int32_t index = 0; index < npcAuthoredEntryCount; ++index, ++entry)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if ((entry->flags & 0x800U) && entry->currentAreaPoint == point)
#else
            if ((entry->flags & 0x800U) && entry->currentAreaPoint == point &&
                (npcScheduleFloor == -1000 || npcScheduleFloor == (static_cast<std::int16_t>(entry->packedMoveFlags) & static_cast<std::int16_t>(0xff00)) >> 8))
#endif
                return entry->name;
    }
    return shen_name();
}

#else

// The NPC standing at one of the owner's area points in the loaded area, on the current
// floor.
shen_name npcFindAreaPointOccupant(shen_name owner) {
    for (std::uint16_t point = 0; point < npcSchedule.areaPointCount; ++point) {
        const std::byte *const record = GetNpcAreaPoint(point);
        if (!record || ReadU32(record + 0x30) != owner.name || static_cast<std::uint16_t>(ReadU32(record)) != static_cast<std::uint16_t>(npcLoadedArea.name))
            continue;
        for (std::size_t index = 0; index < npcAuthoredEntryCount; ++index) {
            const NpcRouteLiveEntry &entry = npcRouteEntries[index];
            if (!(entry.flags & 0x800U) || entry.currentAreaPoint != point)
                continue;
            if (npcSchedule.floor != -1000 && npcSchedule.floor != static_cast<std::int8_t>(entry.packedMoveFlags >> 8U))
                continue;
            return entry.name;
        }
    }
    return {};
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::int32_t AcquireNpcTimedMotionSlot(NpcRouteLiveEntry *entry) {
    if (npcTimedMotionCount == 2)
        return 0;
    for (std::int32_t index = 0; index < 2; ++index) {
        if (static_cast<std::int16_t>(npcTimedMotionSlots[index].occupied) != 1) {
            npcTimedMotionSlots[index].occupied = 1;
            entry->timedMotionHandle = &npcTimedMotionSlots[index];
            entry->timedMotionHandle->character = 0;
            ++npcTimedMotionCount;
            return 1;
        }
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
bool PopCurrentMatrix(std::int32_t count);

bool ResumeNpcTimedMotion(NpcRouteLiveEntry *entry) {
    if (!entry->timedMotionHandle) {
        if (!AcquireNpcTimedMotionSlot(entry))
            return false;
    }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    mtwkRequestMotion(entry->motionWork, entry->currentMotionId, LowerBody);
    const std::int32_t frame = static_cast<std::int32_t>(npcFrameCount) % (static_cast<std::int32_t>(GetMotionFrameCount(entry->currentMotionId)) - 1);
    if (frame) {
        mtwkSetRegionFlag(entry->motionWork, 71, 0, LowerBody);
        mtwkSetExtraFlag(entry->motionWork, 14, 0);
        mtwkSetRegionEvalTime(entry->motionWork, static_cast<float>(frame), LowerBody);
    }
#endif
    if (!entry->timedMotionHandle->motion)
        return true;
    MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    entry->timedMotionHandle->character = scenFindChara(control->scenarioTask, entry->timedMotionHandle->name);
    Character *const character = entry->timedMotionHandle->character;
    if (!character)
        return false;
    EV_SetCharDisplay(character, static_cast<CharaVisibilityMode>(3), 1);
    Vector3 offset = entry->timedMotionHandle->offset;
    matrix_stack::PushUnitMatrix();
    Matrix4x4::SetViewMatrixFromEuler(0, entry->rotation.y, 0);
    Matrix4x4::TransformPoint(offset, offset);
    PopCurrentMatrix(1);
    am2Vector3AddInPlace(&offset, &entry->worldPosition);
    offset.x -= npcRouteOrigin.x;
    offset.z -= npcRouteOrigin.z;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    offset = entry->worldPosition;
    offset.x -= npcRouteOrigin.x;
    offset.z -= npcRouteOrigin.z;
#endif
    SetCharacterWorldPosition(entry->timedMotionHandle->character, &offset);
    charaSetWorldRot(entry->timedMotionHandle->character, entry->rotation);
    InitializeTimedNodeMotion(&entry->timedMotionHandle->animation, entry->timedMotionHandle->character->model,
        reinterpret_cast<const TimedNodeMotionHeader *>(MOTN_GetDataForAnimId(entry->timedMotionHandle->motion)));
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    entry->timedMotionHandle->animation.frame = static_cast<float>(frame);
    TickTimedNodeMotion(&entry->timedMotionHandle->animation);
    entry->timedMotionHandle->animation.frame = static_cast<float>(frame);
#endif
    return true;
}
#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// Parks (1) or restores (0) an answering NPC's eye-control or route-direction mode, saving
// the other in +0x338 (negated for an eye mode).
std::int64_t npcSetDoorAnswerMode(shen_name character, std::int32_t enabled) {
    if (!npcRegistryTask.current)
        return 0;
    for (NpcRouteLiveEntry &entry : npcRouteEntries) {
        if (entry.name.name != character.name)
            continue;
        const std::uint32_t flags = entry.flags;
        if (!enabled) {
            if (flags & 0x200000U) {
                const auto saved = static_cast<std::int8_t>(entry.field338);
                if (saved >= 0)
                    entry.routeDirectionMode = saved;
                else
                    entry.eyeControlMode = static_cast<std::int8_t>(-saved);
                entry.flags = flags & ~0x200000U;
            }
        } else if (!(flags & 0x200000U)) {
            const auto eye = static_cast<std::uint8_t>(entry.eyeControlMode);
            if (eye) {
                entry.eyeControlMode = 13;
                entry.field338 = static_cast<std::uint8_t>(-eye);
            } else {
                entry.field338 = static_cast<std::uint8_t>(entry.routeDirectionMode);
                entry.routeDirectionMode = 13;
            }
            entry.flags = flags | 0x200000U;
        }
        return 1;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void ReleaseNpcTimedMotion(NpcRouteLiveEntry *entry) {
    if (!entry->timedMotionHandle)
        return;
    if (entry->timedMotionHandle->character) {
        EV_SetCharDisplay(entry->timedMotionHandle->character, CVM_DisplayEnabled, 0);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        entry->timedMotionHandle->character = 0;
#endif
    }
    entry->flags &= ~0x400U;
    entry->timedMotionHandle->occupied = 0;
    --npcTimedMotionCount;
    entry->timedMotionHandle = 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void TickNpcTimedMotion(NpcRouteLiveEntry *entry) {
    if (entry->timedMotionHandle && entry->timedMotionHandle->character && TickTimedNodeMotion(&entry->timedMotionHandle->animation) == 1) {
        NpcTimedMotionSlotPrefix *const slot = entry->timedMotionHandle;
        InitializeTimedNodeMotion(
            &slot->animation, slot->character->model, reinterpret_cast<const TimedNodeMotionHeader *>(MOTN_GetDataForAnimId(slot->motion)));
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
bool BindNpcStateCallback(NpcRouteLiveEntry *entry, std::int32_t (*callback)(NpcRouteLiveEntry *)) {
    if (entry->stateCallback)
        return false;
    entry->stateCallback = callback;
    return true;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t PollNpcStateCallback(NpcRouteLiveEntry *entry) {
    if (!entry->stateCallback)
        return 0;
    const std::int32_t result = entry->stateCallback(entry);
    if (result == -1)
        return 0;
    if (result == 0)
        entry->stateCallback = 0;
    return result;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t ReplaceNpcStateCallback(NpcRouteLiveEntry *entry, std::int32_t (*callback)(NpcRouteLiveEntry *)) {
    if (!callback)
        return 0;
    entry->stateCallback = callback;
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t NpcRouteCompletionCallback(NpcRouteLiveEntry *entry) {
    std::int32_t result = 0;
    {
        NpcRouteStateContextPrefix *context = &entry->stateContext;
        if ((context->flags & 1U) == 0U)
            return 0;
    }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    {
        NpcRouteStateContextPrefix *context = &entry->stateContext;
        if ((context->flags & 2U) == 0U) {
            context->flags &= ~1U;
            return result;
        }
    }
#endif
    {
        NpcRouteStateContextPrefix *context = &entry->stateContext;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (context->flags & 0x8300U)
#else
        if (context->flags & 0x300U)
#endif
            return 1;
    }
    if (entry->stateContext.otherName)
        return 1;
    switch (*reinterpret_cast<const std::uint32_t *>(entry->currentCommand)) {
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 16:
#endif
    case 18:
    case 19:
    case 32:
    case 40: {
        NpcRouteStateContextPrefix *context = &entry->stateContext;
        if (context->flags & 0x400U) {
            if (!(context->flags & 0x1000U)) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                context->routeFlags |= 0x800U;
#else
                SetNpcRouteMotionState(context, shen_name(), 2);
#endif
                result = 1;
            }
        } else if (*reinterpret_cast<const std::uint32_t *>(entry->currentCommand) != 4 &&
            *reinterpret_cast<const std::uint32_t *>(entry->currentCommand) != 18)
            StopNpcScriptRoute(&entry->stateContext, shen_name(), entry->rotation.y);
    } break;
    default:
        result = -1;
    }
    return result;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM

void ReplaceNpcRouteCompletion(NpcRouteLiveEntry *entry) {
    ReplaceNpcStateCallback(entry, NpcRouteCompletionCallback);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t NpcAreaCompletionCallback(NpcRouteLiveEntry *entry) {
    if (entry->routeMotionState != 23) {
        StopNpcAreaRoute(entry);
        return 1;
    }
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void SetNpcHumanVisibilityChannels(NpcRouteLiveEntry *entry, std::int32_t enabled) {
    if (entry->node && (entry->flags & 0x400000U)) {
        SetFlagForToken(entry->node, SHEN_NAME4('I', 'M', 'G', 'M'), enabled);
        SetFlagForToken(entry->node, SHEN_NAME4('M', 'H', 'N', 'D'), enabled);
        SetFlagForToken(entry->node, SHEN_NAME4('R', 'E', 'F', 'B'), enabled);
        SetFlagForToken(entry->node, SHEN_NAME4('F', 'R', 'T', 'K'), enabled);
        SetFlagForToken(entry->node, SHEN_NAME4('C', 'C', 'M', '_'), enabled);
    }
}
#endif

std::int32_t NpcClipCompletionCallback(NpcRouteLiveEntry *entry) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

    entry->streamCost = 2;
    if (entry->node) {
        mtwkRequestMotion(entry->motionWork, npcMotionClipFallbackAnimations[static_cast<std::int8_t>(entry->retained324)], LowerBody);
        mtwkSetRegionFlag(entry->motionWork, 0x47, 0, LowerBody);
        mtwkSetExtraFlag(entry->motionWork, 0x0e, 0);
        mtwkSetLayerFrameRange(entry->motionWork, 0.0f, entry->animationFrame + 1,
            static_cast<std::int32_t>(npcMotionClipFrameCounts[static_cast<std::int8_t>(entry->retained324)]), LowerBody);
        mtwkSetSpeed(entry->motionWork, entry->motionSpeed, LowerBody);
    }
    entry->flags &= ~0x40000U;
    entry->liveState = 0;
    return 0;
#else
    if (*reinterpret_cast<const std::uint32_t *>(entry->currentCommand) == 0xffffffffU)
        return -1;
    if (entry->flags & 7U) {
        ++npcActiveStreamCost;
        SetNpcHumanVisibilityChannels(entry, 1);
    }
    entry->streamCost = 2;
    entry->flags &= ~0x40000U;
    entry->liveState = 0;
    return 0;
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM

// @verified - d
std::int32_t NpcFixedHeightNullsub(NpcRouteLiveEntry *) {
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM

// @verified - d
std::int32_t NpcForcedHeightNullsub(NpcRouteLiveEntry *) {
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM

std::int32_t NpcFixedHeightCompletionCallback(NpcRouteLiveEntry *entry) {
    std::int32_t result = 0;
    switch (*reinterpret_cast<const std::uint32_t *>(entry->currentCommand)) {
    case 3:
    case 4:
    case 7:
    case 18:
    case 32:
        if (entry->node) {
            std::uint32_t flags = ccmGetFlags(entry->node);
            if (npcScheduleFloor == -1000 || !(static_cast<std::int16_t>(entry->packedMoveFlags) & ~0xff))
                flags |= 2U;
            flags |= 4U;
            AssignCharacterControlFlags(entry->node, flags);
        }
        entry->flags &= ~0x8000U;
        break;
    case 8:
    case 19:
        break;
    default:
        result = -1;
    }
    return result;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t NpcTimedCompletionCallback(NpcRouteLiveEntry *entry) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    const std::uint32_t command = *reinterpret_cast<const std::uint32_t *>(entry->currentCommand);
    std::int32_t result = 0;
    if (command == 2 || command == 26)
        result = -1;
    else {
        ReleaseNpcTimedMotion(entry);
        entry->liveState = 0;
    }
    return result;
#else
    std::int32_t result = 0;
    switch (*reinterpret_cast<const std::uint32_t *>(entry->currentCommand)) {
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
    case 18:
    case 19:
    case 32:
    case 40:
        ReleaseNpcTimedMotion(entry);
        entry->liveState = 0;
        break;
    default:
        result = -1;
    }
    return result;
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

bool npcExists(shen_name name) {
    if (FindNpcRouteEntry(name))
        return true;
    return false;
}

std::int32_t HasHiddenNpcWithoutRoute() {
    const NpcRouteLiveEntry *entry = reinterpret_cast<const NpcRouteLiveEntry *>(npcEntryStorage);
    for (std::int32_t index = 0; index < npcAuthoredEntryCount; ++index, ++entry)
        if ((entry->flags & 0x40U) && ((&entry->stateContext)->flags & 1U) == 0)
            return 1;
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
bool IsNpcRouteMoving(shen_name name) {
    const NpcRouteLiveEntry *entry;
    if ((entry = FindNpcRouteEntry(name)) == 0)
        return false;
    if (entry->liveState != 1)
        return false;
    return IsNpcRouteContextMoving(&entry->stateContext);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool CanNpcEnterScenario(shen_name name) {
    const NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return false;
    if (!entry->node)
        return false;
    if ((entry->flags & 2U) == 0)
        return false;
    if (entry->flags & 0x10U)
        return true;
    if (static_cast<std::int8_t>(entry->liveState) == NpcLiveMotionClip)
        return false;
    if (entry->flags & 0x40U)
        return false;
    do {
        const std::uint32_t restrictedFlags = entry->flags;
        if (restrictedFlags & 0x100U)
            return false;
        if (restrictedFlags & 0x80000U)
            return false;
    } while (0);
    if ((entry->flags & 0x88U) == 8U)
        return false;
    if ((GetNpcAreaSpecialMotionFlags(*entry) & 0x80U) == 0)
        return true;
    return false;
}
#else
static bool IsNpcScenarioAdmissionAllowed(const NpcRouteLiveEntry *entry, std::int32_t allowSpecialMotion) {
    if (!entry)
        goto blocked;
    if (!entry->node)
        return 0;
    if ((entry->flags & 2U) == 0)
        return 0;
    if (!allowSpecialMotion)
        goto normal;
    {
        const std::uint32_t specialFlags = entry->flags;
        if ((specialFlags & 0x10U) == 0)
            goto normal;
        if ((specialFlags & 0x4000U) == 0)
            return 1;
    }
normal:
    if (static_cast<std::int8_t>(entry->liveState) == NpcLiveMotionClip)
        return 0;
    if (entry->flags & 0x40U)
        return 0;
    if (entry->flags & 0x100U)
        return 0;
    if (entry->flags & 8U) {
        if (entry->flags & 0x80U)
            goto allowed;
blocked:
        return 0;
    } else if (entry->flags & 0x80000U)
        goto blocked;
allowed:
    if (!allowSpecialMotion)
        return 1;
    if (GetNpcAreaSpecialMotionFlags(*entry) & 0x80U)
        goto blocked;
    return 1;
}

bool CanNpcEnterScenario(shen_name name) {
    if (IsNpcScenarioAdmissionAllowed(FindNpcRouteEntry(name), 1) && CanPartyCompanionEnterScenario(name))
        return true;
    return false;
}
#endif

#else

bool CanNpcEnterScenario(shen_name character) {
    const NpcRouteLiveEntry *const entry = FindActiveNpcEntry(character);
    if (!entry || !entry->node || !(entry->flags & 2U))
        return false;
    const std::uint32_t flags = entry->flags;
    if ((flags & 0x4010U) != 0x10U) {
        if (entry->liveState == 7 || (flags & 0x140U))
            return false;
        if (flags & 8U) {
            if (!(flags & 0x80U))
                return false;
        } else if (flags & 0x80000U)
            return false;
        if (GetNpcAreaSpecialMotionFlags(*entry) & 0x80U)
            return false;
    }
    const PartyCompanion *const party = FindPartyCompanion(ctrlGetScenarioChara(character));
    return !party || !(party->flags & 2U) || party->behaviorState != 8;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
bool CheckNpcSpecialMotionTarget(shen_name name, Character *character) {
    const NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry || !entry->node)
        return false;
    if (!(entry->flags & 2U))
        return false;
    if (!(entry->flags & 0x10U))
        return false;
    return IsNpcSpecialTargetWithinRange(character, entry);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t QueryNpcRouteLiveState(shen_name name) {
    const NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (!entry || !entry->node || !(entry->flags & 2U) || static_cast<std::int8_t>(entry->liveState) == NpcLiveMotionClip || (entry->flags & 0x80100U))
#else
    if (!IsNpcScenarioAdmissionAllowed(entry, 0))
#endif
        return -1;
    if (entry->pendingRouteQueryState)
        return entry->pendingRouteQueryState;
    return entry->routeQueryState;
}

#else

std::int32_t QueryNpcRouteLiveState(shen_name character) {
    const NpcRouteLiveEntry *const entry = FindActiveNpcEntry(character);
    if (!entry || !entry->node)
        return -1;
    const std::uint32_t flags = entry->flags;
    if (!(flags & 2U) || entry->liveState == 7 || (flags & 0x140U))
        return -1;
    if (flags & 8U) {
        if (!(flags & 0x80U))
            return -1;
    } else if (flags & 0x80000U)
        return -1;
    return entry->eyeControlMode ? static_cast<std::int32_t>(entry->eyeControlMode) : static_cast<std::int32_t>(entry->routeDirectionMode);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
bool QueryNpcSceneCheck(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    return entry && MoveForNpcInData(entry, shen_name(), 0);
}

#else

bool QueryNpcSceneCheck(shen_name character) {
    NpcRouteLiveEntry *const entry = character.name ? FindActiveNpcEntry(character) : nullptr;
    return entry && MoveForNpcInData(*entry, 0, false);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t AcquireNpcRuntimeEntryForScript(shen_name name, NpcRouteLiveEntry **result) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry || !entry->node)
        return 0;
    *result = entry;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (entry->flags & 0x10U)
        return -1;
    entry->flags |= 0x10U;
    entry->previousLiveState = entry->liveState;
    entry->animationFrame = static_cast<std::int16_t>(static_cast<std::int32_t>(mtwkGetFrame(entry->motionWork, LowerBody)));
    GetCharacterWorldPosition(entry->node, &entry->specialMotionRestorePosition);
#else
    if (entry->flags & 0x10U) {
        if (!(entry->flags & 0x4000U))
            return -1;
    }
    entry->flags |= 0x10U;
    if (entry->flags & 0x4000U) {
        entry->flags &= ~0x4000U;
        entry->liveState = entry->previousLiveState;
    } else {
        entry->animationFrame = static_cast<std::int16_t>(static_cast<std::int32_t>(mtwkGetFrame(entry->motionWork, LowerBody)));
        GetCharacterWorldPosition(entry->node, &entry->specialMotionRestorePosition);
    }
    entry->previousLiveState = entry->liveState;
#endif
    UpdateNpcSpecialRouteQueryState(entry);
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
bool BeginNpcSpecialMotion(shen_name name) {
    NpcRouteLiveEntry *entry;
    const std::int32_t acquired = AcquireNpcRuntimeEntryForScript(name, &entry);
    if (!acquired)
        return false;
    if (acquired == -1)
        return true;
    PausePartyConversation(name);
    entry->specialMotionPhase = 0;
    switch (static_cast<std::int8_t>(entry->previousLiveState)) {
    case 4:
        mtwkSetSpeed(entry->motionWork, 0.0f, LowerBody);
        break;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 9:
#else
    case 8:
#endif
        if (GetNpcAreaSpecialMotionFlags(*entry) & 2U)
            mtwkSetSpeed(entry->motionWork, 0.0f, LowerBody);
        entry->commandFlags |= 0x40U;
        break;
    case 1:
        break;
    default:
        mtwkSetSpeed(entry->motionWork, 1.0f, LowerBody);
        break;
    }
    entry->liveState = 2;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    entry->flags &= ~0x800000U;
#else
    entry->retained3b4 = 0;
#endif
    return true;
}

#else

bool BeginNpcSpecialMotion(shen_name character) {
    if (!npcRegistryTask.current)
        return false;
    NpcRouteLiveEntry *entry{};
    const std::int32_t acquired = AcquireNpcRuntimeEntryForScript(character, &entry);
    if (!acquired)
        return false;
    if (acquired == -1)
        return true;
    SetPartyConversationPaused(character, true);
    entry->specialMotionPhase = 0;
    if (entry->previousLiveState == 8) {
        if (GetNpcAreaSpecialMotionFlags(*entry) & 2U)
            mtwkSetSpeed(entry->motionWork, 0.0f, MotionRegion::LowerBody);
        entry->commandFlags |= 0x40U;
    } else if (entry->previousLiveState != 1) {
        mtwkSetSpeed(entry->motionWork, entry->previousLiveState == 4 ? 0.0f : 1.0f, MotionRegion::LowerBody);
    }
    entry->liveState = 2;
    entry->counter416 = 0;
    return true;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t BeginNpcFollowingMotion(shen_name name) {
    NpcRouteLiveEntry *entry;
    const std::int32_t acquired = AcquireNpcRuntimeEntryForScript(name, &entry);
    if (!acquired)
        return 0;
    if (acquired == -1)
        return 1;
    entry->specialMotionPhase = 0;
    entry->liveState = 13;
    entry->flags &= ~0x800000U;
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t SetNpcSpecialRouteQueryPaused(shen_name name, std::int32_t enabled) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return 0;
    if (enabled) {
        if (entry->flags & 0x200000U)
            return 1;
        if (entry->pendingRouteQueryState) {
            entry->retained312[0] = static_cast<std::byte>(-entry->pendingRouteQueryState);
            entry->pendingRouteQueryState = 13;
        } else {
            entry->retained312[0] = static_cast<std::byte>(entry->routeQueryState);
            entry->routeQueryState = 13;
        }
        entry->flags |= 0x200000U;
    } else {
        if (!(entry->flags & 0x200000U))
            return 1;
        if (static_cast<std::int8_t>(entry->retained312[0]) < 0)
            entry->pendingRouteQueryState = -static_cast<std::int8_t>(entry->retained312[0]);
        else
            entry->routeQueryState = static_cast<std::int8_t>(entry->retained312[0]);
        entry->flags &= ~0x200000U;
    }
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
bool EndNpcSpecialMotion(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry || !(entry->flags & 0x10U))
        return false;
    ResumePartyConversation(name);
    mtwkUpdateWithPosition(entry->motionWork, 0, 0);
    mtwkRequestTargetFacing(entry->motionWork, 0, 0);
    if (entry->flags & 8U) {
        entry->liveState = entry->previousLiveState;
        entry->specialMotionPhase = 0;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        entry->flags &= ~0x10U;
        entry->flags &= ~0x4000U;
        if (entry->motionWork)
            mtwkSetTimeRelated(entry->motionWork, 0, 0, 0);
#endif
    } else {
        entry->flags |= 0x4000U;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        entry->specialMotionPhase = 10;
#endif
    }
    return true;
}

#else

bool EndNpcSpecialMotion(shen_name character) {
    NpcRouteLiveEntry *const entry = FindActiveNpcEntry(character);
    if (!entry || !(entry->flags & 0x10U))
        return false;
    SetPartyConversationPaused(character, false);
    mtwkUpdateWithPosition(entry->motionWork, nullptr, 0);
    mtwkRequestTargetFacing(entry->motionWork, nullptr, 0);
    if (entry->flags & 8U) {
        entry->flags &= ~0x10U;
        entry->flags &= ~0x4000U;
        entry->liveState = entry->previousLiveState;
        entry->specialMotionPhase = 0;
        if (entry->motionWork)
            mtwkSetTimeRelated(entry->motionWork, 0, 0, 0);
    } else {
        entry->specialMotionPhase = 10;
        entry->flags |= 0x4000U;
    }
    return true;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t StopNpcFollowingMotion(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return 0;
    if (!(entry->flags & 0x10U))
        return 0;
    entry->liveState = 2;
    entry->specialMotionPhase = 0;
    mtwkCopyTransition(entry->motionWork, 0, entry->rotation.y, 13, 0);
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
bool RequestNpcSpecialMotionTarget(shen_name name, const Vector3 *target) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry || !(entry->flags & 0x10U))
        return false;
    if (!(entry->flags & 0x200000U)) {
        entry->specialMotionPhase = 3;
        entry->specialMotionTarget = *target;
    }
    return true;
}

bool ApplyNpcSpecialMotionTarget(shen_name name, const Vector3 *target) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry || !(entry->flags & 0x10U))
        return false;
    mtwkUpdateWithPosition(entry->motionWork, target, 1);
    return true;
}

#else

bool RequestNpcSpecialMotionTarget(shen_name character, const Vector3 *target) {
    NpcRouteLiveEntry *const entry = FindActiveNpcEntry(character);
    if (!entry || !(entry->flags & 0x10U))
        return false;
    if (!(entry->flags & 0x200000U)) {
        entry->specialMotionPhase = 3;
        entry->specialMotionTarget = *target;
    }
    return true;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
bool ResetNpcSpecialMotionTarget(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry || !(entry->flags & 0x10U))
        return false;
    if (!(entry->flags & 0x200000U)) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        entry->specialMotionPhase = 4;
#else
        entry->specialMotionPhase = 5;
#endif
        mtwkUpdateWithPosition(entry->motionWork, 0, 0);
    }
    return true;
}

#else

bool ResetNpcSpecialMotionTarget(shen_name character) {
    NpcRouteLiveEntry *const entry = FindActiveNpcEntry(character);
    if (!entry || !(entry->flags & 0x10U))
        return false;
    if (!(entry->flags & 0x200000U)) {
        entry->specialMotionPhase = 5;
        mtwkUpdateWithPosition(entry->motionWork, nullptr, 0);
    }
    return true;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
bool RequestNpcSpecialMotionLookTarget(shen_name name, const Vector3 *target) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry || !(entry->flags & 0x10U))
        return false;
    if (!(entry->flags & 0x200000U)) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        entry->specialMotionPhase = 5;
#else
        entry->specialMotionPhase = 6;
#endif
        mtwkUpdateWithPosition(entry->motionWork, 0, 2);
        entry->specialMotionTarget = *target;
    }
    return true;
}

#else

bool RequestNpcSpecialMotionLookTarget(shen_name character, const Vector3 *target) {
    NpcRouteLiveEntry *const entry = FindActiveNpcEntry(character);
    if (!entry || !(entry->flags & 0x10U))
        return false;
    if (!(entry->flags & 0x200000U)) {
        entry->specialMotionPhase = 6;
        mtwkUpdateWithPosition(entry->motionWork, nullptr, 2);
        entry->specialMotionTarget = *target;
    }
    return true;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
bool ResetNpcSpecialMotionLookTarget(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry || !(entry->flags & 0x10U))
        return false;
    if (!(entry->flags & 0x200000U))
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        entry->specialMotionPhase = 6;
#else
        entry->specialMotionPhase = 7;
#endif
    return true;
}

#else

bool ResetNpcSpecialMotionLookTarget(shen_name character) {
    NpcRouteLiveEntry *const entry = FindActiveNpcEntry(character);
    if (!entry || !(entry->flags & 0x10U))
        return false;
    if (!(entry->flags & 0x200000U))
        entry->specialMotionPhase = 7;
    return true;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t GetNpcRunCapability(Character *character) {
    if (!character)
        return -1;
    switch (charGetMotionRigType(character)) {
    case 3:
    case 4:
    case 5:
        return 0;
    }
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
bool QueryNpcCameraMotionProfile(shen_name name, std::uint32_t flags) {
    static const std::uint16_t profilesA[] = {0x8066, 0x8065, 0x8064, 0x802a, 0x805e, 0x802d, 0x804b, 0x9504, 0};
    static const std::uint16_t profilesB[] = {0x805f, 0x8060, 0x8061, 0};
    static const std::uint16_t profilesC[] = {0x804b, 0xe393, 0xe14a, 0};
    bool result = false;
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return false;
    if (flags & 1U)
        for (std::int32_t index = 0; profilesA[index]; ++index)
            if (entry->currentMotionId == profilesA[index]) {
                result = true;
                break;
            }
    if (flags & 2U)
        for (std::int32_t index = 0; profilesB[index]; ++index)
            if (entry->currentMotionId == profilesB[index]) {
                result = true;
                break;
            }
    if (flags & 4U) {
        if (entry->routeMotionState != 23 && !GetNpcRunCapability(entry->node)) {
            if (GetNpcAreaSpecialMotionFlags(*entry) & 1U)
                result = true;
        } else {
            for (std::int32_t index = 0; profilesC[index]; ++index)
                if (entry->currentMotionId == profilesC[index]) {
                    result = true;
                    break;
                }
        }
    }
    return result;
}
#else
static const std::uint16_t npcCameraRemappedMotions[] = {0xe122, 0xe144, 0xe243, 0xe254, 0xe265, 0};

// @verified - d
bool QueryNpcCameraMotionProfile(shen_name name, std::uint32_t flags) {
    static const std::uint16_t profilesA[] = {0x8050, 0x804f, 0x804e, 0x80f9, 0x80f8, 0x80fb, 0x803f, 0x9504, 0};
    static const std::uint16_t profilesB[] = {0x80f5, 0x80f6, 0x80f7, 0x9107, 0};
    static const std::uint16_t profilesC[] = {0x803f, 0xe382, 0xe14a, 0};
    bool result = false;
    std::int32_t index;
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return false;
    if (flags & 1U)
        for (index = 0; profilesA[index]; ++index)
            if (entry->currentMotionId == profilesA[index]) {
                result = true;
                break;
            }
    if (flags & 2U)
        for (index = 0; profilesB[index]; ++index)
            if (entry->currentMotionId == profilesB[index]) {
                result = true;
                break;
            }
    if ((flags & 8U) && entry->node) {
        const std::int32_t rig = charGetMotionRigType(entry->node);
        for (index = 0; npcCameraRemappedMotions[index]; ++index)
            if (entry->currentMotionId == RemapNpcMotionForRig(rig, npcCameraRemappedMotions[index])) {
                result = true;
                break;
            }
    }
    if (flags & 4U) {
        if (entry->routeMotionState != 23 && !GetNpcRunCapability(entry->node)) {
            if (GetNpcAreaSpecialMotionFlags(*entry) & 1U)
                result = true;
        } else {
            for (index = 0; profilesC[index]; ++index)
                if (entry->currentMotionId == profilesC[index]) {
                    result = true;
                    break;
                }
        }
    }
    return result;
}
#endif

#else

// @verified - p
std::uint64_t QueryNpcCameraMotionProfile(shen_name character, std::uint8_t mask) {
    NpcRouteLiveEntry *const entry = FindActiveNpcEntry(character);
    if (!entry)
        return 0;
    std::uint32_t result = 0;
    if (mask & 1U) {
        for (std::size_t index = 0; NPC_CAMERA_PROFILE_ONE_MOTIONS[index]; ++index) {
            if (entry->currentMotionId == NPC_CAMERA_PROFILE_ONE_MOTIONS[index]) {
                result = 1;
                break;
            }
        }
    }
    if (mask & 2U) {
        for (std::size_t index = 0; NPC_CAMERA_PROFILE_TWO_MOTIONS[index]; ++index) {
            if (entry->currentMotionId == NPC_CAMERA_PROFILE_TWO_MOTIONS[index]) {
                result = 1;
                break;
            }
        }
    }
    if ((mask & 8U) && entry->node) {
        const std::int32_t boneId = GetCharacterBoneId(entry->node);
        for (std::size_t index = 0; NPC_CAMERA_PROFILE_REMAPPED_MOTIONS[index]; ++index) {
            if (entry->currentMotionId == RemapNpcMotionForRig(boneId, NPC_CAMERA_PROFILE_REMAPPED_MOTIONS[index])) {
                result = 1;
                break;
            }
        }
    }
    if (mask & 4U) {
        if (entry->routeMotionState == 23 || !entry->node || static_cast<std::uint32_t>(GetCharacterBoneId(entry->node)) - 3U > 2U) {
            for (std::size_t index = 0; NPC_CAMERA_PROFILE_FOUR_MOTIONS[index]; ++index) {
                if (entry->currentMotionId == NPC_CAMERA_PROFILE_FOUR_MOTIONS[index])
                    return 1;
            }
        } else if (GetNpcAreaSpecialMotionFlags(*entry) & 1U)
            return 1;
    }
    return result;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

void NpcRegistryTask_Nullsub(void *) {
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// Native npc_Callback_Enqueue: always forgets the previous NPC task (the
// module switch released it) and queues NPCT; areas without NPC routes keep
// the task alive as a nullsub and drop the pending pointer.
bool EnqueueNpcRegistryTask(std::uint8_t nextFunctionIndex) {
    npcLoadedArea = g_currentMap;
    npcNewLoadState = 0;
    npcRegistryTask.current = nullptr;
    npcRegistryTask.pending = HLib::EnqueueTaskWithoutParameter(NpcRegistryTask_Callback, nextFunctionIndex, 2, static_cast<std::int32_t>(NPC_ROUTE_TASK.name));
    npcSetupHumans();
    if (!IsNpcRouteArea(g_currentMap)) {
        HLib::AssignCallbackForTask(npcRegistryTask.pending, NpcRegistryTask_Nullsub);
        npcRegistryTask.pending = nullptr;
        FreeNpcRouteLiveEntries();
        return true;
    }
    return npcRegistryTask.pending != nullptr;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

bool PublishNpcRegistryTask() {
    if (!npcRegistryTask.pending)
        return false;
    // NPC_Route_Control retains this producer pointer after publication;
    // FTBL729 remains admitted until NPCT teardown, including cached reloads.
    npcRegistryTask.current = npcRegistryTask.pending;
    npcRegistryTask.areas = {};
    npcRegistryTask.areaCount = 0;
    if (!LoadCurrentNpcSchedule(true))
        return false;
    PublishNpcRouteLiveEntries(npcRouteEntries);
    EV_NPC_NewLoadSw(1);
    return true;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

bool npcIsNpcTaskActive() {
    return npcRegistryTask.current != nullptr;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t GetScenarioFollowEligibility(shen_name name) {
    const NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry || !(entry->scriptRecord[11] & 4U))
        return 0;
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::uint32_t IsNpcRouteActive(shen_name name) {
    const NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    return entry ? entry->stateContext.flags & 1U : 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
NpcRouteLiveEntry *WarmStartNpcRoute(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return SHENMUE_NPC_NULL;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (!(entry->flags & 8U))
        npcPoolTarget =
            static_cast<std::int32_t>(static_cast<std::uint32_t>(npcPoolTarget) - static_cast<std::uint32_t>(static_cast<std::int32_t>(entry->streamCost)));
#else
    if (!(entry->flags & 8U)) {
        npcPoolTarget =
            static_cast<std::int32_t>(static_cast<std::uint32_t>(npcPoolTarget) - static_cast<std::uint32_t>(static_cast<std::int32_t>(entry->streamCost)));
        if ((entry->flags & 0x1001U) == 0x1001U)
            ReleaseNpcRouteStream(entry);
    }
#endif
    entry->flags |= 0x88U;
    entry->controlFlags |= 2U;
    if (entry->node) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        ClearNpcViewCullFlag(entry);
#endif
        SelectCharacterFacialNode(entry->node, 1);
    }
    return entry;
}

#else

// @verified - p
NpcRouteLiveEntry *WarmStartNpcRoute(shen_name character) {
    if (!npcRegistryTask.current)
        return nullptr;
    for (std::size_t index = 0; index < npcRouteEntries.size(); ++index) {
        NpcRouteLiveEntry &entry = npcRouteEntries[index];
        if (entry.name.name != character.name)
            continue;
        if (!(entry.flags & NRSF_AbstractActive)) {
            npcPoolTarget -= entry.streamCost;
            if ((entry.flags & (NRSF_Requested | NRSF_StartHidden)) == (NRSF_Requested | NRSF_StartHidden))
                ReleaseNpcRouteStream(entry, npcRouteRuntimeRecords[index], false);
        }
        entry.flags |= NRSF_AbstractActive | NRSF_Unknown80;
        entry.controlFlags |= 2U;
        if (entry.node) {

#if SHENMUE_IS_DC
charFindMotionwork
#else
FindMotionWork
#endif
(entry.node)->runtime.callbackFlags &= ~8U;
            SetFaceFlagsForChara_0(entry.node, FacialNodeReplacement);
        }
        return &entry;
    }
    return nullptr;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t EV_CheckWarmStartNpcRoute(shen_name name) {
    if (WarmStartNpcRoute(name))
        return 1;
    return 0;
}

#else

std::int64_t EV_CheckWarmStartNpcRoute(shen_name character) {
    return WarmStartNpcRoute(character) != nullptr;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// Warm-starts the route and selects the HUMANS AFS load path.
std::int64_t npcWarmStartHumanRoute(shen_name character) {
    NpcRouteLiveEntry *const entry = WarmStartNpcRoute(character);
    if (!entry)
        return 0;
    entry->flags |= NRSF_UseHumansAfs;
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t PrepareNpcRouteReload(shen_name name) {
    NpcRouteLiveEntry *const entry = WarmStartNpcRoute(name);
    if (!entry)
        return 0;
    entry->flags |= 0x40000000U;
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

void ResumeNpcMotionAfterUnlock(NpcRouteLiveEntry *entry) {
    if (!entry->node)
        return;
    mtwkRequestRegionDetach(entry->motionWork, LowerBody);
    mtwkSetRequestedRootMode(entry->motionWork, 1);
    mtwkSetFrameTime(entry->motionWork, 20, LowerBody);
    switch (static_cast<std::int8_t>(entry->liveState)) {
    case 1: {
        NpcRouteStateContextPrefix *const context = &entry->stateContext;
        if (context->flags & 0x10U)
            entry->currentMotionId = SelectNpcRunningMotion(entry->node);
        else
            entry->currentMotionId = SelectNpcWalkingMotion(entry->node);
        break;
    }
    case 2:
        return;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 3:
        SetCharacterWorldPosition(entry->node, &entry->localPosition);
        if (entry->flags & 0x400U) {
            charaSetWorldRot(entry->node, entry->rotation);
            return;
        }
        break;
#endif
    case 6:
        entry->currentMotionId = SelectNpcLeaningProfileMotion(entry->node, static_cast<std::int8_t>(entry->scriptRecord[5]),
            static_cast<std::int8_t>(entry->scriptRecord[4]), static_cast<std::int8_t>(entry->scriptRecord[8]));
        break;
    case 5:
        ResumeNpcScheduleMotion(entry);
        break;
    case 4: {
        Character *const node = entry->node;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        AssignCharacterControlFlags(node, ccmGetFlags(node) & ~6U);
#else
        ccmClearFlags(node, 6);
#endif
    }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 3:
    case 7:
#endif
        SetCharacterWorldPosition(entry->node, &entry->localPosition);
        break;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 9: {
#else
    case 8: {
#endif
        NpcAreaRouteState *const state = GetNpcAreaPointRouteState(entry->currentAreaPoint);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (entry->specialAnimationContext) {
            entry->currentMotionId = ResolveNpcAreaAnimation(state, entry);
            if (!entry->specialAnimationContext)
                entry->currentMotionId = ResolveNpcAreaAnimation(state, entry);
        } else {
            entry->currentMotionId = ResolveNpcAreaAnimation(state, entry);
        }
#else
        entry->currentMotionId = ResolveNpcAreaAnimation(state, entry);
#endif
        if (!entry->currentMotionId)
            entry->currentMotionId = SelectNpcProfileMotion(entry->node, static_cast<std::int8_t>(entry->scriptRecord[5]),
                static_cast<std::int8_t>(entry->scriptRecord[4]), static_cast<std::int8_t>(entry->scriptRecord[8]));
        ApplyNpcAreaMotion(entry, entry->currentMotionId);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (entry->routeMotionState == 16 || entry->routeMotionState == 20) {
            toggleCCMflagsByAmt(entry->node, 0x800U);
            entry->commandFlags |= 0x800U;
        }
#endif
        break;
    }
    default:
        entry->currentMotionId = SelectNpcProfileMotion(entry->node, static_cast<std::int8_t>(entry->scriptRecord[5]),
            static_cast<std::int8_t>(entry->scriptRecord[4]), static_cast<std::int8_t>(entry->scriptRecord[8]));
        break;
    }
    mtwkRequestMotion(entry->motionWork, entry->currentMotionId, LowerBody);
    charaSetWorldRot(entry->node, entry->rotation);
}

#else

void ResumeNpcMotionAfterUnlock(NpcRouteLiveEntry &entry) {
    if (!entry.node)
        return;
    for (std::uint32_t region = 1; region < 5; ++region)
        entry.motionWork->runtime.regionFlags[region] |= 0x400U;
    mtwkSetRequestedRootMode(entry.motionWork, 1);
    mtwkSetFrameTime(entry.motionWork, 20, MotionRegion::LowerBody);
    switch (entry.liveState) {
    case 1:
        entry.currentMotionId = SelectNpcLocomotion(entry.stateContext, (entry.stateContext.flags & 0x10U) ? 1 : 0);
        break;
    case 2:
        return;
    case 3:
        shenApplyTranslationToAll(&entry.node->entity.node, entry.localPosition);
        if (entry.flags & 0x400U) {
            Vector3i rotation;
            std::memcpy(&rotation, &entry.euler, sizeof(rotation));
            charaSetWorldRot(entry.node, rotation);
            return;
        }
        break;
    case 4:
        if (CharacterControlModel *const control = FindCharacterControlModel(entry.node))
            control->flags &= ~(CCMF_ApplyGravity | CCMF_EvaluateMotion);
        shenApplyTranslationToAll(&entry.node->entity.node, entry.localPosition);
        break;
    case 5:
        ResumeNpcScheduleMotion(entry);
        break;
    case 6:
        entry.currentMotionId = SelectNpcSeatedIdleMotion(entry);
        break;
    case 8: {
        NpcAreaRouteState &state = *GetNpcAreaPointRouteState(entry.currentAreaPoint);
        if (entry.specialAnimationContext)
            entry.currentMotionId = npcResolveAnimationForRoute(state, entry);
        if (!entry.specialAnimationContext)
            entry.currentMotionId = npcResolveAnimationForRoute(state, entry);
        if (!entry.currentMotionId)
            entry.currentMotionId = SelectNpcIdleMotion(entry);
        ApplyNpcAreaMotion(entry, entry.currentMotionId);
        if (((entry.routeMotionState - 16) & 0xfb) == 0) {
            if (CharacterControlModel *const control = FindCharacterControlModel(entry.node))
                control->flags |= CCMF_StairMode;
            entry.commandFlags |= 0x800U;
        }
        break;
    }
    default:
        entry.currentMotionId = SelectNpcIdleMotion(entry);
        break;
    }
    mtwkRequestMotion(entry.motionWork, entry.currentMotionId, MotionRegion::LowerBody);
    Vector3i rotation;
    std::memcpy(&rotation, &entry.euler, sizeof(rotation));
    charaSetWorldRot(entry.node, rotation);
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// @verified - p
std::int64_t npcSetLock(shen_name character, std::int32_t preserveMotion) {
    if (!npcRegistryTask.current)
        return 0;
    for (std::size_t index = 0; index < npcRouteEntries.size(); ++index) {
        NpcRouteLiveEntry &entry = npcRouteEntries[index];
        if (entry.name.name != character.name)
            continue;
        if (ReadU32(entry.recordBase) == SHEN_NAME(MOVE))
            return 0;
        if (entry.flags & NRSF_AbstractActive) {
            npcPoolTarget += entry.streamCost;
            entry.flags &= ~(NRSF_AbstractActive | NRSF_UseHumansAfs);
            entry.controlFlags &= ~2U;
            if (!preserveMotion)
                ResumeNpcMotionAfterUnlock(entry);
            if (entry.node)
                SetFaceFlagsForChara_0(entry.node, FacialNodeOriginal);
        }
        return 1;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
std::int32_t EV_npcLockUnlock(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry || *reinterpret_cast<const std::uint32_t *>(entry->scriptRecord) == SHEN_NAME4('M', 'O', 'V', 'E'))
        return 0;
    if (!(entry->flags & 8U))
        return 1;
    npcPoolTarget += entry->streamCost;
    entry->flags &= 0xbffffff7U;
    entry->controlFlags &= ~2U;
    ResumeNpcMotionAfterUnlock(entry);
    if (entry->node)
        SelectCharacterFacialNode(entry->node, 0);
    return 1;
}
#else
std::int32_t npcSetLock(shen_name name, std::int32_t preserveMotion) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry || *reinterpret_cast<const std::uint32_t *>(entry->scriptRecord) == SHEN_NAME4('M', 'O', 'V', 'E'))
        return 0;
    if (!(entry->flags & 8U))
        return 1;
    npcPoolTarget += entry->streamCost;
    entry->flags &= 0xbffffff7U;
    entry->controlFlags &= ~2U;
    if (!preserveMotion)
        ResumeNpcMotionAfterUnlock(entry);
    if (entry->node)
        SelectCharacterFacialNode(entry->node, 0);
    return 1;
}

std::int32_t EV_npcLockUnlock(shen_name name) {
    return npcSetLock(name, 0);
}

std::int32_t EV_ReleaseNpcLockPreservingMotion(shen_name name) {
    return npcSetLock(name, 1);
}
#endif

#else

std::int64_t EV_npcLockUnlock(shen_name character) {
    return npcSetLock(character, 0);
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

std::int64_t EV_ReleaseNpcLockPreservingMotion(shen_name character) {
    return npcSetLock(character, 1);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t IsNpcRouteLoadedOrVisible(shen_name name) SHENMUE_NPC_NOEXCEPT {
    const NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return 0;
    if (entry->flags & 8U)
        return 1;
    return 0;
}

#else

// @verified - p
std::uint64_t IsNpcRouteLoadedOrVisible(shen_name character) {
    if (!npcRegistryTask.current)
        return 0;
    for (std::size_t index = 0; index < npcAuthoredEntryCount; ++index) {
        const NpcRouteLiveEntry &entry = npcRouteEntries[index];
        if (entry.name.name == character.name)
            return (entry.flags >> 3) & 1U;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t IsNpcRouteReloadPrepared(shen_name name) {
    const NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return 0;
    if (entry->flags & 0x40000000U)
        return 1;
    return 0;
}

std::int32_t PinNpcRouteStream(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return 0;
    if (!(entry->flags & 0x200U)) {
        entry->flags |= 0x200U;
        EV_ResetFreeTalkFlags();
        npcCrowdPhase = 0;
    }
    return 1;
}

std::int32_t UnpinNpcRouteStream(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return 0;
    entry->flags &= ~0x200U;
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t EV_npcUpdateFlags(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (entry && (entry->flags & 8U)) {
        entry->flags |= 0x80U;
        return 1;
    }
    return 0;
}

#else

// @verified - p
std::int64_t EV_npcUpdateFlags(shen_name character) {
    if (!npcRegistryTask.current)
        return 0;
    for (std::size_t index = 0; index < npcAuthoredEntryCount; ++index) {
        NpcRouteLiveEntry &entry = npcRouteEntries[index];
        if (entry.name.name != character.name)
            continue;
        if (!(entry.flags & 8U))
            return 0;
        entry.flags |= 0x80U;
        return 1;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t EV_npcUnknownFunc(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (entry && (entry->flags & 8U)) {
        entry->flags &= ~0x80U;
        return 1;
    }
    return 0;
}

#else

// @verified - p
std::int64_t EV_npcUnknownFunc(shen_name character) {
    if (!npcRegistryTask.current)
        return 0;
    for (std::size_t index = 0; index < npcAuthoredEntryCount; ++index) {
        NpcRouteLiveEntry &entry = npcRouteEntries[index];
        if (entry.name.name != character.name)
            continue;
        if (!(entry.flags & 8U))
            return 0;
        entry.flags &= ~0x80U;
        return 1;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t GetNpcScriptRouteCompletion(shen_name name) {
    const NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return 0;
    if (!(entry->flags & 8U))
        return 0;
    if (!(entry->flags & 0x80U))
        return 0;
    if (!(GetNpcAreaSpecialMotionFlags(*entry) & 0x80U))
        return 1;
    return 0;
}

#else

// @verified - p
std::uint32_t GetNpcScriptRouteCompletion(shen_name character) {
    if (!npcRegistryTask.current)
        return 0;
    for (std::size_t index = 0; index < npcAuthoredEntryCount; ++index) {
        const NpcRouteLiveEntry &entry = npcRouteEntries[index];
        if (entry.name.name != character.name)
            continue;
        if ((entry.flags & 0x88U) != 0x88U)
            return 0;
        return (GetNpcAreaSpecialMotionFlags(entry) ^ 0x80U) >> 7;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t EV_ResetFreeTalkFlags() {
    if (IsNpcRegistryTaskActive()) {
        ReleaseNpcTransitionHumanPackages();
        NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
        for (std::int32_t index = 0; index < npcAuthoredEntryCount; ++index, ++entry)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (!(entry->flags & 8U)) {
                if (!(entry->flags & 0x200U) && (entry->flags & 7U))
                    ReleaseNpcRouteStream(entry);
            }
#else
            SetNpcStreamLifecycleState(entry, 0);
#endif
    }
    return 1;
}

#else

std::int64_t EV_ResetFreeTalkFlags() {
    if (!npcRegistryTask.current)
        return 1;
    FlushQueuedLegacyDrawPasses();
    FlushQueuedStripType3Batches();
    ReleaseNpcTransitionHumanPackages();
    for (std::size_t index = 0; index < npcAuthoredEntryCount; ++index) {
        NpcRouteLiveEntry &entry = npcRouteEntries[index];
        NpcRouteRuntimeRecord &runtime = npcRouteRuntimeRecords[index];
        if (entry.loadHumanResult < 0) {
            entry.loadHumanResult = 8;
            if (runtime.streamState == NpcHumanStreamState::Missing)
                runtime.streamState = NpcHumanStreamState::Inactive;
        }
        if (!(entry.flags & (NRSF_AbstractActive | NRSF_Pinned)) && (entry.flags & 7U)) {
            FlushQueuedLegacyDrawPasses();
            ReleaseNpcRouteStream(entry, runtime, false);
        }
    }
    return 1;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// @verified - p
std::int64_t ResetNpcColdStreams() {
    if (!npcRegistryTask.current)
        return 1;
    FlushQueuedLegacyDrawPasses();
    FlushQueuedStripType3Batches();
    ReleaseNpcTransitionHumanPackages();
    for (std::size_t index = 0; index < npcAuthoredEntryCount; ++index) {
        NpcRouteLiveEntry &entry = npcRouteEntries[index];
        if (entry.stateContext.flags & 1U) {
            if ((entry.stateContext.flags & 0x300U) || (entry.stateContext.routeFlags & 0x10U))
                continue;
            if (!(entry.flags & 0x4000000U)) {
                SetNpcStreamLifecycleState(entry, 1);
                continue;
            }
        }
        if (static_cast<std::uint8_t>(entry.recordBase[0x0b]) & 0x10U)
            SetNpcStreamLifecycleState(entry, 1);
    }
    return 1;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// @verified - p
std::uint64_t SetNpcColdResetMode(std::uint32_t mode) {
    if (!mode)
        ResetNpcColdStreams();
    npcColdResetMode = mode;
    return mode;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t PrepareNpcAllFromArray() {
    std::int32_t released = 1;
    if (IsNpcRegistryTaskActive()) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (GetNpcNewLoadState())
#endif
        EV_NPC_NewLoadSw(0);
        ReleaseNpcTransitionHumanPackages();
        NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
        for (std::int32_t index = 0; index < npcAuthoredEntryCount; ++index, ++entry) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            const std::uint32_t flags = entry->flags;
            if (flags & 8U)
                continue;
            if ((flags & 0x200U) || !(flags & 7U))
                continue;
            if (flags & 1U)
                ReleaseNpcRouteStream(entry);
            else
                released = 0;
            if (entry->flags & 2U)
                BeginNpcRouteStreamOut(entry, 0);
            if (entry->flags & 4U)
                UpdateNpcStreamFade(entry);
#else
            if (!SetNpcStreamLifecycleState(entry, 1))
                released = 0;
#endif
        }
        return released;
    }
    return released;
}

#else

// Returns 1 once no unpinned, non-abstract stream is still live or fading out.
std::int32_t PrepareNpcAllFromArray() {
    std::int32_t released = 1;
    if (!npcRegistryTask.current)
        return released;
    if (GetNpcNewLoadState() != 0)
        EV_NPC_NewLoadSw(0);
    FlushQueuedLegacyDrawPasses();
    FlushQueuedStripType3Batches();
    ReleaseNpcTransitionHumanPackages();
    for (std::size_t index = 0; index < npcAuthoredEntryCount; ++index) {
        NpcRouteLiveEntry &entry = npcRouteEntries[index];
        NpcRouteRuntimeRecord &runtime = npcRouteRuntimeRecords[index];
        if (ReadNpcLiveField<std::int8_t>(entry, npcLoadHumanResultOffset) < 0) {
            WriteNpcLiveField<std::int8_t>(entry, npcLoadHumanResultOffset, 8);
            if (runtime.streamState == NpcHumanStreamState::Missing)
                runtime.streamState = NpcHumanStreamState::Inactive;
        }
        std::uint32_t pending = 4;
        if ((entry.flags & NRSF_AbstractActive) != 0) {
            pending = 2;
        } else if ((entry.flags & NRSF_Pinned) != 0) {
            pending = 3;
        } else if ((entry.flags & (NRSF_Requested | NRSF_Live | NRSF_FadeOut)) != 0) {
            FlushQueuedLegacyDrawPasses();
            pending = entry.flags & NRSF_Requested;
            if (pending != 0)
                ReleaseNpcRouteStream(entry, runtime, false);
            if ((entry.flags & (NRSF_Live | NRSF_AbstractActive | 0x10U)) == NRSF_Live) {
                entry.field335 = 0;
                entry.flags = (entry.flags & ~(NRSF_Live | NRSF_FadeOut)) | NRSF_FadeOut;
            }
            if ((entry.flags & NRSF_FadeOut) != 0)
                UpdateNpcStreamFade(entry);
        }
        if (pending == 0)
            released = 0;
    }
    return released;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// @verified - p
void EV_ReconfigureNpcRoutesForStoryStep() {
    if (!npcRegistryTask.current)
        return;
    EV_ResetFreeTalkFlags();
    WarmBootstrapNpcRoutes();
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

void ReleaseLoadedNpcTransitionPackages();

// @verified - d
std::int32_t npcReleaseUnusedStreams() {
    GetNpcNewLoadState();
    ReleaseLoadedNpcTransitionPackages();
    NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    for (std::int32_t index = 0; index < npcAuthoredEntryCount; ++index, ++entry)
        if (!(entry->flags & 8U)) {
            if (!(entry->flags & 0x200U) && (entry->flags & 1U))
                ReleaseNpcRouteStream(entry);
        }
    return 1;
}

#else

// Releases every unpinned, non-abstract stream that is still only requested.
std::int32_t npcReleaseUnusedStreams() {
    if (!npcRegistryTask.current)
        return 1;
    ReleaseReadyNpcTransitionHumanPackages();
    for (std::size_t index = 0; index < npcAuthoredEntryCount; ++index) {
        NpcRouteLiveEntry &entry = npcRouteEntries[index];
        NpcRouteRuntimeRecord &runtime = npcRouteRuntimeRecords[index];
        if (ReadNpcLiveField<std::int8_t>(entry, npcLoadHumanResultOffset) < 0) {
            WriteNpcLiveField<std::int8_t>(entry, npcLoadHumanResultOffset, 8);
            if (runtime.streamState == NpcHumanStreamState::Missing)
                runtime.streamState = NpcHumanStreamState::Inactive;
        }
        if ((entry.flags & (NRSF_AbstractActive | NRSF_Pinned)) == 0 && (entry.flags & (NRSF_Requested | NRSF_Live | NRSF_FadeOut)) != 0) {
            FlushQueuedLegacyDrawPasses();
            if (entry.flags & NRSF_Requested)
                ReleaseNpcRouteStream(entry, runtime, false);
        }
    }
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t EV_ForceLoadNpc(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (entry) {
        entry->flags &= ~0x1000U;
        return RequestNpcStreamLoad(entry);
    }
    if (npcLoadHuman(name, name, 0) > 0)
        return 1;
    return 0;
}

#else

std::int64_t EV_ForceLoadNpc(shen_name character) {
    if (npcRegistryTask.current) {
        for (std::size_t index = 0; index < npcRouteEntries.size(); ++index) {
            NpcRouteLiveEntry &entry = npcRouteEntries[index];
            if (entry.name.name != character.name)
                continue;
            entry.flags &= ~NRSF_StartHidden;
            return RequestNpcStreamLoad(entry);
        }
    }
    return npcLoadHuman(character, character, false) > 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t ReleaseNpcForRouteReload(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (entry) {
        entry->flags &= ~0x1000U;
        return RequestNpcStreamLoad(entry);
    }
    if (npcLoadHuman(name, name, 0x40000000U) > 0)
        return 1;
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::int32_t EV_npcStreamOrLoadHuman(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (entry) {
        entry->flags &= ~0x1000U;
        RequestNpcStreamLoad(entry);
    } else
        npcLastHumanLoadResult = npcLoadHuman(name, name, 0);
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
    if (g_renderCallbackState > 2)
        return 0;
#endif
    return npcLastHumanLoadResult;
}

#else

std::uint64_t EV_npcStreamOrLoadHuman(shen_name character) {
    if (npcRegistryTask.current) {
        for (std::size_t index = 0; index < npcRouteEntries.size(); ++index) {
            NpcRouteLiveEntry &entry = npcRouteEntries[index];
            if (entry.name.name != character.name)
                continue;
            entry.flags &= ~NRSF_StartHidden;
            RequestNpcStreamLoad(entry);
            return static_cast<std::uint32_t>(npcLastHumanLoadResult);
        }
    }
    npcLastHumanLoadResult = npcLoadHuman(character, character, false);
    return static_cast<std::uint32_t>(npcLastHumanLoadResult);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::int32_t ReleaseNpcForRouteReloadAndStoreCount(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (entry) {
        entry->flags &= ~0x1000U;
        RequestNpcStreamLoad(entry);
    } else
        npcLastHumanLoadResult = npcLoadHuman(name, name, 0x40000000U);
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
    if (g_renderCallbackState > 2)
        return 0;
#endif
    return npcLastHumanLoadResult;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t EV_npcFree(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return npcReleasePak(name);
    if (entry->flags & 7U)
        ReleaseNpcRouteStream(entry);
    return 1;
}

#else

std::int64_t EV_npcFree(shen_name character) {
    if (npcRegistryTask.current) {
        for (std::size_t index = 0; index < npcRouteEntries.size(); ++index) {
            NpcRouteLiveEntry &entry = npcRouteEntries[index];
            if (entry.name.name != character.name)
                continue;
            if (entry.flags & (NRSF_Requested | NRSF_Live | NRSF_FadeOut)) {
                ReleaseNpcRouteStream(entry, npcRouteRuntimeRecords[index], false);
            }
            return 1;
        }
    }
    return npcReleasePak(character);
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

void EV_SetAreaNpcLoadContext(const shen_name *characters, HLib::Task *startupTask, bool visible, bool lowQualityHands) {
    areaNpcLoadPhase = 0;
    g_usingCustomAuthorCharacterList = 0;
    areaNpcLoadCharacters = characters;
    areaNpcLoadStartupTask = startupTask;
    areaNpcLoadCharactersVisible = visible;
    areaNpcLoadLowQualityHands = lowQualityHands;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

void SetAreaNpcLowQualityHands(bool enabled) {
    areaNpcLoadLowQualityHands = enabled;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

void SetAreaNpcCharactersVisible(bool enabled) {
    areaNpcLoadCharactersVisible = enabled;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

void AssignAreaNpcLoadContext(const shen_name *characters, HLib::Task *startupTask) {
    areaNpcLoadPhase = 0;
    areaNpcLoadCharacters = characters;
    areaNpcLoadStartupTask = startupTask;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

namespace npc_package_detail {

std::int32_t FindConditionalNpcLoadSlot(shen_name name) {
    for (std::size_t index = 0; index < conditionalNpcLoadSlots.size(); ++index)
        if (conditionalNpcLoadSlots[index].character.name == name.name)
            return static_cast<std::int32_t>(index);
    return -1;
}
void ConditionalNpcLoadCheckCallback(void *data) {
    auto &work = *static_cast<ConditionalNpcLoadWork *>(data);
    for (std::int32_t index = 0; work.entries[index].character.name != 0xffffffffU; ++index) {
        const auto &entry = work.entries[index];
        const std::int32_t slot = FindConditionalNpcLoadSlot(entry.character);
        if (slot == -1 && !work.admitted[index] && (entry.storyFlag <= 0 || EV_GetShenmueFlag(entry.storyFlag)) && (!entry.condition || entry.condition())) {
            work.phase = 0;
            work.entryIndex = 0;
            EV_NPC_NewLoadSw(0);
            for (std::int32_t other = 0; work.entries[other].character.name != 0xffffffffU; ++other) {
                const shen_name name = work.entries[other].character;
                if (IsNpcLoadedOrVisible(name)) {
                    EV_npcLockUnlock(name);
                    EV_npcFree(name);
                    work.admitted[other] = 0;
                }
            }
            conditionalNpcLoadSlots.fill({});
            HLib::SetCurrentTaskTo(ConditionalNpcLoadCallback);
            return;
        }
        if (entry.storyFlag != -1) {
            const auto retire = [&] {
                const std::int32_t owned = FindConditionalNpcLoadSlot(entry.character);
                if (owned == -1)
                    return;
                if (conditionalNpcLoadSlots[owned].entryIndex == index) {
                    conditionalNpcLoadSlots[owned].character = {};
                    EV_npcLockUnlock(entry.character);
                    EV_npcFree(entry.character);
                }
                work.admitted[index] = 0;
            };
            if (!EV_GetShenmueFlag(entry.storyFlag))
                retire();
            if (entry.condition && !entry.condition())
                retire();
        }
    }
    conditionalNpcLoadsReady = 1;
}
void ConditionalNpcLoadCallback(void *data) {
    auto &work = *static_cast<ConditionalNpcLoadWork *>(data);
    const auto *entry = work.entries + work.entryIndex;
    if (!work.phase) {
        if (PrepareNpcAllFromArray())
            ++work.phase;
        return;
    }
    if (work.phase == 1) {
        for (; entry->character.name != 0xffffffffU; ++entry, ++work.entryIndex) {
            if (entry->storyFlag > 0 && !EV_GetShenmueFlag(entry->storyFlag))
                continue;
            if (!DoesScenarioCharacterExist(entry->character) || FindConditionalNpcLoadSlot(entry->character) == -1) {
                if (!entry->condition || entry->condition()) {
                    ++work.phase;
                    EV_CheckWarmStartNpcRoute(entry->character);
                    return;
                }
                work.admitted[work.entryIndex] = 0;
            }
        }
        EV_NPC_NewLoadSw(1);
        HLib::SetCurrentTaskTo(ConditionalNpcLoadCheckCallback);
        return;
    }
    if (work.phase == 2 && EV_ForceLoadNpc(entry->character)) {
        std::size_t slot = 0;
        while (conditionalNpcLoadSlots[slot].character.name)
            ++slot;
        conditionalNpcLoadSlots[slot] = {entry->character, work.entryIndex};
        EV_EnableCharacterDisplay(entry->character);
        EV_AT_SetPos(entry->character, EventTransformFlags::World | EventTransformFlags::AllAxes, entry->position);
        EV_AT_SetAngY(entry->character, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3i{0, entry->yaw, 0});
        if (entry->motion != 0xffffffffU)
            mtwkRequestMotion(
#if SHENMUE_IS_DC
charFindMotionwork
#else
FindMotionWork
#endif
(ctrlGetScenarioChara(entry->character)), static_cast<std::uint16_t>(entry->motion), MotionRegion::LowerBody);
        work.admitted[work.entryIndex++] = 1;
        work.phase = 1;
    }
}
} // namespace npc_package_detail

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

void ResetConditionalNpcLoads() {
    conditionalNpcLoadsReady = 0;
    conditionalNpcLoadSlots.fill({});
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

std::uint32_t AreConditionalNpcLoadsPending() {
    return conditionalNpcLoadsReady == 0;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

HLib::Task *QueueConditionalNpcLoads(const ConditionalNpcLoadEntry *entries) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(ConditionalNpcLoadCheckCallback, 4, 0x0b, sizeof(ConditionalNpcLoadWork), SHEN_NAME(EVNT));
    auto *const work = static_cast<ConditionalNpcLoadWork *>(HLib::GetTaskParameter(task));
    if (work) {
        *work = {};
        work->entries = entries;
        ResetConditionalNpcLoads();
        HLib::SetupTimedTask(task, 5);
    } else
        HLib::DestroyTaskInternal(task);
    return task;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

void AssignGenericNpcLoadContext(const shen_name *characters, HLib::Task *startupTask) {
    genericNpcLoadPhase = 0;
    genericNpcLoadCharacters = characters;
    genericNpcLoadStartupTask = startupTask;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

void SetGenericNpcLowQualityHands(bool enabled) {
    genericNpcLoadLowQualityHands = enabled;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

void ResetGenericEventNpcLoadState() {
    genericNpcLoadCharacters = nullptr;
    genericNpcLoadPhase = 0;
    genericNpcLoadLowQualityHands = 1;
    genericNpcLoadCharactersVisible = 1;
    genericNpcLoadStartupTask = nullptr;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

HLib::Task *Queue_EVT_UTL_LoadNPCChara(const shen_name *characters, HLib::Task *startupTask) {
    AssignGenericNpcLoadContext(characters, startupTask);
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    if (startupTask)
        HLib::SetupTimedTask(startupTask, 0);
    return HLib::EnqueueTaskWithoutParameter(EVT_UTL_LoadNPCChara_Callback_1, 6, 0x0b, static_cast<std::int32_t>(TASK_NPC_LOAD.name));
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

void ResetCompiledEventNpcLoadState() {
    areaNpcLoadPhase = 0;
    g_usingCustomAuthorCharacterList = 0;
    areaNpcLoadLowQualityHands = 1;
    areaNpcLoadCharactersVisible = 1;
    areaNpcLoadStartupTask = nullptr;
    areaNpcLoadCharacters = nullptr;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

HLib::Task *Queue_EVT_UTL_LoadNPCChara_3(const shen_name *characters, HLib::Task *startupTask) {
    areaNpcLoadCharacters = characters;
    areaNpcLoadPhase = 0;
    g_usingCustomAuthorCharacterList = 0;
    areaNpcLoadStartupTask = startupTask;
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    if (startupTask)
        HLib::SetupTimedTask(startupTask, 0);
    return HLib::EnqueueTaskWithoutParameter(EVT_UTL_LoadNPCChara_Callback_2, 6, 0x0b, static_cast<std::int32_t>(TASK_NPC_LOAD.name));
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// @verified - p
void EVT_UTL_LoadNPCChara_Callback_1(void *) {
    const shen_name character = *genericNpcLoadCharacters;
    if (!genericNpcLoadPhase) {
        EV_CheckWarmStartNpcRoute(character);
        (void)EV_ForceLoadNpc(character);
        genericNpcLoadPhase = 1;
        return;
    }
    if (!EV_ForceLoadNpc(character))
        return;
    if (genericNpcLoadCharactersVisible) {
        EV_EnableCharacterDisplay(character);
        EV_EnsureCharacterDraw(character);
    } else {
        EV_DisableCharacterDisplay(character);
        EV_ToggleCharacterFlag(character);
    }
    EV_SetCharaControllerFlags(character, ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetRefBoardParamsFor(character, 1);
    EV_SetCharacterAlphaEnabled(character, false);
    if (genericNpcLoadLowQualityHands)
        SetLowQualityHands(ctrlGetScenarioChara(character));
    ++genericNpcLoadCharacters;
    genericNpcLoadPhase = 0;
    if (genericNpcLoadCharacters->name == 0xffffffffU) {
        if (genericNpcLoadStartupTask)
            HLib::ResolveDeferredCallback(genericNpcLoadStartupTask);
        HLib::DestroyCurrentTask();
    }
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// @verified - p
void EnableAuthoredCharacterFlagsAndDisplay(shen_name character) {
    EV_EnableCharacterDisplay(character);
    EV_EnsureCharacterDraw(character);
    EV_SetCharaControllerFlags(character, ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetRefBoardParamsFor(character, 1);
    EV_SetCharacterAlphaEnabled(character, false);
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

void EVT_UTL_LoadNPCChara_Callback_2(void *taskData) {
    (void)taskData;
    const shen_name character = *areaNpcLoadCharacters;

    if (areaNpcLoadPhase != 0) {
        if (!EV_ForceLoadNpc(character))
            return;

        if (areaNpcLoadCharactersVisible != 0) {
            EnableAuthoredCharacterFlagsAndDisplay(character);
        } else {
            EV_DisableCharacterDisplay(character);
            EV_ToggleCharacterFlag(character);
            EV_SetCharaControllerFlags(character, ApplyGravity, NpcCharacterControllerState::Disabled);
            EV_SetCharaControllerFlags(character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
            EV_SetRefBoardParamsFor(character, 1);
            EV_SetCharacterAlphaEnabled(character, false);
        }

        if (areaNpcLoadLowQualityHands != 0) {
            SetLowQualityHands(ctrlGetScenarioChara(character));
        }

        ++areaNpcLoadCharacters;
        areaNpcLoadPhase = 0;
        if (areaNpcLoadCharacters->name == 0xffffffffU) {
            g_usingCustomAuthorCharacterList = 1;
            if (areaNpcLoadStartupTask)
                HLib::ResolveDeferredCallback(areaNpcLoadStartupTask);
            HLib::DestroyCurrentTask();
        }
        return;
    }

    EV_CheckWarmStartNpcRoute(character);
    EV_ForceLoadNpc(character);
    areaNpcLoadPhase = 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::uint32_t npcReleaseStreamsNearDoor(const Vector3 *point, float radius) {
    std::uint32_t released = 1;
    if (IsNpcRegistryTaskActive()) {
        if (GetNpcNewLoadState())
            EV_NPC_NewLoadSw(0);
        ReleaseNpcTransitionHumanPackages();
        std::int32_t cost = npcActiveStreamCost;
        NpcRouteLiveEntry *entry = npcCrowdHead;
        const float radiusSquared = radius * radius;
        for (; entry && cost; entry = entry->next) {
            if (!(entry->flags & 7U))
                continue;
            cost -= entry->streamCost;
            if (GetSquaredDistanceXZ(&entry->localPosition, point) > radiusSquared)
                continue;
            if (SetNpcStreamLifecycleState(entry, 1) == 0)
                released = 0;
        }
    }
    return released;
}
#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// Before a door entry, sends every streamed NPC within the radius of the point (XZ) back to
// its abstract route; 0 when one refused.
std::uint32_t npcReleaseStreamsNearDoor(const Vector3 *point, float radius) {
    std::uint32_t released = 1;
    if (!npcRegistryTask.current)
        return released;
    if (npcNewLoadState)
        EV_NPC_NewLoadSw(0);
    FlushQueuedLegacyDrawPasses();
    FlushQueuedStripType3Batches();
    ReleaseNpcTransitionHumanPackages();
    std::int32_t cost = npcActiveStreamCost;
    const float radiusSquared = radius * radius;
    for (NpcRouteLiveEntry *entry = npcCrowdHead; entry && cost; entry = entry->next) {
        if (!(entry->flags & 7U))
            continue;
        cost -= entry->streamCost;
        const float dx = entry->localPosition.x - point->x;
        const float dz = entry->localPosition.z - point->z;
        if (dx * dx + dz * dz <= radiusSquared && SetNpcStreamLifecycleState(*entry, 1) == 0)
            released = 0;
    }
    return released;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t NpcWait() SHENMUE_NPC_NOEXCEPT {
    if (!IsNpcRegistryTaskActive())
        return 0;
    if (!npcReloadPassStarted)
        return 1;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (npcWaitBypassActive)
        return 1;
    if (npcWaitSawLoadFailure)
        return 0;
    if (static_cast<std::int32_t>(++npcWaitFrames) > 150)
        return 0;
#endif
    const NpcRouteLiveEntry *entry = reinterpret_cast<const NpcRouteLiveEntry *>(npcEntryStorage);
    for (std::int32_t index = 0; index < npcAuthoredEntryCount; ++index, ++entry)
        if (!(entry->flags & 8U) && (entry->flags & 1U))
            return 1;
    return 0;
}

#else

// @verified - p
bool NpcWait() {
    if (!npcRegistryTask.current)
        return false;
    if (!npcReloadPassStarted || npcWaitBypassActive)
        return true;
    if (npcWaitSawLoadFailure || static_cast<std::int32_t>(++npcWaitFrames) > 150)
        return false;
    for (std::size_t index = 0; index < npcAuthoredEntryCount; ++index) {
        const NpcRouteLiveEntry &entry = npcRouteEntries[index];
        if (!(entry.flags & NRSF_AbstractActive) && (entry.flags & NRSF_Requested))
            return true;
    }
    return false;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

void FreeNpcRegistryTask() {
    FreeNpcRouteLiveEntries();
    areaNpcLoadCharacters = nullptr;
    areaNpcLoadStartupTask = nullptr;
    areaNpcLoadPhase = 0;
    HLib::Task *const pending = npcRegistryTask.pending;
    HLib::Task *const current = npcRegistryTask.current;
    npcRegistryTask = {};
    if (pending)
        HLib::DestroyTask(pending);
    if (current && current != pending)
        HLib::DestroyTask(current);
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

std::int32_t npcSetAreaName(shen_name area, const Vector3 *center, float radius, std::int32_t enabled) {
    if (!npcRegistryTask.current)
        return 0;

    if (enabled == 1) {
        for (NpcNoSpawnArea &slot : npcRegistryTask.areas) {
            if (slot.name.name != 0)
                continue;
            ++npcRegistryTask.areaCount;
            slot = NpcNoSpawnArea{area, *center, radius};
            return 1;
        }
        return 0;
    }

    for (NpcNoSpawnArea &slot : npcRegistryTask.areas) {
        if (slot.name.name != area.name)
            continue;
        --npcRegistryTask.areaCount;
        slot.name = {};
        return 1;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t CountNpcLiveStreams() SHENMUE_NPC_NOEXCEPT {
    if (!IsNpcRegistryTaskActive() || !npcReloadPassStarted)
        return 0;
    std::int32_t count = 0;
    const NpcRouteLiveEntry *entry = reinterpret_cast<const NpcRouteLiveEntry *>(npcEntryStorage);
    for (std::int32_t index = 0; index < npcAuthoredEntryCount; ++index, ++entry)
        if (entry->flags & 2U)
            ++count;
    return count;
}

#else

std::uint64_t CountNpcLiveStreams() {
    if (!npcRegistryTask.current || !npcReloadPassStarted)
        return 0;
    std::uint32_t count = 0;
    for (std::size_t index = 0; index < npcAuthoredEntryCount; ++index)
        if (npcRouteEntries[index].flags & NRSF_Live)
            ++count;
    return count;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void SimulateNpcScheduleTime(std::int32_t startTime, std::int32_t endTime, std::int32_t onlyUninitialized) {
    NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    ActivateNpcAreaRoutes(0);
    npcScheduleSimulationActive = 1;
    npcSimulationTime = endTime;
    for (std::int32_t index = 0; index < npcAuthoredEntryCount; ++index, ++entry) {
        if ((onlyUninitialized && (entry->scriptRecord[0x0b] & 1U)) || (entry->flags & 0x10000000U))
            continue;
        npcSimulationStop = 0;
        for (std::int32_t time = startTime; time < endTime; ++time) {
            npcRouteBuildCount = 0; InterpretNpcScheduleEntry(entry, time);
            if (entry->routeMotionState != 23) {
                if (entry->commandFlags & 0x80U) break;
                if (entry->retained2d0 || entry->routeMotionState == 4) break;
            }
            if (npcSimulationStop == 1) break;
            if (onlyUninitialized && time % 300 == 0) {
                npcSimDeltaTime = *reinterpret_cast<volatile std::uint32_t *>(kFrameTimerCounterRegister);
                if (IsLoadingDrawActive() && static_cast<float>(npcPresentedTime - npcSimDeltaTime) / 12.5f > 15000.0f) {
                    DrawLoadingModes();
                    dc::sdk::SubmitFrame();
                    npcPresentedTime = *reinterpret_cast<volatile std::uint32_t *>(kFrameTimerCounterRegister);
                }
            }
        }
    }
    npcScheduleSimulationActive = 0;
    npcSimulationStop = 0;
    ActivateNpcAreaRoutes(1);
#else
    std::uint32_t frameTime;
    ActivateNpcAreaRoutes(0);
    npcScheduleSimulationActive = 1;
    npcSimulationTime = endTime;
    for (std::int32_t index = 0; index < npcAuthoredEntryCount; ++index, ++entry) {
        if ((entry->flags & 0x100000U) || (onlyUninitialized && (entry->scriptRecord[0x0b] & 1U)))
            continue;
        if (entry->flags & 0x10000000U) {
            entry->flags &= ~0x10000000U;
            continue;
        }
        npcSimulationSinglePass = 1;
        npcSimulationStop = 0;
        for (std::int32_t time = startTime; time < endTime; ++time) {
            npcRouteBuildCount = 0;
            InterpretNpcScheduleEntry(entry, time);
            if (entry->commandFlags & 0x80U)
                break;
            if (npcSimulationStop == 1)
                break;
            if (onlyUninitialized && time % 300 == 0) {
                frameTime = *reinterpret_cast<volatile std::uint32_t *>(kFrameTimerCounterRegister);
                npcSimDeltaTime = frameTime;
                if (IsLoadingDrawActive() && static_cast<float>(npcPresentedTime - npcSimDeltaTime) / 12.5f > 15000.0f) {
                    DrawLoadingModes();
                    dc::sdk::SubmitFrame();
                    npcPresentedTime = *reinterpret_cast<volatile std::uint32_t *>(kFrameTimerCounterRegister);
                }
            }
        }
    }
    npcScheduleSimulationActive = 0;
    npcSimulationSinglePass = 0;
    npcSimulationStop = 0;
    ActivateNpcAreaRoutes(1);
#endif
}
#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

std::uint64_t IsNpcLoadedOrVisible(shen_name character) {
    if (!npcRegistryTask.current)
        return 0;
    for (std::size_t index = 0; index < npcRouteEntries.size(); ++index) {
        const NpcRouteLiveEntry &entry = npcRouteEntries[index];
        if (entry.name.name == character.name)
            return (entry.flags & NRSF_AbstractActive) != 0;
    }
    return 0;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

std::uint64_t IsNpcUsingHumansAfs(shen_name character) {
    if (!npcRegistryTask.current)
        return 0;
    for (std::size_t index = 0; index < npcRouteEntries.size(); ++index) {
        const NpcRouteLiveEntry &entry = npcRouteEntries[index];
        if (entry.name.name == character.name)
            return (entry.flags & NRSF_UseHumansAfs) != 0;
    }
    return 0;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

std::int64_t EV_ForceLoadNpcFromHumans(shen_name character) {
    if (npcRegistryTask.current) {
        for (std::size_t index = 0; index < npcRouteEntries.size(); ++index) {
            NpcRouteLiveEntry &entry = npcRouteEntries[index];
            if (entry.name.name != character.name)
                continue;
            entry.flags &= ~NRSF_StartHidden;
            return RequestNpcStreamLoad(entry);
        }
    }
    return npcLoadHuman(character, character, true) > 0;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

std::uint64_t EV_npcStreamOrLoadHumanFromHumans(shen_name character) {
    if (npcRegistryTask.current) {
        for (std::size_t index = 0; index < npcRouteEntries.size(); ++index) {
            NpcRouteLiveEntry &entry = npcRouteEntries[index];
            if (entry.name.name != character.name)
                continue;
            entry.flags &= ~NRSF_StartHidden;
            RequestNpcStreamLoad(entry);
            return static_cast<std::uint32_t>(npcLastHumanLoadResult);
        }
    }
    npcLastHumanLoadResult = npcLoadHuman(character, character, true);
    return static_cast<std::uint32_t>(npcLastHumanLoadResult);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
void SaveNpcDateTime() {
    shenGetCurrentDateTime(npcSavedDateTime);
    npcSetCurrentTimeSimStateEnabled();
}
#else
// @verified - d
void SaveNpcDateTime() {
    if (npcGetCurrentTimeSimState() != 1) {
        shenGetCurrentDateTime(npcSavedDateTime);
        npcSetCurrentTimeSimStateEnabled();
    }
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
void npcAdvanceTime(std::int32_t hour, std::int32_t minute) {
    SimulateNpcScheduleTime((npcSavedDateTime.hour * 3600 + npcSavedDateTime.minute * 60) * 2, (hour * 3600 + minute * 60) * 2, 0);
    ResetCurrentTimeSimState();
}
#else
// @verified - d
void npcAdvanceTime(std::int32_t hour, std::int32_t minute) {
    if (!npcGetCurrentTimeSimState())
        return;
    if (hour < 0 || minute < 0) {
        DateTime now;
        shenGetCurrentDateTime(now);
        hour = now.hour;
        minute = now.minute;
    }
    SimulateNpcScheduleTime((npcSavedDateTime.hour * 3600 + npcSavedDateTime.minute * 60) * 2, (hour * 3600 + minute * 60) * 2, 0);
    ResetCurrentTimeSimState();
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT {
    if (!IsNpcRegistryTaskActive())
        return SHENMUE_NPC_NULL;
    NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    for (std::int32_t index = 0; index < npcRouteEntryCount; ++index, ++entry)
        if (name == entry->name)
            return entry;
    return SHENMUE_NPC_NULL;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void InitializeNpcEntryStorage() {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    npcEntryStorage = static_cast<std::byte *>(HLib::AllocateStaticOrDynamicBlock(kNpcEntryMemoryBytes, NPC_ENTRY_MEMORY));
    HLib::SetTaskDataMotionFlag(npcEntryStorage);
#else
    const std::int16_t capacities[5] = {473, 473, 473, 320, 51};
    npcEntryCapacity = capacities[g_loadedActNumber] + 6;
    npcEntryStorage = static_cast<std::byte *>(HLib::AllocateStaticOrDynamicBlock(npcEntryCapacity * sizeof(NpcRouteLiveEntry) + 4, NPC_ENTRY_MEMORY));
    HLib::SetTaskDataMotionFlag(npcEntryStorage);
    npcSlotFlags = static_cast<std::uint8_t *>(HLib::AllocateStaticOrDynamicBlock(npcEntryCapacity, SHEN_NAME4('N', 'P', 'C', 'S')));
    HLib::SetTaskDataMotionFlag(npcSlotFlags);
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void InitializeNpcInterpreterState(NpcRouteLiveEntry *entry, std::int32_t slot) {
    static std::byte npcFallbackScriptRecord[0x38] = {'M', 'O', 'V', 'E', 0, 20, 1, 1};
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::byte *const record = entry->scriptRecord;
#else
    NpcRouteLiveEntry *previous = 0, *next = 0;
    std::byte *const record = entry->scriptRecord;
    if (slot < 0) {
        previous = entry->previous;
        next = entry->next;
    }
#endif
    std::memset(entry, 0, sizeof(*entry));
    entry->scheduleProgress = 0;
    entry->liveState = 0;
    if (slot >= 0) {
        if (!slot)
            entry->previous = 0;
        else
            entry->previous = entry + -1;
        if (slot == npcRouteEntryCount - 1)
            entry->next = 0;
        else
            entry->next = entry + 1;
        entry->poolIndex = slot;
    }
    entry->motionSpeed = 1.0f;
    InitializeNpcRouteContext(entry);
    entry->streamCost = 2;
    if (slot >= npcAuthoredEntryCount) {
        entry->scriptRecord = npcFallbackScriptRecord;
        entry->name = shen_name(SHEN_NAME4('M', 'O', 'V', 'E'));
        entry->humanPackageIndex = static_cast<std::int16_t>(slot);
        entry->flags |= 8U;
        entry->streamSortKey = 1000.0f;
        entry->liveState = 1;
    } else {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        entry->scriptRecord = slot < 0 ? record : npcScheduleRecords[slot];
#else
        if (slot >= 0)
            entry->scriptRecord = npcScheduleRecords[slot];
        else {
            entry->scriptRecord = record;
            entry->previous = previous;
            entry->next = next;
        }
#endif
        entry->name = *reinterpret_cast<const shen_name *>(entry->scriptRecord);
        if (entry->name == SHEN_NAME4('R', 'E', 'N', '_') || entry->name == SHEN_NAME4('S', 'I', 'N', '_') || entry->name == SHEN_NAME4('W', 'O', 'N', '_') ||
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            entry->name == SHEN_NAME4('S', 'A', 'M', '_') || entry->name == SHEN_NAME4('L', 'L', 'Y', '_') ||
#endif
            entry->name == SHEN_NAME4('S', 'Y', 'E', '_') || entry->name == SHEN_NAME4('Y', 'U', 'A', '_'))
            entry->flags |= 0x4000000U;
        entry->humanPackageIndex = static_cast<std::int16_t>(npcLoadFromPak(entry->name));
        entry->currentAreaPoint = *reinterpret_cast<const std::int16_t *>(entry->scriptRecord + 0x0c);
        entry->currentCommand = entry->scriptRecord + 0x38;
    }
    entry->branchCommandStart = entry->currentCommand;
    for (std::int32_t index = 0; index < 4; ++index)
        entry->localBranches[index].packedCondition = 0xffffffffU;
    entry->loadHumanName = entry->name;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    *reinterpret_cast<std::int8_t *>(&entry->retained31c) = -1;
#else
    entry->retained31c = -1;
#endif
    entry->routeMotionState = 23;
    entry->primarySlotIndex = -1;
    entry->ownerRowIndex = -1;
    entry->nextOwnerRowIndex = -1;
    entry->controlRowIndex = -1;
    entry->nextControlRowIndex = -1;
    entry->loadHumanResult = 8;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

bool InitializeNpcAreaRoute(NpcRouteLiveEntry *entry);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
inline void YieldNpcLoadingPresentation() {
    npcSimDeltaTime = *reinterpret_cast<volatile std::uint32_t *>(kFrameTimerCounterRegister);
    if (IsLoadingDrawActive() && static_cast<float>(npcPresentedTime - npcSimDeltaTime) / 12.5f > 15000.0f) {
        DrawLoadingModes();
        dc::sdk::SubmitFrame();
        npcPresentedTime = *reinterpret_cast<volatile std::uint32_t *>(kFrameTimerCounterRegister);
    }
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void ResetNpcRuntime() {
    npcRouteTableReady = 0;
    npcReloadPassStarted = 0;
    npcScheduleSimulationActive = 0;
    npcAuthoredEntryCount = npcScheduleRecordCount;
    npcRouteEntryCount = npcScheduleRecordCount + 6;
#else
void ResetNpcRuntime(std::int32_t reload) {
    extern std::uint32_t npcWaitFrames, npcColdResetMode;
    if (!reload) {
        npcRouteTableReady = 0;
        npcReloadPassStarted = 0;
        npcScheduleSimulationActive = 0;
        npcColdResetMode = 1;
        npcAuthoredEntryCount = npcScheduleRecordCount;
        npcRouteEntryCount = npcScheduleRecordCount + 6;
    }
    npcPositionQueryMode = 0;
    npcWaitFrames = 0;
#endif
    npcActiveStreamCost = 0;
    npcFrameCount = 0;
    npcStreamThrottle = 0.0f;
    npcCrowdPhase = 0;
    npcCrowdHead = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    npcCrowdBookmark = npcCrowdHead;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    npcPositionQueryMode = 0;
#endif
    npcTimedMotionCount = 0;
    for (std::int32_t index = 0; index < 2; ++index)
        npcTimedMotionSlots[index].occupied = 0;
    npcPresentedTime = *reinterpret_cast<volatile std::uint32_t *>(kFrameTimerCounterRegister);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ResetNpcDeferredBranches() {
    NpcGlobalBranchTrigger *trigger = npcGlobalBranchTriggers;
    for (std::int32_t index = 0; index < 16; ++index, ++trigger)
        trigger->packedCondition = 0xffffffffU;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void UpdateNpcStreamThrottle(std::int32_t forceForecast) {
    shenGetCurrentDateTime(npcCurrentDateTime);
    const std::int32_t seconds = ComputeSecondsSince1980(npcCurrentDateTime);
    npcCurrentSeconds = seconds;
    if (forceForecast || static_cast<std::int32_t>(npcFrameCount) % 7200 == 0)
        npcEndOfDayWeatherForecast = GetMaximumWeatherRainForecast((23 - npcCurrentDateTime.hour) * 60 + (59 - npcCurrentDateTime.minute));
    npcCurrentRain = GetWeatherPressure();
    if (!(npcCurrentRain < 0.15f))
        npcCloudyState = 1;
    else
        npcCloudyState = 0;
    if (static_cast<std::int32_t>(npcFrameCount) % 120 == 0 && GetNpcAreaRouteStoreCount())
        npcHalfHourWeatherForecast = GetMaximumWeatherRainForecast(60);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ClearNpcDeferredBranches(NpcRouteLiveEntry *entry) {
    entry->localBranchCount = 0;
    std::int32_t index;
    for (index = 0; index < 4; ++index)
        entry->localBranches[index].packedCondition = 0xffffffffU;
    NpcGlobalBranchTrigger *trigger = npcGlobalBranchTriggers;
    for (index = 0; entry->globalBranchCount && index < 16; ++index, ++trigger) {
        if (trigger->packedCondition != 0xffffffffU && trigger->owner == entry->name) {
            trigger->packedCondition = 0xffffffffU;
            --entry->globalBranchCount;
        }
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
void InitializeNpcRouteEntries(std::byte * SHENMUE_DC_PTR32 *records, NpcRouteSpline *routes, std::int32_t reload) {
    std::int32_t index;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    ResetNpcRuntime();
#else
    ResetNpcRuntime(reload);
#endif
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    shenGetCurrentDateTime(npcCurrentDateTime);
    const std::int32_t seconds = ComputeSecondsSince1980(npcCurrentDateTime);
    npcCurrentSeconds = seconds;
    npcEndOfDayWeatherForecast = GetMaximumWeatherRainForecast((23 - npcCurrentDateTime.hour) * 60 + (59 - npcCurrentDateTime.minute));
    npcHalfHourWeatherForecast = GetMaximumWeatherRainForecast(30);
    ResetNpcDeferredBranches();
#endif
    if (!reload) {
        npcScheduleRecords = records;
        for (index = 0; index < npcAuthoredEntryCount; ++index)
            npcScheduleRecords[index] += reinterpret_cast<std::uintptr_t>(npcScheduleRecords);
        LoadNPCFiles(routes);
    }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    UpdateNpcStreamThrottle(1);
    ResetNpcDeferredBranches();
#endif
    NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    for (index = 0; index < npcRouteEntryCount; ++index, ++entry) {
        if (reload)
            ClearNpcAreaRouteForEntry(entry);
        InitializeNpcInterpreterState(entry, index);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        npcSlotFlags[index] = 0;
#else
        npcSlotFlags[index] = entry->flags & 0x4000000U ? 8 : 0;
#endif
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if ((entry->scriptRecord[0x0b] & 8U) && npcEndOfDayWeatherForecast >= 0.15f) {
            entry->flags |= 0x100000U;
            *reinterpret_cast<float *>(reinterpret_cast<std::byte *>(entry) + 0x36c) = -10000.0f;
        }
#endif
        YieldNpcLoadingPresentation();
    }
    reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage)->previous = 0;
    (reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage) + npcRouteEntryCount - 1)->next = 0;
    if (!reload)
        RestorePendingNpcScheduleSeeds(2 * (npcCurrentDateTime.hour * 3600 + npcCurrentDateTime.minute * 60));
    SimulateNpcScheduleTime(0xe100, 2 * (npcCurrentDateTime.hour * 3600 + npcCurrentDateTime.minute * 60), 1);
    entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    for (index = 0; index < npcAuthoredEntryCount; ++index, ++entry) {
        if ((entry->scriptRecord[0x0b] & 1U) == 0)
            entry->flags |= 0x10000U;
        else
            reinterpret_cast<std::int8_t *>(entry->scriptRecord)[0x0b] &= ~1;
    }
}
#else
void BindNpcRouteCharacter(NpcRouteLiveEntry *entry, std::int32_t rebinding);
Character *scenFindChara(HLib::Task *scenarioTask, shen_name name);

// @verified - d
void InitializeNpcRouteEntries(std::byte **records, NpcRouteSpline *routes, std::int32_t reload) {
    std::uint32_t retained = 0;
    std::int32_t index;
    ResetNpcRuntime(reload);
    if (!reload) {
        npcScheduleRecords = records;
        for (index = 0; index < npcAuthoredEntryCount; ++index)
            npcScheduleRecords[index] += reinterpret_cast<std::uintptr_t>(npcScheduleRecords);
        LoadNPCFiles(routes);
    }
    UpdateNpcStreamThrottle(1);
    ResetNpcDeferredBranches();
    NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    for (index = 0; index < npcRouteEntryCount; ++index, ++entry) {
        if (reload) {
            retained = entry->flags & 0x208U;
            if (entry->flags & 8U)
                EV_ReleaseNpcLockPreservingMotion(entry->name);
            entry->node = 0;
            ClearNpcAreaRouteForEntry(entry);
        }
        InitializeNpcInterpreterState(entry, index);
        if (entry->flags & 0x4000000U)
            npcSlotFlags[index] = 8;
        else
            npcSlotFlags[index] = 0;
        YieldNpcLoadingPresentation();
        if (reload) {
            if (retained & 8U) {
                WarmStartNpcRoute(entry->name);
                MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
                entry->node = scenFindChara(control->scenarioTask, entry->name);
                if (entry->node) {
                    npcActiveStreamCost += entry->streamCost;
                    entry->loadHumanResult = 1;
                    BindNpcRouteCharacter(entry, 1);
                }
            }
            entry->flags |= retained;
        }
    }
    reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage)->previous = 0;
    (reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage) + npcRouteEntryCount - 1)->next = 0;
    if (!reload)
        RestorePendingNpcScheduleSeeds(2 * (npcCurrentDateTime.hour * 3600 + npcCurrentDateTime.minute * 60));
    std::int32_t hour = npcCurrentDateTime.hour;
    if (!reload) {
        if (hour <= 6 && npcCurrentDateTime.minute <= 29)
            hour += 24;
        SimulateNpcScheduleTime(0xd2f0, 2 * (hour * 3600 + npcCurrentDateTime.minute * 60), 1);
    } else
        SimulateNpcScheduleTime(0xd278, 0xd2f0, 1);
    entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    for (index = 0; index < npcAuthoredEntryCount; ++index, ++entry) {
        if (entry->flags & 0x10000000U)
            entry->flags &= ~0x10000000U;
        reinterpret_cast<std::int8_t *>(entry->scriptRecord)[0x0b] &= ~1;
    }
}
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void RegisterAuthoredNpcEntries(std::byte * SHENMUE_DC_PTR32 *records, NpcRouteSpline *routes) {
    npcSpecialMotionEpoch = static_cast<std::uint32_t>(GetScenarioByteStat(0x30)) * 0x1000000U +
        static_cast<std::uint32_t>(GetScenarioByteStat(0x31)) * 0x10000U + static_cast<std::uint32_t>(GetScenarioByteStat(0x20)) * 0x100U +
        GetScenarioByteStat(0x21);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    npcSpecialMotionFarCount = 0;
#endif
    InitializeNpcRouteEntries(records, routes, 0);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void ReinitializeNpcRouteEntries() {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (!IsNpcRegistryTaskActive())
        return;
    EV_ResetFreeTalkFlags();
#endif
    InitializeNpcRouteEntries(0, 0, 1);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
void PlaceNpcOutsideDoor(NpcRouteLiveEntry *entry) {
    entry->flags &= ~0x800U;
    if (GetNpcAreaPointRouteState(entry->currentAreaPoint))
        return;
    const std::int32_t door = static_cast<std::int32_t>(GetNpcAreaPointOwnerName(entry->currentAreaPoint));
    if (!door)
        return;
    Vector3 target;
    if (!ComputeDoorIngress(door, &entry->localPosition, &target))
        return;
    ComputeDoorEgress(door, &entry->localPosition, &target);
    entry->localPosition = target;
    entry->worldPosition = target;
    entry->worldPosition.x += npcRouteOrigin.x;
    entry->worldPosition.z += npcRouteOrigin.z;
    entry->flags |= 0x800U;
}
#else
void PlaceNpcOutsideDoor(NpcRouteLiveEntry *entry) {
    std::int32_t door;
    Vector3 target;
    entry->flags &= ~0x800U;
    if (!GetNpcAreaPointRouteState(entry->currentAreaPoint) && (door = static_cast<std::int32_t>(GetNpcAreaPointOwnerName(entry->currentAreaPoint)))) {
        if (!ComputeDoorIngress(door, &entry->localPosition, &target))
            return;
        ComputeDoorEgress(door, &entry->localPosition, &target);
        entry->localPosition = target;
        entry->worldPosition = target;
        entry->worldPosition.x += npcRouteOrigin.x;
        entry->worldPosition.z += npcRouteOrigin.z;
        entry->flags |= 0x800U;
        if (entry->node)
            SetCharacterType(entry->node, 3);
    } else if (entry->node)
        SetCharacterType(entry->node, 0);
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void RebuildNpcRuntimeAfterReload() {
    if (!npcFrameCount)
        return;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    ResetNpcRuntime();
#else
    ResetNpcRuntime(0);
#endif
    ActivateNpcAreaRoutes(1);
    float offset = 0.0f;
    const std::int32_t *table;
    const std::int32_t *pair;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    switch (GetNpcScheduleVersion()) {
    case 4: {
        std::int32_t selected = 0;
        table = reinterpret_cast<const std::int32_t *>(GetNpcScheduleEntryData());
        while (table[0]) {
            const std::int32_t count = table[1];
            if (static_cast<std::uint32_t>(table[0]) == npcLoadedArea) {
                pair = table + 2;
                for (std::int32_t index = 0; index < count; ++index, pair += 2) {
                    if (g_entryPoint == pair[0]) {
                        offset = *reinterpret_cast<const float *>(pair + 1);
                        selected = 1;
                        break;
                    }
                }
            }
            if (selected == 1)
                break;
            table += count * 2 + 2;
        }
        break;
    }
    case 3:
        pair = reinterpret_cast<const std::int32_t *>(GetNpcScheduleEntryData());
        while (pair[0] != -1) {
            if (g_entryPoint == pair[0]) {
                offset = *reinterpret_cast<const float *>(pair + 1);
                break;
            }
            pair += 2;
        }
        break;
    }
#else
    if (GetNpcScheduleVersion() == 4) {
        std::int32_t selected = 0;
        table = reinterpret_cast<const std::int32_t *>(GetNpcScheduleEntryData());
        while (table[0]) {
            const std::int32_t count = table[1];
            if (static_cast<std::uint32_t>(table[0]) == npcLoadedArea) {
                pair = table + 2;
                for (std::int32_t index = 0; index < count; ++index, pair += 2) {
                    if (g_entryPoint == pair[0]) {
                        offset = *reinterpret_cast<const float *>(pair + 1);
                        selected = 1;
                        break;
                    }
                }
            }
            if (selected == 1)
                break;
            table += count * 2 + 2;
        }
    }
#endif
    NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    for (std::int32_t index = 0; index < npcRouteEntryCount; ++index, ++entry) {
        const std::int32_t changed = NpcRouteConditionsChanged(entry);
        const std::int8_t oldFlags = static_cast<std::int8_t>(npcSlotFlags[index]);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        npcSlotFlags[index] = 0;
#else
        if (entry->flags & 0x4000000U)
            npcSlotFlags[index] = 8;
        else
            npcSlotFlags[index] = 0;
#endif
        const NpcRouteStateContextPrefix *context = &entry->stateContext;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (index < npcAuthoredEntryCount && changed == 1 && !(context->flags & 0x100U)) {
#else
        if (index < npcAuthoredEntryCount && changed == 1 && !(context->flags & 0x300U)) {
#endif
            if (entry->stateContext.otherName)
                ReleaseDoor(entry->stateContext.otherName, entry->stateContext.scriptOwner);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            entry->node = 0;
#endif
            ClearNpcAreaRouteForEntry(entry);
            ClearNpcDeferredBranches(entry);
            InitializeNpcInterpreterState(entry, index);
        } else {
            entry->node = 0;
            entry->motionWork = 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            entry->timedMotionHandle = 0;
            entry->flags &= 0xdfffffe8U;
#else
            entry->stateContext.motionWork = 0;
            entry->timedMotionHandle = 0;
            entry->flags &= 0x5dffffe8U;
#endif
            entry->streamRouteChangeKind = 0;
            entry->previous = entry - 1;
            entry->next = entry + 1;
            entry->loadHumanResult = 8;
            entry->localPosition = entry->worldPosition;
            entry->localPosition.x -= npcRouteOrigin.x;
            entry->localPosition.z -= npcRouteOrigin.z;
            if (entry->flags & 0xa000U)
                entry->localPosition.y = entry->forcedY;
            else
                FindNpcIntersectionInScene(entry->localPosition, entry->packedMoveFlags);
            entry->worldPosition = entry->localPosition;
            entry->worldPosition.x += npcRouteOrigin.x;
            entry->worldPosition.z += npcRouteOrigin.z;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (entry->alternatePosition.x != 0.0f || entry->alternatePosition.z != 0.0f) {
                entry->alternatePosition = entry->alternateWorldPosition;
                entry->alternatePosition.x -= npcRouteOrigin.x;
                entry->alternatePosition.z -= npcRouteOrigin.z;
                if (std::fabs(entry->alternatePosition.y) < 0.00000011920928955078125f) {
                    FindNpcIntersectionInScene(entry->alternatePosition, entry->packedMoveFlags);
                    if (entry->flags & 0xa000U)
                        entry->alternatePosition.y = entry->forcedY;
                    entry->alternateWorldPosition = entry->alternatePosition;
                    entry->alternateWorldPosition.x += npcRouteOrigin.x;
                    entry->alternateWorldPosition.z += npcRouteOrigin.z;
                }
            }
#endif
            RebuildNpcRouteContextAfterReload(&entry->stateContext, oldFlags, offset);
            if (static_cast<std::int8_t>(entry->liveState) == NpcLiveAreaRoute) {
                if (GetNpcAreaPointRouteState(entry->currentAreaPoint)->flags & 8U)
                    npcSlotFlags[entry->poolIndex] |= 4U;
            } else if (!(entry->flags & 0x800U))
                PlaceNpcOutsideDoor(entry);
            if (static_cast<std::int8_t>(entry->liveState) != NpcLiveAreaRoute)
                npcSlotFlags[entry->poolIndex] &= ~4U;
        }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if ((entry->scriptRecord[0x0b] & 8U) && npcEndOfDayWeatherForecast >= 0.15f) {
            entry->flags |= 0x100000U;
            *reinterpret_cast<float *>(reinterpret_cast<std::byte *>(entry) + 0x36c) = -10000.0f;
        } else if (entry->flags & 0x100000U) {
            entry->flags &= ~0x100000U;
            *reinterpret_cast<float *>(reinterpret_cast<std::byte *>(entry) + 0x36c) = 0.0f;
        }
#endif
        YieldNpcLoadingPresentation();
    }
    reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage)->previous = 0;
    (reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage) + npcRouteEntryCount - 1)->next = 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void CoreNPCTask() {
    MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    if (control->ryo) {
        npcRouteTableReady = 1;
        npcPlayerSearchRequested = IsPlayerControlEnabled();
        Vector3 delta = npcPlayerPosition;
        plymUpdatePlayerSearchLocation(&npcPlayerPosition);
        am2Vector3Subtract(&delta, &npcPlayerPosition, &delta);
        npcPlayerDisplacement = Vector3::CalcMagnitude(delta);
        if (std::fabs(npcPlayerDisplacement) < FLT_EPSILON)
            npcPlayerDisplacement = 0.0099999998f;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        npcPlayerRadius = mtwkGetClusterPosition(charFindMotionwork(ctrlGetRootNode()), &npcPlayerCenter);
#else
        mtwkGetClusterPosition(charFindMotionwork(ctrlGetRootNode()), &npcPlayerCenter);
        npcPlayerRadius = 0.34999999f;
#endif
        npcNearbyDoor = GetNearbyDoorForNpc(&npcPlayerPosition);
        npcScheduleFloor = GetQronNextStream();
        const float displacement = npcPlayerDisplacement < 0.039999999f ? 0.0f : npcPlayerDisplacement > 0.17f ? 0.17f : npcPlayerDisplacement;
        npcStreamThrottle += displacement;
        if (npcStreamThrottle > displacement * 100.0f)
            npcStreamThrottle = displacement * 100.0f;
        npcStreamThrottleWithBias = npcStreamThrottle + 4.5f;
    } else {
        npcRouteTableReady = 0;
        npcNearbyDoor = 0;
        npcStreamThrottleWithBias = 4.5f;
    }
    ++npcFrameCount;
    npcRouteBuildCount = 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    npcCurrentRain = GetWeatherPressure();
    npcHalfHourWeatherForecast = GetMaximumWeatherRainForecast(30);
    if (!(npcCurrentRain < 0.15f))
        npcCloudyState = 1;
    else
        npcCloudyState = 0;
    shenGetCurrentDateTime(npcCurrentDateTime);
    const std::int32_t seconds = ComputeSecondsSince1980(npcCurrentDateTime);
    npcCurrentSeconds = seconds;
#else
    UpdateNpcStreamThrottle(0);
#endif
    TickNpcRouteSlices(2 * (npcCurrentDateTime.hour * 3600 + npcCurrentDateTime.minute * 60 + npcCurrentDateTime.second));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    NpcRouteLiveEntry *entry = npcCrowdHead;
    switch (npcCrowdPhase) {
    case 5: {
        std::int32_t skipped = 0, cost = 0, candidate;
        for (; cost < npcPoolTarget && entry; entry = entry->next) {
            if (entry->flags & 0x100000U)
                continue;
            candidate = MeasureNpcStreamCost(entry);
            if (!candidate)
                ++skipped;
            if (skipped == 20)
                break;
            cost += candidate;
        }
        npcCrowdBookmark = entry;
        break;
    }
    case 6: {
        if (npcCrowdBookmark)
            for (entry = npcCrowdBookmark; entry; entry = entry->next)
                if (!(entry->flags & 0x200U))
                    BeginNpcRouteStreamOut(entry, 0);
        entry = npcCrowdHead;
        NpcRouteLiveEntry *retire = 0, *replacement = 0;
        for (; entry && entry != npcCrowdBookmark; entry = entry->next) {
            if (entry->flags & 0x200U)
                continue;
            if (!replacement) {
                if (entry->streamSortKey > 20.0f)
                    break;
                if (entry->flags & 0x20000000U)
                    replacement = entry;
                else if (!(entry->flags & 2U) && entry->loadHumanResult < 0)
                    replacement = entry;
            } else if (entry->flags & 2U)
                retire = entry;
        }
        if (retire && replacement) {
            if (replacement->flags & 0x20000000U)
                replacement->flags &= ~0x20000000U;
            else
                BeginNpcRouteStreamOut(retire, 1);
        }
        break;
    }
    case 7:
        if (GetNpcNewLoadState()) {
            npcReloadPassStarted = 1;
            std::int32_t skipped = 0, cost = 0, candidate;
            for (; cost < npcPoolTarget && entry; entry = entry->next) {
                if (entry->flags & 0x100000U)
                    continue;
                candidate = MeasureNpcReloadStreamCost(entry);
                if (!candidate)
                    ++skipped;
                if (skipped == 20)
                    break;
                cost += candidate;
            }
        }
        break;
    }
    npcCrowdPhase = ++npcCrowdPhase % 8;
    std::int32_t renderedCount = 0;
    for (entry = npcCrowdHead; entry; entry = entry->next) {
        if (entry->node)
            mtwkSetUnknownField(entry->motionWork, renderedCount++ <= 4);
        if (entry->flags & 4U)
            UpdateNpcStreamFade(entry);
    }
    for (entry = npcCrowdHead; entry; entry = entry->next) {
        if (!entry->node)
            continue;
        switch (static_cast<std::int8_t>(entry->liveState)) {
        case 8:
        case 11:
        case 12:
            break;
        default:
            GetCharacterWorldPosition(entry->node, &entry->localPosition);
            SetNpcRouteScenePosition(&entry->stateContext, shen_name(), &entry->localPosition);
        }
        entry->streamRadius = mtwkGetClusterPosition(entry->motionWork, &entry->streamCenter);
        if (entry->streamRadius < 0.2f)
            entry->streamRadius = 0.2f;
    }
    for (entry = npcCrowdHead; entry;) {
        if (entry->flags & 1U) {
            RequestNpcStreamLoad(entry);
            if (entry->flags & 1U)
                entry = entry->next;
            else
                entry = npcCrowdHead;
        } else
            entry = entry->next;
    }
#else
    NpcRouteLiveEntry *entry = npcCrowdHead;
    switch (npcCrowdPhase) {
    case 5: {
        std::int32_t skipped = 0, cost = 0, candidate;
        const std::int32_t target = AdjustedNpcStreamTarget();
        for (; cost < target && entry; entry = entry->next) {
            candidate = MeasureNpcStreamCost(entry);
            if (!candidate)
                ++skipped;
            if (skipped == 20)
                break;
            cost += candidate;
        }
        npcCrowdBookmark = entry;
        break;
    }
    case 6: {
        if (npcCrowdBookmark)
            for (entry = npcCrowdBookmark; entry; entry = entry->next)
                if (!(entry->flags & 0x200U))
                    BeginNpcRouteStreamOut(entry, 0);
        entry = npcCrowdHead;
        NpcRouteLiveEntry *retire = 0, *replacement = 0;
        while (entry && entry != npcCrowdBookmark) {
            if (entry->flags & 0x200U) {
                entry = entry->next;
                continue;
            }
            if (!replacement) {
                const std::uint32_t flags = entry->flags;
                if (flags & 2U) {
                    if (flags & 0x20U)
                        BeginNpcRouteStreamOut(entry, 0);
                } else if (entry->streamSortKey < 20.0f) {
                    do {
                        const std::uint32_t mask = 0x2000000U;
                        if (!(entry->flags & mask) && ((entry->flags & 0x20000000U) || entry->loadHumanResult < 0))
                            replacement = entry;
                    } while (0);
                }
            } else if (entry->flags & 2U) {
                retire = entry;
                if (entry->flags & 0x20U)
                    BeginNpcRouteStreamOut(entry, 0);
            }
            entry = entry->next;
        }
        if (retire && replacement) {
            if (replacement->flags & 0x20000000U)
                replacement->flags &= ~0x20000000U;
            else
                BeginNpcRouteStreamOut(retire, 1);
        }
        break;
    }
    case 7:
        if (GetNpcNewLoadState()) {
            npcReloadPassStarted = 1;
            std::int32_t skipped = 0, cost = 0, candidate;
            const std::int32_t target = AdjustedNpcStreamTarget();
            for (; cost < target && entry; entry = entry->next) {
                candidate = MeasureNpcReloadStreamCost(entry);
                if (!candidate)
                    ++skipped;
                if (skipped == 20)
                    break;
                cost += candidate;
            }
            npcWaitBypassActive = 0;
        }
        break;
    }
    npcCrowdPhase = ++npcCrowdPhase % 8;
    entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    const std::int32_t count = npcRouteEntryCount;
    for (std::int32_t index = 0; index < count; ++index, ++entry) {
        if (!entry->node)
            continue;
        float radius;
        if ((&entry->stateContext)->flags & 1U) {
            SetCharacterCollisionCapsuleMargin(entry->node, 0.35f);
            radius = 0.35f;
            entry->streamCenter = entry->localPosition;
        } else
            radius = mtwkGetClusterPosition(entry->motionWork, &entry->streamCenter) + 0.05f;
        if (radius > entry->streamRadius)
            entry->streamRadius = radius;
    }
    std::int32_t renderedCount = 0;
    void *const battle = vfmaGetTaskParam();
    for (entry = npcCrowdHead; entry; entry = entry->next) {
        if (entry->flags & 4U)
            UpdateNpcStreamFade(entry);
        if ((entry->flags & 0x80000002U) == 0x80000002U && CanRevealNpcStream(entry) == 1) {
            EV_SetCharDisplay(entry->node, CVM_All, 1);
            if ((entry->flags & 0x8000000U) || entry->streamCost != 1)
                toggleCCMflagsByAmt(entry->node, 8);
            entry->flags &= ~0x80000000U;
            SetCharacterAlpha(entry->node, 0.0f);
            npcSetAlphaOnOff(entry->node, 1);
        }
        if (!entry->node)
            continue;
        std::uint32_t counted;
        if (entry->flags & 8U)
            counted = 0;
        else if (!battle)
            counted = 1;
        else {
            counted = GetBtlStatus(entry->node);
            if (counted <= 1)
                counted = 0;
        }
        if (counted)
            mtwkSetUnknownField(entry->motionWork, renderedCount++ < 5);
        else
            mtwkSetUnknownField(entry->motionWork, 1);
    }
    for (entry = npcCrowdHead; entry;) {
        if (entry->flags & 1U) {
            RequestNpcStreamLoad(entry);
            if (entry->flags & 1U)
                entry = entry->next;
            else
                entry = npcCrowdHead;
        } else
            entry = entry->next;
    }
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t ReleaseNpcScriptRouteSlot(shen_name name) {
    NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage) + npcAuthoredEntryCount;
    for (std::int32_t index = 0; index < 6; ++index, ++entry) {
        if (entry->name == name) {
            entry->name = SHEN_NAME4('M', 'O', 'V', 'E');
            entry->node = 0;
            entry->motionWork = 0;
            return 1;
        }
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t CreateScriptNpcRouteSlot(shen_name name) {
    ReleaseNpcScriptRouteSlot(name);
    NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage) + npcAuthoredEntryCount;
    for (std::int32_t index = 0; index < 6; ++index, ++entry) {
        if (entry->name != SHEN_NAME4('M', 'O', 'V', 'E'))
            continue;
        entry->name = name;
        return 1;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void RankNpcStreamEntry(NpcRouteLiveEntry *entry);
#else
extern Vector3 npcStreamCameraPosition;

void RankNpcStreamEntry(NpcRouteLiveEntry *entry, std::uint8_t *slot);
#endif

// @verified - d
void TickNpcRouteSlices(std::int32_t currentTime) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    for (std::int32_t index = 0; index < npcRouteEntryCount; ++index, ++entry) {
        if (entry->flags & 0x100000U)
            continue;
        const std::int32_t slice = index * 5 / npcRouteEntryCount;
        if (entry->flags & 0x4000000U)
            npcSlotFlags[index] |= 2U;
        if (npcSlotFlags[index] || npcCrowdPhase == slice)
            InterpretNpcScheduleEntry(entry, currentTime);
        const bool ranked = npcCrowdPhase == slice;
        if (ranked)
            RankNpcStreamEntry(entry);
    }
#else
    const std::int32_t count = npcRouteEntryCount;
    NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    std::uint8_t *slot = npcSlotFlags;
    camCtrlGetNextCamPos(&npcStreamCameraPosition);
    npcStreamCameraPosition.y = 0.0f;
    for (std::int32_t index = 0; index < count; ++index, ++entry, ++slot) {
        const std::int32_t slice = index * 5 / count;
        if (npcCrowdPhase == slice) {
            InterpretNpcScheduleEntry(entry, currentTime);
            RankNpcStreamEntry(entry, slot);
        } else if (*slot)
            InterpretNpcScheduleEntry(entry, currentTime);
    }
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void ResetNpcEntryToAreaPoint(NpcRouteLiveEntry *entry) {
    entry->localPosition = *GetNpcAreaPointPosition(entry->currentAreaPoint);
    entry->localPosition.x -= npcRouteOrigin.x;
    entry->localPosition.z -= npcRouteOrigin.z;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    entry->packedMoveFlags = (entry->packedMoveFlags & 0xff00U) | GetNpcAreaPointMoveFlags(entry->currentAreaPoint);
#else
    entry->packedMoveFlags = (entry->packedMoveFlags & 0x1ff00U) | GetNpcAreaPointMoveFlags(entry->currentAreaPoint);
#endif
    if (entry->flags & 0xa000U)
        entry->localPosition.y = entry->forcedY;
    entry->worldPosition = entry->localPosition;
    entry->worldPosition.x += npcRouteOrigin.x;
    entry->worldPosition.z += npcRouteOrigin.z;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    entry->previousPosition = entry->localPosition;
#else
    if (GetNpcAreaPointAttachmentFlag(entry->currentAreaPoint))
        entry->flags |= 0x100000U;
    else
        entry->flags &= ~0x100000U;
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t EvaluateNpcBranchCondition(NpcRouteLiveEntry *entry, std::uint32_t condition, std::uint32_t expected, std::int32_t currentTime) {
    bool result = false;
    switch (condition >> 16U) {
    case 0:
        if (static_cast<std::uint32_t>(GetShenmueFlag(condition & 0xffffU)) == expected)
            result = true;
        break;
    case 1:
        if (expected == static_cast<std::uint32_t>(EV_GetPlayerFlag(PlayerFlagReadMode_Internal, condition & 0xffffU)))
            result = true;
        break;
    case 2: {
        const float x = npcPlayerPosition.x - entry->localPosition.x, z = npcPlayerPosition.z - entry->localPosition.z;
        const float squared = x * x + z * z;
        const float distance = *reinterpret_cast<const float *>(&expected);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (squared > distance) {
            if (npcSpecialMotionFarCount++ > 450U) {
                result = true;
                break;
            }
        } else
            npcSpecialMotionFarCount = 0;
        if (npcSpecialMotionEpoch + 3600U < npcCurrentSeconds) {
            result = true;
            npcSpecialMotionFarCount = 451;
        }
#else
        if (squared > distance)
            result = true;
        else if (npcSpecialMotionEpoch + 3600U < npcCurrentSeconds) {
            if (npcSpecialMotionEpoch + 28800U < npcCurrentSeconds) {
                DateTime time;
                std::memcpy(&time, &npcCurrentDateTime, sizeof(time));
                time.second = 30;
                npcSpecialMotionEpoch = ComputeSecondsSince1980(time);
                SetScenarioByteStat(0x30, npcSpecialMotionEpoch >> 24U);
                SetScenarioByteStat(0x31, (npcSpecialMotionEpoch >> 16U) & 0xffU);
                SetScenarioByteStat(0x20, (npcSpecialMotionEpoch >> 8U) & 0xffU);
                SetScenarioByteStat(0x21, npcSpecialMotionEpoch & 0xffU);
            } else
                result = true;
        }
#endif
        break;
    }
    case 3:
        if (static_cast<std::int32_t>(expected) >= currentTime)
            result = true;
        break;
    case 4:
        switch (expected) {
        case 0:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (npcHalfHourWeatherForecast < 0.15f)
#else
            if (npcCurrentRain < 0.1f)
#endif
                result = true;
            break;
        case 1:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (!(npcHalfHourWeatherForecast < 0.15f))
#else
            if (!(npcCurrentRain < 0.1f))
#endif
                result = true;
            break;
        }
        break;
    case 5:
        if (expected == static_cast<std::uint32_t>(EV_GetPlayerFlag(PlayerFlagReadMode_Stat, condition & 0xffffU)))
            result = true;
        break;
    }
    return result;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ProcessNpcDeferredBranches(NpcRouteLiveEntry *entry, std::int32_t currentTime) {
    std::int32_t selected = 0;
    NpcLocalBranchTrigger *local = entry->localBranches;
    std::int32_t remaining = entry->localBranchCount;
    std::int32_t index = 0;
    if (remaining) {
        do {
            if (local->packedCondition != 0xffffffffU) {
                --remaining;
                selected = EvaluateNpcBranchCondition(entry, local->packedCondition, local->parameter, currentTime);
                if (selected == 1) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    if (SelectNpcScheduleBranch(entry, local->target)) {
                        if (((local->packedCondition & 0xffff0000U) >> 16U) < 2U)
                            ClearNpcAreaRouteForEntry(entry);
                        local->packedCondition = 0xffffffffU;
                        --entry->localBranchCount;
                        entry->scheduleProgress = 1;
                        goto localDone;
                    }
                    selected = 0;
#else
                    selected = SelectNpcScheduleBranch(entry, local->target, 0);
                    if (selected) {
                        if (((local->packedCondition & 0xffff0000U) >> 16U) < 2U)
                            ClearNpcAreaRouteForEntry(entry);
                        ClearNpcDeferredBranches(entry);
                        entry->scheduleProgress = 1;
                        goto localDone;
                    }
#endif
                }
            }
            ++index;
            ++local;
            if (!remaining)
                goto localDone;
        } while (index < 4);
    }
localDone:
    if (!selected) {
        NpcGlobalBranchTrigger *global = npcGlobalBranchTriggers;
        remaining = entry->globalBranchCount;
        index = 0;
        if (remaining) {
            do {
                if (global->packedCondition != 0xffffffffU && global->owner == entry->name) {
                    --remaining;
                    selected = EvaluateNpcBranchCondition(entry, global->packedCondition, global->target, currentTime);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    if (selected == 1 && SelectNpcScheduleBranch(entry, static_cast<std::int8_t>(global->parameter))) {
                        if ((global->packedCondition >> 16U) < 2U)
                            ClearNpcAreaRouteForEntry(entry);
                        global->packedCondition = 0xffffffffU;
                        --entry->globalBranchCount;
                        entry->scheduleProgress = 1;
                        return;
                    }
#else
                    if (selected == 1) {
                        selected = SelectNpcScheduleBranch(entry, static_cast<std::int8_t>(global->parameter), 0);
                        if (selected) {
                            if (((global->packedCondition & 0xffff0000U) >> 16U) < 2U)
                                ClearNpcAreaRouteForEntry(entry);
                            ClearNpcDeferredBranches(entry);
                            entry->scheduleProgress = 1;
                            return;
                        }
                    }
#endif
                }
                ++index;
                ++global;
                if (!remaining)
                    return;
            } while (index < 16);
        }
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void PrimeNpcInterpreter(NpcRouteLiveEntry *entry) {
    entry->localPosition = *GetNpcAreaPointPosition(entry->currentAreaPoint);
    entry->worldPosition = entry->localPosition;
    entry->localPosition.x -= npcRouteOrigin.x;
    entry->localPosition.z -= npcRouteOrigin.z;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    entry->previousPosition = entry->localPosition;
#endif
    entry->scheduleProgress = 1;
    entry->rotation.y = ComputeNpcAreaPointYaw(GetNpcScriptRouteTable(), entry->currentAreaPoint);
    PlaceNpcOutsideDoor(entry);
    entry->routeQueryState = 0;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (!entry->currentCommand)
        return;
#endif
    entry->nextTimedCommand = FindNextNpcTimedCommand(entry->currentCommand);
    if (entry->nextTimedCommand)
        entry->nextTimedCommandTime = NpcTimedCommandTime(entry->nextTimedCommand);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void UpdateNpcRouteQueryState(NpcRouteLiveEntry *entry, std::int32_t moving) {
    if (!moving) {
        if (entry->currentAreaPoint == reinterpret_cast<const std::int32_t *>(entry->scriptRecord)[3])
            entry->routeQueryState = 0;
        else if (entry->currentAreaPoint == reinterpret_cast<const std::int32_t *>(entry->scriptRecord)[4])
            entry->routeQueryState = 1;
        else
            entry->routeQueryState = 3;
    } else {
        if (entry->pendingAreaPoint == reinterpret_cast<const std::int32_t *>(entry->scriptRecord)[3])
            entry->routeQueryState = 4;
        else if (entry->pendingAreaPoint == reinterpret_cast<const std::int32_t *>(entry->scriptRecord)[4])
            entry->routeQueryState = 2;
        else
            entry->routeQueryState = 2;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void BeginNpcAreaRoute(NpcRouteLiveEntry *entry, std::int32_t currentTime) {
    ReplaceNpcStateCallback(entry, NpcAreaCompletionCallback);
    InitializeNpcAreaRoute(entry);
#else
std::int32_t BeginNpcAreaRoute(NpcRouteLiveEntry *entry, std::int32_t currentTime) {
    std::int32_t count = 0;
    if (!InitializeNpcAreaRoute(entry))
        return 0;
    ReplaceNpcStateCallback(entry, NpcAreaCompletionCallback);
#endif
    entry->scheduleProgress = 3;
    entry->liveState = NpcLiveAreaRoute;
    if (GetNpcAreaPointRouteState(entry->currentAreaPoint)->flags & 8U)
        npcSlotFlags[entry->poolIndex] |= 4U;
    else
        npcSlotFlags[entry->poolIndex] &= ~4U;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    while (InterpretNpcAreaCommand(entry, currentTime)) {
    }
#else
    while (InterpretNpcAreaCommand(entry, currentTime) && ++count != 64) {
    }
    return 1;
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

void InterpretNpcScheduleEntry(NpcRouteLiveEntry *entry, std::int32_t currentTime) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    Vector3 probe;
    Vector3 point;
    Vector3 position;
    Vector3i rotation;
#else
    Vector3 point;
#endif
    if (entry->flags & 8U) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if ((&entry->stateContext)->routeFlags & 0x10U) {
            MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
            entry->node = scenFindChara(control->scenarioTask, entry->name);
            if (entry->node) {
                entry->motionWork = charFindMotionwork(entry->node);
                npcSlotFlags[entry->poolIndex] |= 1U;
            } else
                npcSlotFlags[entry->poolIndex] &= ~1U;
            if (!npcSlotFlags[entry->poolIndex])
                (&entry->stateContext)->routeFlags |= 0x10000U;
            else
                (&entry->stateContext)->routeFlags &= ~0x10000U;
            TickNpcRouteStateContext(&entry->stateContext);
        }
#else
        if ((&entry->stateContext)->routeFlags & 0x10U) {
            if (!npcSlotFlags[entry->poolIndex])
                (&entry->stateContext)->routeFlags |= 0x10000U;
            else
                (&entry->stateContext)->routeFlags &= ~0x10000U;
            TickNpcRouteStateContext(&entry->stateContext);
            if (!((&entry->stateContext)->routeFlags & 0x20U))
                entry->controlFlags &= ~2U;
            if (entry->poolIndex >= npcAuthoredEntryCount) {
                MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
                entry->node = scenFindChara(control->scenarioTask, entry->name);
                if (entry->node) {
                    entry->motionWork = charFindMotionwork(entry->node);
                    npcSlotFlags[entry->poolIndex] |= 1U;
                } else
                    npcSlotFlags[entry->poolIndex] &= ~1U;
            }
        }
#endif
        if ((entry->flags & 0x80U) && static_cast<std::int8_t>(entry->liveState) == 2)
            TickNpcSpecialMotion(entry);
        UpdateNpcMotionAttachments(entry);
        return;
    }
    if (npcGetCurrentTimeSimState())
        return;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    entry->previousPosition = entry->localPosition;
#endif
    if (!(entry->flags & 0x10U)) {
        if (entry->nextTimedCommand && currentTime >= entry->nextTimedCommandTime && (entry->flags & 0x20000U)) {
            entry->currentCommand = entry->nextTimedCommand;
            entry->scheduleProgress = 1;
            entry->waitDuration = 0;
        }
        ProcessNpcDeferredBranches(entry, currentTime);
        switch (static_cast<std::int8_t>(entry->scheduleProgress)) {
        case 0:
            PrimeNpcInterpreter(entry);
        case 1:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (PollNpcStateCallback(entry) != 1) {
                std::int32_t result;
                do {
                    result = ExecuteNpcScheduleOpcode(entry, currentTime);
                    if (result == 2) {
                        result = 0;
                        npcSimulationStop = 1;
                    }
                    ProcessNpcDeferredBranches(entry, currentTime);
                } while (result);
            }
#else
        {
            std::int32_t count = 0;
            std::int32_t result;
            do {
                if (++count == 64 || PollNpcStateCallback(entry) == 1)
                    break;
                result = ExecuteNpcScheduleOpcode(entry, currentTime);
                if (result == 2) {
                    result = 0;
                    npcSimulationStop = 1;
                }
                ProcessNpcDeferredBranches(entry, currentTime);
            } while (result);
        }
#endif
            break;
        case 2:
            if (currentTime - entry->waitStartTime >= entry->waitDuration) {
                entry->waitDuration = 0;
                entry->scheduleProgress = 1;
            }
            break;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        case 3:
        case 4:
            break;
#else
        case 4:
            npcSimulationStop = 1;
#endif
        }
    }
    switch (static_cast<std::int8_t>(entry->liveState)) {
    case 0:
        break;
    #if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 13:
        TickNpcSpecialMotion(entry);
        if (!CheckNpcSpecialMotionTarget(entry->name, ctrlGetRootNode()) || ((&entry->stateContext)->flags & 1U) == 0) {
            StopNpcFollowingMotion(entry->name);
            break;
        }
    #endif
    case 1:
        if (!npcSlotFlags[entry->poolIndex])
            (&entry->stateContext)->routeFlags |= 0x10000U;
        else
            (&entry->stateContext)->routeFlags &= ~0x10000U;
        if (!TickNpcRouteStateContext(&entry->stateContext))
            break;
        if (entry->node)
            mtwkSetSpeed(entry->motionWork, entry->motionSpeed, LowerBody);
        entry->currentAreaPoint = entry->pendingAreaPoint;
        if (*reinterpret_cast<const std::uint32_t *>(entry->currentCommand) == 0x2aU) {
            if (reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[3])
                EV_SetPlayerFlag(PlayerFlagWriteMode_Internal, reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1],
                    reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2]);
            else
                stepUpdateFlagUtil(
                    reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1], reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2]);
            entry->currentCommand += 16;
        }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (GetNpcAreaPointRouteState(entry->currentAreaPoint))
            BeginNpcAreaRoute(entry, currentTime);
        else {
#else
        if (npcScheduleSimulationActive == 1 || !BeginNpcAreaRoute(entry, currentTime)) {
#endif
            entry->scheduleProgress = 1;
            entry->liveState = 0;
        }
        UpdateNpcRouteQueryState(entry, 0);
        break;
    case 2:
        TickNpcSpecialMotion(entry);
        break;
    case 3:
        if (entry->flags & 0x400U)
            TickNpcTimedMotion(entry);
        break;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 7:
        probe = entry->localPosition;
        probe.y += 1.0f;
        if (!camCtrlIsInsideDepthScaledRect(probe, 1.0f)) {
            probe = entry->localPosition;
            Vector3i &savedRotation = reinterpret_cast<Vector3i &>(point);
            savedRotation.x = entry->rotation.x;
            savedRotation.y = entry->rotation.y;
            savedRotation.z = entry->rotation.z;
            entry->localPosition = entry->alternatePosition;
            entry->rotation.x = entry->alternateRotation.x;
            entry->rotation.y = entry->alternateRotation.y;
            entry->rotation.z = entry->alternateRotation.z;
            entry->alternatePosition = probe;
            entry->alternateRotation.x = savedRotation.x;
            entry->alternateRotation.y = savedRotation.y;
            entry->alternateRotation.z = savedRotation.z;
            if (entry->node) {
                SetCharacterWorldPosition(entry->node, &entry->localPosition);
                charaSetWorldRot(entry->node, entry->rotation);
            }
        }
        break;
    case 11:
        entry->liveState = 12;
        break;
    case 12: {
        if (!entry->node || !npcMotionClipFrames[static_cast<std::int8_t>(entry->retained324)] || mtwkSetRegionFlag(entry->motionWork, 0x44, 1, LowerBody))
            break;
        SampleNativeMotionRoot(
            npcMotionClipFallbackAnimations[static_cast<std::int8_t>(entry->retained324)], charGetMotionRigType(entry->node), entry->animationFrame, &point);
        GetCharacterWorldPosition(entry->node, &position);
        GetCharacterWorldRotation(entry->node, &rotation);
        matrix_stack::PushUnitMatrix();
        Matrix4x4::SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
        Matrix4x4::TransformPoint(point, point);
        PopCurrentMatrix(1);
        position.x -= point.x;
        position.z -= point.z;
        SetCharacterWorldPosition(entry->node, &position);
        entry->liveState = 8;
    }
#endif
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 8:
#else
    case 7:
#endif
        if (!npcMotionClipFrames[static_cast<std::int8_t>(entry->retained324)])
            break;
        entry->animationFrame = ++entry->animationFrame >= static_cast<std::int32_t>(npcMotionClipFrameCounts[static_cast<std::int8_t>(entry->retained324)]) ?
            0 :
            entry->animationFrame;
        if (entry->node) {
            point = entry->localPosition;
            EV_SetCharDisplay(entry->node, CVM_MotionworkDisplayCheck, camCtrlIsInsideDepthScaledRect(point, GetCharacterDisplayRadius(entry->node)));
            Matrix4x4::TransformPoint(point, point);
            do {
                float *view = &entry->node->viewPosition.x;
                const float *source = &point.x;
                *view++ = *source++;
                *view++ = *source++;
                *view = *source;
            } while (0);
            const float distance = Vector3::CalcMagnitude(point);
            if (distance < 1.0e-5f)
                entry->node->drawDistance = 0.0f;
            else
                entry->node->drawDistance = distance;
            mtwkSetDrawOverrideData(entry->motionWork,
                npcMotionClipFrames[static_cast<std::int8_t>(entry->retained324)] +
                    npcMotionClipBoneCounts[static_cast<std::int8_t>(entry->retained324)] * entry->animationFrame);
        }
        break;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 9:
#else
    case 8:
#endif
        TickNpcAreaRouteState(entry);
        if (entry->routeMotionState == 23) {
            entry->scheduleProgress = 1;
            entry->liveState = 0;
            npcSlotFlags[entry->poolIndex] &= ~4U;
        }
        break;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 15:
#else
    case 11:
#endif
        if (entry->node && mtwkSetRegionFlag(entry->motionWork, 0x41, 1, LowerBody))
            mtwkRequestMotion(entry->motionWork,
                entry->currentMotionId = SelectNpcProfileMotion(entry->node, static_cast<std::int8_t>(entry->scriptRecord[5]),
                    static_cast<std::int8_t>(entry->scriptRecord[4]), static_cast<std::int8_t>(entry->scriptRecord[8])),
                LowerBody);
        break;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 14:
#else
    case 10:
#endif
        if (entry->node) {
            if (currentTime == (currentTime / 60) * 60)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                mtwkRequestMotion(entry->motionWork, entry->scriptRecord[4] ? 0x807b : 0x8039, RightArm);
#else
                mtwkRequestMotion(entry->motionWork, entry->scriptRecord[4] ? 0x8063 : 0x8032, RightArm);
#endif
            else if (mtwkSetRegionFlag(entry->motionWork, 0x41, 1, LowerBody))
                mtwkRequestRegionDetach(entry->motionWork, LowerBody);
        }
        break;
    }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (entry->attachedCharacter && entry->node) {
        MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
        Character *const target = scenFindChara(control->scenarioTask, entry->attachedCharacter);
        if (target) {
            GetCharacterWorldPosition(target, &position);
            GetCharacterWorldRotation(target, &rotation);
            matrix_stack::PushUnitMatrix();
            Matrix4x4::preTranslate(position.x, position.y, position.z);
            Matrix4x4::SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
            Matrix4x4::preTranslate(entry->attachmentOffset.x, entry->attachmentOffset.y, entry->attachmentOffset.z);
            matrix_stack::GetTranslation(&position);
            PopCurrentMatrix(1);
            SetCharacterWorldPosition(entry->node, &position);
            rotation.y += entry->attachmentYaw;
            entry->localPosition = position;
            charaSetWorldRot(entry->node, rotation);
        }
    }
#endif
    if (((&entry->stateContext)->routeFlags & 0x400U) && !(entry->flags & 7U)) {
        if (NpcRouteConditionsChanged(entry) == 1) {
            if (entry->stateContext.otherName)
                ReleaseDoor(entry->stateContext.otherName, entry->stateContext.scriptOwner);
            ClearNpcAreaRouteForEntry(entry);
            InitializeNpcInterpreterState(entry, -1);
        }
        (&entry->stateContext)->routeFlags &= ~0x400U;
    }
    UpdateNpcMotionAttachments(entry);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    UpdateNpcViewVisibility(entry);
#else
    npcViewVisibilityCallback(entry);
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
extern std::uint32_t npcColdResetMode;

std::int32_t IsNpcGloballyBlocked(const NpcRouteLiveEntry *entry) {
    if ((&entry->stateContext)->flags & 1U) {
        if (((&entry->stateContext)->flags & 0x300U) || ((&entry->stateContext)->routeFlags & 0x10U))
            return 0;
        if (!(entry->flags & 0x4000000U))
            return 1;
    }
    if (static_cast<std::uint8_t>(entry->scriptRecord[0x0b]) & 0x10U)
        return 1;
    return 0;
}
#endif

// @verified - d
std::int32_t MeasureNpcStreamCost(NpcRouteLiveEntry *entry) {
    if (entry->flags & 7U)
        return entry->streamCost;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (entry->flags & 0x28U)
        return 0;
    Vector3 position = entry->localPosition;
    if (!FindNpcIntersectionInScene(position, entry->packedMoveFlags)) {
        if (npcLoadedArea == shen_name(SHEN_NAME4('T', 'E', 'S', 'T')))
            entry->localPosition.y = 0.0f;
        else if (entry->flags & 0x2000U)
            entry->localPosition.y = entry->forcedY;
        else if (!entry->attachedCharacter)
            return 0;
    }
#else
    if (entry->flags & 0x20800028U)
        return 0;
    if (!npcColdResetMode && IsNpcGloballyBlocked(entry))
        return 0;
    Vector3 position = entry->localPosition;
    if (entry->flags & 0x2000U)
        entry->localPosition.y = entry->forcedY;
    else if (!FindNpcIntersectionInScene(position, entry->packedMoveFlags) && !(entry->flags & 0x1000000U))
        return 0;
#endif
    return entry->streamCost;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t MeasureNpcReloadStreamCost(NpcRouteLiveEntry *entry) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (entry->flags & 7U)
        return entry->streamCost;
    if (entry->flags & 0x20000028U)
        return 0;
    Vector3 position = entry->localPosition;
    if (!FindNpcIntersectionInScene(position, entry->packedMoveFlags)) {
        if (npcLoadedArea == shen_name(SHEN_NAME4('T', 'E', 'S', 'T')))
            entry->localPosition.y = 0.0f;
        else if (entry->flags & 0x2000U)
            entry->localPosition.y = entry->forcedY;
        else if (!entry->attachedCharacter)
            return 0;
    }
#else
    if (entry->flags & 3U)
        return entry->streamCost;
    if (entry->flags & 0x20800028U)
        return 0;
    if (!npcColdResetMode && IsNpcGloballyBlocked(entry))
        return 0;
    Vector3 position = entry->localPosition;
    if (entry->flags & 0x2000U)
        entry->localPosition.y = entry->forcedY;
    else if (!FindNpcIntersectionInScene(position, entry->packedMoveFlags) && !(entry->flags & 0x1000000U))
        return 0;
#endif
    if (((&entry->stateContext)->flags & 1U) && IsInsideNpcNoSpawnRadius(&entry->localPosition, 0.40000001f))
        return 0;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (*reinterpret_cast<std::int8_t *>(&entry->streamingCountdown)) {
        if (--*reinterpret_cast<std::int8_t *>(&entry->streamingCountdown) > 0)
            return 0;
        *reinterpret_cast<std::int8_t *>(&entry->streamingCountdown) = 0;
    }
#endif
    entry->flags |= 0x1000U;
    RequestNpcStreamLoad(entry);
    return entry->streamCost;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t RequestNpcStreamLoad(NpcRouteLiveEntry *entry) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    npcLastHumanLoadResult = 0;
    switch (static_cast<std::int8_t>(entry->streamRouteChangeKind)) {
    case 0:
        if (entry->flags & 2U) {
            npcLastHumanLoadResult = 1;
            return 1;
        }
        if (entry->flags & 4U) {
            entry->flags = (entry->flags | 1U) & ~4U;
            entry->streamRouteChangeKind = 2;
            return 0;
        }
        if (!GetNpcNewLoadState() && (entry->flags & 0x1000U)) {
            entry->flags &= ~1U;
            return 1;
        }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (npcPoolTarget <= npcActiveStreamCost && !(entry->flags & 8U))
#else
        if (AdjustedNpcStreamTarget() <= npcActiveStreamCost && !(entry->flags & 8U))
#endif
            return 1;
        entry->flags |= 1U;
        npcActiveStreamCost += entry->streamCost;
        entry->streamRetryTicks = 0;
        entry->streamRouteChangeKind = 1;
    case 1: {
        const std::int32_t result = npcLoadHuman(entry->loadHumanName, entry->name, entry->flags & 0x40000000U);
        entry->loadHumanResult = result;
        if (!result)
            break;
        npcLastHumanLoadResult = result;
        entry->streamRouteChangeKind = 0;
        entry->flags &= ~1U;
        if (result > 0) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            BindNpcRouteCharacter(entry);
#else
            BindNpcRouteCharacter(entry, 0);
#endif
            if ((entry->flags & 0x1008U) != 0x1000U)
                SelectCharacterFacialNode(entry->node, 1);
            else
                SelectCharacterFacialNode(entry->node, 0);
            if (entry->name == SHEN_NAME4('S', 'I', 'N', '_')) {
                SetLowQualityHands(entry->node);
                SetCharacterHandRegionEnabled(AllocateHNDL(entry->node), 1, 0, 1);
                SetCharacterHandRegionEnabled(AllocateHNDR(entry->node), 1, 0, 1);
            }
            if (entry->flags & 0x40U) {
                cpamSetFlag(entry->node, 0);
                SetCharacterAlpha(entry->node, 0.0f);
                AssignCharacterControlFlags(entry->node, ccmGetFlags(entry->node) & ~8U);
            }
            entry->flags &= ~0x1000U;
            return 1;
        }
        if (result < 0) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            npcWaitSawLoadFailure = 1;
#endif
            npcActiveStreamCost -= entry->streamCost;
        }
        break;
    }
    case 2:
        if (!entry->fadeCounter) {
            entry->streamRouteChangeKind = 0;
            entry->fadeCounter = 0;
            entry->flags = (entry->flags & ~1U) | 2U;
            npcLastHumanLoadResult = 1;
            return 1;
        }
        --entry->fadeCounter;
        SetCharacterAlpha(entry->node, 1.0f - static_cast<float>(entry->fadeCounter) / 15.0f);
        break;
    }
    return 0;
#else
    std::int32_t result;
    npcLastHumanLoadResult = 0;
    switch (static_cast<std::int8_t>(entry->streamRouteChangeKind)) {
    case 0:
        if (entry->flags & 2U) {
            npcLastHumanLoadResult = 1;
            return 1;
        }
        if (entry->flags & 4U) {
            entry->flags = ((entry->flags & ~4U) | 2U) & ~0x1000U;
            entry->streamRouteChangeKind = 0;
            entry->fadeCounter = 0;
            if (!(entry->flags & 0x80000000U))
                npcSetAlphaOnOff(entry->node, 1);
            npcLastHumanLoadResult = 1;
            return 1;
        }
        if (!GetNpcNewLoadState() && (entry->flags & 0x1000U)) {
            entry->flags &= ~1U;
            return 1;
        }
        if (AdjustedNpcStreamTarget() <= npcActiveStreamCost && !(entry->flags & 8U))
            return 1;
        entry->flags |= 1U;
        npcActiveStreamCost += entry->streamCost;
        entry->streamRetryTicks = 0;
        entry->streamRouteChangeKind = 1;
    case 1:
        result = npcLoadHuman(entry->loadHumanName, entry->name, entry->flags & 0x40000000U);
        entry->loadHumanResult = result;
        if (result) {
            npcLastHumanLoadResult = result;
            entry->streamRouteChangeKind = 0;
            if (result > 0) {
                BindNpcRouteCharacter(entry, 0);
                if ((entry->flags & 0x1008U) != 0x1000U)
                    SelectCharacterFacialNode(entry->node, 1);
                else
                    SelectCharacterFacialNode(entry->node, 0);
                if (entry->name == SHEN_NAME4('S', 'I', 'N', '_')) {
                    SetLowQualityHands(entry->node);
                    SetCharacterHandRegionEnabled(AllocateHNDL(entry->node), 1, 0, 1);
                    SetCharacterHandRegionEnabled(AllocateHNDR(entry->node), 1, 0, 1);
                    SetCharacterType(entry->node, 4);
                }
                if (entry->flags & 0x40U) {
                    EV_SetCharDisplay(entry->node, CVM_All, 0);
                    ccmClearFlags(entry->node, 8);
                }
                if ((entry->flags & 0x1048U) == 0x1000U) {
                    EV_SetCharDisplay(entry->node, CVM_All, 0);
                    ccmClearFlags(entry->node, 8);
                    entry->flags |= 0x80000000U;
                }
                entry->flags &= ~0x1000U;
                return 1;
            }
            if (result < 0) {
                entry->flags &= ~1U;
                npcActiveStreamCost -= entry->streamCost;
                npcWaitSawLoadFailure = 1;
            }
        }
    }
    return 0;
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

inline NpcRouteStateContextPrefix *GetNpcRouteStateContext(NpcRouteLiveEntry *entry) {
    return &entry->stateContext;
}

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

void BindNpcRouteCharacter(NpcRouteLiveEntry *entry) {
    entry->flags = (entry->flags & ~1U) | 2U;
    MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    entry->node = scenFindChara(control->scenarioTask, entry->name);
    entry->motionWork = charFindMotionwork(entry->node);
    npcSlotFlags[entry->poolIndex] |= 1U;
    BindNpcRouteMotionWork(&entry->stateContext, shen_name(), entry->motionWork);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    BindNpcRouteAppliedMovement(&entry->stateContext, shen_name());
#endif
    entry->localPosition = entry->worldPosition;
    entry->localPosition.x -= npcRouteOrigin.x;
    entry->localPosition.z -= npcRouteOrigin.z;
    UpdateStreamedNpcMotion(entry);
    if ((static_cast<std::int16_t>(entry->packedMoveFlags) & ~0xff) || (entry->flags & 0x2000U))
        AssignCharacterControlFlags(entry->node, ccmGetFlags(entry->node) & ~2U);
    if (entry->flags & 0x08000000U)
        AssignCharacterControlFlags(entry->node, ccmGetFlags(entry->node) & ~0xcU);
    mtwkSetRequestedRootMode(entry->motionWork, 1);
    mtwkSetFrameTime(entry->motionWork, 20, LowerBody);
    MapControlData *const currentControl = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    if (scenGetCharaName(currentControl->scenarioTask, entry->node) == SHEN_NAME4('R', 'E', 'N', '_'))
        mtwkSetTimeRelated(entry->motionWork, 1, 0, 0xa204);
    if (entry->flags & 8U) {
        if (static_cast<std::int8_t>(entry->liveState) == 1 && (GetNpcRouteStateContext(entry)->routeFlags & 0x10U)) {
            RestartNpcAreaRouteContext(entry->node, GetNpcRouteStateContext(entry));
            if (RequestNpcRouteMotion(entry->node, GetNpcRouteStateContext(entry), 0))
                TickNpcRouteStair(entry->node, GetNpcRouteStateContext(entry));
        } else {
            mtwkRequestMotion(entry->motionWork,
                SelectNpcProfileMotion(entry->node, static_cast<std::int8_t>(entry->scriptRecord[5]), static_cast<std::int8_t>(entry->scriptRecord[4]),
                    static_cast<std::int8_t>(entry->scriptRecord[8])),
                LowerBody);
        }
        return;
    }
    std::int32_t applyMotion = 0;
    switch (static_cast<std::int8_t>(entry->liveState)) {
    case 1: {
        NpcRouteStateContextPrefix *const context = &entry->stateContext;
        RestartNpcAreaRouteContext(entry->node, context);
        if (RequestNpcRouteMotion(entry->node, context, 0))
            TickNpcRouteStair(entry->node, context);
        break;
    }
    case 3:
    case 7:
        SetCharacterWorldPosition(entry->node, &entry->localPosition);
        charaSetWorldRot(entry->node, entry->rotation);
        if (entry->flags & 0x400U) {
            mtwkSetRequestedRootMode(entry->motionWork, 0);
            ResumeNpcTimedMotion(entry);
        }
        applyMotion = 1;
        break;
    case 6:
        entry->currentMotionId = SelectNpcLeaningProfileMotion(entry->node, static_cast<std::int8_t>(entry->scriptRecord[5]),
            static_cast<std::int8_t>(entry->scriptRecord[4]), static_cast<std::int8_t>(entry->scriptRecord[8]));
        applyMotion = 1;
        break;
    case 5:
        ResumeNpcScheduleMotion(entry);
        break;
    case 4:
        AssignCharacterControlFlags(entry->node, ccmGetFlags(entry->node) & ~6U);
        SetCharacterWorldPosition(entry->node, &entry->localPosition);
        mtwkAssignDrawCallback(entry->node, NpcRouteCollisionNullsub);
        applyMotion = 1;
        break;
    case 8:
        mtwkSetDrawOverrideData(entry->motionWork, 0);
        AssignCharacterControlFlags(entry->node, 0);
        SetCharacterWorldPosition(entry->node, &entry->localPosition);
        if (entry->flags & 0x40000U)
            entry->animationFrame = static_cast<std::int16_t>(static_cast<std::int32_t>(npcFrameCount + 2 * static_cast<std::int8_t>(entry->scriptRecord[8])) %
                static_cast<std::int32_t>(npcMotionClipFrameCounts[static_cast<std::int8_t>(entry->retained324)]));
        break;
    case 9: {
        NpcAreaRouteState *const state = GetNpcAreaPointRouteState(entry->currentAreaPoint);
        if (entry->specialAnimationContext) {
            entry->currentMotionId = ResolveNpcAreaAnimation(state, entry);
            if (!entry->specialAnimationContext)
                entry->currentMotionId = ResolveNpcAreaAnimation(state, entry);
        } else {
            entry->currentMotionId = ResolveNpcAreaAnimation(state, entry);
        }
        if (!entry->currentMotionId)
            entry->currentMotionId = SelectNpcProfileMotion(entry->node, static_cast<std::int8_t>(entry->scriptRecord[5]),
                static_cast<std::int8_t>(entry->scriptRecord[4]), static_cast<std::int8_t>(entry->scriptRecord[8]));
        ApplyNpcAreaMotion(entry, entry->currentMotionId);
        break;
    }
    default:
        entry->currentMotionId = SelectNpcProfileMotion(entry->node, static_cast<std::int8_t>(entry->scriptRecord[5]),
            static_cast<std::int8_t>(entry->scriptRecord[4]), static_cast<std::int8_t>(entry->scriptRecord[8]));
        applyMotion = 1;
        break;
    }
    if (applyMotion == 1) {
        mtwkRequestMotion(entry->motionWork, entry->currentMotionId, LowerBody);
        mtwkSetSpeed(entry->motionWork, entry->motionSpeed, LowerBody);
    }
}

#else

void HandleNpcEyeControl(NpcRouteLiveEntry &entry);
void SetNpcHumanVisibilityChannels(NpcRouteLiveEntry *entry, std::int32_t enabled);

void RebindNpcRouteCharacters() {
    NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    for (std::int32_t index = 0; index < npcRouteEntryCount; ++index, ++entry) {
        MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
        if ((entry->node = scenFindChara(control->scenarioTask, entry->name))) {
            WarmStartNpcRoute(entry->name);
            npcActiveStreamCost += entry->streamCost;
            entry->loadHumanResult = 1;
            BindNpcRouteCharacter(entry, 1);
        }
    }
}

void BindNpcRouteCharacter(NpcRouteLiveEntry *entry, std::int32_t rebinding) {
    entry->flags = (entry->flags & ~1U) | 2U;
    MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    entry->node = scenFindChara(control->scenarioTask, entry->name);
    entry->motionWork = charFindMotionwork(entry->node);
    npcSlotFlags[entry->poolIndex] |= 1U;
    BindNpcRouteMotionWork(&entry->stateContext, shen_name(), entry->motionWork);
    entry->streamRadius = 0.3f;
    entry->localPosition = entry->worldPosition;
    entry->localPosition.x -= npcRouteOrigin.x;
    entry->localPosition.z -= npcRouteOrigin.z;
    if (entry->eyeControlProfile)
        HandleNpcEyeControl(*entry);
    if ((npcScheduleFloor != -1000 && (static_cast<std::int16_t>(entry->packedMoveFlags) & ~0xff)) || (entry->flags & 0x2000U))
        ccmClearFlags(entry->node, 2);
    if (entry->flags & 0x08000000U) {
        Character *const node = entry->node;
        AssignCharacterControlFlags(node, (ccmGetFlags(node) & ~4U) | 0x800U);
    }
    if (entry->flags & 0x800U)
        SetCharacterType(entry->node, 3);
    if (rebinding)
        return;
    UpdateStreamedNpcMotion(entry);
    mtwkSetRequestedRootMode(entry->motionWork, 1);
    mtwkSetFrameTime(entry->motionWork, 20, LowerBody);
    if (entry->name == SHEN_NAME4('R', 'E', 'N', '_'))
        mtwkSetTimeRelated(entry->motionWork, 1, 0, 0xa204);
    const std::uint32_t flags = entry->flags;
    entry->flags = flags & ~0x01000000U;
    if (flags & 8U) {
        if (static_cast<std::int8_t>(entry->liveState) == 1) {
            entry->streamRadius = 0.35f;
            if ((&entry->stateContext)->routeFlags & 0x10U) {
                RestartNpcAreaRouteContext(entry->node, &entry->stateContext);
                RequestNpcRouteMotion(entry->node, &entry->stateContext, 0);
                return;
            }
        }
        mtwkRequestMotion(entry->motionWork,
            SelectNpcProfileMotion(entry->node, static_cast<std::int8_t>(entry->scriptRecord[5]), static_cast<std::int8_t>(entry->scriptRecord[4]),
                static_cast<std::int8_t>(entry->scriptRecord[8])),
            LowerBody);
        return;
    }
    std::int32_t applyMotion = 0;
    switch (static_cast<std::int8_t>(entry->liveState)) {
    case 1:
        entry->streamRadius = 0.35f;
        RestartNpcAreaRouteContext(entry->node, &entry->stateContext);
        RequestNpcRouteMotion(entry->node, &entry->stateContext, 0);
        break;
    case 3:
        SetCharacterWorldPosition(entry->node, &entry->localPosition);
        charaSetWorldRot(entry->node, entry->rotation);
        if (entry->flags & 0x400U) {
            mtwkSetRequestedRootMode(entry->motionWork, 0);
            ResumeNpcTimedMotion(entry);
            break;
        }
        applyMotion = 1;
        break;
    case 6:
        entry->currentMotionId = SelectNpcLeaningProfileMotion(entry->node, static_cast<std::int8_t>(entry->scriptRecord[5]),
            static_cast<std::int8_t>(entry->scriptRecord[4]), static_cast<std::int8_t>(entry->scriptRecord[8]));
        applyMotion = 1;
        break;
    case 5:
        ResumeNpcScheduleMotion(entry);
        break;
    case 4:
        ccmClearFlags(entry->node, 6);
        SetCharacterWorldPosition(entry->node, &entry->localPosition);
        SetCharacterType(entry->node, 3);
        applyMotion = 1;
        break;
    case 7:
        mtwkSetDrawOverrideData(entry->motionWork, 0);
        ccmClearFlags(entry->node, 12);
        SetCharacterWorldPosition(entry->node, &entry->localPosition);
        if (entry->flags & 0x40000U)
            entry->animationFrame = static_cast<std::int16_t>(static_cast<std::int32_t>(npcFrameCount + 2 * static_cast<std::int8_t>(entry->scriptRecord[8])) %
                static_cast<std::int32_t>(npcMotionClipFrameCounts[static_cast<std::int8_t>(entry->retained324)]));
        SetNpcHumanVisibilityChannels(entry, 0);
        break;
    case 8:
        if (entry->streamCost == 1) {
            mtwkSetDrawOverrideData(entry->motionWork, 0);
            ccmClearFlags(entry->node, 12);
        } else {
            NpcAreaRouteState *const state = GetNpcAreaPointRouteState(entry->currentAreaPoint);
            if (entry->specialAnimationContext) {
                entry->currentMotionId = ResolveNpcAreaAnimation(state, entry);
                if (!entry->specialAnimationContext)
                    entry->currentMotionId = ResolveNpcAreaAnimation(state, entry);
            } else {
                entry->currentMotionId = ResolveNpcAreaAnimation(state, entry);
            }
            if (!entry->currentMotionId)
                entry->currentMotionId = SelectNpcProfileMotion(entry->node, static_cast<std::int8_t>(entry->scriptRecord[5]),
                    static_cast<std::int8_t>(entry->scriptRecord[4]), static_cast<std::int8_t>(entry->scriptRecord[8]));
            ApplyNpcAreaMotion(entry, entry->currentMotionId);
            if (entry->routeMotionState == 16 || entry->routeMotionState == 20) {
                toggleCCMflagsByAmt(entry->node, 0x800U);
                entry->commandFlags |= 0x800U;
            }
        }
        break;
    default:
        entry->currentMotionId = SelectNpcProfileMotion(entry->node, static_cast<std::int8_t>(entry->scriptRecord[5]),
            static_cast<std::int8_t>(entry->scriptRecord[4]), static_cast<std::int8_t>(entry->scriptRecord[8]));
        applyMotion = 1;
        break;
    }
    if (applyMotion == 1) {
        mtwkRequestMotion(entry->motionWork, entry->currentMotionId, LowerBody);
        mtwkSetSpeed(entry->motionWork, entry->motionSpeed, LowerBody);
    }
}

#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t BeginNpcRouteStreamOut(NpcRouteLiveEntry *entry, std::int32_t forced) {
    if (!(entry->flags & 2U))
        return 0;
    if (entry->flags & 0x18U)
        return 0;
    entry->flags = (entry->flags & ~2U) | 4U;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (forced)
        entry->flags |= 0x20000000U;
    entry->fadeCounter = 0;
#else
    if (forced == 1)
        entry->flags |= 0x20000000U;
    else if (forced == 2)
        entry->flags |= 0x22000000U;
    entry->fadeCounter = 0;
#endif
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t UpdateNpcStreamFade(NpcRouteLiveEntry *entry) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!IsOfThisVisibilityType(entry->node, CVM_MotionworkDisplayCheck))
        entry->fadeCounter = 15;
    switch (entry->fadeCounter) {
    case 0:
        ++entry->fadeCounter;
        break;
    case 15:
        ReleaseNpcRouteStream(entry);
        return 1;
    default:
        SetCharacterAlpha(entry->node, 1.0f - static_cast<float>(entry->fadeCounter) / 15.0f);
        entry->fadeCounter = static_cast<std::int8_t>(entry->fadeCounter + 1);
        break;
    }
    return 0;
#else
    if (!IsOfThisVisibilityType(entry->node, CVM_MotionworkDisplayCheck))
        entry->fadeCounter = 15;
    switch (entry->fadeCounter) {
    case 0:
        npcSetAlphaOnOff(entry->node, 0);
        ++entry->fadeCounter;
        break;
    case 15:
        ReleaseNpcRouteStream(entry);
        return 1;
    default:
        if (std::abs(GetCharacterAlpha(entry->node)) < 0.00000011920929f)
            entry->fadeCounter = 15;
        else
            npcSetAlphaOnOff(entry->node, 0);
        break;
    }
    return 0;
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void ReleaseNpcRouteStream(NpcRouteLiveEntry *entry) {
    npcReleasePak(entry->loadHumanName);
    npcActiveStreamCost =
        SHENMUE_NPC_SIGNED(static_cast<std::uint32_t>(npcActiveStreamCost) - static_cast<std::uint32_t>(static_cast<std::int32_t>(entry->streamCost)));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    entry->flags &= 0xdffffff8U;
#else
    if (entry->flags & 0x10U) {
        entry->liveState = entry->previousLiveState;
        entry->specialMotionPhase = 0;
        entry->flags &= ~0x10U;
        entry->flags &= ~0x4000U;
    }
    entry->flags &= 0x5dffffe8U;
#endif
    entry->node = SHENMUE_NPC_NULL;
    entry->motionWork = SHENMUE_NPC_NULL;
    if (entry->flags & 0x400U)
        entry->timedMotionHandle->character = SHENMUE_NPC_NULL;
    npcSlotFlags[entry->poolIndex] &= 0xfeU;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    entry->fadeCounter = 0;
    entry->streamRouteChangeKind = 0;
    if (entry->flags & 0x10U) {
        entry->liveState = entry->previousLiveState;
        entry->specialMotionPhase = 0;
        entry->flags &= ~0x10U;
        entry->flags &= ~0x4000U;
    }
#else
    entry->fadeCounter = 0;
    entry->streamRouteChangeKind = 0;
#endif
    NpcRouteStateContextPrefix *context = &entry->stateContext;
    if (context->flags & 1U)
        ResetNpcRouteContext(context);
    entry->loadHumanResult = 8;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

void ComputeNpcTargetRotation(const Vector3 *position, const Vector3 *target, Vector3i *rotation) {
    Vector3 direction;
    direction.x = target->x - position->x;
    direction.y = target->y - position->y;
    float &zField = direction.z;
    const float z = target->z - position->z;
    zField = z;
    if (!(std::abs(direction.x) < 0.001f && std::abs(z) < 0.001f))
        rotation->y = static_cast<std::int16_t>(InverseFixedAtan2(direction.x, direction.z));
    else
        rotation->y = 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void HandleNpcEyeControl(NpcRouteLiveEntry &entry) {
    if (!entry.node)
        return;
    if (entry.eyeControlProfile != 23) {
        AT_SetEyeCtrl(entry.node, 0.0f, 0.0f, 0.0f);
        SetHighModelAndFaceFlagsForChara(
            entry.node, entry.eyeControlProfile, 30, static_cast<float>(static_cast<std::int8_t>(entry.routeEyeMode)) / 10.0f);
    } else {
        SetHighModelAndFaceFlagsForChara(entry.node, 0, 0, static_cast<float>(static_cast<std::int8_t>(entry.routeEyeMode)) / 10.0f);
        AT_SetEyeCtrl(entry.node, 30.0f, 1.0f, 1.0f);
    }
}
#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t TickNpcSpecialMotion(NpcRouteLiveEntry *entry) {
    if (!entry->node)
        return 0;
    if ((entry->flags & 0x4000U) && static_cast<std::int8_t>(entry->specialMotionPhase) < 9) {
        entry->flags &= ~0x4000U;
        entry->specialMotionPhase = 9;
    }
    if ((GetNpcRouteStateContext(entry)->flags & 0x1400U) == 0x400U) {
        if (!npcSlotFlags[entry->poolIndex])
            GetNpcRouteStateContext(entry)->routeFlags |= 0x10000U;
        else
            GetNpcRouteStateContext(entry)->routeFlags &= ~0x10000U;
        TickNpcRouteStateContext(GetNpcRouteStateContext(entry));
    }
    if (static_cast<std::int8_t>(entry->previousLiveState) == 9)
        TickNpcAreaRouteState(entry);
    Vector3 position;
    Vector3i facing, rotation;
    std::uint16_t motion;
    switch (static_cast<std::int8_t>(entry->specialMotionPhase)) {
    case 0:
    case 1:
    case 7:
    case 8:
        break;
    case 2:
        if (!mtwkSetRegionFlag(entry->motionWork, 0x41, 1, LowerBody))
            break;
        if (mtwkSetExtraFlag(entry->motionWork, 0x3a, 1))
            break;
        motion = SelectNpcIdleSpecialMotion(entry, static_cast<std::int8_t>(entry->scriptRecord[5]), static_cast<std::int8_t>(entry->scriptRecord[4]),
            static_cast<std::int8_t>(entry->scriptRecord[8]));
        if (!motion) {
            mtwkSetSpeed(entry->motionWork, 0.0f, LowerBody);
            entry->specialMotionPhase = 0;
            break;
        }
        if (motion != mtwkGetAnimationId(entry->motionWork, LowerBody))
            mtwkRequestMotion(entry->motionWork, motion, LowerBody);
        break;
    case 3:
        mtwkUpdateWithPosition(entry->motionWork, &entry->specialMotionTarget, 1);
        if (GetNpcRouteStateContext(entry)->flags & 0x400U) {
            GetNpcRouteStateContext(entry)->routeFlags |= 0x800U;
            entry->specialMotionPhase = 0;
            break;
        }
        if (static_cast<std::int8_t>(entry->previousLiveState) == 4) {
            entry->specialMotionPhase = 0;
            break;
        }
        entry->specialMotionPhase = 2;
        GetCharacterWorldPosition(entry->node, &position);
        GetCharacterWorldRotation(entry->node, &rotation);
        ComputeNpcTargetRotation(&position, &entry->specialMotionTarget, &facing);
        facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) - static_cast<std::int16_t>(rotation.y));
        if (static_cast<std::int8_t>(entry->previousLiveState) == 9) {
            std::uint32_t flags = GetNpcAreaSpecialMotionFlags(*entry);
            if (flags & 1U) {
                const std::uint32_t transition = SelectNpcAreaTransitionMotion(entry);
                motion = static_cast<std::uint16_t>(transition);
                if (motion && motion != mtwkGetAnimationId(entry->motionWork, LowerBody)) {
                    mtwkRequestMotion(entry->motionWork, motion, LowerBody);
                    flags = transition >> 16U;
                }
                if (flags & 4U) {
                    mtwkUpdateWithPosition(entry->motionWork, &entry->specialMotionTarget, 0);
                } else {
                    mtwkUpdateWithPosition(entry->motionWork, &entry->specialMotionTarget, 1);
                    if (flags & 8U) {
                        mtwkUpdateWithPosition(entry->motionWork, 0, 7);
                    } else if (flags & 0x70U) {
                        if (static_cast<std::int16_t>(facing.y) >= 0) {
                            if (flags & 0x10U)
                                mtwkUpdateWithPosition(entry->motionWork, 0, 10);
                            else
                                mtwkUpdateWithPosition(entry->motionWork, 0, 9);
                            if (flags & 0x20U)
                                mtwkUpdateWithPosition(entry->motionWork, 0, 13);
                        } else {
                            if (flags & 0x10U)
                                mtwkUpdateWithPosition(entry->motionWork, 0, 13);
                            else
                                mtwkUpdateWithPosition(entry->motionWork, 0, 12);
                            if (flags & 0x20U)
                                mtwkUpdateWithPosition(entry->motionWork, 0, 10);
                        }
                    }
                }
                entry->specialMotionPhase = 0;
                break;
            }
        }
        motion = 0;
        if (static_cast<std::int8_t>(entry->previousLiveState) == 9) {
            motion = static_cast<std::uint16_t>(SelectNpcAreaTransitionMotion(entry));
            if (motion)
                entry->specialMotionPhase = 0;
        }
        if (entry->flags & 0x800000U)
            break;
        entry->flags |= 0x800000U;
        if (static_cast<std::int16_t>(facing.y) >= 0) {
            if (static_cast<std::int16_t>(facing.y) > 0x4e38)
                facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) - 0x4e38);
        } else if (static_cast<std::int16_t>(facing.y) < -0x4e38)
            facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) + 0x4e38);
        if (!motion) {
            motion = SelectNpcSpecialMotion(entry, static_cast<std::int8_t>(entry->scriptRecord[5]), static_cast<std::int8_t>(entry->scriptRecord[4]),
                static_cast<std::int8_t>(entry->scriptRecord[8]));
            if (!motion) {
                mtwkSetSpeed(entry->motionWork, 0.0f, LowerBody);
                entry->specialMotionPhase = 0;
                break;
            }
        }
        if (!facing.y && motion == mtwkGetAnimationId(entry->motionWork, LowerBody))
            break;
        facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) + static_cast<std::int16_t>(rotation.y));
        mtwkCopyTransition(entry->motionWork, 0, facing.y, 13, 0);
        mtwkSetTimeRelated(entry->motionWork, 1, 5, motion);
        mtwkSetTimeRelated(entry->motionWork, 1, 0, motion);
        break;
    case 4:
        if (GetNpcRouteStateContext(entry)->flags & 0x100U)
            break;
        entry->specialMotionPhase = 0;
        GetCharacterWorldRotation(entry->node, &rotation);
        if (static_cast<std::int16_t>(rotation.y) != static_cast<std::int16_t>(entry->rotation.y))
            mtwkCopyTransition(entry->motionWork, 0, entry->rotation.y, 13, 0);
        break;
    case 5:
        entry->specialMotionPhase = 0;
        if (!QueryNpcSceneMotionPlaying(entry->name))
            mtwkRequestTargetFacing(entry->motionWork, &entry->specialMotionTarget, 0);
        else
            mtwkRequestTargetFacing(entry->motionWork, &entry->specialMotionTarget, 2);
        if (static_cast<std::int8_t>(entry->previousLiveState) == 4 || static_cast<std::int8_t>(entry->previousLiveState) == 9 ||
            (GetNpcRouteStateContext(entry)->flags & 0x400U))
            break;
        GetCharacterWorldPosition(entry->node, &position);
        GetCharacterWorldRotation(entry->node, &rotation);
        ComputeNpcTargetRotation(&position, &entry->specialMotionTarget, &facing);
        facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) - static_cast<std::int16_t>(rotation.y));
        if (static_cast<std::int16_t>(facing.y) >= 0) {
            if (static_cast<std::int16_t>(facing.y) > 0x4e38)
                facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) - 0x4e38);
        } else if (static_cast<std::int16_t>(facing.y) < -0x4e38)
            facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) + 0x4e38);
        facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) + static_cast<std::int16_t>(rotation.y));
        mtwkCopyTransition(entry->motionWork, 0, facing.y, 13, 0);
        motion = SelectNpcSpecialMotion(entry, static_cast<std::int8_t>(entry->scriptRecord[5]), static_cast<std::int8_t>(entry->scriptRecord[4]),
            static_cast<std::int8_t>(entry->scriptRecord[8]));
        if (!motion) {
            mtwkSetSpeed(entry->motionWork, 0.0f, LowerBody);
            break;
        }
        mtwkSetTimeRelated(entry->motionWork, 1, 5, motion);
        mtwkSetTimeRelated(entry->motionWork, 1, 0, motion);
        break;
    case 6:
        entry->specialMotionPhase = 0;
        mtwkRequestTargetFacing(entry->motionWork, 0, 0);
        break;
    case 9:
        if (GetNpcRouteStateContext(entry)->flags & 0x8000U)
            ResumeNpcRouteAfterSceneChange(entry->name);
        mtwkSetSpeed(entry->motionWork, entry->motionSpeed, LowerBody);
        switch (static_cast<std::int8_t>(entry->previousLiveState)) {
        case 5:
            entry->specialMotionPhase = 11;
            position = entry->worldPosition;
            position.x -= npcRouteOrigin.x;
            position.z -= npcRouteOrigin.z;
            mtwkCopyTransition(entry->motionWork, &position, entry->rotation.y, 6, 0);
            break;
        case 4:
        case 9:
            entry->liveState = entry->previousLiveState;
            entry->specialMotionPhase = 0;
            entry->flags &= ~0x10U;
            entry->commandFlags &= ~0x40U;
            ResumeNpcAreaSpecialMotion(entry);
            return 0;
        case 1:
            entry->liveState = entry->previousLiveState;
            entry->specialMotionPhase = 0;
            entry->flags &= ~0x10U;
            SetNpcRouteMotionState(GetNpcRouteStateContext(entry), shen_name(), 3);
            return 0;
        default: {
            entry->specialMotionPhase = 10;
            mtwkCopyTransition(entry->motionWork, &entry->specialMotionRestorePosition, entry->rotation.y, 6, 0);
            mtwkSetTimeRelated(entry->motionWork, 0, 6, 0);
            mtwkSetTimeRelated(entry->motionWork, 1, 5, entry->currentMotionId);
            MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
            if (scenGetCharaName(control->scenarioTask, entry->node) == SHEN_NAME4('R', 'E', 'N', '_'))
                mtwkSetTimeRelated(entry->motionWork, 1, 0, 0xa204);
            mtwkSetRegionEvalTime(entry->motionWork, static_cast<float>(entry->animationFrame), LowerBody);
            break;
        }
        }
        break;
    case 10:
    case 11:
        if (!mtwkSetExtraFlag(entry->motionWork, 0x3a, 1)) {
            if (static_cast<std::int8_t>(entry->specialMotionPhase) == 11)
                ResumeNpcScheduleMotion(entry);
            entry->liveState = entry->previousLiveState;
            entry->specialMotionPhase = 0;
            entry->flags &= ~0x10U;
            return 0;
        }
        break;
    }
    return 1;
}
#else
bool IsPartyCompanionOnStairs(shen_name name);

bool mtwkHasTrackCommand(const MotionWork *work, MotionRegion region);

std::int32_t TickNpcSpecialMotion(NpcRouteLiveEntry *entry) {
    if (!entry->node)
        return 0;
    if ((GetNpcRouteStateContext(entry)->flags & 0x1400U) == 0x400U) {
        if (!npcSlotFlags[entry->poolIndex])
            GetNpcRouteStateContext(entry)->routeFlags |= 0x10000U;
        else
            GetNpcRouteStateContext(entry)->routeFlags &= ~0x10000U;
        TickNpcRouteStateContext(GetNpcRouteStateContext(entry));
    }
    if (static_cast<std::int8_t>(entry->previousLiveState) == 8)
        TickNpcAreaRouteState(entry);
    Vector3 position;
    Vector3i facing, rotation;
    Vector3 turnProbe;
    Vector3i turnStair;
    Vector3 faceProbe;
    Vector3i faceStair;
    std::uint16_t motion;
    switch (static_cast<std::int8_t>(entry->specialMotionPhase)) {
    case 0:
    case 1:
    case 8:
    case 9:
        break;
    case 2:
        if (!mtwkSetRegionFlag(entry->motionWork, 0x41, 1, LowerBody) || mtwkSetExtraFlag(entry->motionWork, 0x3a, 1))
            break;
        motion = SelectNpcIdleSpecialMotion(entry, static_cast<std::int8_t>(entry->scriptRecord[5]), static_cast<std::int8_t>(entry->scriptRecord[4]),
            static_cast<std::int8_t>(entry->scriptRecord[8]));
        if (!motion) {
            mtwkSetSpeed(entry->motionWork, 0.0f, LowerBody);
            entry->specialMotionPhase = 0;
            break;
        }
        if (motion == mtwkGetAnimationId(entry->motionWork, LowerBody))
            break;
        if (static_cast<std::int8_t>(entry->previousLiveState) != 1)
            SetCharacterWorldPosition(entry->node, &entry->specialMotionRestorePosition);
        mtwkRequestMotion(entry->motionWork, motion, LowerBody);
        break;
    case 3: {
        mtwkUpdateWithPosition(entry->motionWork, &entry->specialMotionTarget, 1);
        const std::int8_t eyeControlProfile = entry->eyeControlProfile;
        if (eyeControlProfile) {
            entry->eyeControlProfile = 0;
            HandleNpcEyeControl(*entry);
            entry->eyeControlProfile = eyeControlProfile;
        }
        if (GetNpcRouteStateContext(entry)->flags & 0x400U) {
            SetNpcRouteMotionState(GetNpcRouteStateContext(entry), shen_name(), 2);
            entry->specialMotionPhase = 0;
            break;
        }
        if (static_cast<std::int8_t>(entry->previousLiveState) == 4 || IsPartyCompanionOnStairs(entry->name) == 1) {
            entry->specialMotionPhase = 0;
            break;
        }
        entry->specialMotionPhase = 2;
        GetCharacterWorldPosition(entry->node, &position);
        GetCharacterWorldRotation(entry->node, &rotation);
        ComputeNpcTargetRotation(&position, &entry->specialMotionTarget, &facing);
        facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) - static_cast<std::int16_t>(rotation.y));
        if (static_cast<std::int8_t>(entry->previousLiveState) == 8) {
            std::uint32_t flags = GetNpcAreaSpecialMotionFlags(*entry);
            if (flags & 1U) {
                const std::uint32_t transition = SelectNpcAreaTransitionMotion(entry);
                motion = static_cast<std::uint16_t>(transition);
                if (motion) {
                    if (motion != mtwkGetAnimationId(entry->motionWork, LowerBody))
                        mtwkRequestMotion(entry->motionWork, motion, LowerBody);
                    flags = transition >> 16U;
                }
                if (flags & 4U) {
                    mtwkUpdateWithPosition(entry->motionWork, &entry->specialMotionTarget, 0);
                } else {
                    mtwkUpdateWithPosition(entry->motionWork, &entry->specialMotionTarget, 1);
                    if (flags & 8U) {
                        mtwkUpdateWithPosition(entry->motionWork, 0, 7);
                    } else if (flags & 0x70U) {
                        if (static_cast<std::int16_t>(facing.y) >= 0) {
                            if (flags & 0x10U)
                                mtwkUpdateWithPosition(entry->motionWork, 0, 10);
                            else
                                mtwkUpdateWithPosition(entry->motionWork, 0, 9);
                            if (flags & 0x20U)
                                mtwkUpdateWithPosition(entry->motionWork, 0, 13);
                        } else {
                            if (flags & 0x10U)
                                mtwkUpdateWithPosition(entry->motionWork, 0, 13);
                            else
                                mtwkUpdateWithPosition(entry->motionWork, 0, 12);
                            if (flags & 0x20U)
                                mtwkUpdateWithPosition(entry->motionWork, 0, 10);
                        }
                    }
                }
                entry->specialMotionPhase = 0;
                break;
            }
        }
        motion = 0;
        if (static_cast<std::int8_t>(entry->previousLiveState) == 8) {
            motion = static_cast<std::uint16_t>(SelectNpcAreaTransitionMotion(entry));
            if (motion)
                entry->specialMotionPhase = 0;
        }
        if (entry->retained3b4)
            break;
        entry->retained3b4 = 1;
        if (GetNpcRouteStateContext(entry)->flags & 1U) {
            turnProbe = position;
            turnProbe.y -= 0.225f;
            if ((GetNpcRouteStateContext(entry)->flags & 0x10000U) || flddQueryStairOrigin(&turnProbe, &turnProbe, &turnStair.y))
                facing.y = 0;
        }
        if (static_cast<std::int16_t>(facing.y) >= 0)
            facing.y = static_cast<std::int16_t>(facing.y) - 0x4e38 > 0 ?
                static_cast<std::int16_t>(facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) - 0x4e38)) :
                0;
        else
            facing.y = static_cast<std::int16_t>(facing.y) + 0x4e38 < 0 ?
                static_cast<std::int16_t>(facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) + 0x4e38)) :
                0;
        if (!motion) {
            motion = SelectNpcSpecialMotion(entry, static_cast<std::int8_t>(entry->scriptRecord[5]), static_cast<std::int8_t>(entry->scriptRecord[4]),
                static_cast<std::int8_t>(entry->scriptRecord[8]));
            if (!motion) {
                mtwkSetSpeed(entry->motionWork, 0.0f, LowerBody);
                entry->specialMotionPhase = 0;
                break;
            }
        }
        if (!facing.y && motion == mtwkGetAnimationId(entry->motionWork, LowerBody))
            break;
        if (facing.y) {
            reinterpret_cast<std::uint8_t *>(&entry->streamingCountdown)[1] = entry->specialMotionPhase;
            entry->specialMotionPhase = 4;
            mtwkUpdateWithPosition(entry->motionWork, 0, 0);
            entry->counter3b6 = 0;
        }
        facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) + static_cast<std::int16_t>(rotation.y));
        mtwkCopyTransition(entry->motionWork, 0, facing.y, 13, 0);
        mtwkSetTimeRelated(entry->motionWork, 1, 5, motion);
        mtwkSetTimeRelated(entry->motionWork, 1, 0, motion);
        break;
    }
    case 4:
        if (mtwkSetExtraFlag(entry->motionWork, 0x3a, 1) && ++entry->counter3b6 <= 8)
            break;
        entry->specialMotionPhase = reinterpret_cast<std::uint8_t *>(&entry->streamingCountdown)[1];
        mtwkUpdateWithPosition(entry->motionWork, &entry->specialMotionTarget, 1);
        break;
    case 5:
        if (GetNpcRouteStateContext(entry)->flags & 0x100U)
            break;
        entry->specialMotionPhase = 0;
        if (static_cast<std::int8_t>(entry->previousLiveState) == 4 || IsPartyCompanionOnStairs(entry->name) == 1)
            break;
        GetCharacterWorldRotation(entry->node, &rotation);
        if (static_cast<std::int16_t>(rotation.y) != static_cast<std::int16_t>(entry->rotation.y))
            mtwkCopyTransition(entry->motionWork, 0, entry->rotation.y, 13, 0);
        break;
    case 6: {
        entry->specialMotionPhase = 0;
        const bool upperTrack = mtwkHasTrackCommand(entry->motionWork, static_cast<MotionRegion>(3));
        const bool lowerTrack = mtwkHasTrackCommand(entry->motionWork, static_cast<MotionRegion>(4));
        if (!upperTrack && !lowerTrack)
            mtwkRequestTargetFacing(entry->motionWork, &entry->specialMotionTarget, 0);
        else if (!upperTrack)
            mtwkRequestTargetFacing(entry->motionWork, &entry->specialMotionTarget, 4);
        else {
            if (lowerTrack) {
                mtwkUpdateWithPosition(entry->motionWork, &entry->specialMotionTarget, 0);
                break;
            }
            mtwkRequestTargetFacing(entry->motionWork, &entry->specialMotionTarget, 2);
        }
        if (static_cast<std::int8_t>(entry->previousLiveState) == 4 || static_cast<std::int8_t>(entry->previousLiveState) == 8)
            break;
        if (IsPartyCompanionOnStairs(entry->name) == 1 || (GetNpcRouteStateContext(entry)->flags & 0x400U))
            break;
        GetCharacterWorldPosition(entry->node, &position);
        GetCharacterWorldRotation(entry->node, &rotation);
        ComputeNpcTargetRotation(&position, &entry->specialMotionTarget, &facing);
        facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) - static_cast<std::int16_t>(rotation.y));
        if (GetNpcRouteStateContext(entry)->flags & 1U) {
            faceProbe = position;
            faceProbe.y -= 0.225f;
            if (flddQueryStairOrigin(&faceProbe, &faceProbe, &faceStair.y))
                facing.y = 0;
        }
        if (GetNpcRouteStateContext(entry)->flags & 0x10000U)
            facing.y = 0;
        if (static_cast<std::int16_t>(facing.y) >= 0)
            facing.y = static_cast<std::int16_t>(facing.y) - 0x4e38 > 0 ?
                static_cast<std::int16_t>(facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) - 0x4e38)) :
                0;
        else
            facing.y = static_cast<std::int16_t>(facing.y) + 0x4e38 < 0 ?
                static_cast<std::int16_t>(facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) + 0x4e38)) :
                0;
        facing.y = static_cast<std::int16_t>(static_cast<std::int16_t>(facing.y) + static_cast<std::int16_t>(rotation.y));
        mtwkCopyTransition(entry->motionWork, 0, facing.y, 13, 0);
        motion = SelectNpcSpecialMotion(entry, static_cast<std::int8_t>(entry->scriptRecord[5]), static_cast<std::int8_t>(entry->scriptRecord[4]),
            static_cast<std::int8_t>(entry->scriptRecord[8]));
        if (!motion) {
            mtwkSetSpeed(entry->motionWork, 0.0f, LowerBody);
            break;
        }
        mtwkSetTimeRelated(entry->motionWork, 1, 5, motion);
        mtwkSetTimeRelated(entry->motionWork, 1, 0, motion);
        break;
    }
    case 7:
        entry->specialMotionPhase = 0;
        mtwkRequestTargetFacing(entry->motionWork, 0, 0);
        break;
    case 10:
        if (GetNpcRouteStateContext(entry)->flags & 0x8000U)
            ResumeNpcRouteAfterSceneChange(entry->name);
        if (entry->eyeControlProfile)
            HandleNpcEyeControl(*entry);
        mtwkSetTimeRelated(entry->motionWork, 0, 0, 0);
        if (entry->name == SHEN_NAME4('R', 'E', 'N', '_'))
            mtwkSetTimeRelated(entry->motionWork, 1, 0, 0xa204);
        mtwkSetSpeed(entry->motionWork, entry->motionSpeed, LowerBody);
        switch (static_cast<std::int8_t>(entry->previousLiveState)) {
        case 5:
            entry->specialMotionPhase = 12;
            position = entry->worldPosition;
            position.x -= npcRouteOrigin.x;
            position.z -= npcRouteOrigin.z;
            mtwkCopyTransition(entry->motionWork, &position, entry->rotation.y, 6, 0);
            break;
        case 4:
        case 8:
            entry->liveState = entry->previousLiveState;
            entry->specialMotionPhase = 0;
            entry->flags &= ~0x10U;
            entry->flags &= ~0x4000U;
            entry->commandFlags &= ~0x40U;
            ResumeNpcAreaSpecialMotion(entry);
            return 0;
        case 1:
            entry->liveState = entry->previousLiveState;
            entry->specialMotionPhase = 0;
            entry->flags &= ~0x10U;
            entry->flags &= ~0x4000U;
            SetNpcRouteMotionState(GetNpcRouteStateContext(entry), shen_name(1), 3);
            return 0;
        default: {
            entry->specialMotionPhase = 11;
            mtwkCopyTransition(entry->motionWork, &entry->specialMotionRestorePosition, entry->rotation.y, 6, 0);
            mtwkSetTimeRelated(entry->motionWork, 0, 6, 0);
            mtwkSetTimeRelated(entry->motionWork, 1, 5, entry->currentMotionId);
            MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
            if (scenGetCharaName(control->scenarioTask, entry->node) == SHEN_NAME4('R', 'E', 'N', '_'))
                mtwkSetTimeRelated(entry->motionWork, 1, 0, 0xa204);
            mtwkSetRegionEvalTime(entry->motionWork, static_cast<float>(entry->animationFrame), LowerBody);
            break;
        }
        }
        break;
    case 11:
    case 12:
        if (!mtwkSetExtraFlag(entry->motionWork, 0x3a, 1)) {
            if (static_cast<std::int8_t>(entry->specialMotionPhase) == 12)
                ResumeNpcScheduleMotion(entry);
            entry->liveState = entry->previousLiveState;
            entry->specialMotionPhase = 0;
            entry->flags &= ~0x10U;
            entry->flags &= ~0x4000U;
            return 0;
        }
        break;
    }
    return 1;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void RankNpcStreamEntry(NpcRouteLiveEntry *entry) {
    *reinterpret_cast<float *>(entry->retained364) = entry->streamSortKey;
#else
void RankNpcStreamEntry(NpcRouteLiveEntry *entry, std::uint8_t *slot) {
#endif
    Vector3 point;
    if (std::fabs(entry->localPosition.y) < FLT_EPSILON) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        camCtrlGetNextCamPos(&point);
        am2Vector3SubtractInPlace(&point, &entry->localPosition);
        point.y = 0.0f;
#else
        am2Vector3Subtract(&point, &npcStreamCameraPosition, &entry->localPosition);
#endif
    } else
        Matrix4x4::TransformPoint(entry->localPosition, point);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    point.x += point.x;
#endif
    point.z += 4.5f;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    entry->streamSortKey = Vector3::CalcMagnitude(point);
    point.z += npcStreamThrottleWithBias;
    entry->streamSortKey += Vector3::CalcMagnitude(point);
    if (entry->streamSortKey < 50.0f)
        npcSlotFlags[entry->poolIndex] |= 2U;
    else
        npcSlotFlags[entry->poolIndex] &= ~2U;
    if (*reinterpret_cast<float *>(entry->retained36c) > FLT_EPSILON) {
        entry->streamSortKey -= *reinterpret_cast<float *>(entry->retained36c);
        if (entry->streamSortKey < 0.0f)
            entry->streamSortKey = 0.0f;
    } else if (*reinterpret_cast<float *>(entry->retained36c) < -FLT_EPSILON)
        entry->streamSortKey -= *reinterpret_cast<float *>(entry->retained36c);
    if (entry->flags & 0x10000U) {
        entry->streamSortKey -= 2.0f;
        if (entry->streamSortKey < 0.0f)
            entry->streamSortKey = 0.0f;
    }
    if (entry->flags & 0x200U)
        entry->streamSortKey = 0.0f;
    else
        entry->streamSortKey += 0.0099999998f;
    NpcRouteLiveEntry *insertion = entry;
    if (!entry->previous) {
        while (insertion->next && insertion->next->streamSortKey < entry->streamSortKey)
            insertion = insertion->next;
    } else if (entry->streamSortKey < entry->previous->streamSortKey) {
        while (insertion->previous) {
            insertion = insertion->previous;
            if (!(insertion->streamSortKey > entry->streamSortKey))
                break;
        }
    } else if (!entry->next) {
        while (insertion->previous) {
            insertion = insertion->previous;
            if (!(insertion->streamSortKey > entry->streamSortKey))
                break;
        }
    } else if (entry->next->streamSortKey < entry->streamSortKey) {
        while (insertion->next && insertion->next->streamSortKey < entry->streamSortKey)
            insertion = insertion->next;
    }
#else
    float sortKey = Vector3::CalcMagnitude(point);
    point.z += npcStreamThrottleWithBias;
    sortKey += Vector3::CalcMagnitude(point);
    if (sortKey < 50.0f)
        *slot |= 2U;
    else
        *slot &= ~2U;
    if (entry->streamDistanceBias != 0.0f) {
        sortKey -= entry->streamDistanceBias;
        if (sortKey < 0.0f)
            sortKey = 0.0f;
    }
    if (entry->flags & 0x200U)
        sortKey = 0.0f;
    else
        sortKey += 0.0099999998f;
    NpcRouteLiveEntry *insertion = entry;
    NpcRouteLiveEntry *neighbor;
    if (!entry->previous) {
        while ((neighbor = insertion->next) && neighbor->streamSortKey < sortKey)
            insertion = neighbor;
    } else if (sortKey < entry->previous->streamSortKey || !entry->next) {
        while ((neighbor = insertion->previous) && neighbor->streamSortKey > sortKey)
            insertion = neighbor;
    } else {
        while ((neighbor = insertion->next) && neighbor->streamSortKey < sortKey)
            insertion = neighbor;
    }
    entry->streamSortKey = sortKey;
#endif
    if (insertion == entry || insertion->next == entry)
        return;
    if (entry->previous)
        entry->previous->next = entry->next;
    else
        npcCrowdHead = entry->next;
    if (entry->next)
        entry->next->previous = entry->previous;
    entry->next = insertion->next;
    entry->previous = insertion;
    if (entry->next)
        entry->next->previous = entry;
    if (entry->previous)
        entry->previous->next = entry;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void UpdateStreamedNpcMotion(NpcRouteLiveEntry *entry) {
    if (!entry->node)
        return;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FindNpcIntersectionInScene(entry->localPosition, entry->packedMoveFlags);
    if (entry->flags & 0xa000U)
        entry->localPosition.y = entry->forcedY;
    SetCharacterWorldPosition(entry->node, &entry->localPosition);
    charaSetWorldRot(entry->node, entry->rotation);
    if (camCtrlIsInsideDepthScaledRect(entry->localPosition, 2.0f))
        entry->streamRetryTicks = 0;
    else
        ++entry->streamRetryTicks;
#else
    if (entry->flags & 0xa000U)
        entry->localPosition.y = entry->forcedY;
    else if (!(entry->flags & 0x1000000U))
        FindNpcIntersectionInScene(entry->localPosition, entry->packedMoveFlags);
    SetCharacterWorldPosition(entry->node, &entry->localPosition);
    charaSetWorldRot(entry->node, entry->rotation);
#endif
    mtwkSetEnabled(entry->motionWork, 1);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void ApplyNpcCommandMotion(NpcRouteLiveEntry *entry, std::int32_t opcode) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (!entry->node)
        return;
    if (opcode != 40 && entry->currentMotionId == mtwkGetAnimationId(entry->motionWork, LowerBody) && mtwkIsMotionNonLooping(entry->motionWork, 0))
        return;
    switch (opcode) {
    case 8:
        mtwkSetRequestedRootMode(entry->motionWork, 1);
        mtwkSetFrameTime(entry->motionWork, 20, LowerBody);
        ccmClearFlags(entry->node, 6);
        SetCharacterType(entry->node, 3);
        break;
    case 40:
        mtwkSetRequestedRootMode(entry->motionWork, 0);
        ResumeNpcTimedMotion(entry);
        break;
    case 7:
    case 10:
        mtwkSetRequestedRootMode(entry->motionWork, 1);
        mtwkSetFrameTime(entry->motionWork, 20, LowerBody);
        break;
    }
    if (entry->flags & 0xa000U)
        entry->localPosition.y = entry->forcedY;
    else
        FindNpcIntersectionInScene(entry->localPosition, entry->packedMoveFlags);
    SetCharacterWorldPosition(entry->node, &entry->localPosition);
    charaSetWorldRot(entry->node, entry->rotation);
    if (opcode != 40) {
        mtwkRequestMotion(entry->motionWork, entry->currentMotionId, LowerBody);
        mtwkSetSpeed(entry->motionWork, entry->motionSpeed, LowerBody);
    }
    entry->streamRadius = 0.3f;
#else
    if (!entry->node || (entry->currentMotionId == mtwkGetAnimationId(entry->motionWork, LowerBody) && mtwkIsMotionNonLooping(entry->motionWork, 0)))
        return;
    switch (opcode) {
    case 8:
        mtwkSetRequestedRootMode(entry->motionWork, 1);
        mtwkSetFrameTime(entry->motionWork, 20, LowerBody);
        AssignCharacterControlFlags(entry->node, ccmGetFlags(entry->node) & ~6U);
        mtwkAssignDrawCallback(entry->node, NpcRouteCollisionNullsub);
        break;
    case 40:
        mtwkSetRequestedRootMode(entry->motionWork, 0);
        ResumeNpcTimedMotion(entry);
        break;
    case 7:
    case 10:
    case 16:
        mtwkSetRequestedRootMode(entry->motionWork, 1);
        mtwkSetFrameTime(entry->motionWork, 20, LowerBody);
        break;
    }
    if (entry->flags & 0xa000U)
        entry->localPosition.y = entry->forcedY;
    else
        FindNpcIntersectionInScene(entry->localPosition, entry->packedMoveFlags);
    SetCharacterWorldPosition(entry->node, &entry->localPosition);
    charaSetWorldRot(entry->node, entry->rotation);
    mtwkRequestMotion(entry->motionWork, entry->currentMotionId, LowerBody);
    mtwkSetSpeed(entry->motionWork, entry->motionSpeed, LowerBody);
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ResumeNpcScheduleMotion(NpcRouteLiveEntry *entry) {
    std::int32_t phase = static_cast<std::int32_t>(npcFrameCount) + 2 * static_cast<std::int8_t>(entry->scriptRecord[8]);
    if (mtwkGetAnimationId(entry->motionWork, LowerBody))
        phase += 20;
    mtwkRequestMotion(entry->motionWork, entry->currentMotionId, LowerBody);
    mtwkSetRequestedRootMode(entry->motionWork, 1);
    mtwkSetFrameTime(entry->motionWork, 20, LowerBody);
    mtwkSetSpeed(entry->motionWork, entry->motionSpeed, LowerBody);
    float frame;
    mtwkSetRegionEvalTime(
        entry->motionWork, frame = static_cast<float>(phase % (static_cast<std::int32_t>(GetMotionFrameCount(entry->currentMotionId)) - 1)), LowerBody);
    Vector3 track;
    SampleNativeMotionRoot(entry->currentMotionId, charGetMotionRigType(entry->node), frame, &track);
    matrix_stack::PushUnitMatrix();
    Matrix4x4::preTranslate(entry->localPosition.x, entry->localPosition.y, entry->localPosition.z);
    Matrix4x4::SetViewMatrixFromEuler(entry->rotation.x, entry->rotation.y, entry->rotation.z);
    Matrix4x4::preTranslate(track.x, 0.0f, track.z);
    matrix_stack::GetTranslation(&track);
    PopCurrentMatrix(1);
    SetCharacterWorldPosition(entry->node, &track);
    charaSetWorldRot(entry->node, entry->rotation);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    AssignCharacterControlFlags(entry->node, ccmGetFlags(entry->node) & ~6U);
#else
    ccmClearFlags(entry->node, 6);
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
bool SelectNpcScheduleBranch(NpcRouteLiveEntry *entry, std::int32_t index) {
    if (!*reinterpret_cast<const std::int32_t *>(entry->scriptRecord + 0x34))
        return false;
    const std::int32_t *record = reinterpret_cast<const std::int32_t *>(entry->scriptRecord + 0x34);
    for (std::int32_t current = 0; current < index; ++current) {
        const std::int32_t offset = *record;
        if (!offset)
            return false;
        record = reinterpret_cast<const std::int32_t *>(reinterpret_cast<const std::byte *>(record) + offset);
    }
    entry->currentCommand = reinterpret_cast<const std::byte *>(++record);
    *reinterpret_cast<std::int8_t *>(&entry->retained31c) = static_cast<std::int8_t>(index);
    entry->loopCommand = 0;
    entry->nextTimedCommand = FindNextNpcTimedCommand(entry->currentCommand);
    if (entry->nextTimedCommand)
        entry->nextTimedCommandTime = NpcTimedCommandTime(entry->nextTimedCommand);
    return true;
}
#else
const std::byte *FindNpcScheduleBranch(const NpcRouteLiveEntry *entry, std::int32_t index) {
    const std::int32_t *record = reinterpret_cast<const std::int32_t *>(entry->scriptRecord + 0x34);
    while (--index != -1) {
        if (!*record)
            return 0;
        record = reinterpret_cast<const std::int32_t *>(reinterpret_cast<const std::byte *>(record) + *record);
    }
    return reinterpret_cast<const std::byte *>(++record);
}

void ClearNpcDeferredBranches(NpcRouteLiveEntry *entry);

bool SelectNpcScheduleBranch(NpcRouteLiveEntry *entry, std::int32_t index, std::int32_t mode) {
    const std::byte *const command = FindNpcScheduleBranch(entry, index);
    if (!command)
        return false;
    entry->currentCommand = command;
    *reinterpret_cast<std::int8_t *>(&entry->retained31c) = static_cast<std::int8_t>(index);
    entry->loopCommand = 0;
    entry->nextTimedCommand = FindNextNpcTimedCommand(entry->currentCommand);
    if (entry->nextTimedCommand)
        entry->nextTimedCommandTime = NpcTimedCommandTime(entry->nextTimedCommand);
    if (mode == 1)
        ClearNpcDeferredBranches(entry);
    return true;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
const std::byte *FindNextNpcTimedCommand(const std::byte *cursor) {
    const std::uint32_t *command = reinterpret_cast<const std::uint32_t *>(cursor);
    for (; ; command += npcOpcodeSizeDwords[*command]) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (*command >= 56U)
#else
        if (*command >= 59U)
#endif
            return 0;
        if (*command == 1)
            break;
    }
    return reinterpret_cast<const std::byte *>(command);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t NpcRouteConditionsChanged(NpcRouteLiveEntry *entry) {
    if (!*reinterpret_cast<const std::uint32_t *>(entry->scriptRecord + 0x34))
        return 0;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    const std::uint32_t *command = reinterpret_cast<const std::uint32_t *>(entry->scriptRecord + 0x38);
    std::uint32_t found = 0xffffffffU;
    std::uint32_t selected = 0xffffffffU;
    std::int32_t jumps = 0;
    while (*command <= 58U && *command != 6U) {
        switch (*command) {
        case 0x0b:
        case 0x1e:
        case 0x2b:
            if (command[4] != 2U &&
                EvaluateNpcBranchCondition(
                    entry, (command[4] << 16U) | command[1], command[2], (npcCurrentDateTime.hour * 3600 + npcCurrentDateTime.minute * 60) * 2))
                selected = command[3];
            break;
        case 0x27:
            if (command[1] == npcLoadedArea)
                selected = command[2];
            break;
        case 0x0c:
            if ((command[1] & 0xffffU) == (npcLoadedArea & 0xffffU))
                selected = command[2];
            break;
        case 0x0d:
            if (static_cast<std::int8_t>(npcCurrentDateTime.week) != 0 && static_cast<std::int8_t>(npcCurrentDateTime.week) != 6)
                selected = command[1];
            break;
        case 0x0e:
            if (static_cast<std::int8_t>(npcCurrentDateTime.week) == 0 || static_cast<std::int8_t>(npcCurrentDateTime.week) == 6)
                selected = command[1];
            break;
        case 0x0f: {
            const NpcRouteLiveEntry *const other = FindNpcRouteEntry(shen_name(command[1]));
            if (other && static_cast<std::int8_t>(other->scriptRecord[6]) == npcCurrentDateTime.month &&
                static_cast<std::int8_t>(other->scriptRecord[7]) == npcCurrentDateTime.day)
                selected = command[2];
            break;
        }
        case 0x39:
            if ((reinterpret_cast<const std::int32_t *>(command)[1] & 0xff) == npcCurrentDateTime.month &&
                ((reinterpret_cast<const std::int32_t *>(command)[1] >> 8) & 0xff) == npcCurrentDateTime.day)
                selected = command[2];
            break;
        case 0x30:
            switch (command[1]) {
            case 0:
                if (npcEndOfDayWeatherForecast < 0.15f)
                    selected = command[2];
                break;
            case 1:
                if (!(npcEndOfDayWeatherForecast < 0.15f))
                    selected = command[2];
            }
        }
        if (selected != 0xffffffffU) {
            if (selected != static_cast<std::uint32_t>(*reinterpret_cast<const std::int8_t *>(&entry->retained31c))) {
                if (++jumps > 0x100)
                    return 1;
                command = reinterpret_cast<const std::uint32_t *>(FindNpcScheduleBranch(entry, selected));
                found = selected;
                if (!command)
                    return 0;
                selected = 0xffffffffU;
            } else
                return 0;
        } else
            command = reinterpret_cast<const std::uint32_t *>(reinterpret_cast<const std::byte *>(command) + (npcOpcodeSizeDwords[*command] << 2));
    }
    if (found == 0xffffffffU && *reinterpret_cast<const std::int8_t *>(&entry->retained31c) == -1)
        return 0;
    return 1;
}
#else
    const std::uint32_t *command = reinterpret_cast<const std::uint32_t *>(entry->scriptRecord + 0x38);
    std::uint32_t selected = 0xffffffffU;
    for (; *command < 56U; command += npcOpcodeSizeDwords[*command]) {
        switch (*command) {
        case 0x0b:
        case 0x1e:
        case 0x2b:
            if (EvaluateNpcBranchCondition(
                    entry, (command[4] << 16U) | command[1], command[2], (npcCurrentDateTime.hour * 3600 + npcCurrentDateTime.minute * 60) * 2))
                selected = command[3];
            break;
        case 0x27:
            if (command[1] == npcLoadedArea)
                selected = command[2];
            break;
        case 0x0c:
            if ((command[1] & 0xffffU) == (npcLoadedArea & 0xffffU))
                selected = command[2];
            break;
        case 0x0d:
            if (static_cast<std::int8_t>(npcCurrentDateTime.week) != 0 && static_cast<std::int8_t>(npcCurrentDateTime.week) != 6)
                selected = command[1];
            break;
        case 0x0e:
            if (static_cast<std::int8_t>(npcCurrentDateTime.week) == 0 || static_cast<std::int8_t>(npcCurrentDateTime.week) == 6)
                selected = command[1];
            break;
        case 0x0f: {
            const NpcRouteLiveEntry *const other = FindNpcRouteEntry(shen_name(command[1]));
            if (other && static_cast<std::int8_t>(other->scriptRecord[6]) == npcCurrentDateTime.month &&
                static_cast<std::int8_t>(other->scriptRecord[7]) == npcCurrentDateTime.day)
                selected = command[2];
            break;
        }
        case 0x30:
            switch (command[1]) {
            case 0:
                if (npcEndOfDayWeatherForecast < 0.15f)
                    selected = command[2];
                break;
            case 1:
                if (!(npcEndOfDayWeatherForecast < 0.15f))
                    selected = command[2];
            }
        }
        if (selected != 0xffffffffU && selected != static_cast<std::uint32_t>(*reinterpret_cast<const std::int8_t *>(&entry->retained31c)))
            return 1;
    }
    if (selected == 0xffffffffU && *reinterpret_cast<const std::int8_t *>(&entry->retained31c) != -1)
        return 1;
    return 0;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
NpcRouteStateContextPrefix *FindNpcRouteStateContext(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return 0;
    return &entry->stateContext;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t npcGetPosFor(shen_name name, Vector3 *position) {
    const NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return 0;
    if (!npcPositionQueryMode) {
        if (!entry->node)
            return 0;
        npcPositionQueryMode = 1;
    }
    Vector3 local = entry->worldPosition;
    local.x -= npcRouteOrigin.x;
    local.z -= npcRouteOrigin.z;
    *position = local;
    return 1;
}

#else

std::int32_t npcGetPosFor(shen_name character, Vector3 *position) {
    if (!npcRegistryTask.current)
        return 0;
    for (const NpcRouteLiveEntry &entry : npcRouteEntries) {
        if (entry.name.name != character.name)
            continue;
        if (!npcPositionQueryMode) {
            if (!entry.node)
                return 0;
            npcPositionQueryMode = 1;
        }
        *position = entry.worldPosition;
        position->x -= npcSchedule.areaOrigin.x;
        position->z -= npcSchedule.areaOrigin.z;
        return 1;
    }
    return 0;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

std::int64_t MarkNpcRoutePartyControl(shen_name character) {
    if (!npcRegistryTask.current)
        return 0;
    for (NpcRouteLiveEntry &entry : npcRouteEntries) {
        if (entry.name.name != character.name)
            continue;
        if (!(entry.flags & NRSF_AbstractActive))
            return 0;
        entry.flags |= NRSF_Unknown80;
        return 1;
    }
    return 0;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

std::int64_t ClearNpcRoutePartyControl(shen_name character) {
    if (!npcRegistryTask.current)
        return 0;
    for (NpcRouteLiveEntry &entry : npcRouteEntries) {
        if (entry.name.name != character.name)
            continue;
        if (!(entry.flags & NRSF_AbstractActive))
            return 0;
        entry.flags &= ~NRSF_Unknown80;
        return 1;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::uint32_t SetNpcRouteControlHold(shen_name name, std::int32_t enabled) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    std::int32_t previous;
    if (!entry)
        return 0;
    previous = static_cast<std::int32_t>(entry->controlFlags) >> 5 & 1;
    if (enabled)
        entry->controlFlags |= 0x20U;
    else
        entry->controlFlags &= ~0x20U;
    return previous;
}

#else

// @verified - p
std::uint64_t SetNpcRouteControlHold(shen_name character, std::int32_t enabled) {
    if (!npcRegistryTask.current)
        return 0;
    for (std::size_t index = 0; index < npcAuthoredEntryCount; ++index) {
        NpcRouteLiveEntry &entry = npcRouteEntries[index];
        if (entry.name.name != character.name)
            continue;
        const std::uint32_t previous = entry.controlFlags;
        entry.controlFlags = enabled ? previous | 0x20U : previous & ~0x20U;
        return (previous & 0x20U) != 0;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t QueueNpcMotionAttachment(NpcRouteLiveEntry *entry, std::uint16_t motion, std::int32_t flags, std::int32_t slot) {
    if (!motion)
        return 0;
    entry->motionAttachments[slot].motion = static_cast<std::uint16_t>(motion);
    entry->motionAttachments[slot].flags = (entry->motionAttachments[slot].flags & 0xffc1U) | (flags & 0x3eU);
    std::uint16_t available = flags & 0x1eU;
    for (std::int32_t index = 0; index < slot; ++index)
        if (entry->motionAttachments[index].motion)
            available &= ~(entry->motionAttachments[index].flags & 0x1eU);
    if (available)
        return 1;
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void CaptureNpcMotionAttachmentFrame(NpcRouteLiveEntry *entry, NpcMotionAttachment *attachment) {
    for (std::int32_t region = 1; region < 5; ++region) {
        const MotionRegion part = static_cast<MotionRegion>(region);
        if (((attachment->flags >> region) & 1) && mtwkSetRegionFlag(entry->motionWork, 0x48, 1, part) &&
            attachment->motion == mtwkGetAnimationId(entry->motionWork, part)) {
            attachment->frame = mtwkGetFrame(entry->motionWork, part);
            if (mtwkSetRegionFlag(entry->motionWork, 0x44, 1, part))
                attachment->frame -= 12.0f;
            return;
        }
    }
    attachment->frame = -12.0f;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void RequestNpcMotionAttachmentRegion(NpcRouteLiveEntry *entry, const NpcMotionAttachment *attachment, std::uint32_t region) {
    const MotionRegion part = static_cast<MotionRegion>(region);
    float frame = attachment->frame + 12.0f;
    frame *= mtwkGetSpeed(entry->motionWork, part);
    const float last = static_cast<float>(static_cast<std::int32_t>(GetMotionFrameCount(attachment->motion))) - 1.0f;
    if (last < 0.0f)
        return;
    if (attachment->flags & 0x20U) {
        while (frame > last)
            frame -= last;
    } else if (frame > last)
        frame = last;
    mtwkRequestMotion(entry->motionWork, attachment->motion, part);
    mtwkSetRegionEvalTime(entry->motionWork, frame, part);
    mtwkSetRequestedRootMode(entry->motionWork, 1);
    mtwkSetFrameTime(entry->motionWork, 12, part);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void EvaluateNpcMotionAttachments(NpcRouteLiveEntry *entry) {
    std::int32_t complete[3] = {0, 0, 0};
    std::int32_t slot;
    for (slot = 0; slot < 3; ++slot) {
        if (entry->motionAttachments[slot].motion)
            CaptureNpcMotionAttachmentFrame(entry, &entry->motionAttachments[slot]);
        else
            entry->motionAttachments[slot].flags = 0;
    }
    for (std::int32_t region = 1; region < 5; ++region) {
        std::int32_t used = 0;
        for (slot = 0; slot < 3; ++slot) {
            if (entry->motionAttachments[slot].motion && !(entry->motionAttachments[slot].flags & 0x40)) {
                const std::uint16_t flags = entry->motionAttachments[slot].flags;
                if ((flags >> region) & 1) {
                    used |= flags & (1 << region);
                    std::uint16_t active = mtwkGetAnimationId(entry->motionWork, static_cast<MotionRegion>(region));
                    if (!mtwkSetRegionFlag(entry->motionWork, 0x48, 1, static_cast<MotionRegion>(region)))
                        active = 0;
                    const std::uint16_t queued = mtwkGetQueuedAnimationId(entry->motionWork, static_cast<MotionRegion>(region));
                    if ((!active && !queued) || (active && entry->motionAttachments[slot].motion != active) ||
                        (queued && entry->motionAttachments[slot].motion != queued))
                        RequestNpcMotionAttachmentRegion(entry, &entry->motionAttachments[slot], region);
                    else if (!(entry->motionAttachments[slot].flags & 0x20) &&
                        mtwkSetRegionFlag(entry->motionWork, 0x41, 1, static_cast<MotionRegion>(region))) {
                        mtwkRequestRegionDetach(entry->motionWork, static_cast<MotionRegion>(region));
                        complete[slot] = 1;
                    }
                    break;
                }
            }
        }
        if (!used)
            mtwkRequestRegionDetach(entry->motionWork, static_cast<MotionRegion>(region));
    }
    for (slot = 0; slot < 3; ++slot)
        if (complete[slot]) {
            entry->motionAttachments[slot].motion = 0;
            entry->motionAttachments[slot].flags = 0;
        }
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
bool IsNpcSceneMotionPlaying(shen_name name) {
    const NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (entry && entry->node) {
        for (std::int32_t region = 1; region < 5; ++region) {
            const MotionRegion part = static_cast<MotionRegion>(region);
            if (mtwkSetRegionFlag(entry->motionWork, 0x48, 1, part)) {
                const std::uint32_t animation = mtwkGetAnimationId(entry->motionWork, part);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                std::uint32_t motion;
                if (entry->flags & 0x10U)
                    motion = RemapNpcMotionForRig(charGetMotionRigType(entry->node), 0xe364);
                else
                    motion = RemapNpcMotionForRig(charGetMotionRigType(entry->node), 0xe353);
#else
                const std::uint32_t motion = RemapNpcMotionForRig(charGetMotionRigType(entry->node), 0xe353);
#endif
                if (animation == motion)
                    return true;
            }
        }
    }
    return false;
}

#else

// @verified - p
std::uint64_t IsNpcSceneMotionPlaying(shen_name character) {
    NpcRouteLiveEntry *const entry = FindActiveNpcEntry(character);
    if (!entry || !entry->node)
        return 0;
    for (std::uint32_t region = 1; region < 5; ++region) {
        if (mtwkSetRegionFlag(entry->motionWork, 72, 1, static_cast<MotionRegion>(region)) &&
            mtwkGetAnimationId(entry->motionWork, static_cast<MotionRegion>(region)) == RemapNpcMotionForRig(GetCharacterBoneId(entry->node), NPC_SCENE_MOTION))
            return 1;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void ClearNpcMotionAttachment(NpcRouteLiveEntry *entry, std::int32_t slot) {
    NpcMotionAttachment *attachment = &entry->motionAttachments[slot];
    if (slot < 3)
        attachment->flags = attachment->motion = 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::uint32_t SelectNpcRandomMotionAttachment(NpcRouteLiveEntry *) {
    if (dc::sdk::RandomFloat() * 3.0f > 1.0f)
        return 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    return 0x148075U;
#else
    return 0x14805dU;
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

void UpdateNpcMotionAttachments(NpcRouteLiveEntry *entry) {
    std::uint32_t motion;
    if (entry->controlFlags & 0x20U)
        return;
    if (!entry->node) {
        entry->attachmentFrameCounter = 0;
        return;
    }
    if (mtwkSetExtraFlag(entry->motionWork, 0x3c, 1))
        return;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (entry->controlFlags & 0x10U)
        entry->motionAttachments[0].flags |= 0x40U;
    if (npcCloudyState) {
        if (entry->flags & 0x10U)
            motion = RemapNpcMotionForRig(charGetMotionRigType(entry->node), 0xe364);
        else
            motion = RemapNpcMotionForRig(charGetMotionRigType(entry->node), 0xe353);
#else
    if ((entry->controlFlags & 0x10U) || (entry->flags & 0x100000U))
        entry->motionAttachments[0].flags |= 0x40U;
    if (npcCloudyState) {
        do {
            motion = RemapNpcMotionForRig(charGetMotionRigType(entry->node), 0xe353);
        } while (0);
#endif
        const std::uint32_t attachedMotion = entry->motionAttachments[0].motion;
        const std::uint32_t preserveMotion = 0x10U;
        if (attachedMotion != 0) {
            if (attachedMotion == motion)
                goto updateAttachmentRegions;
        } else if (entry->flags & preserveMotion) {
            goto updateAttachmentRegions;
        }
        QueueNpcMotionAttachment(entry, static_cast<std::uint16_t>(motion), 0x28, 0);
    } else if (entry->motionAttachments[0].motion && (entry->flags & 0x10U) == 0) {
        entry->motionAttachments[0].motion = 0;
        entry->motionAttachments[0].flags = 0;
    }
updateAttachmentRegions:
    if (entry->controlFlags & 3U) {
        mtwkRequestRegionDetach(entry->motionWork, LowerBody);
        if (entry->controlFlags & 1U) {
            for (std::uint32_t slot = 0; slot < 3; ++slot) {
                entry->motionAttachments[slot].motion = 0;
                entry->motionAttachments[slot].flags = 0;
            }
        }
    } else {
        EvaluateNpcMotionAttachments(entry);
        if ((entry->controlFlags & 4U) && !entry->motionAttachments[2].motion) {
            if (++entry->attachmentFrameCounter <= 90U)
                return;
            motion = SelectNpcRandomMotionAttachment(entry);
            if (motion && !QueueNpcMotionAttachment(entry, static_cast<std::uint16_t>(motion), motion >> 16U, 2)) {
                entry->motionAttachments[2].motion = 0;
                entry->motionAttachments[2].flags = 0;
            }
        }
    }
    entry->attachmentFrameCounter = 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
bool AdvanceNpcTimedCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime) {
    if (currentTime >= entry->nextTimedCommandTime) {
        entry->currentCommand = entry->nextTimedCommand + 8;
        entry->nextTimedCommand = FindNextNpcTimedCommand(entry->currentCommand);
        if (entry->nextTimedCommand)
            entry->nextTimedCommandTime = NpcTimedCommandTime(entry->nextTimedCommand);
        entry->loopCommand = 0;
        return true;
    }
    return false;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void BeginNpcScheduleWait(NpcRouteLiveEntry *entry, std::int32_t currentTime) {
    entry->waitStartTime = currentTime;
    const std::uint32_t *command = reinterpret_cast<const std::uint32_t *>(entry->currentCommand);
    entry->waitDuration = ((command[1] & 0xffU) * 60 + ((command[1] & 0xff00U) >> 8U)) * 120;
    if (npcScheduleSimulationActive == 1)
        entry->waitDuration = 0;
    else
        entry->scheduleProgress = 2;
    entry->currentCommand += 8;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t RegisterNpcLocalBranch(NpcRouteLiveEntry *entry) {
    NpcLocalBranchTrigger *trigger = entry->localBranches;
    NpcLocalBranchTrigger *free = 0;
    std::int32_t index;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (entry->localBranchCount == 4) {
        entry->currentCommand += 20;
        return 1;
    }
#endif
    for (index = 0; index < 4; ++index, ++trigger) {
        if (trigger->packedCondition ==
            ((reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[4] << 16U) | reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1]))
            break;
        if (trigger->packedCondition == 0xffffffffU && !free)
            free = trigger;
    }
    if (index == 4 && free) {
        index = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(entry->currentCommand - 0x38));
        index -= reinterpret_cast<std::uintptr_t>(entry->scriptRecord);
        free->commandOffset = static_cast<std::uint16_t>(index);
        free->packedCondition =
            (reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[4] << 16U) | reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1];
        free->parameter = reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2];
        free->target = *reinterpret_cast<const std::int8_t *>(entry->currentCommand + 12);
        ++entry->localBranchCount;
    }
    entry->currentCommand += 20;
    return 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t CancelNpcLocalBranch(NpcRouteLiveEntry *entry) {
    NpcLocalBranchTrigger *branch = entry->localBranches;
    for (std::int32_t index = 0; index < 4; ++index, ++branch) {
        const std::uint32_t *const command = reinterpret_cast<const std::uint32_t *>(entry->currentCommand);
        if (branch->packedCondition == ((command[2] << 16U) | command[1])) {
            branch->packedCondition = 0xffffffffU;
            --entry->localBranchCount;
            break;
        }
    }
    entry->currentCommand += 12;
    return 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t RegisterNpcGlobalBranch(NpcRouteLiveEntry *entry) {
    NpcGlobalBranchTrigger *trigger = npcGlobalBranchTriggers;
    NpcGlobalBranchTrigger *free = 0;
    std::int32_t index = 0;
    for (; index < 16; ++index, ++trigger) {
        if (trigger->owner == entry->name &&
            trigger->packedCondition ==
                ((reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[4] << 16U) |
                    reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1]))
            break;
        if (trigger->packedCondition == 0xffffffffU && !free)
            free = trigger;
    }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (index == 16 && !free) {
        entry->currentCommand += 20;
        return 1;
    }
#endif
    if (index == 16 && free) {
        index = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(entry->currentCommand - 0x38));
        index -= reinterpret_cast<std::uintptr_t>(entry->scriptRecord);
        *reinterpret_cast<std::uint16_t *>(reinterpret_cast<std::byte *>(&free->parameter) + 2) = static_cast<std::uint16_t>(index);
        free->owner = entry->name;
        free->packedCondition =
            (reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[4] << 16U) | reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1];
        free->target = reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2];
        *reinterpret_cast<std::uint8_t *>(&free->parameter) = static_cast<std::uint8_t>(reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[3]);
        ++entry->globalBranchCount;
        if (reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[4] == 2 && npcScheduleSeedNames[1] == entry->name && !(entry->flags & 0x10000000U)) {
            if (!GetScenarioByteStat(0x22)) {
                DateTime time = npcCurrentDateTime;
                time.second = 30;
                const std::int32_t seconds = ComputeSecondsSince1980(time);
                npcSpecialMotionEpoch = seconds;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                npcSpecialMotionFarCount = 0;
#endif
                SetScenarioByteStat(0x30, npcSpecialMotionEpoch >> 24U);
                SetScenarioByteStat(0x31, npcSpecialMotionEpoch >> 16U & 0xffU);
                SetScenarioByteStat(0x20, npcSpecialMotionEpoch >> 8U & 0xffU);
                SetScenarioByteStat(0x21, npcSpecialMotionEpoch & 0xffU);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                SetScenarioByteStat(0x22, 1);
#endif
            } else
                npcSpecialMotionEpoch =
                    (GetScenarioByteStat(0x30) << 24U) + (GetScenarioByteStat(0x31) << 16U) + (GetScenarioByteStat(0x20) << 8U) + GetScenarioByteStat(0x21);
        }
    }
    entry->currentCommand += 20;
    return 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t CancelNpcGlobalBranch(NpcRouteLiveEntry *entry) {
    NpcGlobalBranchTrigger *trigger = npcGlobalBranchTriggers;
    for (std::int32_t index = 0; index < 16; ++index, ++trigger) {
        if (trigger->owner == entry->name &&
            trigger->packedCondition ==
                ((reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2] << 16U) |
                    reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1])) {
            trigger->packedCondition = 0xffffffffU;
            --entry->globalBranchCount;
            break;
        }
    }
    entry->currentCommand += 12;
    return 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t BranchNpcArea(NpcRouteLiveEntry *entry, std::int32_t lowWord) {
    std::int32_t selected = 0;
    if (!lowWord) {
        if (reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1] == npcLoadedArea)
            selected = SelectNpcScheduleBranch(entry, reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2]);
    } else {
        if ((reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1] & 0xffffU) == (npcLoadedArea & 0xffffU))
            selected = SelectNpcScheduleBranch(entry, reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2]);
    }
    if (!selected)
        entry->currentCommand += 12;
    return 1;
}
#else
std::int32_t BranchNpcArea(NpcRouteLiveEntry *entry, std::int32_t opcode) {
    std::int32_t selected = 0;
    std::int32_t result = 1;
    if (opcode == 39) {
        if (reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1] == npcLoadedArea)
            selected = SelectNpcScheduleBranch(entry, reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2]);
    } else {
        if ((reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1] & 0xffffU) == (npcLoadedArea & 0xffffU))
            selected = SelectNpcScheduleBranch(entry, reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2]);
    }
    if (!selected)
        entry->currentCommand += npcOpcodeSizeDwords[opcode] << 2;
    return result;
}

std::int32_t BranchNpcCalendar(NpcRouteLiveEntry *entry, std::int32_t opcode) {
    std::int32_t selected = 0;
    switch (opcode) {
    case 13: {
        const std::int8_t week = static_cast<std::int8_t>(npcCurrentDateTime.week);
        if (week != 0 && week != 6)
            selected = SelectNpcScheduleBranch(entry, reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1]);
        break;
    }
    case 14: {
        const std::int8_t week = static_cast<std::int8_t>(npcCurrentDateTime.week);
        if (week == 0 || week == 6)
            selected = SelectNpcScheduleBranch(entry, reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1]);
        break;
    }
    case 15: {
        const NpcRouteLiveEntry *const other = FindNpcRouteEntry(shen_name(reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1]));
        if (other) {
            if (static_cast<std::int8_t>(other->scriptRecord[6]) == npcCurrentDateTime.month &&
                static_cast<std::int8_t>(other->scriptRecord[7]) == npcCurrentDateTime.day)
                selected = SelectNpcScheduleBranch(entry, reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2]);
        }
        break;
    }
    case 57:
        if ((reinterpret_cast<const std::int32_t *>(entry->currentCommand)[1] & 0xff) == npcCurrentDateTime.month &&
            ((reinterpret_cast<const std::int32_t *>(entry->currentCommand)[1] >> 8) & 0xff) == npcCurrentDateTime.day)
            selected = SelectNpcScheduleBranch(entry, reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2]);
        break;
    }
    if (!selected)
        entry->currentCommand += npcOpcodeSizeDwords[opcode] << 2;
    return 1;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM

// @verified - d
std::int32_t BranchNpcOtherAvailable(NpcRouteLiveEntry *entry) {
    std::int32_t selected = 0;
    const NpcRouteLiveEntry *const other = FindNpcRouteEntry(shen_name(reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1]));
    if (other) {
        if (static_cast<std::int8_t>(other->scriptRecord[6]) == npcCurrentDateTime.month &&
            static_cast<std::int8_t>(other->scriptRecord[7]) == npcCurrentDateTime.day)
            selected = SelectNpcScheduleBranch(entry, reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2]);
    }
    if (!selected)
        entry->currentCommand += 12;
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t BranchNpcWeather(NpcRouteLiveEntry *entry) {
    std::int32_t selected = 0;
    switch (reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1]) {
    case 0:
        if (npcEndOfDayWeatherForecast < 0.15f)
            selected = 1;
        break;
    case 1:
        if (!(npcEndOfDayWeatherForecast < 0.15f))
            selected = 1;
        break;
    }
    if (selected)
        selected = SelectNpcScheduleBranch(entry, reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2]);
    if (!selected)
        entry->currentCommand += 12;
    return 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t BeginNpcClipMotion(NpcRouteLiveEntry *entry) {
    if (!BindNpcStateCallback(entry, NpcClipCompletionCallback))
        return 0;
    entry->motionSpeed = 1.0f;
    entry->retained324 = entry->currentCommand[4];
    entry->currentCommand += 8;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (entry->flags & 7U) {
        if (entry->streamCost != 1)
            BeginNpcRouteStreamOut(entry, 2);
        npcActiveStreamCost += 1 - entry->streamCost;
        SetNpcHumanVisibilityChannels(entry, 0);
    }
#endif
    entry->streamCost = 1;
    entry->routeQueryState = 3;
    entry->flags |= 0x20000U;
    PlaceNpcOutsideDoor(entry);
    if (entry->branchCommandStart && *reinterpret_cast<const std::uint32_t *>(entry->branchCommandStart) == 9) {
        entry->flags |= 0x40000U;
        entry->animationFrame = static_cast<std::int16_t>(static_cast<std::int32_t>(entry->animationFrame + npcFrameCount) %
            static_cast<std::int32_t>(npcMotionClipFrameCounts[static_cast<std::int8_t>(entry->retained324)]));
    } else
        entry->animationFrame =
            static_cast<std::int16_t>(static_cast<std::int32_t>(dc::sdk::RandomFloat() * static_cast<float>(static_cast<std::int32_t>(npcFrameCount))) %
                static_cast<std::int32_t>(npcMotionClipFrameCounts[static_cast<std::int8_t>(entry->retained324)]));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (npcMotionClipFallbackAnimations[static_cast<std::int8_t>(entry->retained324)]) {
        entry->liveState = 11;
        if (entry->node) {
            mtwkRequestMotion(entry->motionWork, npcMotionClipFallbackAnimations[static_cast<std::int8_t>(entry->retained324)], LowerBody);
            mtwkSetExtraFlag(entry->motionWork, 14, 0);
            mtwkSetLayerFrameRange(entry->motionWork, 0.0f, entry->animationFrame,
                static_cast<float>(static_cast<std::int32_t>(npcMotionClipFrameCounts[static_cast<std::int8_t>(entry->retained324)])), LowerBody);
            mtwkSetSpeed(entry->motionWork, entry->motionSpeed, LowerBody);
        }
    } else
        entry->liveState = 8;
#else
    entry->liveState = NpcLiveMotionClip;
#endif
    return 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t SetNpcAttachedCharacter(NpcRouteLiveEntry *entry) {
    entry->attachedCharacter = reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1];
    entry->attachmentOffset.x = reinterpret_cast<const float *>(entry->currentCommand)[2];
    entry->attachmentOffset.y = reinterpret_cast<const float *>(entry->currentCommand)[3];
    entry->attachmentOffset.z = reinterpret_cast<const float *>(entry->currentCommand)[4];
    entry->attachmentYaw = reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[5];
    entry->currentCommand += 24;
    entry->flags |= 0x20000U;
    PlaceNpcOutsideDoor(entry);
    return 1;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t SetNpcForcedHeight(NpcRouteLiveEntry *entry) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (!BindNpcStateCallback(entry, NpcForcedHeightNullsub))
        return 0;
#endif
    if (reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1]) {
        entry->flags |= 0x2000U;
        entry->forcedY = reinterpret_cast<const float *>(entry->currentCommand)[2];
    } else {
        entry->flags &= ~0x2000U;
        entry->forcedY = 0.0f;
    }
    entry->currentCommand += 12;
    return 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t BranchNpcDistance(NpcRouteLiveEntry *entry) {
    std::uint32_t selected = 0;
    std::int32_t result = 1;
    const std::uint32_t *const command = reinterpret_cast<const std::uint32_t *>(entry->currentCommand);
    const float *const range = reinterpret_cast<const float *>(command + 1);
    const float x = npcPlayerPosition.x - entry->localPosition.x, z = npcPlayerPosition.z - entry->localPosition.z;
    if (x * x + z * z > *range)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        selected = SelectNpcScheduleBranch(entry, command[2]);
#else
        selected = SelectNpcScheduleBranch(entry, command[2], result);
#endif
    if (!selected)
        entry->currentCommand += 12;
    return result;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void SimulateNpcMoveCommand(NpcRouteLiveEntry *entry, std::int32_t words) {
    entry->currentAreaPoint = entry->pendingAreaPoint = reinterpret_cast<const std::int16_t *>(entry->currentCommand)[2];
    entry->currentCommand += words * 4;
    if (*reinterpret_cast<const std::uint32_t *>(entry->currentCommand) == 0x2aU) {
        const std::uint32_t *command = reinterpret_cast<const std::uint32_t *>(entry->currentCommand);
        if (command[3])
            EV_SetPlayerFlag(PlayerFlagWriteMode_Internal, command[1], command[2]);
        else
            stepUpdateFlagUtil(
                reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1], reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2]);
        entry->currentCommand += 16;
    }
    ResetNpcEntryToAreaPoint(entry);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (GetNpcAreaPointRouteState(entry->currentAreaPoint))
        BeginNpcAreaRoute(entry, npcSimulationTime);
    else
        PlaceNpcOutsideDoor(entry);
#else
    const std::uint32_t command = *reinterpret_cast<const std::uint32_t *>(entry->currentCommand);
    if ((command != 4 && command != 18) || static_cast<std::int32_t>(dc::sdk::RandomFloat() * 5.0f) <= 1) {
        if (!BeginNpcAreaRoute(entry, npcSimulationTime))
            PlaceNpcOutsideDoor(entry);
    } else
        PlaceNpcOutsideDoor(entry);
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t WaitNpcMotionFinished(NpcRouteLiveEntry *entry) {
    std::int32_t result = 0;
    if ((entry->node && mtwkSetRegionFlag(entry->motionWork, 0x41, 1, LowerBody)) || npcScheduleSimulationActive == 1) {
#else
std::int32_t WaitNpcMotionFinished(NpcRouteLiveEntry *entry, std::int32_t opcode) {
    std::int32_t result = 0;
    if ((entry->node && mtwkSetRegionFlag(entry->motionWork, 0x41, 1, LowerBody)) || (!entry->node && opcode == 58) || npcScheduleSimulationActive == 1) {
#endif
        entry->scheduleProgress = 1;
        entry->liveState = 0;
        entry->currentCommand += 8;
        result = 1;
    }
    return result;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
extern std::uint32_t npcColdResetMode;

void HandleNpcEyeControl(NpcRouteLiveEntry &entry);

std::int32_t IsNpcGloballyBlocked(const NpcRouteLiveEntry *entry);

std::int32_t SetNpcStreamLifecycleState(NpcRouteLiveEntry *entry, std::int32_t mode);

void SetNpcRouteScenePosition(NpcRouteStateContextPrefix *context, shen_name name, const Vector3 *position, const Vector3i *rotation);

std::int32_t ApplyNpcDueTimedCommand(NpcRouteLiveEntry *entry, std::int32_t apply) {
    if (npcScheduleSimulationActive) {
        if (entry->nextTimedCommand && npcSimulationTime >= entry->nextTimedCommandTime && (entry->flags & 0x20000U)) {
            if (apply == 1) {
                entry->currentCommand = entry->nextTimedCommand;
                entry->scheduleProgress = apply;
                entry->waitDuration = 0;
            }
            return 1;
        }
    }
    return 0;
}
#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t ExecuteNpcScheduleOpcode(NpcRouteLiveEntry *entry, std::int32_t currentTime) {
    typedef const std::int32_t *Words;
    typedef const float *Reals;
    std::int32_t result = 0;
    std::int32_t branched = 0;
    if (npcScheduleSimulationActive == 1) {
        if (entry->nextTimedCommand && npcSimulationTime >= entry->nextTimedCommandTime && (entry->flags & 0x20000U)) {
            entry->currentCommand = entry->nextTimedCommand;
            entry->scheduleProgress = 1;
            entry->waitDuration = 0;
        }
        if (entry->branchCommandStart && *reinterpret_cast<Words>(entry->branchCommandStart) == 6)
            return 2;
        switch (*reinterpret_cast<Words>(entry->currentCommand)) {
        case 47:
            if (NpcTimedCommandTime(entry->currentCommand) > npcSimulationTime)
                return 2;
            break;
        case 6:
            return 2;
        case 1:
            if (!AdvanceNpcTimedCommand(entry, npcSimulationTime))
                return 2;
            npcSimulationSinglePass = 1;
            break;
        }
    }
    const std::int32_t *const original = reinterpret_cast<Words>(entry->currentCommand);
    switch (*original) {
    case 0:
        break;
    case 1:
        if (!AdvanceNpcTimedCommand(entry, currentTime) && entry->loopCommand)
            entry->currentCommand = entry->loopCommand;
        break;
    case 2:
        BeginNpcScheduleWait(entry, currentTime);
        break;
    case 3:
    case 32:
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->flags &= ~0xa000U;
        ResetNpcEntryToAreaPoint(entry);
        entry->rotation.y = ComputeNpcAreaPointYaw(GetNpcScriptRouteTable(), entry->currentAreaPoint);
        entry->liveState = 0;
        if (*reinterpret_cast<Words>(entry->currentCommand) == 3 && GetNpcAreaPointRouteState(entry->currentAreaPoint)) {
            BeginNpcAreaRoute(entry, currentTime);
            entry->commandFlags |= 0x100U;
        } else
            PlaceNpcOutsideDoor(entry);
        if (entry->node)
            SetCharacterWorldPosition(entry->node, &entry->localPosition);
        entry->flags |= 0x20000U;
        UpdateNpcRouteQueryState(entry, 0);
        entry->currentCommand += 8;
        break;
    case 41:
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->currentCommand += 8;
        result = 1;
        break;
    case 4:
    case 18:
        if (!BindNpcStateCallback(entry, NpcRouteCompletionCallback))
            break;
        entry->flags &= ~0x8000U;
        if (npcScheduleSimulationActive == 1 && npcSimulationSinglePass == 1) {
            SimulateNpcMoveCommand(entry, 3);
            break;
        }
        entry->pendingAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        InitializeNpcAreaMovement(entry->name, &entry->stateContext, entry->currentAreaPoint, entry->pendingAreaPoint);
        if (entry->flags & 0x40U) {
            NpcRouteStateContextPrefix *context = &entry->stateContext;
            context->routeFlags &= ~6U;
        }
        SetNpcRouteScenePosition(&entry->stateContext, 0, &entry->localPosition);
        SetNpcRouteSceneRotation(&entry->stateContext, 0, &entry->rotation);
        SetNpcRouteMoveFlags(&entry->stateContext, 0, entry->packedMoveFlags);
        entry->motionSpeed = reinterpret_cast<Reals>(entry->currentCommand)[2];
        SetNpcLocomotionScale(&entry->stateContext, 0, entry->motionSpeed);
        if (*reinterpret_cast<Words>(entry->currentCommand) == 4)
            entry->currentCommand += 12;
        else {
            SetNpcRouteMotionState(&entry->stateContext, entry->name, 1);
            entry->currentCommand += 12;
        }
        if (*reinterpret_cast<Words>(entry->currentCommand) == 55) {
            SetNpcRouteFollowing(&entry->stateContext, 0, reinterpret_cast<Words>(entry->currentCommand)[1], reinterpret_cast<Reals>(entry->currentCommand)[2]);
            entry->currentCommand += 12;
        }
        entry->liveState = 1;
        entry->scheduleProgress = 3;
        UpdateNpcRouteQueryState(entry, 1);
        break;
    case 5:
        entry->currentCommand = entry->loopCommand = entry->currentCommand + 8;
        entry->flags |= 0x20000U;
        result = 1;
        break;
    case 6:
        if (entry->loopCommand)
            entry->currentCommand = entry->loopCommand;
        else
            entry->currentCommand += 8;
        break;
    case 7:
        entry->currentMotionId = static_cast<std::uint16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[2]);
        ResetNpcEntryToAreaPoint(entry);
        entry->rotation.y = reinterpret_cast<Words>(entry->currentCommand)[3];
        entry->motionSpeed = reinterpret_cast<Reals>(entry->currentCommand)[4];
        entry->currentCommand += 20;
        ApplyNpcCommandMotion(entry, 7);
        entry->liveState = 3;
        entry->flags |= 0x20000U;
        PlaceNpcOutsideDoor(entry);
        UpdateNpcRouteQueryState(entry, 0);
        break;
    case 16:
        entry->currentMotionId = static_cast<std::uint16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[2]);
        ResetNpcEntryToAreaPoint(entry);
        entry->rotation.y = reinterpret_cast<Words>(entry->currentCommand)[3];
        entry->alternatePosition = *GetNpcAreaPointPosition(reinterpret_cast<Words>(entry->currentCommand)[4]);
        entry->alternatePosition.x -= npcRouteOrigin.x;
        entry->alternatePosition.z -= npcRouteOrigin.z;
        if (entry->flags & 0xa000U)
            entry->alternatePosition.y = entry->forcedY;
        entry->alternateWorldPosition = entry->alternatePosition;
        entry->alternatePosition.x += npcRouteOrigin.x;
        entry->alternatePosition.z += npcRouteOrigin.z;
        entry->alternateRotation.x = entry->alternateRotation.z = 0;
        entry->alternateRotation.y = reinterpret_cast<Words>(entry->currentCommand)[5];
        entry->motionSpeed = reinterpret_cast<Reals>(entry->currentCommand)[6];
        entry->currentCommand += 28;
        ApplyNpcCommandMotion(entry, 16);
        entry->liveState = 7;
        entry->flags |= 0x20000U;
        PlaceNpcOutsideDoor(entry);
        UpdateNpcRouteQueryState(entry, 0);
        break;
    case 40:
        if (!BindNpcStateCallback(entry, NpcTimedCompletionCallback))
            break;
        if (!AcquireNpcTimedMotionSlot(entry)) {
            entry->currentCommand += 36;
            break;
        }
        entry->currentMotionId = static_cast<std::uint16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[2]);
        ResetNpcEntryToAreaPoint(entry);
        entry->rotation.y = reinterpret_cast<Words>(entry->currentCommand)[3];
        entry->timedMotionHandle->name = reinterpret_cast<Words>(entry->currentCommand)[4];
        entry->timedMotionHandle->motion = static_cast<std::uint16_t>(reinterpret_cast<Words>(entry->currentCommand)[5]);
        entry->timedMotionHandle->offset.x = reinterpret_cast<Reals>(entry->currentCommand)[6];
        entry->timedMotionHandle->offset.y = reinterpret_cast<Reals>(entry->currentCommand)[7];
        entry->timedMotionHandle->offset.z = reinterpret_cast<Reals>(entry->currentCommand)[8];
        entry->motionSpeed = 1.0f;
        entry->flags |= 0x400U;
        entry->currentCommand += 36;
        ApplyNpcCommandMotion(entry, 40);
        entry->liveState = 3;
        entry->flags |= 0x20000U;
        PlaceNpcOutsideDoor(entry);
        UpdateNpcRouteQueryState(entry, 0);
        break;
    case 8:
        if (!BindNpcStateCallback(entry, NpcFixedHeightNullsub))
            break;
        entry->currentMotionId = static_cast<std::uint16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[2]);
        entry->flags |= 0x8000U;
        entry->forcedY = reinterpret_cast<Reals>(entry->currentCommand)[3];
        ResetNpcEntryToAreaPoint(entry);
        entry->rotation.y = reinterpret_cast<Words>(entry->currentCommand)[4];
        entry->motionSpeed = reinterpret_cast<Reals>(entry->currentCommand)[5];
        entry->currentCommand += 24;
        ApplyNpcCommandMotion(entry, 8);
        entry->liveState = 4;
        entry->flags |= 0x20000U;
        PlaceNpcOutsideDoor(entry);
        UpdateNpcRouteQueryState(entry, 0);
        break;
    case 9:
        entry->currentMotionId = static_cast<std::uint16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[2]);
        ResetNpcEntryToAreaPoint(entry);
        entry->rotation.y = reinterpret_cast<Words>(entry->currentCommand)[3];
        entry->currentCommand += 16;
        entry->motionSpeed = 1.0f;
        if (entry->node) {
            ResumeNpcScheduleMotion(entry);
            Character *node = entry->node;
            AssignCharacterControlFlags(node, ccmGetFlags(node) & ~6U);
        }
        entry->liveState = 5;
        entry->flags |= 0x20000U;
        PlaceNpcOutsideDoor(entry);
        UpdateNpcRouteQueryState(entry, 0);
        break;
    case 10:
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        ResetNpcEntryToAreaPoint(entry);
        entry->rotation.y = reinterpret_cast<Words>(entry->currentCommand)[2];
        entry->currentCommand += 12;
        entry->motionSpeed = 1.0f;
        ApplyNpcCommandMotion(entry, 10);
        entry->liveState = 6;
        entry->routeQueryState = 1;
        entry->flags |= 0x20000U;
        PlaceNpcOutsideDoor(entry);
        break;
    case 11:
        if (EvaluateNpcBranchCondition(entry, (reinterpret_cast<Words>(entry->currentCommand)[4] << 16) | reinterpret_cast<Words>(entry->currentCommand)[1],
                reinterpret_cast<Words>(entry->currentCommand)[2], currentTime)) {
            branched = SelectNpcScheduleBranch(entry, reinterpret_cast<Words>(entry->currentCommand)[3]);
            if (static_cast<std::uint32_t>(reinterpret_cast<Words>(entry->currentCommand)[4]) < 2)
                ClearNpcAreaRouteForEntry(entry);
        }
        if (!branched)
            entry->currentCommand += 20;
        result = 1;
        break;
    case 30:
        result = RegisterNpcGlobalBranch(entry);
        break;
    case 31:
        result = CancelNpcGlobalBranch(entry);
        break;
    case 43:
        result = RegisterNpcLocalBranch(entry);
        break;
    case 44:
        result = CancelNpcLocalBranch(entry);
        break;
    case 39:
        result = BranchNpcArea(entry, 0);
        break;
    case 12:
        result = BranchNpcArea(entry, 1);
        break;
    case 13:
        result = BranchNpcIfWeekday(entry);
        break;
    case 14:
        result = BranchNpcIfWeekend(entry);
        break;
    case 15:
        result = BranchNpcOtherAvailable(entry);
        break;
    case 48:
        result = BranchNpcWeather(entry);
        break;
    case 17:
        if (!entry->node || npcScheduleSimulationActive == 1) {
            entry->loadHumanName = reinterpret_cast<Words>(entry->currentCommand)[1];
            entry->currentCommand += 8;
            result = 1;
        }
        break;
    case 19:
        result = BeginNpcClipMotion(entry);
        break;
    case 20:
        entry->currentCommand += 8;
        entry->flags |= 0x20U;
        BeginNpcRouteStreamOut(entry, 0);
        result = 1;
        break;
    case 21:
        entry->currentCommand += 8;
        entry->flags &= ~0x20U;
        result = 1;
        break;
    case 22:
        entry->currentCommand += 8;
        entry->flags |= 0x40U;
        if (entry->node) {
            cpamSetFlag(entry->node, 0);
            SetCharacterAlpha(entry->node, 0.0f);
            Character *node = entry->node;
            AssignCharacterControlFlags(node, ccmGetFlags(node) & ~8U);
        }
        result = 1;
        break;
    case 23:
        if (entry->node || npcScheduleSimulationActive == 1)
            entry->currentCommand += 8;
        break;
    case 36:
        entry->currentCommand += 8;
        result = 1;
        break;
    case 24:
        entry->pendingRouteQueryState = static_cast<std::int8_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->currentCommand += 8;
        result = 1;
        break;
    case 25:
        result = SetNpcAttachedCharacter(entry);
        break;
    case 26:
        result = WaitNpcMotionFinished(entry);
        break;
    case 27:
        result = SetNpcForcedHeight(entry);
        break;
    case 28:
        *reinterpret_cast<float *>(entry->retained36c) = reinterpret_cast<Reals>(entry->currentCommand)[1];
        entry->currentCommand += 8;
        result = 1;
        break;
    case 29:
        entry->currentCommand += 16;
        break;
    case 37:
        result = BranchNpcDistance(entry);
        break;
    case 33:
        entry->packedMoveFlags = (reinterpret_cast<Words>(entry->currentCommand)[1] << 8) | (entry->packedMoveFlags & 0xffU);
        entry->currentCommand += 8;
        result = 1;
        break;
    case 34:
    case 35:
        if (!BindNpcStateCallback(entry, NpcRouteCompletionCallback))
            break;
        entry->flags &= ~0x8000U;
        if (npcScheduleSimulationActive == 1 && npcSimulationSinglePass == 1) {
            SimulateNpcMoveCommand(entry, 5);
            break;
        }
        entry->pendingAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        InitializeNpcAreaMovement(entry->name, &entry->stateContext, entry->currentAreaPoint, entry->pendingAreaPoint);
        if (entry->flags & 0x40U) {
            NpcRouteStateContextPrefix *context = &entry->stateContext;
            context->routeFlags &= ~6U;
        }
        SetNpcRouteScenePosition(&entry->stateContext, 0, &entry->localPosition);
        SetNpcRouteSceneRotation(&entry->stateContext, 0, &entry->rotation);
        SetNpcRouteMoveFlags(&entry->stateContext, 0, entry->packedMoveFlags);
        entry->motionSpeed = reinterpret_cast<Reals>(entry->currentCommand)[4];
        SetNpcLocomotionScale(&entry->stateContext, entry->name, entry->motionSpeed);
        entry->liveState = 1;
        if (*reinterpret_cast<Words>(entry->currentCommand) == 34)
            entry->currentCommand += 20;
        else {
            SetNpcRouteMotionState(&entry->stateContext, entry->name, 1);
            entry->currentCommand += 20;
        }
        entry->scheduleProgress = 3;
        UpdateNpcRouteQueryState(entry, 1);
        break;
    case 38:
        if (reinterpret_cast<Words>(entry->currentCommand)[3])
            EV_SetPlayerFlag(
                PlayerFlagWriteMode_Internal, reinterpret_cast<Words>(entry->currentCommand)[1], reinterpret_cast<Words>(entry->currentCommand)[2]);
        else
            stepUpdateFlagUtil(reinterpret_cast<Words>(entry->currentCommand)[1], reinterpret_cast<Words>(entry->currentCommand)[2]);
        entry->currentCommand += 16;
        result = 1;
        break;
    case 42:
        entry->currentCommand += 16;
        result = 1;
        break;
    case 47:
        entry->currentCommand += 8;
        if (npcScheduleSimulationActive == 1)
            npcSimulationSinglePass = 1;
        result = 1;
        break;
    case 49:
        if (!reinterpret_cast<Words>(entry->currentCommand)[1])
            entry->flags |= 0x80000U;
        else
            entry->flags &= ~0x80000U;
        entry->currentCommand += 8;
        result = 1;
        break;
    case 50:
        if (reinterpret_cast<Words>(entry->currentCommand)[1])
            entry->flags |= 0x400000U;
        else
            entry->flags &= ~0x400000U;
        entry->currentCommand += 8;
        result = 1;
        break;
    case 51:
        if (reinterpret_cast<Words>(entry->currentCommand)[1]) {
            entry->motionAttachments[0].flags &= ~0x40U;
            entry->controlFlags &= ~0x10U;
        } else
            entry->controlFlags |= 0x10U;
        entry->currentCommand += 8;
        result = 1;
        break;
    case 52:
        if (!reinterpret_cast<Words>(entry->currentCommand)[1]) {
            entry->flags |= 0x8000000U;
            Character *node = entry->node;
            if (node)
                AssignCharacterControlFlags(node, ccmGetFlags(node) & ~12U);
        } else {
            entry->flags &= ~0x8000000U;
            Character *node = entry->node;
            if (node)
                AssignCharacterControlFlags(node, ccmGetFlags(node) | 12U);
        }
        entry->currentCommand += 8;
        result = 1;
        break;
    case 53:
        if (reinterpret_cast<Words>(entry->currentCommand)[1])
            entry->packedMoveFlags |= 0x80000U;
        else
            entry->packedMoveFlags &= ~0x80000U;
        entry->currentCommand += 8;
        result = 1;
        break;
    case 54:
        if (reinterpret_cast<Words>(entry->currentCommand)[1])
            SetNpcScheduleSeedName(entry->name, 0, 1);
        else
            SetNpcScheduleSeedName(0, entry->name, 1);
        entry->currentCommand += 8;
        result = 1;
        break;
    case 45:
        QueueNpcMotionAttachment(
            entry, static_cast<std::uint16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]), reinterpret_cast<Words>(entry->currentCommand)[2] | 0x20, 1);
        entry->currentCommand += 12;
        result = 1;
        break;
    case 46:
        ClearNpcMotionAttachment(entry, 1);
        entry->currentCommand += 8;
        result = 1;
        break;
    case 55:
        entry->currentCommand += 12;
        result = 1;
        break;
    case -1:
        entry->scheduleProgress = 4;
        result = 2;
        break;
    default:
        entry->scheduleProgress = 4;
        entry->liveState = NpcLiveClockMotion;
        entry->routeQueryState = -1;
    }
    if (*original != -1)
        entry->branchCommandStart = reinterpret_cast<const std::byte *>(original);
    return result;
}
#else
std::int32_t ExecuteNpcScheduleOpcode(NpcRouteLiveEntry *entry, std::int32_t currentTime) {
    typedef const std::int32_t *Words;
    typedef const float *Reals;
    std::int32_t result = 0;
    std::int32_t branched = 0;
    if (npcScheduleSimulationActive == 1) {
        ApplyNpcDueTimedCommand(entry, 1);
        if (entry->branchCommandStart && *reinterpret_cast<Words>(entry->branchCommandStart) == 6)
            return 2;
        switch (*reinterpret_cast<Words>(entry->currentCommand)) {
        case 47:
            if (NpcTimedCommandTime(entry->currentCommand) > npcSimulationTime)
                return 2;
            break;
        case 6:
            return 2;
        case 1:
            if (!AdvanceNpcTimedCommand(entry, npcSimulationTime))
                return 2;
            break;
        }
    }
    const std::int32_t *const original = reinterpret_cast<Words>(entry->currentCommand);
    switch (*original) {
    case 0:
    case 34:
    case 35:
        break;
    case 1:
        if (!AdvanceNpcTimedCommand(entry, currentTime) && entry->loopCommand)
            entry->currentCommand = entry->loopCommand;
        break;
    case 2:
        BeginNpcScheduleWait(entry, currentTime);
        break;
    case 3:
    case 32:
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->flags &= ~0xa000U;
        ResetNpcEntryToAreaPoint(entry);
        entry->rotation.y = ComputeNpcAreaPointYaw(GetNpcScriptRouteTable(), entry->currentAreaPoint);
        entry->liveState = 0;
        entry->flags |= 0x20000U;
        if (*reinterpret_cast<Words>(entry->currentCommand) == 3 && !ApplyNpcDueTimedCommand(entry, 0) && BeginNpcAreaRoute(entry, currentTime) == 1)
            entry->commandFlags |= 0x100U;
        else
            PlaceNpcOutsideDoor(entry);
        if (entry->node) {
            mtwkCopyTransition(entry->motionWork, 0, 0, 1, 0);
            SetCharacterWorldPosition(entry->node, &entry->localPosition);
            charaSetWorldRot(entry->node, entry->rotation);
            mtwkSetRegionFlag(entry->motionWork, 71, 0, LowerBody);
            mtwkSetExtraFlag(entry->motionWork, 14, 0);
            mtwkRequestMotion(entry->motionWork, entry->currentMotionId, LowerBody);
        }
        UpdateNpcRouteQueryState(entry, 0);
        entry->currentCommand += 8;
        break;
    case 41:
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->currentCommand += 8;
        result = 1;
        break;
    case 4:
    case 18:
        if (!BindNpcStateCallback(entry, NpcRouteCompletionCallback))
            break;
        entry->flags &= ~0x8000U;
        if (npcScheduleSimulationActive == 1) {
            SimulateNpcMoveCommand(entry, 3);
            break;
        }
        entry->pendingAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        InitializeNpcAreaMovement(entry->name, &entry->stateContext, entry->currentAreaPoint, entry->pendingAreaPoint);
        if (entry->flags & 0x40U) {
            NpcRouteStateContextPrefix *context = &entry->stateContext;
            context->routeFlags &= ~6U;
        }
        SetNpcRouteScenePosition(&entry->stateContext, 0, &entry->localPosition, &entry->rotation);
        SetNpcRouteMoveFlags(&entry->stateContext, 0, entry->packedMoveFlags);
        entry->motionSpeed = reinterpret_cast<Reals>(entry->currentCommand)[2];
        SetNpcLocomotionScale(&entry->stateContext, 0, entry->motionSpeed);
        if (*reinterpret_cast<Words>(entry->currentCommand) == 4)
            entry->currentCommand += 12;
        else {
            SetNpcRouteMotionState(&entry->stateContext, 1, 1);
            entry->currentCommand += 12;
        }
        if (*reinterpret_cast<Words>(entry->currentCommand) == 55) {
            SetNpcRouteFollowing(&entry->stateContext, 0, reinterpret_cast<Words>(entry->currentCommand)[1], reinterpret_cast<Reals>(entry->currentCommand)[2]);
            entry->currentCommand += 12;
        }
        entry->liveState = 1;
        entry->scheduleProgress = 3;
        UpdateNpcRouteQueryState(entry, 1);
        if (!npcColdResetMode && IsNpcGloballyBlocked(entry))
            SetNpcStreamLifecycleState(entry, 1);
        break;
    case 5:
        entry->currentCommand = entry->loopCommand = entry->currentCommand + 8;
        entry->flags |= 0x20000U;
        result = 1;
        break;
    case 6:
        if (entry->loopCommand)
            entry->currentCommand = entry->loopCommand;
        else
            entry->currentCommand += 8;
        break;
    case 7:
        entry->currentMotionId = static_cast<std::uint16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[2]);
        ResetNpcEntryToAreaPoint(entry);
        entry->rotation.y = reinterpret_cast<Words>(entry->currentCommand)[3];
        entry->motionSpeed = reinterpret_cast<Reals>(entry->currentCommand)[4];
        entry->currentCommand += 20;
        ApplyNpcCommandMotion(entry, 7);
        entry->liveState = 3;
        entry->flags |= 0x20000U;
        PlaceNpcOutsideDoor(entry);
        UpdateNpcRouteQueryState(entry, 0);
        break;
    case 16:
        entry->currentCommand += 28;
        break;
    case 40:
        if (!BindNpcStateCallback(entry, NpcTimedCompletionCallback))
            break;
        if (!AcquireNpcTimedMotionSlot(entry)) {
            entry->currentCommand += 36;
            break;
        }
        entry->currentMotionId = static_cast<std::uint16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[2]);
        ResetNpcEntryToAreaPoint(entry);
        entry->rotation.y = reinterpret_cast<Words>(entry->currentCommand)[3];
        entry->timedMotionHandle->name = reinterpret_cast<Words>(entry->currentCommand)[4];
        entry->timedMotionHandle->motion = static_cast<std::uint16_t>(reinterpret_cast<Words>(entry->currentCommand)[5]);
        entry->timedMotionHandle->offset.x = reinterpret_cast<Reals>(entry->currentCommand)[6];
        entry->timedMotionHandle->offset.y = reinterpret_cast<Reals>(entry->currentCommand)[7];
        entry->timedMotionHandle->offset.z = reinterpret_cast<Reals>(entry->currentCommand)[8];
        entry->motionSpeed = 1.0f;
        entry->flags |= 0x400U;
        entry->currentCommand += 36;
        ApplyNpcCommandMotion(entry, 40);
        entry->liveState = 3;
        entry->flags |= 0x20000U;
        PlaceNpcOutsideDoor(entry);
        UpdateNpcRouteQueryState(entry, 0);
        break;
    case 8:
        if (!BindNpcStateCallback(entry, NpcFixedHeightCompletionCallback))
            break;
        entry->currentMotionId = static_cast<std::uint16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[2]);
        entry->flags |= 0x8000U;
        entry->forcedY = reinterpret_cast<Reals>(entry->currentCommand)[3];
        ResetNpcEntryToAreaPoint(entry);
        entry->rotation.y = reinterpret_cast<Words>(entry->currentCommand)[4];
        entry->motionSpeed = reinterpret_cast<Reals>(entry->currentCommand)[5];
        entry->currentCommand += 24;
        ApplyNpcCommandMotion(entry, 8);
        entry->liveState = 4;
        entry->flags |= 0x20000U;
        PlaceNpcOutsideDoor(entry);
        UpdateNpcRouteQueryState(entry, 0);
        break;
    case 9:
        entry->currentMotionId = static_cast<std::uint16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[2]);
        ResetNpcEntryToAreaPoint(entry);
        entry->rotation.y = reinterpret_cast<Words>(entry->currentCommand)[3];
        entry->currentCommand += 16;
        entry->motionSpeed = 1.0f;
        if (entry->node) {
            ResumeNpcScheduleMotion(entry);
            ccmClearFlags(entry->node, 6);
        }
        entry->liveState = 5;
        entry->flags |= 0x20000U;
        PlaceNpcOutsideDoor(entry);
        UpdateNpcRouteQueryState(entry, 0);
        break;
    case 10:
        entry->currentAreaPoint = static_cast<std::int16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        ResetNpcEntryToAreaPoint(entry);
        entry->rotation.y = reinterpret_cast<Words>(entry->currentCommand)[2];
        entry->currentCommand += 12;
        entry->motionSpeed = 1.0f;
        ApplyNpcCommandMotion(entry, 10);
        entry->liveState = 6;
        entry->routeQueryState = 1;
        entry->flags |= 0x20000U;
        PlaceNpcOutsideDoor(entry);
        break;
    case 11:
        if (EvaluateNpcBranchCondition(entry, (reinterpret_cast<Words>(entry->currentCommand)[4] << 16) | reinterpret_cast<Words>(entry->currentCommand)[1],
                reinterpret_cast<Words>(entry->currentCommand)[2], currentTime)) {
            if (static_cast<std::uint32_t>(reinterpret_cast<Words>(entry->currentCommand)[4]) < 2)
                ClearNpcAreaRouteForEntry(entry);
            branched = SelectNpcScheduleBranch(entry, reinterpret_cast<Words>(entry->currentCommand)[3], 1);
        }
        if (!branched)
            entry->currentCommand += 20;
        result = 1;
        break;
    case 30:
        result = RegisterNpcGlobalBranch(entry);
        break;
    case 31:
        result = CancelNpcGlobalBranch(entry);
        break;
    case 43:
        result = RegisterNpcLocalBranch(entry);
        break;
    case 44:
        result = CancelNpcLocalBranch(entry);
        break;
    case 39:
    case 12:
        result = BranchNpcArea(entry, *reinterpret_cast<Words>(entry->currentCommand));
        break;
    case 13:
    case 14:
    case 15:
    case 57:
        result = BranchNpcCalendar(entry, *reinterpret_cast<Words>(entry->currentCommand));
        break;
    case 48:
        result = BranchNpcWeather(entry);
        break;
    case 17:
        if (!entry->node || npcScheduleSimulationActive == 1) {
            entry->loadHumanName = reinterpret_cast<Words>(entry->currentCommand)[1];
            entry->currentCommand += 8;
            result = 1;
        }
        break;
    case 19:
        BeginNpcClipMotion(entry);
        break;
    case 20:
        entry->currentCommand += 8;
        entry->flags |= 0x20U;
        SetNpcStreamLifecycleState(entry, 0);
        result = 1;
        break;
    case 21:
        entry->currentCommand += 8;
        entry->flags &= ~0x20U;
        result = 1;
        break;
    case 22:
        entry->currentCommand += 8;
        entry->flags |= 0x40U;
        if (entry->node) {
            EV_SetCharDisplay(entry->node, CVM_All, 0);
            ccmClearFlags(entry->node, 8);
        }
        result = 1;
        break;
    case 23:
        if (entry->node || npcScheduleSimulationActive == 1)
            entry->currentCommand += 8;
        break;
    case 36:
        entry->currentCommand += 8;
        result = 1;
        break;
    case 24:
        entry->pendingRouteQueryState = static_cast<std::int8_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->currentCommand += 8;
        result = 1;
        break;
    case 25:
        entry->currentCommand += 24;
        break;
    case 26:
    case 58:
        result = WaitNpcMotionFinished(entry, *reinterpret_cast<Words>(entry->currentCommand));
        break;
    case 27:
        result = SetNpcForcedHeight(entry);
        break;
    case 28:
        entry->streamDistanceBias = reinterpret_cast<Reals>(entry->currentCommand)[1];
        entry->currentCommand += 8;
        result = 1;
        break;
    case 29:
        entry->currentCommand += 16;
        break;
    case 37:
        result = BranchNpcDistance(entry);
        break;
    case 33:
        entry->packedMoveFlags = (reinterpret_cast<Words>(entry->currentCommand)[1] << 8) | (entry->packedMoveFlags & 0x100ffU);
        SetNpcRouteMoveFlags(&entry->stateContext, 0, entry->packedMoveFlags);
        entry->currentCommand += 8;
        result = 1;
        break;
    case 38:
        if (reinterpret_cast<Words>(entry->currentCommand)[3])
            EV_SetPlayerFlag(
                PlayerFlagWriteMode_Internal, reinterpret_cast<Words>(entry->currentCommand)[1], reinterpret_cast<Words>(entry->currentCommand)[2]);
        else
            stepUpdateFlagUtil(reinterpret_cast<Words>(entry->currentCommand)[1], reinterpret_cast<Words>(entry->currentCommand)[2]);
        entry->currentCommand += 16;
        result = 1;
        break;
    case 42:
        entry->currentCommand += 16;
        result = 1;
        break;
    case 47:
        entry->currentCommand += 8;
        result = 1;
        break;
    case 49:
        if (!reinterpret_cast<Words>(entry->currentCommand)[1])
            entry->flags |= 0x80000U;
        else
            entry->flags &= ~0x80000U;
        entry->currentCommand += 8;
        result = 1;
        break;
    case 50:
        if (reinterpret_cast<Words>(entry->currentCommand)[1])
            entry->flags |= 0x400000U;
        else
            entry->flags &= ~0x400000U;
        entry->currentCommand += 8;
        result = 1;
        break;
    case 51:
        if (reinterpret_cast<Words>(entry->currentCommand)[1]) {
            entry->motionAttachments[0].flags &= ~0x40U;
            entry->controlFlags &= ~0x10U;
        } else
            entry->controlFlags |= 0x10U;
        entry->currentCommand += 8;
        result = 1;
        break;
    case 52:
        switch (reinterpret_cast<Words>(entry->currentCommand)[1]) {
        case 0: {
            entry->flags |= 0x8000000U;
            Character *node = entry->node;
            if (node)
                AssignCharacterControlFlags(node, (ccmGetFlags(node) & ~4U) | 0x800U);
            break;
        }
        case 1: {
            entry->flags &= ~0x8000000U;
            Character *node = entry->node;
            if (node)
                AssignCharacterControlFlags(node, (ccmGetFlags(node) | 4U) & ~0x800U);
            break;
        }
        }
        entry->currentCommand += 8;
        result = 1;
        break;
    case 53:
        if (reinterpret_cast<Words>(entry->currentCommand)[1])
            entry->packedMoveFlags |= 0x10000U;
        else
            entry->packedMoveFlags &= ~0x10000U;
        entry->currentCommand += 8;
        result = 1;
        break;
    case 54:
        if (reinterpret_cast<Words>(entry->currentCommand)[1])
            SetNpcScheduleSeedName(entry->name, 0, 1);
        else
            SetNpcScheduleSeedName(0, entry->name, 1);
        entry->currentCommand += 8;
        result = 1;
        break;
    case 45:
        QueueNpcMotionAttachment(
            entry, static_cast<std::uint16_t>(reinterpret_cast<Words>(entry->currentCommand)[1]), reinterpret_cast<Words>(entry->currentCommand)[2] | 0x20, 1);
        entry->currentCommand += 12;
        result = 1;
        break;
    case 46:
        ClearNpcMotionAttachment(entry, 1);
        entry->currentCommand += 8;
        result = 1;
        break;
    case 55:
        entry->currentCommand += 12;
        result = 1;
        break;
    case 56:
        entry->eyeControlProfile = static_cast<std::int8_t>(reinterpret_cast<Words>(entry->currentCommand)[1]);
        entry->routeEyeMode = static_cast<std::int8_t>(reinterpret_cast<Words>(entry->currentCommand)[2]);
        HandleNpcEyeControl(*entry);
        entry->currentCommand += 12;
        break;
    case -1:
        entry->scheduleProgress = 4;
        result = 2;
        break;
    default:
        entry->scheduleProgress = 4;
        entry->liveState = NpcLiveClockMotion;
        entry->routeQueryState = -1;
    }
    if (*original != -1)
        entry->branchCommandStart = reinterpret_cast<const std::byte *>(original);
    return result;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t InterpretNpcAreaCommand(NpcRouteLiveEntry *entry, std::int32_t currentTime) {
    std::int32_t result = 0;
    switch (*reinterpret_cast<const std::uint32_t *>(entry->currentCommand)) {
    case 1:
        if (AdvanceNpcTimedCommand(entry, currentTime))
            break;
        if (entry->loopCommand)
            entry->currentCommand = entry->loopCommand;
        if (npcScheduleSimulationActive == 1)
            npcSimulationStop = 1;
        break;
    case 2:
        BeginNpcScheduleWait(entry, currentTime);
        break;
    case 36:
        entry->pendingRouteQueryState = static_cast<std::int8_t>(reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1]);
        entry->currentCommand += 8;
        result = 1;
        break;
    case 45:
        entry->waitParameter = static_cast<std::uint16_t>(reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[1]);
        entry->opcodeByte = static_cast<std::uint8_t>(reinterpret_cast<const std::uint32_t *>(entry->currentCommand)[2]);
        entry->currentCommand += 12;
        result = 1;
        break;
    case 46:
        entry->waitParameter = 0;
        entry->opcodeByte = 0xff;
        entry->currentCommand += 8;
        result = 1;
        break;
    }
    return result;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::int32_t BranchNpcIfWeekday(NpcRouteLiveEntry *entry) {
    std::int32_t branched = 0;
    const std::int8_t week = static_cast<std::int8_t>(npcCurrentDateTime.week);
    if (week != 0 && week != 6)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        branched = SelectNpcScheduleBranch(entry, *reinterpret_cast<const std::int32_t *>(entry->currentCommand + 4));
#else
        branched = SelectNpcScheduleBranch(entry, *reinterpret_cast<const std::int32_t *>(entry->currentCommand + 4), 0);
#endif
    if (!branched)
        entry->currentCommand += 8;
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::int32_t BranchNpcIfWeekend(NpcRouteLiveEntry *entry) {
    std::int32_t branched = 0;
    const std::int8_t week = static_cast<std::int8_t>(npcCurrentDateTime.week);
    if (week == 0 || week == 6)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        branched = SelectNpcScheduleBranch(entry, *reinterpret_cast<const std::int32_t *>(entry->currentCommand + 4));
#else
        branched = SelectNpcScheduleBranch(entry, *reinterpret_cast<const std::int32_t *>(entry->currentCommand + 4), 0);
#endif
    if (!branched)
        entry->currentCommand += 8;
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

void ClearNpcScheduleSeeds() {
    for (std::int32_t index = 0; index < 2; ++index)
        npcScheduleSeedNames[index] = shen_name();
    hasPendingNpcScheduleSeeds = 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
bool IsNpcScheduleSeedName(shen_name name) {
    for (std::int32_t index = 0; index < 2; ++index)
        if (npcScheduleSeedNames[index] == name)
            return true;
    return false;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void SetNpcScheduleSeedName(shen_name value, shen_name expected, std::int32_t index) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (value || npcScheduleSeedNames[index] == expected)
        npcScheduleSeedNames[index] = value;
#else
    if (value || npcScheduleSeedNames[index] == expected) {
        NpcRouteLiveEntry *entry;
        if (value) {
            entry = FindNpcRouteEntry(value);
            if (!entry)
                return;
            entry->flags |= 0x10000U;
        } else {
            entry = FindNpcRouteEntry(expected);
            if (!entry)
                return;
            entry->flags &= ~0x10000U;
        }
        npcScheduleSeedNames[index] = value;
    }
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

struct NpcScheduleSeed {
    std::uint8_t state;
    std::int8_t queryState, moveFlags;
    std::uint8_t attachmentControl;
    shen_name name;
    std::uint32_t flags;
    std::uint16_t commandOffset, loopOffset;
    std::uint8_t scheduleProgress, liveState;
    std::int8_t branchIndex;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint8_t retained13;
    std::int16_t currentPoint, pendingPoint, yaw;
    std::uint16_t retained1a;
    std::int16_t attachmentMotion, attachmentFlags;
    std::uint32_t controlFlags;
#else
    std::int8_t opcode;
    std::int16_t currentPoint, pendingPoint, yaw;
    std::uint16_t moveFlagsLow;
    std::int16_t attachmentMotion, attachmentFlags;
    std::uint16_t controlFlags, forcedY;
#endif
    std::uint16_t localBranches[4], globalBranches[16];
    std::uint32_t stateData[7];
};

typedef char NpcScheduleSeedSize[(sizeof(NpcScheduleSeed) == 0x68) ? 1 : -1];

std::int32_t RestoreNpcRouteSeedData(NpcRouteLiveEntry *entry, const std::uint32_t *data);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

// @verified - d
static shen_name CaptureNpcScheduleSeed(shen_name name, NpcScheduleSeed *seed) {
    std::size_t size = sizeof(*seed);
    std::memset(seed, 0, size);
    if (!name) {
        seed->state = 0;
        return shen_name();
    }
    const NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry) {
        seed->state = 0;
        return shen_name();
    }
    if (entry->pendingRouteQueryState)
        seed->queryState = -entry->pendingRouteQueryState;
    else
        seed->queryState = entry->routeQueryState;
    seed->moveFlags = 0;
    seed->name = name;
    seed->scheduleProgress = entry->scheduleProgress;
    seed->liveState = entry->liveState;
    std::int32_t value = entry->currentCommand - (entry->scriptRecord + 0x38);
    seed->commandOffset = static_cast<std::uint16_t>(value);
    seed->branchIndex = static_cast<std::int8_t>(entry->retained31c);
    if (entry->loopCommand) {
        value = entry->loopCommand - (entry->scriptRecord + 0x38);
        seed->loopOffset = static_cast<std::uint16_t>(value);
    }
    seed->flags = entry->flags & 0xdffffff8U;
    seed->currentPoint = entry->currentAreaPoint;
    seed->pendingPoint = entry->pendingAreaPoint;
    seed->yaw = static_cast<std::int16_t>(entry->rotation.y);
    const NpcLocalBranchTrigger *local = entry->localBranches;
    value = 0;
    std::int32_t index;
    for (index = 0; index < 4; ++index, ++local)
        if (local->packedCondition != UINT32_MAX)
            seed->localBranches[value++] = local->commandOffset;
    if (value != 4)
        seed->localBranches[value] = 0xffffU;
    const NpcGlobalBranchTrigger *trigger = npcGlobalBranchTriggers;
    value = 0;
    for (index = 0; index < 16; ++index, ++trigger)
        if (trigger->packedCondition != UINT32_MAX && trigger->owner == entry->name)
            seed->globalBranches[value++] = reinterpret_cast<const std::uint16_t *>(&trigger->parameter)[1];
    if (value != 16)
        seed->globalBranches[value] = 0xffffU;
    seed->controlFlags = entry->controlFlags;
    if (entry->controlFlags & 0x10U)
        seed->attachmentControl = 1;
    else
        seed->attachmentControl = 0;
    seed->attachmentFlags = entry->motionAttachments[1].flags & 0x1eU;
    seed->attachmentMotion = entry->motionAttachments[1].motion;
    switch (static_cast<std::int8_t>(entry->liveState)) {
    default: {
        seed->state = 1;
        std::uint32_t *const data = seed->stateData;
        *reinterpret_cast<std::uint16_t *>(data) = entry->currentMotionId;
        data[1] = entry->waitStartTime;
        data[2] = entry->waitDuration;
        break;
    }
    case 1:
        seed->state = 2;
        CaptureNpcRouteSeedData(entry, seed->stateData);
        break;
    case 9:
        seed->state = 3;
        break;
    }
    return entry->name;
}

#else

static shen_name CaptureNpcScheduleSeed(shen_name name, NpcScheduleSeed *seed) {
    std::size_t size = sizeof(*seed);
    std::memset(seed, 0, size);
    const NpcRouteLiveEntry *entry;
    if (!name || !(entry = FindNpcRouteEntry(name))) {
        seed->state = 0;
        return shen_name();
    }
    if (entry->pendingRouteQueryState)
        seed->queryState = -entry->pendingRouteQueryState;
    else
        seed->queryState = entry->routeQueryState;
    seed->moveFlags = static_cast<std::uint16_t>(entry->packedMoveFlags) >> 8;
    seed->moveFlagsLow = static_cast<std::uint16_t>(entry->packedMoveFlags) & 0xffU;
    if (entry->packedMoveFlags & 0x10000U)
        seed->moveFlagsLow |= 0x100U;
    seed->name = name;
    seed->scheduleProgress = entry->scheduleProgress;
    seed->liveState = entry->liveState;
    seed->opcode = *entry->currentCommand;
    std::int32_t value = entry->currentCommand - (entry->scriptRecord + 0x38);
    seed->commandOffset = static_cast<std::uint16_t>(value);
    seed->branchIndex = entry->retained31c;
    if (entry->loopCommand) {
        value = entry->loopCommand - (entry->scriptRecord + 0x38);
        seed->loopOffset = static_cast<std::uint16_t>(value);
    }
    seed->flags = entry->flags & 0x5dffffe8U;
    seed->currentPoint = entry->currentAreaPoint;
    seed->pendingPoint = entry->pendingAreaPoint;
    seed->yaw = static_cast<std::int16_t>(entry->rotation.y);
    const NpcLocalBranchTrigger *local = entry->localBranches;
    value = 0;
    std::int32_t index;
    for (index = 0; index < 4; ++index, ++local)
        if (local->packedCondition != UINT32_MAX)
            seed->localBranches[value++] = local->commandOffset;
    if (value != 4)
        seed->localBranches[value] = 0xffffU;
    const NpcGlobalBranchTrigger *trigger = npcGlobalBranchTriggers;
    value = 0;
    for (index = 0; index < 16; ++index, ++trigger)
        if (trigger->packedCondition != UINT32_MAX && trigger->owner == entry->name)
            seed->globalBranches[value++] = reinterpret_cast<const std::uint16_t *>(&trigger->parameter)[1];
    if (value != 16)
        seed->globalBranches[value] = 0xffffU;
    seed->controlFlags = entry->controlFlags;
    if (entry->controlFlags & 0x10U)
        seed->attachmentControl = 1;
    else
        seed->attachmentControl = 0;
    seed->attachmentFlags = entry->motionAttachments[1].flags & 0x1eU;
    seed->attachmentMotion = entry->motionAttachments[1].motion;
    seed->forcedY = static_cast<std::int32_t>(entry->forcedY * 100.0f);
    switch (static_cast<std::int8_t>(entry->liveState)) {
    default: {
        seed->state = 1;
        std::uint32_t *const data = seed->stateData;
        *reinterpret_cast<std::uint16_t *>(data) = entry->currentMotionId;
        data[1] = entry->waitStartTime;
        data[2] = entry->waitDuration;
        break;
    }
    case 1:
        seed->state = 2;
        CaptureNpcRouteSeedData(entry, seed->stateData);
        break;
    case 8:
        seed->state = 3;
        break;
    }
    return entry->name;
}

#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void CaptureNpcScheduleSeedPayload(void *payload) {
    shen_name names[2];
    NpcScheduleSeed *seed = static_cast<NpcScheduleSeed *>(payload);
    if (npcScheduleSeedNames[0] == npcScheduleSeedNames[1]) {
        names[0] = npcScheduleSeedNames[0];
        names[1] = 0;
    } else {
        names[0] = npcScheduleSeedNames[0];
        names[1] = npcScheduleSeedNames[1];
    }
    for (std::int32_t index = 0; index < 2; ++index, ++seed)
        npcScheduleSeedNames[index] = CaptureNpcScheduleSeed(names[index], seed);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void RestoreNpcScheduleSeedPayload(const void *payload) {
    pendingNpcScheduleSeeds = static_cast<const std::byte *>(payload);
    hasPendingNpcScheduleSeeds = 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

shen_name RestoreNpcScheduleSeed(const NpcScheduleSeed *seed, std::int32_t currentTime) {
    if (!seed->state)
        return shen_name();
    NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    std::int32_t index = 0;
    for (; index < npcRouteEntryCount && seed->name != entry->name; ++index, ++entry) {
    }
    if (index == npcRouteEntryCount)
        return shen_name();
    InitializeNpcInterpreterState(entry, entry->poolIndex);
    entry->nextTimedCommand = FindNextNpcTimedCommand(entry->currentCommand);
    if (entry->nextTimedCommand) {
        entry->nextTimedCommandTime = NpcTimedCommandTime(entry->nextTimedCommand);
        while (entry->nextTimedCommand && AdvanceNpcTimedCommand(entry, currentTime)) {
        }
    }
    const std::int32_t saved = npcScheduleSimulationActive;
    entry->flags |= 0x10000000U;
    npcScheduleSimulationActive = 0;
    for (index = 0; index < 4 && seed->localBranches[index] != 0xffffU; ++index) {
        entry->currentCommand = entry->scriptRecord + 0x38 + static_cast<std::uint16_t>(seed->localBranches[index]);
        ExecuteNpcScheduleOpcode(entry, currentTime);
    }
    for (index = 0; index < 16 && seed->globalBranches[index] != 0xffffU; ++index) {
        entry->currentCommand = entry->scriptRecord + 0x38 + static_cast<std::uint16_t>(seed->globalBranches[index]);
        ExecuteNpcScheduleOpcode(entry, currentTime);
    }
    npcScheduleSimulationActive = saved;
    entry->packedMoveFlags = static_cast<std::int32_t>(seed->moveFlags);
    entry->currentCommand = entry->scriptRecord + 0x38 + seed->commandOffset;
    *reinterpret_cast<std::int8_t *>(&entry->retained31c) = seed->branchIndex;
    entry->branchCommandStart = entry->currentCommand;
    if (seed->loopOffset)
        entry->loopCommand = entry->scriptRecord + 0x38 + seed->loopOffset;
    entry->flags = seed->flags;
    entry->currentAreaPoint = seed->currentPoint;
    entry->pendingAreaPoint = seed->pendingPoint;
    PrimeNpcInterpreter(entry);
    entry->flags |= 0x10000000U;
    entry->controlFlags = seed->controlFlags;
    if (seed->attachmentControl)
        entry->controlFlags |= 0x10U;
    if (seed->attachmentMotion)
        QueueNpcMotionAttachment(entry, seed->attachmentMotion, seed->attachmentFlags | 0x20U, 1);
    if (seed->queryState < 0)
        entry->pendingRouteQueryState = -seed->queryState;
    else
        entry->routeQueryState = seed->queryState;
    entry->scheduleProgress = seed->scheduleProgress;
    entry->liveState = seed->liveState;
    entry->rotation.y = seed->yaw;
    switch (static_cast<std::int8_t>(seed->state)) {
    case 1: {
        const std::uint32_t *const data = seed->stateData;
        entry->currentMotionId = *reinterpret_cast<const std::uint16_t *>(data);
        entry->waitStartTime = data[1];
        entry->waitDuration = data[2];
        break;
    }
    case 2:
        RestoreNpcRouteSeedData(entry, seed->stateData);
        break;
    case 3:
        ResetNpcEntryToAreaPoint(entry);
        entry->flags |= 0x20000U;
        if (GetNpcAreaPointRouteState(entry->currentAreaPoint))
            BeginNpcAreaRoute(entry, currentTime);
    }
    return entry->name;
}

#else

shen_name RestoreNpcScheduleSeed(const NpcScheduleSeed *seed, std::int32_t currentTime) {
    if (!seed->state)
        return shen_name();
    NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
    std::int32_t index = 0;
    for (; index < npcRouteEntryCount && seed->name != entry->name; ++index, ++entry) {
    }
    if (index == npcRouteEntryCount)
        return shen_name();
    InitializeNpcInterpreterState(entry, entry->poolIndex);
    entry->nextTimedCommand = FindNextNpcTimedCommand(entry->currentCommand);
    if (entry->nextTimedCommand) {
        entry->nextTimedCommandTime = NpcTimedCommandTime(entry->nextTimedCommand);
        while (entry->nextTimedCommand && AdvanceNpcTimedCommand(entry, currentTime)) {
        }
    }
    std::int32_t saved;
    const std::byte *const command = entry->scriptRecord + 0x38 + seed->commandOffset;
    const std::int32_t opcode = *reinterpret_cast<const std::int32_t *>(command);
    if (opcode && opcode != seed->opcode)
        return shen_name();
    saved = npcScheduleSimulationActive;
    entry->flags |= 0x10000000U;
    npcScheduleSimulationActive = 0;
    for (index = 0; index < 4 && seed->localBranches[index] != 0xffffU; ++index) {
        entry->currentCommand = entry->scriptRecord + 0x38 + seed->localBranches[index];
        if (*reinterpret_cast<const std::int32_t *>(entry->currentCommand) != 43) {
            InitializeNpcInterpreterState(entry, entry->poolIndex);
            return shen_name();
        }
        ExecuteNpcScheduleOpcode(entry, currentTime);
    }
    for (index = 0; index < 16 && seed->globalBranches[index] != 0xffffU; ++index) {
        entry->currentCommand = entry->scriptRecord + 0x38 + seed->globalBranches[index];
        if (*reinterpret_cast<const std::int32_t *>(entry->currentCommand) != 30) {
            InitializeNpcInterpreterState(entry, entry->poolIndex);
            return shen_name();
        }
        ExecuteNpcScheduleOpcode(entry, currentTime);
    }
    npcScheduleSimulationActive = saved;
    entry->packedMoveFlags = seed->moveFlags << 8 | (seed->moveFlagsLow & 0xffU);
    if (seed->moveFlagsLow & 0x100U)
        entry->packedMoveFlags |= 0x10000U;
    entry->currentCommand = command;
    entry->retained31c = seed->branchIndex;
    entry->branchCommandStart = entry->currentCommand;
    if (seed->loopOffset)
        entry->loopCommand = entry->scriptRecord + 0x38 + seed->loopOffset;
    entry->currentAreaPoint = seed->currentPoint;
    entry->pendingAreaPoint = seed->pendingPoint;
    PrimeNpcInterpreter(entry);
    entry->flags = seed->flags | 0x10000000U;
    entry->controlFlags = seed->controlFlags;
    if (seed->attachmentControl)
        entry->controlFlags |= 0x10U;
    if (seed->attachmentMotion)
        QueueNpcMotionAttachment(entry, seed->attachmentMotion, seed->attachmentFlags | 0x20U, 1);
    entry->forcedY = static_cast<float>(seed->forcedY) / 100.0f;
    if (seed->queryState < 0)
        entry->pendingRouteQueryState = -seed->queryState;
    else
        entry->routeQueryState = seed->queryState;
    entry->scheduleProgress = seed->scheduleProgress;
    entry->liveState = seed->liveState;
    entry->rotation.y = seed->yaw;
    switch (static_cast<std::int8_t>(seed->state)) {
    case 1: {
        const std::uint32_t *const data = seed->stateData;
        entry->currentMotionId = *reinterpret_cast<const std::uint16_t *>(data);
        entry->waitStartTime = data[1];
        entry->waitDuration = data[2];
        break;
    }
    case 2:
        BindNpcStateCallback(entry, NpcRouteCompletionCallback);
        RestoreNpcRouteSeedData(entry, seed->stateData);
        break;
    case 3:
        ReplaceNpcStateCallback(entry, NpcAreaCompletionCallback);
        ResetNpcEntryToAreaPoint(entry);
        entry->flags |= 0x20000U;
        BeginNpcAreaRoute(entry, currentTime);
        break;
    }
    return entry->name;
}

#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void RestorePendingNpcScheduleSeeds(std::int32_t currentTime) {
    const NpcScheduleSeed *seed = reinterpret_cast<const NpcScheduleSeed *>(pendingNpcScheduleSeeds);
    if (hasPendingNpcScheduleSeeds) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        for (std::int32_t index = 0; index < 2; ++index, ++seed)
            npcScheduleSeedNames[index] = RestoreNpcScheduleSeed(seed, currentTime);
#else
        for (std::int32_t index = 0; index < 2; ++index, ++seed) {
            npcScheduleSeedNames[index] = RestoreNpcScheduleSeed(seed, currentTime);
            if (index == 1 && npcScheduleSeedNames[index]) {
                NpcRouteLiveEntry *const entry = FindNpcRouteEntry(npcScheduleSeedNames[index]);
                if (entry)
                    entry->streamDistanceBias = 50.0f;
            }
        }
#endif
        hasPendingNpcScheduleSeeds = 0;
    }
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM

float FindFieldIntersectionHeight(const Vector3 *position);

void AdjustNpcGroundTarget(std::uint32_t, Vector3 *position, MotionWork *, void *) {
    Vector3 probe = *position;
    probe.y += 0.5f;
    const float height = FindFieldIntersectionHeight(&probe) + 0.117f;
    if (height > position->y) {
        probe.y = height;
        *position = probe;
    }
}

void EnableNpcGroundTargets(NpcRouteLiveEntry *entry) {
    mtwkAssignTargetCallback(entry->motionWork, AdjustNpcGroundTarget, 25);
    mtwkAssignTargetCallback(entry->motionWork, AdjustNpcGroundTarget, 30);
}

void DisableNpcGroundTargets(NpcRouteLiveEntry *entry) {
    mtwkAssignTargetCallback(entry->motionWork, 0, 25);
    mtwkAssignTargetCallback(entry->motionWork, 0, 30);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::uint16_t RemapNpcMotionForRig(std::int32_t rig, std::uint16_t motion) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (static_cast<std::uint16_t>(motion + 0x2000U) < 0x386U) {
#else
    if (static_cast<std::uint16_t>(motion + 0x2000U) < 0x375U) {
#endif
        const std::uint16_t next = static_cast<std::uint16_t>(motion + 0x1fffU);
        if (static_cast<std::uint16_t>(next % 17U) == 0)
            return static_cast<std::uint16_t>(next / 17U * 17U + (rig + 1) - 0x1fff);
    }
    return motion;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
float GetNpcMotionRigScale(const Character *character) {
    if (!character)
        return 1.0f;
    const std::int32_t rig = charGetMotionRigType(character);
    return rig > 15 ? 1.0f : static_cast<float>(npcMotionRigScales[rig]) / 10.0f;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::uint16_t SelectNpcWalkingMotion(const Character *character) {
    const std::int32_t rig = charGetMotionRigType(character);
    return rig < 15 ? npcWalkingMotions[rig] : 0xf084;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::uint16_t SelectNpcRunningMotion(const Character *character) {
    const std::int32_t rig = charGetMotionRigType(character);
    return rig < 15 ? npcRunningMotions[rig] : 0xf006;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t GetNpcRestingMotion(const Character *character) {
    switch (charGetMotionRigType(character)) {
    case 0:
        return 0xf03f;
    case 1:
        return 0xf05f;
    case 2:
        return 0xf07f;
    case 3:
        return 0xf057;
    case 4:
        return 0xf09f;
    case 5:
        return 0xf0d2;
    case 6:
        return 0xf061;
    case 7:
        return 0xf087;
    case 8: {
        MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
        return scenGetCharaName(control->scenarioTask, character) == SHEN_NAME4('R', 'E', 'N', '_') ? 0xa204 : 0xf085;
    }
    case 9:
        return 0xf079;
    case 10:
        return 0xf059;
    case 11:
        return 0xf0a8;
    case 13:
        return 0xf0a5;
    case 14:
        return 0xf0a7;
    case 15:
        return 0xf0ea;
    default:
        return 0xf085;
    }
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::uint16_t SelectNpcStairDescendingMotion(Character *character) {
    static const std::uint16_t npcStairDescendingMotions[15] = {
#include "s2/npc_stair_descending_motions.inc"
    };
    const std::int32_t rig = charGetMotionRigType(character);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    return rig < 15 ? npcStairDescendingMotions[rig] : 0x8025;
#else
    return rig < 15 ? npcStairDescendingMotions[rig] : 0x8020;
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::uint16_t SelectNpcStairAlternateMotion(Character *character) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    static const std::uint16_t npcStairAlternateMotions[15] = {
        0x8067, 0x8067, 0x8067, 0x8067, 0x806a, 0x806a, 0x8068, 0x8069, 0x8069, 0x8069, 0x8069, 0x8069, 0x8069, 0x8067, 0x8067};
#else
    static const std::uint16_t npcStairAlternateMotions[15] = {
        0x8051, 0x8051, 0x8051, 0x8051, 0x8054, 0x8054, 0x8052, 0x8053, 0x8053, 0x8053, 0x8053, 0x8053, 0x8053, 0x8051, 0x8051};
#endif
    const std::int32_t rig = charGetMotionRigType(character);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    return rig < 15 ? npcStairAlternateMotions[rig] : 0x8069;
#else
    return rig < 15 ? npcStairAlternateMotions[rig] : 0x8053;
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

struct NpcMotionChoice {
    std::uint16_t motions[15];
    std::uint8_t weights[5], reserved;
};

struct NpcNamedMotionChoice {
    std::uint16_t motions[5];
    std::uint8_t weights[5], reserved;
};

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
static const NpcMotionChoice npcSpecialProfileMotions[6][3] = {
    {{{0x809a, 0x80a1, 0x809f, 0x809e, 0x809d, 0x809a, 0x80a1, 0x809d, 0x80a0, 0x809f, 0x80d0, 0x80d1, 0x80a0, 0x809c, 0x809b}, {10, 10, 30, 25, 20}, 0},
        {{0x809a, 0x80a1, 0x809e, 0x809d, 0x80a0, 0x809a, 0x80a1, 0x809d, 0x80a0, 0x809f, 0x80d0, 0x80d1, 0x80a0, 0x809c, 0x809b}, {10, 10, 30, 25, 20}, 0},
        {{0x809a, 0x80a1, 0x809d, 0x809c, 0x80a0, 0x809a, 0x80a1, 0x809d, 0x80a0, 0x809f, 0x80d0, 0x80d1, 0x80a0, 0x809c, 0x809b}, {10, 10, 30, 25, 20}, 0}},
    {{{0x80aa, 0x80b0, 0x80ae, 0x80ad, 0x80ac, 0x80aa, 0x80b0, 0x80ac, 0x80af, 0x80ae, 0x80d5, 0x80d2, 0x80af, 0x80ae, 0x80ab}, {10, 10, 30, 25, 20}, 0},
        {{0x80aa, 0x80b0, 0x80ad, 0x80ac, 0x80af, 0x80aa, 0x80b0, 0x80ac, 0x80af, 0x80ae, 0x80d5, 0x80d2, 0x80af, 0x80ae, 0x80ab}, {10, 10, 30, 25, 20}, 0},
        {{0x80aa, 0x80b0, 0x80ac, 0x80ab, 0x80af, 0x80aa, 0x80b0, 0x80ac, 0x80af, 0x80ae, 0x80d5, 0x80d2, 0x80af, 0x80ae, 0x80ab}, {10, 10, 30, 25, 20}, 0}},
    {{{0x80b4, 0x80ba, 0x80b8, 0x80b9, 0x80b6, 0x80b4, 0x80ba, 0x80b7, 0x80b5, 0x80b6, 0x80b4, 0x80ba, 0x80b9, 0x80b5, 0x80b8}, {20, 5, 30, 25, 20}, 0},
        {{0x80b4, 0x80ba, 0x80b7, 0x80b9, 0x80b5, 0x80b4, 0x80ba, 0x80b7, 0x80b5, 0x80b6, 0x80b4, 0x80ba, 0x80b9, 0x80b5, 0x80b8}, {20, 5, 30, 25, 20}, 0},
        {{0x80b4, 0x80ba, 0x80b5, 0x80b6, 0x80b8, 0x80b4, 0x80ba, 0x80b7, 0x80b5, 0x80b6, 0x80b4, 0x80ba, 0x80b9, 0x80b5, 0x80b8}, {20, 5, 30, 25, 20}, 0}},
    {{{0x80b4, 0x80ba, 0x80b8, 0x80b9, 0x80b6, 0x80b4, 0x80ba, 0x80b7, 0x80b5, 0x80b6, 0x80b4, 0x80ba, 0x80b9, 0x80b5, 0x80b8}, {20, 5, 30, 25, 20}, 0},
        {{0x80b4, 0x80ba, 0x80b7, 0x80b9, 0x80b5, 0x80b4, 0x80ba, 0x80b7, 0x80b5, 0x80b6, 0x80b4, 0x80ba, 0x80b9, 0x80b5, 0x80b8}, {20, 5, 30, 25, 20}, 0},
        {{0x80b4, 0x80ba, 0x80b5, 0x80b6, 0x80b8, 0x80b4, 0x80ba, 0x80b7, 0x80b5, 0x80b6, 0x80b4, 0x80ba, 0x80b9, 0x80b5, 0x80b8}, {20, 5, 30, 25, 20}, 0}},
    {{{0x80c4, 0x80cb, 0x80c9, 0x80c6, 0x80c7, 0x80c4, 0x80cb, 0x80c8, 0x80ca, 0x80c5, 0x80c4, 0x80cb, 0x80c5, 0x80c9, 0x80c6}, {10, 10, 30, 25, 20}, 0},
        {{0x80c4, 0x80cb, 0x80c7, 0x80c8, 0x80c6, 0x80c4, 0x80cb, 0x80c8, 0x80ca, 0x80c5, 0x80c4, 0x80cb, 0x80c5, 0x80c9, 0x80c6}, {10, 10, 30, 25, 20}, 0},
        {{0x80c4, 0x80cb, 0x80ca, 0x80c8, 0x80c5, 0x80c4, 0x80cb, 0x80c8, 0x80ca, 0x80c5, 0x80c4, 0x80cb, 0x80c5, 0x80c9, 0x80c6}, {10, 10, 30, 25, 20}, 0}},
    {{{0x80c4, 0x80cb, 0x80c9, 0x80c6, 0x80c7, 0x80c4, 0x80cb, 0x80c8, 0x80ca, 0x80c5, 0x80c4, 0x80cb, 0x80c5, 0x80c9, 0x80c6}, {10, 10, 30, 25, 20}, 0},
        {{0x80c4, 0x80cb, 0x80c7, 0x80c8, 0x80c6, 0x80c4, 0x80cb, 0x80c8, 0x80ca, 0x80c5, 0x80c4, 0x80cb, 0x80c5, 0x80c9, 0x80c6}, {10, 10, 30, 25, 20}, 0},
        {{0x80c4, 0x80cb, 0x80c7, 0x80c8, 0x80c6, 0x80c4, 0x80cb, 0x80c8, 0x80ca, 0x80c5, 0x80c4, 0x80cb, 0x80c5, 0x80c9, 0x80c6}, {10, 10, 30, 25, 20}, 0}},
};

static const std::uint16_t npcSpecialMotionTransitions[][2] = {
    {0x80f5, 0x80da}, {0x80f2, 0x80d9}, {0x8105, 0x80d8}, {0x8104, 0x80d7}, {0x8103, 0x80d6}, {0x9309, 0x9312}, {0x9305, 0x9311}, {0, 0}};
static const shen_name npcSpecialMotionNames[] = {SHEN_NAME4('K', 'N', 'K', '_'), SHEN_NAME4('K', 'U', 'N', '_'), SHEN_NAME4('S', 'Y', 'E', '_'),
    SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('J', 'O', 'Y', '_'), SHEN_NAME4('S', 'I', 'N', '_'), 0};

static const NpcNamedMotionChoice npcNamedSpecialMotions[6] = {
    {{0xe0e6, 0x0, 0x0, 0x0, 0x0}, {100, 0, 0, 0, 0}, 0},
    {{0x9313, 0x9313, 0x9315, 0x9316, 0x9314}, {15, 15, 30, 25, 20}, 0},
    {{0x9603, 0x0, 0x0, 0x0, 0x0}, {100, 0, 0, 0, 0}, 0},
    {{0x809a, 0x809e, 0x809d, 0x0, 0x0}, {30, 30, 30, 0, 0}, 0},
    {{0x9807, 0x9808, 0x0, 0x0, 0x0}, {50, 50, 0, 0, 0}, 0},
    {{0x9503, 0x0, 0x0, 0x0, 0x0}, {100, 0, 0, 0, 0}, 0},
};
#else
static const NpcMotionChoice npcSpecialProfileMotions[6][3] = {
    {{{0x8080, 0x8087, 0x8085, 0x8084, 0x8083, 0x8080, 0x8087, 0x8083, 0x8086, 0x8085, 0x80b6, 0x80b7, 0x8086, 0x8082, 0x8081}, {10, 10, 30, 25, 20}, 0},
        {{0x8080, 0x8087, 0x8084, 0x8083, 0x8086, 0x8080, 0x8087, 0x8083, 0x8086, 0x8085, 0x80b6, 0x80b7, 0x8086, 0x8082, 0x8081}, {10, 10, 30, 25, 20}, 0},
        {{0x8080, 0x8087, 0x8083, 0x8082, 0x8086, 0x8080, 0x8087, 0x8083, 0x8086, 0x8085, 0x80b6, 0x80b7, 0x8086, 0x8082, 0x8081}, {10, 10, 30, 25, 20}, 0}},
    {{{0x8090, 0x8096, 0x8094, 0x8093, 0x8092, 0x8090, 0x8096, 0x8092, 0x8095, 0x8094, 0x80bb, 0x80b8, 0x8095, 0x8094, 0x8091}, {10, 10, 30, 25, 20}, 0},
        {{0x8090, 0x8096, 0x8093, 0x8092, 0x8095, 0x8090, 0x8096, 0x8092, 0x8095, 0x8094, 0x80bb, 0x80b8, 0x8095, 0x8094, 0x8091}, {10, 10, 30, 25, 20}, 0},
        {{0x8090, 0x8096, 0x8092, 0x8091, 0x8095, 0x8090, 0x8096, 0x8092, 0x8095, 0x8094, 0x80bb, 0x80b8, 0x8095, 0x8094, 0x8091}, {10, 10, 30, 25, 20}, 0}},
    {{{0x809a, 0x80a0, 0x809e, 0x809f, 0x809c, 0x809a, 0x80a0, 0x809d, 0x809b, 0x809c, 0x809a, 0x80a0, 0x809f, 0x809b, 0x809e}, {20, 5, 30, 25, 20}, 0},
        {{0x809a, 0x80a0, 0x809d, 0x809f, 0x809b, 0x809a, 0x80a0, 0x809d, 0x809b, 0x809c, 0x809a, 0x80a0, 0x809f, 0x809b, 0x809e}, {20, 5, 30, 25, 20}, 0},
        {{0x809a, 0x80a0, 0x809b, 0x809c, 0x809e, 0x809a, 0x80a0, 0x809d, 0x809b, 0x809c, 0x809a, 0x80a0, 0x809f, 0x809b, 0x809e}, {20, 5, 30, 25, 20}, 0}},
    {{{0x809a, 0x80a0, 0x809e, 0x809f, 0x809c, 0x809a, 0x80a0, 0x809d, 0x809b, 0x809c, 0x809a, 0x80a0, 0x809f, 0x809b, 0x809e}, {20, 5, 30, 25, 20}, 0},
        {{0x809a, 0x80a0, 0x809d, 0x809f, 0x809b, 0x809a, 0x80a0, 0x809d, 0x809b, 0x809c, 0x809a, 0x80a0, 0x809f, 0x809b, 0x809e}, {20, 5, 30, 25, 20}, 0},
        {{0x809a, 0x80a0, 0x809b, 0x809c, 0x809e, 0x809a, 0x80a0, 0x809d, 0x809b, 0x809c, 0x809a, 0x80a0, 0x809f, 0x809b, 0x809e}, {20, 5, 30, 25, 20}, 0}},
    {{{0x80aa, 0x80b1, 0x80af, 0x80ac, 0x80ad, 0x80aa, 0x80b1, 0x80ae, 0x80b0, 0x80ab, 0x80aa, 0x80b1, 0x80ab, 0x80af, 0x80ac}, {10, 10, 30, 25, 20}, 0},
        {{0x80aa, 0x80b1, 0x80ad, 0x80ae, 0x80ac, 0x80aa, 0x80b1, 0x80ae, 0x80b0, 0x80ab, 0x80aa, 0x80b1, 0x80ab, 0x80af, 0x80ac}, {10, 10, 30, 25, 20}, 0},
        {{0x80aa, 0x80b1, 0x80b0, 0x80ae, 0x80ab, 0x80aa, 0x80b1, 0x80ae, 0x80b0, 0x80ab, 0x80aa, 0x80b1, 0x80ab, 0x80af, 0x80ac}, {10, 10, 30, 25, 20}, 0}},
    {{{0x80aa, 0x80b1, 0x80af, 0x80ac, 0x80ad, 0x80aa, 0x80b1, 0x80ae, 0x80b0, 0x80ab, 0x80aa, 0x80b1, 0x80ab, 0x80af, 0x80ac}, {10, 10, 30, 25, 20}, 0},
        {{0x80aa, 0x80b1, 0x80ad, 0x80ae, 0x80ac, 0x80aa, 0x80b1, 0x80ae, 0x80b0, 0x80ab, 0x80aa, 0x80b1, 0x80ab, 0x80af, 0x80ac}, {10, 10, 30, 25, 20}, 0},
        {{0x80aa, 0x80b1, 0x80ad, 0x80ae, 0x80ac, 0x80aa, 0x80b1, 0x80ae, 0x80b0, 0x80ab, 0x80aa, 0x80b1, 0x80ab, 0x80af, 0x80ac}, {10, 10, 30, 25, 20}, 0}},
};

static const std::uint16_t npcSpecialMotionTransitions[][2] = {{0x80db, 0x80c0}, {0x80dc, 0x80c0}, {0x80da, 0x80c0}, {0x80c0, 0x80c0}, {0x80d8, 0x80bf},
    {0x80eb, 0x80be}, {0x80ea, 0x80bd}, {0x80e9, 0x80bc}, {0x9309, 0x9312}, {0x9305, 0x9311}, {0x9307, 0x9318}, {0x9302, 0x9318}, {0x9303, 0x9318},
    {0x9301, 0x9319}, {0x8074, 0x8074}, {0x8015, 0x8015}, {0x8072, 0x8072}, {0xe310, 0xe332}, {0, 0}};
static const shen_name npcSpecialMotionNames[] = {SHEN_NAME4('K', 'N', 'K', '_'), SHEN_NAME4('K', 'U', 'N', '_'), SHEN_NAME4('S', 'Y', 'E', '_'),
    SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('J', 'O', 'P', '_'), SHEN_NAME4('S', 'I', 'N', '_'), SHEN_NAME4('L', 'L', 'Y', '_'),
    SHEN_NAME4('K', 'E', 'K', '_'), SHEN_NAME4('S', 'A', 'I', '_'), 0};

static const NpcNamedMotionChoice npcNamedSpecialMotions[9] = {
    {{0xe0e6, 0x0, 0x0, 0x0, 0x0}, {100, 0, 0, 0, 0}, 0},
    {{0x9313, 0x9313, 0x9315, 0x9316, 0x9314}, {30, 30, 30, 25, 20}, 0},
    {{0x9603, 0x0, 0x0, 0x0, 0x0}, {100, 0, 0, 0, 0}, 0},
    {{0x8080, 0x8084, 0x8083, 0x0, 0x0}, {30, 30, 30, 0, 0}, 0},
    {{0x9809, 0x9808, 0x0, 0x0, 0x0}, {50, 50, 0, 0, 0}, 0},
    {{0x9503, 0x0, 0x0, 0x0, 0x0}, {100, 0, 0, 0, 0}, 0},
    {{0xe3b7, 0x0, 0x0, 0x0, 0x0}, {100, 0, 0, 0, 0}, 0},
    {{0x80aa, 0x80b1, 0x80ae, 0x0, 0x0}, {30, 30, 30, 0, 0}, 0},
    {{0x931a, 0x0, 0x0, 0x0, 0x0}, {100, 0, 0, 0, 0}, 0},
};
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t SelectNpcWeightedMotion(std::int32_t count, const std::uint8_t *weights) {
    std::int32_t total = 0;
    std::int32_t index;
    for (index = 0; index < count; ++index)
        total += weights[index];
    std::int32_t choice = static_cast<std::int32_t>(static_cast<float>(total) * dc::sdk::RandomFloat());
    for (index = 0; index < count; ++index) {
        choice -= weights[index];
        if (choice < 1)
            return index;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t SelectNpcSpecialMotion(NpcRouteLiveEntry *entry, std::int32_t age, std::int32_t sex, std::int32_t profile) {
    std::int32_t type;
    if (entry->node) {
        if (entry->motionWork && mtwkHasRegionTracks(entry->motionWork)) {
            const std::uint16_t current = mtwkGetAnimationId(entry->motionWork, LowerBody);
            std::uint16_t motion;
            for (std::int32_t index = 0; (motion = npcSpecialMotionTransitions[index][0]) != 0; ++index)
                if (motion == current)
                    return npcSpecialMotionTransitions[index][1];
            return 0;
        }
        type = GetCharacterImageSourceType(entry->node) / 32;
    } else
        type = 0;
    shen_name name;
    for (std::int32_t index = 0; (name = npcSpecialMotionNames[index]) != 0; ++index)
        if (name == entry->name) {
            const std::int32_t choice = SelectNpcWeightedMotion(2, npcNamedSpecialMotions[index].weights);
            return npcNamedSpecialMotions[index].motions[choice];
        }
    std::int32_t group;
    if (age < 13)
        group = 2;
    else
        group = age > 55 ? 4 : 0;
    if (sex)
        ++group;
    const NpcMotionChoice &choices = npcSpecialProfileMotions[group][profile];
    return choices.motions[type * 5 + SelectNpcWeightedMotion(2, choices.weights)];
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t SelectNpcIdleSpecialMotion(NpcRouteLiveEntry *entry, std::int32_t age, std::int32_t sex, std::int32_t profile) {
    std::int32_t type;
    if (entry->node) {
        if (entry->motionWork && mtwkHasRegionTracks(entry->motionWork)) {
            const std::uint16_t current = mtwkGetAnimationId(entry->motionWork, LowerBody);
            std::uint16_t motion;
            for (std::int32_t index = 0; (motion = npcSpecialMotionTransitions[index][0]) != 0; ++index)
                if (motion == current)
                    return npcSpecialMotionTransitions[index][1];
            return 0;
        }
        type = GetCharacterImageSourceType(entry->node) / 32;
    } else
        type = 0;
    shen_name name;
    for (std::int32_t index = 0; (name = npcSpecialMotionNames[index]) != 0; ++index)
        if (name == entry->name) {
            const std::int32_t choice = SelectNpcWeightedMotion(5, npcNamedSpecialMotions[index].weights);
            return npcNamedSpecialMotions[index].motions[choice];
        }
    std::int32_t group;
    if (age < 13)
        group = 2;
    else
        group = age > 55 ? 4 : 0;
    if (sex)
        ++group;
    const NpcMotionChoice &choices = npcSpecialProfileMotions[group][profile];
    return choices.motions[type * 5 + SelectNpcWeightedMotion(5, choices.weights)];
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::int32_t GetNpcProfileImageType(Character *character, std::int32_t age, std::int32_t sex, std::int32_t *type) {
    if (character) {
        const std::int32_t source = GetCharacterImageSourceType(character);
        *type = source / 32;
    } else
        *type = 0;
    std::int32_t group;
    if (age < 13)
        group = 2;
    else if (age > 55)
        group = 4;
    else
        group = 0;
    if (sex)
        ++group;
    if (*type > 2)
        group = -1;
    return group;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::int32_t SelectNpcLeaningProfileMotion(Character *character, std::int32_t age, std::int32_t sex, std::int32_t profile);

std::int32_t SelectNpcProfileMotion(Character *character, std::int32_t age, std::int32_t sex, std::int32_t profile) {
    std::int32_t type;
    const std::int32_t group = GetNpcProfileImageType(character, age, sex, &type);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    return group == -1 ? 0x8028 : npcSeatedMotions[group][profile][type];
#else
    return group == -1 ? 0x8023 : npcSeatedMotions[group][profile][type];
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::int32_t SelectNpcLeaningProfileMotion(Character *character, std::int32_t age, std::int32_t sex, std::int32_t profile) {
    std::int32_t type;
    const std::int32_t group = GetNpcProfileImageType(character, age, sex, &type);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    return group == -1 ? 0x8034 : npcLeaningMotions[group][profile][type];
#else
    return group == -1 ? 0x802d : npcLeaningMotions[group][profile][type];
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::int32_t SelectNpcRecliningProfileMotion(Character *character, std::int32_t age, std::int32_t sex, std::int32_t profile) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    static const std::uint16_t motions[6][3][3] = {0xe38b, 0xe38b, 0xe38b, 0xe38a, 0xe38c, 0xe38c, 0xe38a, 0xe38a, 0xe38a, 0xe388, 0xe388, 0xe388, 0xe244,
        0xe244, 0xe244, 0xe387, 0xe387, 0xe387, 0xe249, 0xe249, 0xe249, 0xe38a, 0xe38a, 0xe38a, 0xe249, 0xe249, 0xe249, 0xe249, 0xe249, 0xe249, 0xe249, 0xe249,
        0xe249, 0xe387, 0xe387, 0xe387, 0xe24a, 0xe24a, 0xe24a, 0xe38a, 0xe38a, 0xe38a, 0xe389, 0xe389, 0xe389, 0xe24a, 0xe24a, 0xe24a, 0xe387, 0xe387, 0xe387,
        0xe389, 0xe389, 0xe389};
#else
    static const std::uint16_t motions[6][3][3] = {0xe37a, 0xe37a, 0xe37a, 0xe379, 0xe37b, 0xe37b, 0xe379, 0xe379, 0xe379, 0xe377, 0xe377, 0xe377, 0xe244,
        0xe244, 0xe244, 0xe376, 0xe376, 0xe376, 0xe249, 0xe249, 0xe249, 0xe379, 0xe379, 0xe379, 0xe249, 0xe249, 0xe249, 0xe249, 0xe249, 0xe249, 0xe249, 0xe249,
        0xe249, 0xe376, 0xe376, 0xe376, 0xe24a, 0xe24a, 0xe24a, 0xe379, 0xe379, 0xe379, 0xe378, 0xe378, 0xe378, 0xe24a, 0xe24a, 0xe24a, 0xe376, 0xe376, 0xe376,
        0xe378, 0xe378, 0xe378};
#endif
    std::int32_t type;
    const std::int32_t group = GetNpcProfileImageType(character, age, sex, &type);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    return group == -1 ? 0xe38a : motions[group][profile][type];
#else
    return group == -1 ? 0xe379 : motions[group][profile][type];
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
std::int32_t SetNpcStreamLifecycleState(NpcRouteLiveEntry *entry, std::int32_t mode) {
    std::int32_t result = 1;
    if (entry->loadHumanResult < 0)
        entry->loadHumanResult = 8;
    if (entry->flags & 8U)
        return 2;
    if (entry->flags & 0x200U)
        return 3;
    if (!(entry->flags & 7U))
        return 4;
    switch (mode) {
    case 0:
        ReleaseNpcRouteStream(entry);
        break;
    case 1:
        if (entry->flags & 1U)
            ReleaseNpcRouteStream(entry);
        else
            result = 0;
        if (entry->flags & 2U)
            BeginNpcRouteStreamOut(entry, 0);
        if (entry->flags & 4U)
            UpdateNpcStreamFade(entry);
        break;
    case 2:
        if (entry->flags & 1U)
            ReleaseNpcRouteStream(entry);
        break;
    }
    return result;
}

std::uint32_t npcColdResetMode = 1;

std::int32_t ResetNpcColdStreams() {
    if (IsNpcRegistryTaskActive()) {
        ReleaseNpcTransitionHumanPackages();
        NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
        for (std::int32_t index = 0; index < npcAuthoredEntryCount; ++index, ++entry)
            if (IsNpcGloballyBlocked(entry))
                SetNpcStreamLifecycleState(entry, 1);
    }
    return 1;
}


std::int32_t ResetAllNpcRouteStates() {
    if (IsNpcRegistryTaskActive()) {
#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        ReleaseLoadedNpcTransitionPackages();
#else
        ReleaseNpcTransitionHumanPackages();
#endif
        NpcRouteLiveEntry *entry = reinterpret_cast<NpcRouteLiveEntry *>(npcEntryStorage);
        for (std::int32_t index = 0; index < npcAuthoredEntryCount; ++index, ++entry)
            SetNpcStreamLifecycleState(entry, 2);
    }
    return 1;
}

std::int32_t RegisterNpcFlags(shen_name name, std::uint32_t flags, std::int32_t operation) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return 0;
    switch (operation) {
    case 0: entry->flags &= ~flags; break;
    case 1: entry->flags |= flags; break;
    case 2:
        if (!(entry->flags & flags))
            return 0;
        return 1;
    }
    return 1;
}

void StopNpcFollowingMotionForEvent(shen_name name) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry || *reinterpret_cast<const std::uint32_t *>(entry->scriptRecord) == SHEN_NAME4('M', 'O', 'V', 'E'))
        return;
    if (entry->flags & 8U) {
        npcPoolTarget += entry->streamCost;
        entry->flags &= 0xbffffff7U;
        entry->controlFlags &= ~2U;
        if (entry->node)
            SelectCharacterFacialNode(entry->node, 0);
    }
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
std::int32_t FindNpcAreaPointByName(shen_name name, std::int32_t mode);

std::int32_t npcStartPlayEntityAtPos(shen_name name, shen_name pointName, const Vector3 *position, std::int32_t yaw) {
    NpcRouteLiveEntry *const entry = FindNpcRouteEntry(name);
    if (!entry)
        return 0;
    if (pointName) {
        const std::int32_t point = FindNpcAreaPointByName(pointName, 0);
        if (point < 0)
            return 0;
        entry->currentAreaPoint = static_cast<std::int16_t>(point);
    }
    entry->rotation.y = yaw;
    entry->scheduleProgress = 3;
    entry->liveState = 0;
    ResetNpcEntryToAreaPoint(entry);
    FindNpcIntersectionInScene(entry->localPosition, entry->packedMoveFlags);
    entry->worldPosition = entry->localPosition;
    entry->worldPosition.x += npcRouteOrigin.x;
    entry->worldPosition.z += npcRouteOrigin.z;
    if ((&entry->stateContext)->flags & 1U)
        StopNpcScriptRoute(&entry->stateContext, shen_name(), yaw);
    if (!pointName) {
        if (position)
            entry->localPosition = *position;
        else
            entry->localPosition.x = entry->localPosition.y = entry->localPosition.z = 0.0f;
        entry->worldPosition = entry->localPosition;
        entry->worldPosition.x += npcRouteOrigin.x;
        entry->worldPosition.z += npcRouteOrigin.z;
    }
    if (entry->node) {
        mtwkCopyTransition(entry->motionWork, 0, 0, 1, 0);
        SetCharacterWorldPosition(entry->node, &entry->localPosition);
        charaSetWorldRot(entry->node, entry->rotation);
        mtwkSetRegionFlag(entry->motionWork, 0x47, 0, LowerBody);
        mtwkSetExtraFlag(entry->motionWork, 14, 0);
        mtwkRequestMotion(entry->motionWork,
            entry->currentMotionId = SelectNpcProfileMotion(entry->node, static_cast<std::int8_t>(entry->scriptRecord[5]),
                static_cast<std::int8_t>(entry->scriptRecord[4]), static_cast<std::int8_t>(entry->scriptRecord[8])),
            LowerBody);
    }
    return 1;
}

#endif

} // namespace s2
} // namespace shenmue

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if !SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
extern "C" std::int32_t __attribute__((renesas)) shenmue_s2_event_npcStreamOrLoadHuman(std::uint32_t name) {
    return shenmue::s2::EV_npcStreamOrLoadHuman(shenmue::shen_name(name));
}
extern "C" std::int32_t __attribute__((renesas)) shenmue_s2_event_ReleaseNpcForRouteReloadAndStoreCount(std::uint32_t name) {
    return shenmue::s2::ReleaseNpcForRouteReloadAndStoreCount(shenmue::shen_name(name));
}
#endif

#undef SHENMUE_NPC_NULL
#undef SHENMUE_NPC_NOEXCEPT
#undef SHENMUE_NPC_SIGNED
#else
#endif
