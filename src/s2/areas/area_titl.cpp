#include "s2/areas/area_titl.hpp"
#if !defined(SHENMUE_EVENT_NATIVE_TITL)
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_gameplay_queued.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/game_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/input.hpp"
#include "s2/map_control.hpp"
#include "s2/model_component.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/step_event.hpp"
#include "s2/ui.hpp"

namespace shenmue::s2::areas {
namespace { std::uint16_t SayTitlePrice(bool continued); }
#endif

#if !defined(SHENMUE_EVENT_NATIVE_TITL)
void InitializeTitle() {
}
#endif

#if !defined(SHENMUE_EVENT_NATIVE_TITL)
void TitleGameLocalNullsub() {
}
#endif

#if !defined(SHENMUE_EVENT_NATIVE_TITL)
void TitleRewardCallback(void *) {
    if (!filmCheckFadeTrackColour()) {
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1733, 1);
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("TITL"), 0);
        HLib::MarkCurrentTaskForCleanup();
        scenFreeEvent("TITL.EV3");
    }
}
#endif

#if !defined(SHENMUE_EVENT_NATIVE_TITL)
void TitleOmakeExitCallback(void *) {
    if (!filmCheckFadeTrackColour()) {
        HLib::MarkCurrentTaskForCleanup();
        scenFreeEvent("TITL.EV3");
        EV_scenQueueLoad(g_actNumber, TITL_OMAK, 1);
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_LIFECYCLE)
void RunTitle(void *argument) {
    HLibTask *task;
    TitleWork *work;
    task = FTBL.HLib_EnqueueTaskWithParameter(TitleMainCallback, 6, 11, sizeof(TitleWork), TITL_TASK);
    work = FTBL.HLib_GetTaskParameter(task);
    work->flags = *(unsigned int *)argument;
    work->bestScore = FTBL.GetSavedMinigameScore(5);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!work->bestScore)
        work->bestScore = 3000;
#else
    if (work->bestScore < 30001)
        work->bestScore = 30000;
#endif
    work->previousScore = FTBL.GetSavedMinigameScore(6);
    work->score = FTBL.GetSavedMinigameScore(7);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->previousSoundScene = FTBL.GetSelectedSoundSceneIndex();
    strcpy(work->previousSbt, FTBL.shenGetCurrentSbt());
    strcpy(work->previousBgm, FTBL.GetCurrentBgm());
#else
    if (!FTBL.EV_GetPlayerFlag(11, 1014))
        FTBL.EV_SetNewSceneIndex();
    FTBL.EV_spmBeginSampleExecute(0);
    {
        Vector3 scores[3] = {{-0.1736f, 1.8164f, 0.245f}, {0.1076f, 1.8164f, 0.245f}, {0.3888f, 1.8164f, 0.245f}};
        Vector3 step = {-0.0302f, 0.0f, 0.0f};
        FTBL.scenCopyCharaToGame(TITL_GAME);
        FTBL.SetPosRotForGame(TITL_GAME, 256, &step, 99999999, 0);
        FTBL.UpdateGameNodeFlags(TITL_GAME, work->score, &scores[0], 1.0f, 0);
        FTBL.UpdateGameNodeFlags(TITL_GAME, work->bestScore, &scores[1], 1.0f, 0);
        FTBL.UpdateGameNodeFlags(TITL_GAME, work->previousScore, &scores[2], 1.0f, 0);
    }
#endif
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "TITL", 0, 0);
    FTBL.EV_FreeAuthorPak(1, "0115");
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(TITL_RYO));
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(TITL_RYO), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(TITL_RYO), 1, 1, 0);
    InitializeTitleMitts(work);
    PrepareTitlePlayer(work);
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void RunTitle(std::uintptr_t argument) {
    HLib::Task *task = HLib::EnqueueTaskWithParameter(TitleMainCallback, 6, 0x0b, sizeof(TitleWork), AREA_EVENT_TASK);
    TitleWork *work = static_cast<TitleWork *>(HLib::GetTaskParameter(task));
    work->flags = *reinterpret_cast<const std::uint32_t *>(argument);
    const std::uint32_t best = static_cast<std::uint32_t>(GetSavedMinigameScore(5));
    work->bestScore = best > 30000 ? best : 30000;
    work->previousScore = static_cast<std::uint32_t>(GetSavedMinigameScore(6));
    work->score = static_cast<std::uint32_t>(GetSavedMinigameScore(7));
    work->allowCancel = 0;
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014))
        EV_SetNewSceneIndex();
    EV_spmBeginSampleExecute();
    scenCopyCharaToGame(QTE_GAME_TITLE);
    SetPosRotForGame(QTE_GAME_TITLE, 256, &QTE_TITLE_DIGIT_STEP, 99999999, 0);
    UpdateGameNodeFlags(QTE_GAME_TITLE, work->score, &QTE_TITLE_SCORE_POSITIONS[0], 1, nullptr);
    UpdateGameNodeFlags(QTE_GAME_TITLE, work->bestScore, &QTE_TITLE_SCORE_POSITIONS[1], 1, nullptr);
    UpdateGameNodeFlags(QTE_GAME_TITLE, work->previousScore, &QTE_TITLE_SCORE_POSITIONS[2], 1, nullptr);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("TITL"), 0);
    EV_FreeAuthorPak(1, "0115");
    SetLowQualityHands(ctrlGetCharaByName(TITL_RYO));
    SetHighModelXYZ(ctrlGetCharaByName(TITL_RYO), 1, 0, 0);
    SetHighModelXYZ(ctrlGetCharaByName(TITL_RYO), 1, 1, 0);
    for (std::uint32_t i = 0; i < 3; ++i) {
        HLib::Task *mittTask = HLib::EnqueueTaskWithParameter(TitleMittIdle, 6, 0x0b, sizeof(TitleMittWork), AREA_EVENT_TASK);
        TitleMittWork *mitt = static_cast<TitleMittWork *>(HLib::GetTaskParameter(mittTask));
        work->mitts[i] = mitt;
        mitt->task = mittTask;
        mitt->character = TITL_MITTS[i];
        mitt->initialAngle = 57344;
        mitt->raised = 0;
        mitt->phase = 0;
    }
    work->state = TitleWaitFadeClear;
    work->waitFrames = 0;
    InitializeTitleSeed(work);
    work->scoreSources[0] = &work->score;
    work->scoreSources[1] = &work->bestScore;
    work->scoreSources[2] = &work->previousScore;
    EV_EnsureCharacterDraw(QTE_GAME_TITLE);
    SetPlayerControlEnabled(0);
    mtwkRequestMotion(scenFindMotionwork(TITL_RYO), 0xf002, MotionRegion::LowerBody);
    EventSetPositionAngle position{
        .cleanup = 0, .character = TITL_RYO, .parent = QTE_GAME_TITLE, .position = {0.0729999989271164f, 0, 1.531999945640564f}, .degrees = 0, .delay = 0};
    EVT_AT_SetPosAng_Callback(&position);
    EventSetMotion motion{.cleanup = 0, .character = TITL_RYO, .animation = 0xf002, .frame = 0, .speed = 1, .flags = 0x40000000U, .delay = 0};
    EVT_AT_SetMot_Callback(&motion);
    GetMotionFrameCount(0xf002);
    EV_SetCharaControllerFlags(TITL_RYO, 2, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(TITL_RYO, 3, NpcCharacterControllerState::Disabled);
    work->step = 0;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_LIFECYCLE)
