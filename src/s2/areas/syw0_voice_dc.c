#include "syw0_event_dc.h"
#include "training_dialogue_dc.h"

void Syw0FacePlayer(void) {
    Vector3 target;
    FTBL.GetCharaPosition(SYW0_RYO, 5, &target, 0x40000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_SYE), &target, 0);
}
void Syw0PlaceTeacher(int practice) {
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
}
void Syw0BeginTeacherGesture(Thr *thr) {
    Syw0Work *work = ThrGetWork(thr);
    KnmnPracticeControl *practice = &work->control;
    if (FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(SYW0_SYE), 0) != 8841 && !FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 65, 1, 0))
        return;
    switch (work->greeting) {
    case 0:
        Syw0PlaceTeacher(practice->practice);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_SYE), 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 8838, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 71, 0, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 66, 2, 0);
        break;
    case 1:
        Syw0PlaceTeacher(practice->practice);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_SYE), 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 8839, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 71, 0, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 66, 2, 0);
        break;
    case 2:
        Syw0PlaceTeacher(practice->practice);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_SYE), 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 8840, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 71, 0, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 66, 2, 0);
        break;

    case 3:
        if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 65, 1, 0)) {
            Syw0PlaceTeacher(practice->practice);
            Syw0FacePlayer();
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 8841, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 71, 0, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 66, 0, 0);
        }
        break;
    }
    if (++work->greeting > 2)
        work->greeting = 0;
}
void Syw0EndTeacherGesture(Thr *thr) {
    if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 65, 1, 0)) {
        Syw0FacePlayer();
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 8841, 0);
    }
}
void Syw0NoAttemptFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            {
                register void (*change)(Thr *, unsigned short, int) __asm__("r1") = ThrChangeSeq;
                change(sequence, 100, 1);
            }
            break;
        case 100: {
            FTBL.EV_vfBattleUtil(4, 0x8000, 1);
            {
                TRAINING_PLAY_CHOICE("0064B021", "0064B022");
                ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            }
            break;
        }
        case 101: {
            int selected = (int)(TrainingRandom(3.0f));
            const char *voice;
            switch (selected) {
            case 0:
                voice = "0064B028";
                break;
            case 1:
                voice = "0064B029";
                break;
            default:
                voice = "0064B030";
                break;
            }
            FTBL.EV_PlayDialogue(voice);
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 102:
            FTBL.EV_vfBattleUtil(4, 0x8000, 0);
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0SimultaneousForceFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            FTBL.EV_PlayDialogue("0064B091");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0SlowFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            TRAINING_PLAY_CHOICE("0064B079", "0064B080");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101: {
            TRAINING_PLAY_CHOICE("0064B081", "0064B082");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 102:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0StepBackFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            int selected = (int)(TrainingRandom(3.0f));
            const char *voice;
            switch (selected) {
            case 0:
                voice = "0064B031";
                break;
            case 1:
                voice = "0064B032";
                break;
            default:
                voice = "0064B033";
                break;
            }
            FTBL.EV_PlayDialogue(voice);
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0ForgotStepFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            TRAINING_PLAY_CHOICE("0064B038", "0064B039");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0WeightOnlyFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            FTBL.EV_PlayDialogue("0064B034");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0FirstStepFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            FTBL.EV_PlayDialogue("0064B031");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0UnneededArmFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            int selected = (int)(TrainingRandom(3.0f));
            const char *voice;
            switch (selected) {
            case 0:
                voice = "0064B025";
                break;
            case 1:
                voice = "0064B031";
                break;
            default:
                voice = "0064B034";
                break;
            }
            FTBL.EV_PlayDialogue(voice);
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0UnneededLegFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            int selected = (int)(TrainingRandom(3.0f));
            const char *voice;
            switch (selected) {
            case 0:
                voice = "0064B026";
                break;
            case 1:
                voice = "0064B031";
                break;
            default:
                voice = "0064B034";
                break;
            }
            FTBL.EV_PlayDialogue(voice);
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0UnneededForceFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            int selected = (int)(TrainingRandom(3.0f));
            const char *voice;
            switch (selected) {
            case 0:
                voice = "0064B027";
                break;
            case 1:
                voice = "0064B031";
                break;
            default:
                voice = "0064B034";
                break;
            }
            FTBL.EV_PlayDialogue(voice);
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0UnneededMoveFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            int selected = (int)(TrainingRandom(3.0f));
            const char *voice;
            switch (selected) {
            case 0:
                voice = "0064B024";
                break;
            case 1:
                voice = "0064B031";
                break;
            default:
                voice = "0064B034";
                break;
            }
            FTBL.EV_PlayDialogue(voice);
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0DefaultFeedback(void *data) {
    Syw0SimultaneousForceFeedback(data);
}
void Syw0WeightFallback(void *data) {
    Syw0DefaultFeedback(data);
}
void Syw0ExtraMotionFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            TRAINING_PLAY_CHOICE("0064B068", "0064B024");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101: {
            TRAINING_PLAY_CHOICE("0064B069", "0064B070");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 102:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0ExcessFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            TRAINING_PLAY_CHOICE("0064B068", "0064B024");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101: {
            FTBL.EV_PlayDialogue("0064B070");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 102:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0ExtraStepFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            TRAINING_PLAY_CHOICE("0064B066", "0064B067");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0ArmConcentrationFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            TRAINING_PLAY_CHOICE("0064B040", "0064B091");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0LegConcentrationFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            TRAINING_PLAY_CHOICE("0064B045", "0064B091");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0ArmFeedback(void *data) {
    Syw0ArmConcentrationFeedback(data);
}
void Syw0ArmForceFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            FTBL.EV_PlayDialogue("0064B043");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0ArmForceLateFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            FTBL.EV_PlayDialogue("0064B044");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0EarlyArmForceFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            FTBL.EV_PlayDialogue("0064B041");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0EarlyArmForceLateFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            FTBL.EV_PlayDialogue("0064B042");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0LegForceFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            FTBL.EV_PlayDialogue("0064B048");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0LegForceLateFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            FTBL.EV_PlayDialogue("0064B049");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0EarlyLegForceFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            FTBL.EV_PlayDialogue("0064B046");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0EarlyLegForceLateFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            FTBL.EV_PlayDialogue("0064B047");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0BothForceFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            TRAINING_PLAY_CHOICE("0064B075", "0064B076");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0BothForceLateFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            TRAINING_PLAY_CHOICE("0064B077", "0064B078");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0NoArmForceFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            TRAINING_PLAY_CHOICE("0064B071", "0064B072");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0NoLegForceFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            TRAINING_PLAY_CHOICE("0064B073", "0064B074");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0ForceWasteFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            FTBL.EV_PlayDialogue("0064B027");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0MotionWasteFeedback(void *data) {
    Thr *sequence = data;
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrChangeSeq(sequence, 100, 1);
            break;
        case 100: {
            FTBL.EV_PlayDialogue("0064B024");
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
void Syw0ForceFallback(void *data) {
    Syw0DefaultFeedback(data);
}
void Syw0AdviceFeedback(void *data) {
    Thr *sequence = data;
    unsigned short selected = ThrGetUser(sequence, 0);
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            Syw0BeginTeacherGesture(sequence);
            ThrWaitFrames(sequence, 100, 1, 30);
            break;
        case 100: {

            const char *voice;
            switch (selected) {
            case 0:
                voice = "0064B083";
                break;
            case 1:
                voice = "0064B084";
                break;
            default:
                voice = "0064B085";
                break;
            }
            FTBL.EV_PlayDialogue(voice);
            ThrWaitConversation(sequence, THR_NEXT_SEQUENCE, 1, 60);
            break;
        }
        case 101:
            Syw0EndTeacherGesture(sequence);
            ThrSignalParent(sequence, 1);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
