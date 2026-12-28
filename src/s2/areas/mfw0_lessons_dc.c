#include "mfw0_event_dc.h"
#include "training_dialogue_dc.h"

void Mfw0StartTrainingSequence(void *data) {
    HLibTaskCallback initialize;
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    KnmnPracticeControl *control = &work->control;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            control->firstFailures[0] = 0;
            control->firstFailures[1] = 0;
            control->firstFailures[2] = 0;
            ((TrainingWork *)work)->retained61e[0] = 0;
            ((TrainingWork *)work)->retained61e[1] = 0;
            ((TrainingWork *)work)->retained61e[2] = 0;
            ((TrainingWork *)work)->retained61e[3] = 0;
            ((TrainingWork *)work)->retained61e[4] = 0;
            ((TrainingWork *)work)->retained61e[5] = 0;
            ((TrainingWork *)work)->retained61e[6] = 0;
            work->learnedMove = 0;
            SHENMUE_EVENT_OPAQUE(control);
            control->restCount = 0;
            control->elapsed = 0;
            control->conversationActive = 0;
            control->retained5a0 = 0;
            control->demonstrationCamera = 0;
            TrainingClearFailures((TrainingWork *)work);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
            initialize = Mfw0InitializeActorsSequence;
            SHENMUE_EVENT_USE(initialize);
            ThrMakeChild(thr, initialize, SHEN_NAME4('I', 'W', 'D', 'E'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 105, 1, 0);
            break;
        case 101:
            ThrWaitFade(thr, 102, 1);
            break;
        case 102:
            ThrWaitEventCamera(thr, 103, 1);
            break;
        case 103:
            TrainingSetCamera((TrainingWork *)work, 102);
            ThrWaitEventCamera(thr, 104, 1);
            break;
        case 104:
            ThrWaitFrames(thr, 105, 1, 20);
            break;
        case 105:
            TrainingSetCamera((TrainingWork *)work, 103);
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

void Mfw0IntroductionSequence(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            Mfw0PrepareTrainingCharacters(work);
            Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '0'));
            ThrWaitAuthor(thr, 101, 0);
            break;
        case 101:
            Mfw0RestoreTrainingCharacters();
            TrainingSetCamera((TrainingWork *)work, 9001);
            FTBL.EV_AT_SetPos(MFW0_RYO, 0x78000000, &mfw0SavedRyoPosition);
            SetTrainingCharacterYaw(MFW0_RYO, mfw0SavedRyoYaw);
            FTBL.EV_AT_SetPos(MFW0_TKR, 0x78000000, &mfw0SavedTeacherPosition);
            SetTrainingCharacterYaw(MFW0_TKR, mfw0SavedTeacherYaw);
            ClearTrainingMotionFlag(MFW0_RYO);
            ClearTrainingMotionFlag(MFW0_TKR);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 0x1382, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 0xf003, 0);
            ThrChangeSeq(thr, 119, 1);
            break;
        case 119:
            TrainingQueueLookCamera(thr, 3, 9070, MFW0_RYO);
            TrainingSpeak(-1, 62, 60, -1, 450);
            ThrWaitSpeakChoice(thr, 120, 1);
            break;
        case 120:
            ThrKillChild(thr, SHEN_NAME4('T', 'O', 'T', 'U'), 1);
            TrainingKillLookCamera(thr, 3);
            ThrSetReturnValue(thr, ThrGetSpeakChoice(thr));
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

void Mfw0FirstLessonSequence(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            Mfw0PrepareTrainingCharacters(work);
            Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '6'));
            ThrWaitAuthor(thr, 101, 0);
            break;
        case 101:
            Mfw0RestoreTrainingCharacters();
            ThrWaitFrames(thr, 107, 1, 2);
            break;
        case 107:
            *((signed char *)work + 0x64) = -1;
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

void Mfw0SecondLessonSequence(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            Mfw0PrepareTrainingCharacters(work);
            Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '1'));
            ThrWaitAuthor(thr, 101, 0);
            break;
        case 101:
            Mfw0RestoreTrainingCharacters();
            ThrWaitFrames(thr, 106, 1, 2);
            break;
        case 106:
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

