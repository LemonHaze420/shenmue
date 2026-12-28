#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/bkw0_sequence.hpp"
#include "s2/areas/bkw0_tables.hpp"
#include "s2/advice.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/debug.hpp"
#include "s2/event_runtime.hpp"
#include "s2/motion_work.hpp"
#include "s2/training_seqp.hpp"
namespace shenmue::s2::areas {
namespace {
inline constexpr shen_name BKW0_TIMER{SHEN_NAME(TIMM)}, BKW0_ADVICE{SHEN_NAME(WADV)}, BKW0_FEEDBACK{SHEN_NAME(FS_1)};
inline constexpr shen_name BKW0_EXIT{SHEN_NAME(EALP)}, BKW0_FIRST_THROW{SHEN_NAME(SS_1)}, BKW0_FINAL_THROW{SHEN_NAME(SS_2)};
void Bkw0StopPracticeTasks(Bkw0Work &work) {
    if (work.dialogueSequence) {
        RetireTrainingSequence(work.dialogueSequence);
        work.dialogueSequence = nullptr;
    }
    if (work.cameraSequence) {
        Bkw0KillSequence(work.cameraSequence);
        work.cameraSequence = nullptr;
    }
    if (work.timerSequence) {
        Bkw0KillSequence(work.timerSequence);
        work.timerSequence = nullptr;
    }
    if (work.adviceSequence) {
        Bkw0KillSequence(work.adviceSequence);
        work.adviceSequence = nullptr;
    }
}
void Bkw0StartPracticeTimers(CompiledSequenceWork &sequence, Bkw0Work &work, std::int32_t practice) {
    work.timerSequence = Bkw0Child(sequence, TrainingTimerSequence, BKW0_TIMER, 4);
    work.adviceSequence = Bkw0Child(sequence, TrainingAdviceTimerSequence, BKW0_ADVICE, 5);
    Bkw0SequenceValue(*work.adviceSequence, 0x138, practice);
    Bkw0SequenceValue(*work.adviceSequence, 0x140, std::int32_t{1});
}
void Bkw0SelectPracticeCamera(CompiledSequenceWork &sequence, Bkw0Work &work, std::int32_t practice) {
    std::int32_t camera = 0;
    if (work.changeCamera) {
        if (practice <= 3 || practice == 9)
            camera = 9010 + (work.practiceCamera == 9010);
        work.changeCamera = 0;
    } else
        camera = work.practiceCamera;
    work.practiceCamera = camera;
    SetTrainingCameraSequence(&sequence, camera);
}
} // namespace
#endif
void Bkw0PracticeDecisionSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *thr = data, *child;
    Bkw0Work *work = ThrGetWork(thr);
    TrainingStats *control = &work->control;
    int *attempt = ThrGetBuffer2Address(thr, 0), *resume = ThrGetBuffer2Address(thr, 1), *reset = ThrGetBuffer2Address(thr, 2);
    int practice = ThrGetUser(thr, 0), move = ThrGetUser(thr, 1), nextMove = ThrGetUser(thr, 2), success = ThrGetUser(thr, 3);
    int retry = ThrGetUser(thr, 5), restart = ThrGetUser(thr, 6), finish = ThrGetUser(thr, 7);
    int camera;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Bkw0Work &work = *static_cast<Bkw0Work *>(sequence.event);
    const std::int32_t practice = Bkw0SequenceValue<std::int32_t>(sequence, 0x138), instruction = Bkw0SequenceValue<std::int32_t>(sequence, 0x140);
    const std::int32_t secondInstruction = Bkw0SequenceValue<std::int32_t>(sequence, 0x148), success = Bkw0SequenceValue<std::int32_t>(sequence, 0x150);
    const std::int32_t retry = Bkw0SequenceValue<std::int32_t>(sequence, 0x160), restart = Bkw0SequenceValue<std::int32_t>(sequence, 0x168);
    const std::int32_t finish = Bkw0SequenceValue<std::int32_t>(sequence, 0x170);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
#endif
        case 0:
#if defined(SHENMUE_EVENT_OVERLAY)
            if (!TrainingIsTurning((TrainingWork *)work))
                ThrChangeSeq(thr, 100, 1);
#else
            if (!work.practiceBlocked)
                Bkw0Advance(sequence, 100);
#endif
            break;
        case 100:
#if defined(SHENMUE_EVENT_OVERLAY)
            control->practice = practice;
            control->advicePending = 0;
            control->timedAdvice = 0;
            control->practiceWarning = 0;
            control->practiceExpired = 0;
            control->repetitions = 0;
            control->consecutiveRepetitions = 0;
            control->previousRepetitions = 0;
            control->attemptedMoves = 0;
            control->changeCamera = 1;
            control->restartMotion = 1;
            control->cameraSequence = 0;
            control->dialogueSequence = 0;
            control->timerSequence = 0;
            control->adviceSequence = 0;
            Bkw0ResetActors(practice);
            FTBL.EV_AT_SetPos(BKW0_LKN, 0x78000000, &bkw0ThrowOpponentPosition);
            SetTrainingCharacterYaw(BKW0_LKN, bkw0ThrowOpponentYaw);
            ClearTrainingMotionFlag(BKW0_LKN);
            *reset = 1;
            ThrChangeSeq(thr, 101, 1);
#else
            work.practice = practice;
            work.advicePending = 0;
            work.timedAdvice = 0;
            work.practiceWarning = 0;
            work.practiceExpired = 0;
            work.repetitions = 0;
            work.consecutiveRepetitions = 0;
            work.previousRepetitions = 0;
            work.attemptedMoves = 0;
            work.changeCamera = 1;
            work.restartMotion = 1;
            work.cameraSequence = nullptr;
            work.dialogueSequence = nullptr;
            work.timerSequence = nullptr;
            work.adviceSequence = nullptr;
            Bkw0ResetActors(practice);
            EV_AT_SetPos(BKW0_LKN, EventTransformFlags::World | EventTransformFlags::AllAxes, BKW0_LKN_POSITION);
            Bkw0ResetPracticeOpponentAngle();
            mtwkSetRegionFlag(scenFindMotionwork(BKW0_LKN), 71, 0, MotionRegion::LowerBody);
            Bkw0SequenceValue(sequence, 0x250, std::int32_t{1});
            Bkw0Advance(sequence, 101);
#endif
            break;
        case 101:
#if defined(SHENMUE_EVENT_OVERLAY)
            camera = Bkw0SelectPracticeCamera(work, practice);
            control->practiceCamera = camera;
            Bkw0SetPracticeCamera(thr, camera);
            control->adviceElapsed = 0;
            child = ThrMakeChild(thr, TrainingTimerSequence, SHEN_NAME4('T', 'I', 'M', 'M'), work, 4);
            control->timerSequence = child;
            child = ThrMakeChild(thr, TrainingAdviceTimerSequence, SHEN_NAME4('W', 'A', 'D', 'V'), work, 5);
            control->adviceSequence = child;
            ThrSetUserName(child, 0, practice);
            ThrSetUserName(child, 1, 1);
            control->attempts = 0;
            *attempt = 0;
            ThrChangeSeq(thr, 102, 1);
            break;
        case 102:
            *resume = 0;
            if (*reset) {
                camera = Bkw0SelectPracticeCamera(work, practice);
                control->practiceCamera = camera;
                Bkw0SetPracticeCamera(thr, camera);
                Bkw0ResetActors(practice);
            }
            child = ThrMakeChild(thr, Bkw0PracticeSequence, SHEN_NAME4('W', 'D', 'T', 'P'), work, 0);
            ThrSetUserName(child, 0, move);
            ThrSetUserName(child, 1, nextMove);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 103, 1, 0);
            break;
        case 103:
            if (Bkw0NeedsFacingReset(practice))
                *reset = 1;
            else
                *reset = 0;
            if (work->currentResult.flags & 1)
                *reset = 1;
            if (work->currentResult.phase == 2 && practice == 9 && control->advicePending)
                *reset = 0;
            if (work->currentResult.error != 20 || control->timedAdvice || control->practiceWarning || control->practiceExpired ||
                Bkw0PracticeNullsub(thr, practice) || control->advicePending)
                control->restartMotion = 1;
            else
                control->restartMotion = 0;
            control->changeCamera = 1;
            TrainingCopyResult(work->results, &work->currentResult, control->attempts);
            if (work->currentResult.error != 20)
                ++control->attemptedMoves;
            if (work->currentResult.phase == 2)
                ThrChangeSeq(thr, 104, 1);
            else
                ThrChangeSeq(thr, 116, 1);
            break;
