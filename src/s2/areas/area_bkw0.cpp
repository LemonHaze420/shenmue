#if defined(SHENMUE_EVENT_OVERLAY)
void Bkw0CleanupCallback(void *data) {
    Bkw0Retire(data);
}
#else
#include "s2/areas/bkw0_sequence.hpp"
#include "s2/author.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/debug.hpp"
#include "s2/event_runtime.hpp"
#include "s2/fight.hpp"
#include "s2/flag.hpp"
#include "s2/game_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/load_title.hpp"
#include "s2/map_control.hpp"
#include "s2/motion.hpp"
#include "s2/npc_package.hpp"
#include "s2/particle_effects.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/step_event.hpp"
#include "s2/training_seqp.hpp"
#include "s2/weather.hpp"
namespace shenmue::s2::areas {
const shen_name bkw0TrainingCharacters[]{BKW0_RYO, BKW0_BKN, BKW0_LKN, BKW0_MYS, BKW0_CROWD[0], BKW0_CROWD[1], BKW0_CROWD[2], BKW0_CROWD[3], BKW0_CROWD[4],
    BKW0_CROWD[5], BKW0_CROWD[6], BKW0_CROWD[7], BKW0_CROWD[8], BKW0_CROWD[9], BKW0_CROWD[10], BKW0_CROWD[11], BKW0_CROWD[12], BKW0_CROWD[13], BKW0_CROWD[14],
    BKW0_CROWD[15], BKW0_CROWD[16], BKW0_CROWD[17], EVENT_CHARACTER_INVALID};
const shen_name bkw0BowCharacters[]{BKW0_RYO, BKW0_MYS, BKW0_CROWD[0], BKW0_CROWD[1], BKW0_CROWD[2], BKW0_CROWD[3], BKW0_CROWD[4], BKW0_CROWD[5], BKW0_CROWD[6],
    BKW0_CROWD[7], BKW0_CROWD[8], BKW0_CROWD[9], BKW0_CROWD[10], BKW0_CROWD[11], BKW0_CROWD[12], BKW0_CROWD[13], BKW0_CROWD[14], BKW0_CROWD[15], BKW0_CROWD[16],
    BKW0_CROWD[17], EVENT_CHARACTER_INVALID};
const shen_name *bkw0Characters;
std::int32_t bkw0CrowdOffset, bkw0AdviceIssued;
std::uint32_t bkw0Effects[16];
namespace {
void Bkw0SetupNullsub() {
}
bool Bkw0IsZero(std::int32_t value) {
    return value == 0;
}
void Bkw0RaiseHands(shen_name name) {
    SetHighModelXYZ(ctrlGetScenarioChara(name), 1, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(name), 1, 1, 0);
    ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(name), 0, reinterpret_cast<std::byte *>(openHandPoseCommand), 1);
    ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(name), 1, reinterpret_cast<std::byte *>(openHandPoseCommand), 1);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Bkw0Retire(Bkw0Work *work) {
    int selector = work->selector;
    int i;
    if (!selector)
        FTBL.EV_stepSetFlags(232, 0);
    EventDebugUnregister(3);
    switch (selector) {
    case 0:
        FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(BKW0_RYO));
        FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(BKW0_BKN));
        FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(BKW0_LKN));
        break;
    case 1:
        FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(BKW0_RYO));
        break;
    }
    if (work->characters)
        ET_AT_KillWork(work->characters);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScenarioCharacterKillMode(BKW0_BASE, 1);
    i = 0;
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_RYO), 71, 0, 0);
    for (; work->motions[i]; ++i)
        FTBL.DeleteMotion(work->motions[i]);
    FTBL.EV_FreeAuthorPak(0, "0068");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "BKW0", 0, 0);
    if (!work->selector) {
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.EV_spmBeginSampleExecute(0);
    }
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    if (!selector)
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('W', 'S', '0', '0'), 37);
    else
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('W', 'S', '0', '0'), 36);
}
#else
void Bkw0Retire(Bkw0Work &work) {
    const std::int32_t selector = work.selector;
    if (!selector) {
        EV_stepSetFlags(0, 232);
        hndlSetFlags(ctrlGetScenarioChara(BKW0_RYO));
        hndlSetFlags(ctrlGetScenarioChara(BKW0_BKN));
        hndlSetFlags(ctrlGetScenarioChara(BKW0_LKN));
    } else if (selector == 1)
        hndlSetFlags(ctrlGetScenarioChara(BKW0_RYO));
    if (work.characters)
        ET_AT_KillWork(work.characters);
    SetPlayerControlEnabled(0);
    SetCharaKill(BKW0_BASE, 1);
    mtwkSetRegionFlag(scenFindMotionwork(BKW0_RYO), 71, 0, MotionRegion::LowerBody);
    for (std::uint32_t *motion = work.motions; *motion; ++motion)
        DeleteMotion(*motion);
    EV_FreeAuthorPak(0, "0068");
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("BKW0"), 0);
    if (!work.selector) {
        sbtLoadProgram();
        EV_spmBeginSampleExecute();
    }
    shenSetClockAndCompassRenderTo(0);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work.task);
    EV_scenQueueLoad(g_actNumber, BKW0_RETURN_AREA, selector ? 36 : 37);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueBkw0Event(int selector) {
    HLibTask *task;
    Bkw0Work *work;
    FTBL.DebugLogToFileRemoved("select %d\n", selector);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    task = FTBL.HLib_EnqueueTaskWithParameter(Bkw0RootCallback, 4, 11, sizeof(Bkw0Work), BKW0_TASK);
    work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->state = 0;
    work->frames = 0;
    work->active = 1;
    work->control.fight.fightSuspended = 0;
    work->opponent = BKW0_LKN;
    work->selector = selector;
    switch (selector) {
    case 0:
        bkw0Characters = bkw0TrainingCharacters;
        bkw0CrowdOffset = 4;
        break;
    case 1:
        bkw0Characters = bkw0BowCharacters;
        bkw0CrowdOffset = 2;
        break;
    }
    work->characters = 0;
    work->characters = Queue_EVT_AT_ReadChr(task, bkw0Characters);
    Bkw0LoadResources(work);
    EventDebugRegister(3, Bkw0CleanupCallback, work, 36000);
    FTBL.DebugLogToFileRemoved("wd : %x\n", work);
    FTBL.DebugLogToFileRemoved("hdw : %x\n", &work->control);
    FTBL.DebugLogToFileRemoved("htask : %x\n", work->task);
    FTBL.DebugLogToFileRemoved("End of initialyze\n");
}
void Bkw0LoadResources(Bkw0Work *work) {
    work->motions[0] = 0;
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "BKW0", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "BKW0", 0, 0);
    FTBL.CreateEventCharacter(3, 0, BKW0_BASE);
    FTBL.EV_FreeAuthorPak(1, "0068");
    if (!work->selector) {
        FTBL.EV_SetNewSceneIndex();
        FTBL.EV_LoadCutsceneFromCurrentScene("0068A000");
        FTBL.EV_spmBeginSampleExecute(0);
    }
    FTBL.SetMapControlStatusFlag(0, 1);
    FTBL.SetWeatherUpdateEnabledTo(1);
    FTBL.RefreshWeatherForCurrentTime(0);
    FTBL.UpdateWeather();
    FTBL.CheckIsArgEquZero(1, 1);
    FTBL.ReinitializeLights(1);
    FTBL.SetLightFlagForIndex(0, 2);
    FTBL.SetLightEntryIndex(0, 1);
    FTBL.FinishLoading();
    FTBL.SetRenderClockAndCompassTo(1);
}
void Bkw0RaiseHands(shen_name character) {
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(character), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(character), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(character), 1, (void *)areaLoopHandPoses[11], 1);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(character), 0, (void *)areaLoopHandPoses[11], 1);
}
#endif
void Bkw0RootCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Bkw0Work *work = data;
    int i;
    shen_name name;
    switch (work->state) {
    case 0:
        switch (work->selector) {
        case 0:
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(BKW0_RYO));
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(BKW0_BKN));
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(BKW0_LKN));
            Bkw0RaiseHands(BKW0_RYO);
            Bkw0RaiseHands(BKW0_BKN);
            Bkw0RaiseHands(BKW0_LKN);
            break;
        case 1:
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(BKW0_RYO));
            Bkw0RaiseHands(BKW0_RYO);
            break;
        }
        work->state = 3;
        break;
    case 2: {
        Bkw0TrainingState *stream = (Bkw0TrainingState *)&work->control.fight;
        enum { offset = offsetof(EventFunctionTable, DoesScenarioCharacterExist) - 13 * sizeof(void *) };
        char *api = (char *)&FTBL + offset;
        int pending;

        pending = 1;
        SHENMUE_EVENT_OPAQUE(pending);
    readCharacter:
        name = bkw0Characters[stream->characterIndex];
        if (name == 0xffffffff)
            goto charactersLoaded;
        if (!((EventFunctionTable *)(api - offset))->DoesScenarioCharacterExist(name))
            goto requestCharacter;
        stream->characterLoading = 0;
        ++stream->characterIndex;
        goto readCharacter;
    requestCharacter:
        stream->characterLoading = pending;
        work->state = pending;
        goto finish;
    charactersLoaded:
        work->state = 3;
        break;
    }
    case 1:
        if (FTBL.npcStreamOrLoadHuman(bkw0Characters[work->characterIndex])) {
            ++work->characterIndex;
            work->state = 2;
        }
        break;
    case 3:
        EventDebugCheck(3, 4);
        FTBL.SetWeatherUpdateEnabledTo(1);
        FTBL.RefreshWeatherForCurrentTime(0);
        FTBL.UpdateWeather();
        Bkw0CreateSmoke();
        FTBL.SetLoadingBusy();
        switch (work->selector) {
        case 0:
            FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "BKW0", 0, 0);
            FTBL.LoadBlurModelForCharacter_0(BKW0_RYO, "RYO_B.MT7", 1);
            FTBL.LoadBlurModelForCharacter_0(BKW0_LKN, 0, 1);
            work->sequence = ThrCreate(Bkw0TrainingSequence, SHEN_NAME4('S', 'E', 'Q', 'P'), work);
            break;
        case 1:
            work->sequence = ThrCreate(Bkw0BowSequence, SHEN_NAME4('S', 'E', 'Q', 'P'), work);
            break;
        }
        FTBL.DebugLogToFileRemoved("MODE_MAIN\n");
        work->state = 4;
        break;
    case 4:
        if (!work->active) {
            FTBL.DebugLogToFileRemoved("MODE_MAIN2\n");
            work->state = 5;
        }
        break;
    case 5:
        FTBL.DebugLogToFileRemoved("MODE_EXIT\n");
        work->state = 6;
        break;
    case 6:
        if (work->control.fight.fightSuspended) {
            ResumeTrainingFight((TrainingWork *)work, BKW0_RYO, work->opponent);
            FTBL.check_dead_status(1);
        }
        FTBL.EV_FreeAuthorPak(0, "0068");
        for (i = 0; work->motions[i]; ++i)
            FTBL.DeleteMotion(work->motions[i]);
        Bkw0FreeSmoke();
        FTBL.FinishLoading();
        FTBL.DebugLogToFileRemoved("MODE_EXIT2\n");
        work->state = 7;
        break;
    case 7:
        Bkw0Retire(work);
        break;
    default:
        FTBL.DebugLogToFileRemoved("mode error ! : %d\n", work->state);
        FTBL.EventAssertNullsub("./src/et_bukan.c", 575);
    }
