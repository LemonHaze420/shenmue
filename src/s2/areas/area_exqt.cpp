#if defined(SHENMUE_EVENT_OVERLAY)
#define SHENMUE_EVENT_EXQT_DATA 1
#endif
#include "s2/areas/area_exqt.hpp"
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_debug_dc.h"
#include "s2/event_utility_dc.h"
#if defined(SHENMUE_TARGET_S2_DC_EU)
enum { EXQT_CHOICE_START = 36, EXQT_CHOICE_DECLINE = 23, EXQT_CHOICE_CONTINUE_DECLINE = 34 };
#else
enum { EXQT_CHOICE_START = 74, EXQT_CHOICE_DECLINE = 75, EXQT_CHOICE_CONTINUE_DECLINE = 75 };
#endif
const char exqtPackage[] = "EXQT";
#define EXQT_SET_VECTOR(v, a, b, c) \
    do { \
        (v).x = (a); \
        (v).y = (b); \
        (v).z = (c); \
    } while (0)
#else
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/load_title.hpp"
#include "s2/map_control.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pause.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"

namespace shenmue::s2::areas {
namespace {

void ExciteRemovedLogger() {
}
void RestoreExciteHands() {
    SetLowQualityHands(ctrlGetCharaByName(EXQT_RYO));
    SetHighModelXYZ(ctrlGetCharaByName(EXQT_RYO), 1, 0, 0);
    SetHighModelXYZ(ctrlGetCharaByName(EXQT_RYO), 1, 1, 0);
}
void ExciteAward(void *) {
    if (!filmCheckFadeTrackColour()) {
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1746, 1);
        HLib::MarkCurrentTaskForCleanup();
        scenFreeEvent("EXQT.EV3");
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("EXQT"), 0);
    }
}
void ExciteExitToOmake(void *) {
    if (!filmCheckFadeTrackColour()) {
        HLib::MarkCurrentTaskForCleanup();
        scenFreeEvent("EXQT.EV3");
        EV_scenQueueLoad(g_actNumber, EXQT_OMAKE, 1);
    }
}
void ExitExcite(ExciteState &state) {
    using enum CameraState;
    if (state.game.score >= state.game.best)
        SetSavedMinigameScore(SavedScoreType::ExciteQTE_BestScore, state.game.score);
    SetSavedMinigameScore(SavedScoreType::ExciteQTE_ContinuedScore, state.game.score);
    hndlSetFlags(ctrlGetCharaByName(EXQT_RYO));
    EV_SetCharaControllerFlags(EXQT_RYO, 2, static_cast<NpcCharacterControllerState>(1));
    EV_SetCharaControllerFlags(EXQT_RYO, 3, static_cast<NpcCharacterControllerState>(1));
    mtwkRequestMotion(scenFindMotionwork(EXQT_RYO), 0xf002, MotionRegion::LowerBody);
    mtwkSetRegionFlag(scenFindMotionwork(EXQT_RYO), 71, 0, MotionRegion::LowerBody);
    spmFadeOut();
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014)) {
        sbtLoadProgram();
        EV_spmBeginSampleExecute();
    }
    EV_FreeAuthorPak(0, "0116E");
    EV_EventSetUpHelpIcon_0(0, 0);
    EV_NPC_NewLoadSw(1);
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014))
        HLib::SetCurrentTaskTo(ExciteExitToOmake);
    else {
        EVS_LoopCamera(0, shen_name{0}, shen_name{0});
        camCtrlSetFovTransitionTo(true);
        camCtrlSetState(Init);
        if (state.game.score < 200000 || (state.game.flags & 16)) {
            HLib::MarkCurrentTaskForCleanup();
            scenFreeEvent("EXQT.EV3");
            SetPlayerControlEnabled(1);
            EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("EXQT"), 0);
            SetScreenFilmFade(15, 255, 0, 0, 0, 0, 0, 0, 0);
        } else
            HLib::SetCurrentTaskTo(ExciteAward);
    }
}
} // namespace

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void InitializeExqt() {
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void InitializeExcitePosition(ExciteTaskWork *work)
#else
void InitializeExcitePosition(ExciteState &state)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EnsureCharacterDraw(EXQT_MACHINE);
#endif
    FTBL.SetPlayerControlEnabled(0);
    {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        register unsigned int player __asm__("r9");
#else
        register unsigned int player __asm__("r8");
#endif
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(player = EXQT_RYO), 0xf002, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(player), 71, 0, 0);
        EVT_AT_SetPosAng(player, EXQT_MACHINE, 0.0f, 0.7179999947547913f, 0.0f, -1);
        FTBL.EV_SetCharaControllerFlags(player, 2, 0);
        FTBL.EV_SetCharaControllerFlags(player, 3, 0);
    }
    work->state.state = 0;
#else
    EV_EnsureCharacterDraw(EXQT_MACHINE);
    SetPlayerControlEnabled(0);
    mtwkRequestMotion(scenFindMotionwork(EXQT_RYO), 0xf002, MotionRegion::LowerBody);
    mtwkSetRegionFlag(scenFindMotionwork(EXQT_RYO), 71, 0, MotionRegion::LowerBody);
    EVT_AT_SetPosAng(EXQT_RYO, EXQT_MACHINE, 0, .718f, 0, -1);
    EV_SetCharaControllerFlags(EXQT_RYO, 2, static_cast<NpcCharacterControllerState>(0));
    EV_SetCharaControllerFlags(EXQT_RYO, 3, static_cast<NpcCharacterControllerState>(0));
    state.game.state = 0;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void ResetExciteGame(ExciteTaskWork *work)
