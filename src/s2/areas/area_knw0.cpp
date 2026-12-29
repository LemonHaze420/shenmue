#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_knw0.hpp"
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(KNW0_NATIVE_MAIN)
void RunKnw0(unsigned int entry) {
    HLibTask *task;
    Knw0Work *work;
    Knw0Prefix *prefix;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    task = FTBL.HLib_EnqueueTaskWithParameter(Knw0RootCallback, 4, 11, sizeof(Knw0Work), KNW0_TASK);
    work = FTBL.HLib_GetTaskParameter(task);
    prefix = (void *)work;
    prefix->task = task;
    prefix->entry = entry;
    work->state = 0;
    work->frames = 0;
    work->active = 1;
    work->control.fight.fightSuspended = 0;
    prefix->characters = Queue_EVT_AT_ReadChr(task, knw0Characters);
    Knw0LoadResources(work);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    QueueEventAbort(3, Knw0DebugExit, work, 36000);
#else
    EventDebugRegister(3, Knw0DebugExit, work, 36000);
#endif
    FTBL.DebugLogToFileRemoved("wd : %x\n", work);
    FTBL.DebugLogToFileRemoved("hdw : %x\n", &work->control);
    FTBL.DebugLogToFileRemoved("htask : %x\n", work->task);
    FTBL.DebugLogToFileRemoved("End of initialyze\n");
}

void Knw0LoadResources(Knw0Work *work) {
    if (FTBL.IsFightActive())
        FTBL.check_dead_status(1);
    work->motions[0] = 0;
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "KNW0", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "KNW0", 0, 0);
    FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('B', 'A', 'S', 'E'));
    FTBL.EV_FreeAuthorPak(1, "0069");
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0069A000");
    FTBL.SetMapControlStatusFlag(0, 1);
    FTBL.SetWeatherUpdateEnabledTo(1);
    FTBL.RefreshWeatherForCurrentTime(0);
    FTBL.UpdateWeather();
    FTBL.FinishLoading();
    FTBL.SetRenderClockAndCompassTo(1);
}

void Knw0DebugExit(void *data) {
    Knw0Cleanup(data);
}

void Knw0Cleanup(Knw0Work *work) {
    Knw0Prefix *prefix = (void *)work;
    int index;
    FTBL.EV_stepSetFlags(0xc4, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    CancelEventAbort(3);
#else
    EventDebugUnregister(3);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(KNW0_RYO));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(KNW0_KNK));
#endif
    ET_AT_KillWork(prefix->characters);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScenarioCharacterKillMode(SHEN_NAME4('B', 'A', 'S', 'E'), 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KNW0_RYO), 71, 0, 0);
    index = 0;
    while (work->motions[index]) {
        FTBL.DeleteMotion(work->motions[index]);
        ++index;
    }
    FTBL.EV_FreeAuthorPak(0, "0069");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "KNW0", 0, 0);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.camCtrlSetState(0);
    FTBL.camCtrlSetFovTransitionTo(1);
}

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Knw0PrepareHands(shen_name character) {
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(character), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(character), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(character), 1, Knw0ChestHand, 1);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(character), 0, Knw0ChestHand, 1);
}

#endif
void Knw0RootCallback(void *data) {
    Knw0Work *work = data;
    switch (work->state) {
    case 0:
        FTBL.DebugLogToFileRemoved("MODE_INIT2\n");
        work->state = 2;
        break;
    case 2:
        FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "KNW0", 0, 0);
        FTBL.LoadBlurModelForCharacter_0(KNW0_RYO, "RYO_B.MT7", 1);
        FTBL.LoadBlurModelForCharacter_0(KNW0_KNK, "KNK_B.MT7", 1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(KNW0_RYO));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(KNW0_KNK));
        Knw0PrepareHands(KNW0_RYO);
        Knw0PrepareHands(KNW0_KNK);
