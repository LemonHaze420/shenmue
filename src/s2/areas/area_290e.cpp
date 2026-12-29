#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
typedef struct Area290EParameter {
    HLibTask *self;
    short selection, state;
} Area290EParameter;
void Update290E(void *data);
void Queue290EAuthor(Area290EParameter *parent);
void Update290EAuthorTask(void *data);
void Configure290E(void);
void Cleanup290E(Area290EParameter *parent);
void Prepare290ECharacters(void);
void Restore290ECharacters(void);
void Prepare290ECharacter(shen_name);
void Restore290ECharacter(shen_name);
static shen_name characters[] = {SHEN_NAME4('R', 'E', 'N', '_'), INVALID_CHARACTER};
void Start290E(void) __attribute__((section(".text.entry")));
#else
#include "s2/areas/area_290e.hpp"
#include "s2/input.hpp"
#include "s2/author.hpp"
#include "s2/map_assets.hpp"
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
#include "s2/event_queued.hpp"
#include "s2/model_component.hpp"
#include <bit>

#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
void Start290E(std::uintptr_t);
void Update290E(void *taskData);
std::int64_t Queue290EAuthor(Area290EParameter *parent);
void Update290EAuthorTask(void *taskData);
void Cleanup290E(Area290EParameter *parent);

// @verified - p
void Initialize290E() {}

// @verified - p
std::int64_t Update290EAuthor(Area290EAuthorParameter *child) {
    const std::int64_t result = FTBL.EV_authSceneCtrl(-1);
    if (static_cast<std::uint32_t>(result) == 0) {
        child->parent->state = g_currentMap.name == AREA_290E.name ? 0 : 3;
        mtwkSetExtraFlag(scenFindMotionwork(AREA_290E_RYO_), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_290E_RYO_, true);
        mtwkSetExtraFlag(scenFindMotionwork(AREA_290E_REN_), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_290E_REN_, true);
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        return FTBL.HLib_DestroyCurrentTask();
    }
    return result;
}

const ScriptAreaDefinition area290EScriptDefinition{.areaId = AREA_290E, .field04 = 0, .init = Initialize290E, .main = Start290E};

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Start290E(void)
#else
void Start290E(std::uintptr_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    Area290EParameter *parent;
#endif
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    task = FTBL.HLib_EnqueueTaskWithParameter(Update290E, 4, 11, sizeof(Area290EParameter), TASK_EVNT);
    parent = FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update290E, 4, 0x0b, sizeof(Area290EParameter), AUTHOR_VIEWER_TASK);
    Area290EParameter *const parent = static_cast<Area290EParameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
    parent->selection = 0;
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap == SHEN_NAME4('2', '9', '0', 'E'))
        parent->state = 0;
    else
        parent->state = 1;
    Configure290E();
    Queue_EVT_UTL_LoadNPCChara_3(characters, parent->self);
#else
    parent->state = g_currentMap.name == AREA_290E.name ? 0 : 1;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_FreeAuthorPak(1, AREA_290E_CONVERSATION);
    FTBL.EV_authSceneCtrl(-8);
    FTBL.EV_LoadCutsceneFromCurrentScene("0290A000");
    if (g_currentMap.name == AREA_290E.name) {
        FTBL.EV_SetWeatherInstruction(12, 0);
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        const Vector3 root{0.0f, 43.20000076293945f, 0.0f};
        SetLightRootPosition(root);
        for (std::uint32_t slot = 0; slot < 9; ++slot)
            SetMapModelSlotTransform(slot, &root, 0);
    }
    Queue_EVT_UTL_LoadNPCChara_3(AREA_290E_CHARACTERS, parent->self);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Update290E(void *data)
