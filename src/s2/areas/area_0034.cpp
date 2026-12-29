#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_0034.hpp"

#define E0034_LOAD_PACKAGE(package) do { \
    const char *directory = FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY); \
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, (void *)directory, (int)(package), 0); \
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0); \
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, (void *)(package), 0, 0); \
} while (0)

#if defined(SHENMUE_EVENT_ENTRY)
void E0034Main(const short *selection)
{
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(E0034MainCallback, 4, 11, sizeof(E0034TaskParameter), TASK_EVNT);
    E0034TaskParameter *work = (E0034TaskParameter *)FTBL.HLib_GetTaskParameter(task);
    work->self = task;
    work->state = 1;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Queue_EVT_UTL_LoadNPCChara_3(e0034Characters, work->self);
#endif
    ConfigureE0034Environment();
    if (g_currentMap == AREA_0034_WTA0)
        work->selection = *selection;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    else {
        work->selection = g_entryPoint;
        LoadE0034ScenePackages(work->selection);
    }
    if (work->selection > 2)
        CleanupE0034(work);
#else
    else
        work->selection = (unsigned int)g_entryPoint > 1 ? 0 : g_entryPoint;
    Queue_EVT_UTL_LoadNPCChara_3(e0034Characters, work->self);
#endif
}
#else
shen_name e0034Characters[] = {AREA_0034_KUN, INVALID_CHARACTER};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
shen_name e0034Authors[] = {SHEN_NAME4('i', '0', '0', '0'), SHEN_NAME4('i', '0', '2', '0')};
#endif

void E0034MainCallback(void *taskData)
{
    E0034TaskParameter *work = (E0034TaskParameter *)taskData;
    switch (work->state) {
    case 1:
        QueueE0034Loop(work);
        break;
    case 3:
        CleanupE0034(work);
        break;
    }
}

void QueueE0034Loop(E0034TaskParameter *parent)
{
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(E0034LoopCallback, 4, 11, sizeof(E0034LoopParameter), TASK_EVNT);
    E0034LoopParameter *work = (E0034LoopParameter *)FTBL.HLib_GetTaskParameter(task);
    work->parent = parent;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->currentFrame = 0;
    if (parent->selection == 2)
        FTBL.EV_authSceneCtrl(2);
#else
    SetupE0034Characters();
    if (g_currentMap == AREA_0034_AREA)
        LoadE0034ScenePackages(parent->selection);
    else if (parent->selection == 0)
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('T', 'E', 'L', 'S'));
    if (parent->selection == 0)
        FTBL.EV_authSceneCtrl(AREA_0034_AREA);
#endif
    else
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_authSceneCtrl(e0034Authors[parent->selection]);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#else
        FTBL.EV_authSceneCtrl(parent->selection);
#endif
    parent->state = 2;
}

void LoadE0034ScenePackages(int selection)
{
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (selection == 2)
        E0034_LOAD_PACKAGE("WB00");
    else
        E0034_LOAD_PACKAGE("WTA0");
    FTBL.SetObjectFlagByIndex(2, 0);
#else
    if (selection == 0) {
        const char *directory = FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, (void *)directory, (int)"WTA0", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        FTBL.SetObjectFlagByIndex(1, 0);
        FTBL.SetObjectFlagByIndex(2, 1);
    } else {
        const char *directory = FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, (void *)directory, (int)"WB00", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        FTBL.SetObjectFlagByIndex(2, 0);
        FTBL.SetObjectFlagByIndex(4, 0);
    }
#endif
}

void E0034LoopCallback(void *taskData)
{
    E0034LoopParameter *work = (E0034LoopParameter *)taskData;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->currentFrame = FTBL.EV_authSceneCtrl(-6);
    if (work->currentFrame == 1)
        SetupE0034Characters();
#else
    short frame = FTBL.EV_authSceneCtrl(-6);
    switch (frame) {
    case 1:
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.SetChildObjectFlagByIndex(FTBL.ctrlGetCharaByName(AREA_0034_RYO), 1);
        break;
    case 221:
        FTBL.SetChildObjectFlagByIndex(FTBL.ctrlGetCharaByName(AREA_0034_RYO), 0);
        break;
    }
#endif
    if (FTBL.EV_authSceneCtrl(-1) == 0) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetChildObjectFlagByIndex(FTBL.ctrlGetCharaByName(AREA_0034_RYO), 0);
#endif
        RestoreE0034Characters();
        work->parent->state = 3;
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentEventTask();
    }
}