#endif
        FTBL.SetLoadingBusy();
        work->sequence = ThrCreate(Knw0RootSequence, SHEN_NAME4('S', 'E', 'Q', 'P'), work);
        FTBL.DebugLogToFileRemoved("MODE_MAIN\n");
        work->state = 3;
        break;
    case 3:
        if (!work->active) {
            FTBL.DebugLogToFileRemoved("MODE_MAIN2\n");
            work->state = 4;
        }
        break;
    case 4:
        FTBL.DebugLogToFileRemoved("MODE_EXIT\n");
        work->state = 5;
        break;
    case 5:
        if (work->control.fight.fightSuspended) {
            ResumeTrainingFight(work, KNW0_RYO, TRAINING_DEKU);
            FTBL.check_dead_status(1);
        }
        FTBL.FinishLoading();
        FTBL.DebugLogToFileRemoved("MODE_EXIT2\n");
        work->state = 6;
        break;
    case 6:
        Knw0Cleanup(work);
        break;
    default:
        FTBL.DebugLogToFileRemoved("mode error ! : %d\n", work->state);
        FTBL.EventAssertNullsub("./src/et_kanki.c",
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            0x189
#else
            0x19c
#endif
        );
        break;
    }
    IncrementTrainingFrames(work);
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_knw0.hpp"
#include "s2/areas/knw0_authored.hpp"
#include "s2/author.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/fight.hpp"
#include "s2/fight_stage.hpp"
#include "s2/hand.hpp"
#include "s2/map_control.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/weather.hpp"
namespace shenmue::s2::areas {
std::int32_t knw0AdviceShown{};
namespace {
std::uint64_t knw0RetainedMotionTimes[8]{};

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0Nullsub() {
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0PrepareHands(shen_name character) {
    Character *actor = ctrlGetScenarioChara(character);
    SetHighModelXYZ(actor, 1, 1, 0);
    SetHighModelXYZ(actor, 1, 0, 0);
    ApplyCharacterHandPoseCommand(actor, 1, reinterpret_cast<std::byte *>(chestHandPoseCommand), 1);
    ApplyCharacterHandPoseCommand(actor, 0, reinterpret_cast<std::byte *>(chestHandPoseCommand), 1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0LoadResources(Knw0Work &work) {
    if (IsFightActive())
        check_dead_status(1);
    work.motions[0] = 0;
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("KNW0"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("KNW0"), 0);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, SHEN_NAME(BASE));
    EV_FreeAuthorPak(1, "0069");
    EV_SetNewSceneIndex();
    EV_LoadCutsceneFromCurrentScene("0069A000");
    SetMapControlStatusFlag(0, 1);
    SetWeatherUpdateEnabledTo(1);
    RefreshWeatherForCurrentTime(0);
    EV_UpdateWeather();
    FinishLoading();
    shenSetClockAndCompassRenderTo(1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0Cleanup(Knw0Work &work) {
    using enum CameraState;
    EV_stepSetFlags(0, 0xc4);
    hndlSetFlags(ctrlGetScenarioChara(KNW0_RYO));
    hndlSetFlags(ctrlGetScenarioChara(KNW0_KNK));
    ET_AT_KillWork(work.characters);
    SetPlayerControlEnabled(0);
    SetCharaKill(SHEN_NAME(BASE), 1);
    mtwkSetRegionFlag(scenFindMotionwork(KNW0_RYO), 71, 0, MotionRegion::LowerBody);
    for (std::uint32_t *motion = work.motions; *motion; ++motion)
        DeleteMotion(*motion);
    EV_FreeAuthorPak(0, "0069");
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("KNW0"), 0);
    sbtLoadProgram();
    shenSetClockAndCompassRenderTo(0);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work.task);
    EV_NPC_NewLoadSw(1);
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    SetPlayerControlEnabled(1);
    camCtrlSetState(Init);
    camCtrlSetFovTransitionTo(true);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0RootCallback(void *data) {
    Knw0Work &work = *static_cast<Knw0Work *>(data);
    switch (work.state) {
    case 0:
        work.state = 2;
        ++work.frames;
        break;
    case 2:
        EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("KNW0"), 0);
        LoadBlurModelForCharacter(KNW0_RYO, "RYO_B.MT7", 1);
        LoadBlurModelForCharacter(KNW0_KNK, "KNK_B.MT7", 1);
        SetLowQualityHands(ctrlGetScenarioChara(KNW0_RYO));
        SetLowQualityHands(ctrlGetScenarioChara(KNW0_KNK));
        Knw0PrepareHands(KNW0_RYO);
        Knw0PrepareHands(KNW0_KNK);
        Knw0Nullsub();
        work.sequence = QueueCompiledSequence(Knw0RootSequence, SHEN_NAME(SEQP), &work);
        ++work.frames;
        work.state = 3;
        break;
    case 3:
        if (!work.active)
            work.state = 4;
        ++work.frames;
        break;
    case 4:
        work.state = 5;
        ++work.frames;
        break;
    case 5:
        if (work.fightSuspended) {
            work.fightSuspended = 0;
            ResumeFight(1);
            mtwkSetRequestedRootMode(scenFindMotionwork(KNW0_RYO), 2);
            check_dead_status(1);
        }
        FinishLoading();
        ++work.frames;
        work.state = 6;
        break;
    case 6:
        Knw0Cleanup(work);
        ++work.frames;
        break;
    default:
        ++work.frames;
        break;
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void InitializeKnw0() {
    for (std::uint64_t &time : knw0RetainedMotionTimes)
        time = 0;
    knw0AdviceShown = 0;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void RunKnw0(std::uintptr_t entry) {
    SetPlayerControlEnabled(0);
    SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    HLib::Task *task = HLib::EnqueueTaskWithParameter(Knw0RootCallback, 4, 0x0b, sizeof(Knw0Work), KNW0_TASK);
    Knw0Work &work = *static_cast<Knw0Work *>(HLib::GetTaskParameter(task));
    work.task = task;
    work.entryPoint = static_cast<std::int32_t>(entry);
    work.state = 0;
    work.frames = 0;
    work.fightSuspended = 0;
    work.active = 1;
    work.characters = Queue_EVT_AT_ReadChr(task, KNW0_CHARACTERS);
    Knw0LoadResources(work);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace
const ScriptAreaDefinition knw0ScriptDefinition{.areaId = KNW0_AREA, .field04 = 0, .init = InitializeKnw0, .main = RunKnw0};
} // namespace shenmue::s2::areas

#endif
