#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
typedef struct Area347EParameter {
    HLibTask *self;
    short selection, state;
} Area347EParameter;
void Update347E(void *data);
void Queue347EAuthor(Area347EParameter *parent);
void Update347EAuthorTask(void *data);
void Configure347E(void);
void Cleanup347E(Area347EParameter *parent);
void Prepare347ECharacters(void);
void Restore347ECharacters(void);
void Prepare347ECharacter(shen_name);
void Restore347ECharacter(shen_name);
static shen_name characters[] = {SHEN_NAME4('R', 'E', 'N', '_'), INVALID_CHARACTER};
void Start347E(void) __attribute__((section(".text.entry")));
#else
#include "s2/areas/area_347e.hpp"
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
void Start347E(std::uintptr_t);
void Update347E(void *taskData);
std::int64_t Queue347EAuthor(Area347EParameter *parent);
void Update347EAuthorTask(void *taskData);
void Cleanup347E(Area347EParameter *parent);

// @verified - p
void Initialize347E() {}

// @verified - p
std::int64_t Update347EAuthor(Area347EAuthorParameter *child) {
    const std::int16_t frame = static_cast<std::int16_t>(FTBL.EV_authSceneCtrl(-6));
    if (frame == 515)
        hmdlSetFlagsFor(ctrlGetScenarioChara(AREA_347E_RYO_), 0, 0, 12);
    else if (frame == 801)
        hmdlSetFlagsFor(ctrlGetScenarioChara(AREA_347E_RYO_), 0, 8, 16);
    const std::int64_t result = FTBL.EV_authSceneCtrl(-1);
    if (static_cast<std::uint32_t>(result) == 0) {
        hmdlSetFlagsFor(ctrlGetScenarioChara(AREA_347E_RYO_), 0, 8, 16);
        child->parent->state = g_currentMap.name == AREA_347E.name ? 0 : 3;
        mtwkSetExtraFlag(scenFindMotionwork(AREA_347E_RYO_), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_347E_RYO_, true);
        mtwkSetExtraFlag(scenFindMotionwork(AREA_347E_REN_), 6, 0);
        EV_SetCharacterAlphaEnabled(AREA_347E_REN_, true);
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        return FTBL.HLib_DestroyCurrentTask();
    }
    return result;
}

const ScriptAreaDefinition area347EScriptDefinition{.areaId = AREA_347E, .field04 = 0, .init = Initialize347E, .main = Start347E};

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Start347E(void)
#else
void Start347E(std::uintptr_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    Area347EParameter *parent;
#endif
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    task = FTBL.HLib_EnqueueTaskWithParameter(Update347E, 4, 11, sizeof(Area347EParameter), TASK_EVNT);
    parent = FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update347E, 4, 0x0b, sizeof(Area347EParameter), AUTHOR_VIEWER_TASK);
    Area347EParameter *const parent = static_cast<Area347EParameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
    parent->selection = 0;
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap == SHEN_NAME4('3', '4', '7', 'E'))
        parent->state = 0;
    else
        parent->state = 1;
    Configure347E();
    Queue_EVT_UTL_LoadNPCChara_3(characters, parent->self);
#else
    parent->state = g_currentMap.name == AREA_347E.name ? 0 : 1;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_authSceneCtrl(-8);
    FTBL.EV_LoadCutsceneFromCurrentScene("0347E000");
    FTBL.EV_FreeAuthorPak(1, AREA_347E_CONVERSATION);
    if (g_currentMap.name == AREA_347E.name) {
        FTBL.EV_SetWeatherInstruction(12, 0);
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        const Vector3 root{0.0f, 39.599998474121094f, 0.0f};
        SetLightRootPosition(root);
        for (std::uint32_t slot = 0; slot < 10; ++slot)
            SetMapModelSlotTransform(slot, &root, 0);
    }
    Queue_EVT_UTL_LoadNPCChara_3(AREA_347E_CHARACTERS, parent->self);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Update347E(void *data)