#else
            Bkw0SelectPracticeCamera(sequence, work, practice);
            work.adviceElapsed = 0;
            Bkw0StartPracticeTimers(sequence, work, practice);

            Bkw0SequenceValue(sequence, 0x248, std::int32_t{0});
            Bkw0Advance(sequence, 102);
            break;
        case 102: {
            Bkw0SequenceValue(sequence, 0x24c, std::int32_t{0});
            if (Bkw0SequenceValue<std::int32_t>(sequence, 0x250)) {
                Bkw0SelectPracticeCamera(sequence, work, practice);
                Bkw0ResetActors(practice);
            }
            CompiledSequenceWork *child = Bkw0Child(sequence, Bkw0PracticeSequence, BKW0_PRACTICE_FIGHT, 0);
            Bkw0SequenceValue(*child, 0x138, instruction);
            Bkw0SequenceValue(*child, 0x140, secondInstruction);
            sequence.resultSlot = 0;
            Bkw0Wait(sequence, 8, 103);
            break;
        }
        case 103: {
            bool reset = TrainingNeedsFacingReset(practice);
            if ((std::to_integer<std::uint8_t>(work.fightResults[7]) & 1) != 0)
                reset = true;
            if (work.fightResults[1] == std::byte{2} && practice == 9 && work.advicePending)
                reset = false;
            Bkw0SequenceValue(sequence, 0x250, std::int32_t(reset));
            work.restartMotion =
                work.fightResults[2] != std::byte{20} || work.timedAdvice || work.practiceWarning || work.practiceExpired || work.advicePending;
            work.changeCamera = 1;
            for (std::int32_t i = 0; i < 9; ++i)
                work.fightResults[12 + i] = work.fightResults[i];
            if (work.fightResults[2] != std::byte{20})
                ++work.attemptedMoves;
            Bkw0Advance(sequence, work.fightResults[1] == std::byte{2} ? 104 : 116);
            break;
        }
