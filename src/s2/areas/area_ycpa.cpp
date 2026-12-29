#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#if defined(YCPA_NATIVE_BOOTSTRAP)
static int ycpaEvent,ycpaSavedEvent;
const shen_name *ycpaCharacters;
void RunYcpa(int entry) __attribute__((section(".text.entry")));
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#include "s2/author.hpp"
#include "s2/battle_qte.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/debug.hpp"
#include "s2/event_movement.hpp"
#include "s2/event_runtime.hpp"
#include "s2/face.hpp"
#include "s2/fight.hpp"
#include "s2/game_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/input.hpp"
#include "s2/npc.hpp"
#include "s2/player.hpp"
#include "s2/pak.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#include "s2/sk_event.hpp"
#include "s2/sound_program.hpp"
#include <bit>
namespace shenmue::s2::areas {
std::int32_t ycpaEvent{}, ycpaSavedEvent{}, ycpaPhase{}, ycpaPursuitSucceeded{};
const shen_name *ycpaCharacters{};
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void *YcpaQueueRecord(HLib::TaskCallback callback, std::uint32_t size) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(callback, 6, 0x0b, size, YCPA_TASK);
    RegisterEventTask(task);
    return HLib::GetTaskParameter(task);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void YcpaCamera(std::int32_t camera, shen_name eye, shen_name target, std::uint8_t context, float angle, std::int32_t delay) {
    if (delay) {
        EventSetCamera &cue = *static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue.cleanup = 1;
        cue.camera = camera;
        cue.eye = eye;
        cue.target = target;
        cue.context = context;
        cue.delay = static_cast<float>(delay);
        cue.angle = angle;
    } else {
        EventSetCamera cue;
        cue.cleanup = 0;
        cue.delay = 0;
        cue.camera = camera;
        cue.eye = eye;
        cue.target = target;
        cue.context = context;
        cue.angle = angle;
        EVT_AT_SetCam_Callback(&cue);
        camCtrlDisableFilmBars();
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

void YcpaFilm(std::int32_t frames, std::int32_t startAlpha, std::int32_t startRed, std::int32_t startGreen, std::int32_t startBlue, std::int32_t targetAlpha,
    std::int32_t targetRed, std::int32_t targetGreen, std::int32_t targetBlue, std::int32_t delay) {
    const EventFilmControl cue{.cleanup = delay ? 1 : 0,
        .frames = frames,
        .startAlpha = startAlpha,
        .startRed = startRed,
        .startGreen = startGreen,
        .startBlue = startBlue,
        .targetAlpha = targetAlpha,
        .targetRed = targetRed,
        .targetGreen = targetGreen,
        .targetBlue = targetBlue,
        .delay = static_cast<float>(delay)};
    EVT_AT_MenCtrl(cue);
}
namespace {
#endif
#if (defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_BOOTSTRAP)) || !defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_EVENT_OVERLAY)
static shen_name
#else
constexpr shen_name
#endif
departureCharacters[] = {
    YCPA_RYO,
    YCPA_REN,
    YCPA_YUA,
    YCPA_BA6,
    YCPA_INVALID,
};
#endif
#if (defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_BOOTSTRAP)) || !defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_EVENT_OVERLAY)
static shen_name
#else
constexpr shen_name
#endif
cornerCharacters[] = {
    YCPA_RYO,
    YCPA_REN,
    YCPA_YUA,
    YCPA_TB3,
    YCPA_INVALID,
};
#endif
#if (defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_BOOTSTRAP)) || !defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_EVENT_OVERLAY)
static shen_name
#else
constexpr shen_name
#endif
marketCharacters[] = {
    YCPA_RYO,
    YCPA_REN,
    YCPA_YUA,
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    SHEN_NAME4('K','Y','X','_'),
#else
    YCPA_AM1,
#endif
    YCPA_INVALID,
};
#endif
#if (defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_BOOTSTRAP)) || !defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_EVENT_OVERLAY)
static shen_name
#else
constexpr shen_name
#endif
laneCharacters[] = {
    YCPA_RYO,
    YCPA_REN,
    YCPA_YUA,
    YCPA_RYW,
    YCPA_INVALID,
};
#endif
#if (defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_BOOTSTRAP)) || !defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_EVENT_OVERLAY)
static shen_name
#else
constexpr shen_name
#endif
doorCharacters[] = {
    YCPA_RYO,
    YCPA_REN,
    YCPA_YUA,
    YCPA_OB4,
    YCPA_INVALID,
};
#endif
#if (defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_BOOTSTRAP)) || !defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_EVENT_OVERLAY)
static shen_name
#else
constexpr shen_name
#endif
defaultCharacters[] = {
    YCPA_RYO,
    YCPA_REN,
    YCPA_YUA,
    YCPA_INVALID,
};
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_BOOTSTRAP)
int ycpaPhase=0;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int ycpaPursuitSucceeded = 0;
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void YcpaRootCallback(void *data);
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void YcpaQueueMain(void *);
std::int32_t YcpaDispatch(YcpaWork &work);
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_BOOTSTRAP)
void YcpaWaitStartupCallback(void *unused) {
    FTBL.DebugLogToFileRemoved(".");
    if (!FTBL.EV_GetPlayerFlag(11, 1233)) {
        FTBL.DebugLogToFileRemoved("\n");
#if !defined(YCPA_GAMEJAM_SUB)
        FTBL.EV_SetPlayerFlag(12, 1234, 1);
#endif
        QueueClearNpcs(YcpaQueueMain, 0);
        FTBL.HLib_DestroyCurrentTask();
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaWaitStartupCallback(void *) {
    EV_debug_log("YCPA\\eYCPA_et_yuan_pa.c", 204, ".");
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1233))
        return;
    EV_debug_log("YCPA\\eYCPA_et_yuan_pa.c", 206, "\n");
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1234, 1);
    SetPlayerControlEnabled(0);
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(EVT_AT_NPCClear_Callback, 6, 0x0b, 0x20, YCPA_TASK);
    RegisterEventTask(task);
    StepNpcClearWork &work = *static_cast<StepNpcClearWork *>(HLib::GetTaskParameter(task));
    work.callback = YcpaQueueMain;
    work.callbackData = nullptr;
    work.reserved10 = 0;
    work.state = 0;
    work.delay = 3;
    HLib::DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_BOOTSTRAP)
void YcpaQueueMain(void *unused) {
    HLibTask *task;
    YcpaWork *work;
    task = FTBL.HLib_EnqueueTaskWithParameter(YcpaRootCallback, 4, 11, sizeof(YcpaWork), YCPA_TASK);
    work = FTBL.HLib_GetTaskParameter(task);
    memset(work, 0, sizeof(YcpaWork));
    work->task = task;
#if !defined(YCPA_GAMEJAM_SUB)
    work->finished = 1;
#endif
    ycpaPhase = 0;
    work->state = 0;
    switch (ycpaEvent) {
    case 3:
        ycpaCharacters = departureCharacters;
        break;
    case 4:
        ycpaCharacters = cornerCharacters;
        break;
    case 6:
        ycpaCharacters = marketCharacters;
        break;
    case 7:
        ycpaCharacters = laneCharacters;
        break;
#if !defined(YCPA_GAMEJAM_SUB)
    case 8:
        ycpaCharacters = laneCharacters;
        break;
#endif
    case 9:
        ycpaCharacters = doorCharacters;
        break;
    default:
        ycpaCharacters = defaultCharacters;
        break;
    }
    work->characters = Queue_EVT_AT_ReadChr(task, ycpaCharacters);
    EventDebugRegister(3, YcpaEndChaseCallback, work, 100000);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaQueueMain(void *) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(YcpaRootCallback, 4, 0x0b, 0x30, YCPA_TASK);
    YcpaWork &work = *static_cast<YcpaWork *>(HLib::GetTaskParameter(task));
    work.state = 0;
    work.reserved0a = 0;
    work.qteElapsed = 0;
    work.reserved10 = 0;
    work.finished = 0;
    work.reserved16 = 0;
    work.qteSucceeded = 0;
    work.reserved1c = 0;
    work.characters = nullptr;
    work.countdown = 0;
    work.reserved2c = 0;
    work.finished = 1;
    ycpaPhase = 0;
    work.state = 0;
    work.task = task;
    switch (ycpaEvent) {
    case 3:
        ycpaCharacters = departureCharacters;
        break;
    case 4:
        ycpaCharacters = cornerCharacters;
        break;
    case 6:
        ycpaCharacters = marketCharacters;
        break;
    case 7:
    case 8:
        ycpaCharacters = laneCharacters;
        break;
    case 9:
        ycpaCharacters = doorCharacters;
        break;
    default:
        ycpaCharacters = defaultCharacters;
        break;
    }
    work.characters = Queue_EVT_AT_ReadChr(task, ycpaCharacters);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_BOOTSTRAP)
int YcpaSetup(YcpaWork *work) {
    EVT_MV_ResetMoveMain();
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"YCPA", 0);
#else
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY), (unsigned int)"YCPAMAIN", 0);
#endif
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "YCPA", 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "YCPA", 0, 0);
#endif
    FTBL.EV_FreeAuthorPak(1, "0235");
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (ycpaEvent < 100) {
        FTBL.EV_LoadCutsceneFromCurrentScene("0235E999");
        FTBL.EV_LoadAudio("0235E000", 0);
        FTBL.EV_spmBeginSampleExecute(0);
    } else
