#include "mfw0_tables.hpp"
#include "mfw0_event_dc.h"
Vector3 mfw0SavedRyoPosition = {162.5f, 100.0f, 236.30000305175781f};
Vector3 mfw0SavedTeacherPosition = {160.89999389648438f, 100.0f, 233.89999389648438f};
Vector3 mfw0DekuPosition = {160.89999389648438f, 100.0f, 233.89999389648438f};
int mfw0SavedRyoYaw = 8192;
int mfw0SavedTeacherYaw = 41264;
int mfw0DekuYaw = 41264;
Vector3 mfw0DemoRyoPosition = {164.60000610351562f, 100.0f, 236.89999389648438f};
Vector3 mfw0DemoTeacherPosition = {163.30000305175781f, 100.0f, 235.69999694824219f};
int mfw0DemoRyoYaw = 8192;
int mfw0DemoTeacherYaw = 49152;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
float mfw0TrainingReflector[4] = {1.0f, .2f, .2f, .33f};
#endif
char mfw0TrainingPackage[] = "MFW0";
unsigned char mfw0StepLcd[196] = MFW0_STEP_LCD_VALUES;
unsigned char mfw0PunchLcd[196] = MFW0_PUNCH_LCD_VALUES;

void Mfw0RestorePlayerPose(int resetPosition) {
    switch (resetPosition) {
    case 0:
        FTBL.EV_AT_SetPos(MFW0_RYO, 0x78000000, &mfw0SavedRyoPosition);
        SetTrainingCharacterYaw(MFW0_RYO, mfw0SavedRyoYaw);
        TrainingSubtractCharacterYaw(MFW0_RYO, 0);
        ClearTrainingMotionFlag(MFW0_RYO);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 0xf003, 0);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_RYO), (Vector3 *)0, 3);
        break;
    case 1:
        TrainingSubtractCharacterYaw(MFW0_RYO, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 0xf003, 0);
        break;
    }
}

void Mfw0ResetTeacher(int unused) {
    FTBL.EV_AT_SetPos(MFW0_TKR, 0x78000000, &mfw0SavedTeacherPosition);
    SetTrainingCharacterYaw(MFW0_TKR, mfw0SavedTeacherYaw);
    TrainingSubtractCharacterYaw(MFW0_TKR, 0xd555);
    ClearTrainingMotionFlag(MFW0_TKR);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 0x138b, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_TKR), (Vector3 *)0, 3);
}

void Mfw0AssertPosition(int line) {
    Vector3 position;
    FTBL.GetCharaPosition(MFW0_RYO, MFW0_INVALID, &position, 0x40000000);
    if (((*(unsigned int *)&position.x < 0x00800000U || *(unsigned int *)&position.x > 0x7f7fffffU) &&
            (*(unsigned int *)&position.x < 0x80800000U || *(unsigned int *)&position.x > 0xff7fffffU) && *(unsigned int *)&position.x != 0 &&
            *(unsigned int *)&position.x != 0x80000000U) ||
        ((*(unsigned int *)&position.z < 0x00800000U || *(unsigned int *)&position.z > 0x7f7fffffU) &&
            (*(unsigned int *)&position.z < 0x80800000U || *(unsigned int *)&position.z > 0xff7fffffU) && *(unsigned int *)&position.z != 0 &&
            *(unsigned int *)&position.z != 0x80000000U)) {
        FTBL.DebugLogToFileRemoved("/%d\n", line);
        FTBL.EventAssertNullsub("./src/et_toku2.c", MFW0_POSITION_ASSERT_LINE);
    }
}

void Mfw0PracticeSuccessSequence(void *data) {
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    int next = ThrGetUser(thr, 0);
    int stop = ThrGetUser(thr, 1);
    KnmnPracticeControl *control = &work->control;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrMakeChild(thr, Mfw0DemonstrationSequence, SHEN_NAME4('R', 'E', 'P', 'L'), work, 0);
            ThrWaitChildExit(thr, 103, 1, 0);
            break;
        case 103:
            ThrMakeChild(thr, Mfw0SlowDemonstrationSequence, SHEN_NAME4('R', 'E', 'P', '2'), work, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            ThrWaitChildExit(thr, 104, 1, 0);
#else
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 105, 1, 0);
#endif
            break;
        case 104:
            ThrChangeSeq(thr, 105, 1);
            break;
        case 105:
            if (control->conversationActive == 0)
                ThrChangeSeq(thr, 106, 1);
            else
                ThrChangeSeq(thr, 114, 1);
            break;
        case 106:
            Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '2'));
            ThrWaitAuthor(thr, 107, 0);
            break;
        case 107:
            Mfw0RestoreTrainingCharacters();
            ThrWaitFrames(thr, 122, 1, 2);
            break;
        case 114:
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            Mfw0PrepareTrainingCharacters((Mfw0WorkPrefix *)work);
#endif
            Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '4'));
            ThrWaitAuthor(thr, 115, 0);
            break;
        case 115:
            Mfw0RestoreTrainingCharacters();
            ThrWaitFrames(thr, 122, 1, 2);
            break;
        case 122:
            TrainingQueueLookCamera(thr, 3, 9070, MFW0_RYO);
            Mfw0RestorePlayerPose(0);
            Mfw0ResetTeacher(0);
            TrainingSpeak(-1, 37, 34, -1, 450);
            ThrWaitSpeakChoice(thr, 123, 1);
            break;
        case 123:
            TrainingKillLookCamera(thr, 3);
            if (ThrGetSpeakChoice(thr) == 37)
                ThrChangeSeq(thr, 124, 1);
            else
                ThrChangeSeq(thr, 128, 1);
            break;
        case 124:
            TrainingSetLookCamera(work, 9043, SHEN_NAME4('B', 'O', 'X', '_'));
            ThrSetReturnValue(thr, next);
            ThrChangeSeq(thr, 125, 1);
            break;
        case 125:
            FTBL.EV_PlayDialogue("0050A022");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 126:
            TrainingSetLookCamera(work, 9042, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B105");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 127:
            ThrChangeSeq(thr, 137, 1);
            break;
        case 128:
            ThrSetReturnValue(thr, stop);
            if (control->retained5a0 != 0) {
                Mfw0PrepareTrainingCharacters((Mfw0WorkPrefix *)work);
                Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '7'));
            } else {
                Mfw0PrepareTrainingCharacters((Mfw0WorkPrefix *)work);
                Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '7'));
            }
            ThrWaitAuthor(thr, 132, 0);
            break;
        case 132:
            Mfw0RestoreTrainingCharacters();
            ThrWaitFrames(thr, 137, 1, 2);
            break;
        case 137:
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