#endif
        case 104:
#if defined(SHENMUE_EVENT_OVERLAY)
            if (!*reset) {
                QueueTrainingReposition(thr, 2, BKW0_RYO, 0, &bkw0ThrowPlayerPosition);
                QueueTrainingReposition(thr, 6, BKW0_LKN, 1, &bkw0ThrowOpponentPosition);
            }
            if (work->currentResult.flags & 1)
                ++work->repeatedThrows;
            if (!work->previousFailure)
                ++work->consecutiveThrows;
            ++control->repetitions;
            ++control->consecutiveRepetitions;
            FTBL.DebugLogToFileRemoved("@@@ cnt %d : Wcnt %d : time %d : time_old %d\n", control->adviceElapsed, control->elapsed,
                control->consecutiveRepetitions, control->previousRepetitions);
            ThrWaitFrames(thr, 105, 1, 1);
#else
            if (!Bkw0SequenceValue<std::int32_t>(sequence, 0x250)) {
                QueueTrainingReposition(&sequence, 2, BKW0_RYO, 0, &BKW0_RYO_POSITION);
                QueueTrainingReposition(&sequence, 6, BKW0_LKN, 1, &BKW0_LKN_POSITION);
            }
            if ((std::to_integer<std::uint8_t>(work.fightResults[7]) & 1) != 0)
                ++work.repeatedThrows;
            if (!work.previousFailure)
                ++work.consecutiveThrows;
            ++work.repetitions;
            ++work.consecutiveRepetitions;
            Bkw0Wait(sequence, 2, 105, 1);
#endif
            break;
        case 105:
#if defined(SHENMUE_EVENT_OVERLAY)
            if (!control->advicePending && !work->finalPractice && work->repeatedThrows < 10) {
                if (!*reset)
                    ThrChangeSeqSave(thr, 133, 130, 1);
                else
                    ThrChangeSeq(thr, 130, 1);
            } else {
                FTBL.scenCvsCtrlFree(0);
                if (control->dialogueSequence)
                    TrainingKillOtherTreeHandle(&control->dialogueSequence, 0);
                Bkw0KillPracticeCamera(control);
                TrainingKillOtherHandle(&control->timerSequence, SHEN_NAME4('T', 'I', 'M', 'M'));
                TrainingKillOtherHandle(&control->adviceSequence, SHEN_NAME4('W', 'A', 'D', 'V'));
                control->result = TrainingResultError(work->results, control->attempts);
                control->resultIndex = TrainingResultNullsub(control->attempts, control->result);
                if (work->repeatedThrows == 5 || control->elapsed > 900)
                    Bkw0QueueFightAdvice();
                if (work->finalPractice) {
                    if (work->currentResult.flags & 1) {
                        FTBL.DebugLogToFileRemoved("WC:%d\n", control->elapsed);
                        if (control->elapsed > 1800) {
                            work->finalPractice = 2;
                            ThrChangeSeq(thr, 106, 1);
                        } else
                            ThrChangeSeq(thr, 131, 1);
                    } else {
                        work->finalPractice = 2;
                        ThrChangeSeq(thr, 106, 1);
                    }
                } else {
                    int warning, finalPractice, expired, timed, extra;
                    finalPractice = work->finalPractice;
                    warning = control->practiceWarning;
                    expired = control->practiceExpired;
                    timed = control->timedAdvice;
                    extra = Bkw0PracticeNullsub(thr, practice);
                    if (work->repeatedThrows >= 10) {
                        int updatedWarning = warning | 1;
                        SHENMUE_EVENT_OPAQUE(updatedWarning);
                        if (finalPractice | updatedWarning | expired | timed | extra)
                            goto stopForWarning;
                        goto continuePractice;
                    }
                    if (finalPractice | warning | expired | timed | extra)
                        goto stopForWarning;
                    goto continuePractice;
                stopForWarning:
                    ThrChangeSeq(thr, 106, 1);
                    goto warningHandled;
                continuePractice:
                    ThrChangeSeq(thr, 114, 1);
                warningHandled:;
                }
            }
#else
            if (work.advicePending || work.finalPractice || work.repeatedThrows >= 10) {
                scenCvsCtrlFree(nullptr);
                Bkw0StopPracticeTasks(work);
                work.result = std::to_integer<std::uint8_t>(work.fightResults[14]);
                work.resultIndex = 0;
                if ((work.repeatedThrows == 5 || work.elapsed > 900) && !bkw0AdviceIssued) {
                    QueueFightAdviceControl(15);
                    bkw0AdviceIssued = 1;
                }
                if (work.finalPractice) {
                    if ((std::to_integer<std::uint8_t>(work.fightResults[7]) & 1) != 0) {
                        EV_debug_log("BKW0\\eBKW0_et_bukan2.c", 1473, "WC:%d\n", work.elapsed);
                        if (work.elapsed > 1800) {
                            work.finalPractice = 2;
                            Bkw0Advance(sequence, 106);
                        } else
                            Bkw0Advance(sequence, 131);
                    } else {
                        work.finalPractice = 2;
                        Bkw0Advance(sequence, 106);
                    }
                } else
                    Bkw0Advance(sequence, (work.timedAdvice | work.practiceWarning | work.practiceExpired | (work.repeatedThrows >= 10)) ? 106 : 114);
            } else if (!Bkw0SequenceValue<std::int32_t>(sequence, 0x250)) {
                sequence.reserved04 = 130;
                Bkw0Advance(sequence, 133);
            } else
                Bkw0Advance(sequence, 130);
