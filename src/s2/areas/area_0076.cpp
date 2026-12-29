#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define JOP SHEN_NAME4('J', 'O', 'P', '_')
#define GOI SHEN_NAME4('G', 'O', 'I', '_')
#define HTK SHEN_NAME4('H', 'T', 'K', '_')
#define RIN SHEN_NAME4('R', 'I', 'N', '_')
#define BEER_CHARACTER SHEN_NAME4('a', '1', '1', '7')
#define AR03 SHEN_NAME4('A', 'R', '0', '3')
typedef struct Task {
    HLibTask *self;
    int reserved04;
    short selection, state;
} Task;
typedef struct Child {
    Task *parent;
    int reserved04;
} Child;
void E0076MainCallback(void *data);
void QueueE0076Loop(Task *parent);
void E0076LoopCallback(void *data);
void SetupE0076Environment(void);
void CleanupE0076(Task *parent);
void SetupE0076Characters(void);
void RestoreE0076Characters(void);
void PrepareE0076Character(shen_name);
void RestoreE0076Character(shen_name);
void HideE0076Prop(shen_name);
void ShowE0076Prop(shen_name);
static const int parts[]={
#include "0076_dynamics_parts.inc"
};
static shen_name characters[] = {JOP, GOI, HTK, INVALID_CHARACTER};
void E0076Main(void) __attribute__((section(".text.entry")));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#define FIRST_PROP SHEN_NAME4('a', '3', '9', '6')
#else
#define FIRST_PROP SHEN_NAME4('a', 'a', '7', '9')
#endif
#else
#include "s2/areas/area_0076.hpp"
#include "s2/pak.hpp"
#include "s2/areas/area_0047.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/game_runtime.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
void E0076Main(std::uintptr_t);
void E0076MainCallback(void *taskData);
void E0076LoopCallback(void *taskData);
void SetupE0076Environment();
void CleanupE0076(AreaAuthorTaskParameter *parent);
void SetupE0076Characters();
void RestoreE0076Characters();

void E0076MainCallback(void *);
void E0076LoopCallback(void *);

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void E0076Main(void)
#else
void E0076Main(std::uintptr_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    Task *parent;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EventFunction870(0);
    FTBL.SetScenarioFollowCharacter(0);
#endif
#else
    ReleaseNpcScriptRouteOwner();
    SetScenarioFollowCharacter(shen_name{0});
#endif
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.LoadNPCRoute("NPC_EXT0.BIN");
#endif
    task = FTBL.HLib_EnqueueTaskWithParameter(E0076MainCallback, 4, 11, sizeof(Task), TASK_EVNT);
    parent = FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0076MainCallback, 4, 0x0b, 16, AREA_AUTHOR_TASK);
    AreaAuthorTaskParameter *const parent = static_cast<AreaAuthorTaskParameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
#if !defined(SHENMUE_EVENT_OVERLAY)
    parent->selection = 0;
#endif
    parent->state = 1;
#if defined(SHENMUE_EVENT_OVERLAY)
    parent->selection = 0;
#endif
    SetupE0076Environment();
#if defined(SHENMUE_EVENT_OVERLAY)
    Queue_EVT_UTL_LoadNPCChara_3(characters, parent->self);
#else
    Queue_EVT_UTL_LoadNPCChara_3(AREA_0076_CHARACTERS, parent->self);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void E0076MainCallback(void *data)
#else
void E0076MainCallback(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Task *parent = data;
    switch (parent->state) {
    case 1:
        QueueE0076Loop(parent);
        break;
    case 3:
#else
    AreaAuthorTaskParameter *const parent = static_cast<AreaAuthorTaskParameter *>(taskData);
    if (parent->state == 1) {
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0076LoopCallback, 4, 0x0b, 16, AREA_AUTHOR_TASK);
        static_cast<AreaAuthorLoopTaskParameter *>(HLib::GetTaskParameter(task))->parent = parent;
        FTBL.EV_spmBeginSampleExecute(0);
        SetupE0076Characters();
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(AREA_0076_AUTHOR.name));
        parent->state = 2;
    } else if (parent->state == 3)
#endif
        CleanupE0076(parent);
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    }
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueE0076Loop(Task *parent) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(E0076LoopCallback, 4, 11, sizeof(Child), TASK_EVNT);
    Child *child = FTBL.HLib_GetTaskParameter(task);
    child->parent = parent;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_NPC_NewLoadSw_0(1);
