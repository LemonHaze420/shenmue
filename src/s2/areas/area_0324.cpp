#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define AREA SHEN_NAME4('0', '3', '2', '4')
typedef struct Area0324Parameter {
    HLibTask *self;
    short selection, state;
} Area0324Parameter;
typedef struct Area0324AuthorParameter {
    Area0324Parameter *parent;
} Area0324AuthorParameter;
shen_name characters[] = {SHEN_NAME4('W', 'O', 'N', '_'),
                          SHEN_NAME4('R', 'E', 'N', '_'),
                          SHEN_NAME4('T', 'G', 'Y', '_'),
                          SHEN_NAME4('S', 'C', 'X', '_'),
                          SHEN_NAME4('C', 'H', 'R', '_'),
                          SHEN_NAME4('P', '0', '1', '_'),
                          -1};
void Update0324(void *data);
void Queue0324Author(Area0324Parameter *parent);
void Update0324Author(void *data);
void Configure0324(void);
void Cleanup0324(Area0324Parameter *parent);
void Prepare0324Characters(short selection);
void Restore0324Characters(short selection);
void PrepareActor(shen_name name);
void RestoreActor(shen_name name);
void PrepareProp(shen_name name);
void RestoreProp(shen_name name);
#else
#include "s2/areas/area_0324.hpp"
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
#include "s2/snapshot.hpp"
#include "s2/sound_program.hpp"
#include "s2/screen_film.hpp"

#include "s2/camera.hpp"
#include "s2/date_time.hpp"
#include "s2/event_queued.hpp"
#include "s2/load_title.hpp"
#include "s2/author.hpp"
#include "s2/fog.hpp"
#include "s2/ui.hpp"
#include <bit>

#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
void Start0324(std::uintptr_t);
void Update0324(void *taskData);
std::int64_t Queue0324Author(Area0324Parameter *parent);
std::int64_t Update0324Author(Area0324AuthorParameter *child);
void Cleanup0324(Area0324Parameter *parent);
void Prepare0324Characters(std::int16_t selection);
void Restore0324Characters(std::int16_t selection);

// @verified - p
void Initialize0324() {}

void Update0324AuthorTask(void *taskData) {
    Update0324Author(static_cast<Area0324AuthorParameter *>(taskData));
}

const ScriptAreaDefinition area0324ScriptDefinition{.areaId = AREA_0324, .field04 = 0, .init = Initialize0324, .main = Start0324};

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) Start0324(void)
#else
void Start0324(std::uintptr_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    Area0324Parameter *parent;
#endif
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    task = FTBL.HLib_EnqueueTaskWithParameter(Update0324, 4, 11, sizeof(Area0324Parameter), TASK_EVNT);
    parent = (Area0324Parameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update0324, 4, 0x0b, sizeof(Area0324Parameter), AUTHOR_VIEWER_TASK);
    Area0324Parameter *const parent = static_cast<Area0324Parameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
#if !defined(SHENMUE_EVENT_OVERLAY)
    parent->selection = 0;
#endif
    parent->state = 1;
#if defined(SHENMUE_EVENT_OVERLAY)
    parent->selection = 0;
    Configure0324();
    Queue_EVT_UTL_LoadNPCChara_3(characters, parent->self);
#else
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0324A000");
    FTBL.EV_FreeAuthorPak(1, "0324");
    FTBL.EV_FreeAuthorPak(1, "0262");
    FTBL.EV_SetWeatherInstruction(12, 0);
    EV_SetModelDataDefaultVertexShader();
    EV_lightLoad(AREA_0324_LIGHTS[0]);
    FTBL.PushGlobalLightingProgram();
    Queue_EVT_UTL_LoadNPCChara_3(AREA_0324_CHARACTERS, parent->self);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Update0324(void *data)
#else
void Update0324(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Area0324Parameter *parent = (Area0324Parameter *)data;
    switch (parent->state) {
    case 0: {
        EventDateTime time;
        FTBL.GetCurrentDateTime((DateTime *)&time);
        time.hour = FTBL.EV_GetPlayerFlag(15, 32);
        time.minute = FTBL.EV_GetPlayerFlag(15, 33);
        time.day = FTBL.EV_GetPlayerFlag(15, 34);
        time.year = FTBL.EV_GetPlayerFlag(15, 48);
        time.month = FTBL.EV_GetPlayerFlag(15, 49);
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
        FTBL.SetMapModelDataDefaultVertexShader();
        FTBL.EV_lightLoad(SHEN_NAME4('l', '0', '0', '2'));
#else
    Area0324Parameter *const parent = static_cast<Area0324Parameter *>(taskData);
    if (parent->state == 1)
        Queue0324Author(parent);
    else if (parent->state == 3)
        Cleanup0324(parent);
    else if (parent->state == 5) {
        ST_LoadTitleFade();
        HLib::SetupTimedTask(parent->self, 90);
        parent->state = 1;
    } else if (parent->state == 0) {
        DateTime time{};
        shenGetCurrentDateTime(time);
        time.hour = static_cast<std::int8_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 32));
        time.minute = static_cast<std::int8_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 33));
        time.day = static_cast<std::int8_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 34));
        time.year = static_cast<std::int8_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 48));
        time.month = static_cast<std::int8_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 49));
        SetCurrentDateTimeTo(time);
        EV_SetModelDataDefaultVertexShader();
        EV_lightLoad(AREA_0324_LIGHTS[1]);
