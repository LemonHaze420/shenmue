#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
typedef struct AreaImmediateAuthorTaskParameter {
    HLibTask *self;
    short selection, state;
} AreaImmediateAuthorTaskParameter;
typedef struct E0015LoopParameter {
    AreaImmediateAuthorTaskParameter *parent;
} E0015LoopParameter;
typedef struct Placement {
    shen_name name;
    unsigned int motion;
    Vector3 position;
    Vector3i rotation;
} Placement;
shen_name characters0[] = {SHEN_NAME4('J', 'O', 'P', '_'),
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                           SHEN_NAME4('H', 'C', 'R', '_'),
                           SHEN_NAME4('K', 'R', 'Y', '_'),
                           SHEN_NAME4('K', 'R', 'N', '_'),
                           SHEN_NAME4('K', 'A', 'C', '_'),
                           SHEN_NAME4('M', 'K', 'R', '_'),
                           SHEN_NAME4('S', 'Y', 'S', '_'),
                           SHEN_NAME4('S', 'H', 'U', '_'),
#endif
                           -1};
shen_name characters1[] = {SHEN_NAME4('J', 'O', 'P', '_'), -1};
shen_name characters2[] = {SHEN_NAME4('T', 'N', 'Z', '_'), -1};
shen_name *characters[] = {characters0, characters1, characters2};
int reserved = 0;
void *savedAudio = 0;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
Placement placements[] = {
#include "0015_placements.inc"
    {SHEN_NAME4('E', 'N', 'D', '_'), 0xf003, {0, 0, 0}, {0, 0, 0}}};
#endif
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#define AUTHOR_AUDIO "joy"
#define FIRST_PROP SHEN_NAME4('a', '3', '9', '6')
#else
#define AUTHOR_AUDIO "0015D001"
#define FIRST_PROP SHEN_NAME4('a', 'a', '7', '9')
#endif
void MainCallback(void *data);
void QueueLoop(AreaImmediateAuthorTaskParameter *parent);
void LoopCallback(void *data);
void LoadField(int selection);
void ConfigureEnvironment(AreaImmediateAuthorTaskParameter *parent);
void Cleanup(AreaImmediateAuthorTaskParameter *parent);
void SetupCharacters(short selection);
void RestoreCharacters(short selection);
void PrepareActor(shen_name name);
void RestoreActor(shen_name name);
void PrepareProp(shen_name name);
void RestoreProp(shen_name name);
#else
#include "s2/areas/area_0015.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/door.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include <array>
#include "s2/area_names.hpp"
#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
void Main(std::uintptr_t argument);
void MainCallback(void *data);
void QueueLoop(AreaImmediateAuthorTaskParameter *parent);
void LoopCallback(void *data);
void ConfigureEnvironment(AreaImmediateAuthorTaskParameter *parent);
void Cleanup(AreaImmediateAuthorTaskParameter *parent);
void SetupCharacters(std::int16_t selection);
void RestoreCharacters(std::int16_t selection);

constexpr shen_name characters0[]{SHEN_NAME(JOP_), SHEN_NAME(HCR_), SHEN_NAME(KRY_), SHEN_NAME(KRN_),    SHEN_NAME(KAC_),
                                  SHEN_NAME(MKR_), SHEN_NAME(SYS_), SHEN_NAME(SHU_), AREA_AUTHOR_INVALID};
constexpr shen_name characters1[]{SHEN_NAME(JOP_), AREA_AUTHOR_INVALID};
constexpr shen_name characters2[]{SHEN_NAME(TNZ_), AREA_AUTHOR_INVALID};
constexpr const shen_name *characters[]{characters0, characters1, characters2};
constexpr std::array<shen_name, 5> props2{SHEN_NAME(a020) | 0x10000U, SHEN_NAME(a822) | 0x4000000U, SHEN_NAME(a005) | 0x30000U, SHEN_NAME(a003) | 0x30000U,
                                          SHEN_NAME(ab11) | 0x20000U};
struct Placement {
    shen_name name;
    std::uint16_t motion;
    Vector3 position;
    Vector3i rotation;
};
constexpr Placement placements[]{
#include "0015_placements.inc"
};
void MainCallback(void *);
void LoopCallback(void *);
// @verified - p
void InitNullsub() {}

