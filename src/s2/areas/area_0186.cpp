#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#include "s2/event_sleep_dc.h"
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define WON SHEN_NAME4('W', 'O', 'N', '_')
#define AREA SHEN_NAME4('0', '1', '8', '6')
#define AB00 SHEN_NAME4('A', 'B', '0', '0')
typedef struct AreaAuthorTaskParameter {
    HLibTask *self;
    void *motion;
    short selection, state;
} AreaAuthorTaskParameter;
typedef struct AreaAuthorLoopTaskParameter {
    AreaAuthorTaskParameter *parent;
} AreaAuthorLoopTaskParameter;
shen_name characters[] = {WON, -1};
void E0186MainCallback(void *data);
void QueueE0186Loop(AreaAuthorTaskParameter *parent);
void E0186LoopCallback(void *data);
void ConfigureE0186Environment(void);
void CleanupE0186(AreaAuthorTaskParameter *parent);
void SetupE0186Characters(void);
void RestoreE0186Characters(void);
void PrepareActor(shen_name name);
void RestoreActor(shen_name name);
void PrepareProp(shen_name name);
void RestoreProp(shen_name name);
#else
#include "s2/areas/area_0186.hpp"
#include "s2/character.hpp"

#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/event_queued.hpp"
#include "s2/flag.hpp"
#include "s2/help.hpp"
#include "s2/load_title.hpp"
#include "s2/pak.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include "s2/author_viewer_event.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/input.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_package.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/screen_film.hpp"

#include <bit>

#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
void E0186Main(std::uintptr_t);
void E0186MainCallback(void *taskData);
void QueueE0186Loop(AreaAuthorTaskParameter *parent);
void E0186LoopCallback(void *taskData);
void ConfigureE0186Environment();
void CleanupE0186(AreaAuthorTaskParameter *parent);
void SetupE0186Characters();
void RestoreE0186Characters();

void E0186MainCallback(void *taskData);
void E0186LoopCallback(void *taskData);

// @verified - p
void E0186Init() {}

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) E0186Main(void)
#else
void E0186Main(std::uintptr_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(E0186MainCallback, 4, 11, sizeof(AreaAuthorTaskParameter), TASK_EVNT);
    AreaAuthorTaskParameter *parent = (AreaAuthorTaskParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0186MainCallback, 4, 0x0b, 0x10, AREA_AUTHOR_TASK);
    AreaAuthorTaskParameter *const parent = static_cast<AreaAuthorTaskParameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
#if !defined(SHENMUE_EVENT_OVERLAY)
    parent->selection = g_currentMap.name == AREA_0186_AREA.name && g_entryPoint != 0;
#endif
    parent->state = 1;
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap == AREA)
        parent->selection = g_entryPoint != 0;
    else
        parent->selection = 0;
#endif
    ConfigureE0186Environment();
#if defined(SHENMUE_EVENT_OVERLAY)
    Queue_EVT_UTL_LoadNPCChara_3(characters, parent->self);
#else
    Queue_EVT_UTL_LoadNPCChara_3(AREA_0186_CHARACTERS, parent->self);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void E0186MainCallback(void *data)
