#include "s2/areas/area_0547.hpp"
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/field_collision.hpp"
#include "s2/legacy_draw.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/matrix_stack.hpp"
#include "s2/model_component.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_package.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include "s2/weather.hpp"
#include "s2/world_render.hpp"
#include <bit>
#include <cmath>
#include <cstring>

namespace shenmue::s2::areas {
namespace {
std::int32_t butterflyLimit0547, butterflyEscape0547, butterflyPaused0547;
HLib::Task *butterflyTask0547;
constexpr std::int32_t butterflySteps0547[]{546, 364, 273, 182};
constexpr float butterflySpeeds0547[]{0.036f, 0.0322f, 0.0288f};
constexpr float butterflyVerticalSpeeds0547[]{0.0125f, 0.01f, 0.005f};
constexpr float butterflyAccelerations0547[]{0.00025f, 0.0002f, 0.00015f};
float DistanceSquared0547(const Vector3 &first, const Vector3 &second) {
    return ((first.y - second.y) * (first.y - second.y) + (first.x - second.x) * (first.x - second.x)) + (first.z - second.z) * (first.z - second.z);
}
void Reset0547Camera() {
    using enum CameraState;
    camCtrlSetFovTransitionTo(true);
    camCtrlUtil(CameraUtilityMode::ResetPlayerDistance, 0);
    camCtrlSetState(Init);
}
void Restore0547Motion(shen_name character, std::uint16_t motionId, const Vector3 &position, const Vector3i &rotation) {
    MotionWork *const motion = FindMotionWork(ctrlGetScenarioChara(character));
    mtwkRequestMotion(motion, motionId, MotionRegion::LowerBody);
    EV_AT_SetPos(character, EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(character, EventTransformFlags::AllAxes, rotation, nullptr);
    mtwkSetExtraFlag(motion, 17, 0);
    mtwkSetRegionFlag(motion, 71, 0, MotionRegion::LowerBody);
    mtwkSetExtraFlag(motion, 13, 0);
}
} // namespace
void Initialize0547() {
    butterflyLimit0547 = 0;
    butterflyTask0547 = nullptr;
    butterflyEscape0547 = 0;
    butterflyPaused0547 = 0;
}
void Finish0547AuthorNoop() {
}
#else
static int butterflyLimit0547;
static HLibTask *butterflyTask0547;
static int butterflyEscape0547;
static int butterflyPaused0547;
shen_name AREA_0547_CHARACTERS[] = {AREA_0547_SIN, 0xffffffffU};
shen_name AREA_0547_AUTHORS[] = {SHEN_NAME4('A', 'T', '0', '0'), SHEN_NAME4('A', 'T', '0', '1')};
int butterflySteps0547[] = {546, 364, 273, 182};
float butterflySpeeds0547[] = {0.036f, 0.0322f, 0.0288f};
float butterflyAccelerations0547[] = {0.00025f, 0.0002f, 0.00015f};
float butterflyVerticalSpeeds0547[] = {0.0125f, 0.01f, 0.005f};
Vector3 AREA_0547_SPAWNS[] = {{96.2229996f, 101.5f, 81.0123978f}, {104.333298f, 101.5f, 84.1619034f}, {96.686203f, 101.5f, 74.691597f},
    {94.4000015f, 101.5f, 66.2751999f}, {104.333298f, 101.5f, 84.1619034f}};
shen_name AREA_0547_BUTTERFLY_MODELS[] = {SHEN_NAME4('F', 'L', '0', '0'), SHEN_NAME4('F', 'L', '0', '1'), SHEN_NAME4('F', 'L', '0', '2'),
    SHEN_NAME4('F', 'L', '0', '3'), SHEN_NAME4('F', 'L', '0', '4'), SHEN_NAME4('F', 'L', '0', '0'), SHEN_NAME4('F', 'L', '0', '0'),
    SHEN_NAME4('F', 'L', '0', '0'), SHEN_NAME4('F', 'L', '0', '1'), SHEN_NAME4('F', 'L', '0', '1'), SHEN_NAME4('F', 'L', '0', '1'),
    SHEN_NAME4('F', 'L', '0', '0'), SHEN_NAME4('F', 'L', '0', '0'), SHEN_NAME4('F', 'L', '0', '0'), SHEN_NAME4('F', 'L', '0', '0'),
    SHEN_NAME4('F', 'L', '0', '1')};
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) Start0547(int argument)
#else
void Start0547(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    Area0547Parameter *parent;
    FTBL.DebugLogToFileRemoved("0547 come come\n");
    task = FTBL.HLib_EnqueueTaskWithParameter(Update0547, 4, 11, sizeof(Area0547Parameter), TASK_EVNT);
    parent = (Area0547Parameter *)FTBL.HLib_GetTaskParameter(task);
    parent->self = task;
    parent->state = 2;
    FTBL.PTYCUtils(AREA_0547_SIN, 3, 1);
    FTBL.PTYCUtils(AREA_0547_SIN, 8, 0);
    if (g_currentMap != AREA_0547_MAP) {
        parent->motions[0] = (unsigned int)FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "0539A.MOT");
        parent->motions[1] = (unsigned int)FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "0547A.MOT");
        parent->selection = g_entryPoint != 0;
    } else {
        if (!argument) {
            butterflyTask0547 = FTBL.HLib_EnqueueTaskWithParameter(Initialize0547Butterflies, 4, 11, 116000, SHEN_NAME4('b', 'o', 'm', 'T'));
            butterflyLimit0547 = 300;
            butterflyEscape0547 = 0;
            butterflyPaused0547 = 0;
        }
        parent->selection = argument;
    }
    Queue_EVT_UTL_LoadNPCChara_3(AREA_0547_CHARACTERS, parent->self);
    Setup0547Environment();
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update0547, 4, 11, sizeof(Area0547Parameter), AREA_0547_EVENT);
    Area0547Parameter *const parent = static_cast<Area0547Parameter *>(HLib::GetTaskParameter(task));
    parent->self = task;
    parent->state = 2;
    EV_PTYCUtils(AREA_0547_SIN, 3, 1);
    EV_PTYCUtils(AREA_0547_SIN, 8, 0);
    if (g_currentMap.name == AREA_0547_MAP.name) {
        if (argument == 0) {
            butterflyTask0547 = HLib::EnqueueTaskWithParameter(Initialize0547Butterflies, 4, 11, sizeof(Area0547ButterflyParameter), AREA_0547_BUTTERFLY);
            butterflyLimit0547 = 300;
            butterflyEscape0547 = 0;
            butterflyPaused0547 = 0;
        }
        parent->selection = static_cast<std::int32_t>(argument);
    } else {
        parent->motions[0] = static_cast<std::uint32_t>(ReadMotiFromDirectory(g_actNumber, g_currentMap, "0539A.MOT"));
        parent->motions[1] = static_cast<std::uint32_t>(ReadMotiFromDirectory(g_actNumber, g_currentMap, "0547A.MOT"));
        parent->selection = g_entryPoint != 0;
    }
    Queue_EVT_UTL_LoadNPCChara_3(AREA_0547_CHARACTERS, parent->self);
    Setup0547Environment();