void SetCharacters(std::int16_t selection, bool restore) {
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, restore ? 0 : 2);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, restore);
    const shen_name actor = selection == 2 ? characters2[0] : characters1[0];
    mtwkSetExtraFlag(scenFindMotionwork(actor), 6, restore ? 0 : 2);
    EV_SetCharacterAlphaEnabled(actor, restore);
    if (selection == 2) {
        for (shen_name name : props2)
            EV_SetCharacterAlphaEnabled(name, restore);
    } else {
        const shen_name prop{SHEN_NAME(aa39) | 0x40000U};
        EV_SetCharacterAlphaEnabled(prop, restore);
        if (!restore && !EV_GetShenmueFlag(255)) {
            Vector3 position{0, -1000, 1000};
            EV_scenApplyPosOrRotToPartOf(prop, 0xca, &position, nullptr, EventCharacterPartTransformMode::Absolute);
            EV_scenApplyPosOrRotToPartOf(prop, 0xcb, &position, nullptr, EventCharacterPartTransformMode::Absolute);
        }
    }
}

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) Main(short *argument)
#else
void Main(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    AreaImmediateAuthorTaskParameter *parent;
#endif
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.LoadNPCRoute("NPC_EXT0.BIN");
#endif
    task = FTBL.HLib_EnqueueTaskWithParameter(MainCallback, 4, 11, sizeof(AreaImmediateAuthorTaskParameter), TASK_EVNT);
    parent = (AreaImmediateAuthorTaskParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *task = HLib::EnqueueTaskWithParameter(MainCallback, 4, 0x0b, 0x10, AREA_AUTHOR_TASK);
    auto *parent = static_cast<AreaImmediateAuthorTaskParameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
    parent->state = 1;
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap == SHEN_NAME4('0', '0', '1', '5'))
        parent->selection = (unsigned int)g_entryPoint < 3 ? g_entryPoint : 0;
#else
    if (g_currentMap.name == SHEN_NAME(0015))
        parent->selection = static_cast<std::int16_t>(g_entryPoint > 2 ? 0 : g_entryPoint);
#endif
    else {
#if defined(SHENMUE_EVENT_OVERLAY)
        parent->selection = *argument;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (parent->selection < 2) {
            FTBL.EventFunction870(0);
            FTBL.SetScenarioFollowCharacter(0);
            FTBL.EventFunction857(0);
        }
#endif
#else
        parent->selection = *reinterpret_cast<const std::int16_t *>(argument);
        if (parent->selection <= 1) {
            ReleaseNpcScriptRouteOwner();
            SetScenarioFollowCharacter(shen_name{0});
            SetNpcColdResetMode(0);
        }
#endif
    }
    ConfigureEnvironment(parent);
    Queue_EVT_UTL_LoadNPCChara_3(characters[parent->selection], parent->self);
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void MainCallback(void *data)
#else
void MainCallback(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    AreaImmediateAuthorTaskParameter *parent = (AreaImmediateAuthorTaskParameter *)data;
    switch (parent->state) {
    case 1:
#else
    auto *parent = static_cast<AreaImmediateAuthorTaskParameter *>(data);
    if (parent->state == 1)
#endif
        QueueLoop(parent);
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    case 3:
#else
    else if (parent->state == 3)
#endif
        Cleanup(parent);
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueLoop(AreaImmediateAuthorTaskParameter *parent)
#else
void QueueLoop(AreaImmediateAuthorTaskParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int scenes[3] = {SHEN_NAME4('J', 'O', 'Y', '1'), SHEN_NAME4('J', 'O', 'Y', '2'), SHEN_NAME4('H', 'O', 'T', 'E')};
    int i;
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(LoopCallback, 4, 11, sizeof(E0015LoopParameter), TASK_EVNT);
    E0015LoopParameter *child = (E0015LoopParameter *)FTBL.HLib_GetTaskParameter(task);
    child->parent = parent;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (parent->selection == 0)
        FTBL.EV_NPC_NewLoadSw_0(1);
#endif
    if (g_currentMap == SHEN_NAME4('0', '0', '1', '5'))
        LoadField(parent->selection);
#else
    HLib::Task *task = HLib::EnqueueTaskWithParameter(LoopCallback, 4, 0x0b, 8, AREA_AUTHOR_TASK);
    *static_cast<AreaImmediateAuthorTaskParameter **>(HLib::GetTaskParameter(task)) = parent;
    if (g_currentMap.name == SHEN_NAME(0015)) {
        EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::SceneDirectory)),
                    reinterpret_cast<std::uintptr_t>(parent->selection == 2 ? "WSY0" : "WS00"));
        EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    }
#endif
    if (parent->selection == 2)
        FTBL.EV_LoadAudio("0015A020", 0);
    else if (parent->selection == 1)
#if defined(SHENMUE_EVENT_OVERLAY)
        savedAudio = FTBL.shenPlayAudioWithFlags(AUTHOR_AUDIO, 1);

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    else
        for (i = 0; placements[i].name != SHEN_NAME4('E', 'N', 'D', '_'); i++) {
            FTBL.EV_AT_SetPos(placements[i].name, 0x38000000, &placements[i].position);
            FTBL.EV_AT_SetAngY_0(placements[i].name, 0x38000000, &placements[i].rotation, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(placements[i].name), placements[i].motion, 0);
        }
#endif
#else
        shenPlayAudioWithFlags("0015D001", 1);
    else
        for (const Placement &placement : placements) {
            EV_AT_SetPos(placement.name, EventTransformFlags::AllAxes, placement.position);
            EV_AT_SetAngY(placement.name, EventTransformFlags::AllAxes, placement.rotation);
            mtwkRequestMotion(scenFindMotionwork(placement.name), placement.motion, MotionRegion::LowerBody);
        }
#endif
    FTBL.EV_spmBeginSampleExecute(0);
    SetupCharacters(parent->selection);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_authSceneCtrl(scenes[parent->selection]);
#else
    constexpr AuthSceneCtrl scenes[]{static_cast<AuthSceneCtrl>(SHEN_NAME(JOY1)), static_cast<AuthSceneCtrl>(SHEN_NAME(JOY2)),
                                     static_cast<AuthSceneCtrl>(SHEN_NAME(HOTE))};
    EV_authSceneCtrl(scenes[parent->selection]);
#endif
    parent->state = 2;
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void LoopCallback(void *data)
#else
void LoopCallback(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0015LoopParameter *child = (E0015LoopParameter *)data;
    short frame = FTBL.EV_authSceneCtrl(-6);
    if (frame == 302 && child->parent->selection == 0)
        savedAudio = FTBL.shenPlayAudioWithFlags(AUTHOR_AUDIO, 1);
    if (!FTBL.EV_authSceneCtrl(-1)) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (child->parent->selection != 2) {
            if (savedAudio)
                FTBL.hsFadeVoice(savedAudio, 30);
            FTBL.HLib_SetupTimedTask(child->parent->self, 30);
        }
#endif
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        child->parent->state = 3;
        RestoreCharacters(child->parent->selection);
        FTBL.HLib_DestroyCurrentTask();
    }
#else
    auto *parent = *static_cast<AreaImmediateAuthorTaskParameter **>(data);
    if (FTBL.EV_authSceneCtrl(-6) == 302 && parent->selection == 0)
        shenPlayAudioWithFlags("0015D001", 1);
    if (FTBL.EV_authSceneCtrl(-1))
        return;
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    parent->state = 3;
    RestoreCharacters(parent->selection);
    FTBL.HLib_DestroyCurrentTask();
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void LoadField(int selection) {
    if (selection == 2) {
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"WSY0", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    } else {
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"WS00", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    }
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void ConfigureEnvironment(AreaImmediateAuthorTaskParameter *parent)
#else
void ConfigureEnvironment(AreaImmediateAuthorTaskParameter *parent)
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
    if (g_currentMap == SHEN_NAME4('0', '0', '1', '5')) {
#else
    if (g_currentMap.name == SHEN_NAME(0015)) {
        EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::SceneDirectory)),
                    reinterpret_cast<std::uintptr_t>(parent->selection == 2 ? "0015A2" : "0015A1"));
        EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
#endif
        if (parent->selection != 2) {
#if defined(SHENMUE_EVENT_OVERLAY)
            EventDateTime time;
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"0015A1", 0);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
            FTBL.GetCurrentDateTime((DateTime *)&time);
            if (time.hour >= 19) {
                FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
#else
            DateTime time;
            shenGetCurrentDateTime(time);
            if (time.hour < 19) {
                EV_ReinitLights(1);
                EV_SetLightFlagForIndex(0, 2);
                EV_SetIndexForLightEntry(0, 1);
            } else {
                EV_lightLoad(SHEN_NAME(0000));
#endif
                FTBL.PushGlobalLightingProgram();
#if defined(SHENMUE_EVENT_OVERLAY)
            } else {
                FTBL.ReinitializeLights(1);
                FTBL.SetLightFlagForIndex(0, 2);
                FTBL.SetLightEntryIndex(0, 1);
#endif
            }
#if defined(SHENMUE_EVENT_OVERLAY)
        } else {
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"0015A2", 0);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
#endif
        }
