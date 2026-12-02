#include "s2/areas/area_chaw.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_runtime.hpp"
#include "s2/face.hpp"
#include "s2/flag.hpp"
#include "s2/help.hpp"
#include "s2/hlib.hpp"
#include "s2/input.hpp"
#include "s2/inventory.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_package.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
namespace shenmue::s2 {

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void ChawStartCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EventDebugCheck(3, 4);
#endif
    FTBL.EV_LoadAudio(CHAW_AUDIO_BANKS[g_actNumber], 1);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EVS_LoopCamera(1, 0x45534142, 0x45534142);
    if (work->alternate == 0) {
        FTBL.EV_PlayDialogue("0038A034");
    }
    SHENMUE_EVENT_BOUNDARY();
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(CHAW_RYO), 69, 0, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(CHAW_RYO), 0x17c8, 0);
    ChawQueueFadeOut(100);
    FTBL.HLib_SetCurrentTaskTo(ChawInitCallback);
    FTBL.HLib_SetupTaskDelay(131);
    work->helpFlags = 36;
    work->started = 1;
}
#else
void ChawStartCallback(void *data) {
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    EV_NPC_NewLoadSw(1);
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    EV_LoadAudio(CHAW_AUDIO_BANKS[g_actNumber], 1);
    EV_spmBeginSampleExecute();
    EVS_LoopCamera(1, CHAW_BASE, CHAW_BASE);
    if (!work->alternate)
        EV_PlayDialogue("0038A034");
    mtwkSetRegionFlag(scenFindMotionwork(CHAW_RYO), 69, 0, MotionRegion::LowerBody);
    mtwkRequestMotion(scenFindMotionwork(CHAW_RYO), 0x17c8, MotionRegion::LowerBody);
    HLib::Task *fade = HLib::EnqueueTaskWithoutParameter(ChawFadeOutCallback, 6, 11, static_cast<std::int32_t>(CHAW_EVENT_TASK.name));
    HLib::SetupTimedTask(fade, 100);
    HLib::SetCurrentTaskTo(ChawInitCallback);
    HLib::SetupTaskDelay(131);
    work->helpFlags = 36;
    work->started = 1;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawInitCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    shen_name character;
    int cup;
    DateTime date;
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(CHAW_RYO), 0x17c4, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EventSetUpHelpIcon_0(67, 0);
#else
    FTBL.FinishLoading();
#endif
    FTBL.CheckHelpIcon(1, 0, 0);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EVS_LoopCamera(2, 0x45534142, 0x45534142);
    FTBL.EV_EnsureCharacterDraw(0x31646e68);
    FTBL.EV_EnableCharacterDisplay(0x31646e68);
    FTBL.EV_EnableCharacterDisplay(work->cups[0]);
    FTBL.EV_EnableCharacterDisplay(work->cups[1]);
    FTBL.EV_EnableCharacterDisplay(work->cups[2]);
    FTBL.EV_EnableCharacterDisplay(work->cups[3]);
    FTBL.HLib_SetCurrentTaskTo(ChawPlayCallback);
    FTBL.EV_AT_SetPos(0x45534142, 0x38000000, (Vector3 *)(&chawBaseOffset));
    FTBL.EV_EnableCharacterDisplay(0x65636166);
    FTBL.GetCurrentDateTime(&date);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (CHAW_MODELS[work->entry].lighting != 0 || date.hour >= 19) {
#else
    if (((CHAW_MODELS[work->entry].lighting != 0) || (18 < date.hour)) || (g_currentMap == 0x30534b41)) {
#endif
        FTBL.EV_lightLoad(0x57414843);
    }
    cup = 0;
    if (work->entry != 21) {
        do {
            SHENMUE_EVENT_BOUNDARY();
            character = chawPlacements[work->entry].character + cup * 0x1000000;
            if (FTBL.DoesScenarioCharacterExist(character) != 0) {
                FTBL.EV_DisableCharacterDisplay(character);
            }
            cup = cup + 1;
        } while (cup < 4);
    }
    FTBL.UpdateWeatherForMinute(1, 0, 1, 0.0f);
    FTBL.UpdateWeatherForMinute(2, 0, 1, 0.0f);
}
#else
void ChawInitCallback(void *data) {
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    mtwkRequestMotion(scenFindMotionwork(CHAW_RYO), 0x17c4, MotionRegion::LowerBody);
    FinishLoading();
    CheckHelpIcon(1, 0, CheckHelpIconOp::Set);
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    EVS_LoopCamera(2, CHAW_BASE, CHAW_BASE);
    EV_EnsureCharacterDraw(CHAW_HAND);
    EV_EnableCharacterDisplay(CHAW_HAND);
    for (shen_name cup : work->cups)
        EV_EnableCharacterDisplay(cup);
    HLib::SetCurrentTaskTo(ChawPlayCallback);
    EV_AT_SetPos(CHAW_BASE, EventTransformFlags::AllAxes, {0, 10, 0});
    EV_EnableCharacterDisplay(CHAW_FACE);
    DateTime date;
    shenGetCurrentDateTime(date);
    if (CHAW_MODELS[work->entry].lighting.name || date.hour >= 19 || g_currentMap.name == SHEN_NAME(AKS0))
        EV_lightLoad(CHAW_AREA);
    if (work->entry != 21)
        for (std::int32_t cup = 0; cup < 4; ++cup) {
            const shen_name original{chawPlacements[work->entry].character.name + (static_cast<std::uint32_t>(cup) << 24)};
            if (DoesScenarioCharacterExist(original))
                EV_DisableCharacterDisplay(original);
        }
    EV_UpdateWeatherForMinute(1, 0, 1, 0);
    EV_UpdateWeatherForMinute(2, 0, 1, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawPlayCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    int cup = work->carriedCup;
    work->ticks++;
    ChawUpdateHand(work);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.IsModeBitActive(1))
        FTBL.EV_DisableCharacterDisplay(0x31646e68);
    else
        FTBL.EV_EnableCharacterDisplay(0x31646e68);
#endif
    if (ChawLectureAllowsInput(work)) {
        DateTime date;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.GetCurrentDateTime(&date);
        if (date.hour >= 23 && work->entry == 21) {
            date.hour = 22;
            date.minute = 59;
            FTBL.Shenmue_SetCurrentDateTimeTo(&date);
        }
        if (date.hour >= 23)
            ChawQueueExit(work);
        else {
#endif
            int buttons;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            int sound = 1;
            FTBL.GetCurrentDateTime(&date);
            if ((unsigned char)(date.hour - 7) > 15) {
                if (work->entry == 21 || FTBL.IsModeBitActive(1)) {
                    FTBL.EV_SetPlayerFlag(12, 0x3fd, 1);
                    FTBL.SetRenderClockAndCompassTo(1);
                } else {
                    ChawQueueExit(work);
                    return;
                }
            }
#endif
            if (work->helpFlags & 32)
                FTBL.CheckHelpIcon(32, 1, 3);
            if (work->helpFlags & 4)
                FTBL.GetBattleDataConfig(0, 0x41425442);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.GetBattleDataConfig(0, 0x4c495442);
#endif
            buttons = FTBL.GetCurrentControlInput(2);
            if (!buttons)
                buttons = work->pendingButtons;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (FTBL.IsModeBitActive(1))
                buttons = 0;
#endif
            if (!work->handMovement)
                work->pendingButtons = 0;
            work->cupMoved = 0;
            switch (buttons) {
            case 0x8000:
                if (work->handMovement != 2 && !work->error && work->enabled)
                    ChawSelectCup(work, 1);
                else
                    work->pendingButtons = 0x8000;
                break;
            case 0x4000:
                if (work->handMovement != 2 && !work->error && work->enabled)
                    ChawSelectCup(work, -1);
                else
                    work->pendingButtons = 0x4000;
                break;
            case 0x1000:
                if (work->handMovement != 1) {
                    if (work->row != 0) {
                        ChawMoveCup(work, -1);
                        ChawAdjustCupRow(work, cup, -1);
                        FTBL.Loop3DSoundEffect(0x1d2);
                    }
                } else
                    work->pendingButtons = 0x1000;
                break;
            case 0x2000:
                if (work->handMovement != 1) {
                    if (work->row != 2) {
                        ChawMoveCup(work, 1);
                        ChawAdjustCupRow(work, cup, 1);
                        FTBL.Loop3DSoundEffect(0x1d2);
                    }
                } else
                    work->pendingButtons = 0x2000;
                break;
            case 0x400:
                if (!work->handMovement && work->started) {
                    ChawSetupChoice(20);
                    FTBL.HLib_SetCurrentTaskTo(ChawCheckChoiceCallback);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                    sound = 0;
#endif
                }
                break;
            }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        }
#else
        if (sound)
            FTBL.GetBattleDataConfig(0, 0x4c495442);
#endif
    }
    ChawSetHandTarget(work);
    if (work->handMovement == 2 && cup >= 0)
        ChawAttachCup(work, cup);
}
#else
void ChawPlayCallback(void *data) {
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    const std::int32_t carried = work->carriedCup;
    ++work->ticks;
    ChawUpdateHand(work);
    if (IsModeBitActive(1)) {
        constexpr std::int16_t hints[]{-1, 44, 58, -1, -1};
        const std::uint32_t *copy = reinterpret_cast<const std::uint32_t *>(CopyHudHintIds(hints));
        PublishHudHints(copy, true);
        if (g_inputBuffer[0].held & 4)
            SetCurrentHelpString(0x12);
        EV_DisableCharacterDisplay(CHAW_HAND);
    } else
        EV_EnableCharacterDisplay(CHAW_HAND);
    if (ChawLectureAllowsInput(work)) {
        DateTime date;
        shenGetCurrentDateTime(date);
        if (static_cast<std::uint8_t>(date.hour - 7) > 15) {
            if (work->entry != 21 && !IsModeBitActive(1)) {
                ChawQueueExit(work);
                return;
            }
            EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1021, 1);
            shenSetClockAndCompassRenderTo(1);
        }
        if (work->helpFlags & 32)
            CheckHelpIcon(32, 1, CheckHelpIconOp::FrameOverlay);
        if (work->helpFlags & 4)
            GetBattleDataConfig(0, SHEN_NAME(BTBA));
        std::uint16_t buttons = static_cast<std::uint16_t>(GetCurrentControlInput(INPUT_REPEAT));
        if (!buttons)
            buttons = work->pendingButtons;
        if (IsModeBitActive(1))
            buttons = 0;
        const std::int32_t movement = work->handMovement;
        if (!movement)
            work->pendingButtons = 0;
        work->cupMoved = 0;
        switch (buttons) {
        case 1024:
            if (!movement && work->started) {
                ChawSetupChoice(20);
                HLib::SetCurrentTaskTo(ChawCheckChoiceCallback);
            }
            break;
        case 4096:
        case 8192:
            if (movement == 1)
                work->pendingButtons = buttons;
            else if ((buttons == 4096 && work->row != 0) || (buttons == 8192 && work->row != 2)) {
                const std::int32_t step = buttons == 4096 ? -1 : 1;
                ChawMoveCup(work, step);
                std::int32_t row = work->cupRows[carried] + step;
                if (row < 0)
                    row = 0;
                if (row > 2)
                    row = 2;
                work->cupRows[carried] = row;
                Loop3DSoundEffect(466);
            }
            break;
        case 16384:
        case 32768:
            if (movement != 2 && !work->error && work->enabled)
                ChawSelectCup(work, buttons == 16384 ? -1 : 1);
            else
                work->pendingButtons = buttons;
            break;
        default:
            break;
        }
        if (buttons != 1024 || movement || !work->started)
            GetBattleDataConfig(0, SHEN_NAME(BTIL));
    }
    const std::int32_t cell = work->selectedCup + 4 * work->row;
    work->handTarget = ChawGetHandTarget(cell);
    work->handYaw = ChawGetHandYaw(cell);
    if (work->handMovement == 2 && carried >= 0)
        ChawAttachCup(work, carried);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawQueueExit(ChawEventWork *work) {
    work->state = 1;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.CheckHelpIcon(0, 0, 0);
    FTBL.SetLoadingBusy();
#endif
    if (work->entry != 21) {
        FTBL.EV_PlayDialogue("0038A040");
        FTBL.HLib_SetCurrentTaskTo(ChawStandUpCallback);
        ChawQueueFadeOut(35);
        FTBL.HLib_SetupTaskDelay(65);
    } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        QueueEventMessage("●赤まったく、のみこみの悪い子だねぇ", 0, 60);
        QueueEventMessage("●赤今日はもう遅いからあとは＆実際にやって覚えるんだね", 60, 90);
#endif
        FTBL.HLib_SetCurrentTaskTo(ChawEndLectureCallback);
        work->lecturePhase = 13;
        FTBL.HLib_SetupTaskDelay(150);
    }
}
#else
void ChawQueueExit(ChawEventWork *work) {
    work->state = 1;
    CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
    nullsub();
    if (work->entry == 21) {
        HLib::SetCurrentTaskTo(ChawEndLectureCallback);
        work->lecturePhase = 13;
        HLib::SetupTaskDelay(150);
    } else {
        EV_PlayDialogue("0038A040");
        HLib::SetCurrentTaskTo(ChawStandUpCallback);
        HLib::Task *fade = HLib::EnqueueTaskWithoutParameter(ChawFadeOutCallback, 6, 11, static_cast<std::int32_t>(CHAW_EVENT_TASK.name));
        HLib::SetupTimedTask(fade, 35);
        HLib::SetupTaskDelay(65);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawCheckChoiceCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    if (!FTBL.GetShouldRenderIcons(2)) {
        int choice = FTBL.shenGetCtrlSpeakIconFlag();
        switch (choice) {
        case CHAW_EXIT_CHOICE: {
            work->state = 1;
            FTBL.CheckHelpIcon(0, 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.SetLoadingBusy();
#endif
            FTBL.EV_PlayDialogue("0038A033");
            FTBL.HLib_SetCurrentTaskTo(ChawStandUpCallback);
            ChawQueueFadeOut(30);
            break;
        }
        case 149: {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            float scale;
#endif
            FTBL.CheckHelpIcon(0, 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.SetLoadingBusy();
#endif
            work->progression = ChawGetProgression(work);
            switch (work->progression) {
            case 2:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                chawPrize = 36;
#endif
                ChawQueueForwardTime(5, 29);
                FTBL.EV_stepSetFlags(49, 0);
                FTBL.EV_EventSetUpHelpIcon_0(0, 0);
                FTBL.EV_NPC_NewLoadSw_0(0);
                FTBL.HLib_SetCurrentTaskTo(ChawSuccessAuthorCallback);
                FTBL.SetScreenFilmFade(CHAW_SCENE_FADE_FRAMES, 0, 0, 0, 0, 255, 0, 0, 0);
                FTBL.spmFadeOut(0);
                break;
            case CHAW_PROGRESS_BOOK:
                FTBL.HLib_SetCurrentTaskTo(ChawSuccessBurinCallback);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                QueueEventMessage("武林書を探せ", 30, 60);
#endif
                FTBL.SetScreenFilmFade(CHAW_SCENE_FADE_FRAMES, 0, 0, 0, 0, 255, 0, 0, 0);
                FTBL.spmFadeOut(0);
                break;
            case CHAW_PROGRESS_AMBUSH:
                work->state = 1;
                FTBL.HLib_SetCurrentTaskTo(ChawGotoYamiutiCallback);
                FTBL.SetScreenFilmFade(CHAW_SCENE_FADE_FRAMES, 0, 0, 0, 0, 255, 0, 0, 0);
                FTBL.spmFadeOut(0);
                break;
            case CHAW_PROGRESS_SNAKE:
                FTBL.EV_EventSetUpHelpIcon_0(0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.CheckHelpIcon(0, 0, 0);
#endif
                FTBL.HLib_SetCurrentTaskTo(ChawGotoDokuhebiCallback);
                FTBL.SetScreenFilmFade(CHAW_SCENE_FADE_FRAMES, 0, 0, 0, 0, 255, 0, 0, 0);
                FTBL.spmFadeOut(0);
                break;
            case CHAW_PROGRESS_STAB:
                FTBL.EV_EventSetUpHelpIcon_0(0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.CheckHelpIcon(0, 0, 0);
#endif
                FTBL.HLib_SetCurrentTaskTo(ChawGotoSeiyaCallback);
                FTBL.SetScreenFilmFade(CHAW_SCENE_FADE_FRAMES, 0, 0, 0, 0, 255, 0, 0, 0);
                FTBL.spmFadeOut(0);
                break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            case 9:
                work->state = 1;
                FTBL.EV_EventSetUpHelpIcon_0(0, 0);
                FTBL.HLib_SetCurrentTaskTo(ChawGotoKunCallback);
                FTBL.SetScreenFilmFade(CHAW_SCENE_FADE_FRAMES, 0, 0, 0, 0, 255, 0, 0, 0);
                FTBL.spmFadeOut(0);
                break;
#endif
            case CHAW_PROGRESS_WHITE_CUP:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                work->state = 0;
#else
                chawPrize = 39;
                work->state = 1;
#endif
                FTBL.HLib_SetCurrentTaskTo(ChawGotoHyakusiCallback);
                FTBL.SetScreenFilmFade(CHAW_SCENE_FADE_FRAMES, 0, 0, 0, 0, 255, 0, 0, 0);
                FTBL.spmFadeOut(0);
                break;
            default: {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                int cup;
#endif
                work->state = 1;
                FTBL.EV_DisableCharacterDisplay(0x31646e68);
                FTBL.EV_ToggleCharacterFlag(0x31646e68);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.EV_NPC_NewLoadSw_0(0);
                FTBL.EV_ResetFreeTalkFlags();
                FTBL.npcResetDateTimeIfNeeded();
                FTBL.GetCurrentDateTime(&chawTargetDate);
                chawTargetDate.hour += 2;
                if (chawTargetDate.hour >= 23) {
                    chawTargetDate.hour = 23;
                    chawTargetDate.minute = 0;
                }
                FTBL.UpdateTempHourMinTimeScale(chawTargetDate.hour, chawTargetDate.minute, 600.0f);
#endif
                FTBL.EV_AT_SetPos(0x45534142, 0x38000000, &chawPlacements[work->entry].position);
                FTBL.EV_DisableCharacterDisplay(0x65636166);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                for (cup = 0; cup < 4; ++cup)
                    FTBL.scenApplyPosOrRotToChildId(work->cups[cup], 154, &chawCupZero, 0, 3);
#else
                ChawLoadAuthorCups(work);
#endif
                FTBL.EVS_LoopCamera(work->cameraOffset + 3, 0x45534142, 0x45534142);
                ChawRestoreLighting(work);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                if (work->progression == 3)
                    ChawQueueFadeAudioOut(320);
#endif
                FTBL.HLib_SetCurrentTaskTo(ChawFailCallback);
                break;
            }
            }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.EV_NPC_NewLoadSw_0(0);
            FTBL.EV_ResetFreeTalkFlags();
            FTBL.npcResetDateTimeIfNeeded();
            work->advanceTime = 1;
            FTBL.GetCurrentDateTime(&chawTargetDate);
            if (work->progression < 2) {
                chawTargetDate.hour += 2;
                if (chawTargetDate.hour >= 23) {
                    chawTargetDate.hour = 23;
                    chawTargetDate.minute = 0;
                }
                scale = 600.0f;
            } else {
                chawTargetDate.minute += 30;
                if (chawTargetDate.minute >= 60) {
                    ++chawTargetDate.hour;
                    chawTargetDate.minute -= 60;
                }
                scale = work->progression == 3 ? 150.0f : 1200.0f;
            }
            FTBL.UpdateTempHourMinTimeScale(chawTargetDate.hour, chawTargetDate.minute, scale);
#endif
            FTBL.HLib_SetupTaskDelay(60);
            break;
        }
        default:
            FTBL.HLib_SetCurrentTaskTo(ChawPlayCallback);
            break;
        }
    }
}
#else
void ChawCheckChoiceCallback(void *data) {
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    if (GetShouldRenderIcons(RenderIconSlot::ActionSelector))
        return;
    const std::int16_t choice = shenGetCtrlSpeakIconFlag();
    if (choice == 34) {
        work->state = 1;
        CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
        nullsub();
        EV_PlayDialogue("0038A033");
        HLib::SetCurrentTaskTo(ChawStandUpCallback);
        HLib::Task *fade = HLib::EnqueueTaskWithoutParameter(ChawFadeOutCallback, 6, 11, static_cast<std::int32_t>(CHAW_EVENT_TASK.name));
        HLib::SetupTimedTask(fade, 30);
        return;
    }
    if (choice != 149) {
        HLib::SetCurrentTaskTo(ChawPlayCallback);
        return;
    }
    CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
    nullsub();
    work->progression = ChawGetProgression(work);
    switch (work->progression) {
    case 2: {
        chawPrize = 36;
        HLib::Task *clock = HLib::EnqueueTaskWithParameter(ChawForwardTimeCallback, 6, 11, 4, CHAW_EVENT_TASK);
        *static_cast<std::int32_t *>(HLib::GetTaskParameter(clock)) = 5;
        HLib::SetupTimedTask(clock, 29);
        EV_stepSetFlags(0, 49);
        EV_EventSetUpHelpIcon_0(0, 0);
        EV_NPC_NewLoadSw(0);
        HLib::SetCurrentTaskTo(ChawSuccessAuthorCallback);
        SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
        spmFadeOut();
        break;
    }
    case 4:
        HLib::SetCurrentTaskTo(ChawSuccessBurinCallback);
        SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
        spmFadeOut();
        break;
    case 6:
        work->state = 1;
        HLib::SetCurrentTaskTo(ChawGotoYamiutiCallback);
        SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
        spmFadeOut();
        break;
    case 7:
        EV_EventSetUpHelpIcon_0(0, 0);
        HLib::SetCurrentTaskTo(ChawGotoDokuhebiCallback);
        SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
        spmFadeOut();
        break;
    case 8:
        EV_EventSetUpHelpIcon_0(0, 0);
        HLib::SetCurrentTaskTo(ChawGotoSeiyaCallback);
        SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
        spmFadeOut();
        break;
    case 9:
        work->state = 1;
        EV_EventSetUpHelpIcon_0(0, 0);
        HLib::SetCurrentTaskTo(ChawGotoKunCallback);
        SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
        spmFadeOut();
        break;
    case 10:
        chawPrize = 39;
        work->state = 1;
        HLib::SetCurrentTaskTo(ChawGotoHyakusiCallback);
        SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
        spmFadeOut();
        break;
    default:
        work->state = 1;
        EV_DisableCharacterDisplay(CHAW_HAND);
        EV_ToggleCharacterFlag(CHAW_HAND);
        EV_AT_SetPos(CHAW_BASE, EventTransformFlags::AllAxes, chawPlacements[work->entry].position);
        EV_DisableCharacterDisplay(CHAW_FACE);
        ChawLoadAuthorCups(work);
        EVS_LoopCamera(work->cameraOffset + 3, CHAW_BASE, CHAW_BASE);
        ChawRestoreLighting(work);
        if (work->progression == 3)
            ChawQueueFadeAudioOut(320);
        HLib::SetCurrentTaskTo(ChawFailCallback);
        break;
    }
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    npcResetDateTimeIfNeeded();
    work->advanceTime = 1;
    shenGetCurrentDateTime(chawTargetDate);
    float scale;
    if (work->progression > 1) {
        chawTargetDate.minute += 30;
        if (chawTargetDate.minute >= 60) {
            ++chawTargetDate.hour;
            chawTargetDate.minute -= 60;
        }
        scale = work->progression == 3 ? 150 : 1200;
    } else {
        chawTargetDate.hour += 2;
        if (chawTargetDate.hour >= 23) {
            chawTargetDate.hour = 23;
            chawTargetDate.minute = 0;
        }
        scale = 600;
    }
    UpdateTempHourMinTimeScale(chawTargetDate.hour, chawTargetDate.minute, scale);
    HLib::SetupTaskDelay(60);
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 2
void ChawSuccessBurinCallback(void *data) {
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 3
#if defined(SHENMUE_EVENT_OVERLAY)
void ChawFailCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    unsigned currentTime, target;
#else
    register unsigned currentTime __asm__("r6");
    register unsigned target __asm__("r7");
#endif
    DateTime date;
    FTBL.GetCurrentDateTime(&date);
    currentTime = date.hour;
    currentTime *= 100;
    currentTime += date.minute;
    target = chawTargetDate.hour;
    target *= 100;
    target += chawTargetDate.minute;
    if (currentTime >= target || currentTime > 0x8fc) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(CHAW_RYO), 5, 0, 1.0f);
        FTBL.EVS_LoopCamera(4, 0x45534142, 0x45534142);
        if (work->wrongSign) {
            FTBL.EV_PlayDialogue("0038A037");
            FTBL.HLib_SetCurrentTaskTo(ChawFailMemoCallback);
#else
        if (work->progression == 3) {
            FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
            ChawCleanup(work, 0);
            FTBL.SetPlayerControlEnabled(0);
            FTBL.EV_stepSetFlags(49, 2);
            FTBL.EV_scenQueueLoad(g_actNumber, 0x42464f54, 0);
#endif
        } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.EV_PlayDialogue("0038A036");
            FTBL.HLib_SetCurrentTaskTo(ChawStandUpCallback);
            FTBL.HLib_SetupTaskDelay(150);
#else
            FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(CHAW_RYO), 5, 0, 1.0f);
            FTBL.EVS_LoopCamera(4, 0x45534142, 0x45534142);
            if (work->wrongSign) {
                FTBL.EV_PlayDialogue("0038A037");
                FTBL.HLib_SetCurrentTaskTo(ChawFailMemoCallback);
            } else {
                FTBL.EV_PlayDialogue("0038A036");
                FTBL.HLib_SetCurrentTaskTo(ChawStandUpCallback);
                FTBL.HLib_SetupTaskDelay(150);
            }
#endif
        }
    }
}
#else
void ChawFailCallback(void *data) {
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    DateTime date;
    shenGetCurrentDateTime(date);
    const std::uint32_t time = date.minute + 100 * date.hour;
    if (time < static_cast<std::uint32_t>(chawTargetDate.minute + 100 * chawTargetDate.hour) && time <= 2300)
        return;
    if (work->progression == 3) {
        SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
        ChawCleanup(work, false);
        SetPlayerControlEnabled(0);
        EV_stepSetFlags(2, 49);
        EV_scenQueueLoad(g_actNumber, SHEN_NAME(TOFB), 0);
    } else {
        SetHighModelAndFaceFlagsForChara(ctrlGetScenarioChara(CHAW_RYO), FacialExpressionId::Sad, 0, 1);
        EVS_LoopCamera(4, CHAW_BASE, CHAW_BASE);
        if (work->wrongSign) {
            EV_PlayDialogue("0038A037");
            HLib::SetCurrentTaskTo(ChawFailMemoCallback);
        } else {
            EV_PlayDialogue("0038A036");
            HLib::SetCurrentTaskTo(ChawStandUpCallback);
            HLib::SetupTaskDelay(150);
        }
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawFailMemoCallback(void *data) {
    if (FTBL.cvsHasValidConverseData(0) == 0) {
        FTBL.EV_PlayDialogue("0038A038");
        FTBL.HLib_SetCurrentTaskTo(ChawStandUpCallback);
        FTBL.HLib_SetupTaskDelay(62);
    }
}
#else
void ChawFailMemoCallback(void *) {
    if (!cvsHasValidConverseData(nullptr)) {
        EV_PlayDialogue("0038A038");
        HLib::SetCurrentTaskTo(ChawStandUpCallback);
        HLib::SetupTaskDelay(62);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawStandUpCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    float endFrame;
    if (!FTBL.camCtrlCheckIsEventCam() && !FTBL.filmCheckFadeTrackColour() && !FTBL.cvsHasValidConverseData(0)) {
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(CHAW_RYO), 0, 0, 1.0f);
        FTBL.EV_AT_SetPos(0x45534142, 0x38000000, &chawPlacements[work->entry].position);
        FTBL.EV_DisableCharacterDisplay(0x65636166);
        if (work->progression != 1) {
            ChawRestoreLighting(work);
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        }
        FTBL.EVS_LoopCamera(5, 0x45534142, 0x45534142);
        FTBL.EV_DisableCharacterDisplay(0x31646e68);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(CHAW_RYO), 69, 2, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(CHAW_RYO), 0x17c6, 0);
        endFrame = FTBL.GetMotionEndFrame(FTBL.scenFindMotionwork(CHAW_RYO), 0);
        ChawQueueFadeAudioOut((int)endFrame - 10);
        FTBL.HLib_SetCurrentTaskTo(ChawFinishCallback);
    }
}
#else
void ChawStandUpCallback(void *data) {
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    if (camCtrlCheckIsEventCam() || filmCheckFadeTrackColour() || cvsHasValidConverseData(nullptr))
        return;
    EV_NPC_NewLoadSw(1);
    SetHighModelAndFaceFlagsForChara(ctrlGetScenarioChara(CHAW_RYO), FacialExpressionId::Normal, 0, 1);
    EV_AT_SetPos(CHAW_BASE, EventTransformFlags::AllAxes, chawPlacements[work->entry].position);
    EV_DisableCharacterDisplay(CHAW_FACE);
    if (work->progression != 1) {
        ChawRestoreLighting(work);
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    }
    EVS_LoopCamera(5, CHAW_BASE, CHAW_BASE);
    EV_DisableCharacterDisplay(CHAW_HAND);
    mtwkSetRegionFlag(scenFindMotionwork(CHAW_RYO), 69, 2, MotionRegion::LowerBody);
    mtwkRequestMotion(scenFindMotionwork(CHAW_RYO), 0x17c6, MotionRegion::LowerBody);
    ChawQueueFadeAudioOut(static_cast<std::int32_t>(mtwkGetEndFrame(scenFindMotionwork(CHAW_RYO), MotionRegion::LowerBody) - 10));
    HLib::SetCurrentTaskTo(ChawFinishCallback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawFinishCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    DateTime date;
    if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(CHAW_RYO), 65, 1, 0) && !FTBL.filmCheckFadeTrackColour()) {
        if (work->progression == 1) {
            FTBL.GetCurrentDateTime(&date);
            FTBL.npcAdvanceTime(date.hour, date.minute);
        }
#else
    int ended;
    if (chawPrize != 0) {
        FTBL.AddInventoryItem(chawPrize, 1, 1);
        chawPrize = 0;
    }
    ended = FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(CHAW_RYO), 65, 1, 0);
    if (ended && !FTBL.filmCheckFadeTrackColour()) {
        ChawCleanup(work, 1);
#endif
        if (work->state)
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        ChawCleanup(work, 1);
#endif
    }
}
#else
void ChawFinishCallback(void *data) {
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    if (chawPrize) {
        AddInventoryItem(chawPrize, 1, 1);
        chawPrize = 0;
    }
    if (mtwkSetRegionFlag(scenFindMotionwork(CHAW_RYO), 65, 1, MotionRegion::LowerBody) && !filmCheckFadeTrackColour()) {
        ChawCleanup(work, true);
        if (work->state)
            SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    }
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2
#endif