void Mfw0RestSequence(void *data) {
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    int next = ThrGetUser(thr, 0);
    int stop = ThrGetUser(thr, 1);
    KnmnPracticeControl *control = &work->control;
    int choice;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.DebugLogToFileRemoved("PT:%d\n", control->restCount);
            TrainingSetCamera(work, 9060);
            TrainingSubtractCharacterYaw(MFW0_TKR, 0xd555);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 0x138b, 0);
            work->currentResult.force = 0;
            ThrChangeSeq(thr, 101, 1);
            break;
        case 101:
            FTBL.EV_PlayDialogue("0050B113");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 102:
            ThrChangeSeq(thr, 103, 1);
            break;
        case 103:
            if (control->restCount > 1) {
                ThrSetSpeakChoice(thr, 0);
                ThrChangeSeq(thr, 104, 1);
            } else {
                TrainingQueueLookCamera(thr, 3, 9070, MFW0_RYO);
                Mfw0RestorePlayerPose(0);
                Mfw0ResetTeacher(0);
                TrainingSpeak(-1, 37, 34, -1, 450);
                ThrWaitSpeakChoice(thr, 104, 1);
            }
            break;
        case 104:
            TrainingKillLookCamera(thr, 3);
            choice = ThrGetSpeakChoice(thr);
            if (choice == 0)
                goto declineRest;
            if (choice != 37)
                goto declineRest;
            ThrChangeSeq(thr, 105, 1);
            break;
        declineRest:
            ThrChangeSeq(thr, 110, 1);
            break;
        case 105:
            ++control->restCount;
            ThrChangeSeq(thr, 106, 1);
            break;
        case 106:
            TrainingSetLookCamera(work, 9043, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050A024");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 107:
            TrainingSetLookCamera(work, 9042, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B114");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 108:
            ThrChangeSeq(thr, 109, 1);
            break;
        case 109:
            ThrSetReturnValue(thr, next);
            ThrChangeSeq(thr, 131, 1);
            break;
        case 110:
            Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '5'));
            ThrWaitAuthor(thr, 115, 0);
            break;
        case 115:
            Mfw0RestoreTrainingCharacters();
            if (control->restCount < 2) {
                TrainingQueueLookCamera(thr, 3, 9070, MFW0_RYO);
                Mfw0RestorePlayerPose(0);
                Mfw0ResetTeacher(0);
                TrainingSpeak(-1, 37, 34, -1, 450);
                ThrWaitSpeakChoice(thr, 116, 1);
            } else {
                ThrSetSpeakChoice(thr, 0);
                ThrChangeSeq(thr, 116, 1);
            }
            break;
        case 116:
            TrainingKillLookCamera(thr, 3);
            choice = ThrGetSpeakChoice(thr);
            if (choice == 0 || choice == 34)
                ThrChangeSeq(thr, 117, 1);
            else
                ThrChangeSeq(thr, 125, 1);
            break;
        case 117:
            ThrSetReturnValue(thr, stop);
            Mfw0PrepareTrainingCharacters((Mfw0WorkPrefix *)work);
            Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '9'));
            ThrWaitAuthor(thr, 131, 0);
            break;
        case 125:
            ThrChangeSeq(thr, 126, 1);
            break;
        case 126:
            TrainingSetLookCamera(work, 9041, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050A029");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 127:
            TrainingSetLookCamera(work, 9042, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B119");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 128:
            FTBL.EV_PlayDialogue("0050B120");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 129:
            ThrChangeSeq(thr, 130, 1);
            break;
        case 130:
            ++control->restCount;
            ThrSetReturnValue(thr, next);
            ThrChangeSeq(thr, 131, 1);
            break;
        case 131:
            Mfw0RestoreTrainingCharacters();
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

void Mfw0LastDemonstrationSequence(void *data) {
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    int next = ThrGetUser(thr, 0);
    int stop = ThrGetUser(thr, 1);
    KnmnPracticeControl *control = &work->control;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_EnableCharacterDisplay(MFW0_RYO);
            FTBL.EV_EnableCharacterDisplay(MFW0_TKR);
            FTBL.EV_AT_SetPos(MFW0_TKR, 0x78000000, &mfw0SavedTeacherPosition);
            SetTrainingCharacterYaw(MFW0_TKR, mfw0SavedTeacherYaw);
            TrainingSubtractCharacterYaw(MFW0_TKR, 0xd555);
            ClearTrainingMotionFlag(MFW0_TKR);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 0x138b, 0);
            FTBL.EV_AT_SetPos(MFW0_RYO, 0x78000000, &mfw0SavedRyoPosition);
            SetTrainingCharacterYaw(MFW0_RYO, mfw0SavedRyoYaw);
            TrainingSubtractCharacterYaw(MFW0_RYO, 0);
            ClearTrainingMotionFlag(MFW0_RYO);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 0xf003, 0);
            if (control->restCount > 1) {
                ThrSetReturnValue(thr, stop);
                ThrChangeSeq(thr, 101, 1);
            } else {
                ThrChangeSeq(thr, 111, 1);
            }
            break;
        case 101:
            TrainingQueueLookCamera(thr, 3, 9040, SHEN_NAME4('B', 'O', 'X', '_'));
            ThrChangeSeq(thr, 102, 1);
            break;
        case 102:
            FTBL.EV_PlayDialogue("0050B122");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 103:
            FTBL.EV_PlayDialogue("0050B123");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 104:
            FTBL.EV_PlayDialogue("0050B124");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 105:
            ThrChangeSeq(thr, 106, 1);
            break;
        case 106:
            TrainingQueueLookCamera(thr, 3, 9070, MFW0_RYO);
            Mfw0RestorePlayerPose(0);
            Mfw0ResetTeacher(0);
            TrainingSpeak(-1, 162, 60, -1, 450);
            ThrWaitSpeakChoice(thr, 107, 1);
            break;
        case 107:
            TrainingKillLookCamera(thr, 3);
            ThrSetReturnValue(thr, stop);
            if (ThrGetSpeakChoice(thr) == 162)
                ThrChangeSeq(thr, 108, 1);
            else
                ThrChangeSeq(thr, 109, 1);
            break;
        case 108:
            Mfw0PrepareTrainingCharacters((Mfw0WorkPrefix *)work);
            Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', 'A'));
            ThrWaitAuthor(thr, 132, 0);
            break;
        case 109:
            Mfw0PrepareTrainingCharacters((Mfw0WorkPrefix *)work);
            Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', 'C'));
            ThrWaitAuthor(thr, 132, 0);
            break;
        case 111:
            TrainingQueueLookCamera(thr, 3, 9040, SHEN_NAME4('B', 'O', 'X', '_'));
            ThrChangeSeq(thr, 112, 1);
            break;
        case 112:
            FTBL.EV_PlayDialogue("0050B108");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 113:
            FTBL.EV_PlayDialogue("0050B109");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 114:
            ThrChangeSeq(thr, 115, 1);
            break;
        case 115:
            TrainingQueueLookCamera(thr, 3, 9070, MFW0_RYO);
            Mfw0RestorePlayerPose(0);
            Mfw0ResetTeacher(0);
            TrainingSpeak(-1, 37, 34, -1, 450);
            ThrWaitSpeakChoice(thr, 116, 1);
            break;
        case 116:
            TrainingKillLookCamera(thr, 3);
            if (ThrGetSpeakChoice(thr) == 37) {
                ThrSetReturnValue(thr, next);
                ThrChangeSeq(thr, 117, 1);
            } else {
                ThrSetReturnValue(thr, stop);
                ThrChangeSeq(thr, 122, 1);
            }
            break;
        case 117:
            ++control->restCount;
            ThrChangeSeq(thr, 118, 1);
            break;
        case 118:
            TrainingSetLookCamera(work, 9043, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050A024");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 119:
            TrainingSetLookCamera(work, 9042, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B110");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 120:
            ThrChangeSeq(thr, 121, 1);
            break;
        case 121:
            ThrChangeSeq(thr, 132, 1);
            break;
        case 122:
            Mfw0PrepareTrainingCharacters((Mfw0WorkPrefix *)work);
            Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '8'));
            ThrWaitAuthor(thr, 132, 0);
            break;
        case 132:
            Mfw0RestoreTrainingCharacters();
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            control->elapsed = 0;
#endif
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

void Mfw0ExitPracticeSequence(void *data) {
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    int turn = ThrGetUser(thr, 0);
    int next = ThrGetUser(thr, 1);
    int stop = ThrGetUser(thr, 2);
    int restStop = ThrGetUser(thr, 3);
    KnmnPracticeControl *control = &work->control;
    Thr *child;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TrainingSubtractCharacterYaw(MFW0_TKR, 0xd555);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 0x138b, 0);
            if (control->practiceExpired) {
                ThrChangeSeq(thr, 101, 1);
            } else if (control->practiceWarning) {
                ThrChangeSeq(thr, 105, 1);
            } else {
                ThrSetReturnValue(thr, next);
                ThrChangeSeq(thr, 125, 1);
            }
            break;
        case 101:
            control->conversationActive = 1;
            if (turn == 1)
                ThrChangeSeq(thr, 102, 1);
            else
                ThrChangeSeq(thr, 103, 1);
            break;
        case 102:
            child = ThrMakeChild(thr, TrainingTurnSequence, SHEN_NAME4('T', 'U', 'R', 'N'), work, 1);
            ThrSetUser(child, 0, MFW0_RYO);
            ThrSetUser(child, 1, MFW0_TKR);
            ThrSetUserName(child, 2, 15);
            ThrSetUserName(child, 3, 10);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 103, 1, 1);
            break;
        case 103:
            child = ThrMakeChild(thr, Mfw0RestSequence, SHEN_NAME4('C', 'O', 'E', 'X'), work, 2);
            ThrSetUserName(child, 0, next);
            ThrSetUserName(child, 1, restStop);
            ThrSetChildDone(thr, 2, 0);
            ThrWaitChildResult(thr, 104, 1, 2);
            break;
        case 104:
            ThrSetReturnValue(thr, ThrGetChildValue(thr, 2));
            control->practiceExpired = 0;
            ThrChangeSeq(thr, 125, 1);
            break;
        case 105:
            control->conversationActive = 1;
            if (turn == 1)
                ThrChangeSeq(thr, 106, 1);
            else
                ThrChangeSeq(thr, 107, 1);
            break;
        case 106:
            child = ThrMakeChild(thr, TrainingTurnSequence, SHEN_NAME4('T', 'U', 'R', 'N'), work, 1);
            ThrSetUser(child, 0, MFW0_RYO);
            ThrSetUser(child, 1, MFW0_TKR);
            ThrSetUserName(child, 2, 15);
            ThrSetUserName(child, 3, 10);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 107, 1, 1);
            break;
        case 107:
            TrainingQueueLookCamera(thr, 3, 9040, SHEN_NAME4('B', 'O', 'X', '_'));
            ThrChangeSeq(thr, 108, 1);
            break;
        case 108:
            FTBL.EV_PlayDialogue("0050B096");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 109:
            FTBL.EV_PlayDialogue("0050B097");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 110:
            ThrChangeSeq(thr, 111, 1);
            break;
        case 111:
            TrainingQueueLookCamera(thr, 3, 9070, MFW0_RYO);
            Mfw0RestorePlayerPose(0);
            Mfw0ResetTeacher(0);
            TrainingSpeak(-1, 62, 60, -1, 450);
            ThrWaitSpeakChoice(thr, 112, 1);
            break;
        case 112:
            TrainingKillLookCamera(thr, 3);
            if (ThrGetSpeakChoice(thr) == 62) {
                FTBL.QueueFightAdviceControl(13);
                ThrChangeSeq(thr, 113, 1);
            } else {
                FTBL.QueueFightAdviceControl(13);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                ThrChangeSeq(thr, 118, 1);
#else
                ThrWaitFrames(thr, 118, 1, 10);
#endif
            }
            break;
        case 113:
            ThrChangeSeq(thr, 117, 1);
            break;
        case 116:
            ThrChangeSeq(thr, 117, 1);
            break;
        case 117:
            ThrSetReturnValue(thr, stop);
            ThrChangeSeq(thr, 124, 1);
            break;
        case 118:
            ThrChangeSeq(thr, 119, 1);
            break;
        case 119:
            TrainingSetLookCamera(work, 9043, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050A018");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 120:
            TrainingSetLookCamera(work, 9042, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B099");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 121:
            FTBL.EV_PlayDialogue("0050B100");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 122:
            ThrChangeSeq(thr, 123, 1);
            break;
        case 123:
            ThrSetReturnValue(thr, next);
            ThrChangeSeq(thr, 124, 1);
            break;
        case 124:
            control->practiceWarning = 0;
            ThrChangeSeq(thr, 125, 1);
            break;
        case 125:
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

KnmnFeedbackSelection *Mfw0SelectStepFeedback(Thr *thr, KnmnFeedbackSelection *selection) {
    TrainingWork *work = ThrGetWork(thr);
    KnmnPracticeControl *control = &work->control;
    KnmnMoveResult *result = &work->results[control->resultIndex];
    int cause = control->result;
    HLibTaskCallback callback = (HLibTaskCallback)0;
    int demonstrate = 0;
    switch (cause) {
    case 20:
        callback = Mfw0NoAttemptFeedback;
        break;
    case 17:
        callback = Mfw0SimultaneousFeedback;
        break;
    case 16:
        if ((unsigned char)result->timing < 6)
            callback = Mfw0SlowFeedback;
        else
            callback = Mfw0VerySlowFeedback;
        break;
    case 2:
    case 8:
    case 9:
    case 10:
    case 11:
        callback = Mfw0BodyFeedback;
        break;
    default:
        switch (result->steps) {
        case 1:
            if (((TrainingWork *)work)->retained61e[0] == 0) {
                demonstrate = 1;
                callback = Mfw0StepDemonstrationFeedback;
            } else {
                callback = Mfw0StepReminderFeedback;
            }
            break;
        case 2:
            if (((TrainingWork *)work)->retained61e[3] == 0) {
                demonstrate = 1;
                callback = Mfw0DoubleStepDemonstrationFeedback;
            } else {
                callback = Mfw0DoubleStepReminderFeedback;
            }
            break;
        }
        break;
    }
    if (!callback) {
        callback = Mfw0RepeatFailureFeedback;
        FTBL.DebugLogToFileRemoved("!! cause err : %d/n", work->currentResult.error);
    }
    selection->callback = callback;
    selection->argument = demonstrate;
    return selection;
}

void Mfw0StepFeedbackSequence(void *data) {
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    KnmnPracticeControl *control = &work->control;
    KnmnFeedbackSelection selection;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100: {
            HLibTaskCallback callback;
            Mfw0SelectStepFeedback(thr, &selection);
            callback = selection.callback;
            ThrMakeChild(thr, callback, SHEN_NAME4('F', 'S', '1', 'S'), work, 1);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 101, 1, 1);
            break;
        }
        case 101:
            control->dialogueSequence = (Thr *)0;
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

KnmnFeedbackSelection *Mfw0SelectPunchFeedback(Thr *thr, KnmnFeedbackSelection *selection) {
    TrainingWork *work = ThrGetWork(thr);
    KnmnPracticeControl *control = &work->control;
    int demonstrate = 0;
    KnmnMoveResult *result = &work->results[control->resultIndex];
    HLibTaskCallback callback = (HLibTaskCallback)0;
    switch (control->result) {
    case 20:
        callback = Mfw0StepNoAttemptFeedback;
        break;
    case 17:
        callback = Mfw0StepSimultaneousFeedback;
        break;
    case 16:
        callback = Mfw0StepSlowFeedback;
        break;
    default:
        switch (result->steps) {
        case 1:
            switch (result->error) {
            case 1:
                callback = Mfw0UnnecessaryFeedback;
                break;
            case 7:
                callback = Mfw0ForgotDoubleFeedback;
                break;
            case 2:
                callback = Mfw0UnnecessaryMovementFeedback;
                break;
            case 8:
                callback = Mfw0HandForceFeedback;
                break;
            case 9:
                callback = Mfw0LegForceFeedback;
                break;
            case 11:
                callback = Mfw0MovesFeedback;
                break;
            case 10:
                callback = Mfw0ForceFeedback;
                break;
            default:
                callback = Mfw0FailureFeedback;
                FTBL.DebugLogToFileRemoved("cause err : %d/n", work->currentResult.error);
                break;
            }
            break;
        case 2:
            switch (result->error) {
            case 1:
                callback = Mfw0StepTwiceFeedback;
                break;
            case 7:
                callback = Mfw0ForgotRepeatFeedback;
                break;
            case 3:
                if (((TrainingWork *)work)->retained61e[4] == 0) {
                    demonstrate = 1;
                    callback = Mfw0PunchDemonstrationFeedback;
                } else {
                    callback = Mfw0PunchReminderFeedback;
                }
                break;
            case 9:
                callback = Mfw0PunchLegForceFeedback;
                break;
            case 11:
                callback = Mfw0PunchMovesFeedback;
                break;
            case 10:
                callback = Mfw0PunchForceFeedback;
                break;
            case 15:
                if (work->currentResult.detail & 1) {
                    if ((unsigned char)work->currentResult.timing < 4) {
                        if (((TrainingWork *)work)->retained61e[5] == 0) {
                            demonstrate = 1;
                            callback = Mfw0LateDemonstrationFeedback;
                        } else {
                            callback = Mfw0LateRepeatFeedback;
                        }
                    } else if (((TrainingWork *)work)->retained61e[6] == 0) {
                        demonstrate = 1;
                        callback = Mfw0VeryLateDemonstrationFeedback;
                    } else {
                        callback = Mfw0VeryLateRepeatFeedback;
                    }
                } else if ((unsigned char)work->currentResult.timing < 4) {
                    if (((TrainingWork *)work)->retained61e[1] == 0) {
                        demonstrate = 1;
                        callback = Mfw0EarlyDemonstrationFeedback;
                    } else {
                        callback = Mfw0EarlyRepeatFeedback;
                    }
                } else if (((TrainingWork *)work)->retained61e[2] == 0) {
                    demonstrate = 1;
                    callback = Mfw0VeryEarlyDemonstrationFeedback;
                } else {
                    callback = Mfw0VeryEarlyRepeatFeedback;
                }
                break;
            default:
                callback = Mfw0RepeatFailureFeedback;
                FTBL.DebugLogToFileRemoved("cause err : %d/n", work->currentResult.error);
                break;
            }
            break;
        default:
            callback = Mfw0PunchFailureFeedback;
            FTBL.DebugLogToFileRemoved(
                "cause err : %d : \xa3\xb3\xa4\xc4\xa4\xe1\xa4\xce\xc6\xb0\xba\xee\xa4\xcf\xa4\xca\xa4\xa4\xa4\xcf\xa4\xba/n", work->currentResult.error);
        }
        break;
    }
    if (!callback) {
        callback = Mfw0RepeatFailureFeedback;
        FTBL.DebugLogToFileRemoved("!! cause err : %d/n", work->currentResult.error);
    }
    selection->callback = callback;
    selection->argument = demonstrate;
    return selection;
}

void Mfw0PunchFeedbackSequence(void *data) {
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    KnmnPracticeControl *control = &work->control;
    KnmnFeedbackSelection selection;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100: {
            HLibTaskCallback callback;
            Mfw0SelectPunchFeedback(thr, &selection);
            callback = selection.callback;
            ThrMakeChild(thr, callback, SHEN_NAME4('F', 'S', '2', 'S'), work, 1);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 101, 1, 1);
            break;
        }
        case 101:
            control->dialogueSequence = (Thr *)0;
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

int Mfw0FeedbackHasDemonstration(Thr *thr, int practice) {
    KnmnFeedbackSelection selection;
    switch (practice) {
    case 0:
        Mfw0SelectStepFeedback(thr, &selection);
        break;
    case 1:
        Mfw0SelectPunchFeedback(thr, &selection);
        break;
    case 9:
        Mfw0SelectPunchFeedback(thr, &selection);
        break;
    }
    return selection.argument;
}

void Mfw0FinalFeedbackSequence(void *data) {
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    KnmnPracticeControl *control = &work->control;
    int next = ThrGetUser(thr, 0);
    int stop = ThrGetUser(thr, 1);
    Thr *child;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            if (control->practiceWarning | control->practiceExpired | control->timedAdvice)
                ThrChangeSeq(thr, 101, 1);
            else
                ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrMakeChild(thr, Mfw0PunchFeedbackSequence, SHEN_NAME4('F', 'S', '_', '2'), work, 1);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 101, 1, 1);
            break;
        case 101:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            TrainingSetLcd(&((TrainingWork *)work)->control.fight.lcd.frames, mfw0StepLcd);
#endif
            child = ThrMakeChild(thr, Mfw0LastDemonstrationSequence, SHEN_NAME4('C', 'O', 'E', '3'), work, 1);
            ThrSetUserName(child, 0, next);
            ThrSetUserName(child, 1, stop);
            ThrSetUserName(child, 2, 2);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 102, 1, 1);
            break;
        case 102:
            ThrSetReturnValue(thr, ThrGetChildValue(thr, 1));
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

void Mfw0StepSuccessSequence(void *data) {
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    Thr *child;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TrainingSetLookCamera(work, 9050, SHEN_NAME4('B', 'O', 'X', '_'));
            child = ThrMakeChild(thr, TrainingTurnSequence, SHEN_NAME4('T', 'U', 'R', 'N'), work, 1);
            ThrSetUser(child, 0, MFW0_RYO);
            ThrSetUser(child, 1, MFW0_TKR);
            ThrSetUserName(child, 2, 15);
            ThrSetUserName(child, 3, 10);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 101, 1, 1);
            break;
        case 101:
            TrainingSetLookCamera(work, 9050, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B051");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 102:
            TrainingSetLookCamera(work, MFW0_STEP_SUCCESS_CAMERA, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B052");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 103:
            ThrChangeSeq(thr, 104, 1);
            break;
        case 104:
            child = ThrMakeChild(thr, TrainingMatchPositionSequence, SHEN_NAME4('Y', 'E', 'S', '_'), work, 0);
            ThrSetUser(child, 0, MFW0_RYO);
            ThrSetUser(child, 1, MFW0_TKR);
            ThrSetUserName(child, 2, 15);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 105, 1, 0);
            break;
        case 105:
            TrainingSetLookCamera(work, 9052, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B053");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 106:
            ThrChangeSeq(thr, 107, 1);
            break;
        case 107:
            ThrChangeSeq(thr, 108, 1);
            break;
        case 108:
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

void Mfw0PunchSuccessSequence(void *data) {
    Thr *thr = data;
    int next = ThrGetUser(thr, 2);
    int stop = ThrGetUser(thr, 3);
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
            ThrChangeSeq(thr, 101, 1);
            break;
        case 101:
            ThrMakeChild(thr, Mfw0DemonstrationSequence, SHEN_NAME4('R', 'E', 'P', 'L'), work, 0);
            ThrWaitChildExit(thr, 102, 1, 0);
            break;
        case 102:
            ThrMakeChild(thr, Mfw0SlowDemonstrationSequence, SHEN_NAME4('R', 'E', 'P', '2'), work, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            ThrWaitChildExit(thr, 103, 1, 0);
#else
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 103, 1, 0);
#endif
            break;
        case 103:
            if (control->conversationActive == 0) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                Mfw0PrepareTrainingCharacters((Mfw0WorkPrefix *)work);
#endif
                Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '3'));
            } else {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                Mfw0PrepareTrainingCharacters((Mfw0WorkPrefix *)work);
#endif
                Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '4'));
            }
            ThrWaitAuthor(thr, 104, 0);
            break;
        case 104:
            Mfw0RestoreTrainingCharacters();
            ThrChangeSeq(thr, 126, 1);
            break;
        case 123:
            ThrChangeSeq(thr, 126, 1);
            break;
        case 126:
            TrainingQueueLookCamera(thr, 3, 9070, MFW0_RYO);
            Mfw0RestorePlayerPose(0);