#endif
    FTBL.EV_LoadCutsceneFromCurrentScene("0235E000");
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if !defined(YCPA_GAMEJAM_SUB)
    FTBL.EV_LoadAudio("0235E000", 0);
#endif
    FTBL.EV_spmBeginSampleExecute(0);
#else
    FTBL.qteBattleUtil(8, 0, 6, 16, 0);
    FTBL.qteBattleUtil(9, 16, 2048, 0, 0);
    FTBL.qteBattleUtil(10, 0, 0, 0, 0);
    FTBL.qteBattleUtil(1, 0, 0, 0, 0);
    FTBL.qteBattleUtil(0, 0, 0, 0, 0);
    FTBL.qteBattleUtil(2, 0, 0, 0, 0);
    if (FTBL.DoesScenarioCharacterExist(YCPA_REN))
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(YCPA_REN));
    if (FTBL.DoesScenarioCharacterExist(YCPA_YUA))
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(YCPA_YUA));
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_RYO), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_RYO), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_REN), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_REN), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_YUA), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_YUA), 1, 1, 0);
    Queue_EVT_AT_CtrlHandUp_1(YCPA_RYO, 0, (void *)areaLoopHandPoses[11], 0, 0);
    Queue_EVT_AT_CtrlHandUp_1(YCPA_RYO, 1, (void *)areaLoopHandPoses[11], 0, 0);
    Queue_EVT_AT_CtrlHandUp_1(YCPA_REN, 0, (void *)areaLoopHandPoses[11], 0, 0);
    Queue_EVT_AT_CtrlHandUp_1(YCPA_REN, 1, (void *)areaLoopHandPoses[11], 0, 0);
    Queue_EVT_AT_CtrlHandUp_1(YCPA_YUA, 0, (void *)areaLoopHandPoses[11], 0, 0);
    Queue_EVT_AT_CtrlHandUp_1(YCPA_YUA, 1, (void *)areaLoopHandPoses[11], 0, 0);
