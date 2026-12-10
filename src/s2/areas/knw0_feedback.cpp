#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_knw0.hpp"
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(KNW0_NATIVE_SELECTION)
static __inline__ int Knw0FeedbackIndex(const TrainingStats *control) {
    return control->resultIndex;
}
static __inline__ int Knw0FeedbackReason(const TrainingStats *control) {
    return control->result;
}
KnmnFeedbackSelection *Knw0SelectFeedback(Thr *thr, KnmnFeedbackSelection *selection) {
    Knw0Work *work = ThrGetWork(thr);
    TrainingResult *result = &work->results[Knw0FeedbackIndex(&work->control)];
    HLibTaskCallback callback;
    switch (Knw0FeedbackReason(&work->control)) {
    case 20:
        callback = Knw0IdleAdvice;
        break;
    case 17:
        callback = Knw0TensePalmsAndLegs;
        break;
    case 16:
        callback = Knw0CombinedSlow;
        break;
    default:
        if (result->steps == 1) {
            switch (result->error) {
            case 1:
                callback = Knw0NeedlessMotion;
                break;
            case 2:
                callback = Knw0UnnecessaryMove;
                break;
            case 3:
                callback = Knw0HandsForce;
                break;
            case 4:
                callback = Knw0LegsForce;
                break;
            case 7:
                callback = Knw0StepForward;
                break;
            case 9:
                callback = Knw0ExcessLegForce;
                break;
            case 11:
                callback = Knw0MovingNeedlessly;
                break;
            case 10:
                callback = Knw0ExcessForce;
                break;
            case 15:
                if (work->currentResult.detail == 3) {
                    if ((unsigned char)work->currentResult.timing < 4)
                        callback = Knw0CombinedSlowTiming;
                    else
                        callback = Knw0CombinedVerySlow;
                } else if (work->currentResult.detail & 1) {
                    if ((unsigned char)work->currentResult.timing < 4)
                        callback = Knw0HandsSlow;
                    else
                        callback = Knw0HandsVerySlow;
                } else if (work->currentResult.detail & 2) {
                    if ((unsigned char)work->currentResult.timing < 4)
                        callback = Knw0LegsSlow;
                    else
                        callback = Knw0LegsVerySlow;
                } else
                    callback = Knw0StepForward;
                break;
            default:
                callback = Knw0Unclassified;
                FTBL.DebugLogToFileRemoved("cause err : %d/n", work->currentResult.error);
                break;
            }
        } else {
            callback = Knw0UnclassifiedThunk;
            FTBL.DebugLogToFileRemoved("cause err : %d : ３つめの動作はないはず/n", work->currentResult.error);
        }
        break;
    }
    if (!callback) {
        callback = Knw0Unclassified;
        FTBL.DebugLogToFileRemoved("!! cause err : %d/n", work->currentResult.error);
    }
    selection->callback = callback;
    selection->argument = 0;
    return selection;
}

void Knw0Feedback(void *data) {
    Thr *thr = data;
    Knw0Work *work = ThrGetWork(thr);
    TrainingStats *control = &work->control;
    KnmnFeedbackSelection selection;
    HLibTaskCallback callback;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            if (!knw0AdviceShown && (control->repetitions > 14 || control->elapsed > 1799)) {
                knw0AdviceShown = 1;
                FTBL.QueueFightAdviceControl(16);
            }
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            Knw0SelectFeedback(thr, &selection);
            callback = selection.callback;
            ThrMakeChild(thr, callback, SHEN_NAME4('F', 'S', '1', 'S'), work, 1);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 101, 1, 1);
            break;
        case 101:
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
}

#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(KNW0_NATIVE_FEEDBACK)
static __inline__ void Knw0SpeakFeedback(Thr *thr, const char *voice) {
    FTBL.EV_PlayDialogue(voice);
    ThrWaitConversation(thr, 0xffff, 1, 60);
}
void Knw0AlignTeacher(void) {
    Vector3 target;
    FTBL.GetCharaPosition(KNW0_RYO, 5, &target, 0x40000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KNW0_KNK), &target, 0);
}