#else
void ResetExciteGame(ExciteState &state)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    work->state.score = 0;
    work->state.successes = 0;
    work->state.cumulativeBonus = 0.0;
    work->state.timingBonus = 0.0;
    work->state.lives = '\x03';
    work->state.waitElapsed = 0;
    work->state.waitTarget = 0x28;
    work->state.cycle = 0;
    work->state.patternByte = '\0';
    work->state.tier = 0;
    work->state.timeScale = 8.0;
    work->state.patternScale = 3.0;
    work->state.patternStage = 0;
    work->state.immediateAdvance = 0;
    ClearExciteInput(&work->state.input);
    InitializeExciteMachineParts();
    HideExciteMachineParts();
    ResetExciteMachineDisplay();
    return;
#else
    state.lives = 3;
    state.game.score = 0;
    state.game.successes = 0;
    state.game.cumulativeBonus = 0;
    state.game.timingBonus = 0;
    state.game.waitElapsed = 0;
    state.cycle = 0;
    state.patternByte = 0;
    state.patternStage = 0;
    state.immediateAdvance = 0;
    state.game.waitTarget = 40;
    state.patternScale = 3;
    state.tier = 0;
    state.timeScale = 8;
    ExciteInput &input = state.controls.excite.input;
    input.required = 0;
    input.pressed = 0;
    input.window = 0;
    input.elapsed = 0;
    input.attempts = 0;
    MapControlData *control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    Character *character = GetScenarioCharacterNode(control->scenarioTask, EXQT_MACHINE);
    if (character && character->model) {
        ShowElementByIndex(UIElement::QteMinigame);
        SetQteMinigameModel(static_cast<MT7Model *>(character->model));
    }
    InitializeExciteMachineParts();
    HideExciteMachineParts();
    ResetExciteMachineDisplay();
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) RunExqt(unsigned int *argument)
#else
void RunExqt(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    ExciteTaskWork *work;
    int result;

    task = FTBL.HLib_EnqueueTaskWithParameter((HLibTaskCallback)ExciteMain, '\x06', '\v', 0xa0, 0x544e5645);
    work = FTBL.HLib_GetTaskParameter(task);
    work->state.flags = *argument;
    work->state.score = 0;
    result = FTBL.GetSavedMinigameScore(0);
    work->state.best = result;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (result == 0) {
        work->state.best = 3000;
    }
#else
    if (result < 0x2711) {
        work->state.best = 10000;
    }
#endif
    result = FTBL.GetSavedMinigameScore(1);
    work->state.continued = result;
    InitializeExcitePosition(work);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->soundScene = FTBL.GetSelectedSoundSceneIndex();
    strcpy(work->audio, FTBL.shenGetCurrentSbt());
    strcpy(work->bgm, FTBL.GetCurrentBgm());
#else
    result = FTBL.EV_GetPlayerFlag(0xb, 0x3f6);
    if (result == 0) {
        FTBL.EV_SetNewSceneIndex();
    }
    FTBL.EV_spmBeginSampleExecute(0);
#endif
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(EXQT_RYO));
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(EXQT_RYO), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(EXQT_RYO), 1, 1, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, exqtPackage, 0, 0);
    return;
#else
    HLib::Task *task = HLib::EnqueueTaskWithParameter(ExciteMain, 6, 11, sizeof(ExciteTaskWork), EXQT_TASK);
    ExciteState &state = static_cast<ExciteTaskWork *>(HLib::GetTaskParameter(task))->state;
    state.game.flags = *reinterpret_cast<const std::uint32_t *>(argument);
    state.game.score = 0;
    const std::int32_t best = GetSavedMinigameScore(0);
    state.game.best = best > 10000 ? best : 10000;
    state.game.continued = GetSavedMinigameScore(1);
    InitializeExcitePosition(state);
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014))
        EV_SetNewSceneIndex();
    EV_spmBeginSampleExecute();
    RestoreExciteHands();
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("EXQT"), 0);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void ExciteAward(void *data)

{
    int result;

    result = FTBL.filmCheckFadeTrackColour();
    if (result == 0) {
        FTBL.EV_SetPlayerFlag(0xc, 0x6d2, 1);
        FTBL.HLib_MarkCurrentTaskForCleanup();
        FTBL.scenFreeEvent("EXQT.EV3");
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, exqtPackage, 0, 0);
    }
    return;
}
#endif

void ExitExcite(ExciteTaskWork *work)