#endif
        FTBL.PushGlobalLightingProgram();
        FTBL.EV_LoadCutsceneFromCurrentScene("0262A000");
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.qronSetFloor(-1);
        FTBL.Queue_ST_LoadTitleFadeIn(0);
        FTBL.HLib_SetupTimedTask(parent->self, 150);
#else
        SetQronFloor(-1);
        Queue_ST_LoadTitleFadeIn(shen_name{});
        HLib::SetupTimedTask(parent->self, 150);
#endif
        parent->state = 5;
#if defined(SHENMUE_EVENT_OVERLAY)
        return;
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    case 5:
        FTBL.ST_LoadTitleFade();
        FTBL.HLib_SetupTimedTask(parent->self, 90);
        parent->state = 1;
        return;
    case 1:
        Queue0324Author(parent);
        return;
    case 2:
        return;
    case 3:
        Cleanup0324(parent);
        return;
    case 4:
        return;
    }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Queue0324Author(Area0324Parameter *parent)
#else
std::int64_t Queue0324Author(Area0324Parameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Update0324Author, 4, 11, sizeof(Area0324AuthorParameter), TASK_EVNT);
    Area0324AuthorParameter *child = (Area0324AuthorParameter *)FTBL.HLib_GetTaskParameter(task);
    child->parent = parent;
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update0324AuthorTask, 4, 0x0b, sizeof(Area0324AuthorParameter), AUTHOR_VIEWER_TASK);
    static_cast<Area0324AuthorParameter *>(HLib::GetTaskParameter(task))->parent = parent;
#endif
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_spmBeginSampleExecute(0);
    Prepare0324Characters(parent->selection);
#if defined(SHENMUE_EVENT_OVERLAY)
    if (parent->selection != 0)
        FTBL.EV_authSceneCtrl(SHEN_NAME4('0', '2', '6', '2'));
    else {
#else
    if (parent->selection == 0)
#endif
        FTBL.EV_LoadAudio("0324A000", 0);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_authSceneCtrl(AREA);
    }
#else
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>((parent->selection != 0 ? AREA_0324_SECOND_AUTHOR : AREA_0324_FIRST_AUTHOR).name));
#endif
    parent->state = 2;