void Knw0FeedbackOpening(void *data) {
    Knw0Work *work = ThrGetWork(data);
    switch (work->greeting) {
    case 0:
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KNW0_KNK), 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KNW0_KNK), 0x1905, 0);
        break;
    case 1:
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KNW0_KNK), 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KNW0_KNK), 0x1904, 0);
        break;
    case 2:
        if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KNW0_KNK), 65, 1, 0)) {
            Knw0AlignTeacher();
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KNW0_KNK), 0x1902, 0);
        }
        break;
    }
    ++work->greeting;
    if (work->greeting > 2)
        work->greeting = 0;
}

void Knw0FeedbackClosing(void *unused) {
    if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KNW0_KNK), 65, 1, 0)) {
        Knw0AlignTeacher();
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KNW0_KNK), 0x1902, 0);
    }
}

void Knw0IdleAdvice(void *data) {
    Thr *thr = data;
    int random;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            random = (int)TrainingRandom(3);
            switch (random) {
            case 0:
                Knw0SpeakFeedback(thr, "0069B028");
                break;
            case 1:
                Knw0SpeakFeedback(thr, "0069B029");
                break;
            default:
                Knw0SpeakFeedback(thr, "0069B030");
                break;
            }
            break;
        case 101:
            random = (int)TrainingRandom(3);
            switch (random) {
            case 0:
                Knw0SpeakFeedback(thr, "0069B031");
                break;
            case 1:
                Knw0SpeakFeedback(thr, "0069B032");
                break;
            default:
                Knw0SpeakFeedback(thr, "0069B033");
                break;
            }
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
}

