#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define KUN SHEN_NAME4('K', 'U', 'N', '_')
#define SIS SHEN_NAME4('S', 'I', 'S', '_')
#define EDL SHEN_NAME4('E', 'D', 'L', '_')
#define AREA SHEN_NAME4('1', '9', '4', 'E')
#define ANP SHEN_NAME4('A', 'N', 'P', '_')
typedef struct Area194EParameter {
    HLibTask *self;
    short selection, state;
} Area194EParameter;
typedef struct Area194EAuthorParameter {
    Area194EParameter *parent;
} Area194EAuthorParameter;
shen_name characters[] = {KUN, SIS, EDL, -1};
shen_name variant0[] = {KUN, -1}, variant1[] = {SIS, -1}, variant2[] = {KUN, EDL, -1};
shen_name *variants[] = {variant0, variant1, variant2, 0};
void Update194E(void *data);
void Queue194EAuthor(Area194EParameter *parent);
void Select194EPackage(int selection);
void Update194EAuthor(void *data);
void Configure194E(void);
void Cleanup194E(Area194EParameter *parent);
void Prepare194ECharacters(short selection);
void Restore194ECharacters(short selection);
void PrepareActor(shen_name name);
void RestoreActor(shen_name name);
void PrepareProp(shen_name name);
void RestoreProp(shen_name name);
#else
#include "s2/areas/area_194e.hpp"
#include "s2/input.hpp"
#include "s2/author.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_package.hpp"
#include "s2/player.hpp"
#include "s2/npc.hpp"
#include "s2/pak.hpp"
#include "s2/scene_data.hpp"
#include "s2/sound_program.hpp"
#include "s2/screen_film.hpp"

#include "s2/camera.hpp"
#include "s2/door.hpp"
#include "s2/event_queued.hpp"
#include <bit>

#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
void Start194E(std::uintptr_t argument);
void Update194E(void *taskData);
std::int64_t Queue194EAuthor(Area194EParameter *parent);
void Select194EPackage(std::int32_t selection);
std::int64_t Update194EAuthor(Area194EAuthorParameter *child);
void Cleanup194E(Area194EParameter *parent);
void Prepare194ECharacters(std::int16_t selection);
void Restore194ECharacters(std::int16_t selection);

// @verified - p
void Initialize194E() {}

void Update194EAuthorTask(void *taskData) {
    Update194EAuthor(static_cast<Area194EAuthorParameter *>(taskData));
}