#else
void Update290E(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Area290EParameter *parent = data;
    switch (parent->state) {
    case 0: {
        unsigned int input = FTBL.EVT_GetControllerInput(0, 1);
        if (input == 1024)
#else
    Area290EParameter *const parent = static_cast<Area290EParameter *>(taskData);
    if (parent->state == 1) {
        Queue290EAuthor(parent);
    } else if (parent->state == 3) {
        Cleanup290E(parent);
    } else if (parent->state == 0) {
        const std::uint16_t input = static_cast<std::uint16_t>(EVT_GetControllerInput(0, INPUT_PRESSED));
        if (input == 1024) {
#endif
            parent->state = 1;
#if defined(SHENMUE_EVENT_OVERLAY)
        else if (input == 64) {
            parent->selection--;
#else
        } else if (input == 64) {
            parent->selection = std::bit_cast<std::int16_t>(static_cast<std::uint16_t>(static_cast<std::uint16_t>(parent->selection) - 1U));
#endif
            if (parent->selection < 0)
                parent->selection = 0;
        } else if (input == 128) {
#if defined(SHENMUE_EVENT_OVERLAY)
            parent->selection++;
#else
            parent->selection = std::bit_cast<std::int16_t>(static_cast<std::uint16_t>(static_cast<std::uint16_t>(parent->selection) + 1U));
#endif
            if (parent->selection > 0)
                parent->selection = 0;
        }
#if defined(SHENMUE_EVENT_OVERLAY)
        switch (parent->selection) {
        case 0:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0290E000.c\n");
            break;
        case 1:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0290E010.c\n");
            break;
#else
        if (parent->selection >= 0 && parent->selection <= 1) {
            EV_set_debug_text_pos(2, 4);
            EV_debug_log_to_screen(AREA_290E_DEBUG_NAMES[parent->selection]);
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
        Queue290EAuthor(parent);
        break;
    case 3:
        Cleanup290E(parent);
        break;
    }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Queue290EAuthor(Area290EParameter *parent)
#else
std::int64_t Queue290EAuthor(Area290EParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Update290EAuthorTask, 4, 11, 4, TASK_EVNT);
    *(Area290EParameter **)FTBL.HLib_GetTaskParameter(task) = parent;
    Prepare290ECharacters();
    FTBL.EV_authSceneCtrl(SHEN_NAME4('0', '2', '9', '0'));
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update290EAuthorTask, 4, 0x0b, sizeof(Area290EAuthorParameter), AUTHOR_VIEWER_TASK);
    static_cast<Area290EAuthorParameter *>(HLib::GetTaskParameter(task))->parent = parent;
    mtwkSetExtraFlag(scenFindMotionwork(AREA_290E_RYO_), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_290E_RYO_, false);
    mtwkSetExtraFlag(scenFindMotionwork(AREA_290E_REN_), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_290E_REN_, false);
    const std::int64_t result = EV_authSceneCtrl(static_cast<AuthSceneCtrl>(AREA_290E_AUTHOR.name));
#endif
    parent->state = 2;
#if !defined(SHENMUE_EVENT_OVERLAY)
    return result;
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Update290EAuthorTask(void *data)
#else
void Update290EAuthorTask(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Area290EParameter **child = data;
    if (!FTBL.EV_authSceneCtrl(-1)) {
        if (g_currentMap == SHEN_NAME4('2', '9', '0', 'E'))
            (*child)->state = 0;
        else
            (*child)->state = 3;
        Restore290ECharacters();
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentTask();
    }
#else
    Update290EAuthor(static_cast<Area290EAuthorParameter *>(taskData));
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Configure290E(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_FreeAuthorPak(1, "0290");
    FTBL.EV_authSceneCtrl(-8);
    FTBL.EV_LoadCutsceneFromCurrentScene("0290A000");
    if (g_currentMap == SHEN_NAME4('2', '9', '0', 'E')) {
        FTBL.EV_SetWeatherInstruction(12, 0);
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        {
            Vector3 root = {0, 43.2f, 0};
            int index;
            FTBL.SetLightRootPosition(&root);
            for (index = 0; index < 9; index++)
                FTBL.SetMapModelSlotTransform(index, &root, 0);
        }
    }
}
#endif
// @verified - p
void Cleanup290E(Area290EParameter *parent)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EVT_UTL_FreeNPCChara(characters);
    FTBL.EV_FreeAuthorPak(0, "0290");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0290E", 0, 0);
#else
    using enum CameraState;
    for (const shen_name *character = AREA_290E_CHARACTERS; character->name != AUTHOR_VIEWER_INVALID_CHARACTER.name; ++character) {
        if (ctrlGetScenarioChara(*character)) {
            EV_npcLockUnlock(*character);
            EV_npcFree(*character);
        }
    }
    FTBL.EV_FreeAuthorPak(0, AREA_290E_CONVERSATION);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(AREA_290E_ARCHIVE), 0);
#endif
    FTBL.EV_authSceneCtrl(-7);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_DestroyTask(parent->self);
    if (g_currentMap == SHEN_NAME4('2', '9', '0', 'E'))
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('2', '9', '0', 'E'), g_entryPoint);
    else {
        FTBL.LoadCutsceneAndSoundProgramForArea();
        EVT_AT_SetPos(RYO_CHARACTER, INVALID_CHARACTER, 213.83f, 143.2f, 147.76f, 0);
        EVT_AT_SetAng(RYO_CHARACTER, INVALID_CHARACTER, 0, 90, 0, 0);
#else
    EV_CleanupMapControlTask();
    HLib::DestroyTask(parent->self);
    if (g_currentMap.name == AREA_290E.name) {
        EV_scenQueueLoad(g_actNumber, AREA_290E, g_entryPoint);
    } else {
        sbtLoadProgram();
        EventSetPosition position{0, AREA_290E_RYO_, AUTHOR_VIEWER_INVALID_CHARACTER, {213.8300018310547f, 143.1999969482422f, 147.75999450683594f}, 0.0f};
        EVT_AT_SetPosRot(&position);
        EventSetRawAngle angle{0, AREA_290E_RYO_, AUTHOR_VIEWER_INVALID_CHARACTER, {0, 16384, 0}, 0.0f};
        EVT_AT_SetAng_Callback(&angle);
#endif
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    }
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Prepare290ECharacters(void) {
    Prepare290ECharacter(RYO_CHARACTER);
    Prepare290ECharacter(SHEN_NAME4('R', 'E', 'N', '_'));
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Restore290ECharacters(void) {
    Restore290ECharacter(RYO_CHARACTER);
    Restore290ECharacter(SHEN_NAME4('R', 'E', 'N', '_'));
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Prepare290ECharacter(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Restore290ECharacter(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas

#endif