void Knw0TensePalmsAndLegs(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B020");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0CombinedSlow(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B055");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0NeedlessMotion(void *data) {
    Thr *thr = data;
    int random;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            random = (int)TrainingRandom(2);
            if (random == 0)
                Knw0SpeakFeedback(thr, "0069B057");
            else
                Knw0SpeakFeedback(thr, "0069B058");
            break;
        case 101:
            Knw0SpeakFeedback(thr, "0069B059");
            break;
        case 102:
            Knw0FeedbackClosing(thr);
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

void Knw0StepForward(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100: {
            int random;
            random = (int)TrainingRandom(2);
            if (random == 0) {
                Knw0SpeakFeedback(thr, "0069B034");
            } else {
                Knw0SpeakFeedback(thr, "0069B035");
            }
            break;
        }
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0UnnecessaryMove(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B023");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0AdviceB024(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B024");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0ExcessLegForce(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B025");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0MovingNeedlessly(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B027");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0ExcessForce(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B026");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0Unclassified(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B028");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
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

void Knw0HandsForce(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100: {
            int random;
            random = (int)TrainingRandom(3);
            switch (random) {
            case 0:
                Knw0SpeakFeedback(thr, "0069B020");
                break;
            case 1:
                Knw0SpeakFeedback(thr, "0069B040");
                break;
            default:
                Knw0SpeakFeedback(thr, "0069B040");
                break;
            }
            break;
        }
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0LegsForce(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100: {
            int random;
            random = (int)TrainingRandom(3);
            switch (random) {
            case 0:
                Knw0SpeakFeedback(thr, "0069B020");
                break;
            case 1:
                Knw0SpeakFeedback(thr, "0069B045");
                break;
            default:
                Knw0SpeakFeedback(thr, "0069B045");
                break;
            }
            break;
        }
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0AdviceB050(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B050");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0HandsSlow(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B043");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0HandsVerySlow(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B044");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0AdviceB041(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B041");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0AdviceB042(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B042");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0LegsSlow(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B048");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0LegsVerySlow(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B049");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0AdviceB046(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B046");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0AdviceB047(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B047");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0CombinedSlowTiming(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B055");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0CombinedVerySlow(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            Knw0FeedbackOpening(thr);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0069B056");
            ThrWaitConversation(thr, 0xffff, 1, 60);
            break;
        case 101:
            Knw0FeedbackClosing(thr);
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

void Knw0UnclassifiedThunk(void *data) {
    Knw0Unclassified(data);
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_knw0.hpp"
#include "s2/advice.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/motion_work.hpp"
namespace shenmue::s2::areas {
extern std::int32_t knw0AdviceShown;
namespace {

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0FeedbackOpening(CompiledSequenceWork &sequence) {
    Knw0Work &work = *static_cast<Knw0Work *>(sequence.event);
    switch (work.gesture) {
    case 0:
        mtwkUpdateWithPosition(scenFindMotionwork(KNW0_KNK), nullptr, 0);
        mtwkRequestMotion(scenFindMotionwork(KNW0_KNK), 0x1905, MotionRegion::LowerBody);
        break;
    case 1:
        mtwkUpdateWithPosition(scenFindMotionwork(KNW0_KNK), nullptr, 0);
        mtwkRequestMotion(scenFindMotionwork(KNW0_KNK), 0x1904, MotionRegion::LowerBody);
        break;
    case 2:
        if (mtwkSetRegionFlag(scenFindMotionwork(KNW0_KNK), 65, 1, MotionRegion::LowerBody)) {
            Vector3 target;
            EV_GetCharaPosition(KNW0_RYO, 5, &target, EventTransformFlags::World);
            mtwkUpdateWithPosition(scenFindMotionwork(KNW0_KNK), &target, 0);
            mtwkRequestMotion(scenFindMotionwork(KNW0_KNK), 0x1902, MotionRegion::LowerBody);
        }
        break;
    default:
        break;
    }
    ++work.gesture;
    if (work.gesture > 2)
        work.gesture = 0;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0FeedbackClosing() {
    if (mtwkSetRegionFlag(scenFindMotionwork(KNW0_KNK), 65, 1, MotionRegion::LowerBody)) {
        Vector3 target;
        EV_GetCharaPosition(KNW0_RYO, 5, &target, EventTransformFlags::World);
        mtwkUpdateWithPosition(scenFindMotionwork(KNW0_KNK), &target, 0);
        mtwkRequestMotion(scenFindMotionwork(KNW0_KNK), 0x1902, MotionRegion::LowerBody);
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0FeedbackLine(void *data, const char *first, const char *alternate, bool gesture, std::int32_t bound, const char *second = nullptr) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        if (!sequence.mode) {
            if (gesture)
                Knw0FeedbackOpening(sequence);
            Knw0Advance(sequence, 100);
        } else if (sequence.mode == 100) {
            const char *line = first;
            if (alternate && static_cast<std::int32_t>(GetRandomNumberInRange(static_cast<float>(bound))) != 0)
                line = alternate;
            EV_PlayDialogue(line);
            Knw0Wait(sequence, 4, 101, 60);
        } else if (sequence.mode == 101 && second) {
            EV_PlayDialogue(second);
            Knw0Wait(sequence, 4, 102, 60);
        } else if (sequence.mode == (second ? 102 : 101)) {
            if (gesture)
                Knw0FeedbackClosing();
            Knw0Complete(sequence);
            return;
        } else
            UpdateCompiledSequenceWait(&sequence);
    } while (sequence.continueLoop);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0NeedlessMotion(void *data) {
    Knw0FeedbackLine(data, "0069B057", "0069B058", true, 2, "0069B059");
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0StepForward(void *data) {
    Knw0FeedbackLine(data, "0069B034", "0069B035", true, 2);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0UnnecessaryMove(void *data) {
    Knw0FeedbackLine(data, "0069B023", nullptr, true, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0HandsForce(void *data) {
    Knw0FeedbackLine(data, "0069B020", "0069B040", true, 3);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0LegsForce(void *data) {
    Knw0FeedbackLine(data, "0069B020", "0069B045", true, 3);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0ExcessLegForce(void *data) {
    Knw0FeedbackLine(data, "0069B025", nullptr, true, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0MovingNeedlessly(void *data) {
    Knw0FeedbackLine(data, "0069B027", nullptr, true, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0ExcessForce(void *data) {
    Knw0FeedbackLine(data, "0069B026", nullptr, true, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0CombinedSlow(void *data) {
    Knw0FeedbackLine(data, "0069B055", nullptr, true, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0CombinedVerySlow(void *data) {
    Knw0FeedbackLine(data, "0069B056", nullptr, true, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0HandsSlow(void *data) {
    Knw0FeedbackLine(data, "0069B043", nullptr, true, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0HandsVerySlow(void *data) {
    Knw0FeedbackLine(data, "0069B044", nullptr, true, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0LegsSlow(void *data) {
    Knw0FeedbackLine(data, "0069B048", nullptr, true, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0LegsVerySlow(void *data) {
    Knw0FeedbackLine(data, "0069B049", nullptr, true, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0Unclassified(void *data) {
    Knw0FeedbackLine(data, "0069B028", nullptr, false, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0UnclassifiedThunk(void *data) {
    Knw0Unclassified(data);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0TensePalmsAndLegs(void *data) {
    Knw0FeedbackLine(data, "0069B020", nullptr, true, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0IdleAdvice(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        if (!sequence.mode)
            Knw0Advance(sequence, 100);
        else if (sequence.mode == 100 || sequence.mode == 101) {
            const std::int32_t random = static_cast<std::int32_t>(GetRandomNumberInRange(3));
            const char *line = sequence.mode == 100 ? (random == 0        ? "0069B028" :
                                                              random == 1 ? "0069B029" :
                                                                            "0069B030") :
                                                      (random == 0        ? "0069B031" :
                                                              random == 1 ? "0069B032" :
                                                                            "0069B033");
            EV_PlayDialogue(line);
            Knw0Wait(sequence, 4, static_cast<std::uint16_t>(sequence.mode + 1), 60);
        } else if (sequence.mode == 102) {
            Knw0Complete(sequence);
            return;
        } else
            UpdateCompiledSequenceWait(&sequence);
    } while (sequence.continueLoop);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
HLib::TaskCallback Knw0SelectFeedback(Knw0Work &work) {
    if (work.result == 16)
        return Knw0CombinedSlow;
    if (work.result == 17)
        return Knw0TensePalmsAndLegs;
    if (work.result == 20)
        return Knw0IdleAdvice;
    const Knw0MoveResult &result = work.results[work.resultIndex + 1];
    if (result.steps != 1)
        return Knw0UnclassifiedThunk;
    switch (result.error) {
    case 1:
        return Knw0NeedlessMotion;
    case 2:
        return Knw0UnnecessaryMove;
    case 3:
        return Knw0HandsForce;
    case 4:
        return Knw0LegsForce;
    case 7:
        return Knw0StepForward;
    case 9:
        return Knw0ExcessLegForce;
    case 10:
        return Knw0ExcessForce;
    case 11:
        return Knw0MovingNeedlessly;
    case 15:
        if (work.results[0].detail == 3)
            return static_cast<std::uint8_t>(work.results[0].timing) < 4 ? Knw0CombinedSlow : Knw0CombinedVerySlow;
        if (work.results[0].detail & 1)
            return static_cast<std::uint8_t>(work.results[0].timing) < 4 ? Knw0HandsSlow : Knw0HandsVerySlow;
        if (work.results[0].detail & 2)
            return static_cast<std::uint8_t>(work.results[0].timing) < 4 ? Knw0LegsSlow : Knw0LegsVerySlow;
        return Knw0StepForward;
    default:
        return Knw0Unclassified;
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0Feedback(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Knw0Work &work = *static_cast<Knw0Work *>(sequence.event);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            if (!knw0AdviceShown && (work.repetitions >= 15 || work.elapsed >= 1800)) {
                knw0AdviceShown = 1;
                QueueFightAdviceControl(16);
            }
            Knw0Advance(sequence, 100);
            break;
        case 100:
            Knw0Child(sequence, Knw0SelectFeedback(work), SHEN_NAME(FS1S), 1);
            sequence.resultSlot = 1;
            Knw0Wait(sequence, 8, 101);
            break;
        case 101:
            work.dialogueSequence = nullptr;
            Knw0Complete(sequence);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2::areas

#endif
