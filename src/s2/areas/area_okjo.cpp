#include "s2/areas/area_okjo.hpp"
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/author.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/handcuffs.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/load_title.hpp"
#include "s2/map_assets.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/snapshot.hpp"
#include "s2/sound_program.hpp"
#include "s2/scene_data.hpp"
#include "s2/ui.hpp"
#include "s2/world_render.hpp"

namespace shenmue::s2::areas {
namespace {
struct OkjoAuthorScene {
    shen_name author, lighting;
    const char *audio;
    const char *authorPackage;
    const char *loadPackage;
    const char *releasePackage;
};
static_assert(sizeof(OkjoAuthorScene) == 40);
const OkjoAuthorScene authorScenes[5]{{OKJO_AUTHORS[0], OKJO_LIGHTS[0], "0214A000", "0214", nullptr, nullptr},
    {OKJO_AUTHORS[1], OKJO_LIGHTS[1], "0215A000", "0215", "OKJO1", "OKJO0"}, {OKJO_AUTHORS[2], OKJO_LIGHTS[2], "0216A000", "0216", "OKJO2", "OKJO1"},
    {OKJO_AUTHORS[3], OKJO_LIGHTS[3], nullptr, nullptr, nullptr, nullptr}, {OKJO_INVALID, OKJO_INVALID, nullptr, "0216", nullptr, "OKJO2"}};
const shen_name characters[2]{OKJO_REN, OKJO_INVALID};
const OkjoAuthorScene *currentScene;
void SetOkjoScreenFilm() {
    SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
}
} // namespace
#else
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define REN SHEN_NAME4('R', 'E', 'N', '_')
#define AUT0 SHEN_NAME4('A', 'U', 'T', '0')
#define AUT1 SHEN_NAME4('A', 'U', 'T', '1')
#define AUT2 SHEN_NAME4('A', 'U', 'T', '2')
#define AUT3 SHEN_NAME4('A', 'U', 'T', '3')
typedef struct OkjoAuthorScene {
    shen_name author, lighting;
    const char *audio, *authorPackage, *loadPackage, *releasePackage;
} OkjoAuthorScene;
static OkjoAuthorScene authorScenes[] = {{AUT0, SHEN_NAME4('L', 'G', 'T', '0'), "0214A000", "0214", 0, 0},
    {AUT1, SHEN_NAME4('L', 'G', 'T', '1'), "0215A000", "0215", "OKJO1", "OKJO0"}, {AUT2, SHEN_NAME4('L', 'G', 'T', '2'), "0216A000", "0216", "OKJO2", "OKJO1"},
    {AUT3, SHEN_NAME4('L', 'G', 'T', '3'), 0, 0, 0, 0}, {0xffffffffU, 0xffffffffU, 0, "0216", 0, "OKJO2"}};
static shen_name characters[] = {REN, 0xffffffffU};
const OkjoAuthorScene *currentScene;
void OKJOStartAuthor(void);
void OKJOPlayAuthorCallback(void *data);
void OKJOWaitAuthorCallback(void *data);
void OKJOWaitDisplayCallback(void *data);
void OKJOReleaseScene(void);
void OKJOSetupCharacters(void);
void OKJOReleaseCharacters(void);
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void AreaOKJOInit() {
    currentScene = nullptr;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) AreaOKJOMain(void) {
    EventDateTime date;
    HLibTask *task;
    FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf003, 0);
    FTBL.SetIsSkySetup(1);
    FTBL.GetCurrentDateTime((DateTime *)&date);
    date.hour = 21;
    date.minute = 0;
    FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&date);
    FTBL.FreeWAIR();
    FTBL.UpdateWeatherForMinute(0, 0, 0, 0);
    FTBL.UpdateWeatherForMinute(1, 0, 0, 0);
    FTBL.UpdateWeather();
    FTBL.EV_SetWeatherInstruction(12, 0);
    FTBL.EV_FreeAuthorPak(1, "0214");
    FTBL.EV_FreeAuthorPak(1, "0215");
    FTBL.EV_FreeAuthorPak(1, "0216");
    currentScene = authorScenes;
    task = FTBL.HLib_EnqueueTaskWithoutParameter(OKJOPlayAuthorCallback, 6, 11, SHEN_NAME4('o', 'k', 'j', 'o'));
    Queue_EVT_UTL_LoadNPCChara_3(characters, task);
}
#else
// @verified - p
void AreaOKJOMain(std::uintptr_t) {
    SetOkjoScreenFilm();
    SetPlayerControlEnabled(0);
    mtwkRequestMotion(scenFindMotionwork(OKJO_PLAYER), 0xf003, MotionRegion::LowerBody);
    SetIsSkySetup(1);
    DateTime date;
    shenGetCurrentDateTime(date);
    date.hour = 21;
    date.minute = 0;
    SetCurrentDateTimeTo(date);
    EV_FreeWAIR();
    EV_UpdateWeatherForMinute(0, 0, 0, 0);
    EV_UpdateWeatherForMinute(1, 0, 0, 0);
    EV_UpdateWeather();
    EV_SetWeatherInstruction(0x0c, 0);
    EV_FreeAuthorPak(1, "0214");
    EV_FreeAuthorPak(1, "0215");
    EV_FreeAuthorPak(1, "0216");
    currentScene = authorScenes;
    HLib::Task *const task = HLib::EnqueueTaskWithoutParameter(OKJOPlayAuthorCallback, 6, 0x0b, static_cast<std::int32_t>(OKJO_TASK.name));
    AssignAreaNpcLoadContext(characters, task);
    g_usingCustomAuthorCharacterList = 0;
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    if (task)
        HLib::SetupTimedTask(task, 0);
    HLib::EnqueueTaskWithoutParameter(EVT_UTL_LoadNPCChara_Callback_2, 6, 0x0b, static_cast<std::int32_t>(OKJO_LOAD_TASK.name));
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void OKJOStartAuthor(void) {
    if (currentScene->releasePackage)
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, currentScene->releasePackage, 0, 0);
    if (currentScene->loadPackage) {
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)currentScene->loadPackage, 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    }
    if (currentScene->audio)
        FTBL.EV_LoadCutsceneFromCurrentScene(currentScene->audio);
    if (currentScene->lighting) {
        FTBL.SetMapModelDataDefaultVertexShader();
        FTBL.EV_lightLoad(currentScene->lighting);
        FTBL.PushGlobalLightingProgram();
    }
    if (currentScene->author == AUT3) {
        FTBL.SetObjectFlagByIndex(0, 1);
        FTBL.SetObjectFlagByIndex(1, 0);
        FTBL.SetObjectFlagByIndex(2, 1);
        FTBL.SetObjectFlagByIndex(3, 0);
        FTBL.SetObjectFlagByIndex(4, 1);
        FTBL.SetObjectFlagByIndex(5, 0);
        FTBL.SetMapFieldDepthSlotEnabled(1, 0);
    } else
        FTBL.SetMapFieldDepthSlotEnabled(0, 0);
    if (currentScene->author == AUT1) {
        Vector3 scale = {50, 50, 50};
        FTBL.mtwkSetMotionworkScale3(SHEN_NAME4('a', '4', '1', '3'), &scale);
    }
    if (currentScene->author == AUT2) {
        EventDateTime date;
        FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
        FTBL.GetCurrentDateTime((DateTime *)&date);
        date.day++;
        date.hour = 7;
        date.minute = 0;
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&date);
        FTBL.HLib_SetCurrentTaskTo(OKJOWaitDisplayCallback);
        FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('N', 'D', 'A', 'Y'));
        FTBL.HLib_SetupTaskDelay(90);
    } else
        FTBL.EV_authSceneCtrl(currentScene->author);
}
#else
// @verified - p
void OKJOSetupCharacters() {
    const Vector4 reflector{1, .30000001f, .30000001f, .30000001f};
    EV_EnableCharacterDisplay(OKJO_PLAYER);
    EV_SetCharaControllerFlags(OKJO_PLAYER, ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(OKJO_PLAYER, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharacterAlphaEnabled(OKJO_PLAYER, false);
    EV_SetRefBoardParamsFor(OKJO_PLAYER, 1);
    SetReflectorBoardValues(ctrlGetScenarioChara(OKJO_PLAYER), reflector);
    SetReflectorBoardValues(ctrlGetScenarioChara(OKJO_REN), reflector);
    charaSetDisplayEnabledFlag(ctrlGetScenarioChara(OKJO_PLAYER), 1);
    charaSetDisplayEnabledFlag(ctrlGetScenarioChara(OKJO_REN), 1);
    Handcuffs_Attach(OKJO_PLAYER, 1, OKJO_REN, 0, .30000001f);
    for (std::int32_t i = 0; i != 6; ++i)
        EV_SetObjectFlagByIndex(i, i & 1);
}
// @verified - p
void OKJOStartAuthor() {
    if (currentScene->releasePackage)
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(currentScene->releasePackage), 0);
    if (currentScene->loadPackage) {
        EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::SceneDirectory)),
            reinterpret_cast<std::uintptr_t>(currentScene->loadPackage));
        EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    }
    if (currentScene->audio)
        EV_LoadCutsceneFromCurrentScene(currentScene->audio);
    if (currentScene->lighting.name != 0) {
        EV_SetModelDataDefaultVertexShader();
        EV_lightLoad(currentScene->lighting);
        PushGlobalLightingProgram();
    }
    std::uint32_t enabled = 0;
    if (currentScene->author.name == OKJO_AUTHORS[3].name) {
        for (std::int32_t i = 0; i != 6; ++i)
            EV_SetObjectFlagByIndex(i, (i & 1) == 0);
        enabled = 1;
    }
    SetMapFieldDepthSlotEnabled(enabled, 0);
    if (currentScene->author.name == OKJO_AUTHORS[1].name) {
        const Vector3 scale{50, 50, 50};
        mtwkSetMotionworkScale3(OKJO_SCALED_PROP, &scale);
    }
    if (currentScene->author.name == OKJO_AUTHORS[2].name) {
        SetOkjoScreenFilm();
        DateTime date;
        shenGetCurrentDateTime(date);
        ++date.day;
        date.hour = 7;
        date.minute = 0;
        SetCurrentDateTimeTo(date);
        HLib::SetCurrentTaskTo(OKJOWaitDisplayCallback);
        Queue_ST_LoadTitleFadeIn(OKJO_NEXT_DAY);
        HLib::SetupTaskDelay(90);
    } else
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(currentScene->author.name));
}
#endif