#endif
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(YCPA_RYO), 1);
    EVT_AT_SetFaceLooks(YCPA_RYO, 1, 16, 0.8f, 0);
    FTBL.CreateEventCharacter(3, 0, YCPA_BASE);
    FTBL.CreateEventCharacter(3, 0, YCPA_RYOB);
    FTBL.CreateEventCharacter(3, 0, YCPA_YUAB);
    FTBL.CreateEventCharacter(3, 0, YCPA_RENB);
    FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('D', 'U', 'M', '_'));
    EventDebugCheck(3, 4);
    ycpaPhase = 1;
    return 0;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaSetup() {
    eventMovementStates.fill(0);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::PackDirectory)),
        reinterpret_cast<std::uintptr_t>("YCPAMAIN"));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("YCPA"), 0);
    EV_FreeAuthorPak(1, "0235");
    if (ycpaEvent >= 100)
        EV_LoadCutsceneFromCurrentScene("0235E000");
    else {
        EV_LoadCutsceneFromCurrentScene("0235E999");
        EV_LoadAudio("0235E000", 0);
        EV_spmBeginSampleExecute();
    }
    qteBattleUtil(BattleQteMode::SetWait, 0, 6, 16);
    qteBattleUtil(BattleQteMode::SetFirstCommands, 16, 2048);
    qteBattleUtil(BattleQteMode::SetLastCommands, 0);
    qteBattleUtil(BattleQteMode::ResetStates);
    qteBattleUtil(BattleQteMode::Load);
    qteBattleUtil(BattleQteMode::Queue);
    if (DoesScenarioCharacterExist(YCPA_REN))
        SetLowQualityHands(ctrlGetScenarioChara(YCPA_REN));
    if (DoesScenarioCharacterExist(YCPA_YUA))
        SetLowQualityHands(ctrlGetScenarioChara(YCPA_YUA));
    for (shen_name character : {YCPA_RYO, YCPA_REN, YCPA_YUA}) {
        SetHighModelXYZ(ctrlGetScenarioChara(character), 1, 0, 0);
        SetHighModelXYZ(ctrlGetScenarioChara(character), 1, 1, 0);
    }
    for (shen_name character : {YCPA_RYO, YCPA_REN, YCPA_YUA}) {
        ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(character), 0, reinterpret_cast<std::byte *>(openHandPoseCommand), 0);
        ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(character), 1, reinterpret_cast<std::byte *>(openHandPoseCommand), 0);
    }
    SetFaceFlagsForChara_0(ctrlGetScenarioChara(YCPA_RYO), FacialNodeReplacement);
    SetHighModelAndFaceFlagsForChara(ctrlGetScenarioChara(YCPA_RYO), FacialExpressionId::Angry, 16, 0.800000011920928955f);
    for (shen_name character : {YCPA_BASE, YCPA_RYOB, YCPA_YUAB, YCPA_RENB, YCPA_RYOD})
        CreateEventCharacter(CharacterCreationHighModel, nullptr, character);
    ycpaPhase = 1;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t YcpaSkipFlag() {
    switch (ycpaEvent) {
    case 3:
        return 1;
    case 4:
        return 2;
    case 6:
        return 4;
    case 7:
    case 8:
        return 5;
    case 11:
        return 8;
    case 13:
        return 9;
    case 14:
        return 10;
    case 100:
        return 39;
    case 101:
        return 40;
    case 102:
        return 41;
    case 103:
        return 42;
    case 104:
        return 43;
    case 105:
        return 44;
    case 106:
        return 45;
    default:
        return -1;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_BOOTSTRAP)
int YcpaFinish(YcpaWork *work) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(YCPA_GAMEJAM_SUB)
    if ((unsigned int)(ycpaEvent - 10) > 1)
        FTBL.SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.spmFadeOut(0);
    FTBL.HLib_SetCurrentTaskTo(YcpaEndChaseCallback);
    return 60;
#else
    int delay = 0;
    if (work->finished) {
        if (FTBL.EV_GetScreenFilmIsNotShowing()) {
            if ((unsigned int)(ycpaEvent - 10) > 1)
                FTBL.SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.spmFadeOut(0);
            delay = 60;
        }
        FTBL.HLib_SetCurrentTaskTo(YcpaEndChaseCallback);
    } else {
        if (ycpaSavedEvent == 4)
            EVT_AT_SetAngY(YCPA_YUA, YCPA_YUA, 180, 0);
        work->finished = 1;
        ycpaEvent = 14;
        ycpaSavedEvent = 14;
        ycpaPhase = 1;
    }
    return delay;
#endif
#else
    int delay = 0;
    if (work->finished) {
        SHENMUE_EVENT_CLOBBER("r8");
        if (FTBL.EV_GetScreenFilmIsNotShowing()) {
            if (ycpaEvent != 13) {
                if (ycpaEvent >= 100)
                    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                else
                    FTBL.SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
#endif
}
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (ycpaEvent >= 100)
                delay = 60;
            else {
                FTBL.spmFadeOut(0);
                delay = 60;
            }
        }
        FTBL.HLib_SetCurrentTaskTo(YcpaEndChaseCallback);
    } else {
        EVT_AT_SetAngY(YCPA_YUA, YCPA_YUA, 180.0f, 0);
        work->finished = 1;
        ycpaEvent = 14;
        ycpaSavedEvent = 14;
        ycpaPhase = 1;
    }
    return delay;
}
#endif
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t YcpaFinish(YcpaWork &work) {
    if (!work.finished) {
        EVT_AT_SetAngY(YCPA_YUA, YCPA_YUA, 180, 0);
        ycpaEvent = 14;
        work.finished = 1;
        ycpaPhase = 1;
        ycpaSavedEvent = 14;
        return 0;
    }
    std::int32_t delay = 0;
    if (EV_GetScreenFilmIsNotShowing()) {
        delay = 60;
        if (ycpaEvent != 13)
            SetScreenFilmFade(ycpaEvent < 100 ? 60 : 30, 0, 0, 0, 0, 255, 0, 0, 0);
        if (ycpaEvent < 100)
            spmFadeOut();
    } else if (ycpaEvent == 10) {
        spmFadeOut();
        delay = 20;
    }
    HLib::SetCurrentTaskTo(YcpaStopChaseCallback);
    return delay;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_LIFECYCLE)