#endif
}

void Update0547(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Area0547Parameter *parent = (Area0547Parameter *)data;
    switch (parent->state) {
    case 2:
        Queue0547Author(parent);
        break;
    case 4:
        Cleanup0547(parent);
        break;
    }
#else
    Area0547Parameter *const parent = static_cast<Area0547Parameter *>(data);
    if (parent->state == 2)
        Queue0547Author(parent);
    else if (parent->state == 4)
        Cleanup0547(parent);
#endif
}

void Queue0547Author(Area0547Parameter *parent) {
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    Area0547AuthorParameter *child;
    task = FTBL.HLib_EnqueueTaskWithParameter(Update0547Author, 4, 11, sizeof(Area0547AuthorParameter), AREA_0547_EVENT);
    child = (Area0547AuthorParameter *)FTBL.HLib_GetTaskParameter(task);
    child->parent = parent;
    child->frame = 0;
authorReady:;
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    Prepare0547Characters();
    if (g_currentMap != AREA_0547_MAP)
        FTBL.EV_authSceneCtrl(parent->selection);
    else
        FTBL.EV_authSceneCtrl(AREA_0547_AUTHORS[parent->selection]);
    parent->state = 3;
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update0547Author, 4, 11, sizeof(Area0547AuthorParameter), AREA_0547_EVENT);
    Area0547AuthorParameter *const child = static_cast<Area0547AuthorParameter *>(HLib::GetTaskParameter(task));
    child->parent = parent;
    child->frame = 0;
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    Prepare0547Characters();
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(g_currentMap.name == AREA_0547_MAP.name ? AREA_0547_AUTHORS[parent->selection].name : parent->selection));
    parent->state = 3;
#endif
}

void Update0547Author(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 unused;
#endif
    Area0547AuthorParameter *child = (Area0547AuthorParameter *)data;
#if defined(SHENMUE_EVENT_OVERLAY)
    child->frame++;
#else
    child->frame = std::bit_cast<std::int16_t>(static_cast<std::uint16_t>(static_cast<std::uint16_t>(child->frame) + 1U));
#endif
    if (g_currentMap == AREA_0547_MAP && child->parent->selection == 0) {
#if defined(SHENMUE_EVENT_OVERLAY)
        if (child->frame >= 270)
            butterflyEscape0547 = 1;
        else
            butterflyEscape0547 = 0;
#else
        butterflyEscape0547 = child->frame >= 270;
#endif
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        Restore0547Characters();
        child->parent->state = 4;
        if (g_currentMap != AREA_0547_MAP)
            FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        else {
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.SetLoadingBusy();
#else
            Finish0547AuthorNoop();
#endif
            butterflyEscape0547 = 0;
            if (child->parent->selection == 1)
                FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        }
        FTBL.HLib_DestroyCurrentEventTask();
    }
}