#if defined(SHENMUE_EVENT_OVERLAY)
    } else if (g_currentMap == SHEN_NAME4('W', 'S', 'Y', '0')) {
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('f', 'u', 'n', '0'));
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('r', 'a', 'd', 'o'));
#endif
#else
    } else if (g_currentMap == AREA_WSY0) {
        EV_DisableCharacterDisplay(SHEN_NAME(fun0));
        EV_DisableCharacterDisplay(SHEN_NAME(rado));
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    if (parent->selection == 2)
        FTBL.EV_LoadCutsceneFromCurrentScene("0015A020");
    else
        FTBL.EV_LoadCutsceneFromCurrentScene("0015A000");
#else
    FTBL.EV_LoadCutsceneFromCurrentScene(parent->selection == 2 ? "0015A020" : "0015A000");
#endif
    FTBL.EV_FreeAuthorPak(1, "0015");
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void Cleanup(AreaImmediateAuthorTaskParameter *parent)
#else
void Cleanup(AreaImmediateAuthorTaskParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EVT_UTL_FreeNPCChara(characters[parent->selection]);
    if (parent->selection == 2)
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0015A2", 0, 0);
    else
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0015A1", 0, 0);
#else
    using enum CameraState;
    for (const shen_name *name = characters[parent->selection]; name->name != AREA_AUTHOR_INVALID.name; ++name)
        if (ctrlGetScenarioChara(*name)) {
            EV_npcLockUnlock(*name);
            EV_npcFree(*name);
        }
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(parent->selection == 2 ? "0015A2" : "0015A1"), 0);
#endif
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.EV_FreeAuthorPak(0, "0015");
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap == SHEN_NAME4('0', '0', '1', '5')) {
        if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "WS00", 0, 0))
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "WS00", 0, 0);
        if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "WSY0", 0, 0))
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "WSY0", 0, 0);
        FTBL.EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
    } else {
        switch (parent->selection) {
        case 0:
            FTBL.HLib_DestroyTask(parent->self);
            FTBL.LoadCutsceneAndSoundProgramForArea();
            FTBL.EV_stepSetFlags(190, 0);
            EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), -1, 79.2f, 99.9f, 164.88f, 0);
            EVT_AT_SetAng(SHEN_NAME4('R', 'Y', 'O', '_'), -1, 0, 0, 0, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.LoadNPCRoute(0);
#else
            FTBL.EventFunction857(1);
            FTBL.SetRenderClockAndCompassTo(0);
#endif
            break;
        case 1:
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.EventFunction857(1);
#endif
            FTBL.HLib_DestroyTask(parent->self);
            FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('W', 'S', 'Y', '0'), 1);
            break;
        case 2:
            FTBL.HLib_DestroyTask(parent->self);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.EV_NPC_NewLoadSw_0(1);
            FTBL.LoadCutsceneAndSoundProgramForArea();