void YcpaRootCallback(void *data) {
    int frames = 0;
    switch (ycpaPhase) {
    case 0:
        frames = YcpaSetup(data);
        break;
    case 1:
        frames = YcpaDispatch(data);
        break;
    case 2:
        frames = YcpaFinish(data);
        break;
    }
    if (frames > 0)
        FTBL.HLib_SetupTaskDelay(frames);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaRootCallback(void *data) {
    YcpaWork &work = *static_cast<YcpaWork *>(data);
    std::int32_t delay = 0;
    switch (ycpaPhase) {
    case 0:
        YcpaSetup();
        [[fallthrough]];
    case 1:
        delay = YcpaDispatch(work);
        break;
    case 2:
        delay = YcpaFinish(work);
        break;
    case 15: {
        const std::int32_t flag = YcpaSkipFlag();
        if ((flag >= 0 && IsAuthorStateFlagSet(flag) && HasPressedCancel()) || authGetFinished()) {
            EV_CleanupMapControlTask();
            work.countdown = 0;
        }
        const std::int32_t previous = work.countdown;
        work.countdown = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(previous) - 1U);
        if (!previous)
            ycpaPhase = 2;
        break;
    }
    default:
        break;
    }
    if (delay > 0)
        HLib::SetupTaskDelay(delay);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_LIFECYCLE)