{
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int result;
#endif

    if (work->state.score >= work->state.best) {
        FTBL.SetSavedMinigameScore(0, work->state.score);
    }
    FTBL.SetSavedMinigameScore(1, work->state.score);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(EXQT_RYO));
    FTBL.EV_SetCharaControllerFlags(EXQT_RYO, 2, 1);
    FTBL.EV_SetCharaControllerFlags(EXQT_RYO, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetPlayerControlEnabled(1);
    FTBL.EVS_LoopCamera(0, 0, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.EV_LoadCutsceneFromCurrentScene(work->bgm);
    FTBL.EV_FreeAuthorPak(0, "0116E");
    FTBL.EV_LoadAudio(work->audio, work->soundScene);
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.HLib_MarkCurrentTaskForCleanup();
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, exqtPackage, 0, 0);
    FTBL.scenFreeEvent("EXQT.EV3");
    return;
#else
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(EXQT_RYO), 0xf002, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(EXQT_RYO), 0x47, 0, 0);
    FTBL.spmFadeOut(0);
    result = FTBL.EV_GetPlayerFlag(0xb, 0x3f6);
    if (result == 0) {
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.EV_spmBeginSampleExecute(0);
    }
    FTBL.EV_FreeAuthorPak(0, "0116E");
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.EV_NPC_NewLoadSw_0(1);
    result = FTBL.EV_GetPlayerFlag(0xb, 0x3f6);
    if (result) {
        FTBL.HLib_SetCurrentTaskTo(ExciteExitToOmake);
    } else {
        FTBL.EVS_LoopCamera(0, 0, 0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        if ((work->state.score >= 200000) && ((work->state.flags & 0x10) == 0)) {
            FTBL.HLib_SetCurrentTaskTo(ExciteAward);
        } else {
            FTBL.HLib_MarkCurrentTaskForCleanup();
            FTBL.scenFreeEvent("EXQT.EV3");
            FTBL.SetPlayerControlEnabled(1);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, exqtPackage, 0, 0);
            FTBL.SetScreenFilmFade(0xf, 0xff, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    return;
#endif
}

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void ExciteExitToOmake(void *data)

{
    int result;

    result = FTBL.filmCheckFadeTrackColour();
    if (result == 0) {
        FTBL.HLib_MarkCurrentTaskForCleanup();
        FTBL.scenFreeEvent("EXQT.EV3");
        FTBL.EV_scenQueueLoad(g_actNumber, 0x4b414d4f, 1);
    }
    return;
}
#endif
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ExciteMain(ExciteTaskWork *work)
#else
void ExciteMain(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    UpdateExciteDisplay(work);
    FTBL.EV_EventSetUpHelpIcon_0(4, 0);
    switch (work->state.state) {
    case 0:
        InitializeExcitePosition(work);
        ResetExciteGame(work);
        FTBL.EV_LoadCutsceneFromCurrentScene("0116E000.smp");
        FTBL.EV_FreeAuthorPak(1, "0116");
        work->state.state = 1;
        break;
    case 1:
        StartExciteIntro();
        work->state.waitElapsed = 0;
        work->state.waitTarget = 200;
        work->state.state = 2;
        break;
    case 2:
        if (WaitExcite(work) != 1) {
            return;
        }
        work->state.state = 3;
        break;
    case 3:
        if (FTBL.shenGetCtrlSpeakIconFlag() == 74) {
            work->state.state = 4;
            break;
        }
        if (FTBL.shenGetCtrlSpeakIconFlag() == 75) {
            work->state.score = work->state.continued;
            work->state.state = 19;
            break;
        }
        if (!FTBL.GetShouldRenderIcons(2)) {
            work->state.score = work->state.continued;
            work->state.state = 19;
        }
        break;
    case 4:
        if (work->state.flags != 0) {
            StartExciteFreeIntro();
            work->state.waitElapsed = 0;
            work->state.waitTarget = 28;
            work->state.state = 5;
        } else if (FTBL.GetPlayerStat(2) - 5 < 0) {
            work->state.score = work->state.continued;
            work->state.state = 30;
        } else {
            StartExcitePaidIntro();
            work->state.waitElapsed = 0;
            work->state.waitTarget = 145;
            work->state.state = 5;
        }
        break;
    case 5:
        if (WaitExcite(work) != 1) {
            return;
        }
        ExciteRemovedLogger(work);
        FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(EXQT_RYO));
        work->state.waitElapsed = 0;
        work->state.waitTarget = 0x28;
        work->state.state = 6;
        break;
    case 6:
        FTBL.SetMinigameSeed(7);
        FTBL.SetLoadingBusy();
        HideExciteMachineParts();
        FTBL.EV_LoadAudio("01160000.sbt", 1);
        QueueExcitePart(0xaa, 1, 0);
        QueueExcitePart(0xaa, 0, 0xe);
        QueueExcitePart(0xaa, 1, 0x1c);
        QueueExcitePart(0xaa, 0, 0x2a);
        QueueExcitePart(0xaa, 1, 0x38);
        QueueExcitePart(0xaa, 0, 0x46);
        FTBL.EVS_LoopCamera(0x1bb2, EXQT_MACHINE, EXQT_MACHINE);
        work->state.waitElapsed = 0;
        work->state.waitTarget = 0x54;
        work->state.state = 7;
        break;
    case 7:
        if (WaitExcite(work) != 1) {
            return;
        }
        SetExciteMachinePart(0xa9, 1);
        SetExciteMachinePart(0xaa, 1);
        SetExciteMachinePart(0xb0, 1);
        UpdateExciteLives(work);
        work->state.waitElapsed = 0;
        work->state.waitTarget = 0x28;
        work->state.state = 8;
        QueueExciteStageDisplay(work);
        work->state.patternStage = 1;
        return;
    case 8:
        if (WaitExcite(work) != 1) {
            return;
        }
        FTBL.EV_LoadAudio("01160000.sbt", 0);
        work->state.waitElapsed = 0;
        work->state.waitTarget = 0;
        work->state.state = 9;
        break;
    case 9:
        if (work->state.immediateAdvance == 1) {
            work->state.state = 11;
            break;
        }
        if (WaitExcite(work) == 1) {
            work->state.state = 11;
        }
        break;
    default:
        goto finished;
    case 0xb:
        BuildExciteInput(work);
        work->state.state = 0xc;
        break;
    case 0xc:
        if (PollGameCenterInput(&work->state.input) != 1) {
            return;
        }
        work->state.state = 0xd;
        return;
    case 0xd:
        ComputeExciteBonus(work);
        if (ConsumeGameCenterInput(&work->state.input) == 1) {
            work->state.successes = work->state.successes + 1;
            work->state.state = 0xf;
        } else {
            FTBL.EVS_LoopCamera(0x1bb2, EXQT_MACHINE, EXQT_MACHINE);
            work->state.state = 0x10;
        }
        break;
    case 0xf:
        AccumulateExciteBonus(work);
        UpdateExciteScore(work);
        work->state.state = 9;
        break;
    case 0x10:
        work->state.immediateAdvance = 0;
        if (ConsumeExciteLife(work) == 1) {
            ExciteLostLife(1);
            work->state.retryFrames = 0;
        } else {
            ExciteLostLife(0);
            work->state.retryFrames = work->state.waitTarget ? work->state.waitTarget : 1;
        }
        work->state.waitElapsed = 0;
        work->state.waitTarget = 0x37;
        work->state.state = 0x11;
        FTBL.ProcessAicaCommand(0x1200a0, 0);
        EVT_AT_SetSound(0x187, -1);
        return;
    case 0x11:
        if (WaitExcite(work) != 1) {
            return;
        }
        if (work->state.retryFrames != 0) {
            FTBL.EVS_LoopCamera(0x1bb2, EXQT_MACHINE, EXQT_MACHINE);
            work->state.waitTarget = 0x3c;
            work->state.state = 9;
            FTBL.EV_LoadAudio("01160000.sbt", 0);
            return;
        }
        {
            int score = work->state.score;
            if (score >= work->state.best) {
                work->state.best = score;
                work->state.state = 0x14;
            } else {
                work->state.state = 0x16;
            }
        }
        break;
    case 0x14:
        EVT_AT_SetSound(0x185, -1);
        ExciteHighScoreReaction();
        work->state.waitElapsed = 0;
        work->state.waitTarget = 0x55;
        work->state.state = 0x15;
        break;
    case 0x15:
        if (WaitExcite(work) == 1) {
            work->state.state = 0x16;
        }
        break;
    case 0x12:
        if (WaitExcite(work) == 1) {
            work->state.state = 0xc;
        }
        break;
    case 0x16:
        HideExciteMachineParts();
        SetExciteMachinePart(0xa6, 1);
        QueueExciteResultDisplay(work);
        FTBL.EVS_LoopCamera(0x1bb2, EXQT_MACHINE, EXQT_MACHINE);
        work->state.waitElapsed = 0;
        work->state.waitTarget = 0x54;
        work->state.state = 0x17;
        break;
    case 0x17:
        if (WaitExcite(work) == 1) {
            work->state.state = 0x18;
        }
        break;
    case 0x18:
        FTBL.FinishLoading();
        ExciteFinishedReaction();
        work->state.waitElapsed = 0;
        work->state.waitTarget = 100;
        work->state.state = 0x19;
        break;
    case 0x19:
        if (WaitExcite(work) == 1) {
            work->state.state = 0x13;
        }
        break;
    case 0x1e:
        FTBL.DebugLogToFileRemoved("EXQT_NOMONEY_SA\n");
        {
            int delay = ExciteNoMoneyReaction();
            register int zero __asm__("r1") = 0;
            work->state.waitTarget = delay;
            work->state.waitElapsed = zero;
        }
        work->state.state = 0x1f;
        break;
    case 0x1f:
        FTBL.DebugLogToFileRemoved("EXQT_NOMONEY_SA_NO\n");
        if (WaitExcite(work) == 1) {
            work->state.state = 0x13;
        }
        goto finished;
    case 0x13:
        ResetExciteMachineDisplay();
        ExitExcite(work);
        work->state.state = 0;
        break;
    }
finished:
    return;
#else
    int result;

    UpdateExciteDisplay(work);
    FTBL.EV_EventSetUpHelpIcon_0(4, 0);
    switch (work->state.state) {
    case 0:
        if (FTBL.filmCheckFadeTrackColour() == 0) {
            InitializeExcitePosition(work);
            ResetExciteGame(work);
            FTBL.EV_LoadCutsceneFromCurrentScene("0116E000.smp");
            FTBL.EV_FreeAuthorPak(1, "0116");
            work->state.state = 1;
        }
        break;
    case 1:
        if (work->state.flags & 4)
            StartExciteIntro(1);
        else
            StartExciteIntro(0);
        if (work->state.flags & 2) {
            FTBL.SetScreenFilmFade(0x20, 0xff, 0, 0, 0, 0, 0, 0, 0);
            work->state.flags &= ~2;
        }
        work->state.waitElapsed = 0;
        work->state.waitTarget = 200;
        work->state.state = 2;
        break;
    case 2:
        if (WaitExcite(work) == 1) {
            work->state.state = 3;
        }
        break;
    case 3:
        if (FTBL.shenGetCtrlSpeakIconFlag() == EXQT_CHOICE_START || FTBL.shenGetCtrlSpeakIconFlag() == 37) {
            FTBL.SetMGOTOSIDAMA(5, 1);
            work->state.state = 4;
            break;
        }
        if (FTBL.shenGetCtrlSpeakIconFlag() == EXQT_CHOICE_CONTINUE_DECLINE
#if defined(SHENMUE_TARGET_S2_DC_EU)
            || FTBL.shenGetCtrlSpeakIconFlag() == EXQT_CHOICE_DECLINE
#endif
        ) {
            work->state.score = work->state.continued;
            work->state.flags |= 16;
            work->state.state = 19;
            break;
        }
        if (!FTBL.GetShouldRenderIcons(2)) {
            work->state.score = work->state.continued;
            work->state.flags |= 16;
            work->state.state = 19;
        }
        break;
    case 4: {
        register int delay __asm__("r1");
        if (work->state.flags & 1) {
            StartExciteFreeIntro();
            work->state.waitElapsed = 0;
            delay = 28;
        } else {
            if (FTBL.GetPlayerStat(2) - 5 < 0) {
                work->state.score = work->state.continued;
                work->state.state = 31;
                return;
            }
            StartExcitePaidIntro((work->state.flags & 4) != 0);
            work->state.waitElapsed = 0;
            delay = 145;
        }
        work->state.waitTarget = delay;
        work->state.state = 5;
        break;
    }
    case 5:
        if (WaitExcite(work) == 1) {
            ExciteRemovedLogger(work);
            FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(EXQT_RYO));
            work->state.waitElapsed = 0;
            work->state.waitTarget = 0x28;
            work->state.state = 6;
        }
        break;
    case 6:
        FTBL.SetMinigameSeed(7);
        FTBL.SetLoadingBusy();
        HideExciteMachineParts();
        FTBL.spmFadeOut(0);
        FTBL.EV_LoadAudio("01160000.sbt", 1);
        FTBL.EV_spmBeginSampleExecute(0);
        QueueExcitePart(0xaa, 1, 0);
        QueueExcitePart(0xaa, 0, 0xe);
        QueueExcitePart(0xaa, 1, 0x1c);
        QueueExcitePart(0xaa, 0, 0x2a);
        QueueExcitePart(0xaa, 1, 0x38);
        QueueExcitePart(0xaa, 0, 0x46);
        FTBL.EVS_LoopCamera(0x1bb2, EXQT_MACHINE, EXQT_MACHINE);
        work->state.waitElapsed = 0;
        work->state.waitTarget = 0x54;
        work->state.state = 7;
        break;
    case 7:
        if (WaitExcite(work) == 1) {
            SetExciteMachinePart(0xa9, 1);
            SetExciteMachinePart(0xaa, 1);
            SetExciteMachinePart(0xb0, 1);
            UpdateExciteLives(work);
            work->state.waitElapsed = 0;
            work->state.waitTarget = 0x28;
            work->state.state = 8;
            QueueExciteStageDisplay(work);
            work->state.patternStage = 1;
        }
        break;
    case 8:
        if (WaitExcite(work) != 1) {
            return;
        }
        FTBL.spmFadeOut(0);
        FTBL.EV_LoadAudio("01160000.sbt", 0);
        FTBL.EV_spmBeginSampleExecute(0);
        work->state.waitElapsed = 0;
        work->state.waitTarget = 0;
        work->state.state = 9;
        break;
    case 9:
        if ((work->state.immediateAdvance == 1) || (result = WaitExcite(work), result == 1)) {
            work->state.state = 0xb;
        }
        break;
    case 0xb:
        BuildExciteInput(work);
        work->state.state = 12;
        break;
    case 0xc:
        result = PollGameCenterInput(&work->state.input);
        if (result == 1) {
            work->state.state = 0xd;
        }
        break;
    case 0xd:
        ComputeExciteBonus(work);
        result = ConsumeGameCenterInput(&work->state.input);
        if (result == 1) {
            work->state.successes = work->state.successes + 1;
            work->state.state = 0xf;
        } else {
            FTBL.EVS_LoopCamera(0x1bb2, EXQT_MACHINE, EXQT_MACHINE);
            work->state.state = 0x10;
        }
        break;
    case 0xf:
        AccumulateExciteBonus(work);
        UpdateExciteScore(work);
        work->state.state = 9;
        break;
    case 0x10:
        work->state.immediateAdvance = 0;
        result = ConsumeExciteLife(work);
        if (result == 1) {
            ExciteLostLife(1);
            work->state.retryFrames = 0;
        } else {
            ExciteLostLife(0);
            work->state.retryFrames = work->state.waitTarget ? work->state.waitTarget : 1;
        }
        work->state.waitElapsed = 0;
        work->state.waitTarget = 0x37;
        work->state.state = 0x11;
        FTBL.ProcessAicaCommand(0x1200a0, 0);
        EVT_AT_SetSound(0x187, 0xffffffff);
        break;
    case 0x11:
        if (WaitExcite(work) != 1) {
            return;
        }
        if (work->state.retryFrames != 0) {
            FTBL.EVS_LoopCamera(0x1bb2, EXQT_MACHINE, EXQT_MACHINE);
            work->state.waitTarget = 0x3c;
            work->state.state = 9;
            FTBL.spmFadeOut(0);
            FTBL.EV_LoadAudio("01160000.sbt", 0);
            FTBL.EV_spmBeginSampleExecute(0);
            return;
        }
        if (work->state.score >= work->state.best) {
            work->state.best = work->state.score;
            work->state.state = 0x15;
            return;
        }
        work->state.state = 23;
        break;
    case 0x15:
        EVT_AT_SetSound(0x185, 0xffffffff);
        ExciteHighScoreReaction();
        work->state.waitElapsed = 0;
        work->state.waitTarget = 0x55;
        work->state.state = 0x16;
        break;
    case 0x16:
        if (WaitExcite(work) != 1) {
            return;
        }
        work->state.state = 0x17;
        break;
    case 0x12:
        if (WaitExcite(work) != 1) {
            return;
        }
        work->state.state = 0xc;
        break;
    case 0x17:
        HideExciteMachineParts();
        SetExciteMachinePart(0xa6, 1);
        QueueExciteResultDisplay(work);
        FTBL.EVS_LoopCamera(0x1bb2, EXQT_MACHINE, EXQT_MACHINE);
        work->state.waitElapsed = 0;
        work->state.waitTarget = 0x54;
        work->state.state = 0x18;
        break;
    case 0x18:
        if (WaitExcite(work) == 1) {
            work->state.state = 0x19;
        }
        break;
    case 0x19:
        FTBL.FinishLoading();
        ExciteFinishedReaction(work->state.score, work->state.best);
        work->state.waitElapsed = 0;
        work->state.waitTarget = 100;
        work->state.state = 0x1a;
        break;
    case 0x1a:
        if (WaitExcite(work) != 1) {
            return;
        }
        result = FTBL.EV_GetPlayerFlag(0xb, 0x3f6);
        if (result != 0) {
            work->state.continued = work->state.score;
            ResetExciteGame(work);
            work->state.state = 1;
            work->state.flags = work->state.flags | 4;
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(EXQT_RYO));
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(EXQT_RYO), 1, 0, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(EXQT_RYO), 1, 1, 0);
            return;
        }
        work->state.state = 20;
        break;
    case 0x1f:
        FTBL.DebugLogToFileRemoved("EXQT_NOMONEY_SA\n");
        result = ExciteNoMoneyReaction();
        {
            register int zero __asm__("r1") = 0;
            work->state.waitTarget = result;
            work->state.waitElapsed = zero;
        }
        work->state.state = 0x20;
        break;
    case 0x20:
        FTBL.DebugLogToFileRemoved("EXQT_NOMONEY_SA_NO\n");
        if (WaitExcite(work) != 1) {
            return;
        }
        work->state.state = 0x14;
        break;
    case 0x13: {
        int base = (work->state.flags & 4) ? 2 : 0;
        int choice = FTBL.shenGetRandomInt32((work->state.flags & 4) ? 3 : 2) + base;
        switch (choice) {
        case 0:
            EVT_AT_SetVoice("0116A010", 1);
            break;
        case 1:
            EVT_AT_SetVoice("0116A011", 1);
            break;
        case 2:
            EVT_AT_SetVoice("0116A011", 1);
            break;
        case 3:
            EVT_AT_SetVoice("0116A020", 1);
            break;
        case 4:
            EVT_AT_SetVoice("0116A038", 1);
            break;
        }
        work->state.state = 0x14;
        FTBL.HLib_SetupTaskDelay(0x28);
        break;
    }
    case 0x14:
        if (work->state.flags & 8) {
            ResetExciteMachineDisplay();
            ExitExcite(work);
            work->state.state = 0;
        } else {
            work->state.flags |= 8;
            FTBL.SetScreenFilmFade(0x10, 0, 0, 0, 0, 0xff, 0, 0, 0);
            FTBL.HLib_SetupTaskDelay(0x10);
        }
        break;
    }
    return;
