#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/common/et_darts.h"
#include "s2/areas/common/et_npc_load.h"
#include "s2/areas/area_jukebox.hpp"

ConditionalNpcLoadEntry areaARA0DartsNpcLoads[3] = {
    {SHEN_NAME4('J', 'O', 'N', '_'), {10000.0f, 0.0f, 0.0f}, 0, 0xf002, -1, AreConditionalNpcLoadsPending},
    {SHEN_NAME4('F', 'C', 'J', '_'), {10000.0f, 0.0f, 0.0f}, 0, 0xf002, -1, AreConditionalNpcLoadsPending},
    {0xffffffffU},
};
EventDartsPlacement dartsPlacements[3] = {
    {0, {0, 49152, 0}, {249.6f, 100.275f, 415.0f}, SHEN_NAME4('D', 'A', 'R', '1'), SHEN_NAME4('D', 'A', 'R', '2')},
    {1, {0, 49152, 0}, {249.6f, 100.275f, 416.0f}, SHEN_NAME4('D', 'A', 'R', '2'), SHEN_NAME4('D', 'A', 'R', '2')},
    {1, {0, 49152, 0}, {249.6f, 100.275f, 415.0f}, SHEN_NAME4('D', 'A', 'R', '1'), SHEN_NAME4('D', 'A', 'R', '1')},
};
EventDartsEnemy primaryEnemy = {SHEN_NAME4('J', 'O', 'N', '_'), 3, 0, 0};
EventDartsEnemy alternateEnemy = {SHEN_NAME4('F', 'C', 'J', '_'), 0, 0, 0};

enum { disableAreaWeatherMask = 0x780, disableGlobalLightingMask = 12, ARA0_DEFAULT_LIGHT = LIGHT_DEFAULT_DEFINITION };
void AreaCleanup(int afternoon);
void ARA0LoadAudio(int afternoon);
void ARA0PostUpdateCallback(void *taskData);
#else
#include "s2/areas/area_ara0.hpp"
#include "s2/areas/area_jukebox.hpp"
#include "s2/lighting.hpp"

#include "s2/event_runtime.hpp"
#include "s2/field_collision.hpp"
#include "s2/hlib.hpp"
#include "s2/map_control.hpp"
#include "s2/sound_program.hpp"

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {

constexpr std::int32_t nightTimeFlag = 0xff;
constexpr std::int32_t disableAreaWeatherMask = 0x780;
constexpr std::int32_t disableGlobalLightingMask = 0x0c;
constexpr std::int32_t specialEnemyDartsFlag = 0x395;
constexpr std::int32_t storyEnemyDartsFlag = 0x33c;
constexpr std::int16_t audioSuppressedPlayerFlag = 1015;
constexpr EventDartsEnemy primaryEnemy{SHEN_NAME(JON_), 3, 0, 0};
constexpr EventDartsEnemy alternateEnemy{SHEN_NAME(FCJ_), 0, 0, 0};
constexpr EventDartsPlacement dartsPlacements[]{
    {0, {0, 49152, 0}, {249.60000610351562f, 100.2750015258789f, 415.0f}, SHEN_NAME(DAR1), SHEN_NAME(DAR2)},
    {1, {0, 49152, 0}, {249.60000610351562f, 100.2750015258789f, 416.0f}, SHEN_NAME(DAR2), SHEN_NAME(DAR2)},
    {1, {0, 49152, 0}, {249.60000610351562f, 100.2750015258789f, 415.0f}, SHEN_NAME(DAR1), SHEN_NAME(DAR1)},
};

void ARA0PostUpdateCallback(void *) {
}

} // namespace

void AreaARA0Init() {
}

#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int startParameters) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    EventDateTime dateTime;
#endif
    FTBL.HLib_EnqueueTaskWithoutParameter(ARA0PostUpdateCallback, 4, 11, TASK_EVNT);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.GetCurrentDateTime((DateTime *)&dateTime);
    if ((unsigned char)(dateTime.hour - 19) <= 5)
#else
    if (FTBL.EV_GetShenmueFlag(255))
