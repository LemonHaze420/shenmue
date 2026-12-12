#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/bkw0_sequence.hpp"
#include "s2/areas/bkw0_tables.hpp"
#include "s2/areas/area_arbt.hpp"
#include "s2/advice.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_runtime.hpp"
#include "s2/motion_work.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
namespace shenmue::s2::areas {
namespace {
inline constexpr shen_name BKW0_SELECTED_ADVICE{SHEN_NAME(FS1S)}, BKW0_DISMISSAL{SHEN_NAME(topa)};
std::int32_t bkw0MasterDialogueYaw;
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(BKW0_ADVICE)
#if defined(SHENMUE_EVENT_OVERLAY)
void Bkw0LookAtPlayer(void) {
    Vector3 pos;
    FTBL.GetCharaPosition(BKW0_RYO, 5, &pos, 0x40000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BKW0_LKN), &pos, 0);
}
void Bkw0PrepareAdviceFacing(void *data) {
    Bkw0Work *work = ThrGetWork(data);
    switch (work->adviceFacingCycle) {
    case 0:
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BKW0_LKN), 0, 0);
        break;
    case 1:
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BKW0_LKN), 0, 0);
        break;
    case 2:
        if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_LKN), 65, 1, 0))
            Bkw0LookAtPlayer();
        break;
    }
    if (++work->adviceFacingCycle > 2)
        work->adviceFacingCycle = 0;
}
void Bkw0CompleteAdviceFacing(void *data) {
    if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_LKN), 65, 1, 0))
        Bkw0LookAtPlayer();
}
#else
void Bkw0PrepareAdviceFacing(CompiledSequenceWork &sequence) {
    Bkw0Work &work = *static_cast<Bkw0Work *>(sequence.event);
    if (work.adviceFacingCycle == 0 || work.adviceFacingCycle == 1)
        mtwkUpdateWithPosition(scenFindMotionwork(BKW0_LKN), nullptr, 0);
    else if (work.adviceFacingCycle == 2 && mtwkSetRegionFlag(scenFindMotionwork(BKW0_LKN), 65, 1, MotionRegion::LowerBody)) {
        Vector3 position;
        EV_GetCharaPosition(BKW0_RYO, 5, &position, EventTransformFlags::World);
        mtwkUpdateWithPosition(scenFindMotionwork(BKW0_LKN), &position, 0);
    }
    if (++work.adviceFacingCycle > 2)
        work.adviceFacingCycle = 0;
}
void Bkw0CompleteAdviceFacing(CompiledSequenceWork &sequence) {
    if (mtwkSetRegionFlag(scenFindMotionwork(BKW0_LKN), 65, 1, MotionRegion::LowerBody)) {
        Vector3 position;
        EV_GetCharaPosition(BKW0_RYO, 5, &position, EventTransformFlags::World);
        mtwkUpdateWithPosition(scenFindMotionwork(BKW0_LKN), &position, 0);
    }
    Bkw0Complete(sequence);
}
void Bkw0AdviceLine(CompiledSequenceWork &sequence, const char *voice) {
    EV_PlayDialogue(voice);
    Bkw0Wait(sequence, 4, static_cast<std::uint16_t>(sequence.mode + 1), 60);
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(BKW0_ADVICE)
void Bkw0IdleAdviceSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *thr = data;

    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100: {
            int line = (int)TrainingRandom(3);
            switch (line) {
            case 0:
                FTBL.EV_PlayDialogue("0068C017");
                ThrWaitConversation(thr, 0xffff, 1, 60);
                break;
            case 1:
                FTBL.EV_PlayDialogue("0068C018");
                ThrWaitConversation(thr, 0xffff, 1, 60);
                break;
            default:
                FTBL.EV_PlayDialogue("0068C019");
                ThrWaitConversation(thr, 0xffff, 1, 60);
                break;
            }
            break;
        }
        case 101:
            FTBL.EV_PlayDialogue("0068C012");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 102:
            ThrSignalParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            Bkw0Advance(sequence, 100);
            break;
        case 100: {
            const std::int32_t choice = static_cast<std::int32_t>(GetRandomNumberInRange(3));
            Bkw0AdviceLine(sequence, choice == 0 ? "0068C017" : choice == 1 ? "0068C018" : "0068C019");
            break;
        }
        case 101:
            Bkw0AdviceLine(sequence, "0068C012");
            break;
        case 102:
            Bkw0Complete(sequence);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
#endif
}
void Bkw0HesitationAdviceSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Bkw0PrepareAdviceFacing(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            switch ((int)TrainingRandom(2)) {
            case 0:
                FTBL.EV_PlayDialogue("0068C017");
                ThrWaitConversation(thr, 0xffff, 1, 60);
                break;
            case 1:
                FTBL.EV_PlayDialogue("0068C018");
                ThrWaitConversation(thr, 0xffff, 1, 60);
                break;
            }
            break;
        case 101:
            Bkw0CompleteAdviceFacing(thr);
            ThrSignalParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            Bkw0PrepareAdviceFacing(sequence);
            Bkw0Advance(sequence, 100);
            break;
        case 100: {
            const std::int32_t choice = static_cast<std::int32_t>(GetRandomNumberInRange(2));
            if (!choice)
                Bkw0AdviceLine(sequence, "0068C017");
            else if (choice == 1)
                Bkw0AdviceLine(sequence, "0068C018");
            break;
        }
        case 101:
            Bkw0CompleteAdviceFacing(sequence);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Bkw0DefaultThrowAdviceSequence(void *data) {
    Bkw0HesitationAdviceSequence(data);
}
#else
void Bkw0DefaultAdviceSequence(void *data) {
    Bkw0HesitationAdviceSequence(data);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
#define Bkw0Advance(sequence, next) ThrChangeSeq(sequence, next, 1)
#define Bkw0AdviceLine(sequence, voice) (FTBL.EV_PlayDialogue(voice), ThrWaitConversation(sequence, 0xffff, 1, 60))
#endif
void Bkw0GripAdviceSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
#endif
        case 0:
            Bkw0PrepareAdviceFacing(sequence);
            Bkw0Advance(sequence, 100);
            break;
        case 100:
            Bkw0AdviceLine(sequence, "0068C012");
            break;
#if defined(SHENMUE_EVENT_OVERLAY)
        case 101:
            Bkw0CompleteAdviceFacing(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
#else
        case 101:
            Bkw0CompleteAdviceFacing(sequence);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
#endif
}
void Bkw0ThrowAdviceSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *thr = data;
    const char *voice;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Bkw0PrepareAdviceFacing(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            switch ((int)TrainingRandom(3)) {
            case 0:
                voice = "0068B007";
                break;
            case 1:
                voice = "0068B008";
                break;
            default:
                voice = "0068B009";
                break;
            }
            FTBL.EV_PlayDialogue(voice);
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Bkw0CompleteAdviceFacing(thr);
            ThrSignalParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            Bkw0PrepareAdviceFacing(sequence);
            Bkw0Advance(sequence, 100);
            break;
        case 100: {
            const std::int32_t choice = static_cast<std::int32_t>(GetRandomNumberInRange(3));
            Bkw0AdviceLine(sequence, choice == 0 ? "0068B007" : choice == 1 ? "0068B008" : "0068B009");
            break;
        }
        case 101:
            Bkw0CompleteAdviceFacing(sequence);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
#endif
}
void Bkw0UnnecessaryMoveAdviceSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
#endif
        case 0:
            Bkw0PrepareAdviceFacing(sequence);
            Bkw0Advance(sequence, 100);
            break;
        case 100:
            Bkw0AdviceLine(sequence, "0068C013");
            break;
#if defined(SHENMUE_EVENT_OVERLAY)
        case 101:
            Bkw0CompleteAdviceFacing(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
#else
        case 101:
            Bkw0CompleteAdviceFacing(sequence);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
#endif
}
void Bkw0ArmForceAdviceSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
#endif
        case 0:
            Bkw0PrepareAdviceFacing(sequence);
            Bkw0Advance(sequence, 100);
            break;
        case 100:
            Bkw0AdviceLine(sequence, "0068C014");
            break;
#if defined(SHENMUE_EVENT_OVERLAY)
        case 101:
            Bkw0CompleteAdviceFacing(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
#else
        case 101:
            Bkw0CompleteAdviceFacing(sequence);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
#endif
}
void Bkw0LegForceAdviceSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
#endif
        case 0:
            Bkw0PrepareAdviceFacing(sequence);
            Bkw0Advance(sequence, 100);
            break;
        case 100:
            Bkw0AdviceLine(sequence, "0068C015");
            break;
#if defined(SHENMUE_EVENT_OVERLAY)
        case 101:
            Bkw0CompleteAdviceFacing(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
#else
        case 101:
            Bkw0CompleteAdviceFacing(sequence);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
#endif
}
void Bkw0ExcessiveForceAdviceSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
#endif
        case 0:
            Bkw0PrepareAdviceFacing(sequence);
            Bkw0Advance(sequence, 100);
            break;
        case 100:
            Bkw0AdviceLine(sequence, "0068B006");
            break;
#if defined(SHENMUE_EVENT_OVERLAY)
        case 101:
            Bkw0CompleteAdviceFacing(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
#else
        case 101:
            Bkw0CompleteAdviceFacing(sequence);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
#undef Bkw0AdviceLine
#undef Bkw0Advance
void Bkw0UnnecessaryThrowAdviceSequence(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Bkw0PrepareAdviceFacing(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0068C013");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Bkw0CompleteAdviceFacing(thr);
            ThrSignalParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}
void Bkw0DefaultAdviceSequence(void *data) {
    Bkw0HesitationAdviceSequence(data);
}
#endif
void Bkw0GripRetryAdviceSequence(void *data) {
    Bkw0GripAdviceSequence(data);
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Bkw0DefaultAdviceAlias(void *data) {
    Bkw0DefaultAdviceSequence(data);
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(BKW0_PRACTICE)
#if defined(SHENMUE_EVENT_OVERLAY)
void Bkw0AssertPosition(int line) {
    Vector3 position;
    FTBL.GetCharaPosition(BKW0_RYO, -1, &position, 0x40000000);
    if ((((*(unsigned int *)&position.x) < 0x00800000U || (*(unsigned int *)&position.x) > 0x7f7fffffU) &&
            ((*(unsigned int *)&position.x) < 0x80800000U || (*(unsigned int *)&position.x) > 0xff7fffffU) && (*(unsigned int *)&position.x) != 0 &&
            (*(unsigned int *)&position.x) != 0x80000000U) ||
        (((*(unsigned int *)&position.z) < 0x00800000U || (*(unsigned int *)&position.z) > 0x7f7fffffU) &&
            ((*(unsigned int *)&position.z) < 0x80800000U || (*(unsigned int *)&position.z) > 0xff7fffffU) && (*(unsigned int *)&position.z) != 0 &&
            (*(unsigned int *)&position.z) != 0x80000000U)) {
        FTBL.DebugLogToFileRemoved("/%d\n", line);
        FTBL.EventAssertNullsub("./src/et_bukan2.c", 127);
    }
}
void Bkw0PracticeExitSequence(void *data) {
    Thr *thr = data;
    Bkw0Work *work = ThrGetWork(thr);
    int retry = ThrGetUser(thr, 1), finish = ThrGetUser(thr, 3);
    TrainingStats *control = &work->control;
    const char *voice;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            if (control->practiceExpired || work->repeatedThrows >= 10) {
                ThrSetReturnValue(thr, finish);
                ThrChangeSeq(thr, 101, 1);
            } else if (control->practiceWarning)
                ThrChangeSeq(thr, 109, 1);
            else {
                ThrSetReturnValue(thr, retry);
                ThrChangeSeq(thr, 129, 1);
            }
            break;
        case 101:
            control->conversationActive = 1;
            TrainingSetLookCamera((TrainingWork *)work, 9040, BKW0_BASE);
            FTBL.EV_DisableCharacterDisplay(BKW0_LKN);
            FTBL.EV_AT_SetPos(BKW0_RYO, 0x78000000, &bkw0DismissalPlayerPosition);
            FTBL.EV_AT_SetPos(BKW0_BKN, 0x78000000, &bkw0DismissalTeacherPosition);
            SetTrainingCharacterYaw(BKW0_RYO, bkw0DismissalPlayerYaw);
            SetTrainingCharacterYaw(BKW0_BKN, bkw0DismissalTeacherYaw);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_RYO), 7952, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_BKN), 7953, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_RYO), 71, 0, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_BKN), 71, 0, 0);
            FTBL.SetMotionLayerFrameRange(FTBL.scenFindMotionwork(BKW0_RYO), -1, 280, -1, 0);
            FTBL.SetMotionLayerFrameRange(FTBL.scenFindMotionwork(BKW0_BKN), -1, 280, -1, 0);
            ThrChangeSeq(thr, 105, 1);
            break;
        case 105:
            FTBL.EV_PlayDialogue("0068C033");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 106:
            FTBL.EV_PlayDialogue("0068C034");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 107:
            FTBL.EV_PlayDialogue("0068A013");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 108:
            ThrChangeSeq(thr, 103, 1);
            break;
        case 103:
            ThrWaitFrames(thr, 104, 1, 90);
            break;
        case 104:
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.spmFadeOut(0);
            ThrWaitFrames(thr, 129, 1, 30);
            break;
        case 129:
            ThrReturnToParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}
void Bkw0PracticeDismissalSequence(void *data) {
    Thr *thr = data;
    Bkw0Work *work = ThrGetWork(thr);
    TrainingStats *control = &work->control;
    const char *voice;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            control->conversationActive = 1;
            TrainingSetLookCamera((TrainingWork *)work, 9040, BKW0_BASE);
            FTBL.EV_DisableCharacterDisplay(BKW0_LKN);
            FTBL.EV_AT_SetPos(BKW0_RYO, 0x78000000, &bkw0DismissalPlayerPosition);
            FTBL.EV_AT_SetPos(BKW0_BKN, 0x78000000, &bkw0DismissalTeacherPosition);
            SetTrainingCharacterYaw(BKW0_RYO, bkw0DismissalPlayerYaw);
            SetTrainingCharacterYaw(BKW0_BKN, bkw0DismissalTeacherYaw);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_RYO), 7952, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_BKN), 7953, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_RYO), 71, 0, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_BKN), 71, 0, 0);
            FTBL.SetMotionLayerFrameRange(FTBL.scenFindMotionwork(BKW0_RYO), -1, 280, -1, 0);
            FTBL.SetMotionLayerFrameRange(FTBL.scenFindMotionwork(BKW0_BKN), -1, 280, -1, 0);
            ThrChangeSeq(thr, 101, 1);
            break;
        case 101:
            FTBL.EV_PlayDialogue("0068C033");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 102:
            FTBL.EV_PlayDialogue("0068C034");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 103:
            FTBL.EV_PlayDialogue("0068A013");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 104:
            ThrChangeSeq(thr, 105, 1);
            break;
        case 105:
            ThrWaitFrames(thr, 106, 1, 90);
            break;
        case 106:
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.spmFadeOut(0);
            ThrWaitFrames(thr, 107, 1, 30);
            break;
        case 107:
            control->dialogueSequence = 0;
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}
Bkw0AdviceSelection *Bkw0SelectAdvice(Thr *thr, Bkw0AdviceSelection *selection) {
    Bkw0Work *work = ThrGetWork(thr);
    TrainingStats *control = &work->control;
    KnmnMoveResult *result = &work->results[control->resultIndex];
    const KnmnMoveResult *failure;
    HLibTaskCallback callback = 0;
    switch (control->result) {
    case 18:
        callback = Bkw0GripAdviceSequence;
        break;
    case 17:
        callback = Bkw0HesitationAdviceSequence;
        break;
    case 16:
        callback = Bkw0DefaultThrowAdviceSequence;
        break;
    case 20:
        goto idle;
    default:
        switch (result->steps) {
        case 1:
            goto grip;
        case 4:
            failure = result;
            SHENMUE_EVENT_USE(failure);
            switch (failure->error) {
            case 7:
                callback = (work->currentResult.flags & 1) ? Bkw0ThrowAdviceSequence : Bkw0GripAdviceSequence;
                break;
            case 2:
                callback = Bkw0UnnecessaryMoveAdviceSequence;
                break;
            case 5:
            grip:
                callback = Bkw0GripRetryAdviceSequence;
                break;
            case 8:
                callback = Bkw0ArmForceAdviceSequence;
                break;
            case 9:
                callback = Bkw0LegForceAdviceSequence;
                break;
            case 11:
                callback = Bkw0UnnecessaryThrowAdviceSequence;
                break;
            case 10:
                callback = Bkw0ExcessiveForceAdviceSequence;
                break;
            case 15:
            idle:
                callback = Bkw0IdleAdviceSequence;
                break;
            default:
                callback = Bkw0DefaultAdviceSequence;
                FTBL.DebugLogToFileRemoved("cause err : %d/n", work->currentResult.error);
                break;
            }
            break;
        default:
            callback = Bkw0DefaultAdviceAlias;
            FTBL.DebugLogToFileRemoved("cause err : %d : ３つめの動作はないはず/n", work->currentResult.error);
            break;
        }
        break;
    }
    if (!callback) {
        callback = Bkw0DefaultAdviceSequence;
        FTBL.DebugLogToFileRemoved("!! cause err : %d/n", work->currentResult.error);
    }
    selection->callback = callback;
    selection->argument = 0;
    return selection;
}
#else
struct Bkw0AdviceSelection {
    HLib::TaskCallback callback;
    std::int32_t delay;
};
Bkw0AdviceSelection Bkw0SelectAdvice(CompiledSequenceWork &sequence) {
    Bkw0Work &work = *static_cast<Bkw0Work *>(sequence.event);
    switch (work.result) {
    case 16:
        return {.callback = Bkw0DefaultAdviceSequence, .delay = 0};
    case 17:
        return {.callback = Bkw0HesitationAdviceSequence, .delay = 0};
    case 18:
        return {.callback = Bkw0GripAdviceSequence, .delay = 0};
    case 20:
        return {.callback = Bkw0IdleAdviceSequence, .delay = 0};
    default:
        break;
    }
    const std::byte *result = work.fightResults + 12 * (work.resultIndex + 1);
    if (result[3] == std::byte{1})
        return {.callback = Bkw0GripRetryAdviceSequence, .delay = 0};
    if (result[3] == std::byte{4}) {
        switch (std::to_integer<std::uint8_t>(result[2])) {
        case 2:
        case 11:
            return {.callback = Bkw0UnnecessaryMoveAdviceSequence, .delay = 0};
        case 5:
            return {.callback = Bkw0GripRetryAdviceSequence, .delay = 0};
        case 7:
            return {.callback = (std::to_integer<std::uint8_t>(work.fightResults[7]) & 1) ? Bkw0ThrowAdviceSequence : Bkw0GripAdviceSequence, .delay = 0};
        case 8:
            return {.callback = Bkw0ArmForceAdviceSequence, .delay = 0};
        case 9:
            return {.callback = Bkw0LegForceAdviceSequence, .delay = 0};
        case 10:
            return {.callback = Bkw0ExcessiveForceAdviceSequence, .delay = 0};
        case 15:
            return {.callback = Bkw0IdleAdviceSequence, .delay = 0};
        default:
            break;
        }
    }
    return {.callback = Bkw0DefaultAdviceSequence, .delay = 0};
}
void Bkw0ArrangeDismissal(Bkw0Work &work) {
    work.conversationActive = 1;
    work.camera = 9040;
    EVS_LoopCamera(9040, BKW0_BASE, BKW0_BASE);
    EV_DisableCharacterDisplay(BKW0_LKN);
    EV_AT_SetPos(BKW0_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, BKW0_RYO_POSITION);
    EV_AT_SetPos(BKW0_BKN, EventTransformFlags::World | EventTransformFlags::AllAxes, BKW0_BKN_POSITION);
    const Vector3i ryoRotation{0, arbtDestinationRotation.yaw, 0}, bknRotation{0, bkw0MasterDialogueYaw, 0};
    EV_AT_SetAngY(BKW0_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, ryoRotation);
    EV_AT_SetAngY(BKW0_BKN, EventTransformFlags::World | EventTransformFlags::AllAxes, bknRotation);
    mtwkRequestMotion(scenFindMotionwork(BKW0_RYO), 7952, MotionRegion::LowerBody);
    mtwkRequestMotion(scenFindMotionwork(BKW0_BKN), 7953, MotionRegion::LowerBody);
    mtwkSetRegionFlag(scenFindMotionwork(BKW0_RYO), 71, 0, MotionRegion::LowerBody);
    mtwkSetRegionFlag(scenFindMotionwork(BKW0_BKN), 71, 0, MotionRegion::LowerBody);
    mtwkSetLayerFrameRange(scenFindMotionwork(BKW0_RYO), -1, 280, -1, MotionRegion::LowerBody);
    mtwkSetLayerFrameRange(scenFindMotionwork(BKW0_BKN), -1, 280, -1, MotionRegion::LowerBody);
}
} // namespace
#endif
void Bkw0PracticeFeedbackSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *thr = data;
    Bkw0Work *work = ThrGetWork(thr);
    TrainingStats *control = &work->control;
    Bkw0AdviceSelection selection;
    const char *voice;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            if (work->finalPractice == 2)
                ThrChangeSeq(thr, 106, 1);
            else if (work->finalPractice == 1) {
                FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_BKN), 7943, 0);
                ThrChangeSeq(thr, 102, 1);
            } else {
                FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_BKN), 7941, 0);
                ThrChangeSeq(thr, 105, 1);
            }
            break;
        case 101:
            Bkw0ResetReflectors();
            ThrWaitFrames(thr, 112, 1, 2);
            break;
        case 102:
            FTBL.EV_PlayDialogue("0068C027");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 103:
            FTBL.EV_PlayDialogue("0068A006");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 104:
            ThrChangeSeq(thr, 112, 1);
            break;
        case 105: {
            HLibTaskCallback selected;
            Bkw0SelectAdvice(thr, &selection);
            selected = selection.callback;
            ThrMakeChild(thr, selected, SHEN_NAME4('F', 'S', '1', 'S'), work, 1);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 112, 1, 1);
            break;
        }
        case 106:
            ThrMakeChild(thr, Bkw0PracticeDismissalSequence, SHEN_NAME4('t', 'o', 'p', 'a'), work, 1);
            ThrWaitChildExit(thr, 112, 1, 1);
            break;
        case 112:
            control->dialogueSequence = 0;
            ThrSignalParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Bkw0Work &work = *static_cast<Bkw0Work *>(sequence.event);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            Bkw0Advance(sequence, 100);
            break;
        case 100:
            if (work.finalPractice == 2)
                Bkw0Advance(sequence, 106);
            else if (work.finalPractice == 1) {
                mtwkRequestMotion(scenFindMotionwork(BKW0_BKN), 7943, MotionRegion::LowerBody);
                Bkw0Advance(sequence, 102);
            } else {
                mtwkRequestMotion(scenFindMotionwork(BKW0_BKN), 7941, MotionRegion::LowerBody);
                Bkw0Advance(sequence, 105);
            }
            break;
        case 101:
            Bkw0ResetReflectors();
            Bkw0Wait(sequence, 2, 112, 2);
            break;
        case 102:
            Bkw0AdviceLine(sequence, "0068C027");
            break;
        case 103:
            Bkw0AdviceLine(sequence, "0068A006");
            break;
        case 104:
            Bkw0Advance(sequence, 112);
            break;
        case 105: {
            const Bkw0AdviceSelection selected = Bkw0SelectAdvice(sequence);
            Bkw0Child(sequence, selected.callback, BKW0_SELECTED_ADVICE, 1);
            sequence.resultSlot = 1;
            Bkw0Wait(sequence, 8, 112);
            break;
        }
        case 106:
            Bkw0Child(sequence, Bkw0PracticeDismissalSequence, BKW0_DISMISSAL, 1);
            sequence.waitChildIndex = 1;
            Bkw0Wait(sequence, 10, 112);
            break;
        case 112:
            work.dialogueSequence = nullptr;
            Bkw0Complete(sequence);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