finish:
    IncrementTrainingFrames((TrainingWork *)work);
#else
    Bkw0Work &work = *static_cast<Bkw0Work *>(data);
    switch (work.state) {
    case 0:
        if (!work.selector) {
            SetLowQualityHands(ctrlGetScenarioChara(BKW0_RYO));
            SetLowQualityHands(ctrlGetScenarioChara(BKW0_BKN));
            SetLowQualityHands(ctrlGetScenarioChara(BKW0_LKN));
            Bkw0RaiseHands(BKW0_RYO);
            Bkw0RaiseHands(BKW0_BKN);
            Bkw0RaiseHands(BKW0_LKN);
        } else if (work.selector == 1) {
            SetLowQualityHands(ctrlGetScenarioChara(BKW0_RYO));
            Bkw0RaiseHands(BKW0_RYO);
        }
        work.state = 3;
        break;
    case 1:
        if (EV_npcStreamOrLoadHuman(bkw0Characters[work.characterIndex])) {
            ++work.characterIndex;
            work.state = 2;
        }
        break;
    case 2:
        if (bkw0Characters[work.characterIndex].name == EVENT_CHARACTER_INVALID.name) {
            work.state = 3;
            break;
        }
        while (DoesScenarioCharacterExist(bkw0Characters[work.characterIndex])) {
            ++work.characterIndex;
            work.characterLoading = 0;
            if (bkw0Characters[work.characterIndex].name == EVENT_CHARACTER_INVALID.name) {
                work.state = 3;
                break;
            }
        }
        if (work.state != 3) {
            work.characterLoading = 1;
            work.state = 1;
        }
        break;
    case 3:
        SetWeatherUpdateEnabledTo(1);
        RefreshWeatherForCurrentTime(0);
        EV_UpdateWeather();
        Bkw0CreateSmoke();
        Bkw0SetupNullsub();
        if (!work.selector) {
            EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("BKW0"), 0);
            LoadBlurModelForCharacter(BKW0_RYO, "RYO_B.MT7", 1);
            LoadBlurModelForCharacter(BKW0_LKN, nullptr, 1);
            work.sequence = QueueCompiledSequence(Bkw0TrainingSequence, BKW0_SEQUENCE, &work);
        } else if (work.selector == 1)
            work.sequence = QueueCompiledSequence(Bkw0BowSequence, BKW0_SEQUENCE, &work);
        work.state = 4;
        break;
    case 4:
        if (!work.active)
            work.state = 5;
        break;
    case 5:
        work.state = 6;
        break;
    case 6:
        if (work.fightSuspended) {
            RetireTrainingFight(&work, BKW0_RYO);
            check_dead_status(1);
        }
        EV_FreeAuthorPak(0, "0068");
        for (std::uint32_t *motion = work.motions; *motion; ++motion)
            DeleteMotion(*motion);
        for (std::int32_t i = 0; i < 2; ++i)
            FreeParticleEffect(0, bkw0Effects[i]);
        FinishLoading();
        work.state = 7;
        break;
    case 7:
        Bkw0Retire(work);
        break;
    default:
        break;
    }
    ++work.frames;
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
void Bkw0LoadResources(Bkw0Work &work) {
    work.motions[0] = 0;
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("BKW0"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("BKW0"), 0);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, BKW0_BASE);
    EV_FreeAuthorPak(1, "0068");
    if (!work.selector) {
        EV_SetNewSceneIndex();
        EV_LoadCutsceneFromCurrentScene("0068A000");
        EV_spmBeginSampleExecute();
    }
    SetMapControlStatusFlag(0, 1);
    SetWeatherUpdateEnabledTo(1);
    RefreshWeatherForCurrentTime(0);
    EV_UpdateWeather();
    Bkw0IsZero(1);
    EV_ReinitLights(1);
    EV_SetLightFlagForIndex(0, 2);
    EV_SetIndexForLightEntry(0, 1);
    FinishLoading();
    shenSetClockAndCompassRenderTo(1);
}
} // namespace
void InitializeBkw0Event() {
    for (std::uint32_t &effect : bkw0Effects)
        effect = 0;
    bkw0Characters = nullptr;
    bkw0CrowdOffset = 0;
    bkw0AdviceIssued = 0;
}
namespace {
void QueueBkw0Event(std::int32_t selector) {
    EV_debug_log("BKW0\\eBKW0_et_bukan.c", 290, "select %d\n", selector);
    SetPlayerControlEnabled(0);
    SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    HLib::Task *task = HLib::EnqueueTaskWithParameter(Bkw0RootCallback, 4, 0x0b, sizeof(Bkw0Work), BKW0_TASK);
    Bkw0Work &work = *static_cast<Bkw0Work *>(HLib::GetTaskParameter(task));
    work.task = task;
    work.state = 0;
    work.frames = 0;
    work.active = 1;
    work.fightSuspended = 0;
    work.opponent = BKW0_LKN;
    work.selector = selector;
    if (!selector) {
        bkw0Characters = bkw0TrainingCharacters;
        bkw0CrowdOffset = 4;
    } else if (selector == 1) {
        bkw0Characters = bkw0BowCharacters;
        bkw0CrowdOffset = 2;
    }
    work.characters = nullptr;
    work.characters = Queue_EVT_AT_ReadChr(task, bkw0Characters);
    Bkw0LoadResources(work);
}
} // namespace
void RunBkw0Event(std::uintptr_t) {
    QueueBkw0Event(g_entryPoint);
}
const ScriptAreaDefinition bkw0ScriptDefinition{.areaId = BKW0_AREA, .field04 = 0, .init = InitializeBkw0Event, .main = RunBkw0Event};
} // namespace shenmue::s2::areas
#endif
