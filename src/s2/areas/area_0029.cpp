#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
typedef struct Task {
    HLibTask *self;
    int reserved04;
    short selection, state;
} Task;
void MainCallback(void *data);
void QueueLoop(Task *parent);
void LoopCallback(void *data);
void Configure(void);
void Cleanup(Task *parent);
void SetupCharacters(void);
void RestoreCharacters(void);
void PrepareCharacter(shen_name);
void RestoreCharacter(shen_name);
void HideProp(shen_name);
void ShowProp(shen_name);
static shen_name characters[] = {SHEN_NAME4('B', 'K', 'N', '_'), INVALID_CHARACTER};
void Main(void) __attribute__((section(".text.entry")));
#else
#include "s2/areas/area_0029.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/extra_telop.hpp"
#include "s2/inventory.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
void Main(std::uintptr_t);
void MainCallback(void *data);
void LoopCallback(void *data);
void Cleanup(AreaAuthorTaskParameter *parent);
void SetupCharacters();
void RestoreCharacters();

constexpr shen_name characters[]{SHEN_NAME(BKN_), AREA_AUTHOR_INVALID};
void MainCallback(void *);
void LoopCallback(void *);
// @verified - p
void InitNullsub() {}
void SetCharacters(bool restore) {
    for (shen_name name : {AREA_AUTHOR_RYO, characters[0]}) {
        mtwkSetExtraFlag(scenFindMotionwork(name), 6, restore ? 0 : 2);
        EV_SetCharacterAlphaEnabled(name, restore);
    }
    EV_SetCharacterAlphaEnabled(SHEN_NAME(aa08) | 0x10000U, restore);
    EV_SetCharacterAlphaEnabled(SHEN_NAME(ab01) | 0x8020000U, restore);
}

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Main(void)
#else
void Main(std::uintptr_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    Task *parent;
#endif
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
#if defined(SHENMUE_EVENT_OVERLAY)
    task = FTBL.HLib_EnqueueTaskWithParameter(MainCallback, 4, 11, sizeof(Task), TASK_EVNT);
    parent = FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *task = HLib::EnqueueTaskWithParameter(MainCallback, 4, 0x0b, 0x10, AREA_AUTHOR_TASK);
    auto *parent = static_cast<AreaAuthorTaskParameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    parent->state = 1;
#else
    parent->state = 2;
#endif
#endif
    parent->selection = 0;
#if defined(SHENMUE_EVENT_OVERLAY)
    Configure();
    Queue_EVT_UTL_LoadNPCChara_3(characters, parent->self);
#else
    parent->state = 2;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.SetRenderClockAndCompassTo(1);
    FTBL.EV_LoadCutsceneFromCurrentScene("0029A000");
    FTBL.EV_FreeAuthorPak(1, "0029");
    if (g_currentMap.name == SHEN_NAME(WS00)) {
        EV_DisableCharacterDisplay(SHEN_NAME(ttt0));
        EV_DisableCharacterDisplay(SHEN_NAME(ttt1));
    }
    Queue_EVT_UTL_LoadNPCChara_3(characters, task);
#endif
}
// @verified - p
void MainCallback(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Task *parent = data;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    switch (parent->state) {
    case 1:
        QueueLoop(parent);
        break;
    case 3:
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO_CHARACTER), 0xf003, 0);
        Cleanup(parent);
        break;
    }
#else
    switch (parent->state) {
    case 0:
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.SetRenderClockAndCompassTo(0);
        parent->state = 1;
        break;
    case 1:
        if (!FTBL.filmCheckFadeTrackColour())
            parent->state = 4;
        break;
    case 2:
        QueueLoop(parent);
        break;
    case 4:
        Cleanup(parent);
        break;
    }
#endif
#else
    auto *parent = static_cast<AreaAuthorTaskParameter *>(data);
    switch (parent->state) {
    case 0:
        sbtLoadProgram();
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.SetRenderClockAndCompassTo(0);
        parent->state = 1;
        break;
    case 1:
        if (!FTBL.filmCheckFadeTrackColour())
            parent->state = 4;
        break;
    case 2: {
        HLib::Task *task = HLib::EnqueueTaskWithParameter(LoopCallback, 4, 0x0b, 8, AREA_AUTHOR_TASK);
        *static_cast<AreaAuthorTaskParameter **>(HLib::GetTaskParameter(task)) = parent;
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.EV_spmBeginSampleExecute(0);
        SetupCharacters();
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(SHEN_NAME(0029)));
        parent->state = 3;
        break;
    }
    case 4:
        Cleanup(parent);
        break;
    default:
        break;
    }
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueLoop(Task *parent) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(LoopCallback, 4, 11, 4, TASK_EVNT);
    *(Task **)FTBL.HLib_GetTaskParameter(task) = parent;
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.EV_spmBeginSampleExecute(0);
    SetupCharacters();
    FTBL.EV_authSceneCtrl(SHEN_NAME4('0', '0', '2', '9'));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    parent->state = 2;
#else
    parent->state = 3;