const ScriptAreaDefinition area194EScriptDefinition{.areaId = AREA_194E, .field04 = 0, .init = Initialize194E, .main = Start194E};

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) Start194E(short *argument)
#else
void Start194E(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    Area194EParameter *parent;
#endif
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    task = FTBL.HLib_EnqueueTaskWithParameter(Update194E, 4, 11, sizeof(Area194EParameter), TASK_EVNT);
    parent = (Area194EParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update194E, 4, 0x0b, sizeof(Area194EParameter), AUTHOR_VIEWER_TASK);
    Area194EParameter *const parent = static_cast<Area194EParameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
#if defined(SHENMUE_EVENT_OVERLAY)
    Configure194E();
    if (g_currentMap == AREA) {
        parent->selection = 0;
        parent->state = 0;
        Queue_EVT_UTL_LoadNPCChara_3(characters, parent->self);
#else
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_FreeAuthorPak(1, AREA_194E_CONVERSATION);
    if (g_currentMap.name == AREA_194E.name) {
        parent->selection = parent->state = 0;
        Queue_EVT_UTL_LoadNPCChara_3(AREA_194E_CHARACTERS, task);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        parent->selection = *argument;
#else
        parent->selection = *reinterpret_cast<const std::int16_t *>(argument);
#endif
        parent->state = 1;
#if defined(SHENMUE_EVENT_OVERLAY)
        Queue_EVT_UTL_LoadNPCChara_3(variants[parent->selection], parent->self);
#else
        Queue_EVT_UTL_LoadNPCChara_3(AREA_194E_VARIANTS[parent->selection], task);
#endif
    }
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Update194E(void *data)
#else
void Update194E(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Area194EParameter *parent = (Area194EParameter *)data;
    switch (parent->state) {
    case 0: {
        unsigned int input = FTBL.EVT_GetControllerInput(0, 1);
        if (input == 0x400) {
#else
    Area194EParameter *const parent = static_cast<Area194EParameter *>(taskData);
    if (parent->state == 1) {
        Queue194EAuthor(parent);
    } else if (parent->state == 3) {
        Cleanup194E(parent);
    } else if (parent->state == 0) {
        const std::uint16_t input = static_cast<std::uint16_t>(EVT_GetControllerInput(0, INPUT_PRESSED));
        if (input == 1024) {
#endif
            parent->state = 1;
            Select194EPackage(parent->selection);
#if defined(SHENMUE_EVENT_OVERLAY)
        } else if (input == 0x40) {
            parent->selection--;
#else
        } else if (input == 64) {
            parent->selection = std::bit_cast<std::int16_t>(static_cast<std::uint16_t>(static_cast<std::uint16_t>(parent->selection) - 1U));
#endif
            if (parent->selection < 0)
                parent->selection = 3;
#if defined(SHENMUE_EVENT_OVERLAY)
        } else if (input == 0x80) {
            if (++parent->selection > 3)
#else
        } else if (input == 128) {
            parent->selection = std::bit_cast<std::int16_t>(static_cast<std::uint16_t>(static_cast<std::uint16_t>(parent->selection) + 1U));
            if (parent->selection > 3)
#endif
                parent->selection = 0;
        }
#if defined(SHENMUE_EVENT_OVERLAY)
        switch (parent->selection) {
        case 0:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0194E000.c\n");
            break;
        case 1:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0194E010.c\n");
            break;
        case 2:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0194E020.c\n");
            break;
        case 3:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0194E030.c\n");
            break;
#else
        if (parent->selection >= 0 && parent->selection <= 3) {
            EV_set_debug_text_pos(2, 4);
            EV_debug_log_to_screen(AREA_194E_DEBUG_NAMES[parent->selection]);
#endif
        }
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.SetDebugScreenTextPosition(2, 5);
        FTBL.DebugLogToScreen("seqdata%x.avb\n", parent->selection);
        break;
#else
        EV_set_debug_text_pos(2, 5);
        EV_debug_log_to_screen("seqdata%x.avb\n", static_cast<std::int32_t>(parent->selection));
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    case 1:
        Queue194EAuthor(parent);
        break;
    case 3:
        Cleanup194E(parent);
        break;
    }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Queue194EAuthor(Area194EParameter *parent)
#else
std::int64_t Queue194EAuthor(Area194EParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int scenes[] = {SHEN_NAME4('1', '9', '4', 'A'), SHEN_NAME4('1', '9', '4', 'B'), SHEN_NAME4('1', '9', '4', 'C'), SHEN_NAME4('1', '9', '4', 'D')};
    Vector3 center = {232.8f, 104.5f, 178.15f};
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Update194EAuthor, 4, 11, sizeof(Area194EAuthorParameter), TASK_EVNT);
    Area194EAuthorParameter *child = (Area194EAuthorParameter *)FTBL.HLib_GetTaskParameter(task);
    child->parent = parent;
    switch (parent->selection) {
    case 0:
        if (FTBL.npcSetAreaName(ANP, &center, 5.0f, 1) == 1)
            FTBL.DebugLogToFileRemoved("NPC_AREA : TRUE\n");
        else
            FTBL.DebugLogToFileRemoved("NPC_AREA : FALSE\n");
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update194EAuthorTask, 4, 0x0b, sizeof(Area194EAuthorParameter), AUTHOR_VIEWER_TASK);
    static_cast<Area194EAuthorParameter *>(HLib::GetTaskParameter(task))->parent = parent;
    if (parent->selection == 0) {
        const Vector3 center{232.8000030517578f, 104.5f, 178.14999389648438f};
        npcSetAreaName(AREA_194E_NPC_AREA, &center, 5.0f, 1);
#endif
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.EV_LoadCutsceneFromCurrentScene("0194E000");
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    case 1:
#else
    } else if (parent->selection == 1) {
#endif
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    case 2:
        if (g_currentMap == SHEN_NAME4('W', 'T', 'A', '0'))
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('0', '0', '0', '1'));
        break;
#else
    } else if (parent->selection == 2 && g_currentMap.name == AREA_194E_HIDE_MAP.name) {
        EV_DisableCharacterDisplay(AREA_194E_LIGHT_0001);
#endif
    }
    Prepare194ECharacters(parent->selection);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_authSceneCtrl(scenes[parent->selection]);
#else
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(AREA_194E_AUTHORS[parent->selection].name));
#endif
    parent->state = 2;
#if !defined(SHENMUE_EVENT_OVERLAY)
    return 2;
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Select194EPackage(int selection)
#else
void Select194EPackage(std::int32_t selection)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "AKS1", 0, 0))
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "AKS1", 0, 0);
    if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "WN00", 0, 0))
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "WN00", 0, 0);
    if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "WNX9", 0, 0))
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "WNX9", 0, 0);
    if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "WTA0", 0, 0))
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "WTA0", 0, 0);
    FTBL.SetMapModelDataDefaultVertexShader();
    switch (selection) {
    case 0:
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"WN00", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        FTBL.EV_LoadCutsceneFromCurrentScene("0194E000");
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        break;
    case 1:
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"WNX9", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        FTBL.EV_LoadCutsceneFromCurrentScene("WNX9");
        FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '1'));
