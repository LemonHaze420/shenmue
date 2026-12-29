#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define AREA0056 SHEN_NAME4('0', '0', '5', '6')
#define AUTHOR056A SHEN_NAME4('0', '5', '6', 'A')
#define AUTHOR056B SHEN_NAME4('0', '5', '6', 'B')
#define AUTHOR056C SHEN_NAME4('0', '5', '6', 'C')
typedef struct E0056TaskParameter {
    HLibTask *self;
    int selection;
    short state, reserved0a;
} E0056TaskParameter;
typedef struct E0056LoopParameter {
    E0056TaskParameter *parent;
    short frame, reserved06;
} E0056LoopParameter;
static shen_name characters[] = {SHEN_NAME4('C', 'L', 'J', '_'), SHEN_NAME4('S', 'A', 'M', '_'), SHEN_NAME4('L', 'L', 'Y', '_'), INVALID_CHARACTER};
void E0056MainCallback(void *data);
void QueueE0056Loop(E0056TaskParameter *parent);
void E0056LoopCallback(void *data);
void ConfigureE0056Environment(void);
void CleanupE0056(E0056TaskParameter *parent);
void SetupE0056Characters(void);
void RestoreE0056Characters(void);
void PrepareE0056Character(shen_name);
void RestoreE0056Character(shen_name);
void HideE0056Prop(shen_name);
void ShowE0056Prop(shen_name);
void E0056Main(unsigned int *argument) __attribute__((section(".text.entry")));
#else
#include "s2/areas/area_0056.hpp"
#include "s2/pak.hpp"
#include "s2/author.hpp"
#include "s2/author_viewer_event.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/event_queued.hpp"
#include "s2/camera.hpp"
#include "s2/input.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/weather.hpp"
#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
void E0056Main(std::uintptr_t argument);
void E0056MainCallback(void *data);
void QueueE0056Loop(E0056TaskParameter *parent);
void E0056LoopCallback(void *data);
void CleanupE0056(E0056TaskParameter *parent);
void SetupE0056Characters();
void RestoreE0056Characters();

void E0056MainCallback(void *data);
void E0056LoopCallback(void *data);
// @verified - p
void E0056Init() {}

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void E0056Main(unsigned int *argument)
#else
void E0056Main(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    E0056TaskParameter *parent;
#endif
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    task = FTBL.HLib_EnqueueTaskWithParameter(E0056MainCallback, 4, 11, sizeof(E0056TaskParameter), TASK_EVNT);
    parent = FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0056MainCallback, 4, 0x0b, 0x10, AREA_AUTHOR_TASK);
    E0056TaskParameter *const parent = static_cast<E0056TaskParameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
#if !defined(SHENMUE_EVENT_OVERLAY)
    parent->selection = g_currentMap.name == AREA_0056_AREA.name ? (g_entryPoint > 2 ? 0 : g_entryPoint) : *reinterpret_cast<const std::uint32_t *>(argument);
#endif
    parent->state = 1;
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap == AREA0056)
        parent->selection = (unsigned int)g_entryPoint > 2 ? 0 : g_entryPoint;
    else
        parent->selection = *argument;
    FTBL.EV_SetPlayerFlag(12, 0x8b4, 1);
    ConfigureE0056Environment();
    Queue_EVT_UTL_LoadNPCChara_3(characters, parent->self);
#else
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 0x8b4, 1);
    FTBL.EV_SetNewSceneIndex();
    if (g_currentMap.name == AREA_0056_AREA.name) {
        DateTime time;
        shenGetCurrentDateTime(time);
        if (time.hour < 19) {
            EV_ReinitLights(1);
            EV_SetLightFlagForIndex(0, 2);
            EV_SetIndexForLightEntry(0, 1);
        } else {
            EV_lightLoad(AREA_0056_LIGHT);
            FTBL.PushGlobalLightingProgram();
        }
    }
    FTBL.EV_LoadCutsceneFromCurrentScene("0056A000");
    FTBL.EV_FreeAuthorPak(1, "0056");
    Queue_EVT_UTL_LoadNPCChara_3(AREA_0056_CHARACTERS, parent->self);