void ConfigureE0034Environment(void)
{
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    const char *directory;
#endif
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    directory = FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, (void *)directory, (int)"0034A", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "0034A", 0, 0);
#else
    FTBL.SetRenderClockAndCompassTo(1);
#endif
    FTBL.EV_FreeAuthorPak(1, "0034");
    FTBL.EV_LoadCutsceneFromCurrentScene("0034A000");
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (g_currentMap != AREA_0034_WTA0) {
        if (g_entryPoint == 2) {
#else
    if (g_currentMap == AREA_0034_AREA) {
        FTBL.SetMapModelDataDefaultVertexShader();
        if (g_entryPoint == 1) {
#endif
            FTBL.ReinitializeLights(1);
            FTBL.SetLightFlagForIndex(0, 2);
            FTBL.SetLightEntryIndex(0, 1);
        } else {
            FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
            FTBL.PushGlobalLightingProgram();
        }
    }
}

void CleanupE0034(E0034TaskParameter *parent)
{
    EventDateTime time;
    FTBL.GetCurrentDateTime((DateTime *)&time);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    time.hour = 8;
#else
    time.hour = 9;
#endif
    time.minute = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    time.day++;
#endif
    FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
    EVT_UTL_FreeNPCChara(e0034Characters);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0034A", 0, 0);
    FTBL.EV_FreeAuthorPak(0, "0034");
    FTBL.HLib_DestroyTask(parent->self);
    if (g_currentMap == AREA_0034_WTA0) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_scenQueueLoad(g_actNumber, AREA_0034_WB00, 1);
#else
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('W','B','B','K'), 1);
#endif
    } else {
        if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "WTA0", 0, 0))
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "WTA0", 0, 0);
        else if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "WB00", 0, 0))
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "WB00", 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (g_entryPoint == 2)
            FTBL.EV_scenQueueLoad(g_actNumber, AREA_0034_WB00, 1);
#else
        if (g_entryPoint == 1)
            FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('W','B','B','K'), 1);
#endif
        else
            FTBL.EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
    }
}

void SetupE0034Characters(void)
{
    PrepareE0034Character(AREA_0034_RYO);
    PrepareE0034Character(AREA_0034_KUN);
    HideE0034Prop(AREA_0034_PROP('4', '7'));
    HideE0034Prop(AREA_0034_PROP('4', '4'));
    HideE0034Prop(AREA_0034_PROP('4', '6'));
    HideE0034Prop(AREA_0034_PROP('5', '0'));
    HideE0034Prop(AREA_0034_PROP('5', '1'));
    HideE0034Prop(AREA_0034_PROP('5', '2'));
    HideE0034Prop(AREA_0034_PROP('5', '3'));
    if (g_currentMap != AREA_0034_WTA0)
        #if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        HideE0034Prop(AREA_0034_PROP('4', '8'));
#else
        HideE0034Prop(SHEN_NAME4('a', 'b', '2', '7'));
#endif
    FTBL.TelCode_Enqueue();
}

void RestoreE0034Characters(void)
{
    RestoreE0034Character(AREA_0034_RYO);
    RestoreE0034Character(AREA_0034_KUN);
    ShowE0034Prop(AREA_0034_PROP('4', '7'));
    ShowE0034Prop(AREA_0034_PROP('4', '4'));
    ShowE0034Prop(AREA_0034_PROP('4', '6'));
    ShowE0034Prop(AREA_0034_PROP('5', '0'));
    ShowE0034Prop(AREA_0034_PROP('5', '1'));
    ShowE0034Prop(AREA_0034_PROP('5', '2'));
    ShowE0034Prop(AREA_0034_PROP('5', '3'));
    if (g_currentMap != AREA_0034_WTA0)
        #if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        ShowE0034Prop(AREA_0034_PROP('4', '8'));
#else
        ShowE0034Prop(SHEN_NAME4('a', 'b', '2', '7'));
#endif
    FTBL.UpdateTelephoneState();
}

void PrepareE0034Character(shen_name name)
{
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EnableCharacterDisplay(name);
    FTBL.EV_SetCharaControllerFlags(name, 1, 0);
    FTBL.EV_SetCharaControllerFlags(name, 3, 0);
#endif
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(name), 0, 8, 16);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(name), 1, 8, 16);
#endif
}

void RestoreE0034Character(shen_name name)
{
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EnableCharacterDisplay(name);
    do {
        FTBL.EV_SetCharaControllerFlags(name, 1, 1);
        FTBL.EV_SetCharaControllerFlags(name, 2, 1);
        FTBL.EV_SetCharaControllerFlags(name, 3, 1);
    } while (0);
#endif
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}