#else
    constexpr const char *packages[]{"AKS1", "WN00", "WNX9", "WTA0"};
    for (const char *package : packages) {
        if (EV_pakUtils(PakCategory::Package, PakPackageOp::IsLoaded, reinterpret_cast<std::uintptr_t>(package), 0))
            EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(package), 0);
    }
    EV_SetModelDataDefaultVertexShader();
    const char *package;
    if (selection == 0)
        package = "WN00";
    else if (selection == 1)
        package = "WNX9";
    else if (selection == 2)
        package = "WTA0";
    else if (selection == 3)
        package = "AKS1";
    else
        return;
    EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::SceneDirectory)),
                reinterpret_cast<std::uintptr_t>(package));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    if (selection == 1) {
        FTBL.EV_LoadCutsceneFromCurrentScene(package);
        EV_lightLoad(AREA_194E_LIGHT_0001);
#endif
        FTBL.PushGlobalLightingProgram();
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    case 2:
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"WTA0", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
#else
    } else if (selection == 2) {
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
#endif
        FTBL.PushGlobalLightingProgram();
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_LoadCutsceneFromCurrentScene("WTA0");
        break;
    case 3:
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"AKS1", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        FTBL.EV_LoadCutsceneFromCurrentScene("AKS1");
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        break;
#else
        FTBL.EV_LoadCutsceneFromCurrentScene(package);
    } else {
        FTBL.EV_LoadCutsceneFromCurrentScene(selection == 0 ? "0194E000" : package);
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
#endif
    }
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Update194EAuthor(void *data)
#else
std::int64_t Update194EAuthor(Area194EAuthorParameter *child)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Area194EAuthorParameter *child = (Area194EAuthorParameter *)data;
    if (!FTBL.EV_authSceneCtrl(-1)) {
        if (g_currentMap == AREA)
            child->parent->state = 0;
        else
            child->parent->state = 3;
#else
    const std::int64_t result = FTBL.EV_authSceneCtrl(-1);
    if (static_cast<std::uint32_t>(result) == 0) {
        child->parent->state = g_currentMap.name == AREA_194E.name ? 0 : 3;
#endif
        Restore194ECharacters(child->parent->selection);
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.HLib_DestroyCurrentTask();
#else
        return FTBL.HLib_DestroyCurrentTask();
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    return result;
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Configure194E(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_FreeAuthorPak(1, "0194");
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Cleanup194E(Area194EParameter *parent)
#else
void Cleanup194E(Area194EParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap == AREA) {
        EVT_UTL_FreeNPCChara(characters);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0194E", 0, 0);
    } else {
        EVT_UTL_FreeNPCChara(variants[parent->selection]);
        switch (parent->selection) {
        case 0:
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0194E1", 0, 0);
            break;
        case 1:
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0194E2", 0, 0);
            break;
        case 2:
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0194E3", 0, 0);
            break;
#else
    using enum CameraState;
    const shen_name *character = g_currentMap.name == AREA_194E.name ? AREA_194E_CHARACTERS : AREA_194E_VARIANTS[parent->selection];
    for (; character->name != AUTHOR_VIEWER_INVALID_CHARACTER.name; ++character) {
        if (ctrlGetScenarioChara(*character)) {
            EV_npcLockUnlock(*character);
            EV_npcFree(*character);
#endif
        }
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_FreeAuthorPak(0, "0194");
    if (g_currentMap == AREA) {
        FTBL.HLib_DestroyTask(parent->self);
        FTBL.EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
        return;
#else
    const char *archive = nullptr;
    if (g_currentMap.name == AREA_194E.name)
        archive = "0194E";
    else if (parent->selection == 0)
        archive = "0194E1";
    else if (parent->selection == 1)
        archive = "0194E2";
    else if (parent->selection == 2)
        archive = "0194E3";
    if (archive)
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(archive), 0);
    FTBL.EV_FreeAuthorPak(0, AREA_194E_CONVERSATION);
    EV_CleanupMapControlTask();
    if (g_currentMap.name == AREA_194E.name) {
        HLib::DestroyTask(parent->self);
        EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
    } else {
        ExecuteCleanupFuncForAreaWithCachedScene();
        EventSetPosition position{0, AREA_194E_RYO_, AUTHOR_VIEWER_INVALID_CHARACTER, {}, 0.0f};
        if (parent->selection == 0) {
            npcSetAreaName(AREA_194E_NPC_AREA, nullptr, 0.0f, 0);
            position.position = {231.36000061035156f, 104.5f, 178.9499969482422f};
            EVT_AT_SetPosRot(&position);
            EVT_AT_SetAng_Enqueue(AREA_194E_RYO_, AUTHOR_VIEWER_INVALID_CHARACTER, 0.0f, 0.0f, 0.0f, 0);
        } else if (parent->selection == 1) {
            FTBL.EV_NPC_NewLoadSw_0(1);
            doorLoadAuthorSilently(shen_name{});
            FTBL.EV_LoadCutsceneFromCurrentScene("WN00");
            ExecuteCleanupFuncForAreaWithCachedScene();
            position.position = {230.86000061035156f, 104.5f, 174.3000030517578f};
            EVT_AT_SetPosRot(&position);
            EVT_AT_SetAng_Enqueue(AREA_194E_RYO_, AUTHOR_VIEWER_INVALID_CHARACTER, 0.0f, 90.0f, 0.0f, 0);
        } else if (parent->selection == 2) {
            EV_EnableCharacterDisplay(AREA_194E_LIGHT_0001);
            FTBL.EV_NPC_NewLoadSw_0(1);
            position.position = {231.6999969482422f, 111.80999755859375f, 222.97999572753906f};
            EVT_AT_SetPosRot(&position);
            EVT_AT_SetAng_Enqueue(AREA_194E_RYO_, AUTHOR_VIEWER_INVALID_CHARACTER, 0.0f, 0.0f, 0.0f, 0);
        }
        HLib::DestroyTask(parent->self);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_spmBeginSampleExecute(0);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.ExecuteCleanupFuncForAreaWithCachedScene();
    switch (parent->selection) {
    case 0:
        FTBL.npcSetAreaName(ANP, 0, 0, 0);
        EVT_AT_SetPos(RYO, -1, 231.36f, 104.5f, 178.95f, 0);
        EVT_AT_SetAng(RYO, -1, 0, 0, 0, 0);
        break;
    case 1:
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.LeaveDoorSubscene(0);
        FTBL.EV_LoadCutsceneFromCurrentScene("WN00");
        FTBL.ExecuteCleanupFuncForAreaWithCachedScene();
        EVT_AT_SetPos(RYO, -1, 230.86f, 104.5f, 174.3f, 0);
        EVT_AT_SetAng(RYO, -1, 0, 90, 0, 0);
        break;
    case 2:
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('0', '0', '0', '1'));
        FTBL.EV_NPC_NewLoadSw_0(1);
        EVT_AT_SetPos(RYO, -1, 231.7f, 111.81f, 222.98f, 0);
        EVT_AT_SetAng(RYO, -1, 0, 0, 0, 0);
        break;
    }
    FTBL.HLib_DestroyTask(parent->self);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_spmBeginSampleExecute(0);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Prepare194ECharacters(short selection)
#else
void Prepare194ECharacters(std::int16_t selection)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    PrepareActor(RYO);
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_194E_RYO_), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_194E_RYO_, false);
#endif
    switch (selection) {
    case 0:
#if defined(SHENMUE_EVENT_OVERLAY)
        PrepareActor(KUN);
#else
        mtwkSetExtraFlag(scenFindMotionwork(AREA_194E_KUN_), 6, 2);
        EV_SetCharacterAlphaEnabled(AREA_194E_KUN_, false);
#endif
        break;
    case 1:
#if defined(SHENMUE_EVENT_OVERLAY)
        PrepareActor(SIS);
        PrepareProp(SHEN_NAME4('a', 'a', '7', '6'));
#else
        mtwkSetExtraFlag(scenFindMotionwork(AREA_194E_SIS_), 6, 2);
        EV_SetCharacterAlphaEnabled(AREA_194E_SIS_, false);
        EV_SetCharacterAlphaEnabled(AREA_194E_aa76, false);
#endif
        break;
    case 2:
#if defined(SHENMUE_EVENT_OVERLAY)
        PrepareActor(KUN);
        PrepareProp(SHEN_NAME4('a', '0', '4', '4'));
        PrepareProp(SHEN_NAME4('a', '0', '4', '6'));
        PrepareProp(SHEN_NAME4('a', 'a', '7', '6'));
#else
        mtwkSetExtraFlag(scenFindMotionwork(AREA_194E_KUN_), 6, 2);
        EV_SetCharacterAlphaEnabled(AREA_194E_KUN_, false);
        EV_SetCharacterAlphaEnabled(AREA_194E_a044, false);
        EV_SetCharacterAlphaEnabled(AREA_194E_a046, false);
        EV_SetCharacterAlphaEnabled(AREA_194E_aa76, false);
#endif
        break;
    case 3:
#if defined(SHENMUE_EVENT_OVERLAY)
        PrepareActor(KUN);
        PrepareActor(EDL);
#else
        mtwkSetExtraFlag(scenFindMotionwork(AREA_194E_KUN_), 6, 2);
        EV_SetCharacterAlphaEnabled(AREA_194E_KUN_, false);
        mtwkSetExtraFlag(scenFindMotionwork(AREA_194E_EDL_), 6, 2);
        EV_SetCharacterAlphaEnabled(AREA_194E_EDL_, false);
        break;
    default:
#endif
        break;
    }
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Restore194ECharacters(short selection)
#else
void Restore194ECharacters(std::int16_t selection)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    PrepareActor(RYO);
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_194E_RYO_), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_194E_RYO_, false);
#endif
    switch (selection) {
    case 0:
#if defined(SHENMUE_EVENT_OVERLAY)
        RestoreActor(KUN);
#else
        mtwkSetExtraFlag(scenFindMotionwork(AREA_194E_KUN_), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_194E_KUN_, true);
#endif
        break;
    case 1:
#if defined(SHENMUE_EVENT_OVERLAY)
        RestoreActor(SIS);
        RestoreProp(SHEN_NAME4('a', 'a', '7', '6'));
#else
        mtwkSetExtraFlag(scenFindMotionwork(AREA_194E_SIS_), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_194E_SIS_, true);
        EV_SetCharacterAlphaEnabled(AREA_194E_aa76, true);
#endif
        break;
    case 2:
#if defined(SHENMUE_EVENT_OVERLAY)
        RestoreActor(KUN);
        RestoreProp(SHEN_NAME4('a', '0', '4', '4'));
        RestoreProp(SHEN_NAME4('a', '0', '4', '6'));
        RestoreProp(SHEN_NAME4('a', 'a', '7', '6'));
#else
        mtwkSetExtraFlag(scenFindMotionwork(AREA_194E_KUN_), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_194E_KUN_, true);
        EV_SetCharacterAlphaEnabled(AREA_194E_a044, true);
        EV_SetCharacterAlphaEnabled(AREA_194E_a046, true);
        EV_SetCharacterAlphaEnabled(AREA_194E_aa76, true);
#endif
        break;
    case 3:
#if defined(SHENMUE_EVENT_OVERLAY)
        RestoreActor(KUN);
        RestoreActor(EDL);
#else
        mtwkSetExtraFlag(scenFindMotionwork(AREA_194E_KUN_), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_194E_KUN_, true);
        mtwkSetExtraFlag(scenFindMotionwork(AREA_194E_EDL_), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_194E_EDL_, true);
        break;
    default:
#endif
        break;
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
} // namespace shenmue::s2::areas

#endif
