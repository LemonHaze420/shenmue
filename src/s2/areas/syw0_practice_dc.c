#include "training_hand_poses_dc.h"
#include "syw0_event_dc.h"
void Syw0CheckPlayerPosition(int line) {
    union {
        Vector3 position;
        unsigned int bits[3];
    } p;
    FTBL.GetCharaPosition(SYW0_RYO, -1, &p.position, 0x40000000U);
    if (p.bits[0] > 0x007fffffU) {
        if (p.bits[0] <= 0x7f7fffffU)
            goto checkZ;
    }
    if (p.bits[0] > 0x807fffffU) {
        if (p.bits[0] <= 0xff7fffffU)
            goto checkZ;
    }
    if (p.bits[0] != 0 && p.bits[0] != 0x80000000U)
        goto invalid;
checkZ:
    if (p.bits[2] > 0x007fffffU) {
        if (p.bits[2] <= 0x7f7fffffU)
            return;
    }
    if (p.bits[2] > 0x807fffffU) {
        if (p.bits[2] <= 0xff7fffffU)
            return;
    }
    if (p.bits[2] == 0 || p.bits[2] == 0x80000000U)
        return;
invalid:
    FTBL.DebugLogToFileRemoved("/%d\n", line);
    FTBL.EventAssertNullsub("./src/et_syuei2.c", 148);
}
void Syw0Advice(int mode) {
    switch (mode) {
    case 0:
    case 1:
        FTBL.QueueFightAdviceControl(17);
        break;
    case 2:
    case 9:
        FTBL.QueueFightAdviceControl(18);
        break;
    }
}
void Syw0ExitPracticeSequence(void *data) {
    Thr *thr = data, *child;
    TrainingWork *work = ThrGetWork(thr);
    int retry = ThrGetUser(thr, 1), restart = ThrGetUser(thr, 2), practice = ThrGetUser(thr, 4);
    TrainingStats *control = &work->control;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.DebugLogToFileRemoved("adv %d %d\n", control->practiceWarning, control->practiceExpired);
            if (control->practiceExpired) {
                control->practiceExpired = 0;
                ThrSetReturnValue(thr, retry);
                ThrChangeSeq(thr, 132, 1);
            } else if (control->practiceWarning)
                ThrChangeSeq(thr, 105, 1);
            else {
                ThrSetReturnValue(thr, retry);
                ThrChangeSeq(thr, 132, 1);
            }
            break;
        case 105:
            control->conversationActive = 1;
            ThrChangeSeq(thr, 112, 1);
            break;
        case 112:
            child = ThrMakeChild(thr, TrainingTurnSequence, SHEN_NAME4('T', 'U', 'R', 'N'), work, 1);
            ThrSetUser(child, 0, SYW0_RYO);
            ThrSetUser(child, 1, SYW0_SYE);
            ThrSetUserName(child, 2, 15);
            ThrSetUserName(child, 3, 10);
            Syw0FacePlayer();
            switch (practice) {
            case 0:
            case 1:
                FTBL.EV_AT_SetPos(SYW0_SYE, 0x78000000, &syw0WeightTeacher);
                SetTrainingCharacterYaw(SYW0_SYE, syw0WeightTeacherYaw);
                break;
            case 2:
            case 9:
                FTBL.EV_AT_SetPos(SYW0_SYE, 0x78000000, &syw0ForceTeacher);
                SetTrainingCharacterYaw(SYW0_SYE, syw0ForceTeacherYaw);
                break;
            }
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 8841, 0);
            ClearTrainingMotionFlag(SYW0_SYE);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 113, 1, 1);
            break;
        case 113:
            switch (practice) {
            case 0:
            case 1:
                TrainingQueueLookCamera(thr, 3, 9040, SYW0_BASE);
                break;
            case 2:
            case 9:
                TrainingQueueLookCamera(thr, 3, 9041, SYW0_BASE);
                break;
            }
            ThrChangeSeq(thr, 106, 1);
            break;
        case 106:
            FTBL.EV_PlayDialogue("0064B050");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 107:
            FTBL.EV_PlayDialogue("0064B051");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 108:
            ThrChangeSeq(thr, 118, 1);
            break;
        case 118:
            TrainingSpeak(-1, 62, 60, -1, 450);
            ThrWaitSpeakChoice(thr, 119, 1);
            break;
        case 119:
            TrainingKillLookCamera(thr, 3);
            if (ThrGetSpeakChoice(thr) == 62) {
                Syw0Advice(practice);
                ThrChangeSeq(thr, 131, 1);
            } else {
                Syw0Advice(practice);
                ThrChangeSeq(thr, 125, 1);
            }
            break;
        case 125:
            ThrChangeSeq(thr, 109, 1);
            break;
        case 109:
            FTBL.EV_PlayDialogue("0064A015");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 110:
            FTBL.EV_PlayDialogue("0064B054");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 111:
            ThrChangeSeq(thr, 130, 1);
            break;
        case 130:
            control->practiceWarning = 0;
            ThrSetReturnValue(thr, retry);
            ThrChangeSeq(thr, 132, 1);
            break;
        case 120:
            Syw0PrepareAuthorCharacters(work);
            Syw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '3'));
            ThrWaitAuthor(thr, 114, 0);
            break;
        case 114:
            Syw0RestoreTrainingCharacters();
            ThrChangeSeq(thr, 131, 1);
            break;
        case 131:
            ThrSetReturnValue(thr, restart);
            control->practiceWarning = 0;
            ThrChangeSeq(thr, 132, 1);
            break;
        case 132:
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
Syw0Response *Syw0SelectWeightFeedback(Thr *thr, Syw0Response *out) {
    Syw0Work *work = ThrGetWork(thr);
    KnmnPracticeControl *practice = &work->control;
    KnmnMoveResult *record = &work->results[practice->resultIndex];
    HLibTaskCallback callback;
    switch (practice->result) {
    case 20:
        callback = Syw0NoAttemptFeedback;
        break;
    case 17:
        callback = Syw0SimultaneousForceFeedback;
        break;
    case 16:
        callback = Syw0SlowFeedback;
        break;
    case 18:
        callback = Syw0StepBackFeedback;
        break;
    default:
        switch (record->steps) {
        case 1:
            switch (record->error) {
            case 1:
                callback = Syw0StepBackFeedback;
                break;
            case 7:
                callback = Syw0ForgotStepFeedback;
                break;
            case 2:
                callback = Syw0WeightOnlyFeedback;
                break;
            case 8:
                callback = Syw0UnneededArmFeedback;
                break;
            case 9:
                callback = Syw0UnneededLegFeedback;
                break;
            case 11:
                callback = Syw0UnneededMoveFeedback;
                break;
            case 10:
                callback = Syw0UnneededForceFeedback;
                break;
            default:
                callback = Syw0DefaultFeedback;
                FTBL.DebugLogToFileRemoved("cause err : %d/n", work->currentResult.error);
                break;
            }
            break;
        default:
            callback = Syw0WeightFallback;
            FTBL.DebugLogToFileRemoved(
                "cause err : %d : \xa3\xb3\xa4\xc4\xa4\xe1\xa4\xce\xc6\xb0\xba\xee\xa4\xcf\xa4\xca\xa4\xa4\xa4\xcf\xa4\xba/n", work->currentResult.error);
            break;
        }
        break;
    }
    if (!callback) {
        callback = Syw0DefaultFeedback;
        FTBL.DebugLogToFileRemoved("!! cause err : %d/n", work->currentResult.error);
    }
    out->callback = callback;
    out->argument = 0;
    return out;
}
Syw0Response *Syw0SelectForceFeedback(Thr *thr, Syw0Response *out) {
    Syw0Work *work = ThrGetWork(thr);
    KnmnPracticeControl *practice = &work->control;
    KnmnMoveResult *record = &work->results[practice->resultIndex];
    HLibTaskCallback callback;
    switch (practice->result) {
    case 18:
        callback = Syw0NoArmForceFeedback;
        break;
    case 20:
        callback = Syw0NoAttemptFeedback;
        break;
    case 17:
        callback = Syw0SimultaneousForceFeedback;
        break;
    case 16:
        callback = Syw0SlowFeedback;
        break;
    case 19:
        callback = Syw0BothForceFeedback;
        break;
    default:
        switch (record->steps) {
        case 1:
            switch (record->error) {
            case 1:
                callback = Syw0StepBackFeedback;
                break;
            case 7:
                callback = Syw0ForgotStepFeedback;
                break;
            case 2:
            case 8:
            case 9:
            case 10:
            case 11:
                callback = Syw0FirstStepFeedback;
                break;
            default:
                callback = Syw0DefaultFeedback;
                FTBL.DebugLogToFileRemoved("cause err : %d/n", work->currentResult.error);
                break;
            }
            break;
        case 2:
            switch (record->error) {
            case 1:
                callback = Syw0StepBackFeedback;
                break;
            case 12:
                callback = Syw0ExcessFeedback;
                break;
            case 2:
                callback = Syw0WeightOnlyFeedback;
                break;
            case 3:
                callback = Syw0ArmConcentrationFeedback;
                break;
            case 4:
                callback = Syw0LegConcentrationFeedback;
                break;
            case 11:
                callback = Syw0MotionWasteFeedback;
                break;
            case 10:
                callback = Syw0ForceWasteFeedback;
                break;
            case 15:
                if (work->currentResult.detail == 3)
                    callback = (unsigned char)work->currentResult.timing < 4 ? Syw0BothForceFeedback : Syw0BothForceLateFeedback;
                else if (work->currentResult.detail & 1)
                    callback = (unsigned char)work->currentResult.timing < 4 ? Syw0ArmForceFeedback : Syw0ArmForceLateFeedback;
                else if (work->currentResult.detail & 2)
                    callback = (unsigned char)work->currentResult.timing < 4 ? Syw0LegForceFeedback : Syw0LegForceLateFeedback;
                else
                    callback = Syw0ForgotStepFeedback;
                break;
            case 7:
                callback = Syw0ForgotStepFeedback;
                break;
            default:
                callback = Syw0DefaultFeedback;
                FTBL.DebugLogToFileRemoved("cause err : %d/n", work->currentResult.error);
                break;
            }
            break;
        default:
            callback = Syw0WeightFallback;
            FTBL.DebugLogToFileRemoved(
                "cause err : %d : \xa3\xb3\xa4\xc4\xa4\xe1\xa4\xce\xc6\xb0\xba\xee\xa4\xcf\xa4\xca\xa4\xa4\xa4\xcf\xa4\xba/n", work->currentResult.error);
            break;
        }
        break;
    }
    if (!callback) {
        callback = Syw0DefaultFeedback;
        FTBL.DebugLogToFileRemoved("!! cause err : %d/n", work->currentResult.error);
    }
    out->callback = callback;
    out->argument = 0;
    return out;
}
Syw0Response *Syw0SelectGateFeedback(Thr *thr, Syw0Response *result) {
    Syw0SelectForceFeedback(thr, result);
    return result;
}
void Syw0WeightFeedbackSequence(void *data) {
    Thr *thr = data;
    Syw0Work *work = ThrGetWork(thr);
    KnmnPracticeControl *practice = &work->control;
    Syw0Response result;
    HLibTaskCallback callback;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrChangeSeq(thr, 105, 1);
            break;
        case 105:
            Syw0SelectWeightFeedback(thr, &result);
            callback = result.callback;
            ThrMakeChild(thr, callback, SHEN_NAME4('F', 'S', '1', 'S'), work, 1);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 106, 1, 1);
            break;
        case 106:
            practice->dialogueSequence = 0;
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
void Syw0ForceFeedbackSequence(void *data) {
    Thr *thr = data;
    Syw0Work *work = ThrGetWork(thr);
    KnmnPracticeControl *practice = &work->control;
    Syw0Response result;
    HLibTaskCallback callback;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrChangeSeq(thr, 105, 1);
            break;
        case 105:
            Syw0SelectForceFeedback(thr, &result);
            callback = result.callback;
            ThrMakeChild(thr, callback, SHEN_NAME4('F', 'S', '2', 'S'), work, 1);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 106, 1, 1);
            break;
        case 106:
            practice->dialogueSequence = 0;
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
void Syw0GateFeedbackSequence(void *data) {
    Thr *thr = data;
    Syw0Work *work = ThrGetWork(thr);
    KnmnPracticeControl *practice = &work->control;
    Syw0Response result;
    HLibTaskCallback callback;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrChangeSeq(thr, 105, 1);
            break;
        case 105:
            Syw0SelectGateFeedback(thr, &result);
            callback = result.callback;
            ThrMakeChild(thr, callback, SHEN_NAME4('F', 'S', '3', 'S'), work, 1);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 106, 1, 1);
            break;
        case 106:
            practice->dialogueSequence = 0;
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
int Syw0PracticeExitNullsub(Thr *thr, int practice) {
    return 0;
}
void Syw0WeightSuccessSequence(void *data) {
    Thr *thr = data, *child;
    int result = ThrGetUser(thr, 2);
    TrainingWork *work = ThrGetWork(thr);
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
            FTBL.EV_SetCinemaBarVisibility(1, 5);
            TrainingSetLookCamera(work, 9045, SYW0_BASE);
            FTBL.EV_AT_SetPos(SYW0_SYE, 0x78000000, &syw0WeightTeacher);
            SetTrainingCharacterYaw(SYW0_SYE, syw0WeightTeacherYaw);
            Syw0FacePlayer();
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 8841, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 71, 0, 0);
            ThrChangeSeq(thr, 104, 1);
            break;
        case 104:
            child = ThrMakeChild(thr, TrainingTurnSequence, SHEN_NAME4('T', 'U', 'R', 'N'), work, 1);
            ThrSetUser(child, 0, SYW0_RYO);
            ThrSetUser(child, 1, SYW0_SYE);
            ThrSetUserName(child, 2, 15);
            ThrSetUserName(child, 3, 10);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 105, 1, 1);
            break;
        case 105:
            FTBL.EV_PlayDialogue("0064B035");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 106:
            FTBL.EV_PlayDialogue("0064B036");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            TrainingSetLookCamera(work, 9046, SYW0_BASE);
            break;
        case 107:
            FTBL.EV_PlayDialogue("0064B037");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 108:
            ThrChangeSeq(thr, 146, 1);
            break;
        case 146:
            FTBL.EV_SetCinemaBarVisibility(0, 5);
            Syw0RestoreTrainingCharacters();
            ThrWaitFrames(thr, 154, 1, 2);
            break;
        case 154:
            ThrSetReturnValue(thr, result);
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
void Syw0ForceSuccessSequence(void *data) {
    Thr *thr = data;
    int result = ThrGetUser(thr, 2);
    Syw0Work *work = ThrGetWork(thr);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {

        case 0:
            ThrWaitFrames(thr, 100, 1, 3);
            break;
        case 100:
            ThrChangeSeq(thr, 103, 1);
            break;
        case 101:
        case 102:
            break;
        case 103:
            Syw0PrepareAuthorCharacters(work);
            Syw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '4'));
            ThrWaitAuthor(thr, 134, 0);
            break;
        case 134:
            ThrSetReturnValue(thr, result);
            Syw0RestoreTrainingCharacters();
            FTBL.EV_EnableCharacterDisplay(SYW0_KNK);
            ThrWaitFrames(thr, 142, 1, 2);
            break;
        case 142:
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
void Syw0GateSuccessSequence(void *data) {
    Thr *thr = data;
    int result = ThrGetUser(thr, 2);
    Syw0Work *work = ThrGetWork(thr);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {

        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrChangeSeq(thr, 101, 1);
            break;
        case 101:
            FTBL.QueueExtraTelop("\xb3\xb0\xcc\xe7\xc4\xba\xc9\xaa", 99);
            Syw0PrepareAuthorCharacters(work);
            FTBL.EV_authSceneCtrl(-11);
            Syw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '5'));
            ThrMakeChild(thr, Syw0AwardSequence, SHEN_NAME4('T', 'E', 'L', 'P'), work, 0);
            ThrWaitAuthor(thr, 102, 0);
            break;
        case 102:
            FTBL.SetNewEwzoTypeForMoveLearned(1, 0, 0);
            ThrSetReturnValue(thr, result);
            FTBL.EV_authSceneCtrl(-10);
            Syw0RestoreTrainingCharacters();
            ThrWaitFrames(thr, 103, 1, 2);
            break;
        case 103:
            ThrSetReturnValue(thr, result);
            ThrReturnToParent(thr, 1);
            ThrKillTree(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}