void HideE0034Prop(shen_name name)
{
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EnableCharacterDisplay(name);
    FTBL.EV_SetCharaControllerFlags(name, 1, 0);
    FTBL.EV_SetCharaControllerFlags(name, 3, 0);
#endif
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}

void ShowE0034Prop(shen_name name)
{
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EnableCharacterDisplay(name);
    do {
        FTBL.EV_SetCharaControllerFlags(name, 1, 1);
        FTBL.EV_SetCharaControllerFlags(name, 2, 1);
        FTBL.EV_SetCharaControllerFlags(name, 3, 1);
    } while (0);
#endif
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#else
#include "s2/areas/area_0034.hpp"
#include "s2/snapshot.hpp"
#include "s2/sound_program.hpp"
#include "s2/pak.hpp"
#include "s2/scene_data.hpp"

#include "s2/author.hpp"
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
#include "s2/telephone_cord.hpp"
#include "s2/ui.hpp"
#include "s2/character.hpp"
#include "s2/save.hpp"
#include "s2/screen_film.hpp"

#include <bit>

namespace shenmue::s2::areas {
namespace {

void E0034MainCallback(void *taskData);
void E0034LoopCallback(void *taskData);

// @verified - p
void E0034Init() {
}

// @verified - p
void ConfigureE0034Environment() {
    SetPlayerControlEnabled(0);
    EV_SetNewSceneIndex();
    shenSetClockAndCompassRenderTo(1);
    EV_FreeAuthorPak(1, AREA_0034_CONVERSATION);
    EV_LoadCutsceneFromCurrentScene("0034A000");
    if (g_currentMap.name == AREA_0034_AREA.name) {
        SetMapModelDataDefaultVertexShader();
        if (g_entryPoint == 1) {
            EV_ReinitLights(1);
            EV_SetLightFlagForIndex(0, 2);
            EV_SetIndexForLightEntry(0, 1);
        } else {
            EV_lightLoad(AREA_0034_0000);
            PushGlobalLightingProgram();
        }
    }
}

// @verified - p
void E0034Main(std::uintptr_t argument) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0034MainCallback, 4, 0x0b, 0x10, AREA_AUTHOR_TASK);
    AreaImmediateAuthorTaskParameter *const parent = static_cast<AreaImmediateAuthorTaskParameter *>(HLib::GetTaskParameter(task));
    parent->self = task;
    parent->state = 1;
    ConfigureE0034Environment();
    parent->selection = g_currentMap.name == AREA_0034_WTA0.name ? *reinterpret_cast<const std::int16_t *>(argument) :
                                                                   static_cast<std::int16_t>(g_entryPoint > 1 ? 0 : g_entryPoint);
    Queue_EVT_UTL_LoadNPCChara_3(AREA_0034_CHARACTERS, parent->self);
}

// @verified - p
void SetupE0034Characters() {
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, false);
    mtwkSetExtraFlag(scenFindMotionwork(AREA_0034_KUN_), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_0034_KUN_, false);
    EV_SetCharacterAlphaEnabled(AREA_0034_A047, false);
    EV_SetCharacterAlphaEnabled(AREA_0034_A044, false);
    EV_SetCharacterAlphaEnabled(AREA_0034_A046, false);
    EV_SetCharacterAlphaEnabled(AREA_0034_A050, false);
    EV_SetCharacterAlphaEnabled(AREA_0034_A051, false);
    EV_SetCharacterAlphaEnabled(AREA_0034_A052, false);
    EV_SetCharacterAlphaEnabled(AREA_0034_A053, false);
    if (g_currentMap.name != AREA_0034_WTA0.name)
        EV_SetCharacterAlphaEnabled(AREA_0034_AB27, false);
    EnqueueTelephoneCord();
}

// @verified - p
void RestoreE0034Characters() {
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 0);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, true);
    mtwkSetExtraFlag(scenFindMotionwork(AREA_0034_KUN_), 6, 0);
    EV_SetCharacterAlphaEnabled(AREA_0034_KUN_, true);
    EV_SetCharacterAlphaEnabled(AREA_0034_A047, true);
    EV_SetCharacterAlphaEnabled(AREA_0034_A044, true);
    EV_SetCharacterAlphaEnabled(AREA_0034_A046, true);
    EV_SetCharacterAlphaEnabled(AREA_0034_A050, true);
    EV_SetCharacterAlphaEnabled(AREA_0034_A051, true);
    EV_SetCharacterAlphaEnabled(AREA_0034_A052, true);
    EV_SetCharacterAlphaEnabled(AREA_0034_A053, true);
    if (g_currentMap.name != AREA_0034_WTA0.name)
        EV_SetCharacterAlphaEnabled(AREA_0034_AB27, true);
    CleanupTelephoneCord();
}