#if SHENMUE_TARGET_S2_DC_EU
            TrainingSpeak(-1, 37, 34, -1, 450);
#else
            TrainingSpeak(-1, 37, 60, -1, 450);
#endif
            ThrWaitSpeakChoice(thr, 127, 1);
            break;
        case 127:
            TrainingKillLookCamera(thr, 3);
            if (ThrGetSpeakChoice(thr) == 37)
                ThrChangeSeq(thr, 128, 1);
            else
                ThrChangeSeq(thr, 133, 1);
            break;
        case 128:
            ThrChangeSeq(thr, 129, 1);
            break;
        case 129:
            TrainingSetLookCamera(work, 9043, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050A022");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 130:
            TrainingSetLookCamera(work, 9042, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_PlayDialogue("0050B105");
            ThrWaitConversation(thr, THR_NEXT_SEQUENCE, 1, 60);
            break;
        case 131:
            ThrChangeSeq(thr, 132, 1);
            break;
        case 132:
            ThrSetReturnValue(thr, next);
            ThrChangeSeq(thr, 142, 1);
            break;
        case 133:
            ThrSetReturnValue(thr, stop);
            if (control->retained5a0 != 0) {
                Mfw0PrepareTrainingCharacters((Mfw0WorkPrefix *)work);
                Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '7'));
            } else {
                Mfw0PrepareTrainingCharacters((Mfw0WorkPrefix *)work);
                Mfw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '7'));
            }
            ThrWaitAuthor(thr, 134, 0);
            break;
        case 134:
            Mfw0RestoreTrainingCharacters();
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