void Setup0547Environment(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_FreeAuthorPak(1, "0539");
    FTBL.EV_FreeAuthorPak(1, "0547");
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    if (g_currentMap != AREA_0547_MAP) {
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
    }
}

void Cleanup0547(Area0547Parameter *parent) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 ryo = {88.900002f, 200.0f, 213.39999f};
    Vector3i ryoRotation = {0, 64170, 0};
    Vector3 shenhua = {90.0f, 200.0f, 210.5f};
    Vector3i shenhuaRotation = {0, 0, 0};
    FTBL.EV_SetWeatherInstruction(0x780, 1);
    FTBL.EV_FreeAuthorPak(0, "0539");
    FTBL.EV_FreeAuthorPak(0, "0547");
    FTBL.PTYCUtils(AREA_0547_SIN, 3, 0);
    if (g_currentMap != AREA_0547_MAP) {
        EVT_UTL_FreeNPCChara(AREA_0547_CHARACTERS);
        FTBL.DeleteMotion((void *)parent->motions[0]);
        FTBL.DeleteMotion((void *)parent->motions[1]);
        FTBL.HLib_DestroyTask(parent->self);
        FTBL.EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
    } else if (parent->selection) {
        FTBL.EV_LoadCutsceneFromCurrentScene("KWW1");
        FTBL.EV_LoadAudio("KWW1_000", 0);
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(AREA_0547_RYO), 0xf003, 0);
        ryo.y = FTBL.shenFindIntersectionWithScene(&ryo);
        FTBL.EV_AT_SetPos(AREA_0547_RYO, 0x38000000, &ryo);
        FTBL.EV_AT_SetAngY_0(AREA_0547_RYO, 0x38000000, &ryoRotation, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(AREA_0547_RYO), 17, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(AREA_0547_RYO), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(AREA_0547_RYO), 13, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(AREA_0547_SIN), 0x9502, 0);
        shenhua.y = FTBL.shenFindIntersectionWithScene(&shenhua);
        FTBL.EV_AT_SetPos(AREA_0547_SIN, 0x38000000, &shenhua);
        FTBL.EV_AT_SetAngY_0(AREA_0547_SIN, 0x38000000, &shenhuaRotation, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(AREA_0547_SIN), 17, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(AREA_0547_SIN), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(AREA_0547_SIN), 13, 0);
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.InitiateCleanupForSceneChara(AREA_0547_SIN);
        FTBL.ActivatePartyCompanion(AREA_0547_SIN);
        FTBL.PTYCUtils(AREA_0547_SIN, 3, 0);
        FTBL.shenToggleAreaFlags(3);
        FTBL.SetPlayerGameFlags(0x40, 1);
        FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(Update0547Wake, 3, 2, SHEN_NAME4('w', 'a', 'k', 'e')), 30);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlUtil(15, 0);
        FTBL.camCtrlSetState(0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(Finish0547Loading);
        FTBL.HLib_SetupTaskDelay(40);
    } else {
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.InitiateCleanupForSceneChara(AREA_0547_SIN);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlUtil(15, 0);
        FTBL.camCtrlSetState(0);
        FTBL.HLib_EnqueueTaskWithoutParameter(Update0547ButterflyControl, 4, 11, SHEN_NAME4('t', 'e', 'f', 'c'));
        FTBL.HLib_DestroyTask(parent->self);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.FinishLoading();
        FTBL.PTYCUtils(AREA_0547_SIN, 3, 0);
    }
