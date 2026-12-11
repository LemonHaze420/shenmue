#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_knw0.hpp"
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(KNW0_NATIVE_DECISION)
const char knw0PracticeCountLog[] = "@@@ cnt %d : Wcnt %d : time %d : time_old %d\n";
const char knw0PracticeBufferLog[] = "WD Buffer Over : step1\n";
void Knw0Decision(void *data) {
    Thr *thr = (Thr *)data;
    Knw0Work *work = (Knw0Work *)ThrGetWork(thr);
    TrainingStats *control = &work->control;
    int *attempt = ThrGetBuffer2Address(thr, 0);
    int *restartPractice = ThrGetBuffer2Address(thr, 1);
    int *resetFacing = ThrGetBuffer2Address(thr, 2);
    int practice = ThrGetUser(thr, 0);
    int instruction = ThrGetUser(thr, 1);
    int second = ThrGetUser(thr, 2);
    int success = ThrGetUser(thr, 3);
    int retry = ThrGetUser(thr, 5);
    int restart = ThrGetUser(thr, 6);
    int finish = ThrGetUser(thr, 7);
    Thr *child;
    int result;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            if (!TrainingIsTurning(work))
                ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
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
            Knw0ResetActors(practice);
            FTBL.EV_AT_SetPos(KNW0_KNK, 0x78000000, &knw0TeacherResetPosition);
            SetTrainingCharacterYaw(KNW0_KNK, knw0TeacherResetYaw);
            ClearTrainingMotionFlag(KNW0_KNK);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KNW0_KNK), 0x1902, 0);
            *resetFacing = 1;
            ThrChangeSeq(thr, 101, 1);
            break;
        case 101:
            control->practiceCamera = Knw0ChooseCamera(work, practice);
            Knw0SetCameraSequence(thr, control->practiceCamera);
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
            *restartPractice = 0;
            if (*resetFacing) {
                control->practiceCamera = Knw0ChooseCamera(work, practice);
                Knw0SetCameraSequence(thr, control->practiceCamera);
                Knw0ResetActors(practice);
            }
            child = ThrMakeChild(thr, Knw0CapturePractice, SHEN_NAME4('W', 'D', 'T', 'P'), work, 0);
            ThrSetUserName(child, 0, instruction);
            ThrSetUserName(child, 1, second);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 103, 1, 0);
            break;
        case 103:
            if (Knw0NeedsFacingReset(practice))
                *resetFacing = 1;
            else
                *resetFacing = 0;
            if (work->currentResult.phase == 2 && practice == 9 && control->advicePending)
                *resetFacing = 0;
            if (work->currentResult.error != 20 || control->timedAdvice || control->practiceWarning || control->practiceExpired ||
                Knw0CaptureNoop(thr, practice) || control->advicePending)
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
        case 104:
            if (!*resetFacing)
                QueueTrainingReposition(thr, 2, KNW0_RYO, 0, &knw0PlayerResetPosition);
            ++control->repetitions;
            ++control->consecutiveRepetitions;
            FTBL.DebugLogToFileRemoved(
                knw0PracticeCountLog, control->adviceElapsed, control->elapsed, control->consecutiveRepetitions, control->previousRepetitions);
            ThrWaitFrames(thr, 105, 1, 1);
            break;
        case 105:
            if (!control->advicePending) {
                if (!*resetFacing)
                    ThrChangeSeqSave(thr, 133, 130, 1);
                else
                    ThrChangeSeq(thr, 130, 1);
            } else {
                if (control->dialogueSequence)
                    TrainingKillOtherTreeHandle(&control->dialogueSequence, 0);
                Knw0ClearCamera(control);
                TrainingKillOtherHandle(&control->timerSequence, SHEN_NAME4('T', 'I', 'M', 'M'));
                TrainingKillOtherHandle(&control->adviceSequence, SHEN_NAME4('W', 'A', 'D', 'V'));
                control->result = TrainingResultError(work->results, control->attempts);
                control->resultIndex = TrainingResultNullsub(control->attempts, control->result);
                result = Knw0CaptureNoop(thr, practice);
                if (control->practiceWarning | control->practiceExpired | control->timedAdvice | result)
                    ThrChangeSeq(thr, 106, 1);
                else
                    ThrChangeSeq(thr, 114, 1);
            }
            break;
        case 106:
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KNW0_RYO), 6, 0);
            if (!*resetFacing)
                ThrChangeSeqSave(thr, 133, 107, 1);
            else
                ThrChangeSeq(thr, 107, 1);
            break;
        case 107:
            if (control->practiceExpired && control->attemptedMoves > 8 && !practice)
                TrainingSetLcd(&work->control.fight.lcd.frames, knw0MoveLcd);
            switch (practice) {
            case 0:
                ThrMakeChild(thr, Knw0Feedback, SHEN_NAME4('F', 'S', '_', '1'), work, 1);
                ThrSetChildDone(thr, 1, 0);
                ThrWaitChildResult(thr, 108, 1, 1);
                break;
            case 1:
                result = 0;
                break;
            case 2:
                break;
            }
            break;
        case 108:
            child = ThrMakeChild(thr, Knw0ExitPractice, SHEN_NAME4('E', 'A', 'L', 'P'), work, 1);
            ThrSetUserName(child, 0, 1);
            ThrSetUserName(child, 1, retry);
            ThrSetUserName(child, 2, restart);
            ThrSetUserName(child, 3, finish);
            ThrSetUserName(child, 4, practice);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 112, 1, 1);
            break;
        case 109:
            break;
        case 111:
            break;
        case 112:
            ThrSetReturnValue(thr, ThrGetChildValue(thr, 1));
            ThrChangeSeq(thr, 113, 1);
            break;
        case 113:
            *resetFacing = 1;
            ThrChangeSeq(thr, 115, 1);
            break;
        case 114:
            switch (practice) {
            case 0:
                child = ThrMakeChild(thr, Knw0Feedback, SHEN_NAME4('F', 'S', '_', '1'), work, 1);
                control->dialogueSequence = child;
                ThrSetReturnValue(thr, retry);
                break;
            case 1:
                result = 0;
                break;
            case 2:
                break;
            }
            ThrChangeSeq(thr, 115, 1);
            break;
        case 115:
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
            else {
                if (!*resetFacing)
                    ThrChangeSeqSave(thr, 133, 131, 1);
                else
                    ThrChangeSeq(thr, 131, 1);
            }
            break;
        case 116:
            TrainingKillOtherTreeHandle(&control->dialogueSequence, 0);
            Knw0ClearCamera(control);
            TrainingKillOtherHandle(&control->timerSequence, SHEN_NAME4('T', 'I', 'M', 'M'));
            TrainingKillOtherHandle(&control->adviceSequence, SHEN_NAME4('W', 'A', 'D', 'V'));
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KNW0_RYO), 6, 0);
            ThrWaitFrames(thr, 117, 1, 1);
            break;
        case 117:
            if (!control->firstFailures[practice]) {
                control->repeatedFailures[practice] = 0;
                control->firstFailures[practice] = 1;
            }
            ThrChangeSeq(thr, 120, 1);
            break;
        case 120:
            control->result = TrainingResultError(work->results, control->attempts + 1);
            control->resultIndex = TrainingResultNullsub(control->attempts + 1, control->result);
            if (!practice)
                ThrChangeSeq(thr, 121, 1);
            break;
        case 121:
            ThrSetReturnValue(thr, success);
            TrainingSetLcdOrder(&work->control.fight.lcd.frames, knw0MoveLcd, 0);
            child = ThrMakeChild(thr, Knw0Success, SHEN_NAME4('S', 'S', '_', '1'), work, 1);
            ThrSetUserName(child, 0, control->result);
            ThrSetUserName(child, 1, control->resultIndex);
            ThrSetUserName(child, 2, success);
            ThrSetUserName(child, 3, finish);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 126, 1, 1);
            break;
        case 122:
            break;
        case 123:
            break;
        case 124:
            break;
        case 125:
            break;
        case 126:
            work->learnedMove = 2;
            ThrSetReturnValue(thr, ThrGetChildValue(thr, 1));
            ThrChangeSeq(thr, 127, 1);
            break;
        case 127:
            ThrChangeSeq(thr, 128, 1);
            break;
        case 128:
            if (!*restartPractice) {
                control->elapsed = 0;
                ThrChangeSeq(thr, 132, 1);
            } else {
                *resetFacing = 1;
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
            break;
        case 130:
            if (control->attempts < 100)
                ++control->attempts;
            else
                FTBL.DebugLogToFileRemoved(knw0PracticeBufferLog);
            ThrChangeSeq(thr, 102, 1);
            break;
        case 131:
            ThrChangeSeq(thr, 101, 1);
            break;
        case 132:
            TrainingKillOtherHandle(&control->timerSequence, SHEN_NAME4('T', 'I', 'M', 'M'));
            TrainingKillOtherHandle(&control->adviceSequence, SHEN_NAME4('W', 'A', 'D', 'V'));
            TrainingKillOtherTreeHandle(&control->dialogueSequence, 0);
            Knw0ClearCamera(control);
            ThrReturnToParent(thr, 1);
            ThrKillOwn(thr);
            break;
        case 133:
            if (!TrainingIsRepositioning(work, 0))
                ThrReturnSeq(thr, 1);
            break;
        case 134:
            if (!TrainingIsRepositioning(work, 1))
                ThrReturnSeq(thr, 1);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        Knw0CheckPlayerPosition(ThrGetSeq(thr));
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_knw0.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/motion_work.hpp"
#include "s2/training_seqp.hpp"
namespace shenmue::s2::areas {
bool Knw0NeedsFacingReset(std::int32_t practice);
}
namespace shenmue::s2::areas {
namespace {

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0StopPracticeTasks(Knw0Work &work) {
    if (work.dialogueSequence) {
        RetireTrainingSequence(work.dialogueSequence);
        work.dialogueSequence = nullptr;
    }
    if (work.cameraSequence) {
        Knw0KillSequence(work.cameraSequence);
        work.cameraSequence = nullptr;
    }
    if (work.timerSequence) {
        Knw0KillSequence(work.timerSequence);
        work.timerSequence = nullptr;
    }
    if (work.adviceSequence) {
        Knw0KillSequence(work.adviceSequence);
        work.adviceSequence = nullptr;
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0StartPracticeTimers(CompiledSequenceWork &sequence, Knw0Work &work, std::int64_t practice) {
    work.timerSequence = Knw0Child(sequence, TrainingTimerSequence, SHEN_NAME(TIMM), 4);
    work.adviceSequence = Knw0Child(sequence, TrainingAdviceTimerSequence, SHEN_NAME(WADV), 5);
    Knw0Value(work.adviceSequence, 0x138, static_cast<std::int32_t>(practice));
    Knw0Value(work.adviceSequence, 0x140, std::int32_t{1});
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0SelectPracticeCamera(CompiledSequenceWork &sequence, Knw0Work &work, std::int64_t practice) {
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
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0WaitReposition(CompiledSequenceWork &sequence, std::uint16_t next) {
    sequence.reserved04 = next;
    Knw0Advance(sequence, 133);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0Decision(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Knw0Work &work = *static_cast<Knw0Work *>(sequence.event);
    const std::int64_t practice = Knw0Value<std::int64_t>(data, 0x138), instruction = Knw0Value<std::int64_t>(data, 0x140);
    const std::int64_t second = Knw0Value<std::int64_t>(data, 0x148), success = Knw0Value<std::int64_t>(data, 0x150);
    const std::int64_t retry = Knw0Value<std::int64_t>(data, 0x160), restart = Knw0Value<std::int64_t>(data, 0x168),
                       finish = Knw0Value<std::int64_t>(data, 0x170);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            if (!work.turning)
                Knw0Advance(sequence, 100);
            break;
        case 100:
            work.practice = static_cast<std::int32_t>(practice);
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
            Knw0ResetActors(static_cast<std::int32_t>(practice));
            EV_AT_SetPos(KNW0_KNK, EventTransformFlags::World | EventTransformFlags::AllAxes, KNW0_TEACHER_POSITION);
            EV_AT_SetAngY(KNW0_KNK, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3i{.x = 0, .y = 14563, .z = 0});
            mtwkSetRegionFlag(scenFindMotionwork(KNW0_KNK), 71, 0, MotionRegion::LowerBody);
            mtwkRequestMotion(scenFindMotionwork(KNW0_KNK), 0x1902, MotionRegion::LowerBody);
            Knw0Value(data, 0x250, std::int32_t{1});
            Knw0Advance(sequence, 101);
            break;
        case 101:
            Knw0SelectPracticeCamera(sequence, work, practice);
            work.adviceElapsed = 0;
            Knw0StartPracticeTimers(sequence, work, practice);
            work.attempts = 0;
            Knw0Value(data, 0x248, std::int32_t{0});
            Knw0Advance(sequence, 102);
            break;
        case 102: {
            Knw0Value(data, 0x24c, std::int32_t{0});
            if (Knw0Value<std::int32_t>(data, 0x250)) {
                Knw0SelectPracticeCamera(sequence, work, practice);
                Knw0ResetActors(static_cast<std::int32_t>(practice));
            }
            CompiledSequenceWork *child = Knw0Child(sequence, Knw0CapturePractice, SHEN_NAME(WDTP), 0);
            Knw0Value(child, 0x138, static_cast<std::int32_t>(instruction));
            Knw0Value(child, 0x140, static_cast<std::int32_t>(second));
            sequence.resultSlot = 0;
            Knw0Wait(sequence, 8, 103);
            sequence.children[0] = nullptr;
            break;
        }
        case 103:
            Knw0Value(data, 0x250, std::int32_t(Knw0NeedsFacingReset(static_cast<std::int32_t>(practice))));
            if (work.results[0].phase == 2 && practice == 9 && work.advicePending)
                Knw0Value(data, 0x250, std::int32_t{0});
            work.restartMotion = work.results[0].error != 20 || work.timedAdvice || work.practiceWarning || work.practiceExpired || work.advicePending;
            work.changeCamera = 1;
            Knw0Value(&work, 0x84, Knw0Value<std::uint64_t>(&work, 0x78));
            Knw0Value(&work, 0x8c, Knw0Value<std::uint8_t>(&work, 0x80));
            if (work.results[0].error != 20)
                ++work.attemptedMoves;
            Knw0Advance(sequence, work.results[0].phase == 2 ? 104 : 116);
            break;
        case 104:
            if (!Knw0Value<std::int32_t>(data, 0x250))
                QueueTrainingReposition(&sequence, 2, KNW0_RYO, 0, &KNW0_PLAYER_POSITION);
            ++work.repetitions;
            ++work.consecutiveRepetitions;
            Knw0Wait(sequence, 2, 105, 1);
            break;
        case 105:
            if (work.advicePending) {
                Knw0StopPracticeTasks(work);
                work.result = work.results[1].error;
                work.resultIndex = 0;
                Knw0Advance(sequence, (work.timedAdvice | work.practiceWarning | work.practiceExpired) ? 106 : 114);
            } else if (!Knw0Value<std::int32_t>(data, 0x250))
                Knw0WaitReposition(sequence, 130);
            else
                Knw0Advance(sequence, 130);
            break;
        case 106:
            mtwkSetExtraFlag(scenFindMotionwork(KNW0_RYO), 6, 0);
            if (!Knw0Value<std::int32_t>(data, 0x250))
                Knw0WaitReposition(sequence, 107);
            else
                Knw0Advance(sequence, 107);
            break;
        case 107:
            if (work.practiceExpired && work.attemptedMoves >= 9) {
                if (practice)
                    break;
                Knw0ShowLcd(work);
            } else if (practice)
                break;
            Knw0Child(sequence, Knw0Feedback, SHEN_NAME(FS_1), 1);
            sequence.resultSlot = 1;
            Knw0Wait(sequence, 8, 108);
            break;
        case 108: {
            CompiledSequenceWork *child = Knw0Child(sequence, Knw0ExitPractice, SHEN_NAME(EALP), 1);
            Knw0Value(child, 0x138, std::int32_t{1});
            Knw0Value(child, 0x140, static_cast<std::int32_t>(retry));
            Knw0Value(child, 0x148, static_cast<std::int32_t>(restart));
            Knw0Value(child, 0x150, static_cast<std::int32_t>(finish));
            Knw0Value(child, 0x158, static_cast<std::int32_t>(practice));
            sequence.resultSlot = 1;
            Knw0Wait(sequence, 8, 112);
            break;
        }
        case 109:
        case 111:
        case 122:
        case 123:
        case 124:
        case 125:
            break;
        case 112:
            Knw0Value(data, 0x88, Knw0Value<std::int32_t>(data, 0xbc));
            sequence.reserved1a0 = 1;
            Knw0Advance(sequence, 113);
            break;
        case 113:
            Knw0Value(data, 0x250, std::int32_t{1});
            Knw0Advance(sequence, 115);
            break;
        case 114:
            if (!practice) {
                work.dialogueSequence = Knw0Child(sequence, Knw0Feedback, SHEN_NAME(FS_1), 1);
                Knw0Value(data, 0x88, static_cast<std::int32_t>(retry));
                sequence.reserved1a0 = 1;
            }
            Knw0Advance(sequence, 115);
            break;
        case 115:
            work.adviceElapsed = 0;
            work.attempts = 0;
            work.advicePending = 0;
            work.timedAdvice = 0;
            work.practiceWarning = 0;
            work.practiceExpired = 0;
            work.consecutiveRepetitions = 0;
            work.previousRepetitions = 0;
            if (Knw0Value<std::int32_t>(data, 0x88) != retry)
                Knw0Advance(sequence, 132);
            else if (!Knw0Value<std::int32_t>(data, 0x250))
                Knw0WaitReposition(sequence, 131);
            else
                Knw0Advance(sequence, 131);
            break;
        case 116:
            Knw0StopPracticeTasks(work);
            mtwkSetExtraFlag(scenFindMotionwork(KNW0_RYO), 6, 0);
            Knw0Wait(sequence, 2, 117, 1);
            break;
        case 117:
            if (!work.firstFailures[practice]) {
                work.repeatedFailures[practice] = 0;
                work.firstFailures[practice] = 1;
            }
            Knw0Advance(sequence, 120);
            break;
        case 120:
            work.result = work.results[1].error;
            if (!practice)
                Knw0Advance(sequence, 121);
            break;
        case 121: {
            Knw0Value(data, 0x88, static_cast<std::int32_t>(success));
            sequence.reserved1a0 = 1;
            Knw0ShowLcd(work);
            CompiledSequenceWork *child = Knw0Child(sequence, Knw0Success, SHEN_NAME(SS_1), 1);
            Knw0Value(child, 0x138, work.result);
            Knw0Value(child, 0x140, work.resultIndex);
            Knw0Value(child, 0x148, static_cast<std::int32_t>(success));
            Knw0Value(child, 0x150, static_cast<std::int32_t>(finish));
            sequence.resultSlot = 1;
            Knw0Wait(sequence, 8, 126);
            break;
        }
        case 126:
            work.learnedMove = 2;
            Knw0Value(data, 0x88, Knw0Value<std::int32_t>(data, 0xbc));
            sequence.reserved1a0 = 1;
            Knw0Advance(sequence, 127);
            break;
        case 127:
            Knw0Advance(sequence, 128);
            break;
        case 128:
            if (Knw0Value<std::int32_t>(data, 0x24c)) {
                Knw0Value(data, 0x250, std::int32_t{1});
                Knw0StartPracticeTimers(sequence, work, practice);
                Knw0Wait(sequence, 2, 129, 2);
            } else {
                work.elapsed = 0;
                Knw0Advance(sequence, 132);
            }
            break;
        case 129:
            Knw0Advance(sequence, 130);
            break;
        case 130:
            if (work.attempts < 100)
                ++work.attempts;
            Knw0Advance(sequence, 102);
            break;
        case 131:
            Knw0Advance(sequence, 101);
            break;
        case 132:
            if (work.timerSequence) {
                Knw0KillSequence(work.timerSequence);
                work.timerSequence = nullptr;
            }
            if (work.adviceSequence) {
                Knw0KillSequence(work.adviceSequence);
                work.adviceSequence = nullptr;
            }
            if (work.dialogueSequence) {
                RetireTrainingSequence(work.dialogueSequence);
                work.dialogueSequence = nullptr;
            }
            if (work.cameraSequence) {
                Knw0KillSequence(work.cameraSequence);
                work.cameraSequence = nullptr;
            }
            Knw0Complete(sequence, true);
            break;
        case 133:
            if (!work.repositionFrames[0])
                Knw0Advance(sequence, sequence.reserved04);
            break;
        case 134:
            if (!work.repositionFrames[1])
                Knw0Advance(sequence, sequence.reserved04);
            break;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
        Vector3 position;
        EV_GetCharaPosition(KNW0_RYO, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    } while (sequence.continueLoop);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2::areas

#endif