void Mfw0FinalLessonSequence(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            Mfw0PrepareTrainingCharacters(work);
            Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', 'B'));
            ThrWaitAuthor(thr, 101, 0);
            break;
        case 101:
            Mfw0RestoreTrainingCharacters();
            ThrWaitFrames(thr, 106, 1, 2);
            break;
        case 106:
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

void Mfw0ThirdLessonSequence(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
        case 101:
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0FourthLessonSequence(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
        case 101:
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0FifthLessonSequence(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
        case 101:
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0FinishTrainingSequence(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.SetScreenFilmFade(32, 0, 0, 0, 0, 255, 0, 0, 0);
#endif
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_RYO), (Vector3 *)0, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_TKR), (Vector3 *)0, 0);
            FTBL.ProcessAicaCommand(0xaa0, 30);
            FTBL.spmFadeOut(0);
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

void Mfw0AwardMoveSequence(void *data) {
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    int learnedMove;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrWaitFade(thr, 101, 1);
            break;
        case 101:
            learnedMove = work->learnedMove;
            if (learnedMove != -1) {
                if (learnedMove == 1) {
                    FTBL.SetMoveLearningEntry(0, 1, 20, 12);
                    FTBL.SetNewEwzoTypeForMoveLearned(0, 1, 20);
                } else if (work->learnedMove == 0) {
                    FTBL.SetMoveLearningEntry(0, 1, 20, 1);
                    FTBL.SetNewEwzoTypeForMoveLearned(2, 1, 20);
                }
                work->resultFrames = 150;
                ThrChangeSeq(thr, 102, 1);
            } else {
                ThrChangeSeq(thr, 103, 1);
            }
            break;
        case 102: {
            short *resultFrames = &work->resultFrames;
            --*resultFrames;
            if (FTBL.GetCurrentControlInput(1) == 0x200 || *resultFrames == 0) {
                FTBL.SetNewEwzoTypeForMoveLearned(1, 0, 0);
                ThrChangeSeq(thr, 103, 1);
            }
            break;
        }
        case 103:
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

void Mfw0NoAttemptFeedback(void *data) {
    Thr *thr = data;
    int selected;

    ThrResetLoopCount(thr);

    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0: {

            ThrChangeSeq(thr, 100, 1);
            break;
        }
        case 100:
            selected = (int)TrainingRandom(3.0f);
            switch (selected) {
            case 0:
                FTBL.EV_PlayDialogue("0050B023");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            case 1:
                FTBL.EV_PlayDialogue("0050B024");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            default:
                FTBL.EV_PlayDialogue("0050B025");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            }
            break;
        case 101:
            selected = (int)TrainingRandom(3.0f);
            switch (selected) {
            case 0:
                FTBL.EV_PlayDialogue("0050B026");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            case 1:
                FTBL.EV_PlayDialogue("0050B027");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            default:
                FTBL.EV_PlayDialogue("0050B028");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0SimultaneousFeedback(void *data) {
    Thr *thr = data;
    int selected;
    const char *voice;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            selected = (int)TrainingRandom(3.0f);
            switch (selected) {
            case 0:
                voice = "0050B093";
                break;
            case 1:
                voice = "0050B094";
                break;
            default:
                voice = "0050B095";
                break;
            }
            FTBL.EV_PlayDialogue(voice);
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0SlowFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TRAINING_PLAY_CHOICE("0050B081", "0050B082");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 101:
            TRAINING_PLAY_CHOICE("0050B083", "0050B084");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0VerySlowFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TRAINING_PLAY_CHOICE("0050B085", "0050B086");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 101:
            TRAINING_PLAY_CHOICE("0050B084", "0050B087");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0BodyFeedback(void *data) {
    Thr *thr = data;
    const char *voice;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            voice = "0050B049";
            FTBL.EV_PlayDialogue(voice);
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 101:
            voice = "0050B050";
            FTBL.EV_PlayDialogue(voice);
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0StepDemonstrationFeedback(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    Thr *child;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            TrainingSetLookCamera((TrainingWork *)work, 9016, SHEN_NAME4('B', 'O', 'X', '_'));
            child = ThrMakeChild(thr, TrainingTurnSequence, SHEN_NAME4('T', 'U', 'R', 'N'), work, 1);
            ThrSetUser(child, 0, MFW0_RYO);
            ThrSetUser(child, 1, MFW0_TKR);
            ThrSetUserName(child, 2, 15);
            ThrSetUserName(child, 3, 10);
            ThrWaitChildExit(thr, 100, 1, 1);
            break;
        case 100:
            TrainingSubtractCharacterYaw(MFW0_TKR, 20206);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 5000, 0);
            FTBL.SetMotionLayerFrameRange(FTBL.scenFindMotionwork(MFW0_TKR), -1.0f, 300.0f, -1.0f, 0);
            FTBL.DebugLogToFileRemoved("CURRENT\n");
            Mfw0RestorePlayerPose(1);
            FTBL.EV_PlayDialogue("0050B034");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 101:
            FTBL.EV_PlayDialogue("0050B035");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 102:
            TrainingSetLookCamera((TrainingWork *)work, 9026, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050A011");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 103:
            TrainingSetLookCamera((TrainingWork *)work, 9036, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B036");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 104:
            ThrWaitMotion(thr, 105, 1, MFW0_TKR);
            break;
        case 105:
            ((TrainingWork *)work)->retained61e[0] = 1;
            ThrSignalParent(thr, 1);
            ThrKillTree(thr);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0StepReminderFeedback(void *data) {
    Thr *thr = data;
    int selected;

    ThrResetLoopCount(thr);

    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0: {

            ThrChangeSeq(thr, 100, 1);
            break;
        }
        case 100:
            selected = (int)TrainingRandom(3.0f);
            switch (selected) {
            case 0:
                FTBL.EV_PlayDialogue("0050B037");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            case 1:
                FTBL.EV_PlayDialogue("0050B038");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            default:
                FTBL.EV_PlayDialogue("0050B039");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            }
            break;
        case 101:
            selected = (int)TrainingRandom(3.0f);
            switch (selected) {
            case 0:
                FTBL.EV_PlayDialogue("0050B040");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            case 1:
                FTBL.EV_PlayDialogue("0050B041");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            default:
                FTBL.EV_PlayDialogue("0050B042");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0DoubleStepDemonstrationFeedback(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    Thr *child;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            TrainingSetLookCamera((TrainingWork *)work, 9015, SHEN_NAME4('B', 'O', 'X', '_'));
            child = ThrMakeChild(thr, TrainingTurnSequence, SHEN_NAME4('T', 'U', 'R', 'N'), work, 1);
            ThrSetUser(child, 0, MFW0_RYO);
            ThrSetUser(child, 1, MFW0_TKR);
            ThrSetUserName(child, 2, 15);
            ThrSetUserName(child, 3, 10);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TrainingSubtractCharacterYaw(MFW0_TKR, 19478);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 5000, 0);
            Mfw0RestorePlayerPose(1);
            FTBL.EV_PlayDialogue("0050B043");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 101:
            FTBL.EV_PlayDialogue("0050B044");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 102:
            TrainingSetLookCamera((TrainingWork *)work, 9025, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050A012");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 103:
            TrainingSetLookCamera((TrainingWork *)work, 9035, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B045");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 104:
            ((TrainingWork *)work)->retained61e[3] = 1;
            ThrSignalParent(thr, 1);
            ThrKillTree(thr);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0DoubleStepReminderFeedback(void *data) {
    Thr *thr = data;
    int selected;

    ThrResetLoopCount(thr);

    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0: {

            ThrChangeSeq(thr, 100, 1);
            break;
        }
        case 100:
            selected = (int)TrainingRandom(3.0f);
            switch (selected) {
            case 0:
                FTBL.EV_PlayDialogue("0050B046");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            case 1:
                FTBL.EV_PlayDialogue("0050B047");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            default:
                FTBL.EV_PlayDialogue("0050B048");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            }
            break;
        case 101:
            selected = (int)TrainingRandom(3.0f);
            switch (selected) {
            case 0:
                FTBL.EV_PlayDialogue("0050B040");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            case 1:
                FTBL.EV_PlayDialogue("0050B041");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
                break;
            default:
                FTBL.EV_PlayDialogue("0050B042");
                ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0StepNoAttemptFeedback(void *data) {
    Mfw0NoAttemptFeedback(data);
}

void Mfw0StepSimultaneousFeedback(void *data) {
    Mfw0SimultaneousFeedback(data);
}

void Mfw0StepSlowFeedback(void *data) {
    Mfw0SlowFeedback(data);
}

void Mfw0UnnecessaryFeedback(void *data) {
    Thr *thr = data;
    int selected;
    const char *voice;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            selected = (int)TrainingRandom(3.0f);
            switch (selected) {
            case 0:
                voice = "0050B090";
                break;
            case 1:
                voice = "0050B091";
                break;
            default:
                voice = "0050B092";
                break;
            }
            FTBL.EV_PlayDialogue(voice);
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0ForgotDoubleFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TRAINING_PLAY_CHOICE("0050B088", "0050B089");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0UnnecessaryMovementFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0050B018");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0HandForceFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0050B019");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0LegForceFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0050B020");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0MovesFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0050B022");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0ForceFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_PlayDialogue("0050B021");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0FailureFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TRAINING_PLAY_CHOICE("0050B060", "0050B061");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 101:
            TRAINING_PLAY_CHOICE("0050B062", "0050B063");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0StepTwiceFeedback(void *data) {
    Thr *thr = data;
    int selected;
    const char *voice;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            selected = (int)TrainingRandom(3.0f);
            switch (selected) {
            case 0:
                voice = "0050B054";
                break;
            case 1:
                voice = "0050B055";
                break;
            default:
                voice = "0050B056";
                break;
            }
            FTBL.EV_PlayDialogue(voice);
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0ForgotRepeatFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TRAINING_PLAY_CHOICE("0050B088", "0050B089");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0PunchDemonstrationFeedback(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    Thr *child;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            TrainingSetLookCamera((TrainingWork *)work, 9015, SHEN_NAME4('B', 'O', 'X', '_'));
            child = ThrMakeChild(thr, TrainingTurnSequence, SHEN_NAME4('T', 'U', 'R', 'N'), work, 1);
            ThrSetUser(child, 0, MFW0_RYO);
            ThrSetUser(child, 1, MFW0_TKR);
            ThrSetUserName(child, 2, 15);
            ThrSetUserName(child, 3, 10);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TrainingSubtractCharacterYaw(MFW0_TKR, 20753);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 5000, 0);
            Mfw0RestorePlayerPose(1);
            FTBL.EV_PlayDialogue("0050B057");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 101:
            FTBL.EV_PlayDialogue("0050B058");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 102:
            TrainingSetLookCamera((TrainingWork *)work, 9025, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050A013");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 103:
            TrainingSetLookCamera((TrainingWork *)work, 9035, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B059");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 104:
            ((TrainingWork *)work)->retained61e[4] = 1;
            ThrSignalParent(thr, 1);
            ThrKillTree(thr);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0PunchReminderFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TRAINING_PLAY_CHOICE("0050B060", "0050B061");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 101:
            TRAINING_PLAY_CHOICE("0050B062", "0050B063");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0PunchLegForceFeedback(void *data) {
    Mfw0LegForceFeedback(data);
}

void Mfw0PunchMovesFeedback(void *data) {
    Mfw0MovesFeedback(data);
}

void Mfw0PunchForceFeedback(void *data) {
    Mfw0ForceFeedback(data);
}

void Mfw0LateDemonstrationFeedback(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    Thr *child;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            TrainingSetLookCamera((TrainingWork *)work, 9017, SHEN_NAME4('B', 'O', 'X', '_'));
            child = ThrMakeChild(thr, TrainingTurnSequence, SHEN_NAME4('T', 'U', 'R', 'N'), work, 1);
            ThrSetUser(child, 0, MFW0_RYO);
            ThrSetUser(child, 1, MFW0_TKR);
            ThrSetUserName(child, 2, 15);
            ThrSetUserName(child, 3, 10);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TrainingSubtractCharacterYaw(MFW0_TKR, 20753);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 5000, 0);
            Mfw0RestorePlayerPose(1);
            FTBL.EV_PlayDialogue("0050B073");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 101:
            FTBL.EV_PlayDialogue("0050B074");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 102:
            TrainingSetLookCamera((TrainingWork *)work, 9027, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050A016");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 103:
            TrainingSetLookCamera((TrainingWork *)work, 9037, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B075");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 104:
            ((TrainingWork *)work)->retained61e[5] = 1;
            ThrSignalParent(thr, 1);
            ThrKillTree(thr);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0LateRepeatFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TRAINING_PLAY_CHOICE("0050B076", "0050B077");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0VeryLateDemonstrationFeedback(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    Thr *child;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            TrainingSetLookCamera((TrainingWork *)work, 9017, SHEN_NAME4('B', 'O', 'X', '_'));
            child = ThrMakeChild(thr, TrainingTurnSequence, SHEN_NAME4('T', 'U', 'R', 'N'), work, 1);
            ThrSetUser(child, 0, MFW0_RYO);
            ThrSetUser(child, 1, MFW0_TKR);
            ThrSetUserName(child, 2, 15);
            ThrSetUserName(child, 3, 10);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TrainingSubtractCharacterYaw(MFW0_TKR, 20753);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 5000, 0);
            Mfw0RestorePlayerPose(1);
            FTBL.EV_PlayDialogue("0050B078");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 101:
            FTBL.EV_PlayDialogue("0050B070");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 102:
            TrainingSetLookCamera((TrainingWork *)work, 9027, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050A015");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 103:
            ((TrainingWork *)work)->retained61e[6] = 1;
            ThrSignalParent(thr, 1);
            ThrKillTree(thr);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0VeryLateRepeatFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TRAINING_PLAY_CHOICE("0050B079", "0050B080");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0EarlyDemonstrationFeedback(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    Thr *child;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            TrainingSetLookCamera((TrainingWork *)work, 9015, SHEN_NAME4('B', 'O', 'X', '_'));
            child = ThrMakeChild(thr, TrainingTurnSequence, SHEN_NAME4('T', 'U', 'R', 'N'), work, 1);
            ThrSetUser(child, 0, MFW0_RYO);
            ThrSetUser(child, 1, MFW0_TKR);
            ThrSetUserName(child, 2, 15);
            ThrSetUserName(child, 3, 10);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TrainingSubtractCharacterYaw(MFW0_TKR, 20753);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 5000, 0);
            Mfw0RestorePlayerPose(1);
            FTBL.EV_PlayDialogue("0050B064");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 101:
            FTBL.EV_PlayDialogue("0050B065");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 102:
            TrainingSetLookCamera((TrainingWork *)work, 9025, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050A014");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 103:
            TrainingSetLookCamera((TrainingWork *)work, 9035, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B066");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 104:
            ((TrainingWork *)work)->retained61e[1] = 1;
            ThrSignalParent(thr, 1);
            ThrKillTree(thr);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0EarlyRepeatFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TRAINING_PLAY_CHOICE("0050B067", "0050B068");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0VeryEarlyDemonstrationFeedback(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    Thr *child;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            TrainingSetLookCamera((TrainingWork *)work, 9015, SHEN_NAME4('B', 'O', 'X', '_'));
            child = ThrMakeChild(thr, TrainingTurnSequence, SHEN_NAME4('T', 'U', 'R', 'N'), work, 1);
            ThrSetUser(child, 0, MFW0_RYO);
            ThrSetUser(child, 1, MFW0_TKR);
            ThrSetUserName(child, 2, 15);
            ThrSetUserName(child, 3, 10);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TrainingSubtractCharacterYaw(MFW0_TKR, 20753);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 5000, 0);
            Mfw0RestorePlayerPose(1);
            FTBL.EV_PlayDialogue("0050B069");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 101:
            FTBL.EV_PlayDialogue("0050B070");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 102:
            TrainingSetLookCamera((TrainingWork *)work, 9025, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050A015");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 103:
            ((TrainingWork *)work)->retained61e[2] = 1;
            ThrSignalParent(thr, 1);
            ThrKillTree(thr);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0VeryEarlyRepeatFeedback(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TRAINING_PLAY_CHOICE("0050B071", "0050B072");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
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

void Mfw0RepeatFailureFeedback(void *data) {
    Mfw0FailureFeedback(data);
}

void Mfw0PunchFailureFeedback(void *data) {
    Mfw0FailureFeedback(data);
}