#else
            FTBL.ExecuteCleanupFuncForAreaWithCachedScene();
            FTBL.EV_NPC_NewLoadSw_0(1);
#endif
            FTBL.EV_stepSetFlags(16, 0);
            EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), -1, 65, 98.2f, 120.35f, 0);
            EVT_AT_SetAng(SHEN_NAME4('R', 'Y', 'O', '_'), -1, 0, 270, 0, 0);
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('f', 'u', 'n', '0'));
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('r', 'a', 'd', 'o'));
#endif
            FTBL.EV_SetWeatherInstruction(12, 1);
            FTBL.EV_SetWeatherInstruction(0x780, 1);
            FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
            FTBL.PushGlobalLightingProgram();
            FTBL.CheckIsArgEquZero(1, 1);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.SetRenderClockAndCompassTo(0);
#endif
            break;
        }
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#else
    EV_CleanupMapControlTask();
    if (g_currentMap.name == SHEN_NAME(0015)) {
        for (const char *name : {"WS00", "WSY0"})
            if (EV_pakUtils(PakCategory::Package, PakPackageOp::IsLoaded, reinterpret_cast<std::uintptr_t>(name), 0))
                EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(name), 0);
        EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
        return;
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    if (parent->selection == 0) {
        HLib::DestroyTask(parent->self);
        sbtLoadProgram();
        EV_stepSetFlags(0, 190);
        EventSetPosition position{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {79.19999694824219f, 99.9000015258789f, 164.8800048828125f}, 0};
        EVT_AT_SetPosRot(&position);
        EVT_AT_SetAng_Enqueue(AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, 0, 0, 0, 0);
        SetNpcColdResetMode(1);
        FTBL.SetRenderClockAndCompassTo(0);
    } else if (parent->selection == 1) {
        SetNpcColdResetMode(1);
        HLib::DestroyTask(parent->self);
        EV_scenQueueLoad(g_actNumber, SHEN_NAME(WSY0), 1);
    } else if (parent->selection == 2) {
        HLib::DestroyTask(parent->self);
        ExecuteCleanupFuncForAreaWithCachedScene();
        FTBL.EV_NPC_NewLoadSw_0(1);
        EV_stepSetFlags(0, 16);
        EventSetPosition position{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {65, 98.19999694824219f, 120.3499984741211f}, 0};
        EVT_AT_SetPosRot(&position);
        EVT_AT_SetAng_Enqueue(AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, 0, 270, 0, 0);
        EV_EnableCharacterDisplay(SHEN_NAME(fun0));
        EV_EnableCharacterDisplay(SHEN_NAME(rado));
        FTBL.EV_SetWeatherInstruction(12, 1);
        FTBL.EV_SetWeatherInstruction(0x780, 1);
        EV_lightLoad(SHEN_NAME(0000));
        FTBL.PushGlobalLightingProgram();
        CheckIsArgEquZero(1);
        FTBL.SetRenderClockAndCompassTo(0);
    }
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupCharacters(short selection)
#else
void SetupCharacters(std::int16_t selection)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    Vector3 position = {0, -1000, 1000};
#endif
    PrepareActor(SHEN_NAME4('R', 'Y', 'O', '_'));
    if (selection != 2) {
        PrepareActor(SHEN_NAME4('J', 'O', 'P', '_'));
        PrepareProp(FIRST_PROP);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (!FTBL.EV_GetShenmueFlag(255)) {
            FTBL.scenApplyPosOrRotToChildId(FIRST_PROP, 0xca, &position, 0, 0);
            FTBL.scenApplyPosOrRotToChildId(FIRST_PROP, 0xcb, &position, 0, 0);
        }
#endif
    } else {
        PrepareActor(SHEN_NAME4('T', 'N', 'Z', '_'));
        PrepareProp(SHEN_NAME4('a', '0', '3', '0'));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        PrepareProp(SHEN_NAME4('a', '0', '3', '2'));
#else
        PrepareProp(SHEN_NAME4('a', '8', '2', '6'));
#endif
        PrepareProp(SHEN_NAME4('a', '0', '3', '5'));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        PrepareProp(SHEN_NAME4('a', '0', '3', '4'));
#endif
        PrepareProp(SHEN_NAME4('a', '0', '3', '3'));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        PrepareProp(SHEN_NAME4('a', '0', '2', '9'));
#else
        PrepareProp(SHEN_NAME4('a', 'b', '3', '1'));
#endif
    }