#else
    EV_SetWeatherInstruction(0x780, 1);
    EV_FreeAuthorPak(0, "0539");
    EV_FreeAuthorPak(0, "0547");
    EV_PTYCUtils(AREA_0547_SIN, 3, 0);
    EV_CleanupMapControlTask();
    if (g_currentMap.name != AREA_0547_MAP.name) {
        for (const shen_name character : AREA_0547_CHARACTERS) {
            if (character.name == 0xffffffffU)
                break;
            if (DoesScenarioCharacterExist(character)) {
                EV_npcLockUnlock(character);
                EV_npcFree(character);
            }
        }
        DeleteMotion(std::bit_cast<std::int32_t>(parent->motions[0]));
        DeleteMotion(std::bit_cast<std::int32_t>(parent->motions[1]));
        HLib::DestroyTask(parent->self);
        EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
        return;
    }
    if (parent->selection != 0) {
        EV_LoadCutsceneFromCurrentScene("KWW1");
        EV_LoadAudio("KWW1_000", 0);
        EV_spmBeginSampleExecute();
        Vector3 ryo{88.900002f, 200.0f, 213.39999f};
        ryo.y = shenFindIntersectionWithScene(ryo, 90.0f);
        Restore0547Motion(AREA_0547_RYO, 0xf003, ryo, Vector3i{0, 64170, 0});
        Vector3 shenhua{90.0f, 200.0f, 210.5f};
        shenhua.y = shenFindIntersectionWithScene(shenhua, ryo.y);
        Restore0547Motion(AREA_0547_SIN, 0x9502, shenhua, Vector3i{});
        EV_NPC_NewLoadSw(1);
        InitiateCleanupForSceneChara(AREA_0547_SIN);
        ActivatePartyCompanion(AREA_0547_SIN);
        EV_PTYCUtils(AREA_0547_SIN, 3, 0);
        shenToggleAreaFlags(3);
        SetPlayerGameFlags(PlayerGameFlagMode::RetainMovementMode, reinterpret_cast<void *>(std::uintptr_t{1}));
        HLib::Task *const wake = HLib::EnqueueTaskWithoutParameter(Update0547Wake, 3, 2, static_cast<std::int32_t>(AREA_0547_WAKE.name));
        HLib::SetupTimedTask(wake, 30);
        Reset0547Camera();
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        HLib::SetCurrentTaskTo(Finish0547Loading);
        HLib::SetupTaskDelay(40);
    } else {
        EV_NPC_NewLoadSw(1);
        InitiateCleanupForSceneChara(AREA_0547_SIN);
        Reset0547Camera();
        HLib::EnqueueTaskWithoutParameter(Update0547ButterflyControl, 4, 11, static_cast<std::int32_t>(AREA_0547_CONTROL.name));
        HLib::DestroyTask(parent->self);
        SetPlayerControlEnabled(1);
        FinishLoading();
        EV_PTYCUtils(AREA_0547_SIN, 3, 0);
    }
#endif
}

void Update0547Wake(void *data) {
    FTBL.SetPlayerControlEnabled(1);
    FTBL.HLib_DestroyCurrentTask();
}

void Finish0547Loading(void *data) {
    Area0547Parameter *parent = (Area0547Parameter *)data;
    if (FTBL.IsScenarioBusy()) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DebugLogToFileRemoved("player mode clear\n");
#endif
        FTBL.shenToggleAreaFlags(0);
        FTBL.FinishLoading();
        FTBL.HLib_DestroyTask(parent->self);
    }
}

void Prepare0547Characters() {
#if defined(SHENMUE_EVENT_OVERLAY)
    Prepare0547Actor(AREA_0547_RYO);
    Prepare0547Actor(AREA_0547_SIN);
    Prepare0547Prop(SHEN_NAME4('a', 'a', '0', '0'));
    Prepare0547Prop(SHEN_NAME4('a', '9', '9', '6'));
    Prepare0547Prop(SHEN_NAME4('a', '9', '9', '8'));
    Prepare0547Prop(SHEN_NAME4('a', 'a', '0', '2'));
#else
    for (const shen_name character : {AREA_0547_RYO, AREA_0547_SIN}) {
        mtwkSetExtraFlag(FindMotionWork(ctrlGetScenarioChara(character)), 6, 2);
        EV_SetCharacterAlphaEnabled(character, false);
    }
    for (const shen_name prop : AREA_0547_PROPS) {
        EV_EnableCharacterDisplay(prop);
        EV_SetCharacterAlphaEnabled(prop, false);
    }
#endif
}