// @verified - p
void OKJOPlayAuthorCallback(void *data) {
    OKJOSetupCharacters();
    OKJOStartAuthor();
    FTBL.HLib_SetCurrentTaskTo(OKJOWaitAuthorCallback);
}

#if defined(SHENMUE_EVENT_OVERLAY)
void OKJOWaitAuthorCallback(void *data) {
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
        currentScene++;
        if (currentScene->author != 0xffffffffU)
            OKJOStartAuthor();
        else
            OKJOReleaseScene();
    }
}
#else
// @verified - p
void OKJOWaitAuthorCallback(void *) {
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        SetOkjoScreenFilm();
        ++currentScene;
        if (currentScene->author.name == OKJO_INVALID.name)
            OKJOReleaseScene();
        else
            OKJOStartAuthor();
    }
    if (currentScene->author.name == OKJO_AUTHORS[2].name) {
        const std::int32_t frame = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
        if (frame == 1) {
            snapSetDesc(1);
            SetScenarioCharacterType(OKJO_PLAYER, CharacterTypeDefault);
            SetScenarioCharacterType(OKJO_REN, CharacterTypeDefault);
        } else if (frame == 250)
            snapSetDesc(0);
    }
    if (currentScene->author.name == OKJO_AUTHORS[3].name && EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame) == 1) {
        SetScenarioCharacterType(OKJO_PLAYER, CharacterTypeStencilShadow);
        SetScenarioCharacterType(OKJO_REN, CharacterTypeStencilShadow);
    }
}
#endif