#endif
}
// @verified - p
void E0056MainCallback(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0056TaskParameter *parent = data;
    switch (parent->state) {
    case 1:
#else
    E0056TaskParameter *const parent = static_cast<E0056TaskParameter *>(data);
    if (parent->state == 1)
#endif
        QueueE0056Loop(parent);
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    case 3:
#else
    else if (parent->state == 3)
#endif
        CleanupE0056(parent);
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    }
#endif
}
// @verified - p
void QueueE0056Loop(E0056TaskParameter *parent)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    shen_name authors[] = {AUTHOR056A, AUTHOR056B, AUTHOR056C};
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(E0056LoopCallback, 4, 11, sizeof(E0056LoopParameter), TASK_EVNT);
    E0056LoopParameter *child = FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0056LoopCallback, 4, 0x0b, 0x10, AREA_AUTHOR_TASK);
    E0056LoopParameter *const child = static_cast<E0056LoopParameter *>(HLib::GetTaskParameter(task));
#endif
    child->parent = parent;
    child->frame = 0;
#if defined(SHENMUE_EVENT_OVERLAY)
    if (parent->selection)
        FTBL.EV_LoadAudio("0056A000", 1);
    else
        FTBL.EV_LoadAudio("0056A000", 0);
#else
    FTBL.EV_LoadAudio("0056A000", parent->selection != 0);
#endif
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_spmBeginSampleExecute(0);
    SetupE0056Characters();
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_authSceneCtrl(authors[parent->selection]);
#else
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(AREA_0056_AUTHORS[parent->selection].name));
#endif
    parent->state = 2;
}
// @verified - p
void E0056LoopCallback(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0056LoopParameter *child = data;
    if (!FTBL.EV_authSceneCtrl(-1)) {
        if (child->parent->selection == 0) {
            if (FTBL.GetPlayerStat(2) >= 500) {
                FTBL.EV_stepSetFlags(120, 1);
                child->parent->selection = 1;
                FTBL.EV_authSceneCtrl(AUTHOR056B);
                FTBL.EV_LoadAudio("0056A000", 1);
            } else {
                FTBL.EV_stepSetFlags(120, 0);
                child->parent->state = 3;
                FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                FTBL.HLib_SetupTimedTask(child->parent->self, 30);
                FTBL.HLib_DestroyCurrentTask();
            }
        } else {
            RestoreE0056Characters();
            FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
            child->parent->state = 3;
            FTBL.HLib_DestroyCurrentTask();
        }
#else
    E0056LoopParameter *const child = static_cast<E0056LoopParameter *>(data);
    E0056TaskParameter *const parent = child->parent;
    if (FTBL.EV_authSceneCtrl(-1))
        return;
    if (parent->selection != 0) {
        RestoreE0056Characters();
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        parent->state = 3;
    } else if (static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)) >= 500) {
        EV_stepSetFlags(1, 120);
        parent->selection = 1;
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(AREA_0056_AUTHORS[1].name));
        FTBL.EV_LoadAudio("0056A000", 1);
        return;
    } else {
        EV_stepSetFlags(0, 120);
        parent->state = 3;
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        HLib::SetupTimedTask(parent->self, 30);
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_DestroyCurrentTask();
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void ConfigureE0056Environment(void) {
    FTBL.EV_SetNewSceneIndex();
    if (g_currentMap == AREA0056) {
        EventDateTime now;
        FTBL.GetCurrentDateTime((DateTime *)&now);
        if (now.hour >= 19) {
            FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
            FTBL.PushGlobalLightingProgram();
        } else {
            FTBL.ReinitializeLights(1);
            FTBL.SetLightFlagForIndex(0, 2);
            FTBL.SetLightEntryIndex(0, 1);
        }
    }
    FTBL.EV_LoadCutsceneFromCurrentScene("0056A000");
    FTBL.EV_FreeAuthorPak(1, "0056");
}
#endif
// @verified - p
void CleanupE0056(E0056TaskParameter *parent)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EVT_UTL_FreeNPCChara(characters);
#else
    using enum CameraState;
    for (const shen_name *character = AREA_0056_CHARACTERS; character->name != AREA_AUTHOR_INVALID.name; ++character)
        if (ctrlGetScenarioChara(*character)) {
            EV_npcLockUnlock(*character);
            EV_npcFree(*character);
        }
#endif
    FTBL.EV_NPC_NewLoadSw_0(1);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_SetPlayerFlag(12, 0x8b4, 0);
#else
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 0x8b4, 0);
#endif
    FTBL.EV_FreeAuthorPak(0, "0056");
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0056A", 0, 0);
    FTBL.HLib_DestroyTask(parent->self);
    if (g_currentMap == AREA0056)
        FTBL.EV_scenQueueLoad(g_actNumber, AREA0056, g_entryPoint);
    else
        switch (parent->selection) {
        case 0:
            FTBL.LoadCutsceneAndSoundProgramForArea();
            EVT_AT_SetPos(RYO_CHARACTER, INVALID_CHARACTER, 289.78f, 95.3f, 590.3f, 0);
            EVT_AT_SetAng(RYO_CHARACTER, INVALID_CHARACTER, 0, 2, 0, 0);
            FTBL.camCtrlSetFovTransitionTo(1);
            FTBL.camCtrlSetState(0);
            FTBL.SetPlayerControlEnabled(1);
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            FTBL.EV_spmBeginSampleExecute(0);
            break;
        case 1:
        case 2:
            FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('A', 'R', 'K', 'Q'), 0);
            break;
        }