int Syw0NeedsFacingReset(int practice) {
    int wanted = 0, difference;
    Vector3i rotation;
    switch (practice) {
    case 0:
    case 1:
        wanted = syw0WeightPlayerYaw;
        break;
    case 2:
    case 9:
        wanted = syw0ForcePlayerYaw;
        break;
    }
    FTBL.GetScenarioCharacterEulerAngles(SYW0_RYO, &rotation, 0x40000000);
    difference = TrainingFacingDifference(wanted, rotation.y);
    if (difference < 0)
        difference = -difference;
    if (difference > 10922)
        return 1;
    return 0;
}
void Syw0PracticeCameraSequence(void *data) {
    Thr *thr = (Thr *)data;
    TrainingWork *work = (TrainingWork *)ThrGetWork(thr);
    unsigned int camera = ThrGetUser(thr, 0);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrWaitFrames(thr, 100, 1, 2);
            break;
        case 100:
            ThrWaitEventCamera(thr, 101, 1);
            break;
        case 101:
            TrainingSetCamera(work, camera);
            ThrWaitFrames(thr, 100, 1, 2);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}
int Syw0SelectPracticeCamera(TrainingWork *work, int practice) {
    int camera = 0;
    TrainingStats *control = &work->control;
    if (!control->changeCamera)
        return control->practiceCamera;
    switch (practice) {
    case 0:
    case 1:
        if (control->practiceCamera == 9010)
            camera = 9011;
        else
            camera = 9010;
        break;
    case 2:
    case 3:
    case 9:
        if (control->practiceCamera == 9012)
            camera = 9013;
        else
            camera = 9012;
        break;
    default:
        FTBL.EventAssertMessageNullsub("./src/et_syuei2.c", 1333, "Illigal step number !");
        break;
    }
    control->changeCamera = 0;
    return camera;
}
void Syw0ClearPracticeCamera(TrainingStats *control) {
    TrainingKillOtherHandle(&control->cameraSequence, SHEN_NAME4('W', 'D', 'C', 'A'));
}
void Syw0SetTrainingCameraSequence(Thr *thr, unsigned int camera) {
    TrainingWork *work = (TrainingWork *)ThrGetWork(thr);
    Thr *child;
    TrainingStats *control = &work->control;
    if (work->camera != camera) {
        FTBL.DebugLogToFileRemoved("cam old %d new %d\n", work->camera, camera);
        TrainingSetCamera(work, camera & 0xffff);
    }
    Syw0ClearPracticeCamera(control);
    child = ThrMakeChild(thr, Syw0PracticeCameraSequence, SHEN_NAME4('W', 'D', 'C', 'A'), work, 3);
    ThrSetUserName(child, 0, camera);
    control->cameraSequence = child;
}
void Syw0ResetActors(int practice) {
    switch (practice) {
    case 0:
    case 1:
        FTBL.EV_AT_SetPos(SYW0_RYO, 0x78000000, &syw0WeightPos);
        SetTrainingCharacterYaw(SYW0_RYO, syw0WeightPlayerYaw);
        ClearTrainingMotionFlag(SYW0_RYO);
        FTBL.EV_AT_SetPos(SYW0_DEKU, 0x78000000, &syw0WeightDummy);
        SetTrainingCharacterYaw(SYW0_DEKU, syw0WeightDummyYaw);
        ClearTrainingMotionFlag(SYW0_DEKU);
        break;
    case 2:
    case 9:
        FTBL.EV_AT_SetPos(SYW0_RYO, 0x78000000, &syw0ForcePos);
        SetTrainingCharacterYaw(SYW0_RYO, syw0ForcePlayerYaw);
        ClearTrainingMotionFlag(SYW0_RYO);
        FTBL.EV_AT_SetPos(SYW0_KNK, 0x78000000, &syw0ForceStudent);
        SetTrainingCharacterYaw(SYW0_KNK, syw0ForceStudentYaw);
        ClearTrainingMotionFlag(SYW0_KNK);
        break;
    }
    if (FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(SYW0_RYO), 0) != 306) {
        ClearTrainingMotionFlag(SYW0_RYO);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_RYO), 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_RYO), 306, 0);
        ClearTrainingMotionFlag(SYW0_RYO);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_RYO), 69, 0, 0);
    }
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(SYW0_RYO), 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_RYO), 69, 0, 0);
    ClearTrainingMotionFlag(SYW0_KNK);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_KNK), 3686, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_KNK), 69, 0, 0);
}
void Syw0RestartMotion(Thr *thr, int practice) {
    TrainingWork *work = ThrGetWork(thr);
    TrainingStats *control = &work->control;
    if (work->currentResult.error != 20 || control->timedAdvice || control->practiceWarning || control->practiceExpired ||
        Syw0PracticeExitNullsub(thr, practice) || control->advicePending) {
        if (control->advicePending)
            control->restartMotion = 2;
        else
            control->restartMotion = 1;
    } else
        control->restartMotion = 0;
    FTBL.DebugLogToFileRemoved("kn:%d\n", control->restartMotion);
}
void Syw0PracticeDecisionSequence(void *data) {
    Thr *thr = (Thr *)data;
    Syw0Work *work = (Syw0Work *)ThrGetWork(thr);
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
            if (!TrainingIsTurning((TrainingWork *)work))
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
            Syw0ResetActors(practice);
            ClearTrainingMotionFlag(SYW0_KNK);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 8841, 0);
            ClearTrainingMotionFlag(SYW0_SYE);
            *resetFacing = 1;
            ThrChangeSeq(thr, 101, 1);
            break;
        case 101:
            control->practiceCamera = Syw0SelectPracticeCamera((TrainingWork *)work, practice);
            Syw0SetTrainingCameraSequence(thr, control->practiceCamera);
            control->adviceElapsed = 0;
            child = ThrMakeChild(thr, TrainingTimerSequence, SHEN_NAME4('T', 'I', 'M', 'M'), work, 4);
            control->timerSequence = child;
            child = ThrMakeChild(thr, TrainingAdviceTimerSequence, SHEN_NAME4('W', 'A', 'D', 'V'), work, 5);
            control->adviceSequence = child;
            ThrSetUserName(child, 0, practice);
            ThrSetUserName(child, 1, 0);
            control->attempts = 0;
            *attempt = 0;
            ThrChangeSeq(thr, 102, 1);
            break;
        case 102:
            if (practice == 2) {
                FTBL.DebugLogToFileRemoved("MisTim:%d\n", control->repetitions);
                if (control->repetitions >= 10) {
                    ThrSetReturnValue(thr, finish);
                    ThrChangeSeq(thr, 132, 1);
                    break;
                }
            }
            *restartPractice = 0;
            control->repositionFrames[0] = 0;
            control->repositionFrames[1] = 0;
            if (*resetFacing) {
                control->practiceCamera = Syw0SelectPracticeCamera((TrainingWork *)work, practice);
                Syw0SetTrainingCameraSequence(thr, control->practiceCamera);
                Syw0ResetActors(practice);
            }
            child = ThrMakeChild(thr, Syw0PracticeSequence, SHEN_NAME4('W', 'D', 'T', 'P'), work, 0);
            ThrSetUserName(child, 0, instruction);
            ThrSetUserName(child, 1, second);
            ThrSetUserName(child, 2, practice);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 103, 1, 0);
            break;
        case 103:
            if (Syw0NeedsFacingReset(practice))
                *resetFacing = 1;
            else
                *resetFacing = 0;
            if (work->currentResult.phase == 2 && practice == 9 && control->advicePending)
                *resetFacing = 0;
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
            if (!*resetFacing) {
                switch (practice) {
                case 0:
                case 1:
                    QueueTrainingReposition(thr, 2, SYW0_RYO, 0, &syw0WeightPos);
                    break;
                case 2:
                    QueueTrainingReposition(thr, 2, SYW0_RYO, 0, &syw0ForcePos);
                    QueueTrainingReposition(thr, 6, SYW0_KNK, 1, &syw0ForceStudent);
                    break;
                }
            }
            ++control->repetitions;
            ++control->consecutiveRepetitions;
            FTBL.DebugLogToFileRemoved("@@@ cnt %d : Wcnt %d : time %d : time_old %d\n", control->adviceElapsed, control->elapsed,
                control->consecutiveRepetitions, control->previousRepetitions);
            ThrWaitFrames(thr, 105, 1, 1);
            break;
        case 105:
            if (!control->advicePending) {
                if (work->currentResult.error != 20)
                    control->restartMotion = 1;
                if (!*resetFacing)
                    ThrChangeSeqSave(thr, 133, 130, 1);
                else
                    ThrChangeSeq(thr, 130, 1);
            } else {
                FTBL.scenCvsCtrlFree(0);
                if (control->dialogueSequence)
                    TrainingKillOtherTreeHandle(&control->dialogueSequence, 0);
                Syw0ClearPracticeCamera(control);
                TrainingKillOtherHandle(&control->timerSequence, SHEN_NAME4('T', 'I', 'M', 'M'));
                TrainingKillOtherHandle(&control->adviceSequence, SHEN_NAME4('W', 'A', 'D', 'V'));
                control->result = TrainingResultError(work->results, control->attempts);
                control->resultIndex = TrainingResultNullsub(control->attempts, control->result);
                work->adviceCount++;
                result = Syw0PracticeExitNullsub(thr, practice);
                if (control->practiceWarning | control->practiceExpired | control->timedAdvice | result)
                    ThrChangeSeq(thr, 106, 1);
                else
                    ThrChangeSeq(thr, 114, 1);
            }
            break;
        case 106:
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SYW0_RYO), 6, 0);
            if (!*resetFacing)
                ThrChangeSeqSave(thr, 133, 107, 1);
            else
                ThrChangeSeq(thr, 107, 1);
            break;
        case 107:
            if (control->practiceWarning) {
                switch (practice) {
                case 0:
                    TrainingSetLcd(&work->control.fight.lcd.frames, syw0WeightLcd);
                    break;
                case 1:
                    TrainingSetLcd(&work->control.fight.lcd.frames, syw0ForceLcd);
                    break;
                case 2:
                    TrainingSetLcd(&work->control.fight.lcd.frames, syw0ForceLcd);
                    break;
                }
            }
            switch (practice) {
            case 0:
                ThrMakeChild(thr, Syw0WeightFeedbackSequence, SHEN_NAME4('F', 'S', '_', '1'), work, 1);
                ThrSetChildDone(thr, 1, 0);
                ThrWaitChildResult(thr, 108, 1, 1);
                break;
            case 1:
                ThrMakeChild(thr, Syw0ForceFeedbackSequence, SHEN_NAME4('F', 'S', '_', '2'), work, 1);
                ThrSetChildDone(thr, 1, 0);
                ThrWaitChildResult(thr, 109, 1, 1);
                break;
            case 2:
            case 9:
                ThrMakeChild(thr, Syw0GateFeedbackSequence, SHEN_NAME4('F', 'S', '_', '3'), work, 1);
                ThrSetChildDone(thr, 1, 0);
                ThrWaitChildResult(thr, 110, 1, 1);
                break;
            }
            break;
        case 108:
            child = ThrMakeChild(thr, Syw0ExitPracticeSequence, SHEN_NAME4('E', 'A', 'L', 'P'), work, 1);
            ThrSetUserName(child, 0, 1);
            ThrSetUserName(child, 1, retry);
            ThrSetUserName(child, 2, restart);
            ThrSetUserName(child, 3, finish);
            ThrSetUserName(child, 4, practice);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 112, 1, 1);
            break;
        case 109:
            child = ThrMakeChild(thr, Syw0ExitPracticeSequence, SHEN_NAME4('E', 'A', 'L', 'P'), work, 1);
            ThrSetUserName(child, 0, 1);
            ThrSetUserName(child, 1, retry);
            ThrSetUserName(child, 2, restart);
            ThrSetUserName(child, 3, finish);
            ThrSetUserName(child, 4, practice);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 112, 1, 1);
            break;
        case 110:
            child = ThrMakeChild(thr, Syw0ExitPracticeSequence, SHEN_NAME4('E', 'A', 'L', 'P'), work, 1);
            ThrSetUserName(child, 0, 1);
            ThrSetUserName(child, 1, retry);
            ThrSetUserName(child, 2, restart);
            ThrSetUserName(child, 3, finish);
            ThrSetUserName(child, 4, practice);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 112, 1, 1);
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
                child = ThrMakeChild(thr, Syw0WeightFeedbackSequence, SHEN_NAME4('F', 'S', '_', '1'), work, 1);
                control->dialogueSequence = child;
                ThrSetReturnValue(thr, retry);
                break;
            case 1:
                child = ThrMakeChild(thr, Syw0ForceFeedbackSequence, SHEN_NAME4('F', 'S', '_', '2'), work, 1);
                control->dialogueSequence = child;
                ThrSetReturnValue(thr, retry);
                break;
            case 2:
            case 9:
                child = ThrMakeChild(thr, Syw0GateFeedbackSequence, SHEN_NAME4('F', 'S', '_', '3'), work, 1);
                control->dialogueSequence = child;
                ThrSetReturnValue(thr, retry);
                break;
            }
            ThrChangeSeq(thr, 115, 1);
            break;
        case 115:
            Syw0RestartMotion(thr, practice);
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
            FTBL.scenCvsCtrlFree(0);
            TrainingKillOtherTreeHandle(&control->dialogueSequence, 0);
            Syw0ClearPracticeCamera(control);
            TrainingKillOtherHandle(&control->timerSequence, SHEN_NAME4('T', 'I', 'M', 'M'));
            TrainingKillOtherHandle(&control->adviceSequence, SHEN_NAME4('W', 'A', 'D', 'V'));
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SYW0_RYO), 6, 0);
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
            switch (practice) {
            case 0:
                ThrChangeSeq(thr, 121, 1);
                break;
            case 1:
                ThrChangeSeq(thr, 122, 1);
                break;
            case 2:
                ThrChangeSeq(thr, 123, 1);
                break;
            }
            break;
        case 121:
            ThrSetReturnValue(thr, success);

            TrainingSetLcdOrder(&work->control.fight.lcd.frames, syw0WeightLcd, 0);
            child = ThrMakeChild(thr, Syw0WeightSuccessSequence, SHEN_NAME4('S', 'S', '_', '1'), work, 1);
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
            if (work->control.fight.fightSuspended) {
                work->control.fight.fightSuspended = 0;
                ResumeTrainingFight((TrainingWork *)work, SYW0_RYO, work->opponent);
                FTBL.check_dead_status(1);
            }
            TrainingSetLcdOrder(&work->control.fight.lcd.frames, syw0ForceLcd, 0);
            child = ThrMakeChild(thr, Syw0ForceSuccessSequence, SHEN_NAME4('S', 'S', '_', '2'), work, 1);
            ThrSetUserName(child, 0, control->result);
            ThrSetUserName(child, 1, control->resultIndex);
            ThrSetUserName(child, 2, success);
            ThrSetUserName(child, 3, finish);

            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 126, 1, 1);
            break;
        case 123:
            ThrSetReturnValue(thr, success);

            TrainingSetLcdOrder(&work->control.fight.lcd.frames, syw0ForceLcd, 0);
            child = ThrMakeChild(thr, Syw0GateSuccessSequence, SHEN_NAME4('S', 'S', '_', '3'), work, 1);
            ThrSetUserName(child, 0, control->result);
            ThrSetUserName(child, 1, control->resultIndex);
            ThrSetUserName(child, 2, success);
            ThrSetUserName(child, 3, finish);

            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 126, 1, 1);
            break;
        case 124:
            break;
        case 125:
            break;
        case 126:
            work->learnedMove = 5;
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
                ThrSetUserName(child, 1, 0);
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
                FTBL.DebugLogToFileRemoved("WD Buffer Over : step1\n");
            ThrChangeSeq(thr, 102, 1);
            break;
        case 131:
            ThrChangeSeq(thr, 101, 1);
            break;
        case 132:
            TrainingKillOtherHandle(&control->timerSequence, SHEN_NAME4('T', 'I', 'M', 'M'));
            TrainingKillOtherHandle(&control->adviceSequence, SHEN_NAME4('W', 'A', 'D', 'V'));
            TrainingKillOtherTreeHandle(&control->dialogueSequence, 0);
            Syw0ClearPracticeCamera(control);
            ThrReturnToParent(thr, 1);
            ThrKillOwn(thr);
            break;
        case 133:
            if (!TrainingIsRepositioning((TrainingWork *)work, 0) && !TrainingIsRepositioning((TrainingWork *)work, 1))
                ThrReturnSeq(thr, 1);
            break;
        case 134:
            if (!TrainingIsRepositioning((TrainingWork *)work, 1))
                ThrReturnSeq(thr, 1);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        Syw0CheckPlayerPosition(ThrGetSeq(thr));
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}
const int syw0Default[57] = TRAINING_HAND_DEFAULT;
const int syw0Open[57] = TRAINING_HAND_OPEN;
const int syw0Closed[57] = TRAINING_HAND_CLOSED;
const int syw0Strike[57] = TRAINING_HAND_STRIKE;