int Bkw0PracticeNullsub(Thr *thr, int practice) {
    return 0;
}
int Bkw0QueueFightAdvice(void) {
    if (!bkw0AdviceIssued) {
        FTBL.QueueFightAdviceControl(15);
        bkw0AdviceIssued = 1;
    }
    return bkw0AdviceIssued;
}
#else
void Bkw0PracticeDismissalSequence(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Bkw0Work &work = *static_cast<Bkw0Work *>(sequence.event);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            Bkw0Advance(sequence, 100);
            break;
        case 100:
            Bkw0ArrangeDismissal(work);
            Bkw0Advance(sequence, 101);
            break;
        case 101:
            Bkw0AdviceLine(sequence, "0068C033");
            break;
        case 102:
            Bkw0AdviceLine(sequence, "0068C034");
            break;
        case 103:
            Bkw0AdviceLine(sequence, "0068A013");
            break;
        case 104:
            Bkw0Advance(sequence, 105);
            break;
        case 105:
            Bkw0Wait(sequence, 2, 106, 90);
            break;
        case 106:
            SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            spmFadeOut();
            Bkw0Wait(sequence, 2, 107, 30);
            break;
        case 107:
            work.dialogueSequence = nullptr;
            RetireCompiledSequenceLinks(&sequence);
            HLib::DestroyCurrentTask();
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
}
void Bkw0PracticeExitSequence(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Bkw0Work &work = *static_cast<Bkw0Work *>(sequence.event);
    const std::int32_t retry = Bkw0SequenceValue<std::int32_t>(sequence, 0x140), finish = Bkw0SequenceValue<std::int32_t>(sequence, 0x150);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            Bkw0Advance(sequence, 100);
            break;
        case 100:
            if (work.practiceExpired || work.repeatedThrows >= 10) {
                Bkw0SequenceValue(sequence, 0x88, finish);
                sequence.reserved1a0 = 1;
                Bkw0Advance(sequence, 101);
            } else if (work.practiceWarning)
                Bkw0Advance(sequence, 109);
            else {
                Bkw0SequenceValue(sequence, 0x88, retry);
                sequence.reserved1a0 = 1;
                Bkw0Advance(sequence, 129);
            }
            break;
        case 101:
            Bkw0ArrangeDismissal(work);
            Bkw0Advance(sequence, 105);
            break;
        case 103:
            Bkw0Wait(sequence, 2, 104, 90);
            break;
        case 104:
            SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            spmFadeOut();
            Bkw0Wait(sequence, 2, 129, 30);
            break;
        case 105:
            Bkw0AdviceLine(sequence, "0068C033");
            break;
        case 106:
            Bkw0AdviceLine(sequence, "0068C034");
            break;
        case 107:
            Bkw0AdviceLine(sequence, "0068A013");
            break;
        case 108:
            Bkw0Advance(sequence, 103);
            break;
        case 129:
            Bkw0Complete(sequence, true);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
}
#endif
void Bkw0ThrowOutcomeSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *thr = data;
    register int success __asm__("r13") = ThrGetUser(thr, 2);
    int finish = ThrGetUser(thr, 3), retry = ThrGetUser(thr, 4);
    Bkw0Work *work = ThrGetWork(thr);
    register TrainingStats *control __asm__("r12") = &work->control;
    int fresh;
    const char *voice;
    void *(*playDialogue)(const char *);
    SHENMUE_EVENT_OPAQUE(success);
    SHENMUE_EVENT_OPAQUE(control);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrChangeSeq(thr, 103, 1);
            break;
        case 101:
        case 102:
            break;
        case 103:
            if (work->currentResult.detail & 16)
                work->throwDirection = 0;
            else if (work->currentResult.detail & 32)
                work->throwDirection = 1;
            else if (work->currentResult.detail & 64)
                work->throwDirection = 2;
            else if (work->currentResult.detail & 128)
                work->throwDirection = 3;
            if (work->throwDirections[work->throwDirection]) {
                ++work->repeatedThrows;
                fresh = 0;
            } else {
                work->throwDirections[work->throwDirection] = 1;
                ++work->differentThrows;
                fresh = 1;
            }
            if (work->repeatedThrows == 5)
                Bkw0QueueFightAdvice();
            else if (!fresh && control->elapsed > 900)
                Bkw0QueueFightAdvice();
            if (work->repeatedThrows >= 10) {
                do {
                    ThrSetReturnValue(thr, finish);
                    ThrMakeChild(thr, Bkw0PracticeDismissalSequence, SHEN_NAME4('t', 'o', 'p', 'a'), work, 1);
                    ThrWaitChildExit(thr, 160, 1, 1);
                } while (0);
            } else if (work->differentThrows >= 3) {
                Bkw0ClearThrowTracking(work);
                work->finalPractice = 1;
                ThrSetReturnValue(thr, success);
                FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_BKN), 7943, 0);
                ThrChangeSeq(thr, 111, 1);
            } else if (fresh) {
                TrainingSetLookCamera((TrainingWork *)work, 9060, BKW0_BASE);
                FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_BKN), 7940, 0);
                ThrSetReturnValue(thr, retry);
                ThrChangeSeq(thr, 104, 1);
            } else {
                TrainingSetLookCamera((TrainingWork *)work, 9060, BKW0_BASE);
                FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_BKN), 7942, 0);
                ThrSetReturnValue(thr, retry);
                ThrChangeSeq(thr, 107, 1);
            }
            break;
        case 104:
            playDialogue = FTBL.EV_PlayDialogue;
            voice = "0068C024";
            goto dialogue;
        case 107:
            playDialogue = FTBL.EV_PlayDialogue;
            voice = "0068C025";
            goto dialogue;
        case 108:
            playDialogue = FTBL.EV_PlayDialogue;
            voice = "0068C026";
            goto dialogue;
        case 111:
            playDialogue = FTBL.EV_PlayDialogue;
            voice = "0068C027";
            goto dialogue;
        case 105:
        case 109:
        case 112:
            playDialogue = FTBL.EV_PlayDialogue;
            voice = "0068A006";
        dialogue:
            playDialogue(voice);
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 106:
        case 110:
        case 113:
            ThrChangeSeq(thr, 144, 1);
            break;
        case 144:
            Bkw0ResetReflectors();
            ThrWaitFrames(thr, 160, 1, 2);
            break;
        case 160:
            ThrReturnToParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Bkw0Work &work = *static_cast<Bkw0Work *>(sequence.event);
    const std::int32_t success = Bkw0SequenceValue<std::int32_t>(sequence, 0x148), finish = Bkw0SequenceValue<std::int32_t>(sequence, 0x150);
    const std::int32_t retry = Bkw0SequenceValue<std::int32_t>(sequence, 0x158);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            Bkw0Advance(sequence, 100);
            break;
        case 100:
            Bkw0Advance(sequence, 103);
            break;
        case 101:
        case 102:
            return;
        case 103: {
            const std::uint8_t flags = std::to_integer<std::uint8_t>(work.fightResults[8]);
            if (flags & 0x10)
                work.throwDirection = 0;
            else if (flags & 0x20)
                work.throwDirection = 1;
            else if (flags & 0x40)
                work.throwDirection = 2;
            else if (flags & 0x80)
                work.throwDirection = 3;
            const bool fresh = !work.throwDirections[work.throwDirection];
            if (fresh) {
                work.throwDirections[work.throwDirection] = 1;
                ++work.differentThrows;
            } else
                ++work.repeatedThrows;
            if ((work.repeatedThrows == 5 || (!fresh && work.elapsed > 900)) && !bkw0AdviceIssued) {
                QueueFightAdviceControl(15);
                bkw0AdviceIssued = 1;
            }
            if (work.repeatedThrows >= 10) {
                Bkw0SequenceValue(sequence, 0x88, finish);
                sequence.reserved1a0 = 1;
                Bkw0Child(sequence, Bkw0PracticeDismissalSequence, BKW0_DISMISSAL, 1);
                sequence.waitChildIndex = 1;
                Bkw0Wait(sequence, 10, 160);
            } else if (work.differentThrows < 3) {
                work.camera = 9060;
                EVS_LoopCamera(9060, BKW0_BASE, BKW0_BASE);
                mtwkRequestMotion(scenFindMotionwork(BKW0_BKN), fresh ? 7940 : 7942, MotionRegion::LowerBody);
                Bkw0SequenceValue(sequence, 0x88, retry);
                sequence.reserved1a0 = 1;
                Bkw0Advance(sequence, fresh ? 104 : 107);
            } else {
                work.differentThrows = 0;
                work.repeatedThrows = 0;
                work.consecutiveThrows = 0;
                work.previousFailure = -1;
                work.throwDirection = 0;
                for (std::uint8_t &direction : work.throwDirections)
                    direction = 0;
                work.finalPractice = 1;
                Bkw0SequenceValue(sequence, 0x88, success);
                sequence.reserved1a0 = 1;
                mtwkRequestMotion(scenFindMotionwork(BKW0_BKN), 7943, MotionRegion::LowerBody);
                Bkw0Advance(sequence, 111);
            }
            break;
        }
        case 104:
            Bkw0AdviceLine(sequence, "0068C024");
            break;
        case 105:
        case 109:
        case 112:
            Bkw0AdviceLine(sequence, "0068A006");
            break;
        case 106:
        case 110:
        case 113:
            Bkw0Advance(sequence, 144);
            break;
        case 107:
            Bkw0AdviceLine(sequence, "0068C025");
            break;
        case 108:
            Bkw0AdviceLine(sequence, "0068C026");
            break;
        case 111:
            Bkw0AdviceLine(sequence, "0068C027");
            break;
        case 144:
            Bkw0ResetReflectors();
            Bkw0Wait(sequence, 2, 160, 2);
            break;
        case 160:
            Bkw0Complete(sequence, true);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
#endif
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
