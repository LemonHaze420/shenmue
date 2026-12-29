#include "s2/areas/area_apa0.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/event_call.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/hand.hpp"
#include "s2/hlib.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
namespace shenmue::s2::areas {
namespace {
constexpr shen_name event{SHEN_NAME(EVNT)}, ryo{SHEN_NAME(RYO_)}, target{SHEN_NAME(CGT1)}, plane{SHEN_NAME(AIRP)}, dummy{SHEN_NAME(DUMY)},
    object{SHEN_NAME(TEGM)}, invalid{0xffffffffU};
constexpr shen_name fighters[]{SHEN_NAME(SPH1), SHEN_NAME(SPH2), SHEN_NAME(SPH3), SHEN_NAME(SPH4), SHEN_NAME(SPH5)};
struct ApartmentWork {
    HLib::Task *self;
    std::int32_t mode, phase;
    std::int32_t *source;
    HLib::Task *flight;
    float farDistance;
    std::uint32_t reserved24;
};
struct MessageWork {
    const char *message;
    std::int32_t remaining;
    std::uint32_t reserved0c;
};
static_assert(sizeof(ApartmentWork) == 0x28 && offsetof(ApartmentWork, flight) == 0x18);
static_assert(sizeof(MessageWork) == 0x10);
void Loop_Callback(void *);
void Shutter_Callback(void *);
void SayNext_Callback(void *);
void FinishSay_Callback(void *);
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AreaAPA0Main(int *source) {
    HLibTask *task;
    ApartmentWork *work;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.DebugLogToFileRemoved(" APA0 Start\n");
    task = FTBL.HLib_EnqueueTaskWithParameter(Loop_Callback, 4, 11, sizeof(ApartmentWork), TASK_EVNT);
    work = FTBL.HLib_GetTaskParameter(task);
    work->mode = 0;
    work->phase = 0;
    work->source = 0;
    work->flight = 0;
    work->farDistance.bits = 0;
    work->self = task;
    work->mode = *source;
    work->source = source;
    work->farDistance.value = 0;
    FTBL.CreateEventCharacter(3, 0, APA0_TARGET);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "APA0", 0, 0);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void MessageWait_Callback(void *data) {
    auto *work = static_cast<MessageWork *>(data);
    if (work->remaining-- == 1) {
        ctrlStopSubtitles();
        HLib::DestroyCurrentTask();
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Message_Callback(void *data) {
    dbgPrintEventMessage(static_cast<MessageWork *>(data)->message);
    HLib::SetCurrentTaskTo(MessageWait_Callback);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Message(const char *text, std::int32_t delay) {
    auto *task = HLib::EnqueueTaskWithParameter(Message_Callback, 6, 0x0b, sizeof(MessageWork), event);
    HLib::SetupTimedTask(task, delay);
    auto *work = static_cast<MessageWork *>(HLib::GetTaskParameter(task));
    work->message = text;
    work->remaining = 60;
}
#endif

void Reload(ApartmentWork *work) {
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.SetScenarioCharacterKillMode(APA0_TARGET, 1);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(APA0_RYO), 0, 0);
    FTBL.camCtrlSetState(0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "APA0", 0, 0);
    FTBL.scenFreeEvent("APA0.EV3");
    if (work->farDistance.value != 0)
        FTBL.camCtrlSetFarDistance(work->farDistance.value);
    if (work->flight)
        FTBL.HLib_DestroyTask(work->flight);
    FTBL.HLib_DestroyTask(work->self);
#else
    using enum CameraState;
    EV_NPC_NewLoadSw(1);
    sbtLoadProgram();
    SetCharaKill(target, 1);
    mtwkUpdateWithPosition(scenFindMotionwork(ryo), nullptr, 0);
    camCtrlSetState(Init);
    SetPlayerControlEnabled(1);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("APA0"), 0);
    scenFreeEvent("APA0.EV3");
    if (work->farDistance != 0)
        camCtrlSetFarDistance(work->farDistance);
    if (work->flight)
        HLib::DestroyTask(work->flight);
    HLib::DestroyTask(work->self);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void Loop_Callback(void *data) {
    ApartmentWork *work = data;
    int delay = 0;
    switch (work->mode) {
    case 0:
        QueueEventMessage("ＡＰＡ０ダミーＰＡ", 30, 60);
        goto done;
    case 1:
        EVT_AT_SetCam(100, APA0_RYO, APA0_RYO, 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetMot(APA0_RYO, 0xf003, 0, 0, 0, 0);
#else
        EVT_AT_SetMot(APA0_RYO, 0xf002, 0, 0, 0, 0);
#endif
        QueueEventMessage("「赤いシャッター・・・、ここが倉庫か。」", 30, 60);
        delay += 60;
        FTBL.HLib_SetCurrentTaskTo(Shutter_Callback);
        break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 2:
        FTBL.EV_LoadCutsceneFromCurrentScene("0174E000.smp");
        work->flight = FTBL.HLib_EnqueueTaskWithoutParameter(Plane_Callback, 5, 11, TASK_EVNT);
        delay = BeginPlane_Callback(work);
        break;
#else
    case 2:
        FTBL.EV_LoadCutsceneFromCurrentScene("0174E000.smp");
        EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 0);
        if (!FTBL.EV_GetShenmueFlag(133)) {
            work->flight = FTBL.HLib_EnqueueTaskWithoutParameter(Plane_Callback, 5, 11, TASK_EVNT);
            EVT_RepeatCall((EventRepeatFunction)BeginPlane_Callback, work, 16, 1);
        } else if (!FTBL.shenGetRandomInt32(2)) {
            work->flight = FTBL.HLib_EnqueueTaskWithoutParameter(Plane_Callback, 5, 11, TASK_EVNT);
            EVT_RepeatCall((EventRepeatFunction)BeginPlane_Callback, work, 16, 1);
        } else {
            work->flight = FTBL.HLib_EnqueueTaskWithoutParameter(Fighters_Callback, 5, 11, TASK_EVNT);
            EVT_RepeatCall((EventRepeatFunction)BeginFighters_Callback, work, 16, 1);
        }
        delay = 220;
        break;
#endif
    case 3:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetMot(APA0_RYO, 0xf003, 0, 0, 0, 0);
#else
        EVT_AT_SetMot(APA0_RYO, 0xf002, 0, 0, 0, 0);
#endif
        delay = ConstructionDialogue();
        EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, delay);
        delay += 30;
        EVT_AT_SetPos(APA0_RYO, 0xffffffffU, 267.03f, 114.57f, 276.88f, delay);
        EVT_AT_SetAngY(APA0_RYO, 0xffffffffU, 0, delay);
        delay += 10;
        EVT_AT_MenCtrl(30, 255, 0, 0, 0, 0, 0, 0, 0, delay);
        delay += 30;
        work->mode = 7;
        break;
    case 4:
        delay = 80;
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(APA0_RYO), 0xf003, 0);
        FTBL.EV_FreeAuthorPak(1, "0074");
        EVT_AT_SetVoice("0074A001", 0);
        work->mode = 5;
        break;
    case 5:
        FTBL.EV_FreeAuthorPak(0, "0074");
        work->mode = 7;
        break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 6:
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(APA0_RYO), 0xf003, 0);
        EVT_AT_SetCam(120, APA0_RYO, 0xffffffffU, 0, 0, 0);
        delay = 100;
        FTBL.HLib_SetCurrentTaskTo(SayNext_Callback);
        work->mode = 7;
        break;
#else
    case 6:
        EVT_AT_SetMot(APA0_RYO, 0xf002, 0, 1, 0x40000000U, 0);
        EVT_AT_SetPos(APA0_RYO, 0xffffffffU, 67.4f, 102.5f, 301, 0);
        EVT_AT_SetAngY(APA0_RYO, 0xffffffffU, 150, 0);
        EVT_AT_SetCam(120, APA0_RYO, 0xffffffffU, 0, 0, 0);
        delay = 100;
        FTBL.HLib_SetCurrentTaskTo(SayNext_Callback);
        work->mode = 7;
        break;
#endif
    case 7:
        Reload(work);
        break;
    default:
        FTBL.DebugLogToFileRemoved("APA0 Mode %d\n", work->mode);
    done:
        delay += 60;
        work->mode = 7;
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void Shutter_Callback(void *data) {
    ApartmentWork *work = data;
    int delay = 0;
    ApartmentDateTime time;
    short choices[4];
    switch (work->phase) {
    case 0:
        FTBL.GetCurrentDateTime(&time);
        if (time.hour >= 19)
            goto reload;
        work->phase = 1;
        choices[0] = -1;
        choices[3] = -1;
        choices[1] = 149;
        choices[2] = 155;
        FTBL.SetupControlSpeakAndUI(choices, 200, 155, 1);
        break;
    case 1:
        if (!FTBL.GetShouldRenderIcons(2))
            work->phase = 2;
        break;
    case 2:
        if (FTBL.shenGetCtrlSpeakIconFlag() == 155)
            Reload(work);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_stepSetFlags(620, 0);
#endif
        work->phase = 3;
        break;
    case 3:
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.spmFadeOut(1);
        delay += 40;
        work->phase = 4;
        break;
    case 4:
        FTBL.GetCurrentDateTime(&time);
        if (time.hour < 19) {
            time.hour = 19;
            time.minute = 0;
        }
        FTBL.Shenmue_SetCurrentDateTimeTo(&time);
        delay += 10;
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('A', 'K', 'A', '3'), 1);
        work->phase = 5;
        break;
    case 5:
    reload:
        Reload(work);
        break;
    default:
        Reload(work);
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int BeginPlane_Callback(ApartmentWork *work) {
    Vector3 position;
    Vector3i rotation;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_MenCtrl(16, 255, 0, 0, 0, 0, 0, 0, 0, 1);
#endif
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(APA0_TARGET, 0x38000000, &rotation, 0);
    position.x = 220.5f;
    position.y = 120.2f;
    position.z = 266.1f;
    FTBL.EV_AT_SetPos(APA0_TARGET, 0x38000000, &position);
    FTBL.SetScenarioCharacterRadius(APA0_PLANE, 200);
    work->farDistance.value = FTBL.camCtrlGetFarDistance();
    FTBL.camCtrlSetFarDistance(200);
    position.x = 370;
    position.y = 160;
    position.z = 320;
    rotation.x = 0;
    rotation.y = 10922;
    rotation.z = 0;
    FTBL.EV_AT_SetPos(APA0_PLANE, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(APA0_PLANE, 0x38000000, &rotation, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(APA0_RYO), 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(APA0_RYO, 0xf003, 0, 1, 0, 0);
#else
    EVT_AT_SetMot(APA0_RYO, 0xf002, 0, 1, 0, 0);
#endif
    EVT_AT_SetMot(APA0_RYO, 0xf022, 0, .3f, 0, 100);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(APA0_RYO, 0xf003, 0, 1, 0, 220);
#else
    EVT_AT_SetMot(APA0_RYO, 0xf002, 0, 1, 0, 220);
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetCam(110, APA0_RYO, APA0_TARGET, 0, 0, 0);
#else
    EVT_AT_SetCam(110, APA0_RYO, APA0_TARGET, 0, 0, 1);
#endif
    FTBL.Loop3DSoundEffect(1801);
    work->mode = 7;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 188);
    EVT_AT_MenCtrl(16, 255, 0, 0, 0, 0, 0, 0, 0, 204);
#endif
    return 220;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void MoveFlight(shen_name name) {
    Vector3 position;
    EV_GetCharaPosition(name, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    position.x -= 1;
    position.y += 0;
    position.z -= .5f;
    EV_AT_SetPos(name, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void Plane_Callback(void *data) {
    Vector3 position;
    FTBL.GetCharaPosition(APA0_PLANE, 0xffffffffU, &position, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(APA0_RYO), &position, 0);
    FTBL.GetCharaPosition(APA0_PLANE, 0xffffffffU, &position, 0x40000000);
#if defined(SHENMUE_TARGET_S2_DC_EU)
    if (FTBL.GetRenderCallbackState() < 0) {
        position.x -= 1;
        position.y += 0;
        position.z -= .5f;
    } else if (FTBL.GetRenderCallbackState() > 0) {
        position.x -= 1.2f;
        position.y += 0;
        position.z -= .6f;
    }
#else
    position.x -= 1;
    position.y += 0;
    position.z -= .5f;
#endif
    FTBL.EV_AT_SetPos(APA0_PLANE, 0x78000000, &position);
}
#else
void Plane_Callback(void *) {
    Vector3 position;
    EV_GetCharaPosition(plane, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    mtwkUpdateWithPosition(scenFindMotionwork(ryo), &position, 0);
    MoveFlight(plane);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int BeginFighters_Callback(ApartmentWork *work) {
    Vector3 position;
    Vector3i rotation;
    EVT_AT_MenCtrl(16, 255, 0, 0, 0, 0, 0, 0, 0, 1);
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(APA0_TARGET, 0x38000000, &rotation, 0);
    position.x = 220.5f;
    position.y = 120.2f;
    position.z = 266.1f;
    FTBL.EV_AT_SetPos(APA0_TARGET, 0x38000000, &position);
    FTBL.SetScenarioCharacterRadius(APA0_FIGHTER('1'), 200);
    FTBL.SetScenarioCharacterRadius(APA0_FIGHTER('2'), 200);
    FTBL.SetScenarioCharacterRadius(APA0_FIGHTER('3'), 200);
    FTBL.SetScenarioCharacterRadius(APA0_FIGHTER('4'), 200);
    FTBL.SetScenarioCharacterRadius(APA0_FIGHTER('5'), 200);
    position.z = 50;
    position.y = 50;
    position.x = 50;
    FTBL.mtwkSetMotionworkScale3(APA0_FIGHTER('1'), &position);
    FTBL.mtwkSetMotionworkScale3(APA0_FIGHTER('2'), &position);
    FTBL.mtwkSetMotionworkScale3(APA0_FIGHTER('3'), &position);
    FTBL.mtwkSetMotionworkScale3(APA0_FIGHTER('4'), &position);
    FTBL.mtwkSetMotionworkScale3(APA0_FIGHTER('5'), &position);
    work->farDistance.value = FTBL.camCtrlGetFarDistance();
    FTBL.camCtrlSetFarDistance(200);
    position.x = 370;
    position.y = 160;
    position.z = 310;
    FTBL.EV_AT_SetPos(APA0_FIGHTER('1'), 0x38000000, &position);
    position.x = 370;
    position.y = 160;
    position.z = 318;
    FTBL.EV_AT_SetPos(APA0_FIGHTER('2'), 0x38000000, &position);
    position.x = 370;
    position.y = 160;
    position.z = 326;
    FTBL.EV_AT_SetPos(APA0_FIGHTER('3'), 0x38000000, &position);
    position.x = 378;
    position.y = 160;
    position.z = 310;
    FTBL.EV_AT_SetPos(APA0_FIGHTER('4'), 0x38000000, &position);
    position.x = 386;
    position.y = 160;
    position.z = 310;
    FTBL.EV_AT_SetPos(APA0_FIGHTER('5'), 0x38000000, &position);
    rotation.x = 0;
    rotation.y = 43690;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(APA0_FIGHTER('1'), 0x38000000, &rotation, 0);
    FTBL.EV_AT_SetAngY_0(APA0_FIGHTER('2'), 0x38000000, &rotation, 0);
    FTBL.EV_AT_SetAngY_0(APA0_FIGHTER('3'), 0x38000000, &rotation, 0);
    FTBL.EV_AT_SetAngY_0(APA0_FIGHTER('4'), 0x38000000, &rotation, 0);
    FTBL.EV_AT_SetAngY_0(APA0_FIGHTER('5'), 0x38000000, &rotation, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(APA0_RYO), 0);
    EVT_AT_SetMot(APA0_RYO, 0xf002, 0, 1, 0, 0);
    EVT_AT_SetMot(APA0_RYO, 0xf022, 0, .3f, 0, 100);
    EVT_AT_SetMot(APA0_RYO, 0xf002, 0, 1, 0, 220);
    EVT_AT_SetCam(110, APA0_RYO, APA0_TARGET, 0, 0, 1);
    FTBL.Loop3DSoundEffect(1801);
    work->mode = 7;
    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 188);
    EVT_AT_MenCtrl(16, 255, 0, 0, 0, 0, 0, 0, 0, 204);
    return 220;
}
static shen_name apa0Fighters[5] = {APA0_FIGHTER('1'), APA0_FIGHTER('2'), APA0_FIGHTER('3'), APA0_FIGHTER('4'), APA0_FIGHTER('5')};
void Fighters_Callback(void *data) {
    Vector3 position;
    int i;
    FTBL.GetCharaPosition(APA0_FIGHTER('1'), 0xffffffffU, &position, 0);
    i = 0;
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(APA0_RYO), &position, 0);
#if !defined(SHENMUE_TARGET_S2_DC_EU)
    SHENMUE_EVENT_CLOBBER("r11");
    SHENMUE_EVENT_CLOBBER("r10");
#endif
    do {
        FTBL.GetCharaPosition(apa0Fighters[i], 0xffffffffU, &position, 0x40000000);
#if defined(SHENMUE_TARGET_S2_DC_EU)
        if (FTBL.GetRenderCallbackState() < 0) {
            position.x -= 1;
            position.y += 0;
            position.z -= .5f;
        } else if (FTBL.GetRenderCallbackState() > 0) {
            position.x -= 1.2f;
            position.y += 0;
            position.z -= .6f;
        }
#else
        position.x -= 1;
        position.y += 0;
        position.z -= .5f;
#endif
        FTBL.EV_AT_SetPos(apa0Fighters[i], 0x78000000, &position);
        i = (signed char)(i + 1);
    } while (i < 5);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Fighters_Callback(void *) {
    Vector3 position;
    EV_GetCharaPosition(fighters[0], CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    mtwkUpdateWithPosition(scenFindMotionwork(ryo), &position, 0);
    for (auto name : fighters)
        MoveFlight(name);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void BeginFlight(ApartmentWork *work, bool fighter) {
    EVT_AT_MenCtrl(EventFilmControl{1, 16, 255, 0, 0, 0, 0, 0, 0, 0, 1});
    EV_AT_SetAngY(target, EventTransformFlags::AllAxes, Vector3i{});
    EV_AT_SetPos(target, EventTransformFlags::AllAxes, Vector3{220.5f, 120.2f, 266.1f});
    if (fighter) {
        for (auto name : fighters)
            SetScenarioCharacterRadius(name, 200);
        const Vector3 scale{50, 50, 50};
        for (auto name : fighters)
            mtwkSetMotionworkScale3(name, &scale);
    } else
        SetScenarioCharacterRadius(plane, 200);
    work->farDistance = camCtrlGetFarDistance();
    camCtrlSetFarDistance(200);
    if (fighter) {
        constexpr Vector3 positions[]{{370, 160, 310}, {370, 160, 318}, {370, 160, 326}, {378, 160, 310}, {386, 160, 310}};
        for (int i = 0; i < 5; ++i)
            EV_AT_SetPos(fighters[i], EventTransformFlags::AllAxes, positions[i]);
        for (auto name : fighters)
            EV_AT_SetAngY(name, EventTransformFlags::AllAxes, Vector3i{0, 43690, 0});
    } else {
        EV_AT_SetPos(plane, EventTransformFlags::AllAxes, Vector3{370, 160, 320});
        EV_AT_SetAngY(plane, EventTransformFlags::AllAxes, Vector3i{0, 10922, 0});
    }
    mtwkSetRequestedRootMode(scenFindMotionwork(ryo), 0);
    EVT_AT_SetMot(ryo, 0xf002, 0, 1, 0, 0);
    EVT_AT_SetMot(ryo, 0xf022, 0, .3f, 0, 100);
    EVT_AT_SetMot(ryo, 0xf002, 0, 1, 0, 220);
    EVT_AT_SetCam(110, ryo, target, 0, 0, 1);
    Loop3DSoundEffect(1801, fighter ? 386.0f : 320.0f);
    work->mode = 7;
    EVT_AT_MenCtrl(EventFilmControl{1, 16, 0, 0, 0, 0, 255, 0, 0, 0, 188});
    EVT_AT_MenCtrl(EventFilmControl{1, 16, 255, 0, 0, 0, 0, 0, 0, 0, 204});
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void BeginPlane_Callback(void *data) {
    BeginFlight(static_cast<ApartmentWork *>(data), false);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void BeginFighters_Callback(void *data) {
    BeginFlight(static_cast<ApartmentWork *>(data), true);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int ConstructionDialogue(void) {
    int frames = 30;
    const char *message;
    if (!FTBL.shenGetRandomInt32(2)) {
        QueueEventMessage("「すみませーん！」", frames, 60);
        frames += 60;
    } else {
        QueueEventMessage("「すみませんが、」", frames, 60);
        frames += 60;
    }

    switch (FTBL.shenGetRandomInt32(3)) {
    case 0:
        QueueEventMessage("「この先、仏具通りは工事中なんです。」", frames, 60);
        frames += 60;
        break;
    case 1:
        QueueEventMessage("「この先は工事中です。よそからまわってもらえますか。」", frames, 60);
        frames += 60;
        break;
    default:
        QueueEventMessage("「副仙街の方へまわってくださーい。」", frames, 60);
        frames += 60;
        break;
    }
    return frames;
}
#else
std::int32_t ConstructionDialogue() {
    Message(shenGetRandomInt32(2) ? "「すみませんが、」" : "「すみませーん！」", 30);
    const auto random = shenGetRandomInt32(3);
    Message(random == 0 ? "「この先、仏具通りは工事中なんです。」" :
            random == 1 ? "「この先は工事中です。よそからまわってもらえますか。」" :
                          "「副仙街の方へまわってくださーい。」",
        90);
    return 150;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Shutter_Callback(void *data) {
    auto *work = static_cast<ApartmentWork *>(data);
    DateTime time;
    switch (work->phase) {
    case 0:
        shenGetCurrentDateTime(time);
        if (time.hour >= 19) {
            Reload(work);
            return;
        }
        work->phase = 1;
        {
            std::int16_t choices[]{-1, 149, 155, -1};
            SetupControlSpeakAndUI(choices, 200, 155, 1);
        }
        break;
    case 1:
        if (!GetShouldRenderIcons(RenderIconSlot::ActionSelector))
            work->phase = 2;
        break;
    case 2:
        if (shenGetCtrlSpeakIconFlag() == 155)
            Reload(work);
        EV_stepSetFlags(0, 620);
        work->phase = 3;
        break;
    case 3:
        SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        spmFadeOut();
        work->phase = 4;
        HLib::SetupTaskDelay(40);
        break;
    case 4:
        shenGetCurrentDateTime(time);
        if (time.hour < 19) {
            time.hour = 19;
            time.minute = 0;
        }
        SetCurrentDateTimeTo(time);
        EV_scenQueueLoad(g_actNumber, SHEN_NAME(AKA3), 1);
        work->phase = 5;
        HLib::SetupTaskDelay(10);
        break;
    default:
        Reload(work);
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void SayNext_Callback(void *data) {
    Vector3 position;
    Vector3i rotation;
    FTBL.EV_FreeAuthorPak(1, "0022");
    FTBL.CreateEventCharacter(3, 0, APA0_DUMMY);
    FTBL.GetCharaPosition(APA0_RYO, 0xffffffffU, &position, 0);
    FTBL.GetScenarioCharacterEulerAngles(APA0_RYO, &rotation, 0);
    FTBL.EV_AT_SetPos(APA0_DUMMY, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(APA0_DUMMY, 0x38000000, &rotation, 0);
    EVT_AT_SetVoice("0022A001", 30);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(APA0_RYO), 0xf019, 0);
    FTBL.mtwkSetLayerLoopStartTime(FTBL.scenFindMotionwork(APA0_RYO), 59, 0);
#else
    EVT_AT_SetMot(APA0_RYO, 0xf019, 59, 1, 0x40000000U, 0);
    EVT_AT_SetCam(130, 0xffffffffU, 0xffffffffU, 0, 0, 60);
#endif
    position.x = .152f;
    position.y = .05f;
    position.z = -.089f;
    rotation.x = 26858;
    rotation.y = 39326;
    rotation.z = 47764;
    FTBL.AttachScenarioCharacter(APA0_OBJECT, APA0_RYO, 14, &position, &rotation);
    FTBL.EV_EnableCharacterDisplay(APA0_OBJECT);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetCam(10, APA0_DUMMY, APA0_DUMMY, 0, 0, 5);
#else
    EVT_AT_SetCam(10, APA0_DUMMY, APA0_DUMMY, 0, 0, 0);
#endif
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(APA0_RYO));
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(APA0_RYO), 1, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(FinishSay_Callback);
    FTBL.HLib_SetupTaskDelay(150);
}
#else
void SayNext_Callback(void *) {
    EV_FreeAuthorPak(1, "0022");
    CreateEventCharacter(CharacterCreationHighModel, nullptr, dummy);
    Vector3 position;
    EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    const auto rotation = GetCharacterWorldRotation(ctrlGetScenarioChara(ryo));
    EV_AT_SetPos(dummy, EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(dummy, EventTransformFlags::AllAxes, rotation);
    EVT_AT_SetVoice("0022A001", 1, 30); // @text EN: "This is the Yan Tin Apartments.\nLishao Tao lives here=@" | JA: "ここが恩田楼か。\n桃李少老師は、ここに…"
    EVT_AT_SetMot(ryo, 0xf019, 59, 1, 0x40000000U, 0);
    EVT_AT_SetCam(130, invalid, invalid, 0, 0, 60);
    const Vector3 offset{.152f, .05f, -.089f};
    const Vector3i attachment{26858, 39326, 47764};
    AttachScenarioCharacter(object, ryo, 14, &offset, &attachment);
    EV_EnableCharacterDisplay(object);
    EVT_AT_SetCam(10, dummy, dummy, 0, 0, 0);
    SetLowQualityHands(ctrlGetScenarioChara(ryo));
    SetHighModelXYZ(ctrlGetScenarioChara(ryo), 1, 0, 0);
    HLib::SetCurrentTaskTo(FinishSay_Callback);
    HLib::SetupTaskDelay(150);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void FinishSay_Callback(void *data) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(APA0_RYO, 0xf003, 0, 1, 0x40000000U, 0);
#endif
    FTBL.EV_FreeAuthorPak(0, "0022");
    FTBL.SetScenarioCharacterKillMode(APA0_DUMMY, 1);
    FTBL.ResetScenarioCharacterAttachment(APA0_OBJECT);
    FTBL.EV_DisableCharacterDisplay(APA0_OBJECT);
    FTBL.EVS_LoopCamera(0, 0, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(APA0_RYO));
    FTBL.HLib_SetCurrentTaskTo(Loop_Callback);
}
#else
void FinishSay_Callback(void *) {
    using enum CameraState;
    EVT_AT_SetMot(ryo, 0xf003, 0, 1, 0x40000000U, 0);
    EV_FreeAuthorPak(0, "0022");
    SetCharaKill(dummy, 1);
    ResetScenarioCharacterAttachment(object);
    EV_DisableCharacterDisplay(object);
    EVS_LoopCamera(0, shen_name{}, shen_name{});
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    hndlSetFlags(ctrlGetScenarioChara(ryo));
    HLib::SetCurrentTaskTo(Loop_Callback);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Loop_Callback(void *data) {
    auto *work = static_cast<ApartmentWork *>(data);
    int delay = 0;
    switch (work->mode) {
    case 0:
        Message("ＡＰＡ０ダミーＰＡ", 30);
        work->mode = 7;
        delay = 60;
        break;
    case 1:
        EVT_AT_SetCam(100, ryo, ryo, 0, 0, 0);
        EVT_AT_SetMot(ryo, 0xf002, 0, 0, 0, 0);
        Message("「赤いシャッター・・・、ここが倉庫か。」", 30);
        HLib::SetCurrentTaskTo(Shutter_Callback);
        delay = 60;
        break;
    case 2: {
        EV_LoadCutsceneFromCurrentScene("0174E000.smp");
        SetScreenFilmFade(16, 0, 0, 0, 0, 255, 0, 0, 0);
        const bool fighter = EV_GetShenmueFlag(133) && shenGetRandomInt32(2);
        work->flight = HLib::EnqueueTaskWithoutParameter(fighter ? Fighters_Callback : Plane_Callback, 5, 0x0b, static_cast<std::int32_t>(event.name));
        QueueEventRepeatedFunction(fighter ? BeginFighters_Callback : BeginPlane_Callback, work, 16, 1);
        delay = 220;
        break;
    }
    case 3: {
        EVT_AT_SetMot(ryo, 0xf002, 0, 0, 0, 0);
        auto frame = ConstructionDialogue();
        EVT_AT_MenCtrl(EventFilmControl{1, 30, 0, 0, 0, 0, 255, 0, 0, 0, static_cast<float>(frame)});
        frame += 30;
        EVT_AT_SetPos(ryo, invalid, Vector3{267.03f, 114.57f, 276.88f}, frame);
        EVT_AT_SetAngY(ryo, invalid, 0, frame);
        frame += 10;
        EVT_AT_MenCtrl(EventFilmControl{1, 30, 255, 0, 0, 0, 0, 0, 0, 0, static_cast<float>(frame)});
        work->mode = 7;
        delay = frame + 30;
        break;
    }
    case 4:
        mtwkRequestMotion(scenFindMotionwork(ryo), 0xf003, MotionRegion::LowerBody);
        EV_FreeAuthorPak(1, "0074");
        EVT_AT_SetVoice("0074A001", 1, 0); // @text EN: "I'll look for the South Carmain Qr." | JA: "次は紅南街を探すか…"
        work->mode = 5;
        delay = 80;
        break;
    case 5:
        EV_FreeAuthorPak(0, "0074");
        work->mode = 7;
        return;
    case 6:
        EVT_AT_SetMot(ryo, 0xf002, 0, 1, 0x40000000U, 0);
        EVT_AT_SetPos(ryo, invalid, Vector3{67.4f, 102.5f, 301}, 0);
        EVT_AT_SetAngY(ryo, invalid, 150, 0);
        EVT_AT_SetCam(120, ryo, invalid, 0, 0, 0);
        HLib::SetCurrentTaskTo(SayNext_Callback);
        work->mode = 7;
        delay = 100;
        break;
    case 7:
        Reload(work);
        return;
    default:
        work->mode = 7;
        delay = 60;
        break;
    }
    if (delay)
        HLib::SetupTaskDelay(delay);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void AreaAPA0Init() {
}

void AreaAPA0Main(std::uintptr_t parameter) {
    auto *source = reinterpret_cast<std::int32_t *>(parameter);
    SetPlayerControlEnabled(0);
    auto *task = HLib::EnqueueTaskWithParameter(Loop_Callback, 4, 0x0b, sizeof(ApartmentWork), event);
    auto *work = static_cast<ApartmentWork *>(HLib::GetTaskParameter(task));
    work->self = task;
    work->mode = *source;
    work->phase = 0;
    work->source = source;
    work->flight = nullptr;
    work->farDistance = 0;
    CreateEventCharacter(CharacterCreationHighModel, nullptr, target);
    EV_SetNewSceneIndex();
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("APA0"), 0);
}
const ScriptAreaDefinition areaAPA0ScriptDefinition{.areaId = SHEN_NAME(APA0), .field04 = 0, .init = AreaAPA0Init, .main = AreaAPA0Main};
} // namespace shenmue::s2::areas
#endif