#endif
}
#endif
// @verified - p
void LoopCallback(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Task **child = data;
#else
    using enum CameraState;
    auto *parent = *static_cast<AreaAuthorTaskParameter **>(data);
#endif
    if (!FTBL.EV_authSceneCtrl(-1)) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.QueueExtraTelop("戒", 1);
#else
        if (GetAuthorFlags())
            spmFadeOut();
        QueueExtraTelop("KK", 1);
#endif
        RestoreCharacters();
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.HLib_SetupTimedTask((*child)->self, 30);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        (*child)->state = 3;
#else
        (*child)->state = 0;
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO_CHARACTER), 0xf003, 0);
        EVT_AT_SetPos(RYO_CHARACTER, INVALID_CHARACTER, 112.9f, 100, 204.5f, 0);
        EVT_AT_SetAng(RYO_CHARACTER, INVALID_CHARACTER, 0, 230, 0, 0);
        EVT_UTL_FreeNPCChara(characters);
        if (g_currentMap == SHEN_NAME4('W', 'S', '0', '0')) {
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('t', 't', 't', '0'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('t', 't', 't', '1'));
        }
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
#endif
#else
        HLib::SetupTimedTask(parent->self, 30);
        parent->state = 0;
        mtwkRequestMotion(scenFindMotionwork(AREA_AUTHOR_RYO), 0xf003, MotionRegion::LowerBody);
        EventSetPosition position{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {112.9000015258789f, 100, 204.5f}, 0};
        EVT_AT_SetPosRot(&position);
        EventSetRawAngle angle{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {0, 41870, 0}, 0};
        EVT_AT_SetAng_Callback(&angle);
        for (const shen_name *name = characters; name->name != AREA_AUTHOR_INVALID.name; ++name)
            if (ctrlGetScenarioChara(*name)) {
                EV_npcLockUnlock(*name);
                EV_npcFree(*name);
            }
        if (g_currentMap.name == SHEN_NAME(WS00)) {
            EV_EnableCharacterDisplay(SHEN_NAME(ttt0));
            EV_EnableCharacterDisplay(SHEN_NAME(ttt1));
        }
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
#endif
        FTBL.HLib_DestroyCurrentTask();
    }
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Configure(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.SetRenderClockAndCompassTo(1);
#endif
    FTBL.EV_LoadCutsceneFromCurrentScene("0029A000");
    FTBL.EV_FreeAuthorPak(1, "0029");
    if (g_currentMap == SHEN_NAME4('W', 'S', '0', '0')) {
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('t', 't', 't', '0'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('t', 't', 't', '1'));
    }
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Cleanup(Task *parent)
#else
void Cleanup(AreaAuthorTaskParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    EVT_UTL_FreeNPCChara(characters);
    EVT_AT_SetPos(RYO_CHARACTER, INVALID_CHARACTER, 107.8f, 100, 204.5f, 0);
    EVT_AT_SetAng(RYO_CHARACTER, INVALID_CHARACTER, 0, 90, 0, 0);
#endif
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0029A", 0, 0);
#else
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("0029A"), 0);
#endif
    FTBL.EV_FreeAuthorPak(0, "0029");
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_DestroyTask(parent->self);
    if (g_currentMap == SHEN_NAME4('W', 'S', '0', '0')) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('t', 't', 't', '0'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('t', 't', 't', '1'));
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#else
        if (FTBL.GetItemState(35))
            FTBL.RemoveInventoryItem(35, 1);
        FTBL.SetPlayerControlEnabled(1);
#endif
#else
    EV_CleanupMapControlTask();
    HLib::DestroyTask(parent->self);
    if (g_currentMap.name == SHEN_NAME(WS00)) {
        if (GetItemState(35))
            RemoveInventoryItem(35, 1);
        FTBL.SetPlayerControlEnabled(1);
#endif
    } else
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
#else
        EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupCharacters(void)
#else
void SetupCharacters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    PrepareCharacter(RYO_CHARACTER);
    PrepareCharacter(SHEN_NAME4('B', 'K', 'N', '_'));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    HideProp(SHEN_NAME4('a', '0', '2', '4'));
#else
    HideProp(SHEN_NAME4('a', 'a', '1', '8'));
    HideProp(SHEN_NAME4('a', 'b', '2', '9'));
#endif
#else
    SetCharacters(false);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreCharacters(void)
#else
void RestoreCharacters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    RestoreCharacter(RYO_CHARACTER);
    RestoreCharacter(SHEN_NAME4('B', 'K', 'N', '_'));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    ShowProp(SHEN_NAME4('a', '0', '2', '4'));
#else
    ShowProp(SHEN_NAME4('a', 'a', '1', '8'));
    ShowProp(SHEN_NAME4('a', 'b', '2', '9'));
#endif
#else
    SetCharacters(true);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareCharacter(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreCharacter(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void HideProp(shen_name name) {
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void ShowProp(shen_name name) {
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
const ScriptAreaDefinition area0029ScriptDefinition{.areaId = SHEN_NAME(0029), .field04 = 0, .init = InitNullsub, .main = Main};
} // namespace shenmue::s2::areas

#endif