void Restore0547Characters() {
#if defined(SHENMUE_EVENT_OVERLAY)
    Restore0547Actor(AREA_0547_RYO);
    Restore0547Actor(AREA_0547_SIN);
    Restore0547Prop(SHEN_NAME4('a', 'a', '0', '0'));
    Restore0547Prop(SHEN_NAME4('a', '9', '9', '6'));
    Restore0547Prop(SHEN_NAME4('a', '9', '9', '8'));
    Restore0547Prop(SHEN_NAME4('a', 'a', '0', '2'));
#else
    for (const shen_name character : {AREA_0547_RYO, AREA_0547_SIN}) {
        mtwkSetExtraFlag(FindMotionWork(ctrlGetScenarioChara(character)), 6, 0);
        EV_SetCharacterAlphaEnabled(character, true);
    }
    for (const shen_name prop : AREA_0547_PROPS)
        EV_SetCharacterAlphaEnabled(prop, true);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void Prepare0547Actor(shen_name character) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void Restore0547Actor(shen_name character) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void Prepare0547Prop(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void Restore0547Prop(shen_name character) {
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif

void Initialize0547Butterflies(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Area0547Butterfly *butterflies = (Area0547Butterfly *)data;
    int index;
    for (index = 0; index < 1000; index++) {
        butterflies[index].initialDelay = FTBL.shenGetRandomInt32(90);
        butterflies[index].delay = butterflies[index].initialDelay;
        butterflies[index].state = 0;
        butterflies[index].animation = 0;
        butterflies[index].animationDelay = 0;
    }
    FTBL.DebugLogToFileRemoved("TefuTefu Init come come\n");
    FTBL.HLib_SetCurrentTaskTo(Update0547Butterflies);
#else
    Area0547ButterflyParameter *const parameter = static_cast<Area0547ButterflyParameter *>(data);
    for (Area0547Butterfly &butterfly : parameter->butterflies) {
        const std::int32_t delay = shenGetRandomInt32(90);
        butterfly.delay = delay;
        butterfly.initialDelay = delay;
        butterfly.state = 0;
        butterfly.animation = 0;
        butterfly.animationDelay = 0;
    }
    HLib::SetCurrentTaskTo(Update0547Butterflies);
#endif
}

void Update0547ButterflyControl(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    if (!FTBL.GetShouldRenderIcons(1)) {
        if (butterflyPaused0547)
            FTBL.HLib_ResolveDeferredCallback(butterflyTask0547);
        butterflyPaused0547 = 0;
    } else {
        if (!butterflyPaused0547)
            FTBL.HLib_SetupTimedTask(butterflyTask0547, 0);
        butterflyPaused0547 = 1;
    }
#else
    if (GetShouldRenderIcons(RenderIconSlot::ItemSelect)) {
        if (!butterflyPaused0547)
            HLib::SetupTimedTask(butterflyTask0547, 0);
        butterflyPaused0547 = 1;
    } else {
        if (butterflyPaused0547)
            HLib::ResolveDeferredCallback(butterflyTask0547);
        butterflyPaused0547 = 0;
    }
#endif
}

void Update0547Butterflies(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Area0547Butterfly *butterflies = (Area0547Butterfly *)data;
    Vector3 target, eye, unusedPosition, ryo, ground;
    Vector3 zero = {0, 0, 0};
    Vector3 scale = {1.0f, 1.0f, 1.0f};
    Vector3i unusedRotation = {0, 0, 0};
    Vector3i ryoRotation;
    register int index;
    int drawn;
    int choice;
    int lowerBound;
    FTBL.camCtrlGetTargetPosition(&target);
    FTBL.camCtrlGetNextCamPos(&eye);
    FTBL.camCtrlGetTargetPosition(&ground);
    ground.y = 500.0f;
    ground.y = FTBL.shenFindIntersectionWithScene(&ground);
    FTBL.GetCharaPosition(AREA_0547_RYO, -1, &ryo, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(AREA_0547_RYO, &ryoRotation, 0x40000000);
    drawn = 0;
    for (index = 0; index < 500; index++) {
        float distance;
        float screen[2];
        switch (butterflies[index].state) {
        case 0:
            if (butterflies[index].delay > 0) {
                butterflies[index].delay--;
                break;
            }
            butterflies[index].state = 1;
            {
                int yaw;
                float radius;
                choice = FTBL.shenGetRandomInt32(7);
                if (choice > 6)
                    goto regularSpawn;
                lowerBound = 5;
                SHENMUE_EVENT_OPAQUE(lowerBound);
                if (choice >= lowerBound) {
                    yaw = FTBL.shenGetRandomInt32(65536);
                    radius = FTBL.GetRandomNumberInRange(20.0f);
                    butterflies[index].position.x = FTBL.CalculateFixedSine(yaw) * radius + eye.x + 1.0f;
                    butterflies[index].position.y = butterflies[index].height = FTBL.GetRandomNumberInRange(1.0f) + (ground.y + 0.60000002f);
                    butterflies[index].position.z = FTBL.CalculateFixedCosine(yaw) * radius + eye.z + 2.0f;
                    goto finishedSpawn;
                }
            regularSpawn:
                yaw = FTBL.shenGetRandomInt32(65536);
                radius = FTBL.GetRandomNumberInRange(3.0f);
                butterflies[index].position.x = FTBL.CalculateFixedSine(yaw) * radius + AREA_0547_SPAWNS[choice].x + 1.0f;
                butterflies[index].position.y = butterflies[index].height = FTBL.GetRandomNumberInRange(1.0f) + (AREA_0547_SPAWNS[choice].y - 0.30000001f);
                butterflies[index].position.z = FTBL.CalculateFixedCosine(yaw) * radius + AREA_0547_SPAWNS[choice].z + 2.0f;
            finishedSpawn:;
            }
            butterflies[index].velocity.x = 0;
            butterflies[index].velocity.y = 0;
            butterflies[index].velocity.z = 0;
            butterflies[index].acceleration.x = 0;
            butterflies[index].acceleration.y = 0;
            butterflies[index].acceleration.z = 0;
            butterflies[index].reserved24[0] = 0;
            butterflies[index].reserved24[1] = 0;
            butterflies[index].reserved24[2] = 0;
            butterflies[index].rotation.x = 0;
            butterflies[index].rotation.y = 0;
            butterflies[index].rotation.z = 0;
            butterflies[index].delay = 0;
            butterflies[index].initialDelay = 0;
            butterflies[index].animation = 0;
            butterflies[index].animationDelay = 1;
            butterflies[index].model = AREA_0547_BUTTERFLY_MODELS[index & 15];
            butterflies[index].flightPhase = 0;
            butterflies[index].flutterPhase = 0;
            butterflies[index].flightSpeedIndex = FTBL.shenGetRandomInt32(4);
            butterflies[index].flutterSpeedIndex = FTBL.shenGetRandomInt32(4);
            break;
        case 1:
        case 2:
            butterflies[index].velocity.x = FTBL.CalculateFixedSine(butterflies[index].flightPhase) * 0.0099999998f;
            butterflies[index].velocity.z = FTBL.CalculateFixedCosine(butterflies[index].flightPhase) * 0.0099999998f;
            {
                float first = FTBL.CalculateFixedSine(butterflies[index].flutterPhase);
                float second = FTBL.CalculateFixedSine(2 * butterflies[index].flutterPhase);
                butterflies[index].position.y = butterflies[index].height + first * second * 0.1f;
            }
            butterflies[index].flightPhase += butterflySteps0547[butterflies[index].flightSpeedIndex];
            butterflies[index].flightPhase &= 65535;
            butterflies[index].flutterPhase += butterflySteps0547[butterflies[index].flutterSpeedIndex];
            butterflies[index].flutterPhase &= 65535;
            FTBL.Vector4_ProjectToScreen(&butterflies[index].position, screen);
            distance = FTBL.GetSquaredEuclideanDistance(&eye, &butterflies[index].position);
            if ((FTBL.GetSquaredEuclideanDistance(&target, &butterflies[index].position) <= 9.0f && butterflies[index].state != 3) || butterflyEscape0547) {
                if (butterflies[index].position.x < 100.0f) {
                    choice = FTBL.shenGetRandomInt32(3);
                    butterflies[index].velocity.x = FTBL.CalculateFixedSine(ryoRotation.y + 8192) * butterflySpeeds0547[choice];
                    butterflies[index].velocity.y = butterflyVerticalSpeeds0547[choice];
                    butterflies[index].velocity.z = FTBL.CalculateFixedCosine(ryoRotation.y + 8192) * butterflySpeeds0547[choice];
                    choice = FTBL.shenGetRandomInt32(3);
                    butterflies[index].acceleration.x = FTBL.CalculateFixedSine(ryoRotation.y + 21845) * butterflyAccelerations0547[choice];
                    butterflies[index].acceleration.y = 0.0000499999987f;
                    butterflies[index].acceleration.z = FTBL.CalculateFixedCosine(ryoRotation.y + 21845) * butterflyAccelerations0547[choice];
                    butterflies[index].state = 3;
                } else {
                    choice = FTBL.shenGetRandomInt32(3);
                    butterflies[index].velocity.x = FTBL.CalculateFixedSine(ryoRotation.y + 57344) * butterflySpeeds0547[choice];
                    butterflies[index].velocity.y = butterflyVerticalSpeeds0547[choice];
                    butterflies[index].velocity.z = FTBL.CalculateFixedCosine(ryoRotation.y + 57344) * butterflySpeeds0547[choice];
                    choice = FTBL.shenGetRandomInt32(3);
                    butterflies[index].acceleration.x = FTBL.CalculateFixedSine(ryoRotation.y + 43691) * butterflyAccelerations0547[choice];
                    butterflies[index].acceleration.y = 0.0000499999987f;
                    butterflies[index].acceleration.z = FTBL.CalculateFixedCosine(ryoRotation.y + 43691) * butterflyAccelerations0547[choice];
                    butterflies[index].state = 3;
                }
            }
            if (distance >= 400.0f) {
                butterflies[index].initialDelay = FTBL.shenGetRandomInt32(30);
                butterflies[index].delay = butterflies[index].initialDelay;
                butterflies[index].state = 0;
            } else if (butterflies[index].position.y >= (eye.y + target.y) * 0.5f + 5.0f) {
                butterflies[index].initialDelay = FTBL.shenGetRandomInt32(30);
                butterflies[index].delay = butterflies[index].initialDelay;
                butterflies[index].state = 0;
            }
            if (screen[0] >= 0.0f && screen[0] <= 639.0f && screen[1] >= 0.0f && screen[1] <= 479.0f && distance < 49.0f && drawn < butterflyLimit0547) {
                FTBL.UnknownScenarioCharacterAttachmentA(
                    butterflies[index].model, butterflies[index].animation, &butterflies[index].position, &butterflies[index].rotation, &scale);
                butterflies[index].animationDelay--;
                if (butterflies[index].animationDelay < 0) {
                    butterflies[index].animationDelay = 1;
                    butterflies[index].animation = (++butterflies[index].animation) & 3;
                }
                drawn++;
            }
            break;
        case 3:
            butterflies[index].flightPhase += butterflySteps0547[butterflies[index].flightSpeedIndex];
            butterflies[index].flightPhase &= 65535;
            butterflies[index].flutterPhase += butterflySteps0547[butterflies[index].flutterSpeedIndex];
            butterflies[index].flutterPhase &= 65535;
            butterflies[index].velocity.x += butterflies[index].acceleration.x;
            butterflies[index].velocity.y += butterflies[index].acceleration.y;
            butterflies[index].velocity.z += butterflies[index].acceleration.z;
            butterflies[index].position.x += butterflies[index].velocity.x;
            butterflies[index].position.y += butterflies[index].velocity.y;
            butterflies[index].position.y -= FTBL.CalculateFixedSine(20 * butterflies[index].flutterPhase) * 0.015f;
            butterflies[index].position.z += butterflies[index].velocity.z;
            FTBL.Vector4_ProjectToScreen(&butterflies[index].position, screen);
            distance = FTBL.GetSquaredEuclideanDistance(&eye, &butterflies[index].position);
            FTBL.GetSquaredEuclideanDistance(&target, &butterflies[index].position);
            if (distance >= 400.0f) {
                butterflies[index].initialDelay = FTBL.shenGetRandomInt32(30);
                butterflies[index].delay = butterflies[index].initialDelay;
                butterflies[index].state = 0;
            } else if (butterflies[index].position.y >= (eye.y + target.y) * 0.5f + 5.0f) {
                butterflies[index].initialDelay = FTBL.shenGetRandomInt32(30);
                butterflies[index].delay = butterflies[index].initialDelay;
                butterflies[index].state = 0;
            }
            if (screen[0] >= 0.0f && screen[0] <= 639.0f && screen[1] >= 0.0f && screen[1] <= 479.0f && distance < 49.0f && drawn < butterflyLimit0547) {
                FTBL.UnknownScenarioCharacterAttachmentA(
                    butterflies[index].model, butterflies[index].animation, &butterflies[index].position, &butterflies[index].rotation, &scale);
                butterflies[index].animationDelay--;
                if (butterflies[index].animationDelay < 0) {
                    butterflies[index].animationDelay = 1;
                    butterflies[index].animation = (++butterflies[index].animation) & 3;
                }
                drawn++;
            }
            break;
        }
    }
#else
    Area0547ButterflyParameter *const parameter = static_cast<Area0547ButterflyParameter *>(data);
    Vector3 target{}, eye{}, ground{}, ryo{};
    Vector3i ryoRotation{};
    camCtrlGetTargetPosition(&target);
    camCtrlGetNextCamPos(&eye);
    camCtrlGetTargetPosition(&ground);
    ground.y = 500.0f;
    ground.y = shenFindIntersectionWithScene(ground, 500.0f);
    EV_GetCharaPosition(AREA_0547_RYO, 0, &ryo, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(AREA_0547_RYO, &ryoRotation, EventTransformFlags::World);
    const Vector3 scale{1.0f, 1.0f, 1.0f};
    std::int32_t drawn = 0;
    for (std::int32_t index = 0; index < 500; ++index) {
        Area0547Butterfly &butterfly = parameter->butterflies[index];
        if (butterfly.state == 0) {
            if (butterfly.delay > 0) {
                --butterfly.delay;
                continue;
            }
            butterfly.state = 1;
            const std::int32_t spawn = shenGetRandomInt32(7);
            const std::uint16_t yaw = static_cast<std::uint16_t>(shenGetRandomInt32(65536));
            if (spawn == 5 || spawn == 6) {
                const float radius = GetRandomNumberInRange(20.0f);
                butterfly.position.x = sin_fixed16(static_cast<std::int16_t>(yaw)) * radius + eye.x + 1.0f;
                butterfly.height = GetRandomNumberInRange(1.0f) + (ground.y + 0.60000002f);
                butterfly.position.y = butterfly.height;
                butterfly.position.z = cos_fixed16(yaw) * radius + eye.z + 2.0f;
            } else {
                const float radius = GetRandomNumberInRange(3.0f);
                butterfly.position.x = sin_fixed16(static_cast<std::int16_t>(yaw)) * radius + AREA_0547_SPAWNS[spawn].x + 1.0f;
                butterfly.height = GetRandomNumberInRange(1.0f) + (AREA_0547_SPAWNS[spawn].y - 0.30000001f);
                butterfly.position.y = butterfly.height;
                butterfly.position.z = cos_fixed16(yaw) * radius + AREA_0547_SPAWNS[spawn].z + 2.0f;
            }
            butterfly.velocity = {};
            std::memset(butterfly.reserved24, 0, sizeof(butterfly.reserved24));
            butterfly.acceleration = {};
            butterfly.model = AREA_0547_BUTTERFLY_MODELS[index & 15];
            butterfly.rotation = {};
            butterfly.delay = 0;
            butterfly.initialDelay = 0;
            butterfly.animation = 0;
            butterfly.animationDelay = 1;
            butterfly.flightPhase = 0;
            butterfly.flightReserved = 0;
            butterfly.flutterPhase = 0;
            butterfly.flutterReserved = 0;
            butterfly.flightSpeedIndex = shenGetRandomInt32(4);
            butterfly.flutterSpeedIndex = shenGetRandomInt32(4);
            continue;
        }
        if (butterfly.state < 0 || butterfly.state > 3)
            continue;
        float distance;
        Vector2 screen{};
        if (butterfly.state <= 2) {
            butterfly.velocity.x = sin_fixed16(static_cast<std::int16_t>(butterfly.flightPhase)) * 0.0099999998f;
            butterfly.velocity.z = cos_fixed16(butterfly.flightPhase) * 0.0099999998f;
            const float flutter = sin_fixed16(static_cast<std::int16_t>(2U * butterfly.flutterPhase));
            const float flutterPhase = sin_fixed16(static_cast<std::int16_t>(butterfly.flutterPhase));
            butterfly.flightPhase = static_cast<std::uint16_t>(butterfly.flightPhase + butterflySteps0547[butterfly.flightSpeedIndex]);
            butterfly.flightReserved = 0;
            butterfly.position.y = flutter * flutterPhase * 0.1f + butterfly.height;
            butterfly.flutterPhase = static_cast<std::uint16_t>(butterfly.flutterPhase + butterflySteps0547[butterfly.flutterSpeedIndex]);
            butterfly.flutterReserved = 0;
            ProjectWorldToScreen(&butterfly.position, &screen);
            distance = DistanceSquared0547(eye, butterfly.position);
            if ((DistanceSquared0547(target, butterfly.position) <= 9.0f && butterfly.state != 3) || butterflyEscape0547) {
                const std::int32_t direction = butterfly.position.x >= 100.0f ? -1 : 1;
                const std::int32_t speed = shenGetRandomInt32(3);
                const std::uint16_t yaw = static_cast<std::uint16_t>(ryoRotation.y + direction * 8192);
                butterfly.velocity.x = sin_fixed16(static_cast<std::int16_t>(yaw)) * butterflySpeeds0547[speed];
                butterfly.velocity.y = butterflyVerticalSpeeds0547[speed];
                butterfly.velocity.z = cos_fixed16(yaw) * butterflySpeeds0547[speed];
                const std::int32_t acceleration = shenGetRandomInt32(3);
                const std::uint16_t escapeYaw = static_cast<std::uint16_t>(ryoRotation.y + direction * 21845);
                butterfly.acceleration.x = sin_fixed16(static_cast<std::int16_t>(escapeYaw)) * butterflyAccelerations0547[acceleration];
                butterfly.acceleration.y = 0.0000499999987f;
                butterfly.acceleration.z = cos_fixed16(escapeYaw) * butterflyAccelerations0547[acceleration];
                butterfly.state = 3;
            }
        } else {
            butterfly.velocity.x += butterfly.acceleration.x;
            butterfly.flightPhase = static_cast<std::uint16_t>(butterfly.flightPhase + butterflySteps0547[butterfly.flightSpeedIndex]);
            butterfly.velocity.y += butterfly.acceleration.y;
            butterfly.flutterPhase = static_cast<std::uint16_t>(butterfly.flutterPhase + butterflySteps0547[butterfly.flutterSpeedIndex]);
            butterfly.velocity.z += butterfly.acceleration.z;
            butterfly.flutterReserved = 0;
            butterfly.position.x += butterfly.velocity.x;
            butterfly.position.y += butterfly.velocity.y;
            butterfly.flightReserved = 0;
            butterfly.position.y -= sin_fixed16(static_cast<std::int16_t>(20U * butterfly.flutterPhase)) * 0.015f;
            butterfly.position.z += butterfly.velocity.z;
            ProjectWorldToScreen(&butterfly.position, &screen);
            distance = DistanceSquared0547(eye, butterfly.position);
            DistanceSquared0547(target, butterfly.position);
        }
        if (distance >= 400.0f || butterfly.position.y >= (target.y + eye.y) * 0.5f + 5.0f) {
            const std::int32_t delay = shenGetRandomInt32(30);
            butterfly.delay = delay;
            butterfly.initialDelay = delay;
            butterfly.state = 0;
        }
        if (screen.x >= 0.0f && screen.x <= 639.0f && screen.y >= 0.0f && screen.y <= 479.0f && distance < 49.0f && drawn < butterflyLimit0547) {
            ApplyTranslationRotationScaleXYZToCharaSibling(butterfly.model, butterfly.animation, &butterfly.position, &butterfly.rotation, &scale);
            if (--butterfly.animationDelay < 0) {
                butterfly.animationDelay = 1;
                butterfly.animation = (butterfly.animation + 1) & 3;
            }
            ++drawn;
        }
    }
#endif
}

#if !defined(SHENMUE_EVENT_OVERLAY)
const ScriptAreaDefinition area0547ScriptDefinition{AREA_0547, 0, Initialize0547, Start0547};
} // namespace shenmue::s2::areas
#endif