#endif
#else
    ExciteState &state = static_cast<ExciteTaskWork *>(data)->state;
    ExciteGameState &game = state.game;
    ExciteInput &input = state.controls.excite.input;
    UpdateExciteDisplay(state);
    EV_EventSetUpHelpIcon_0(4, 0);
    switch (game.state) {
    case 0:
        if (!filmCheckFadeTrackColour()) {
            InitializeExcitePosition(state);
            ResetExciteGame(state);
            EV_LoadCutsceneFromCurrentScene("0116E000.smp");
            EV_FreeAuthorPak(1, "0116");
            game.state = 1;
        }
        return;
    case 1:
        StartExciteIntro((game.flags & 4) != 0);
        if (game.flags & 2) {
            SetScreenFilmFade(32, 255, 0, 0, 0, 0, 0, 0, 0);
            game.flags &= ~2U;
        }
        game.waitElapsed = 0;
        game.waitTarget = 200;
        game.state = 2;
        return;
    case 2:
        if (game.waitElapsed < game.waitTarget)
            break;
        game.state = 3;
        game.waitElapsed = 0;
        return;
    case 3:
        if (shenGetCtrlSpeakIconFlag() == 36 || shenGetCtrlSpeakIconFlag() == 37) {
            SetCurrentGameFlag(5, 1);
            game.state = 4;
        } else if (shenGetCtrlSpeakIconFlag() == 34 || shenGetCtrlSpeakIconFlag() == 23 || !GetShouldRenderIcons(RenderIconSlot::ActionSelector)) {
            game.flags |= 16;
            game.score = game.continued;
            game.state = 19;
        }
        return;
    case 4:
        if (game.flags & 1) {
            StartExciteFreeIntro();
            game.waitElapsed = 0;
            game.waitTarget = 28;
            game.state = 5;
        } else if (static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)) - 5 >= 0) {
            StartExcitePaidIntro((game.flags & 4) != 0);
            game.waitElapsed = 0;
            game.waitTarget = 145;
            game.state = 5;
        } else {
            game.score = game.continued;
            game.state = 31;
        }
        return;
    case 5:
        if (game.waitElapsed < game.waitTarget)
            break;
        game.waitElapsed = 0;
        hndlSetFlags(ctrlGetCharaByName(EXQT_RYO));
        game.waitElapsed = 0;
        game.waitTarget = 40;
        game.state = 6;
        return;
    case 6:
        SetSharedPrngSeed(7);
        ExciteRemovedLogger();
        HideExciteMachineParts();
        spmFadeOut();
        EV_LoadAudio("01160000.sbt", 1);
        EV_spmBeginSampleExecute();
        for (std::int32_t i = 0; i < 6; ++i)
            QueueExcitePart(170, (i & 1) == 0, 14 * i);
        EVS_LoopCamera(7090, EXQT_MACHINE, EXQT_MACHINE);
        game.waitElapsed = 0;
        game.waitTarget = 84;
        game.state = 7;
        return;
    case 7:
        if (game.waitElapsed < game.waitTarget)
            break;
        game.waitElapsed = 0;
        SetExciteMachinePart(169, 1);
        SetExciteMachinePart(170, 1);
        SetExciteMachinePart(176, 1);
        UpdateExciteLives(state);
        game.waitElapsed = 0;
        game.waitTarget = 40;
        QueueExciteStageDisplay(state);
        state.patternStage = 1;
        game.state = 8;
        return;
    case 8:
        if (game.waitElapsed < game.waitTarget)
            break;
        game.waitElapsed = 0;
        spmFadeOut();
        EV_LoadAudio("01160000.sbt", 0);
        EV_spmBeginSampleExecute();
        game.waitElapsed = 0;
        game.waitTarget = 0;
        game.state = 9;
        return;
    case 9:
        if (state.immediateAdvance == 1)
            game.state = 11;
        else {
            if (game.waitElapsed < game.waitTarget)
                break;
            game.state = 11;
            game.waitElapsed = 0;
        }
        return;
    case 11:
        BuildExciteInput(state);
        game.state = 12;
        return;
    case 12:
        if (PollExciteInput(input))
            game.state = 13;
        return;
    case 13:
        if (static_cast<std::int32_t>(input.window - input.elapsed) <= 0)
            game.timingBonus = 0;
        else {
            const float bonus = static_cast<float>(100 * (input.window - input.elapsed + 2) / input.window);
            game.timingBonus = bonus < 100 ? bonus : 100;
        }
        if (ConsumeExciteInput(input)) {
            ++game.successes;
            game.state = 15;
        } else {
            EVS_LoopCamera(7090, EXQT_MACHINE, EXQT_MACHINE);
            game.state = 16;
        }
        return;
    case 15: {
        const std::int32_t base = 1000 * game.successes;
        game.cumulativeBonus += game.timingBonus;
        game.state = 9;
        const std::int32_t score = static_cast<std::int32_t>(game.cumulativeBonus + base);
        game.score = score > 99999000 ? 99999000 : score;
        return;
    }
    case 16:
        state.immediateAdvance = 0;
        if (state.lives <= 1) {
            ExciteLostLife(true);
            state.retryFrames = 0;
        } else {
            --state.lives;
            UpdateExciteLives(state);
            ExciteLostLife(false);
            state.retryFrames = game.waitTarget ? game.waitTarget : 1;
        }
        game.waitElapsed = 0;
        game.waitTarget = 55;
        ProcessAicaCommand(0x1200a0, 0);
        EVT_AT_SetSound(0x187, -1);
        game.state = 17;
        return;
    case 17:
        if (game.waitElapsed < game.waitTarget)
            break;
        game.waitElapsed = 0;
        if (state.retryFrames) {
            EVS_LoopCamera(7090, EXQT_MACHINE, EXQT_MACHINE);
            game.waitTarget = 60;
            spmFadeOut();
            EV_LoadAudio("01160000.sbt", 0);
            EV_spmBeginSampleExecute();
            game.state = 9;
        } else if (game.score < game.best)
            game.state = 23;
        else {
            game.best = game.score;
            game.state = 21;
        }
        return;
    case 18:
        if (game.waitElapsed < game.waitTarget)
            break;
        game.state = 12;
        game.waitElapsed = 0;
        return;
    case 19: {
        const std::uint32_t flags = game.flags;
        const std::int32_t choice = ((flags >> 1) & 2) + shenGetRandomInt32(((flags & 4) | 8) >> 2);
        if (choice == 0)
            EVT_AT_SetVoice("0116A010", 1, 1); // @text EN: "No, I won't." | JA: "やっぱり、やめよう。"
        else if (choice == 1 || choice == 2)
            EVT_AT_SetVoice("0116A011", 1, 1); // @text EN: "I guess not today." | JA: "今日はやめとくか。"
        else if (choice == 3)
            EVT_AT_SetVoice("0116A020", 1, 1); // @text EN: "Had enough for one day." | JA: "今日はもういいか…"
        else if (choice == 4)
            EVT_AT_SetVoice("0116A038", 1, 1); // @text EN: "I should get going." | JA: "ここまでにしよう…"
        HLib::SetupTaskDelay(40);
        game.state = 20;
        return;
    }
    case 20:
        DestroyElementByIndex(UIElement::QteMinigame);
        if (game.flags & 8) {
            ResetExciteMachineDisplay();
            ExitExcite(state);
            game.state = 0;
        } else {
            game.flags |= 8;
            SetScreenFilmFade(16, 0, 0, 0, 0, 255, 0, 0, 0);
            HLib::SetupTaskDelay(16);
        }
        return;
    case 21:
        EVT_AT_SetSound(0x185, -1);
        ExciteHighScoreReaction();
        game.waitElapsed = 0;
        game.waitTarget = 85;
        game.state = 22;
        return;
    case 22:
        if (game.waitElapsed < game.waitTarget)
            break;
        game.state = 23;
        game.waitElapsed = 0;
        return;
    case 23:
        HideExciteMachineParts();
        SetExciteMachinePart(166, 1);
        QueueExciteResultDisplay(state);
        EVS_LoopCamera(7090, EXQT_MACHINE, EXQT_MACHINE);
        game.waitElapsed = 0;
        game.waitTarget = 84;
        game.state = 24;
        return;
    case 24:
        if (game.waitElapsed < game.waitTarget)
            break;
        game.state = 25;
        game.waitElapsed = 0;
        return;
    case 25:
        FinishLoading();
        ExciteFinishedReaction(game.score, game.best);
        game.waitElapsed = 0;
        game.waitTarget = 100;
        game.state = 26;
        return;
    case 26:
        if (game.waitElapsed < game.waitTarget)
            break;
        game.waitElapsed = 0;
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014)) {
            game.continued = game.score;
            ResetExciteGame(state);
            game.flags |= 4;
            RestoreExciteHands();
            game.state = 1;
        } else
            game.state = 20;
        return;
    case 31: {
        const std::int32_t choice = shenGetRandomInt32(3);
        EV_PlayDialogue(choice == 0 ? "0116A006" : choice == 1 ? "0116A007" : "0116A008");
        game.waitTarget = choice == 0 || choice == 1 ? 35 : 62;
        game.state = 32;
        game.waitElapsed = 0;
        return;
    }
    case 32:
        if (game.waitElapsed < game.waitTarget)
            break;
        game.state = 20;
        game.waitElapsed = 0;
        return;
    default:
        return;
    }
    ++game.waitElapsed;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