#endif
            break;
        case 106:
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(BKW0_RYO), 6, 0);
            if (!*reset)
                ThrChangeSeqSave(thr, 133, 107, 1);
            else
                ThrChangeSeq(thr, 107, 1);
            break;
        case 107:
            if (control->practiceExpired && control->attemptedMoves > 8 && practice == 0)
                TrainingSetLcd(&work->control.fight.lcd.frames, bkw0PracticeLcd);
            if (practice >= 0 && (practice < 2 || practice == 9)) {
                ThrMakeChild(thr, Bkw0PracticeFeedbackSequence, SHEN_NAME4('F', 'S', '_', '1'), work, 1);
                ThrSetChildDone(thr, 1, 0);
                ThrWaitChildResult(thr, 108, 1, 1);
            }
#else
            mtwkSetExtraFlag(scenFindMotionwork(BKW0_RYO), 6, 0);
            if (!Bkw0SequenceValue<std::int32_t>(sequence, 0x250)) {
                sequence.reserved04 = 107;
                Bkw0Advance(sequence, 133);
            } else
                Bkw0Advance(sequence, 107);
            break;
        case 107:
            if (work.practiceExpired && work.attemptedMoves >= 9 && !practice)
                Bkw0ShowPracticeLcd(work);
            else if ((practice & ~9) != 0 || practice == 8)
                break;
            Bkw0Child(sequence, Bkw0PracticeFeedbackSequence, BKW0_FEEDBACK, 1);
            sequence.resultSlot = 1;
            Bkw0Wait(sequence, 8, 108);
#endif
            break;
        case 108:
#if defined(SHENMUE_EVENT_OVERLAY)
            if (work->finalPractice == 2)
                ThrSetReturnValue(thr, finish);
            else if (work->finalPractice != 1) {
                child = ThrMakeChild(thr, Bkw0PracticeExitSequence, SHEN_NAME4('E', 'A', 'L', 'P'), work, 1);
                ThrSetUserName(child, 0, 1);
                ThrSetUserName(child, 1, retry);
                ThrSetUserName(child, 2, restart);
                ThrSetUserName(child, 3, finish);
                ThrSetUserName(child, 4, practice);
                ThrSetChildDone(thr, 1, 0);
                ThrWaitChildResult(thr, 112, 1, 1);
                break;
            } else
                ThrSetReturnValue(thr, success);
            ThrChangeSeq(thr, 113, 1);
            break;
        case 109:
            child = ThrMakeChild(thr, Bkw0PracticeExitSequence, SHEN_NAME4('E', 'A', 'L', 'P'), work, 1);
            ThrSetUserName(child, 0, 1);
            ThrSetUserName(child, 1, retry);
            ThrSetUserName(child, 2, restart);
            ThrSetUserName(child, 3, finish);
            ThrSetUserName(child, 4, practice);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 112, 1, 1);
            break;
#else
            if (work.finalPractice == 2 || work.finalPractice == 1) {
                Bkw0SequenceValue(sequence, 0x88, work.finalPractice == 2 ? finish : success);
                sequence.reserved1a0 = 1;
                Bkw0Advance(sequence, 113);
                break;
            }
            [[fallthrough]];
        case 109: {
            CompiledSequenceWork *child = Bkw0Child(sequence, Bkw0PracticeExitSequence, BKW0_EXIT, 1);
            Bkw0SequenceValue(*child, 0x138, std::int32_t{1});
            Bkw0SequenceValue(*child, 0x140, retry);
            Bkw0SequenceValue(*child, 0x148, restart);
            Bkw0SequenceValue(*child, 0x150, finish);
            Bkw0SequenceValue(*child, 0x158, practice);
            sequence.resultSlot = 1;
            Bkw0Wait(sequence, 8, 112);
            break;
        }
#endif
        case 111:
#if defined(SHENMUE_EVENT_OVERLAY)
#endif
        case 123:
#if defined(SHENMUE_EVENT_OVERLAY)
#endif
        case 124:
#if defined(SHENMUE_EVENT_OVERLAY)
#endif
        case 125:
#if defined(SHENMUE_EVENT_OVERLAY)
#endif
            break;
        case 112:
#if defined(SHENMUE_EVENT_OVERLAY)
            ThrSetReturnValue(thr, ThrGetChildValue(thr, 1));
            ThrChangeSeq(thr, 113, 1);
            break;
        case 113:
            *reset = 1;
            ThrChangeSeq(thr, 115, 1);
            break;
        case 114:
            if (practice >= 0 && (practice < 2 || practice == 9)) {
                child = ThrMakeChild(thr, Bkw0PracticeFeedbackSequence, SHEN_NAME4('F', 'S', '_', '1'), work, 1);
                control->dialogueSequence = child;
                ThrSetReturnValue(thr, retry);
            }
            ThrChangeSeq(thr, 115, 1);
#else
            Bkw0SequenceValue(sequence, 0x88, Bkw0SequenceValue<std::int32_t>(sequence, 0xbc));
            sequence.reserved1a0 = 1;
            Bkw0Advance(sequence, 113);
            break;
        case 113:
            Bkw0SequenceValue(sequence, 0x250, std::int32_t{1});
            Bkw0Advance(sequence, 115);
            break;
        case 114:
            if (!(practice & ~9) && practice != 8) {
                work.dialogueSequence = Bkw0Child(sequence, Bkw0PracticeFeedbackSequence, BKW0_FEEDBACK, 1);
                Bkw0SequenceValue(sequence, 0x88, retry);
                sequence.reserved1a0 = 1;
            }
            Bkw0Advance(sequence, 115);
#endif
            break;
        case 115:
#if defined(SHENMUE_EVENT_OVERLAY)
            control->attempts = 0;
            control->adviceElapsed = 0;
            control->advicePending = 0;
            control->timedAdvice = 0;
            control->practiceWarning = 0;
            control->practiceExpired = 0;
            control->consecutiveRepetitions = 0;
            control->previousRepetitions = 0;
            if (ThrGetReturnValue(thr) != retry)
                ThrChangeSeq(thr, 132, 1);
            else if (!*reset)
                ThrChangeSeqSave(thr, 133, 131, 1);
            else
                ThrChangeSeq(thr, 131, 1);
            break;
        case 116:
            FTBL.scenCvsCtrlFree(0);
            TrainingKillOtherTreeHandle(&control->dialogueSequence, 0);
            Bkw0KillPracticeCamera(control);
            TrainingKillOtherHandle(&control->timerSequence, SHEN_NAME4('T', 'I', 'M', 'M'));
            TrainingKillOtherHandle(&control->adviceSequence, SHEN_NAME4('W', 'A', 'D', 'V'));
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(BKW0_RYO), 6, 0);
            ThrWaitFrames(thr, 117, 1, 1);
            break;
        case 117:
            if (!control->firstFailures[practice]) {
                control->repeatedFailures[practice] = 0;
                control->firstFailures[practice] = 1;
            }
            ThrChangeSeq(thr, 120, 1);
#else
            work.adviceElapsed = 0;
            work.advicePending = 0;
            work.timedAdvice = 0;
            work.practiceWarning = 0;
            work.practiceExpired = 0;
            work.consecutiveRepetitions = 0;
            work.previousRepetitions = 0;
            if (Bkw0SequenceValue<std::int32_t>(sequence, 0x88) != retry)
                Bkw0Advance(sequence, 132);
            else if (!Bkw0SequenceValue<std::int32_t>(sequence, 0x250)) {
                sequence.reserved04 = 131;
                Bkw0Advance(sequence, 133);
            } else
                Bkw0Advance(sequence, 131);
            break;
        case 116:
            scenCvsCtrlFree(nullptr);
            Bkw0StopPracticeTasks(work);
            mtwkSetExtraFlag(scenFindMotionwork(BKW0_RYO), 6, 0);
            Bkw0Wait(sequence, 2, 117, 1);
            break;
        case 117:
            if (!work.firstFailures[practice]) {
                work.repeatedFailures[practice] = 0;
                work.firstFailures[practice] = 1;
            }
            Bkw0Advance(sequence, 120);
#endif
            break;
        case 120:
#if defined(SHENMUE_EVENT_OVERLAY)
            control->result = TrainingResultError(work->results, control->attempts + 1);
            control->resultIndex = TrainingResultNullsub(control->attempts + 1, control->result);
            switch (practice) {
            case 0:
                ThrChangeSeq(thr, 121, 1);
                break;
            case 1:
                ThrChangeSeq(thr, 122, 1);
                break;
            }
            break;
        case 121:
            ThrSetReturnValue(thr, success);
            TrainingSetLcdOrder(&work->control.fight.lcd.frames, bkw0PracticeLcd, 0);
            child = ThrMakeChild(thr, Bkw0ThrowOutcomeSequence, SHEN_NAME4('S', 'S', '_', '1'), work, 1);
            ThrSetUserName(child, 0, control->result);
            ThrSetUserName(child, 1, control->resultIndex);
            ThrSetUserName(child, 2, success);
            ThrSetUserName(child, 3, finish);
            ThrSetUserName(child, 4, retry);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 126, 1, 1);
            break;
        case 122:
            ThrSetReturnValue(thr, success);
            TrainingSetLcdOrder(&work->control.fight.lcd.frames, bkw0PracticeLcd, 0);
            child = ThrMakeChild(thr, Bkw0FinalThrowSequence, SHEN_NAME4('S', 'S', '_', '2'), work, 1);
            ThrSetUserName(child, 0, control->result);
            ThrSetUserName(child, 1, control->resultIndex);
            ThrSetUserName(child, 2, success);
            ThrSetUserName(child, 3, finish);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 126, 1, 1);
            break;
#else
            work.result = std::to_integer<std::uint8_t>(work.fightResults[14]);
            work.resultIndex = 0;
            if (!practice)
                Bkw0Advance(sequence, 121);
            else if (practice == 1)
                Bkw0Advance(sequence, 122);
            break;
        case 121:
        case 122: {
            const bool finalThrow = sequence.mode == 122;
            Bkw0SequenceValue(sequence, 0x88, success);
            sequence.reserved1a0 = 1;
            Bkw0ShowPracticeLcd(work);
            CompiledSequenceWork *child =
                Bkw0Child(sequence, finalThrow ? Bkw0FinalThrowSequence : Bkw0ThrowOutcomeSequence, finalThrow ? BKW0_FINAL_THROW : BKW0_FIRST_THROW, 1);
            Bkw0SequenceValue(*child, 0x138, work.result);
            Bkw0SequenceValue(*child, 0x140, work.resultIndex);
            Bkw0SequenceValue(*child, 0x148, success);
            Bkw0SequenceValue(*child, 0x150, finish);
            if (!finalThrow)
                Bkw0SequenceValue(*child, 0x158, retry);
            sequence.resultSlot = 1;
            Bkw0Wait(sequence, 8, 126);
            break;
        }
#endif
        case 126:
#if defined(SHENMUE_EVENT_OVERLAY)
            ThrSetReturnValue(thr, ThrGetChildValue(thr, 1));
            ThrChangeSeq(thr, 127, 1);
            break;
        case 127:
            ThrChangeSeq(thr, 128, 1);
#else
            Bkw0SequenceValue(sequence, 0x88, Bkw0SequenceValue<std::int32_t>(sequence, 0xbc));
            sequence.reserved1a0 = 1;
            Bkw0Advance(sequence, 127);
            break;
        case 127:
            Bkw0Advance(sequence, 128);
#endif
            break;
        case 128:
#if defined(SHENMUE_EVENT_OVERLAY)
            if (!*resume) {
                control->elapsed = 0;
                ThrChangeSeq(thr, 132, 1);
            } else {
                *reset = 1;
                child = ThrMakeChild(thr, TrainingTimerSequence, SHEN_NAME4('T', 'I', 'M', 'M'), work, 4);
                control->timerSequence = child;
                child = ThrMakeChild(thr, TrainingAdviceTimerSequence, SHEN_NAME4('W', 'A', 'D', 'V'), work, 5);
                control->adviceSequence = child;
                ThrSetUserName(child, 0, practice);
                ThrSetUserName(child, 1, 1);
                ThrWaitFrames(thr, 129, 1, 2);
            }
            break;
        case 129:
            ThrChangeSeq(thr, 130, 1);
#else
            if (Bkw0SequenceValue<std::int32_t>(sequence, 0x24c)) {
                Bkw0SequenceValue(sequence, 0x250, std::int32_t{1});
                Bkw0StartPracticeTimers(sequence, work, practice);
                Bkw0Wait(sequence, 2, 129, 2);
            } else {
                work.elapsed = 0;
                Bkw0Advance(sequence, 132);
            }
            break;
        case 129:
            Bkw0Advance(sequence, 130);