// @verified - p
void OKJOWaitDisplayCallback(void *data) {
    FTBL.ST_LoadTitleFade();
    FTBL.EV_authSceneCtrl(currentScene->author);
    FTBL.HLib_SetCurrentTaskTo(OKJOWaitAuthorCallback);
}

#if defined(SHENMUE_EVENT_OVERLAY)
void OKJOReleaseScene(void) {
    OKJOReleaseCharacters();
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, currentScene->releasePackage, 0, 0);
    FTBL.EV_FreeAuthorPak(0, "0214");
    FTBL.EV_FreeAuthorPak(0, "0215");
    FTBL.EV_FreeAuthorPak(0, "0216");
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.EV_SetWeatherInstruction(15, 0);
    FTBL.EV_SetWeatherInstruction(12, 0);
    FTBL.SetObjectFlagByIndex(1, 1);
    FTBL.SetObjectFlagByIndex(2, 0);
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.AssignLightProgram(0);
    FTBL.AssignLightProgram(2);
    FTBL.AssignLightProgram(3);
    FTBL.AssignLightProgram(4);
    FTBL.AssignLightProgram(5);
    FTBL.AssignLightParams(1, 1);
    FTBL.HLib_DestroyCurrentTask();
    FTBL.EV_stepSetFlags(315, 0);
}
void OKJOSetupCharacters(void) {
    register shen_name player __asm__("r9");
    float reflector[] = {1.0f, .3f, .3f, .3f};
    do {
        FTBL.EV_EnableCharacterDisplay(player = RYO);
    } while (0);
    FTBL.EV_SetCharaControllerFlags(player, 2, 0);
    FTBL.EV_SetCharaControllerFlags(player, 3, 0);
    FTBL.EV_SetCharacterAlphaEnabled(player, 0);
    FTBL.SetRefBoardParamsForCharaById(player, 1);
    FTBL.SetScenarioReflectorBoardValues(player, reflector);
    FTBL.SetScenarioReflectorBoardValues(REN, reflector);
    FTBL.charaSetDisplayEnabledFlag(FTBL.ctrlGetCharaByName(player), 1);
    FTBL.charaSetDisplayEnabledFlag(FTBL.ctrlGetCharaByName(REN), 1);
    FTBL.EV_cuffsAttach(player, 1, REN, 0, .3f);
    FTBL.SetObjectFlagByIndex(0, 0);
    FTBL.SetObjectFlagByIndex(1, 1);
    FTBL.SetObjectFlagByIndex(2, 0);
    FTBL.SetObjectFlagByIndex(3, 1);
    FTBL.SetObjectFlagByIndex(4, 0);
    FTBL.SetObjectFlagByIndex(5, 1);
}
void OKJOReleaseCharacters(void) {
    FTBL.EV_cuffsSetFlags();
    EVT_UTL_FreeNPCChara(characters);
}
#else
// @verified - p
void OKJOReleaseScene() {
    EV_cuffsSetFlags();
    for (const shen_name *character = characters; character->name != OKJO_INVALID.name; ++character) {
        if (ctrlGetScenarioChara(*character)) {
            EV_npcLockUnlock(*character);
            EV_npcFree(*character);
        }
    }
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(currentScene->releasePackage), 0);
    EV_FreeAuthorPak(0, "0214");
    EV_FreeAuthorPak(0, "0215");
    EV_FreeAuthorPak(0, "0216");
    EV_SetWeatherInstruction(0x780, 0);
    EV_SetWeatherInstruction(0x0f, 0);
    EV_SetWeatherInstruction(0x0c, 0);
    EV_SetObjectFlagByIndex(1, 1);
    EV_SetObjectFlagByIndex(2, 0);
    EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    AssignLightProgram(0);
    AssignLightProgram(2);
    AssignLightProgram(3);
    AssignLightProgram(4);
    AssignLightProgram(5);
    EV_AssignLightParams(1, 1);
    HLib::DestroyCurrentTask();
    EV_stepSetFlags(0, 0x13b);
}
const ScriptAreaDefinition areaOKJOScriptDefinition{.areaId = AREA_OKJO, .field04 = 0, .init = AreaOKJOInit, .main = AreaOKJOMain};
} // namespace shenmue::s2::areas
#endif