#define SHENMUE_EVENT_EXQT_INPUT 1
#include "s2/areas/exqt_input.cpp"
#undef SHENMUE_EVENT_EXQT_INPUT

int ConsumeExciteLife(ExciteTaskWork *work) {
    if (work->state.lives > 1) {
        --work->state.lives;
        UpdateExciteLives(work);
        return 0;
    }
    return 1;
}

void SelectExciteTiming(ExciteTaskWork *work) {
    float a, b;
    if (work->state.tier == 6 && work->state.patternStage == 9) {
        FTBL.Loop3DSoundEffect(0x186);
        QueueExciteStageDisplay(work);
        work->state.patternScale = 1.0f;
        work->state.patternStage = 10;
    } else if (work->state.tier == 3 && work->state.patternStage == 2) {
        FTBL.Loop3DSoundEffect(0x186);
        QueueExciteStageDisplay(work);
        work->state.patternScale = 2.0f;
        work->state.patternStage = 9;
    } else if (work->state.tier == 2 && work->state.patternStage == 1) {
        FTBL.Loop3DSoundEffect(0x186);
        QueueExciteStageDisplay(work);
        work->state.patternScale = 5.0f;
        work->state.patternStage = 2;
    }
    switch (work->state.tier) {
    case 0:
        a = 3.0f;
        b = 8.0f;
        goto applyTiming;
    case 1:
        a = 4.0f;
        b = 8.0f;
        goto applyTiming;
    case 2:
        a = 6.0f;
        b = 8.0f;
        goto applyTiming;
    case 3:
        a = 8.0f;
        b = 6.0f;
        goto applyTiming;
    case 4:
        a = 8.0f;
        b = 5.0f;
        goto applyTiming;
    case 5:
        a = 8.0f;
        b = 4.0f;
        goto applyTiming;
    case 6:
        a = 8.0f;
        b = 3.0f;
        goto applyTiming;
    case 7:
        a = 8.0f;
        b = 2.0f;
    applyTiming:
        SetExciteTiming(a, b, work);
        break;
    default: {
        register float scale __asm__("fr4") = 8.0f;
        SetExciteTiming(scale, 1.0f, work);
    } break;
    }
}
#define SHENMUE_EVENT_EXQT_INPUT 2
#include "s2/areas/exqt_input.cpp"
#undef SHENMUE_EVENT_EXQT_INPUT