#endif
            break;
        case 130:
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.figpAssignModeFor(BKW0_RYO, 0);
            FTBL.figpAssignModeFor(BKW0_LKN, 0);
            if (work->currentResult.phase == 2)
                work->previousFailure = 0;
            else
                work->previousFailure = 1;
            if (control->attempts < 100)
                ++control->attempts;
            else
                FTBL.DebugLogToFileRemoved("WD Buffer Over : step1\n");
            ThrChangeSeq(thr, 102, 1);
            break;
        case 131:
            ThrChangeSeq(thr, 101, 1);
            break;
        case 132:
            FTBL.figpAssignModeFor(BKW0_RYO, 0);
            FTBL.figpAssignModeFor(BKW0_LKN, 0);
            TrainingKillOtherHandle(&control->timerSequence, SHEN_NAME4('T', 'I', 'M', 'M'));
            TrainingKillOtherHandle(&control->adviceSequence, SHEN_NAME4('W', 'A', 'D', 'V'));
            TrainingKillOtherTreeHandle(&control->dialogueSequence, 0);
            Bkw0KillPracticeCamera(control);
            ThrReturnToParent(thr, 1);
            ThrKillTree(thr);
            break;
#else
            figpAssignModeFor(BKW0_RYO, 0);
            figpAssignModeFor(BKW0_LKN, 0);
            work.previousFailure = work.fightResults[1] != std::byte{2};
            if (work.attempts < 100)
                ++work.attempts;
            Bkw0Advance(sequence, 102);
            break;
        case 131:
            Bkw0Advance(sequence, 101);
            break;
        case 132: {
            figpAssignModeFor(BKW0_RYO, 0);
            figpAssignModeFor(BKW0_LKN, 0);
            if (work.timerSequence) {
                Bkw0KillSequence(work.timerSequence);
                work.timerSequence = nullptr;
            }
            if (work.adviceSequence) {
                Bkw0KillSequence(work.adviceSequence);
                work.adviceSequence = nullptr;
            }
            if (work.dialogueSequence) {
                RetireTrainingSequence(work.dialogueSequence);
                work.dialogueSequence = nullptr;
            }
            if (work.cameraSequence) {
                Bkw0KillSequence(work.cameraSequence);
                work.cameraSequence = nullptr;
            }
            if (sequence.parent) {
                Bkw0SequenceValue(*sequence.parent, 0x90 + 4 * sequence.childSlot, std::int32_t{1});
                Bkw0SequenceValue(*sequence.parent, 0xb8 + 4 * sequence.childSlot, Bkw0SequenceValue<std::int32_t>(sequence, 0x88));
            }
            for (CompiledSequenceWork *child : sequence.children)
                if (child) {
                    ClearTrainingSequenceChildren(child);
                    Bkw0KillSequence(child);
                }
            RetireCompiledSequenceLinks(&sequence);
            HLib::DestroyCurrentTask();
            Vector3 position;
            EV_GetCharaPosition(BKW0_RYO, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
            return;
        }
#endif
        case 133:
#if defined(SHENMUE_EVENT_OVERLAY)
            if (!TrainingIsRepositioning((TrainingWork *)work, 0))
                ThrReturnSeq(thr, 1);
            break;
        case 134:
            if (!TrainingIsRepositioning((TrainingWork *)work, 1))
                ThrReturnSeq(thr, 1);
#else
            if (!work.repositionFrames[0])
                Bkw0Advance(sequence, sequence.reserved04);
            break;
        case 134:
            if (!work.repositionFrames[1])
                Bkw0Advance(sequence, sequence.reserved04);
#endif
            break;
        default:
#if defined(SHENMUE_EVENT_OVERLAY)
            ThrProcess(thr);
            break;
        }
        Bkw0AssertPosition(ThrGetSeq(thr));
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
#else
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
        Vector3 position;
        EV_GetCharaPosition(BKW0_RYO, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    } while (sequence.continueLoop);
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