void Mfw0RepeatSuccessSequence(void *data) {
    Thr *thr = data;
    int next = ThrGetUser(thr, 2);
    int stop = ThrGetUser(thr, 3);
    TrainingWork *work = ThrGetWork(thr);
    Thr *child;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            child = ThrMakeChild(thr, Mfw0LastDemonstrationSequence, SHEN_NAME4('C', 'O', 'E', '3'), work, 1);
            ThrSetUserName(child, 0, next);
            ThrSetUserName(child, 1, stop);
            ThrSetUserName(child, 2, 1);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 101, 1, 1);
            break;
        case 101:
            ThrSetReturnValue(thr, ThrGetChildValue(thr, 1));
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

int Mfw0NeedsFacingReset(int practice) {
    int wanted = 0;
    int difference;
    Vector3i rotation;
    if (practice >= 0 && (practice < 2 || practice == 9))
        wanted = mfw0SavedRyoYaw;
    FTBL.GetScenarioCharacterEulerAngles(MFW0_RYO, &rotation, 0x40000000);
    difference = TrainingFacingDifference(wanted, rotation.y);
    if (difference < 0)
        difference = -difference;
    if (difference > 0x2aaa)
        return 1;
    return 0;
}

void Mfw0TrainingSequence(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    Thr *child;
    KnmnPracticeControl *control = &((TrainingWork *)work)->control;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            control->lcdSequence = (Thr *)0;
            ThrChangeSeq(thr, 103, 1);
            break;
        case 103:
            if (control->lcdSequence == (Thr *)0)
                control->lcdSequence = ThrMakeChild(thr, TrainingLcdSequence, SHEN_NAME4('D', 'L', 'C', 'D'), work, 1);
            ThrMakeChild(thr, Mfw0StartTrainingSequence, SHEN_NAME4('S', '0', '0', '0'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            if (work->selector == 1)
                ThrWaitChildResult(thr, 120, 1, 0);
            else
                ThrWaitChildResult(thr, 106, 1, 0);
            break;
        case 106:
            ThrMakeChild(thr, Mfw0IntroductionSequence, SHEN_NAME4('S', '0', '1', '0'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 107, 1, 0);
            break;
        case 107:
            if (ThrGetChildValue(thr, 0) == 62)
                ThrChangeSeq(thr, 112, 1);
            else
                ThrChangeSeq(thr, 109, 1);
            break;
        case 109:
            ThrMakeChild(thr, Mfw0FirstLessonSequence, SHEN_NAME4('S', '0', '2', '0'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 124, 1, 0);
            break;
        case 112:
            ThrMakeChild(thr, Mfw0SecondLessonSequence, SHEN_NAME4('S', '0', '3', '0'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 120, 1, 0);
            break;
        case 115:
            break;
        case 119:
            ThrMakeChild(thr, Mfw0FinalLessonSequence, SHEN_NAME4('S', '0', '5', '0'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 120, 1, 0);
            break;
        case 120:
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.SetRefBoardParamsForCharaById(MFW0_RYO, 1);
            FTBL.SetScenarioReflectorBoardValues(MFW0_RYO, mfw0TrainingReflector);
#endif
            child = ThrMakeChild(thr, Mfw0PracticeDecisionSequence, SHEN_NAME4('W', 'D', 'M', 'A'), work, 0);
            ThrSetUserName(child, 0, 0);
            ThrSetUserName(child, 1, 9);
            ThrSetUserName(child, 2, 10);
            ThrSetUserName(child, 3, 122);
            ThrSetUserName(child, 4, 123);
            ThrSetUserName(child, 5, 120);
            ThrSetUserName(child, 6, 119);
            ThrSetUserName(child, 7, 124);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildSequence(thr, 1, 0);
            break;
        case 122:
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.SetRefBoardParamsForCharaById(MFW0_RYO, 1);
            FTBL.SetScenarioReflectorBoardValues(MFW0_RYO, mfw0TrainingReflector);
#endif
            child = ThrMakeChild(thr, Mfw0PracticeDecisionSequence, SHEN_NAME4('W', 'D', 'M', 'A'), work, 0);
            ThrSetUserName(child, 0, 1);
            ThrSetUserName(child, 1, 10);
            ThrSetUserName(child, 2, MFW0_INVALID);
            ThrSetUserName(child, 3, 123);
            ThrSetUserName(child, 4, 123);
            ThrSetUserName(child, 5, 122);
            ThrSetUserName(child, 6, 119);
            ThrSetUserName(child, 7, 124);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildSequence(thr, 1, 0);
            break;
        case 123:
            ++control->retained5a0;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.SetRefBoardParamsForCharaById(MFW0_RYO, 1);
            FTBL.SetScenarioReflectorBoardValues(MFW0_RYO, mfw0TrainingReflector);
#endif
            child = ThrMakeChild(thr, Mfw0PracticeDecisionSequence, SHEN_NAME4('W', 'D', 'M', 'A'), work, 0);
            ThrSetUserName(child, 0, 9);
            ThrSetUserName(child, 1, 10);
            ThrSetUserName(child, 2, MFW0_INVALID);
            ThrSetUserName(child, 3, 123);
            ThrSetUserName(child, 4, 123);
            ThrSetUserName(child, 5, 123);
            ThrSetUserName(child, 6, 119);
            ThrSetUserName(child, 7, 124);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildSequence(thr, 1, 0);
            break;
        case 124:
            ThrMakeChild(thr, Mfw0FinishTrainingSequence, SHEN_NAME4('S', '1', '0', '0'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 126, 1, 0);
            break;
        case 126:
            ThrMakeChild(thr, Mfw0AwardMoveSequence, SHEN_NAME4('S', '2', '0', '0'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 127, 1, 0);
            break;
        case 127:
            work->active = 0;
            if (control->lcdSequence) {
                ThrKillChild(thr, SHEN_NAME4('D', 'L', 'C', 'D'), 1);
                control->lcdSequence = (Thr *)0;
                FTBL.lcdmInit((void *)0);
                FTBL.CheckHelpIcon(0x800, 0x800, 2);
            }
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0CyclePracticeCamera(void *data) {
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    int camera = ThrGetUser(thr, 0);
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

int Mfw0SelectPracticeCamera(TrainingWork *work, int practice) {
    KnmnPracticeControl *control = &work->control;
    int camera = 0;
    if (!control->changeCamera) {
        return control->practiceCamera;
    } else {
        if (practice >= 0 && (practice <= 3 || practice == 9))
            camera = control->practiceCamera == 9010 ? 9011 : 9010;
        else
            FTBL.EventAssertMessageNullsub("./src/et_toku2.c", MFW0_CAMERA_ASSERT_LINE, "Illigal step number !");
        control->changeCamera = 0;
    }
    return camera;
}

void Mfw0StopCameraSequence(KnmnPracticeControl *control) {
    TrainingKillOtherHandle(&control->cameraSequence, SHEN_NAME4('W', 'D', 'C', 'A'));
}

void Mfw0QueuePracticeCamera(void *data, int cameraArgument) {
    Thr *thr = data;
    int camera = cameraArgument;
    TrainingWork *work = ThrGetWork(thr);
    KnmnPracticeControl *control = &work->control;
    Thr *child;
    if (work->camera != camera) {
        FTBL.DebugLogToFileRemoved("cam old %d new %d\n", work->camera, camera);
        TrainingSetCamera(work, camera);
    }
    Mfw0StopCameraSequence(control);
    child = ThrMakeChild(thr, Mfw0CyclePracticeCamera, SHEN_NAME4('W', 'D', 'C', 'A'), work, 3);
    ThrSetUserName(child, 0, camera);
    control->cameraSequence = child;
}

void Mfw0ResetActors(int practice) {
    if (practice >= 0 && (practice < 2 || practice == 9)) {
        FTBL.EV_AT_SetPos(MFW0_RYO, 0x78000000, &mfw0SavedRyoPosition);
        SetTrainingCharacterYaw(MFW0_RYO, mfw0SavedRyoYaw);
        ClearTrainingMotionFlag(MFW0_RYO);
    }
    if (FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(MFW0_RYO), 0) != 306) {
        ClearTrainingMotionFlag(MFW0_RYO);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_RYO), (Vector3 *)0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 306, 0);
        ClearTrainingMotionFlag(MFW0_RYO);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(MFW0_RYO), 69, 0, 0);
    }
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(MFW0_RYO), 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(MFW0_RYO), 69, 0, 0);
    FTBL.EV_AT_SetPos(MFW0_TKR, 0x78000000, &mfw0SavedTeacherPosition);
    SetTrainingCharacterYaw(MFW0_TKR, mfw0SavedTeacherYaw);
    TrainingSubtractCharacterYaw(MFW0_TKR, 0xd555);
    ClearTrainingMotionFlag(MFW0_TKR);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 0x138b, 0);
}

void Mfw0ClassifyRestart(Thr *thr, int practice) {
    TrainingWork *work = ThrGetWork(thr);
    KnmnPracticeControl *control = &work->control;
    if (work->currentResult.error == 20 && !control->timedAdvice && !control->practiceWarning && !control->practiceExpired &&
        !Mfw0FeedbackHasDemonstration(thr, practice) && !control->advicePending)
        goto normalRestart;
    if (control->advicePending)
        control->restartMotion = 2;
    else
        control->restartMotion = 1;
    goto logRestart;
normalRestart:
    control->restartMotion = 0;
logRestart:
    FTBL.DebugLogToFileRemoved("kn:%d\n", control->restartMotion);
}

void Mfw0PracticeDecisionSequence(void *data) {
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    KnmnPracticeControl *control = &work->control;
    int *count = ThrGetBuffer2Address(thr, 0);
    int *restart = ThrGetBuffer2Address(thr, 1);
    int *reset = ThrGetBuffer2Address(thr, 2);
    int practice = ThrGetUser(thr, 0);
    int firstMove = ThrGetUser(thr, 1);
    int secondMove = ThrGetUser(thr, 2);
    int successSeq = ThrGetUser(thr, 3);
    int repeatSeq = ThrGetUser(thr, 4);
    int restartSeq = ThrGetUser(thr, 5);
    int declineSeq = ThrGetUser(thr, 6);
    int exitSeq = ThrGetUser(thr, 7);
    Thr *child;
    int camera;
    ThrSetDebugId(ThrGetId(thr));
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
            control->cameraSequence = (Thr *)0;
            control->dialogueSequence = (Thr *)0;
            control->timerSequence = (Thr *)0;
            control->adviceSequence = (Thr *)0;
            Mfw0ResetActors(practice);
            FTBL.EV_AT_SetPos(MFW0_TKR, 0x78000000, &mfw0SavedTeacherPosition);
            SetTrainingCharacterYaw(MFW0_TKR, mfw0SavedTeacherYaw);
            TrainingSubtractCharacterYaw(MFW0_TKR, 0xd555);
            ClearTrainingMotionFlag(MFW0_TKR);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 0x138b, 0);
            *reset = 1;
            ThrChangeSeq(thr, 101, 1);
            break;
        case 101:
            control->practiceCamera = Mfw0SelectPracticeCamera(work, practice);
            Mfw0QueuePracticeCamera(thr, control->practiceCamera);
            control->adviceElapsed = 0;
            child = ThrMakeChild(thr, TrainingTimerSequence, SHEN_NAME4('T', 'I', 'M', 'M'), work, 4);
            control->timerSequence = child;
            child = ThrMakeChild(thr, TrainingAdviceTimerSequence, SHEN_NAME4('W', 'A', 'D', 'V'), work, 5);
            control->adviceSequence = child;
            ThrSetUserName(child, 0, practice);
            ThrSetUserName(child, 1, 0);
            control->attempts = 0;
            *count = 0;
            ThrChangeSeq(thr, 102, 1);
            break;
        case 102:
            *restart = 0;
            if (*reset) {
                control->practiceCamera = Mfw0SelectPracticeCamera(work, practice);
                Mfw0QueuePracticeCamera(thr, control->practiceCamera);
                Mfw0ResetActors(practice);
            }
            child = ThrMakeChild(thr, Mfw0PracticeSequence, SHEN_NAME4('W', 'D', 'T', 'P'), work, 0);
            ThrSetUserName(child, 0, firstMove);
            ThrSetUserName(child, 1, secondMove);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 103, 1, 0);
            break;
        case 103:
            if (Mfw0NeedsFacingReset(practice))
                *reset = 1;
            else
                *reset = 0;
            if (work->currentResult.phase == 2 && practice == 9 && control->advicePending)
                *reset = 0;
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
            if (!*reset)
                QueueTrainingReposition(thr, 2, MFW0_RYO, 0, &mfw0SavedRyoPosition);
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
                if (!*reset)
                    ThrChangeSeqSave(thr, 133, 130, 1);
                else
                    ThrChangeSeq(thr, 130, 1);
            } else {
                FTBL.scenCvsCtrlFree((void *)0);
                if (control->dialogueSequence)
                    TrainingKillOtherTreeHandle(&control->dialogueSequence, 0);
                Mfw0StopCameraSequence(control);
                TrainingKillOtherHandle(&control->timerSequence, SHEN_NAME4('T', 'I', 'M', 'M'));
                TrainingKillOtherHandle(&control->adviceSequence, SHEN_NAME4('W', 'A', 'D', 'V'));
                control->result = TrainingResultError(work->results, control->attempts);
                control->resultIndex = TrainingResultNullsub(control->attempts, control->result);
                camera = Mfw0FeedbackHasDemonstration(thr, practice);
                if (control->practiceWarning | control->practiceExpired | control->timedAdvice | camera)
                    ThrChangeSeq(thr, 106, 1);
                else
                    ThrChangeSeq(thr, 114, 1);
            }
            break;
        case 106:
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(MFW0_RYO), 6, 0);
            if (!*reset)
                ThrChangeSeqSave(thr, 133, 107, 1);
            else
                ThrChangeSeq(thr, 107, 1);
            break;
        case 107:
            if (control->practiceExpired && control->attemptedMoves > 8) {
                switch (practice) {
                case 0:
                    TrainingSetLcd(&work->control.fight.lcd.frames, mfw0StepLcd);
                    break;
                case 1:
                    TrainingSetLcd(&work->control.fight.lcd.frames, mfw0PunchLcd);
                    break;
                }
            }
            switch (practice) {
            case 0:
                if (control->practiceWarning | control->practiceExpired | control->timedAdvice) {
                    ThrChangeSeq(thr, 108, 1);
                } else {
                    ThrMakeChild(thr, Mfw0StepFeedbackSequence, SHEN_NAME4('F', 'S', '_', '1'), work, 1);
                    ThrSetChildDone(thr, 1, 0);
                    ThrWaitChildResult(thr, 108, 1, 1);
                }
                break;
            case 1:
                if (control->practiceWarning | control->practiceExpired | control->timedAdvice) {
                    ThrChangeSeq(thr, 109, 1);
                } else {
                    ThrMakeChild(thr, Mfw0PunchFeedbackSequence, SHEN_NAME4('F', 'S', '_', '2'), work, 1);
                    ThrSetChildDone(thr, 1, 0);
                    ThrWaitChildResult(thr, 109, 1, 1);
                }
                break;
            case 9:
                child = ThrMakeChild(thr, Mfw0FinalFeedbackSequence, SHEN_NAME4('F', 'S', '_', 'F'), work, 1);
                ThrSetUserName(child, 0, successSeq);
                ThrSetUserName(child, 1, exitSeq);
                ThrSetChildDone(thr, 1, 0);
                ThrWaitChildResult(thr, 111, 1, 1);
                break;
            }
            break;
        case 108:
            child = ThrMakeChild(thr, Mfw0ExitPracticeSequence, SHEN_NAME4('E', 'A', 'L', 'P'), work, 1);
            ThrSetUserName(child, 0, 1);
            ThrSetUserName(child, 1, restartSeq);
            ThrSetUserName(child, 2, declineSeq);
            ThrSetUserName(child, 3, exitSeq);
            ThrSetUserName(child, 4, practice);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 112, 1, 1);
            break;
        case 109:
            child = ThrMakeChild(thr, Mfw0ExitPracticeSequence, SHEN_NAME4('E', 'A', 'L', 'P'), work, 1);
            ThrSetUserName(child, 0, 1);
            ThrSetUserName(child, 1, restartSeq);
            ThrSetUserName(child, 2, declineSeq);
            ThrSetUserName(child, 3, exitSeq);
            ThrSetUserName(child, 4, practice);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 112, 1, 1);
            break;
        case 111:
            ThrChangeSeq(thr, 112, 1);
            break;
        case 112:
            ThrSetReturnValue(thr, ThrGetChildValue(thr, 1));
            ThrChangeSeq(thr, 113, 1);
            break;
        case 113:
            *reset = 1;
            ThrChangeSeq(thr, 115, 1);
            break;
        case 114:
            switch (practice) {
            case 0:
                child = ThrMakeChild(thr, Mfw0StepFeedbackSequence, SHEN_NAME4('F', 'S', '_', '1'), work, 1);
                control->dialogueSequence = child;
                ThrSetReturnValue(thr, restartSeq);
                break;
            case 1:
                child = ThrMakeChild(thr, Mfw0PunchFeedbackSequence, SHEN_NAME4('F', 'S', '_', '2'), work, 1);
                control->dialogueSequence = child;
                ThrSetReturnValue(thr, restartSeq);
                break;
            case 9:
                child = ThrMakeChild(thr, Mfw0PunchFeedbackSequence, SHEN_NAME4('F', 'S', '_', 'F'), work, 1);
                control->dialogueSequence = child;
                ThrSetReturnValue(thr, restartSeq);
                break;
            }
            ThrChangeSeq(thr, 115, 1);
            break;
        case 115:
            Mfw0ClassifyRestart(thr, practice);
            control->attempts = 0;
            control->adviceElapsed = 0;
            control->advicePending = 0;
            control->timedAdvice = 0;
            control->practiceWarning = 0;
            control->practiceExpired = 0;
            control->consecutiveRepetitions = 0;
            control->previousRepetitions = 0;
            if (ThrGetReturnValue(thr) != restartSeq) {
                ThrChangeSeq(thr, 132, 1);
            } else {
                if (!*reset)
                    ThrChangeSeqSave(thr, 133, 131, 1);
                else
                    ThrChangeSeq(thr, 131, 1);
            }
            break;
        case 116:
            TrainingKillOtherTreeHandle(&control->dialogueSequence, 0);
            Mfw0StopCameraSequence(control);
            TrainingKillOtherHandle(&control->timerSequence, SHEN_NAME4('T', 'I', 'M', 'M'));
            TrainingKillOtherHandle(&control->adviceSequence, SHEN_NAME4('W', 'A', 'D', 'V'));
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(MFW0_RYO), 6, 0);
            ThrWaitFrames(thr, 117, 1, 1);
            break;
        case 117:
            if (!control->firstFailures[practice]) {
                control->repeatedFailures[practice] = 0;
                control->firstFailures[practice] = 1;
            }
            if (work->currentResult.error == 22)
                ThrChangeSeq(thr, 118, 1);
            else
                ThrChangeSeq(thr, 120, 1);
            break;
        case 118:
            TrainingSetLcdOrder(&work->control.fight.lcd.frames, mfw0PunchLcd, 0);
            child = ThrMakeChild(thr, Mfw0PracticeSuccessSequence, SHEN_NAME4('S', 'C', 'M', 'P'), work, 1);
            ThrSetUserName(child, 0, repeatSeq);
            ThrSetUserName(child, 1, exitSeq);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 119, 1, 1);
            break;
        case 119:
            ThrSetReturnValue(thr, ThrGetChildValue(thr, 1));
            work->learnedMove = 1;
            control->restCount = 0;
            ThrChangeSeq(thr, 128, 1);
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
            case 9:
                ThrChangeSeq(thr, 124, 1);
                break;
            }
            break;
        case 121:
            ThrSetReturnValue(thr, successSeq);
            TrainingSetLcdOrder(&work->control.fight.lcd.frames, mfw0StepLcd, 0);
            child = ThrMakeChild(thr, Mfw0StepSuccessSequence, SHEN_NAME4('S', 'S', '_', '1'), work, 1);
            ThrSetUserName(child, 0, control->result);
            ThrSetUserName(child, 1, control->resultIndex);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 127, 1, 1);
            break;
        case 122:
            TrainingSetLcdOrder(&work->control.fight.lcd.frames, mfw0PunchLcd, 0);
            work->learnedMove = 1;
            control->restCount = 0;
            child = ThrMakeChild(thr, Mfw0PunchSuccessSequence, SHEN_NAME4('S', 'S', '_', '2'), work, 1);
            ThrSetUserName(child, 0, control->result);
            ThrSetUserName(child, 1, control->resultIndex);
            ThrSetUserName(child, 2, successSeq);
            ThrSetUserName(child, 3, exitSeq);
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 126, 1, 1);
            break;
        case 123:
            break;
        case 124:
            TrainingSetLcdOrder(&work->control.fight.lcd.frames, mfw0PunchLcd, 0);
            child = ThrMakeChild(thr, Mfw0RepeatedDemonstrationSequence, SHEN_NAME4('R', 'P', '1', '1'), work, 1);
            switch (control->demonstrationCamera) {
            case 0:
                ThrSetUserName(child, 0, 9007);
                ++control->demonstrationCamera;
                break;
            case 1:
                ThrSetUserName(child, 0, 9008);
                ++control->demonstrationCamera;
                break;
            case 2:
                ThrSetUserName(child, 0, 9009);
                control->demonstrationCamera = 0;
                break;
            }
            ThrSetChildDone(thr, 1, 0);
            ThrWaitChildResult(thr, 125, 1, 1);
            break;
        case 125:
            FTBL.EV_EnableCharacterDisplay(MFW0_RYO);
            FTBL.EV_EnableCharacterDisplay(MFW0_TKR);
            ++*count;
            if (*count == 5 || control->timedAdvice) {
                child = ThrMakeChild(thr, Mfw0RepeatSuccessSequence, SHEN_NAME4('S', 'S', '_', 'F'), work, 1);
                ThrSetUserName(child, 0, control->result);
                ThrSetUserName(child, 1, control->resultIndex);
                ThrSetUserName(child, 2, successSeq);
                ThrSetUserName(child, 3, exitSeq);
                ThrSetChildDone(thr, 1, 0);
                ThrWaitChildResult(thr, 126, 1, 1);
            } else {
                ThrSetReturnValue(thr, restartSeq);
                *restart = 1;
                Mfw0ResetActors(practice);
                control->practiceCamera = Mfw0SelectPracticeCamera(work, practice);
                TrainingSetCamera(work, control->practiceCamera);
                ThrChangeSeq(thr, 127, 1);
            }
            break;
        case 126:
            ThrSetReturnValue(thr, ThrGetChildValue(thr, 1));
            ThrChangeSeq(thr, 127, 1);
            break;
        case 127:
            ThrChangeSeq(thr, 128, 1);
            break;
        case 128:
            if (!*restart) {
                control->elapsed = 0;
                ThrChangeSeq(thr, 132, 1);
            } else {
                *reset = 1;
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
            Mfw0StopCameraSequence(control);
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
        Mfw0AssertPosition(ThrGetSeq(thr));
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}