#else
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("0056A"), 0);
    EV_CleanupMapControlTask();
    HLib::DestroyTask(parent->self);
    if (g_currentMap.name == AREA_0056_AREA.name)
        EV_scenQueueLoad(g_actNumber, AREA_0056_AREA, g_entryPoint);
    else if (parent->selection == 1 || parent->selection == 2)
        EV_scenQueueLoad(g_actNumber, AREA_0056_ARKQ, 0);
    else if (parent->selection == 0) {
        sbtLoadProgram();
        EVT_AT_SetPos(AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, Vector3{289.78f, 95.3f, 590.3f}, 0);
        EventSetRawAngle angle{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, Vector3i{0, 364, 0}, 0};
        EVT_AT_SetAng_Callback(&angle);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_spmBeginSampleExecute(0);
    }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupE0056Characters(void)
#else
void SetupE0056Characters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    PrepareE0056Character(RYO_CHARACTER);
    HideE0056Prop(SHEN_NAME4('a', '3', '5', '8'));
    HideE0056Prop(SHEN_NAME4('a', '1', '1', '8'));
    for (i = 0; characters[i] != INVALID_CHARACTER; i++)
        PrepareE0056Character(characters[i]);
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, false);
    EV_SetCharacterAlphaEnabled(AREA_0056_A358, false);
    EV_SetCharacterAlphaEnabled(AREA_0056_A118, false);
    for (const shen_name *character = AREA_0056_CHARACTERS; character->name != AREA_AUTHOR_INVALID.name; ++character) {
        mtwkSetExtraFlag(scenFindMotionwork(*character), 6, 2);
        EV_SetCharacterAlphaEnabled(*character, false);
    }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreE0056Characters(void)
#else
void RestoreE0056Characters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    RestoreE0056Character(RYO_CHARACTER);
    ShowE0056Prop(SHEN_NAME4('a', '3', '5', '8'));
    ShowE0056Prop(SHEN_NAME4('a', '1', '1', '8'));
    for (i = 0; characters[i] != INVALID_CHARACTER; i++)
        RestoreE0056Character(characters[i]);
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 0);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, true);
    EV_SetCharacterAlphaEnabled(AREA_0056_A358, true);
    EV_SetCharacterAlphaEnabled(AREA_0056_A118, true);
    for (const shen_name *character = AREA_0056_CHARACTERS; character->name != AREA_AUTHOR_INVALID.name; ++character) {
        mtwkSetExtraFlag(scenFindMotionwork(*character), 6, 0);
        EV_SetCharacterAlphaEnabled(*character, true);
    }
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareE0056Character(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreE0056Character(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void HideE0056Prop(shen_name name) {
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void ShowE0056Prop(shen_name name) {
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
const ScriptAreaDefinition area0056ScriptDefinition{.areaId = AREA_0056_AREA, .field04 = 0, .init = E0056Init, .main = E0056Main};
} // namespace shenmue::s2::areas

#endif