#endif
    FTBL.EV_spmBeginSampleExecute(0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
    SetupE0076Characters();
    FTBL.EV_authSceneCtrl(SHEN_NAME4('0', '0', '7', '6'));
    parent->state = 2;
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void E0076LoopCallback(void *data)
#else
void E0076LoopCallback(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Child *child = data;
    short frame = FTBL.EV_authSceneCtrl(-6);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (frame == 1744)
        Queue_EVT_AT_PlayDynamix(BEER_CHARACTER, "beer", 2, 110, 84, parts, 2, 0);
#else
    switch (frame) {
    case 1:
        FTBL.camCtrlSetFarDistance(40);
        FTBL.camCtrlSetNearDistance(40);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(JOP), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(GOI), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(HTK), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RYO_CHARACTER), 1);
        FTBL.EV_ToggleCharacterFlag(JOP);
        FTBL.EV_DisableCharacterDisplay(JOP);
        break;
    case 2000:
        FTBL.EV_EnsureCharacterDraw(JOP);
        FTBL.EV_EnableCharacterDisplay(JOP);
        break;
    case 2380:
        FTBL.EV_ToggleCharacterFlag(HTK);
        FTBL.EV_ToggleCharacterFlag(GOI);
        FTBL.EV_DisableCharacterDisplay(HTK);
        FTBL.EV_DisableCharacterDisplay(GOI);
        break;
    case 2450:
        FTBL.EV_ToggleCharacterFlag(RIN);
        break;
    case 1744:
        Queue_EVT_AT_PlayDynamix(BEER_CHARACTER, "beer", 2, 110, 84, parts, 2, 0);
        break;
    }
#endif
    if (!FTBL.EV_authSceneCtrl(-1)) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.EV_EnsureCharacterDraw(RIN);
#endif
        RestoreE0076Characters();
        child->parent->state = 3;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.HLib_SetupTimedTask(child->parent->self, 30);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
#else
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
#endif
        FTBL.HLib_DestroyCurrentTask();
