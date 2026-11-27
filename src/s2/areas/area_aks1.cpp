#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/common/et_darts.h"
#include "s2/areas/common/et_npc_load.h"
ConditionalNpcLoadEntry areaAKS1DartsNpcLoads[2] = {
    {SHEN_NAME4('H', 'C', 'Y', '_'), {10000.0f, 0.0f, 0.0f}, 0, 0xf002, -1, AreConditionalNpcLoadsPending}, {0xffffffffU}};
EventDartsPlacement dartsPlacements[3] = {{0, {0, 32768, 0}, {276.8f, 106.3f, 269.8f}, SHEN_NAME4('D', 'A', 'R', '1'), SHEN_NAME4('D', 'A', 'R', '2')},
    {1, {0, 32768, 0}, {275.8f, 106.3f, 269.8f}, SHEN_NAME4('D', 'A', 'R', '2'), SHEN_NAME4('D', 'A', 'R', '2')},
    {1, {0, 32768, 0}, {276.8f, 106.3f, 269.8f}, SHEN_NAME4('D', 'A', 'R', '1'), SHEN_NAME4('D', 'A', 'R', '1')}};
EventDartsEnemy enemy = {SHEN_NAME4('H', 'C', 'Y', '_'), 1, 0, 0};
#include "s2/areas/area_entities.hpp"
#include "s2/areas/area_jukebox.hpp"
enum { defaultLight = LIGHT_DEFAULT_DEFINITION };
void AreaCleanup(int afternoon);
void AKS1LoadAudio(int afternoon);
#else
#include "s2/areas/area_aks1.hpp"
#include "s2/areas/area_entities.hpp"
#include "s2/areas/area_jukebox.hpp"
#include "s2/help.hpp"
#include "s2/map_control.hpp"
#include "s2/lighting.hpp"
#include "s2/field_collision.hpp"

#include "s2/event_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/sound_program.hpp"

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {

constexpr std::int32_t nightTimeFlag = 0xff;
constexpr std::int32_t enemyDartsFlag = 0x397;
constexpr std::int16_t audioSuppressedPlayerFlag = 1015;
constexpr shen_name defaultLight{SHEN_NAME(0000)};
constexpr shen_name dartsEntity{SHEN_NAME(DART)};
constexpr std::int32_t eventTaskToken = static_cast<std::int32_t>(SHEN_NAME(EVNT));
constexpr EventDartsEnemy enemy{SHEN_NAME(HCY_), 1, 0, 0};
constexpr EventDartsPlacement dartsPlacements[]{
    {0, {0, 32768, 0}, {276.79998779296875f, 106.30000305175781f, 269.79998779296875f}, SHEN_NAME(DAR1), SHEN_NAME(DAR2)},
    {1, {0, 32768, 0}, {275.79998779296875f, 106.30000305175781f, 269.79998779296875f}, SHEN_NAME(DAR2), SHEN_NAME(DAR2)},
    {1, {0, 32768, 0}, {276.79998779296875f, 106.30000305175781f, 269.79998779296875f}, SHEN_NAME(DAR1), SHEN_NAME(DAR1)},
};

} // namespace

void AreaAKS1Init() {
}

#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int startParameters) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    EventDateTime dateTime;
    FTBL.GetCurrentDateTime((DateTime *)&dateTime);
    if ((unsigned char)(dateTime.hour - 19) <= 5)
#else
    if (FTBL.EV_GetShenmueFlag(255))
#endif
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
void AreaAKS1Main(std::uint32_t) {
    if (EV_GetShenmueFlag(nightTimeFlag)) {
        EV_lightLoad(defaultLight);
        PushGlobalLightingProgram();
        (void)CheckIsArgEquZero(1);
        EV_SetObjectFlagByIndex(0, 0);
        EV_SetObjectFlagByIndex(1, 1);
        EV_LoadCutsceneFromCurrentScene("AKS1");
        if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, audioSuppressedPlayerFlag)) {
            EV_LoadAudio("AKS1_000", 1);
        }
    } else {
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
        EV_SetObjectFlagByIndex(0, 1);
        EV_SetObjectFlagByIndex(1, 0);
        EV_LoadCutsceneFromCurrentScene("AKS1");
        if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, audioSuppressedPlayerFlag)) {
            EV_LoadAudio("AKS1_000", 0);
        }
    }

#endif
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.BeginSecondarySampleExecution(0);
#else
    BeginSecondarySampleExecution(0);
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_EnqueueTaskWithoutParameter(EVT_JB_InitWk_Callback, 5, 11, TASK_EVNT);
#else
    HLib::EnqueueTaskWithoutParameter(EVT_JB_InitWk_Callback, 5, 0x0b, eventTaskToken);
#endif
    areaClearAreaEntities();
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(0x397)) {
        EVT_SetEnemyDarts(dartsPlacements, &enemy, 0);
        EVT_DartsEasySingle(dartsPlacements + 1, 1);
        QueueConditionalNpcLoads(areaAKS1DartsNpcLoads);
    } else {
        EVT_DartsEasySingle(dartsPlacements + 1, 2);
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('D', 'A', 'R', 'T'), 0);
    }
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
#else
    if (EV_GetShenmueFlag(enemyDartsFlag)) {
        EVT_SetEnemyDarts(dartsPlacements, &enemy);
        EVT_DartsEasySingle(1, dartsPlacements + 1);
        QueueConditionalNpcLoads(areaAKS1DartsNpcLoads);
        EV_EventSetUpHelpIcon_0(0, 0);
        return;
    }

    EVT_DartsEasySingle(2, dartsPlacements + 1);
    ToggleFlagOnFieldEntity(dartsEntity, 0);
    EV_EventSetUpHelpIcon_0(0, 0);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon) {
#else
void AreaAKS1Cleanup(std::int32_t afternoon, std::uint32_t) {
#endif

    if (afternoon) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_lightLoad(defaultLight);
        FTBL.PushGlobalLightingProgram();
        (void)FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(0, 0);
        FTBL.SetObjectFlagByIndex(1, 1);
#else
        EV_lightLoad(defaultLight);
        PushGlobalLightingProgram();
        (void)CheckIsArgEquZero(1);
        EV_SetObjectFlagByIndex(0, 0);
        EV_SetObjectFlagByIndex(1, 1);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(0, 1);
        FTBL.SetObjectFlagByIndex(1, 0);
#else
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
        EV_SetObjectFlagByIndex(0, 1);
        EV_SetObjectFlagByIndex(1, 0);
#endif
    }

#if defined(SHENMUE_EVENT_OVERLAY)
    AKS1LoadAudio(afternoon);
#else
    EV_LoadCutsceneFromCurrentScene("AKS1");
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, audioSuppressedPlayerFlag)) {
        EV_LoadAudio("AKS1_000", afternoon ? 1 : 0);
    }
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void AKS1LoadAudio(int night) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_LoadCutsceneFromCurrentScene("AKS1");
    if (night) {
        if (!FTBL.EV_GetPlayerFlag(11, 1015))
            FTBL.EV_LoadAudio("AKS1_000", 1);
    } else if (!FTBL.EV_GetPlayerFlag(11, 1015))
        FTBL.EV_LoadAudio("AKS1_000", 0);
#else
    if (night)
        FTBL.EV_LoadAudio("AKS1_000", 1);
    else
        FTBL.EV_LoadAudio("AKS1_000", 0);
#endif
}
#else
const GameplayAreaDefinition areaAKS1GameplayDefinition{SHEN_NAME(AKS1), 0, AreaAKS1Init, AreaAKS1Main, AreaAKS1Cleanup};

} // namespace shenmue::s2::areas
#endif