#else
void Update347E(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Area347EParameter *parent = data;
    switch (parent->state) {
    case 0: {
        unsigned int input = FTBL.EVT_GetControllerInput(0, 1);
        if (input == 1024)
#else
    Area347EParameter *const parent = static_cast<Area347EParameter *>(taskData);
    if (parent->state == 1) {
        Queue347EAuthor(parent);
    } else if (parent->state == 3) {
        Cleanup347E(parent);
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
            FTBL.DebugLogToScreen("0347E000.c\n");
            break;
        case 1:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0347E010.c\n");
            break;
#else
        if (parent->selection >= 0 && parent->selection <= 1) {
            EV_set_debug_text_pos(2, 4);
            EV_debug_log_to_screen(AREA_347E_DEBUG_NAMES[parent->selection]);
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
        Queue347EAuthor(parent);
        break;
    case 3:
        Cleanup347E(parent);
        break;
    }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Queue347EAuthor(Area347EParameter *parent)
#else
std::int64_t Queue347EAuthor(Area347EParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Update347EAuthorTask, 4, 11, 4, TASK_EVNT);
    *(Area347EParameter **)FTBL.HLib_GetTaskParameter(task) = parent;
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update347EAuthorTask, 4, 0x0b, sizeof(Area347EAuthorParameter), AUTHOR_VIEWER_TASK);
    static_cast<Area347EAuthorParameter *>(HLib::GetTaskParameter(task))->parent = parent;
#endif
    FTBL.EV_spmBeginSampleExecute(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    Prepare347ECharacters();
    FTBL.EV_authSceneCtrl(SHEN_NAME4('0', '3', '4', '7'));
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_347E_RYO_), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_347E_RYO_, false);
    mtwkSetExtraFlag(scenFindMotionwork(AREA_347E_REN_), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_347E_REN_, false);
    const std::int64_t result = EV_authSceneCtrl(static_cast<AuthSceneCtrl>(AREA_347E_AUTHOR.name));
#endif
    parent->state = 2;
#if !defined(SHENMUE_EVENT_OVERLAY)
    return result;
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Update347EAuthorTask(void *data)
#else
void Update347EAuthorTask(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Area347EParameter **child = data;
    short frame = FTBL.EV_authSceneCtrl(-6);
    switch (frame) {
    case 515:
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(RYO_CHARACTER), 0, 0, 12);
        break;
    case 801:
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(RYO_CHARACTER), 0, 8, 16);
        break;
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(RYO_CHARACTER), 0, 8, 16);
        if (g_currentMap == SHEN_NAME4('3', '4', '7', 'E'))
            (*child)->state = 0;
        else
            (*child)->state = 3;
        Restore347ECharacters();
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentTask();
    }
#else
    Update347EAuthor(static_cast<Area347EAuthorParameter *>(taskData));
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Configure347E(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_authSceneCtrl(-8);
    FTBL.EV_authSceneCtrl(-11);
    FTBL.EV_LoadCutsceneFromCurrentScene("0347E000");
    FTBL.EV_FreeAuthorPak(1, "0347");
    if (g_currentMap == SHEN_NAME4('3', '4', '7', 'E')) {
        FTBL.EV_SetWeatherInstruction(12, 0);
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        {
            Vector3 root = {0, 39.6f, 0};
            int index;
            FTBL.SetLightRootPosition(&root);
            for (index = 0; index < 10; index++)
                FTBL.SetMapModelSlotTransform(index, &root, 0);
        }
    }
}
#endif
// @verified - p
void Cleanup347E(Area347EParameter *parent)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EVT_UTL_FreeNPCChara(characters);
    FTBL.EV_FreeAuthorPak(0, "0347");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0347E", 0, 0);
#else
    using enum CameraState;
    for (const shen_name *character = AREA_347E_CHARACTERS; character->name != AUTHOR_VIEWER_INVALID_CHARACTER.name; ++character) {
        if (ctrlGetScenarioChara(*character)) {
            EV_npcLockUnlock(*character);
            EV_npcFree(*character);
        }
    }
    FTBL.EV_FreeAuthorPak(0, AREA_347E_CONVERSATION);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(AREA_347E_ARCHIVE), 0);
#endif
    FTBL.EV_authSceneCtrl(-10);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_DestroyTask(parent->self);
    if (g_currentMap == SHEN_NAME4('3', '4', '7', 'E'))
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('3', '4', '7', 'E'), g_entryPoint);
    else {
        FTBL.LoadCutsceneAndSoundProgramForArea();
        EVT_AT_SetPos(RYO_CHARACTER, INVALID_CHARACTER, 244.27f, 139.6f, 157.56f, 0);
        EVT_AT_SetAng(RYO_CHARACTER, INVALID_CHARACTER, 0, 230, 0, 0);
#else
    EV_CleanupMapControlTask();
    HLib::DestroyTask(parent->self);
    if (g_currentMap.name == AREA_347E.name) {
        EV_scenQueueLoad(g_actNumber, AREA_347E, g_entryPoint);
    } else {
        sbtLoadProgram();
        EventSetPosition position{0, AREA_347E_RYO_, AUTHOR_VIEWER_INVALID_CHARACTER, {244.27000427246094f, 139.60000610351562f, 157.55999755859375f}, 0.0f};
        EVT_AT_SetPosRot(&position);
        EventSetRawAngle angle{0, AREA_347E_RYO_, AUTHOR_VIEWER_INVALID_CHARACTER, {0, 41870, 0}, 0.0f};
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
void Prepare347ECharacters(void) {
    Prepare347ECharacter(RYO_CHARACTER);
    Prepare347ECharacter(SHEN_NAME4('R', 'E', 'N', '_'));
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Restore347ECharacters(void) {
    Restore347ECharacter(RYO_CHARACTER);
    Restore347ECharacter(SHEN_NAME4('R', 'E', 'N', '_'));
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Prepare347ECharacter(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Restore347ECharacter(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas

#endif