int YcpaDispatch(YcpaWork *work) {
    int delay = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(YCPA_GAMEJAM_SUB)
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#else
    if (!FTBL.EV_GetScreenFilmIsNotShowing())
        FTBL.SetScreenFilmFade(40, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
#else
    if (!FTBL.EV_GetScreenFilmIsNotShowing())
        FTBL.SetScreenFilmFade(45, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
    ycpaPhase = 2;
    switch (ycpaEvent) {
    case 3:
        delay = YcpaElevatorDeparture();
        break;
    case 4:
        delay = YcpaStreetCorner(work);
        break;
#if !defined(YCPA_GAMEJAM_SUB)
    case 12:
        delay = YcpaQueueReturn();
        break;
#endif
    case 6:
        delay = YcpaMarketConversation();
        break;
    case 7:
        delay = YcpaLaneConversation();
        break;
#if !defined(YCPA_GAMEJAM_SUB)
    case 8:
        delay = YcpaLaneConversation();
        break;
#endif
    case 9:
        delay = YcpaDoorInterruption();
        break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if !defined(YCPA_GAMEJAM_SUB)
    case 10:
        delay = YcpaQueuePursuit(work);
        break;
    case 11:
        delay = YcpaElevatorArrival();
        break;
    case 13:
        delay = YcpaDiscovery();
        break;
    case 14:
        delay = YcpaDiscoveryAgain();
        break;
#else
    case 10:
        delay = YcpaElevatorArrival();
        break;
    case 11:
        delay = YcpaQueueReturn();
        break;
    case 12:
        delay = YcpaDiscovery();
        break;
    case 13:
        delay = YcpaDiscoveryAgain();
        break;
#endif
#else
    case 10:
        delay = YcpaQueuePursuit(work);
        break;
    case 11:
        delay = YcpaElevatorArrival();
        break;
    case 13:
        delay = YcpaDiscovery();
        break;
    case 14:
        delay = YcpaDiscoveryAgain();
        break;
#endif
    default:
        delay = YcpaBriefConversation(ycpaEvent);
        break;
    }
    return delay;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t YcpaDispatch(YcpaWork &work) {
    if (!EV_GetScreenFilmIsNotShowing())
        SetScreenFilmFade(45, 255, 0, 0, 0, 0, 0, 0, 0);
    ycpaPhase = 2;
    switch (ycpaEvent) {
    case 3:
        ycpaPhase = 15;
        work.countdown = YcpaElevatorDeparture();
        return 0;
    case 4:
        return YcpaStreetCorner(work);
    case 6:
        ycpaPhase = 15;
        work.countdown = YcpaMarketConversation();
        return 0;
    case 7:
    case 8:
        ycpaPhase = 15;
        work.countdown = YcpaLaneConversation();
        return 0;
    case 9:
        return YcpaDoorInterruption();
    case 10:
        YcpaQueuePursuit(work);
        return 0;
    case 11:
        ycpaPhase = 15;
        work.countdown = YcpaElevatorArrival();
        return 0;
    case 12:
        if (IsAuthorStateFlagSet(3))
            EV_SetAuthorActiveTo(true);
        YcpaQueueReturn();
        return 0;
    case 13:
        ycpaPhase = 15;
        work.countdown = YcpaDiscovery();
        return 0;
    case 14:
        ycpaPhase = 15;
        work.countdown = YcpaDiscoveryAgain();
        return 0;
    default:
        ycpaPhase = 15;
        work.countdown = YcpaBriefConversation();
        return 0;
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void InitializeYcpa() {
    ycpaCharacters = nullptr;
    ycpaEvent = 0;
    ycpaSavedEvent = 0;
    ycpaPhase = 0;
    ycpaPursuitSucceeded = 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_BOOTSTRAP)
void RunYcpa(int entry) {
    ycpaEvent = entry;
    ycpaSavedEvent = entry;
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(YCPA_GAMEJAM_SUB)
    if (entry < 20)
        QueueClearNpcs(YcpaQueueMain, 0);
    else if (entry < 100)
        YcpaPrepareAdvice();
#else
    if ((unsigned int)(entry - 21) < 79)
        YcpaPrepareAdvice();
#endif
#else
    FTBL.SetSoundListenerUsesCamera(1);
    FTBL.SetScenarioFollowCharacter(0);
    if (entry == 20 || entry == 30)
        YcpaPrepareAdvice();
#endif
    else {
        unsigned int flags;
        FTBL.HLib_EnqueueTaskWithoutParameter(YcpaWaitStartupCallback, 4, 11, YCPA_TASK);
        flags = FTBL.GetFightModeFlags();
        FTBL.SetFightModeFlags((unsigned short)(flags | 7));
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(YCPA_GAMEJAM_SUB)
        FTBL.EV_SetPlayerFlag(12, 1234, 1);
#endif
#endif
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void RunYcpa(std::uintptr_t entry) {
    ycpaEvent = static_cast<std::int32_t>(entry);
    ycpaSavedEvent = ycpaEvent;
    SetPlayerControlEnabled(0);
    SetSoundListenerUsesCamera(1);
    SetScenarioFollowCharacter(shen_name{});
    if (ycpaEvent == 20 || ycpaEvent == 30)
        YcpaPrepareAdvice();
    else {
        HLib::EnqueueTaskWithoutParameter(YcpaWaitStartupCallback, 4, 0x0b, static_cast<std::int32_t>(YCPA_TASK.name));
        SetFightModeFlags(static_cast<std::uint16_t>(GetFightModeFlags() | 7U));
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace
const ScriptAreaDefinition ycpaScriptDefinition{.areaId = YCPA_AREA, .field04 = 0, .init = InitializeYcpa, .main = RunYcpa};
} // namespace shenmue::s2::areas
#endif