// @verified - p
void CleanupE0034(AreaImmediateAuthorTaskParameter *parent) {
    DateTime time;
    shenGetCurrentDateTime(time);
    time.hour = 9;
    time.minute = 0;
    SetCurrentDateTimeTo(time);
    for (const shen_name *character = AREA_0034_CHARACTERS; character->name != AREA_AUTHOR_INVALID.name; ++character) {
        if (ctrlGetScenarioChara(*character)) {
            EV_npcLockUnlock(*character);
            EV_npcFree(*character);
        }
    }
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("0034A"), 0);
    EV_FreeAuthorPak(0, AREA_0034_CONVERSATION);

    EV_CleanupMapControlTask();
    HLib::DestroyTask(parent->self);
    if (g_currentMap.name != AREA_0034_WTA0.name) {
        if (EV_pakUtils(PakCategory::Package, PakPackageOp::IsLoaded, reinterpret_cast<std::uintptr_t>("WTA0"), 0) != 0)
            EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("WTA0"), 0);
        else if (EV_pakUtils(PakCategory::Package, PakPackageOp::IsLoaded, reinterpret_cast<std::uintptr_t>("WB00"), 0) != 0)
            EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("WB00"), 0);
        if (g_entryPoint != 1) {
            EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
            return;
        }
    }
    EV_scenQueueLoad(g_actNumber, AREA_0034_WBBK, 1);
}

// @verified - p
void LoadE0034ScenePackages(std::int32_t selection) {
    const char *const directory = Filepath_Gen(FilepathGenMode::SceneDirectory);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(directory),
        reinterpret_cast<std::uintptr_t>(selection != 0 ? "WB00" : "WTA0"));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    if (selection != 0) {
        EV_SetObjectFlagByIndex(2, 0);
        EV_SetObjectFlagByIndex(4, 0);
    } else {
        EV_SetObjectFlagByIndex(1, 0);
        EV_SetObjectFlagByIndex(2, 1);
    }
}

// @verified - p
void E0034MainCallback(void *taskData) {
    AreaImmediateAuthorTaskParameter *const parent = static_cast<AreaImmediateAuthorTaskParameter *>(taskData);
    if (parent->state == 1) {
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0034LoopCallback, 4, 0x0b, 0x8, AREA_AUTHOR_TASK);
        AreaImmediateAuthorFrameParameter *const child = static_cast<AreaImmediateAuthorFrameParameter *>(HLib::GetTaskParameter(task));
        child->parent = parent;

        SetupE0034Characters();
        if (g_currentMap.name == AREA_0034_AREA.name)
            LoadE0034ScenePackages(parent->selection);
        else if (parent->selection == 0)
            EV_DisableCharacterDisplay(AREA_0034_TELS);
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(parent->selection == 0 ? AREA_0034_AREA.name : parent->selection));
        parent->state = 2;
    } else if (parent->state == 3)
        CleanupE0034(parent);
}

// @verified - p
void E0034LoopCallback(void *taskData) {
    const std::int32_t frame = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    if (frame == 1) {
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        SetChildObjectFlagByIndex(ctrlGetScenarioChara(AREA_AUTHOR_RYO), 1);
    } else if (frame == 221)
        SetChildObjectFlagByIndex(ctrlGetScenarioChara(AREA_AUTHOR_RYO), 0);
    if (GetCurrentAuthorId().name == AREA_0034_AREA.name) {
        if (frame == 1)
            snapSetDesc(1);
        else if (frame == 253)
            snapSetDesc(0);
    }
    if (static_cast<std::uint32_t>(EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) != 0)
        return;
    SetChildObjectFlagByIndex(ctrlGetScenarioChara(AREA_AUTHOR_RYO), 0);
    RestoreE0034Characters();
    static_cast<AreaImmediateAuthorFrameParameter *>(taskData)->parent->state = 3;
    SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    HLib::DestroyCurrentTask();
}

} // namespace

const ScriptAreaDefinition area0034ScriptDefinition{.areaId = AREA_0034_AREA, .field04 = 0, .init = E0034Init, .main = E0034Main};

} // namespace shenmue::s2::areas
#endif