#endif
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
void AreaARA0Main(std::uint32_t) {
    HLib::EnqueueTaskWithoutParameter(ARA0PostUpdateCallback, 4, 0x0b, static_cast<std::int32_t>(ARA0_EVENT_TASK.name));

    if (EV_GetShenmueFlag(nightTimeFlag)) {
        EV_SetObjectFlagByIndex(2, 0);
        EV_SetObjectFlagByIndex(3, 1);
    } else {
        EV_SetObjectFlagByIndex(2, 1);
        EV_SetObjectFlagByIndex(3, 0);
    }

    EV_LoadCutsceneFromCurrentScene("ARA0");
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, audioSuppressedPlayerFlag)) {
        EV_LoadAudio("ARA0_000", 0);
    }

#endif
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_SetWeatherInstruction(disableAreaWeatherMask, 0);
    FTBL.EV_SetWeatherInstruction(disableGlobalLightingMask, 0);
    FTBL.AssignLightParams(1, 1);
    FTBL.EV_lightLoad(ARA0_DEFAULT_LIGHT);
    FTBL.AssignLightProgram(0);
    FTBL.SetupLightConfig();
    (void)FTBL.CheckIsArgEquZero(1, 1);
#else
    EV_SetWeatherInstruction(disableAreaWeatherMask, 0);
    EV_SetWeatherInstruction(disableGlobalLightingMask, 0);
    EV_AssignLightParams(1, 1);
    EV_lightLoad(ARA0_DEFAULT_LIGHT);
    AssignLightProgram(0);
    SetupLightConfig();
    (void)CheckIsArgEquZero(1);
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_EnqueueTaskWithoutParameter(EVT_JB_InitWk_Callback, 5, 11, TASK_EVNT);
#else
    HLib::EnqueueTaskWithoutParameter(EVT_JB_InitWk_Callback, 5, 0x0b, static_cast<std::int32_t>(ARA0_EVENT_TASK.name));
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(0x395)) {
        EVT_SetEnemyDarts(dartsPlacements, &primaryEnemy, 0);
        EVT_DartsEasySingle(dartsPlacements + 1, 1);
        QueueConditionalNpcLoads(areaARA0DartsNpcLoads);
    } else if (FTBL.EV_GetShenmueFlag(0x33c)) {
        EVT_SetEnemyDarts(dartsPlacements, &alternateEnemy, 0);
        EVT_DartsEasySingle(dartsPlacements + 1, 1);
        QueueConditionalNpcLoads(areaARA0DartsNpcLoads);
    } else {
        EVT_DartsEasySingle(dartsPlacements + 1, 2);
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('D', 'A', 'R', 'T'), 0);
    }
#else
    if (EV_GetShenmueFlag(specialEnemyDartsFlag)) {
        EVT_SetEnemyDarts(dartsPlacements, &primaryEnemy);
        EVT_DartsEasySingle(1, dartsPlacements + 1);
        QueueConditionalNpcLoads(areaARA0DartsNpcLoads);
        return;
    }
    if (EV_GetShenmueFlag(storyEnemyDartsFlag)) {
        EVT_SetEnemyDarts(dartsPlacements, &alternateEnemy);
        EVT_DartsEasySingle(1, dartsPlacements + 1);
        QueueConditionalNpcLoads(areaARA0DartsNpcLoads);
        return;
    }

    EVT_DartsEasySingle(2, dartsPlacements + 1);
    ToggleFlagOnFieldEntity(ARA0_DARTS_ENTITY, 0);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon) {
#else
void AreaARA0Cleanup(std::int32_t afternoon, std::uint32_t) {
#endif

    if (afternoon) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.SetObjectFlagByIndex(2, 0);
        FTBL.SetObjectFlagByIndex(3, 1);
#else
        EV_SetObjectFlagByIndex(2, 0);
        EV_SetObjectFlagByIndex(3, 1);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.SetObjectFlagByIndex(2, 1);
        FTBL.SetObjectFlagByIndex(3, 0);
#else
        EV_SetObjectFlagByIndex(2, 1);
        EV_SetObjectFlagByIndex(3, 0);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    ARA0LoadAudio(afternoon);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void ARA0LoadAudio(int night) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_LoadCutsceneFromCurrentScene("ARA0");
    if (!FTBL.EV_GetPlayerFlag(11, 1015))
        FTBL.EV_LoadAudio("ARA0_000", 0);
#endif
}
void ARA0PostUpdateCallback(void *taskData) {
}
#else
const GameplayAreaDefinition areaARA0GameplayDefinition{SHEN_NAME(ARA0), 0, AreaARA0Init, AreaARA0Main, AreaARA0Cleanup};

} // namespace shenmue::s2::areas
#endif
