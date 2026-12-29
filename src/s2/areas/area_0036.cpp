#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#include "s2/event_sleep_dc.h"
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define SYP SHEN_NAME4('S', 'Y', 'P', '_')
#define KUN SHEN_NAME4('K', 'U', 'N', '_')
#define WTA0 SHEN_NAME4('W', 'T', 'A', '0')
#define AUTH34 SHEN_NAME4('0', '0', '3', '4')
#define AUTH36 SHEN_NAME4('0', '0', '3', '6')
#define TEAR SHEN_NAME4('a', 'b', '0', '8')
typedef struct E0036TaskParameter {
    HLibTask *self;
    unsigned int authorCommand;
    short state, reserved0a;
} E0036TaskParameter;
typedef struct E0036LoopParameter {
    E0036TaskParameter *parent;
} E0036LoopParameter;
const int tearParts[] = {159, 158, 157, 156, 155, 154, 153, 152, -1};
shen_name characters[] = {SYP, KUN, -1};
float e0036TearAlpha = 0;
void E0036MainCallback(void *data);
void QueueE0036Loop(E0036TaskParameter *parent);
void E0036LoopCallback(void *data);
void ConfigureE0036(void);
void CleanupE0036(E0036TaskParameter *parent);
void SetupE0036Characters(unsigned int author);
void RestoreE0036Characters(unsigned int author);
void PrepareActor(shen_name name);
void RestoreActor(shen_name name);
void PrepareProp(shen_name name);
void RestoreProp(shen_name name);
#else
#include "s2/areas/area_0036.hpp"
#include "s2/pak.hpp"
#include "s2/game_runtime.hpp"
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
#include "s2/load_title.hpp"
#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
void E0036Main(std::uintptr_t argument);
void E0036MainCallback(void *data);
void QueueE0036Loop(E0036TaskParameter *parent);
void E0036LoopCallback(void *data);
void CleanupE0036(E0036TaskParameter *parent);
void SetupE0036Characters(std::uint32_t authorCommand);
void RestoreE0036Characters(std::uint32_t authorCommand);

float e0036TearAlpha;
void E0036WaitAuthSkipCallback(void *data);
void FinishE0036Auth(void *data);
void E0036MainCallback(void *data);
void E0036LoopCallback(void *data);
// @verified - p
void E0036Init() {
    e0036TearAlpha = 0.0f;
}