#if !defined(SHENMUE_EVENT_OVERLAY)
    return 2;
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Update0324Author(void *data)
#else
std::int64_t Update0324Author(Area0324AuthorParameter *child)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Area0324AuthorParameter *child = (Area0324AuthorParameter *)data;
    if (FTBL.EV_authSceneCtrl(-1))
        return;
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    Restore0324Characters(child->parent->selection);
    if (g_currentMap == AREA)
        child->parent->state = 3;
    else {
        if (child->parent->selection != 0)
#else
    if (static_cast<std::uint32_t>(FTBL.EV_authSceneCtrl(-1)) == 0) {
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        Restore0324Characters(child->parent->selection);
        if (g_currentMap.name == AREA_0324.name || child->parent->selection != 0)
#endif
            child->parent->state = 3;
        else {
#if defined(SHENMUE_EVENT_OVERLAY)
            child->parent->selection++;
#else
            child->parent->selection = 1;
#endif
            child->parent->state = 0;
        }
#if !defined(SHENMUE_EVENT_OVERLAY)
        FTBL.HLib_DestroyCurrentTask();
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_DestroyCurrentTask();
#else
    const shen_name author = GetCurrentAuthorId();
    if (author.name != AREA_0324.name)
        return author.name;
    const std::int32_t frame = static_cast<std::int32_t>(FTBL.EV_authSceneCtrl(-6));
    if (frame == 1 || frame == 120) {
        snapSetDesc(1);
        return 0;
    }
    if (frame == 96 || frame == 164) {
        snapSetDesc(0);
        return 0;
    }
    return frame - 120;
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Configure0324(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0324A000");
    FTBL.EV_FreeAuthorPak(1, "0324");
    FTBL.EV_FreeAuthorPak(1, "0262");
    FTBL.EV_SetWeatherInstruction(12, 0);
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.EV_lightLoad(SHEN_NAME4('l', '0', '0', '1'));
    FTBL.PushGlobalLightingProgram();
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Cleanup0324(Area0324Parameter *parent)
#else
void Cleanup0324(Area0324Parameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EVT_UTL_FreeNPCChara(characters);
#else
    using enum CameraState;
    for (const shen_name *character = AREA_0324_CHARACTERS; character->name != AUTHOR_VIEWER_INVALID_CHARACTER.name; ++character) {
        if (ctrlGetScenarioChara(*character)) {
            EV_npcLockUnlock(*character);
            EV_npcFree(*character);
        }
    }
#endif
    FTBL.EV_FreeAuthorPak(0, "0324");
    FTBL.EV_FreeAuthorPak(0, "0262");
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0324A", 0, 0);
    FTBL.HLib_DestroyTask(parent->self);
    if (g_currentMap == AREA)
        FTBL.EV_scenQueueLoad(g_actNumber, AREA, g_entryPoint);
    else {
        FTBL.LoadCutsceneAndSoundProgramForArea();
        EVT_AT_SetPos(RYO, -1, 215.3f, 92.8f, 129.8f, 0);
        EVT_AT_SetAng(RYO, -1, 0.0f, 270.0f, 0.0f, 0);
        FTBL.SetMapModelDataDefaultVertexShader();
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
#else
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(AREA_0324_ARCHIVE), 0);
    EV_CleanupMapControlTask();
    HLib::DestroyTask(parent->self);
    if (g_currentMap.name == AREA_0324.name) {
        EV_scenQueueLoad(g_actNumber, AREA_0324, g_entryPoint);
    } else {
        sbtLoadProgram();
        EventSetPosition position{0, AREA_0324_RYO_, AUTHOR_VIEWER_INVALID_CHARACTER, {215.3f, 92.8f, 129.8f}, 0.0f};
        EVT_AT_SetPosRot(&position);
        EventSetRawAngle angle{0, AREA_0324_RYO_, AUTHOR_VIEWER_INVALID_CHARACTER, {0, 49152, 0}, 0.0f};
        EVT_AT_SetAng_Callback(&angle);
        EV_SetModelDataDefaultVertexShader();
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
#endif
        FTBL.PushGlobalLightingProgram();
        FTBL.SetAreaFogParams();
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_spmBeginSampleExecute(0);
    }
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Prepare0324Characters(short selection)
#else
void Prepare0324Characters(std::int16_t selection)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    PrepareActor(RYO);
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_0324_RYO_), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_0324_RYO_, false);
#endif
    if (selection != 0) {
#if defined(SHENMUE_EVENT_OVERLAY)
        PrepareProp(SHEN_NAME4('a', '2', '7', '6'));
        PrepareProp(SHEN_NAME4('a', 'a', '8', '0'));
        PrepareProp(SHEN_NAME4('a', 'a', '7', '7'));
#else
        EV_SetCharacterAlphaEnabled(AREA_0324_a276, false);
        EV_SetCharacterAlphaEnabled(AREA_0324_aa80, false);
        EV_SetCharacterAlphaEnabled(AREA_0324_aa77, false);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        PrepareProp(SHEN_NAME4('a', '4', '6', '4'));
        PrepareProp(SHEN_NAME4('a', '2', '0', '2'));
        PrepareProp(SHEN_NAME4('a', '2', '0', '3'));
        PrepareProp(SHEN_NAME4('a', '2', '4', '7'));
#else
        EV_SetCharacterAlphaEnabled(AREA_0324_a464, false);
        EV_SetCharacterAlphaEnabled(AREA_0324_a202, false);
        EV_SetCharacterAlphaEnabled(AREA_0324_a203, false);
        EV_SetCharacterAlphaEnabled(AREA_0324_a247, false);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    for (i = 0; characters[i] != -1; i++)
        PrepareActor(characters[i]);
#else
    for (const shen_name *character = AREA_0324_CHARACTERS; character->name != AUTHOR_VIEWER_INVALID_CHARACTER.name; ++character) {
        mtwkSetExtraFlag(scenFindMotionwork(*character), 6, 2);
        EV_SetCharacterAlphaEnabled(*character, false);
    }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Restore0324Characters(short selection)
#else
void Restore0324Characters(std::int16_t selection)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    RestoreActor(RYO);
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_0324_RYO_), 6, 0);
    EV_SetCharacterAlphaEnabled(AREA_0324_RYO_, true);
#endif
    if (selection != 0) {
#if defined(SHENMUE_EVENT_OVERLAY)
        RestoreProp(SHEN_NAME4('a', '2', '7', '6'));
        RestoreProp(SHEN_NAME4('a', 'a', '8', '0'));
        RestoreProp(SHEN_NAME4('a', 'a', '7', '7'));
#else
        EV_SetCharacterAlphaEnabled(AREA_0324_a276, true);
        EV_SetCharacterAlphaEnabled(AREA_0324_aa80, true);
        EV_SetCharacterAlphaEnabled(AREA_0324_aa77, true);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        RestoreProp(SHEN_NAME4('a', '4', '6', '4'));
        RestoreProp(SHEN_NAME4('a', '2', '0', '2'));
        RestoreProp(SHEN_NAME4('a', '2', '0', '3'));
        RestoreProp(SHEN_NAME4('a', '2', '4', '7'));
#else
        EV_SetCharacterAlphaEnabled(AREA_0324_a464, true);
        EV_SetCharacterAlphaEnabled(AREA_0324_a202, true);
        EV_SetCharacterAlphaEnabled(AREA_0324_a203, true);
        EV_SetCharacterAlphaEnabled(AREA_0324_a247, true);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    for (i = 0; characters[i] != -1; i++)
        RestoreActor(characters[i]);
#else
    for (const shen_name *character = AREA_0324_CHARACTERS; character->name != AUTHOR_VIEWER_INVALID_CHARACTER.name; ++character) {
        mtwkSetExtraFlag(scenFindMotionwork(*character), 6, 0);
        EV_SetCharacterAlphaEnabled(*character, true);
    }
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
} // namespace shenmue::s2::areas

#endif