#else
    SetCharacters(selection, false);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreCharacters(short selection)
#else
void RestoreCharacters(std::int16_t selection)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    RestoreActor(SHEN_NAME4('R', 'Y', 'O', '_'));
    if (selection != 2) {
        RestoreActor(SHEN_NAME4('J', 'O', 'P', '_'));
        RestoreProp(FIRST_PROP);
    } else {
        RestoreActor(SHEN_NAME4('T', 'N', 'Z', '_'));
        RestoreProp(SHEN_NAME4('a', '0', '3', '0'));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        RestoreProp(SHEN_NAME4('a', '0', '3', '2'));
#else
        RestoreProp(SHEN_NAME4('a', '8', '2', '6'));
#endif
        RestoreProp(SHEN_NAME4('a', '0', '3', '5'));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        RestoreProp(SHEN_NAME4('a', '0', '3', '4'));
#endif
        RestoreProp(SHEN_NAME4('a', '0', '3', '3'));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        RestoreProp(SHEN_NAME4('a', '0', '2', '9'));
#else
        RestoreProp(SHEN_NAME4('a', 'b', '3', '1'));
#endif
    }
#else
    SetCharacters(selection, true);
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
const ScriptAreaDefinition area0015ScriptDefinition{.areaId = SHEN_NAME(0015), .field04 = 0, .init = InitNullsub, .main = Main};
} // namespace shenmue::s2::areas

#endif