// @verified - p
void FinishE0036Auth(void *data) {
    E0036TaskParameter *const parent = static_cast<E0036LoopParameter *>(data)->parent;
    RestoreE0036Characters(parent->authorCommand);
    if (g_currentMap.name == AREA_0036_WTA0.name && parent->authorCommand == AREA_0036_AREA.name) {
        parent->authorCommand = AREA_0036_AUTHOR_0034.name;
        parent->state = 4;
    } else {
        if (g_currentMap.name == AREA_0036_WTA0.name)
            SetChildObjectFlagByIndex(ctrlGetScenarioChara(AREA_AUTHOR_RYO), 0);
        parent->state = 3;
    }
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.HLib_DestroyCurrentTask();
}
// @verified - p
void E0036WaitAuthSkipCallback(void *data) {
    FinishE0036Auth(data);
}

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) E0036Main(void)
#else
void E0036Main(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(E0036MainCallback, 4, 11, sizeof(E0036TaskParameter), TASK_EVNT);
    E0036TaskParameter *parent = (E0036TaskParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0036MainCallback, 4, 0x0b, 0x10, AREA_AUTHOR_TASK);
    E0036TaskParameter *const parent = static_cast<E0036TaskParameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
#if !defined(SHENMUE_EVENT_OVERLAY)
    parent->authorCommand = g_entryPoint;
#endif
    parent->state = 1;
#if defined(SHENMUE_EVENT_OVERLAY)
    parent->authorCommand = g_entryPoint;
    SHENMUE_EVENT_OPAQUE(parent);
    if (g_currentMap == WTA0 || parent->authorCommand == 0)
        parent->authorCommand = AUTH36;
#else
    if (g_currentMap.name == AREA_0036_WTA0.name || g_entryPoint == 0)
        parent->authorCommand = AREA_0036_AREA.name;
#endif
    else {
#if defined(SHENMUE_EVENT_OVERLAY)
        parent->authorCommand = AUTH34;
#else
        parent->authorCommand = AREA_0036_AUTHOR_0034.name;
#endif
        parent->state = 4;
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_stepSetFlags(44, 0);
    FTBL.EV_stepSetFlags(45, 0);
    ConfigureE0036();
    Queue_EVT_UTL_LoadNPCChara_3(characters, parent->self);
#else
    EV_stepSetFlags(0, 44);
    EV_stepSetFlags(0, 45);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_FreeAuthorPak(1, "0034");
    FTBL.EV_FreeAuthorPak(1, "0036");
    FTBL.EV_LoadCutsceneFromCurrentScene("0036A000");
    FTBL.EV_SetWeatherInstruction(12, 0);
    EV_SetModelDataDefaultVertexShader();
    EV_lightLoad(AREA_0036_LIGHT_001);
    if (g_currentMap.name == AREA_0036_WTA0.name)
        EV_DisableCharacterDisplay(AREA_0036_LIGHT_0001);
    SetNewWindPhaseAndSpeed(0, 0.0f);
    Queue_EVT_UTL_LoadNPCChara_3(AREA_0036_CHARACTERS, parent->self);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void E0036MainCallback(void *data)
#else
void E0036MainCallback(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0036TaskParameter *parent = (E0036TaskParameter *)data;
    switch (parent->state) {
    case 4:
        FTBL.SyncWindWithWDATWeatherState();
        AdvanceSleepToMorning();
        FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('N', 'D', 'A', 'Y'));
        FTBL.HLib_SetupTimedTask(parent->self, 60);
        FTBL.SetMapModelDataDefaultVertexShader();
#else
    E0036TaskParameter *const parent = static_cast<E0036TaskParameter *>(data);
    if (parent->state == 1)
        QueueE0036Loop(parent);
    else if (parent->state == 3)
        CleanupE0036(parent);
    else if (parent->state == 4) {
        SyncWindWithWDATWeatherState();
        shenUpdateCurrentDateTime();
        Queue_ST_LoadTitleFadeIn(AREA_0036_NEXT_DAY);
        HLib::SetupTimedTask(parent->self, 60);
        EV_SetModelDataDefaultVertexShader();
#endif
        FTBL.EV_SetWeatherInstruction(12, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
#else
        EV_lightLoad(AREA_0036_LIGHT_0000);
#endif
        FTBL.PushGlobalLightingProgram();
        FTBL.EV_LoadCutsceneFromCurrentScene("0034A000");
        parent->state = 5;
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    case 5:
        FTBL.ST_LoadTitleFade();
        FTBL.HLib_SetupTimedTask(parent->self, 60);
#else
    } else if (parent->state == 5) {
        ST_LoadTitleFade();
        HLib::SetupTimedTask(parent->self, 60);
#endif
        parent->state = 1;
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    case 1:
        QueueE0036Loop(parent);
        break;
    case 3:
        CleanupE0036(parent);
        break;
#endif
    }
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueE0036Loop(E0036TaskParameter *parent)
#else
void QueueE0036Loop(E0036TaskParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(E0036LoopCallback, 4, 11, sizeof(E0036LoopParameter), TASK_EVNT);
    E0036LoopParameter *child = (E0036LoopParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0036LoopCallback, 4, 0x0b, 0x8, AREA_AUTHOR_TASK);
    E0036LoopParameter *const child = static_cast<E0036LoopParameter *>(HLib::GetTaskParameter(task));
#endif
    child->parent = parent;
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
    SetupE0036Characters(child->parent->authorCommand);
    FTBL.EV_authSceneCtrl(child->parent->authorCommand);
#else
    SetupE0036Characters(parent->authorCommand);
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(parent->authorCommand));
#endif
    parent->state = 2;
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void E0036LoopCallback(void *data)
#else
void E0036LoopCallback(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0036LoopParameter *child = (E0036LoopParameter *)data;
    short frame = FTBL.EV_authSceneCtrl(-6);
    switch (child->parent->authorCommand) {
    case AUTH36:
#else
    E0036LoopParameter *const child = static_cast<E0036LoopParameter *>(data);
    E0036TaskParameter *const parent = child->parent;
    const std::int32_t frame = static_cast<std::int32_t>(FTBL.EV_authSceneCtrl(-6));
    if (parent->authorCommand == AREA_0036_AUTHOR_0034.name) {
        if (frame == 0 || frame == 161)
            SetChildObjectFlagByIndex(ctrlGetScenarioChara(AREA_AUTHOR_RYO), frame == 0 ? 2 : 0);
    } else if (parent->authorCommand == AREA_0036_AREA.name && frame == 776) {
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(EVT_AT_PlayDynamix_Callback, 6, 0x0b, 0x30, AREA_AUTHOR_TASK);
        RegisterEventTask(task);
        EventPlayDynamics *const dynamics = static_cast<EventPlayDynamics *>(HLib::GetTaskParameter(task));
        dynamics->resource = "TEAR";
        dynamics->parts = AREA_0036_TEAR_PARTS;
        dynamics->character = AREA_0036_TEAR_CHARACTER;
        dynamics->endFrame = 96.0f;
        dynamics->trackCount = 8;
        dynamics->frameStep = 2.0f;
        dynamics->currentFrame = 4.0f;
        dynamics->delay = 0.0f;
    }
    if (parent->authorCommand == AREA_0036_AREA.name) {
        bool update = true;
#endif
        if (frame == 776)
#if defined(SHENMUE_EVENT_OVERLAY)
            Queue_EVT_AT_PlayDynamix(TEAR, "TEAR", 4.0f, 96.0f, 8, tearParts, 2.0f, 0);
        break;
    case AUTH34:
        switch (frame) {
        case 0:
            FTBL.SetChildObjectFlagByIndex(FTBL.ctrlGetCharaByName(RYO), 2);
            break;
        case 161:
            FTBL.SetChildObjectFlagByIndex(FTBL.ctrlGetCharaByName(RYO), 0);
            break;
        }
        break;
    }

    if (child->parent->authorCommand == AUTH36) {
        if (frame == 776) {
            e0036TearAlpha = 1;
            FTBL.SetScenarioCharacterTransparency(TEAR, e0036TearAlpha);
        } else if (frame >= 777 && frame <= 804) {
            e0036TearAlpha -= 1.0f / 29.0f;
            FTBL.SetScenarioCharacterTransparency(TEAR, e0036TearAlpha);
        } else if (frame == 805) {
            e0036TearAlpha = 0;
            FTBL.SetScenarioCharacterTransparency(TEAR, 0);
        }
#else
            e0036TearAlpha = 1.0f;
        else if (static_cast<std::uint32_t>(frame - 777) <= 27)
            e0036TearAlpha += -0.034482758f;
        else if (frame == 805)
            e0036TearAlpha = 0.0f;
        else
            update = false;
        if (update)
            SetScenarioCharacterTransparency(AREA_0036_TEAR_MODEL, e0036TearAlpha);
#endif
    }
    if (FTBL.EV_authSceneCtrl(-1))
        return;
#if defined(SHENMUE_EVENT_OVERLAY)
    RestoreE0036Characters(child->parent->authorCommand);
    if (g_currentMap == WTA0) {
        if (child->parent->authorCommand == AUTH36) {
            child->parent->authorCommand = AUTH34;
            child->parent->state = 4;
        } else {
            FTBL.SetChildObjectFlagByIndex(FTBL.ctrlGetCharaByName(RYO), 0);
            child->parent->state = 3;
        }
#else
    if (GetAuthorFlags()) {
        spmFadeOut();
        HLib::SetCurrentTaskTo(E0036WaitAuthSkipCallback);
        HLib::SetupTaskDelay(30);
#endif
    } else
#if defined(SHENMUE_EVENT_OVERLAY)
        child->parent->state = 3;
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.HLib_DestroyCurrentEventTask();
#else
        FinishE0036Auth(data);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void ConfigureE0036(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_FreeAuthorPak(1, "0034");
    FTBL.EV_FreeAuthorPak(1, "0036");
    FTBL.EV_LoadCutsceneFromCurrentScene("0036A000");
    FTBL.EV_SetWeatherInstruction(12, 0);
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.EV_lightLoad(SHEN_NAME4('l', '0', '0', '1'));
    if (g_currentMap == WTA0)
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('0', '0', '0', '1'));
    FTBL.SetNewWindPhaseAndSpeed(0, 0);
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void CleanupE0036(E0036TaskParameter *parent)
#else
void CleanupE0036(E0036TaskParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EventDateTime time;
    FTBL.GetCurrentDateTime((DateTime *)&time);
#else
    DateTime time;
    shenGetCurrentDateTime(time);
#endif
    time.hour = 8;
    time.minute = 55;
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
    EVT_UTL_FreeNPCChara(characters);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0036A", 0, 0);
#else
    SetCurrentDateTimeTo(time);
    for (const shen_name *character = AREA_0036_CHARACTERS; character->name != AREA_AUTHOR_INVALID.name; ++character)
        if (ctrlGetScenarioChara(*character)) {
            EV_npcLockUnlock(*character);
            EV_npcFree(*character);
        }
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("0036A"), 0);
#endif
    FTBL.EV_FreeAuthorPak(0, "0036");
    FTBL.EV_FreeAuthorPak(0, "0034");
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_DestroyTask(parent->self);
    if (g_currentMap == WTA0)
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('W', 'B', 'B', 'K'), 1);
#else
    EV_CleanupMapControlTask();
    HLib::DestroyTask(parent->self);
    if (g_currentMap.name == AREA_0036_WTA0.name)
        EV_scenQueueLoad(g_actNumber, AREA_0036_WBBK, 1);
#endif
    else
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
#else
        EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupE0036Characters(unsigned int author)
#else
void SetupE0036Characters(std::uint32_t authorCommand)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 zero = {0, 0, 0};
    PrepareActor(RYO);
    if (author == AUTH36) {
        PrepareProp(SHEN_NAME4('a', '0', '4', '7'));
        PrepareProp(SHEN_NAME4('a', '0', '4', '4'));
        PrepareProp(SHEN_NAME4('a', '1', '0', '4'));
        PrepareProp(SHEN_NAME4('a', '0', '5', '1'));
        PrepareProp(TEAR);
        PrepareActor(SYP);
        FTBL.EV_AT_SetPos(KUN, 0x78000000, &zero);
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, false);
    const Vector3 zero{0, 0, 0};
    if (authorCommand == AREA_0036_AREA.name) {
        EV_SetCharacterAlphaEnabled(AREA_0036_A047, false);
        EV_SetCharacterAlphaEnabled(AREA_0036_A044, false);
        EV_SetCharacterAlphaEnabled(AREA_0036_A104, false);
        EV_SetCharacterAlphaEnabled(AREA_0036_A051, false);
        EV_SetCharacterAlphaEnabled(AREA_0036_AB08, false);

        mtwkSetExtraFlag(scenFindMotionwork(AREA_0036_SYP_), 6, 2);
        EV_SetCharacterAlphaEnabled(AREA_0036_SYP_, false);
        EV_AT_SetPos(AREA_0036_KUN_, EventTransformFlags::World | EventTransformFlags::AllAxes, zero);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        PrepareActor(KUN);
        PrepareProp(SHEN_NAME4('a', '0', '4', '6'));
        FTBL.EV_DisableCharacterDisplay(SYP);
#else
        mtwkSetExtraFlag(scenFindMotionwork(AREA_0036_KUN_), 6, 2);
        EV_SetCharacterAlphaEnabled(AREA_0036_KUN_, false);
        EV_SetCharacterAlphaEnabled(AREA_0036_A046, false);
        EV_DisableCharacterDisplay(AREA_0036_SYP_);
#endif
    }
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreE0036Characters(unsigned int author)
#else
void RestoreE0036Characters(std::uint32_t authorCommand)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    RestoreActor(RYO);
    if (author == AUTH36) {
        RestoreActor(SYP);
        RestoreProp(SHEN_NAME4('a', '0', '4', '7'));
        RestoreProp(SHEN_NAME4('a', '0', '4', '4'));
        RestoreProp(SHEN_NAME4('a', '1', '0', '4'));
        RestoreProp(SHEN_NAME4('a', '0', '5', '1'));
        RestoreProp(TEAR);
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 0);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, true);
    if (authorCommand == AREA_0036_AREA.name) {
        EV_SetCharacterAlphaEnabled(AREA_0036_A047, true);
        EV_SetCharacterAlphaEnabled(AREA_0036_A044, true);
        EV_SetCharacterAlphaEnabled(AREA_0036_A104, true);
        EV_SetCharacterAlphaEnabled(AREA_0036_A051, true);
        EV_SetCharacterAlphaEnabled(AREA_0036_AB08, true);

        mtwkSetExtraFlag(scenFindMotionwork(AREA_0036_SYP_), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_0036_SYP_, true);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        RestoreActor(KUN);
        RestoreProp(SHEN_NAME4('a', '0', '4', '6'));
        FTBL.EV_EnableCharacterDisplay(SYP);
#else
        mtwkSetExtraFlag(scenFindMotionwork(AREA_0036_KUN_), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_0036_KUN_, true);
        EV_SetCharacterAlphaEnabled(AREA_0036_A046, true);
        EV_EnableCharacterDisplay(AREA_0036_SYP_);
#endif
    }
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
const ScriptAreaDefinition area0036ScriptDefinition{.areaId = AREA_0036_AREA, .field04 = 0, .init = E0036Init, .main = E0036Main};
} // namespace shenmue::s2::areas

#endif