void UpdateExciteScore(ExciteTaskWork *work) {
    work->state.score = 1000 * work->state.successes + (int)work->state.cumulativeBonus;
    if (work->state.score > 99999000)
        work->state.score = 99999000;
}

void ComputeExciteBonus(ExciteTaskWork *work) {
    unsigned int window = work->state.input.window;
    int remaining = window - work->state.input.elapsed;
    if (remaining > 0) {
        float bonus = (unsigned int)((remaining + 2) * 100) / window;
        if (!(bonus < 100.0f))
            work->state.timingBonus = 100.0f;
        else
            work->state.timingBonus = bonus;
    } else
        work->state.timingBonus = 0.0f;
}

void AccumulateExciteBonus(ExciteTaskWork *work) {
    work->state.cumulativeBonus += work->state.timingBonus;
}
#define SHENMUE_EVENT_EXQT_PRESENTATION 1
#include "s2/areas/exqt_presentation.cpp"
#undef SHENMUE_EVENT_EXQT_PRESENTATION

int WaitExcite(ExciteTaskWork *state) {
    if (state->state.waitElapsed >= state->state.waitTarget) {
        state->state.waitElapsed = 0;
        return 1;
    }
    state->state.waitElapsed++;
    return 0;
}
#define SHENMUE_EVENT_EXQT_PRESENTATION 2
#include "s2/areas/exqt_presentation.cpp"
#undef SHENMUE_EVENT_EXQT_PRESENTATION