#else
    const std::int32_t frame = FTBL.EV_authSceneCtrl(-6);
    switch (frame) {
    case 1:
        camCtrlSetFarDistance(40);
        camCtrlSetNearDistance(40);
        SetPluralControlFor(ctrlGetScenarioChara(AREA_0076_JOP), 1);
        SetPluralControlFor(ctrlGetScenarioChara(AREA_0076_GOI), 1);
        SetPluralControlFor(ctrlGetScenarioChara(AREA_0076_HTK), 1);
        SetPluralControlFor(ctrlGetScenarioChara(AREA_AUTHOR_RYO), 1);
        EV_ToggleCharacterFlag(AREA_0076_JOP);
        EV_DisableCharacterDisplay(AREA_0076_JOP);
        break;
    case 1744: {
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(EVT_AT_PlayDynamix_Callback, 6, 0x0b, 48, AREA_AUTHOR_TASK);
        RegisterEventTask(task);
        EventPlayDynamics *const dynamics = static_cast<EventPlayDynamics *>(HLib::GetTaskParameter(task));
        dynamics->resource = "beer";
        dynamics->parts = AREA_0047_DYNAMICS_PARTS;
        dynamics->character = AREA_0076_BEER_CHARACTER;
        dynamics->endFrame = 108.0f;
        dynamics->trackCount = 84;
        dynamics->frameStep = 2;
        dynamics->currentFrame = 2;
        dynamics->delay = 0;
        break;
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
case 2000:
    EV_EnsureCharacterDraw(AREA_0076_JOP);
    EV_EnableCharacterDisplay(AREA_0076_JOP);
    break;
case 2380:
    EV_ToggleCharacterFlag(AREA_0076_HTK);
    EV_ToggleCharacterFlag(AREA_0076_GOI);
    EV_DisableCharacterDisplay(AREA_0076_HTK);
    EV_DisableCharacterDisplay(AREA_0076_GOI);
    break;
case 2450:
    EV_ToggleCharacterFlag(AREA_0076_PIN);
    break;
default:
    break;
}
if (FTBL.EV_authSceneCtrl(-1) != 0)
    return;
EV_EnsureCharacterDraw(AREA_0076_PIN);
RestoreE0076Characters();
static_cast<AreaAuthorLoopTaskParameter *>(taskData)->parent->state = 3;
FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
FTBL.HLib_DestroyCurrentTask();
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupE0076Environment(void)
#else
    void SetupE0076Environment()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.SetRenderClockAndCompassTo(1);
#endif
#else
        FTBL.SetRenderClockAndCompassTo(1);
#endif
    FTBL.EV_SetNewSceneIndex();
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap != AR03) {
        EventDateTime now;
        FTBL.GetCurrentDateTime((DateTime *)&now);
        if (now.hour >= 19) {
            FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
#else
        if (g_currentMap.name != AREA_0076_AR03.name) {
            DateTime time;
            shenGetCurrentDateTime(time);
            if (time.hour < 19) {
                EV_ReinitLights(1);
                EV_SetLightFlagForIndex(0, 2);
                EV_SetIndexForLightEntry(0, 1);
                EV_SetObjectFlagByIndex(4, 0);
            } else {
                EV_lightLoad(AREA_0076_LIGHT);
#endif
            FTBL.PushGlobalLightingProgram();
#if defined(SHENMUE_EVENT_OVERLAY)
        } else {
            FTBL.ReinitializeLights(1);
            FTBL.SetLightFlagForIndex(0, 2);
            FTBL.SetLightEntryIndex(0, 1);
            FTBL.SetObjectFlagByIndex(4, 0);
#endif
        }
    }
    FTBL.EV_FreeAuthorPak(1, "0076");
    FTBL.EV_LoadCutsceneFromCurrentScene("0076A000");
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void CleanupE0076(Task *parent)
#else
    void CleanupE0076(AreaAuthorTaskParameter * parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EVT_UTL_FreeNPCChara(characters);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.LoadNPCRoute(0);
#else
    FTBL.EV_NPC_NewLoadSw_0(1);
#endif
#else
        using enum CameraState;
        for (const shen_name *character = AREA_0076_CHARACTERS; character->name != AREA_AUTHOR_INVALID.name; ++character)
            if (ctrlGetScenarioChara(*character)) {
                EV_npcLockUnlock(*character);
                EV_npcFree(*character);
            }
        FTBL.EV_NPC_NewLoadSw_0(1);
#endif
    FTBL.EV_FreeAuthorPak(0, "0076");
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0076A", 0, 0);
    FTBL.HLib_DestroyTask(parent->self);
    if (g_currentMap == AR03) {
        EVT_AT_SetPos(RYO_CHARACTER, INVALID_CHARACTER, 300.47f, 100, 485.18f, 0);
        EVT_AT_SetAng(RYO_CHARACTER, INVALID_CHARACTER, 0, 91, 0, 0);
        FTBL.LoadCutsceneAndSoundProgramForArea();
#else
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("0076A"), 0);
        EV_CleanupMapControlTask();
        HLib::DestroyTask(parent->self);
        if (g_currentMap.name == AREA_0076_AR03.name) {
            EventSetPosition position{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {300.4700012207031f, 100, 485.17999267578125f}, 0};
            EVT_AT_SetPosRot(&position);
            EventSetRawAngle angle{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {0, 16566, 0}, 0};
            EVT_AT_SetAng_Callback(&angle);
            sbtLoadProgram();
#endif
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.EV_spmBeginSampleExecute(0);
#if defined(SHENMUE_EVENT_OVERLAY)
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.SetRenderClockAndCompassTo(0);
#endif
#else
            FTBL.SetRenderClockAndCompassTo(0);
#endif
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    } else
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
#else
            EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupE0076Characters(void)
#else
    void SetupE0076Characters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    Vector3 hidden = {0, -1000, 1000};
    FTBL.ForceLoadNpc(RIN);
#endif
    PrepareE0076Character(RYO_CHARACTER);
    PrepareE0076Character(JOP);
    PrepareE0076Character(GOI);
    PrepareE0076Character(HTK);
    HideE0076Prop(FIRST_PROP);
    HideE0076Prop(BEER_CHARACTER);
    HideE0076Prop(SHEN_NAME4('a', 'a', '4', '6'));
    HideE0076Prop(SHEN_NAME4('a', 'a', '4', '7'));
    HideE0076Prop(SHEN_NAME4('a', '0', '6', '8'));
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (!FTBL.EV_GetShenmueFlag(255)) {
        FTBL.scenApplyPosOrRotToChildId(FIRST_PROP, 202, &hidden, 0, 0);
        FTBL.scenApplyPosOrRotToChildId(FIRST_PROP, 203, &hidden, 0, 0);
    }
#endif
#else
        Vector3 hiddenPosition{0, -1000, 1000};
        EV_ForceLoadNpc(AREA_0076_PIN);
        mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 2);
        EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, false);
        mtwkSetExtraFlag(scenFindMotionwork(AREA_0076_JOP), 6, 2);
        EV_SetCharacterAlphaEnabled(AREA_0076_JOP, false);
        mtwkSetExtraFlag(scenFindMotionwork(AREA_0076_GOI), 6, 2);
        EV_SetCharacterAlphaEnabled(AREA_0076_GOI, false);
        mtwkSetExtraFlag(scenFindMotionwork(AREA_0076_HTK), 6, 2);
        EV_SetCharacterAlphaEnabled(AREA_0076_HTK, false);
        EV_SetCharacterAlphaEnabled(AREA_0076_AA39, false);
        EV_SetCharacterAlphaEnabled(AREA_0076_A016, false);
        EV_SetCharacterAlphaEnabled(AREA_0076_AA44_FIRST, false);
        EV_SetCharacterAlphaEnabled(AREA_0076_AA44_SECOND, false);
        EV_SetCharacterAlphaEnabled(AREA_0076_A060, false);
        if (EV_GetShenmueFlag(0xff) == 0) {
            EV_scenApplyPosOrRotToPartOf(AREA_0076_AA39, 0xca, &hiddenPosition, nullptr, EventCharacterPartTransformMode::Absolute);
            EV_scenApplyPosOrRotToPartOf(AREA_0076_AA39, 0xcb, &hiddenPosition, nullptr, EventCharacterPartTransformMode::Absolute);
        }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreE0076Characters(void)
#else
    void RestoreE0076Characters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.npcLockUnlock(RIN);
#endif
    RestoreE0076Character(RYO_CHARACTER);
    RestoreE0076Character(JOP);
    RestoreE0076Character(GOI);
    RestoreE0076Character(HTK);
    ShowE0076Prop(FIRST_PROP);
    ShowE0076Prop(BEER_CHARACTER);
    ShowE0076Prop(SHEN_NAME4('a', 'a', '4', '6'));
    ShowE0076Prop(SHEN_NAME4('a', 'a', '4', '7'));
    ShowE0076Prop(SHEN_NAME4('a', '0', '6', '8'));
#else
        EV_npcLockUnlock(AREA_0076_PIN);
        SetPluralControlFor(ctrlGetScenarioChara(AREA_AUTHOR_RYO), 0);
        EV_EnsureCharacterDraw(AREA_AUTHOR_RYO);
        mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, true);
        SetPluralControlFor(ctrlGetScenarioChara(AREA_0076_JOP), 0);
        EV_EnsureCharacterDraw(AREA_0076_JOP);
        mtwkSetExtraFlag(scenFindMotionwork(AREA_0076_JOP), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_0076_JOP, true);
        SetPluralControlFor(ctrlGetScenarioChara(AREA_0076_GOI), 0);
        EV_EnsureCharacterDraw(AREA_0076_GOI);
        mtwkSetExtraFlag(scenFindMotionwork(AREA_0076_GOI), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_0076_GOI, true);
        SetPluralControlFor(ctrlGetScenarioChara(AREA_0076_HTK), 0);
        EV_EnsureCharacterDraw(AREA_0076_HTK);
        mtwkSetExtraFlag(scenFindMotionwork(AREA_0076_HTK), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_0076_HTK, true);
        EV_SetCharacterAlphaEnabled(AREA_0076_AA39, true);
        EV_SetCharacterAlphaEnabled(AREA_0076_A016, true);
        EV_SetCharacterAlphaEnabled(AREA_0076_AA44_FIRST, true);
        EV_SetCharacterAlphaEnabled(AREA_0076_AA44_SECOND, true);
        EV_SetCharacterAlphaEnabled(AREA_0076_A060, true);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareE0076Character(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreE0076Character(shen_name name) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(name), 0);
    FTBL.EV_EnsureCharacterDraw(name);
#endif
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void HideE0076Prop(shen_name name) {
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void ShowE0076Prop(shen_name name) {
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
const ScriptAreaDefinition area0076ScriptDefinition{.areaId = AREA_0076_AREA, .field04 = 0, .init = nullptr, .main = E0076Main};
} // namespace shenmue::s2::areas

#endif