#else
void E0186MainCallback(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    AreaAuthorTaskParameter *parent = (AreaAuthorTaskParameter *)data;
    switch (parent->state) {
    case 0:
#else
    AreaAuthorTaskParameter *const parent = static_cast<AreaAuthorTaskParameter *>(taskData);
    if (parent->state == 1)
        QueueE0186Loop(parent);
    else if (parent->state == 3)
        CleanupE0186(parent);
    else if (parent->state == 4) {
        parent->state = 1;
        if (EV_GetShenmueFlag(0x43f) != 0) {
            EV_stepSetFlags(0, 0x43f);
            EV_EventSetUpHelpIcon_0(0x20, 0);
            SetHelpIconState();
        }
    } else if (parent->state == 0) {
#endif
        parent->state = 4;
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.HLib_SetupTimedTask(parent->self, 40);
        FTBL.ST_LoadTitleFade();
        break;
    case 4:
        parent->state = 1;
        if (FTBL.EV_GetShenmueFlag(0x43f)) {
            FTBL.EV_stepSetFlags(0x43f, 0);
            FTBL.EV_EventSetUpHelpIcon_0(0x20, 0);
            FTBL.SetHelpIconState();
        }
        break;
    case 1:
        QueueE0186Loop(parent);
        break;
    case 2:
        break;
    case 3:
        CleanupE0186(parent);
        break;
#else
        HLib::SetupTimedTask(parent->self, 40);
        ST_LoadTitleFade();
#endif
    }
}
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueE0186Loop(AreaAuthorTaskParameter *parent)
#else
void QueueE0186Loop(AreaAuthorTaskParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(E0186LoopCallback, 4, 11, sizeof(AreaAuthorLoopTaskParameter), TASK_EVNT);
    AreaAuthorLoopTaskParameter *child = (AreaAuthorLoopTaskParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0186LoopCallback, 4, 0x0b, 0x8, AREA_AUTHOR_TASK);
    AreaAuthorLoopTaskParameter *const child = static_cast<AreaAuthorLoopTaskParameter *>(HLib::GetTaskParameter(task));
#endif
    child->parent = parent;
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
#if defined(SHENMUE_EVENT_OVERLAY)
    if (parent->selection == 0) {
#else
    AuthSceneCtrl author;
    if (parent->selection != 0) {
        EV_SetObjectFlagByIndex(11, 0);
        EV_SetObjectFlagByIndex(10, 1);
        DisableScenarioCharacterDisplay(AREA_0186_A126);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        SetMapModelDataDefaultVertexShader();
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
        author = static_cast<AuthSceneCtrl>(AREA_0186_SECOND_AUTHOR.name);
    } else {
#endif
        SetupE0186Characters();
        FTBL.EV_spmBeginSampleExecute(0);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_authSceneCtrl(SHEN_NAME4('1', '8', '6', 'A'));
    } else {
        FTBL.SetObjectFlagByIndex(11, 0);
        FTBL.SetObjectFlagByIndex(10, 1);
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '1', '2', '6'));
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.SetMapModelDataDefaultVertexShader();
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.EV_authSceneCtrl(SHEN_NAME4('1', '8', '6', 'B'));
#else
        author = static_cast<AuthSceneCtrl>(AREA_0186_FIRST_AUTHOR.name);
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    EV_authSceneCtrl(author);
#endif
    FTBL.EV_spmBeginSampleExecute(0);
    parent->state = 2;
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void E0186LoopCallback(void *data)
#else
void E0186LoopCallback(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    AreaAuthorLoopTaskParameter *child = (AreaAuthorLoopTaskParameter *)data;
    if (FTBL.GetNpcNewLoadState() == 1) {
#else
    if (GetNpcNewLoadState() == 1) {
#endif
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.EV_ResetFreeTalkFlags();
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.plymIsSearchBlocked())
#else
    if (plymIsSearchBlocked())
#endif
        FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    if (!FTBL.EV_authSceneCtrl(-1)) {
        if (child->parent->selection == 0) {
            child->parent->state = 0;
            child->parent->selection++;
            AdvanceSleepToMorning();
            FTBL.Queue_ST_LoadTitleFadeIn(AB00);
            FTBL.HLib_SetupTimedTask(child->parent->self, 130);
        } else {
            RestoreE0186Characters();
            child->parent->state = 3;
        }
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentTask();
#else
    if (static_cast<std::uint32_t>(FTBL.EV_authSceneCtrl(-1)) != 0)
        return;
    AreaAuthorTaskParameter *const parent = static_cast<AreaAuthorLoopTaskParameter *>(taskData)->parent;
    if (parent->selection != 0) {
        RestoreE0186Characters();
        parent->state = 3;
    } else {
        parent->state = 0;
        ++parent->selection;
        shenUpdateCurrentDateTime();
        Queue_ST_LoadTitleFadeIn(AREA_0186_AB00);
        HLib::SetupTimedTask(parent->self, 130);
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.HLib_DestroyCurrentTask();
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void ConfigureE0186Environment(void)
#else
void ConfigureE0186Environment()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EventDateTime time;
    if (g_currentMap == AREA) {
        FTBL.GetCurrentDateTime((DateTime *)&time);
#else
    if (g_currentMap.name == AREA_0186_AREA.name) {
        DateTime time;
        shenGetCurrentDateTime(time);
#endif
        time.hour = 22;
        time.minute = 0;
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
#else
        SetCurrentDateTimeTo(time);
#endif
    }
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_FreeAuthorPak(1, "0186");
    FTBL.EV_LoadCutsceneFromCurrentScene("0186A000");
}
#if defined(SHENMUE_EVENT_OVERLAY)
void CleanupE0186(AreaAuthorTaskParameter *parent)
#else
void CleanupE0186(AreaAuthorTaskParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EVT_UTL_FreeNPCChara(characters);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0186A", 0, 0);
    FTBL.EV_FreeAuthorPak(0, "0186");
    FTBL.HLib_DestroyTask(parent->self);
    if (g_currentMap == AREA)
        FTBL.EV_scenQueueLoad(g_actNumber, AREA, g_entryPoint);
    else {
#else
    using enum CameraState;
    for (const shen_name *character = AREA_0186_CHARACTERS; character->name != AREA_AUTHOR_INVALID.name; ++character) {
        if (ctrlGetScenarioChara(*character)) {
            EV_npcLockUnlock(*character);
            EV_npcFree(*character);
        }
    }
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("0186A"), 0);
    FTBL.EV_FreeAuthorPak(0, AREA_0186_CONVERSATION);
    EV_CleanupMapControlTask();
    HLib::DestroyTask(parent->self);
    if (g_currentMap.name == AREA_0186_AREA.name) {
        EV_scenQueueLoad(g_actNumber, AREA_0186_AREA, g_entryPoint);
    } else {
#endif
        FTBL.EV_LoadCutsceneFromCurrentScene("AB00");
        FTBL.EV_LoadAudio("AB00_000", 0);
        FTBL.EV_NPC_NewLoadSw_0(1);
#if defined(SHENMUE_EVENT_OVERLAY)
        EVT_AT_SetPos(RYO, -1, 123.6f, 95.25f, 552.6f, 0);
        EVT_AT_SetAng(RYO, -1, 0, 279.7f, 0, 0);
#else
        EventSetPosition position{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {123.5999984741211f, 95.25f, 552.5999755859375f}, 0.0f};
        EVT_AT_SetPosRot(&position);
        EventSetRawAngle angle{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {0, 50917, 0}, 0.0f};
        EVT_AT_SetAng_Callback(&angle);
#endif
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_spmBeginSampleExecute(0);
    }
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupE0186Characters(void)
#else
void SetupE0186Characters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    PrepareActor(RYO);
    PrepareActor(WON);
    PrepareProp(SHEN_NAME4('a', '1', '2', '6'));
    PrepareProp(SHEN_NAME4('a', '1', '4', '2'));
    PrepareProp(SHEN_NAME4('a', '5', '0', '6'));
    PrepareProp(SHEN_NAME4('a', '5', '0', '4'));
    PrepareProp(SHEN_NAME4('a', '6', '4', '8'));
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, false);
    mtwkSetExtraFlag(scenFindMotionwork(AREA_0186_WON_), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_0186_WON_, false);
    EV_SetCharacterAlphaEnabled(AREA_0186_A126, false);
    EV_SetCharacterAlphaEnabled(AREA_0186_A142, false);
    EV_SetCharacterAlphaEnabled(AREA_0186_A506, false);
    EV_SetCharacterAlphaEnabled(AREA_0186_A504, false);
    EV_SetCharacterAlphaEnabled(AREA_0186_A648, false);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreE0186Characters(void)
#else
void RestoreE0186Characters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    RestoreActor(RYO);
    RestoreActor(WON);
    RestoreProp(SHEN_NAME4('a', '1', '2', '6'));
    RestoreProp(SHEN_NAME4('a', '1', '4', '2'));
    RestoreProp(SHEN_NAME4('a', '5', '0', '6'));
    RestoreProp(SHEN_NAME4('a', '5', '0', '4'));
    RestoreProp(SHEN_NAME4('a', '6', '4', '8'));
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 0);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, true);
    mtwkSetExtraFlag(scenFindMotionwork(AREA_0186_WON_), 6, 0);
    EV_SetCharacterAlphaEnabled(AREA_0186_WON_, true);
    EV_SetCharacterAlphaEnabled(AREA_0186_A126, true);
    EV_SetCharacterAlphaEnabled(AREA_0186_A142, true);
    EV_SetCharacterAlphaEnabled(AREA_0186_A506, true);
    EV_SetCharacterAlphaEnabled(AREA_0186_A504, true);
    EV_SetCharacterAlphaEnabled(AREA_0186_A648, true);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareActor(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreActor(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareProp(shen_name name) {
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreProp(shen_name name) {
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace

const ScriptAreaDefinition area0186ScriptDefinition{.areaId = AREA_0186_AREA, .field04 = 0, .init = E0186Init, .main = E0186Main};

} // namespace shenmue::s2::areas

#endif