#define SHENMUE_EVENT_EXQT_CHOREOGRAPHY 1
#include "s2/areas/exqt_choreography.cpp"
#undef SHENMUE_EVENT_EXQT_CHOREOGRAPHY

#define SHENMUE_EVENT_EXQT_PRESENTATION 3
#include "s2/areas/exqt_presentation.cpp"
#undef SHENMUE_EVENT_EXQT_PRESENTATION

#define SHENMUE_EVENT_EXQT_CHOREOGRAPHY 2
#include "s2/areas/exqt_choreography.cpp"
#undef SHENMUE_EVENT_EXQT_CHOREOGRAPHY

#define SHENMUE_EVENT_EXQT_PRESENTATION 4
#include "s2/areas/exqt_presentation.cpp"
#undef SHENMUE_EVENT_EXQT_PRESENTATION

void ExciteRemovedLogger(void *data) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    ExciteTaskWork *work = data;
    EventDateTime date;
    FTBL.GetCurrentDateTime((DateTime *)&date);
    {
        int frames = (23 - date.hour) * 108000 - date.minute * 1800;
        EventDebugRegister(3, ExciteAbort, work, frames);
    }
    EventDebugGetState(3, 1);
    EventDebugCheck(3, 4);
#else

    EventDebugRegister(3, ExciteAbort, data, 0x7fffffff);
    EventDebugGetState(3, 1);
    EventDebugCheck(3, 4);
#endif
}

void ExciteAbort(void *data) {
    ExciteTaskWork *work = data;
    work->state.state = EXQT_RESULT_STATE;
}

int ExciteNoMoneyReaction(void) {
    switch (FTBL.shenGetRandomInt32(3)) {
    case 0:
        FTBL.EV_PlayDialogue("0116A006");
        return 35;
    case 1:
        FTBL.EV_PlayDialogue("0116A007");
        return 35;
    default:
        FTBL.EV_PlayDialogue("0116A008");
        return 62;
    }
}
#else
const ScriptAreaDefinition exqtScriptDefinition{.areaId = EXQT_AREA, .field04 = 0, .init = InitializeExqt, .main = RunExqt};
} // namespace shenmue::s2::areas

#endif