void TitleMainCallback(void *data) {
    TitleWork *work = data;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    register unsigned short state __asm__("r1");
#else
    register unsigned short nextState __asm__("r1");
#endif
    unsigned short *stateAddress;
    FTBL.EV_EventSetUpHelpIcon_0(27, 0);
    if (work->frame >= work->waitFrames) {
        switch (work->state) {
        case 0:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            stateAddress = &work->state;
            state = 1;
            goto ChangeState;
#else
            if (!FTBL.filmCheckFadeTrackColour()) {
                work->state = 1;
                work->frame = 0;
                work->waitFrames = 0;
            }
            break;
#endif
        case 1:
            FTBL.EV_LoadCutsceneFromCurrentScene("0115E000.smp");
            FTBL.ProcessAicaCommand(0x1200a0, 0);
            stateAddress = &work->state;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            state = 2;
#else
            nextState = 2;
#endif
            goto ChangeState;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        case 2:
            SayTitlePrice();
#else
        case 2: {
            unsigned short frames = SayTitlePrice((work->flags & 4) != 0);
            if (work->flags & 2) {
                FTBL.SetScreenFilmFade(32, 255, 0, 0, 0, 0, 0, 0, 0);
                work->flags &= ~2U;
            }
#endif
            work->state = 3;
            work->frame = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            work->waitFrames = 150;
#else
            work->waitFrames = frames + 150;
#endif
            break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        }
#endif
        case 3:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (FTBL.shenGetCtrlSpeakIconFlag() == 74) {
                if (work->flags) {
#else
            if (FTBL.shenGetCtrlSpeakIconFlag() == TITL_ACCEPT_ICON) {
                FTBL.SetMGOTOSIDAMA(4, 1);
                if (work->flags & 1) {
#endif
                    stateAddress = &work->state;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                    state = 5;
                } else if (FTBL.GetPlayerStat(2) - 5 < 0) {
#else
                    nextState = 5;
                    goto ChangeState;
                }
                if (FTBL.GetPlayerStat(2) - 5 < 0) {
#endif
                    stateAddress = &work->state;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                    state = 20;
                } else {
                    stateAddress = &work->state;
                    state = 4;
#else
                    nextState = 20;
                    goto ChangeState;
#endif
                }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                goto ChangeState;
#else
                work->state = 4;
                {
                    int voiceCount = 3;
                    int continued;
                    int choice;
                    continued = 0;
                    if (work->flags & 4)
                        continued = voiceCount;
                    choice = FTBL.shenGetRandomInt32(voiceCount);
                    choice += continued;
                    switch (choice) {
                    case 0:
                        FTBL.EV_PlayDialogue("0115A003");
                        FTBL.HLib_SetupTaskDelay(40);
                        break;
                    case 1:
                        FTBL.EV_PlayDialogue("0115A004");
                        FTBL.HLib_SetupTaskDelay(40);
                        break;
                    case 2:
                        FTBL.EV_PlayDialogue("0115A005");
                        FTBL.HLib_SetupTaskDelay(40);
                        break;
                    case 3:
                        FTBL.EV_PlayDialogue("0115A036");
                        FTBL.HLib_SetupTaskDelay(40);
                        break;
                    case 4:
                        FTBL.EV_PlayDialogue("0115A037");
                        FTBL.HLib_SetupTaskDelay(40);
                        break;
                    default:
                        FTBL.EV_PlayDialogue("0115A038");
                        FTBL.HLib_SetupTaskDelay(40);
                        break;
                    }
                }
                goto ResetDelay;
#endif
            }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (FTBL.shenGetCtrlSpeakIconFlag() == 75) {
#else
            if (FTBL.shenGetCtrlSpeakIconFlag() == TITL_DECLINE_ICON || !FTBL.GetShouldRenderIcons(2)) {
                int choice;
                if (!(work->flags & 4))
                    choice = FTBL.shenGetRandomInt32(3) + 1;
                else
                    choice = 0;
                {
                    int delay;
                    switch (choice) {
                    case 0:
                        FTBL.EV_PlayDialogue("0115A039");
                        delay = 40;
                        break;
                    case 1:
                        FTBL.EV_PlayDialogue("0115A009");
                        delay = 40;
                        break;
                    case 2:
                        FTBL.EV_PlayDialogue("0115A010");
                        delay = 50;
                        break;
                    default:
                        FTBL.EV_PlayDialogue("0115A011");
                        delay = 50;
                        break;
                    }
                    FTBL.HLib_SetupTaskDelay(delay);
                }
                work->flags |= 16;
#endif
                stateAddress = &work->state;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                state = 7;
                goto ChangeState;
            }
            if (!FTBL.GetShouldRenderIcons(2)) {
                stateAddress = &work->state;
                state = 7;
#else
                nextState = 7;
#endif
                goto ChangeState;
            }
            goto ResetDelay;
        case 4:
            PrepareTitlePaidIntro();
            work->state = 5;
            work->frame = 0;
            work->waitFrames = 290;
            break;
        case 5:
            PrepareTitleHands(work);
            work->state = 8;
            work->frame = 0;
            work->waitFrames = 160;
            break;
        case 8:
            TitleRegisterDebug(work);
            FTBL.HLib_SetCurrentTaskTo(TitleGameCallback);
            break;
        case 19:
            stateAddress = &work->state;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            state = 6;
#else
            nextState = 6;
#endif
        ChangeState:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            *stateAddress = state;
#else
            *stateAddress = nextState;
#endif
        ResetDelay:
            work->frame = 0;
            work->waitFrames = 0;
            break;
        case 6:
            FinishTitleMotion(work);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            work->state = 7;
#else
            FTBL.SetSavedMinigameScore(5, work->bestScore);
            FTBL.SetSavedMinigameScore(6, work->previousScore);
            FTBL.SetSavedMinigameScore(7, work->score);
            if (FTBL.EV_GetPlayerFlag(11, 1014)) {
                InitializeTitleSeed(work);
                work->flags |= 4;
                work->state = 2;
                work->frame = 0;
                work->waitFrames = 0;
            } else
                work->state = 7;
#endif
            work->frame = 0;
            work->waitFrames = 150;
            break;
        case 20: {
            unsigned short delay = SayTitleNoMoney();
            work->state = 7;
            work->frame = 0;
            work->waitFrames = delay;
            break;
        }
        case 7:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            work->frame = 0;
            work->waitFrames = 0;
            ExitTitle(work);
#else
            if (work->flags & 8) {
                work->frame = 0;
                work->waitFrames = 0;
                ExitTitle(work);
            } else {
                work->flags |= 8;
                FTBL.SetScreenFilmFade(16, 0, 0, 0, 0, 255, 0, 0, 0);
                FTBL.HLib_SetupTaskDelay(16);
            }
#endif
            break;
        }
    } else
        ++work->frame;
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void TitleMainCallback(void *data) {
    TitleWork *work = static_cast<TitleWork *>(data);
    EV_EventSetUpHelpIcon_0(0x1b, 0);
    if (work->frame < work->waitFrames) {
        if (work->allowCancel && HasPressedCancel()) {
            EV_CleanupMapControlTask();
            work->frame = work->waitFrames;
        } else
            ++work->frame;
        return;
    }
    work->allowCancel = 0;
    switch (work->state) {
    case TitleWaitFadeClear:
        if (!filmCheckFadeTrackColour()) {
            work->frame = 0;
            work->waitFrames = 0;
            work->state = TitleLoadIntro;
        }
        return;
    case TitleLoadIntro:
        EV_LoadCutsceneFromCurrentScene("0115E000.smp");
        ProcessAicaCommand(0x1200a0, 0);
        work->state = TitleAskPlay;
        break;
    case TitleAskPlay:
        work->waitFrames = SayTitlePrice((work->flags & 4) != 0);
        if (work->flags & 2) {
            SetScreenFilmFade(32, 255, 0, 0, 0, 0, 0, 0, 0);
            work->flags &= ~2U;
        }
        work->frame = 0;
        work->state = TitleShowChoice;
        work->allowCancel = 1;
        return;
    case TitleShowChoice:
        EVT_AT_KsIcon_Enqueue(-1, 36, 23, -1, 300, 23, 0, 0);
        work->state = TitleWaitChoice;
        [[fallthrough]];
    case TitleWaitChoice:
        if (shenGetCtrlSpeakIconFlag() == 36) {
            SetCurrentGameFlag(4, 1);
            if (work->flags & 1)
                work->state = TitlePrepareHands;
            else if (GetPlayerStat(PlayerStatsId::Cash) - 5 >= 0) {
                work->state = TitleTakeMoney;
                const char *voices[]{"0115A003", "0115A004", "0115A005", "0115A036", "0115A037", "0115A038"};
                EV_PlayDialogue(voices[((work->flags & 4) ? 3 : 0) + shenGetRandomInt32(3)]);
                HLib::SetupTaskDelay(40);
            } else
                work->state = TitleNoMoney;
        } else if (shenGetCtrlSpeakIconFlag() == 23 || !GetShouldRenderIcons(RenderIconSlot::ActionSelector)) {
            const std::int32_t choice = (work->flags & 4) ? 0 : shenGetRandomInt32(3) + 1;
            const char *voices[]{"0115A039", "0115A009", "0115A010", "0115A011"};
            EV_PlayDialogue(voices[choice]);
            HLib::SetupTaskDelay(choice >= 2 ? 50 : 40);
            work->flags |= 0x10;
            work->state = TitleExit;
        }
        break;
    case TitleTakeMoney:
        PrepareTitlePaidIntro();
        work->frame = 0;
        work->waitFrames = 290;
        work->state = TitlePrepareHands;
        return;
    case TitlePrepareHands:
        PrepareTitleHands(work);
        work->frame = 0;
        work->waitFrames = 160;
        work->state = TitleEnterGame;
        work->allowCancel = 1;
        return;
    case TitlePostGame:
        FinishTitleMotion(work);
        SetSavedMinigameScore(SavedScoreType::QTETitle_0, work->bestScore);
        SetSavedMinigameScore(SavedScoreType::QTETitle_1, work->previousScore);
        SetSavedMinigameScore(SavedScoreType::QTETitle_2, work->score);
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014)) {
            InitializeTitleSeed(work);
            work->flags |= 4;
            work->state = TitleAskPlay;
        } else
            work->state = TitleExit;
        work->frame = 0;
        work->waitFrames = 150;
        work->allowCancel = 1;
        return;
    case TitleExit:
        if (work->flags & 8) {
            work->frame = 0;
            work->waitFrames = 0;
            work->allowCancel = 0;
            ExitTitle(work);
        } else {
            work->flags |= 8;
            SetScreenFilmFade(16, 0, 0, 0, 0, 255, 0, 0, 0);
            HLib::SetupTaskDelay(16);
        }
        return;
    case TitleEnterGame:
        ApplyCharacterHandPoseCommand(ctrlGetCharaByName(TITL_RYO), 0, reinterpret_cast<std::byte *>(titleFistHandCommand), 0);
        ApplyCharacterHandPoseCommand(ctrlGetCharaByName(TITL_RYO), 1, reinterpret_cast<std::byte *>(titleFistHandCommand), 0);
        HLib::SetCurrentTaskTo(TitleGameCallback);
        return;
    case TitleResults:
        work->state = TitlePostGame;
        break;
    case TitleNoMoney: {
        const std::int32_t random = shenGetRandomInt32(3);
        const char *voices[]{"0115A006", "0115A007", "0115A008"};
        EV_PlayDialogue(voices[random]);
        work->frame = 0;
        work->state = TitleExit;
        work->waitFrames = random == 2 ? 79 : 44;
        return;
    }
    default:
        return;
    }
    work->frame = 0;
    work->waitFrames = 0;
    work->allowCancel = 0;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_LIFECYCLE)
void PrepareTitlePlayer(TitleWork *work) {
    register shen_name ryo __asm__("r8");
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EnsureCharacterDraw(TITL_GAME);
#endif
    FTBL.SetPlayerControlEnabled(0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(TITL_RYO), 0xf002, 0);
    ryo = TITL_RYO;
    EVT_AT_SetPosAng(ryo, TITL_GAME, 0.073f, 1.532f, 0.0f, 0);
    EVT_AT_SetMot(ryo, 0xf002, 0.0f, 1.0f, 0x40000000, 0);
    FTBL.EV_SetCharaControllerFlags(ryo, 2, 0);
    FTBL.EV_SetCharaControllerFlags(ryo, 3, 0);
    work->step = 0;
    FTBL.DebugLogToFileRemoved("END ET_TitlePlayerInit\n");
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_LIFECYCLE)
void InitializeTitleMitts(TitleWork *work) {
    shen_name characters[] = {SHEN_NAME4('M', 'I', 'T', '1'), SHEN_NAME4('M', 'I', 'T', '2'), SHEN_NAME4('M', 'I', 'T', '3'), 0};
    int i = 0;
    while (characters[i]) {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(TitleMittIdle, 6, 11, sizeof(TitleMittWork), TITL_TASK);
        work->mitts[i] = FTBL.HLib_GetTaskParameter(task);
        work->mitts[i]->task = task;
        work->mitts[i]->character = characters[i];
        work->mitts[i]->initialAngle = 0xe000;
        work->mitts[i]->raised = 0;
        work->mitts[i]->phase = 0;
        ++i;
    }
    work->state = 0;
    work->waitFrames = 0;
    InitializeTitleSeed(work);
    work->scoreSources[0] = &work->score;
    work->scoreSources[1] = &work->bestScore;
    work->scoreSources[2] = &work->previousScore;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_LIFECYCLE) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void TitleRewardCallback(TitleWork *work) {
    if (!FTBL.filmCheckFadeTrackColour()) {
        FTBL.EV_SetPlayerFlag(12, 1733, 1);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "TITL", 0, 0);
        FTBL.HLib_MarkCurrentTaskForCleanup();
        FTBL.scenFreeEvent("TITL.EV3");
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_LIFECYCLE)
void ExitTitle(TitleWork *work) {
    int i;
    for (i = 0; i < 3; ++i)
        FTBL.HLib_DestroyTaskInternal(work->mitts[i]->task);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetSavedMinigameScore(5, work->bestScore);
    FTBL.SetSavedMinigameScore(6, work->previousScore);
    FTBL.SetSavedMinigameScore(7, work->score);
#else
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(TITL_RYO));
    if (FTBL.EV_GetPlayerFlag(11, 1014))
        FTBL.EV_SetNewSceneIndex();
    FTBL.spmFadeOut(0);
    if (!FTBL.EV_GetPlayerFlag(11, 1014)) {
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.EV_spmBeginSampleExecute(0);
    }
    FTBL.EV_FreeAuthorPak(0, "0115");
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(TITL_RYO));
    if (FTBL.EV_GetPlayerFlag(11, 1014)) {
        FTBL.HLib_SetCurrentTaskTo(TitleOmakeExitCallback);
        return;
    }
#endif
    FTBL.EVS_LoopCamera(0, 0, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(TITL_RYO));
    FTBL.EV_LoadCutsceneFromCurrentScene(work->previousBgm);
    FTBL.EV_LoadAudio(work->previousSbt, work->previousSoundScene);
    FTBL.EV_FreeAuthorPak(0, "0115");
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.EV_NPC_NewLoadSw_0(1);
#else
    if (work->score >= 300000 && !(work->flags & 16)) {
        FTBL.HLib_SetCurrentTaskTo(TitleRewardCallback);
        return;
    }
#endif
    FTBL.HLib_MarkCurrentTaskForCleanup();
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(TITL_RYO));
#endif
    FTBL.SetPlayerControlEnabled(1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.scenFreeEvent("TITL.EV3");
#endif
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "TITL", 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.scenFreeEvent("TITL.EV3");
#else
    FTBL.SetScreenFilmFade(15, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void ExitTitle(TitleWork *work) {
    using enum CameraState;
    for (std::uint32_t i = 0; i < 3; ++i)
        HLib::DestroyTaskInternal(work->mitts[i]->task);
    hndlSetFlags(ctrlGetCharaByName(TITL_RYO));
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014))
        EV_SetNewSceneIndex();
    spmFadeOut();
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014)) {
        sbtLoadProgram();
        EV_spmBeginSampleExecute();
    }
    EV_FreeAuthorPak(0, "0115");
    EV_EventSetUpHelpIcon_0(0, 0);
    EV_NPC_NewLoadSw(1);
    hndlSetFlags(ctrlGetCharaByName(TITL_RYO));
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014))
        HLib::SetCurrentTaskTo(TitleOmakeExitCallback);
    else {
        EVS_LoopCamera(0, shen_name{}, shen_name{});
        camCtrlSetFovTransitionTo(true);
        camCtrlSetState(Init);
        if (work->score < 300000 || (work->flags & 0x10)) {
            HLib::MarkCurrentTaskForCleanup();
            SetPlayerControlEnabled(1);
            scenFreeEvent("TITL.EV3");
            EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("TITL"), 0);
            SetScreenFilmFade(15, 255, 0, 0, 0, 0, 0, 0, 0);
        } else
            HLib::SetCurrentTaskTo(TitleRewardCallback);
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_LIFECYCLE) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void TitleOmakeExitCallback(TitleWork *work) {
    if (!FTBL.filmCheckFadeTrackColour()) {
        FTBL.HLib_MarkCurrentTaskForCleanup();
        FTBL.scenFreeEvent("TITL.EV3");
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('O', 'M', 'A', 'K'), 1);
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_LIFECYCLE)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void SayTitlePrice(void) {
#else
unsigned short SayTitlePrice(int continued) {
    unsigned short frames;
    int soundFrames;
#endif
    unsigned short choice;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!continued) {
        if (!FTBL.shenGetRandomInt32(2)) {
            FTBL.EV_PlayDialogue("0115A020");
            frames = 50;
        } else {
            FTBL.EV_PlayDialogue("0115A025");
            frames = 100;
        }
    } else {
        FTBL.EV_PlayDialogue("0115A035");
        frames = 50;
    }
    soundFrames = frames;
#endif
    EVT_AT_SetCam(7305, TITL_GAME, TITL_GAME, 0, 0, -1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_KsIcon_Enqueue(65535, 74, 75, 65535, 300, 75, 2, 150);
#else
    EVT_AT_KsIcon_Enqueue(65535, TITL_ACCEPT_ICON, TITL_DECLINE_ICON, 65535, 300, TITL_DECLINE_ICON, 2, 150);
#endif
    choice = FTBL.shenGetRandomInt32(5);
    switch (choice) {
    case 0:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetSound(397, 100);
#else
        EVT_AT_SetSound(397, soundFrames + 10);
#endif
        break;
    case 1:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetSound(398, 100);
        EVT_AT_SetSound(399, 130);
#else
        EVT_AT_SetSound(398, soundFrames + 10);
        EVT_AT_SetSound(399, soundFrames + 40);
#endif
        break;
    case 2:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetSound(400, 100);
#else
        EVT_AT_SetSound(400, soundFrames + 10);
#endif
        break;
    case 3:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetSound(401, 100);
#else
        EVT_AT_SetSound(401, soundFrames + 10);
#endif
        break;
    case 4:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetSound(402, 100);
#else
        EVT_AT_SetSound(402, soundFrames + 10);
#endif
        break;
    }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    return frames;
#endif
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
namespace {
std::uint16_t SayTitlePrice(bool continued) {
    std::uint16_t frames = 50;
    if (continued)
        EV_PlayDialogue("0115A035");
    else if (shenGetRandomInt32(2)) {
        EV_PlayDialogue("0115A025");
        frames = 100;
    } else
        EV_PlayDialogue("0115A020");
    EVT_AT_SetCam(7305, QTE_GAME_TITLE, QTE_GAME_TITLE, 0, 0, -1);
    switch (shenGetRandomInt32(5)) {
    case 0:
        EVT_AT_SetSound(0x18d, frames + 10);
        break;
    case 1:
        EVT_AT_SetSound(0x18e, frames + 10);
        EVT_AT_SetSound(0x18f, frames + 40);
        break;
    case 2:
        EVT_AT_SetSound(0x190, frames + 10);
        break;
    case 3:
        EVT_AT_SetSound(0x191, frames + 10);
        break;
    case 4:
        EVT_AT_SetSound(0x192, frames + 10);
        break;
    default:
        break;
    }
    return frames;
}
} // namespace
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_LIFECYCLE)
void PrepareTitlePaidIntro(void) {
    EVT_AT_SetCam(7344, TITL_GAME, TITL_GAME, 0, 0, -1);
    EVT_AT_SetCam(7345, TITL_GAME, TITL_GAME, 0, 0, 200);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(TITL_RYO, 5313, 0.0f, 1.0f, 0x80000000, 10);
    EVT_AT_StartMoneyCount(-5, 10);
#else
    EVT_AT_SetMot(TITL_RYO, 5313, 0.0f, 0.0f, 0x40000000, 0);
    EVT_AT_SetMot(TITL_RYO, 5313, 0.0f, 1.0f, 0x40000000, 10);
    EVT_AT_StartMoneyCount(-5, 120);
#endif
    EVT_AT_SetSound(381, 70);
    EVT_AT_SetSound(380, 190);
    EVT_AT_CharaDisp(TITL_RYO, 200, 1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Queue_EVT_AT_CtrlHandUp_1(TITL_RYO, 0, titleCoinHandCommand, 0, 1);
    Queue_EVT_AT_Cling(SHEN_NAME4('G', 'C', 'I', 'N'), TITL_RYO, 14, &titleCoinPosition, &titleCoinRotation, 80, 0);
    Queue_EVT_AT_Cling(SHEN_NAME4('G', 'C', 'I', 'N'), 0, 0, 0, 0, 180, 1);
#endif
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void PrepareTitlePaidIntro() {
    EVT_AT_SetCam(7344, QTE_GAME_TITLE, QTE_GAME_TITLE, 0, 0, -1);
    EVT_AT_SetCam(7345, QTE_GAME_TITLE, QTE_GAME_TITLE, 0, 0, 200);
    EventSetMotion motion{.cleanup = 0, .character = TITL_RYO, .animation = 5313, .frame = 0, .speed = 1, .flags = 0x40000000U, .delay = 0};
    EVT_AT_SetMot_Callback(&motion);
    GetMotionFrameCount(5313);
    EVT_AT_SetMot(TITL_RYO, 5313, 0, 1, 0x40000000U, 10);
    GetMotionFrameCount(5313);
    PATI_StartMoneyCount(static_cast<std::uint32_t>(-5), 120);
    EVT_AT_SetSound(381, 70);
    EVT_AT_SetSound(380, 190);
    HLib::Task *task = HLib::EnqueueTaskWithParameter(EVT_AT_ObjectDisp_Callback, 6, 0x0b, sizeof(StepObjectDisplayWork), AREA_EVENT_TASK);
    RegisterEventTask(task);
    StepObjectDisplayWork *display = static_cast<StepObjectDisplayWork *>(HLib::GetTaskParameter(task));
    *display = {.cleanup = 1, .character = TITL_RYO, .mode = 1, .delay = 200};
    task = HLib::EnqueueTaskWithParameter(EVT_AT_CtrlHandUp_Callback, 6, 0x0b, sizeof(EventControlHand), AREA_EVENT_TASK);
    RegisterEventTask(task);
    EventControlHand *hand = static_cast<EventControlHand *>(HLib::GetTaskParameter(task));
    hand->cleanup = 1;
    hand->character = TITL_RYO;
    hand->side = 0;
    hand->command = reinterpret_cast<std::byte *>(titleCoinHandCommand);
    hand->ticks = 0;
    hand->delay = 1;
    task = HLib::EnqueueTaskWithParameter(EVT_AT_Cling, 6, 0x0b, sizeof(EventCling), AREA_EVENT_TASK);
    RegisterEventTask(task);
    EventCling *cling = static_cast<EventCling *>(HLib::GetTaskParameter(task));
    cling->cleanup = 1;
    cling->target = TITL_COIN;
    cling->character = TITL_RYO;
    cling->bone = 14;
    cling->position = {0.13699999451637268f, 0.0430000014603138f, -0.014999999664723873f};
    cling->rotation = {5461, 9284, 63351};
    cling->mode = 0;
    cling->delay = 80;
    task = HLib::EnqueueTaskWithParameter(EVT_AT_Cling, 6, 0x0b, sizeof(EventCling), AREA_EVENT_TASK);
    RegisterEventTask(task);
    cling = static_cast<EventCling *>(HLib::GetTaskParameter(task));
    cling->cleanup = 1;
    cling->target = TITL_COIN;
    cling->character = shen_name{};
    cling->mode = 1;
    cling->delay = 180;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_LIFECYCLE)
void PrepareTitleHands(TitleWork *work) {
    Vector3 scores[3] = {{-0.1736f, 1.8164f, 0.245f}, {0.1076f, 1.8164f, 0.245f}, {0.3888f, 1.8164f, 0.245f}};
    Vector3 step = {-0.0302f, 0.0f, 0.0f};
    work->previousScore = work->score;
    work->score = 0;
    FTBL.scenCopyCharaToGame(TITL_GAME);
    FTBL.SetPosRotForGame(TITL_GAME, 256, &step, 99999999, 0);
    FTBL.UpdateGameNodeFlags(TITL_GAME, work->score, &scores[0], 1.0f, 0);
    FTBL.UpdateGameNodeFlags(TITL_GAME, work->bestScore, &scores[1], 1.0f, 0);
    FTBL.UpdateGameNodeFlags(TITL_GAME, work->previousScore, &scores[2], 1.0f, 0);
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('Q', 'T', 'L', '1'));
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('Q', 'T', 'L', '2'));
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('Q', 'T', 'L', '3'));
    EVT_AT_SetCam(8342, TITL_GAME, TITL_GAME, 0, 0, 60);
    Queue_EVT_AT_CtrlHandUp_1(TITL_RYO, 0, areaLoopHandPoses[1], 0, 60);
    Queue_EVT_AT_CtrlHandUp_1(TITL_RYO, 1, areaLoopHandPoses[1], 0, 60);
    EVT_AT_SetMot(TITL_RYO, 5315, 0.0f, 1.0f, 0x40000000, 60);
    EVT_AT_CharaDisp(TITL_RYO, 60, 0);
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void PrepareTitleHands(TitleWork *work) {
    work->previousScore = work->score;
    work->score = 0;
    EventCling cling;
    cling.cleanup = 0;
    cling.target = TITL_COIN;
    cling.character = shen_name{};
    cling.mode = 1;
    cling.delay = 0;
    EVT_AT_Cling(&cling);
    scenCopyCharaToGame(QTE_GAME_TITLE);
    SetPosRotForGame(QTE_GAME_TITLE, 256, &QTE_TITLE_DIGIT_STEP, 99999999, 0);
    UpdateGameNodeFlags(QTE_GAME_TITLE, work->score, &QTE_TITLE_SCORE_POSITIONS[0], 1, nullptr);
    UpdateGameNodeFlags(QTE_GAME_TITLE, work->bestScore, &QTE_TITLE_SCORE_POSITIONS[1], 1, nullptr);
    UpdateGameNodeFlags(QTE_GAME_TITLE, work->previousScore, &QTE_TITLE_SCORE_POSITIONS[2], 1, nullptr);
    EV_EnableCharacterDisplay(TITL_LIVES[0]);
    EV_EnableCharacterDisplay(TITL_LIVES[1]);
    EV_EnableCharacterDisplay(TITL_LIVES[2]);
    EVT_AT_SetCam(8342, QTE_GAME_TITLE, QTE_GAME_TITLE, 0, 0, 60);
    Queue_EVT_AT_CtrlHandUp_1(TITL_RYO, 0, reinterpret_cast<std::byte *>(titleFistHandCommand), 0, 60);
    Queue_EVT_AT_CtrlHandUp_1(TITL_RYO, 1, reinterpret_cast<std::byte *>(titleFistHandCommand), 0, 60);
    EVT_AT_SetMot(TITL_RYO, 5315, 0, 1, 0x40000000U, 60);
    HLib::Task *task = HLib::EnqueueTaskWithParameter(EVT_AT_ObjectDisp_Callback, 6, 0x0b, sizeof(StepObjectDisplayWork), AREA_EVENT_TASK);
    RegisterEventTask(task);
    StepObjectDisplayWork *display = static_cast<StepObjectDisplayWork *>(HLib::GetTaskParameter(task));
    *display = {.cleanup = 1, .character = TITL_RYO, .mode = 0, .delay = 60};
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_LIFECYCLE)
void FinishTitleMotion(TitleWork *work) {
    unsigned short choice;
    EVT_AT_SetPosAng(TITL_RYO, TITL_GAME, -0.073f, 1.532f, 0.0f, -1);
    if (work->score >= work->bestScore)
        EVT_AT_SetMot(TITL_RYO, 5314, 0.0f, 1.0f, 0x40000000, -1);
    else
        EVT_AT_SetMot(TITL_RYO, 5318, 0.0f, 1.0f, 0x40000000, -1);
    EVT_AT_CharaDisp(TITL_RYO, -1, 0);
    FTBL.EVS_LoopCamera(7304, TITL_GAME, TITL_GAME);
    if (work->score >= work->bestScore) {
        choice = FTBL.shenGetRandomInt32(5);
        switch (choice) {
        case 0:
            EVT_AT_SetSound(409, -1);
            break;
        case 1:
            EVT_AT_SetSound(410, -1);
            break;
        case 2:
            EVT_AT_SetSound(411, -1);
            break;
        case 3:
            EVT_AT_SetSound(412, -1);
            break;
        case 4:
            EVT_AT_SetSound(413, -1);
            break;
        }
    } else {
        choice = FTBL.shenGetRandomInt32(3);
        switch (choice) {
        case 0:
            EVT_AT_SetSound(405, -1);
            EVT_AT_SetSound(406, 30);
            break;
        case 1:
            EVT_AT_SetSound(405, -1);
            EVT_AT_SetSound(407, 30);
            break;
        case 2:
            EVT_AT_SetSound(405, -1);
            EVT_AT_SetSound(408, 30);
            break;
        }
    }
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void FinishTitleMotion(TitleWork *work) {
    EVT_AT_SetPosAng(TITL_RYO, QTE_GAME_TITLE, -0.072999999f, 1.5319999f, 0, -1);
    EVT_AT_SetMot(TITL_RYO, work->score < work->bestScore ? 5318 : 5314, 0, 1, 0x40000000U, -1);
    HLib::Task *task = HLib::EnqueueTaskWithParameter(EVT_AT_ObjectDisp_Callback, 6, 0x0b, sizeof(StepObjectDisplayWork), AREA_EVENT_TASK);
    RegisterEventTask(task);
    StepObjectDisplayWork *display = static_cast<StepObjectDisplayWork *>(HLib::GetTaskParameter(task));
    *display = {.cleanup = 1, .character = TITL_RYO, .mode = 1, .delay = -1};
    EVS_LoopCamera(7304, QTE_GAME_TITLE, QTE_GAME_TITLE);
    if (work->score < work->bestScore) {
        const std::int32_t random = shenGetRandomInt32(3);
        EVT_AT_SetSound(405, -1);
        EVT_AT_SetSound(406 + random, 30);
    } else
        EVT_AT_SetSound(409 + shenGetRandomInt32(5), -1);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_LIFECYCLE)
void TitleGameCallback(void *data) {
    TitleWork *work = data;
    switch (work->state) {
    case 8:
        FTBL.SetLoadingBusy();
        InitializeTitleSeed(work);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_spmBeginSampleExecute(0);
#endif
        FTBL.EV_LoadAudio("01150000.sbt", 2);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.spmFadeOut(0);
#endif
        work->state = 9;
        work->waitFrames = 5;
        break;
    case 9:
        FTBL.EV_DisableCharacterDisplay(TITL_RYO);
        FTBL.EVS_LoopCamera(7340, TITL_GAME, TITL_GAME);
        BuildTitlePattern(work);
        work->step = 0;
        work->state = 10;
        if (work->replayAudio) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.EV_spmBeginSampleExecute(0);
#endif
            FTBL.EV_LoadAudio("01150000.sbt", 2);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.spmFadeOut(0);
#endif
            work->waitFrames = 31;
            work->replayAudio = 0;
        }
        break;
    case 10:
        ConfigureTitleMitts(work);
        if ((unsigned int)work->timingFrames < 10)
            work->waitFrames = work->timingFrames;
        else
            work->waitFrames = 10;
        work->state = 11;
        break;
    case 11: {
        int end;
        int i;
        PrepareTitleInput(work);
        if (work->patternMode == 1)
            end = 2;
        else
            end = work->step + 1;
        for (i = work->step; i < end; ++i) {
            switch (work->lanes[i]) {
            case 3:
            case 4:
                work->requireX = 1;
                break;
            case 6:
            case 7:
                work->requireB = 1;
                break;
            case 0:
            case 1:
                work->requireA = 1;
                break;
            }
        }
        work->state = 12;
        work->frame = 1;
        work->waitFrames = work->inputWindow;
        break;
    }
    case 12:
        if (PollTitleButtons(work)) {
            work->state = 13;
            work->frame = 0;
            work->waitFrames = 0;
        } else if (work->frame >= work->waitFrames) {
            work->state = 13;
            work->waitFrames = 0;
            work->frame = 0;
        } else
            ++work->frame;
        break;
    case 13:
        if (ConsumeTitleButtons(work)) {
            CalculateTitleTimingBonus(work);
            if (AdvanceTitlePatternStep(work)) {
                EVT_AT_CharaDisp(TITL_RYO, 1, 0);
                work->completedSteps = work->step;
                work->step = 0;
                work->state = 14;
            } else
                work->state = 11;
            ++work->successes;
        } else {
            work->completedSteps = work->step;
            work->step = 0;
            work->state = 14;
            EVT_AT_CharaDisp(TITL_RYO, 1, 0);
        }
        break;
    case 14: {
        unsigned int count = 5;
        switch (work->patternMode) {
        case 0:
        case 3:
            count = 1;
            break;
        case 1:
        case 2:
            count = 2;
            break;
        case 4:
            count = 3;
            break;
        }
        if (work->completedSteps > (unsigned int)work->step) {
            work->score += work->stepScore + (unsigned int)work->timingBonus[work->step];
            if (work->score >= work->bestScore)
                work->bestScore = work->score;
            PlayTitleStepMotion(work, 1);
            if (work->step)
                work->waitFrames = 6;
            else
                work->waitFrames = 15;
            ++work->step;
        } else if (work->completedSteps < count)
            work->state = 15;
        else
            work->state = 16;
        break;
    }
    case 15:
        FTBL.ProcessAicaCommand(0x1200a0, 0);
        work->waitFrames = 30;
        work->step = 2;
        if (!work->skipEffect)
            PlayTitleStepMotion(work, 0);
        EVT_AT_SetSound(404, -1);
        if (work->lives >= 2) {
            if (work->lives == 3)
                EVT_AT_SetSound(418, 120);
            else if (work->lives == 2)
                EVT_AT_SetSound(416, 120);
            EVT_AT_SetCam(7303, TITL_GAME, TITL_GAME, 0, 0, -1);
        } else {
            if (work->patternMode == 4)
                SetTitleLaneCamera(9);
            else
                EVT_AT_SetCam(7305, TITL_GAME, TITL_GAME, 0, 0, -1);
            EVT_AT_SetPosAng(TITL_RYO, TITL_GAME, -0.073f, 1.532f, 0.0f, work->waitFrames + 60);
            EVT_AT_SetCam(7341, TITL_GAME, TITL_GAME, 0, 0, work->waitFrames + 60);
        }
        work->state = 17;
        break;
    case 16:
        AdvanceTitleDifficulty(work);
        work->state = 9;
        break;
    case 17:
        if (work->mitts[0]->raised)
            ApplyTitleMittBehavior(work->mitts[0], 1, 0, 0);
        else
            ApplyTitleMittBehavior(work->mitts[0], 4, 0, 0);
        if (work->mitts[1]->raised)
            ApplyTitleMittBehavior(work->mitts[1], 1, 0, 0);
        else
            ApplyTitleMittBehavior(work->mitts[1], 4, 0, 0);
        if (work->mitts[2]->raised)
            ApplyTitleMittBehavior(work->mitts[2], 1, 0, 0);
        else
            ApplyTitleMittBehavior(work->mitts[2], 4, 0, 0);
        work->state = 18;
        if (work->lives < 2)
            work->waitFrames = 60;
        break;
    case 18:
        ShowTitleLives(work);
        --work->lives;
        if (!work->lives) {
            if (work->score >= work->bestScore) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.EV_spmBeginSampleExecute(0);
#endif
                FTBL.EV_LoadAudio("01150000.sbt", 1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.spmFadeOut(0);
#endif
                QueueTitleScoreFlashes(work, 4);
            } else
                QueueTitleScoreFlashes(work, 6);
            work->state = 19;
            work->waitFrames = 220;
        } else {
            UpdateTitleScoreDisplay(work->indicators);
            work->replayAudio = 1;
            work->state = 9;
            EVT_AT_SetSound(417, 140);
            work->waitFrames = 140;
        }
        break;
    case 19:
        FTBL.FinishLoading();
        FTBL.HLib_SetCurrentTaskTo(TitleMainCallback);
        break;
    }
    if (work->state != 18)
        UpdateTitleScoreDisplay(work->indicators);
    {
        unsigned int delay = work->waitFrames;
        if (delay && !work->frame) {
            FTBL.HLib_SetupTaskDelay(delay);
            work->waitFrames = 0;
        }
    }
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void TitleGameCallback(void *data) {
    TitleWork *work = static_cast<TitleWork *>(data);
    switch (work->state) {
    case TitleEnterGame:
        TitleGameLocalNullsub();
        InitializeTitleSeed(work);
        ShowElementByIndex(UIElement::QteMinigame);
        SetQteMinigameTitleButtons(work->indicators);
        EV_spmBeginSampleExecute();
        EV_LoadAudio("01150000.sbt", 2);
        spmFadeOut();
        work->state = TitleGameBoot;
        work->waitFrames = 5;
        break;
    case TitleGameBoot:
        EV_DisableCharacterDisplay(TITL_RYO);
        EVS_LoopCamera(7340, QTE_GAME_TITLE, QTE_GAME_TITLE);
        BuildTitlePattern(work);
        work->step = 0;
        work->state = TitleStartCamera;
        if (work->replayAudio) {
            EV_spmBeginSampleExecute();
            EV_LoadAudio("01150000.sbt", 2);
            spmFadeOut();
            work->replayAudio = 0;
            work->waitFrames = 31;
        }
        break;
    case TitleStartCamera:
        ConfigureTitleMitts(work);
        work->waitFrames = static_cast<std::uint16_t>(static_cast<std::uint32_t>(work->timingFrames) >= 10 ? 10 : work->timingFrames);
        work->state = TitleSetupRound;
        break;
    case TitleSetupRound: {
        work->requireB = 0;
        work->requireA = 0;
        work->requireX = 0;
        work->inputWindow = work->timingFrames;
        work->inputFrames = 0;
        work->firstComboFrame = 0;
        work->buttons = 0;
        const std::int32_t end = work->pattern[0] == 1 ? 2 : work->step + 1;
        for (std::int32_t i = work->step; i < end; ++i) {
            switch (work->pattern[i + 1]) {
            case 0:
            case 1:
                work->requireA = 1;
                break;
            case 3:
            case 4:
                work->requireX = 1;
                break;
            case 6:
            case 7:
                work->requireB = 1;
                break;
            default:
                break;
            }
        }
        work->frame = 1;
        work->state = TitlePrepareInput;
        work->waitFrames = static_cast<std::uint16_t>(work->inputWindow);
        break;
    }
    case TitlePrepareInput:
        if (PollTitleButtons(work)) {
            work->frame = 0;
            work->waitFrames = 0;
            work->state = TitleInput;
        } else if (work->frame < work->waitFrames)
            ++work->frame;
        else {
            work->frame = 0;
            work->waitFrames = 0;
            work->state = TitleInput;
        }
        break;
    case TitleInput:
        if (ConsumeTitleButtons(work)) {
            CalculateTitleTimingBonus(work);
            if (AdvanceTitlePatternStep(work)) {
                EVT_AT_ObjectDisp_1(TITL_RYO, 1, 0);
                ++work->successes;
                work->completedSteps = work->step;
                work->state = TitleScoreInput;
                work->step = 0;
            } else {
                ++work->successes;
                work->state = TitleSetupRound;
            }
        } else {
            work->completedSteps = work->step;
            work->step = 0;
            work->state = TitleScoreInput;
            EVT_AT_ObjectDisp_1(TITL_RYO, 1, 0);
        }
        break;
    case TitleScoreInput: {
        const std::uint16_t mode = work->pattern[0];
        const std::uint32_t length = (mode == 0 || mode == 3) ? 1 : mode <= 2 ? 2 : mode == 4 ? 3 : 5;
        if (work->completedSteps <= static_cast<std::uint32_t>(work->step))
            work->state = work->completedSteps >= length ? TitleNextRound : TitleLostRound;
        else {
            work->score += work->stepScore + static_cast<std::uint32_t>(static_cast<std::int64_t>(work->timingBonus[work->step]));
            if (work->score >= work->bestScore)
                work->bestScore = work->score;
            PlayTitleStepMotion(work, true);
            work->waitFrames = work->step ? 6 : 15;
            ++work->step;
        }
        break;
    }
    case TitleLostRound:
        ProcessAicaCommand(0x1200a0, 0);
        work->waitFrames = 30;
        work->step = 2;
        if (!work->skipEffect)
            PlayTitleStepMotion(work, false);
        EVT_AT_SetSound(0x194, -1);
        if (work->lives > 1) {
            if (work->lives == 3)
                EVT_AT_SetSound(418, 100);
            else if (work->lives == 2)
                EVT_AT_SetSound(416, 100);
            EVT_AT_SetCam(7303, QTE_GAME_TITLE, QTE_GAME_TITLE, 0, 0, -1);
        } else {
            if (work->pattern[0] == 4)
                SetTitleLaneCamera(9);
            else
                EVT_AT_SetCam(7305, QTE_GAME_TITLE, QTE_GAME_TITLE, 0, 0, -1);
            EVT_AT_SetPosAng(TITL_RYO, QTE_GAME_TITLE, -0.072999999f, 1.5319999f, 0, work->waitFrames + 60);
            EVT_AT_SetCam(7341, QTE_GAME_TITLE, QTE_GAME_TITLE, 0, 0, work->waitFrames + 60);
        }
        work->state = TitleLowerMitts;
        break;
    case TitleNextRound:
        AdvanceTitleDifficulty(work);
        work->state = TitleGameBoot;
        break;
    case TitleLowerMitts:
        for (std::uint32_t i = 0; i < 3; ++i)
            ApplyTitleMittBehavior(work->mitts[i], work->mitts[i]->raised ? TitleMittMode::Down : TitleMittMode::Sleep, 0, 0);
        work->state = TitleRoundFinished;
        if (work->lives <= 1)
            work->waitFrames = 60;
        break;
    case TitleRoundFinished:
        ShowTitleLives(work);
        if (work->lives-- == 1) {
            std::uint8_t flash = 6;
            if (work->score >= work->bestScore) {
                EV_spmBeginSampleExecute();
                EV_LoadAudio("01150000.sbt", 1);
                spmFadeOut();
                flash = 4;
            }
            QueueTitleScoreFlashes(work, flash);
            work->state = TitleResults;
            work->waitFrames = 220;
        } else {
            UpdateTitleScoreDisplay(work);
            work->replayAudio = 1;
            work->state = TitleGameBoot;
            EVT_AT_SetSound(0x1a1, 120);
            work->waitFrames = 140;
        }
        break;
    case TitleResults:
        FinishLoading();
        HLib::SetCurrentTaskTo(TitleMainCallback);
        DestroyElementByIndex(UIElement::QteMinigame);
        break;
    default:
        break;
    }
    if (work->state != TitleRoundFinished)
        UpdateTitleScoreDisplay(work);
    if (work->waitFrames && !work->frame) {
        HLib::SetupTaskDelay(work->waitFrames);
        work->waitFrames = 0;
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_FINISH)
void TitleDebugTimeout(TitleWork *work) {
    FTBL.DebugLogToFileRemoved("TIME OUT \n");
    work->lives = 1;
    work->state = 17;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_FINISH)
void TitleRegisterDebug(TitleWork *work) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EventDateTime date;
    FTBL.GetCurrentDateTime((DateTime *)&date);
    {
        int frames = (23 - date.hour) * 108000 - date.minute * 1800;
        EventDebugRegister(3, TitleDebugTimeout, work, frames);
    }
#else
    EventDebugRegister(3, TitleDebugTimeout, work, 0x7fffffff);
#endif
    EventDebugGetState(3, 1);
    EventDebugCheck(3, 4);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_FINISH)
unsigned short SayTitleNoMoney(void) {
    switch (FTBL.shenGetRandomInt32(3)) {
    case 0:
        FTBL.EV_PlayDialogue("0115A006");
        return 44;
    case 1:
        FTBL.EV_PlayDialogue("0115A007");
        return 44;
    default:
        FTBL.EV_PlayDialogue("0115A008");
        return 79;
    }
    return 44;
}
#endif

#if !defined(SHENMUE_EVENT_NATIVE_TITL)
const ScriptAreaDefinition titlScriptDefinition{.areaId = QTE_GAME_TITLE, .field04 = 0, .init = InitializeTitle, .main = RunTitle};
} // namespace shenmue::s2::areas
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_FINISH) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int titleCoinHandCommand[19][3] = {{0, 4185, 63534}, {0, 0, 62988}, {0, 62624, 3822}, {0, 182, 60258}, {0, 0, 61168}, {0, 0, 57710}, {0, 546, 3822},
    {0, 0, 56618}, {0, 0, 52614}, {0, 0, 56072}, {0, 546, 1820}, {0, 0, 54798}, {0, 0, 52614}, {0, 0, 58256}, {0, 546, 909}, {0, 0, 51704}, {0, 0, 55708},
    {0, 0, 55890}, {0, 546, 1092}};
Vector3 titleCoinPosition = {0.137f, 0.043f, -0.015f};
Vector3i titleCoinRotation = {5461, 9284, 63351};
#endif
