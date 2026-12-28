#include "syw0_tables.hpp"
#include "syw0_event_dc.h"
void Syw0GateSequence(void *data) {
    Thr *sequence = (Thr *)data;
    TrainingWork *work = (TrainingWork *)ThrGetWork(sequence);
    TrainingStats *control = &work->control;
    int continuation = ThrGetUser(sequence, 0);
    int *wait = ThrGetBuffer2Address(sequence, 0);
    int *previous = ThrGetBuffer2Address(sequence, 1);
    int *retry = ThrGetBuffer2Address(sequence, 2);
    Thr *child;
    EventFunctionTable *table = &FTBL;
    int result, motion;
    shen_name player = SYW0_RYO, dummy = SYW0_KNK;
    ThrSetDebugId(ThrGetId(sequence));
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            if (work->control.fight.fightSuspended) {
                work->control.fight.fightSuspended = 0;
                ResumeTrainingFight(work, SYW0_RYO, *(shen_name *)work->retained610);
                FTBL.check_dead_status(1);
            }
            TrainingSetLcd(&work->control.fight.lcd.frames, syw0ForceLcd);
            *previous = 0;
            *retry = 0;
            control->practiceCamera = 9013;
            ThrWaitFrames(sequence, 100, 1, 10);
            break;
        case 100: {
            FTBL.EV_EventSetUpHelpIcon_0(14, 0);
            FTBL.EV_AT_SetPos(SYW0_RYO, 0x78000000, &syw0PlayerPracticePosition);
            SetTrainingCharacterYaw(SYW0_RYO, syw0PlayerPracticeYaw);
            FTBL.EV_AT_SetPos(SYW0_KNK, 0x78000000, &syw0DummyPracticePosition);
            SetTrainingCharacterYaw(SYW0_KNK, syw0DummyPracticeYaw);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_RYO), 69, 2, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_KNK), 69, 2, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_RYO), 306, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_KNK), 2325, 0);
            ThrChangeSeq(sequence, 101, 1);
            break;
        }
        case 101:
            *wait = 30;
            if (work->control.fight.fightSuspended) {
                ResumeTrainingFight(work, player, dummy);
                if (control->restartMotion == 1)
                    motion = 409;
                else if (control->restartMotion == 2)
                    motion = 408;
                else
                    motion = 0;
                control->restartMotion = 0;
                if (FTBL.vfmDispatchControl(1, SYW0_RYO, 0, -1) == 2)
                    FTBL.vfmDispatchControl(1, SYW0_RYO, (void *)1, 1);
                FTBL.vfmDispatchControl(7, SYW0_RYO, (void *)motion, 1);
                FTBL.vfmDispatchControl(7, SYW0_KNK, (void *)2325, 1);
                FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_KNK), 69, 2, 0);
            } else {
                FTBL.shenStartFGST(10, 10, 0, 0);
                FTBL.vfmDispatchControl(2, 0, "SYW0", 1);
                FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(player), 0, 0, 0, 0, 16);
                FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(player), 0, 0x8000000, 1);
                FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(dummy), 0, 1, 1, 100, 33);
                FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(player), 0, 0x10000, 0);
                FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(dummy), 0, 0x10000, 0);
                FTBL.EV_vfBattleUtil(3, 4, 1);
                FTBL.qteBattleUtil(0, 0, 0, 0, 0);
                FTBL.qteBattleUtil(8, 10, 7, 60, 0);
                FTBL.qteBattleUtil(9, 64, 1280, 0, 0);
                FTBL.qteBattleUtil(1, 0, 0, 0, 0);
                FTBL.qteBattleUtil(2, 0, 0, 0, 0);
                FTBL.vfmQueueFightStart(2, 99, 1.0f, 0, -1);
                FTBL.EV_vfBattleUtil(0, 1, 1);
                FTBL.DebugLogToFileRemoved("QteStart\n");
            }
            control->practiceCamera = Syw0SelectPracticeCamera((TrainingWork *)work, 2);
            Syw0SetTrainingCameraSequence(sequence, control->practiceCamera);
            ThrChangeSeq(sequence, 102, 1);
            break;
        case 102:
            if ((unsigned)(((int (*)(MotionWork *, unsigned int))FTBL.GetMotionAnimationId)(FTBL.scenFindMotionwork(player), 0) - 408) > 1 &&
                !FTBL.cvsHasValidConverseData(0))
                ThrChangeSeq(sequence, 103, 1);
            else if (FTBL.cvsHasValidConverseData(0)) {
                const char *speaker = 0;
                if (((void *(*)(shen_name))FTBL.GetConverseDataForChara)(player)) {
                    speaker = "RYO_";
                }
                if (((void *(*)(shen_name))FTBL.GetConverseDataForChara)(SYW0_SYE)) {
                    speaker = "SYE_";
                }
                if (((void *(*)(shen_name))FTBL.GetConverseDataForChara)(dummy)) {
                    speaker = "KNK_";
                }
            }
            break;
        case 103:
            result = FTBL.qteBattleUtil(4, 0, 0, 0, 0);
            switch (result) {
            case 0: {
                Vector3 a, b;
                if ((FTBL.EV_vfBattleUtil(2, SYW0_RYO, 14) & 0x2500) && (FTBL.EV_vfBattleUtil(2, SYW0_KNK, 0) & 2)) {
                    float frame = FTBL.GetMotionFrame(FTBL.scenFindMotionwork(SYW0_KNK), 0);
                    if (frame > ((float (*)(MotionWork *, unsigned int))FTBL.GetMotionSplitFrame)(FTBL.scenFindMotionwork(SYW0_KNK), 0) + 2.0f) {
                        FTBL.qteBattleUtil(3, 0, 0, 0, 0);
                        break;
                    }
                }
                FTBL.GetCharaPosition(SYW0_RYO, -1, &a, 0x40000000);
                FTBL.GetCharaPosition(SYW0_KNK, -1, &b, 0x40000000);
                if (FTBL.CalculatePlanarDistanceBetweenPoints(&a, &b) > 2.6f)
                    ThrChangeSeq(sequence, 107, 1);
                if (*wait) {
                    if (--*wait == 10) {
                        FTBL.vfmDispatchControl(1, SYW0_RYO, (void *)2, 1);
                    }
                    if (*wait == 10) {
                        switch ((int)FTBL.GetRandomNumberInRange(3)) {
                        case 0:
                            FTBL.EV_PlayDialogue("0064E005");
                            break;
                        case 1:
                            FTBL.EV_PlayDialogue("0064E006");
                            break;
                        case 2:
                            FTBL.EV_PlayDialogue("0064E007");
                            break;
                        }
                    }
                    if (!*wait) {
                        FTBL.DebugLogToFileRemoved("Punch!\n");
                        FTBL.vfmDispatchControl(7, SYW0_KNK, (void *)2326, 1);
                    }
                }
                break;
            }
            case 1:
                TrainingSetLcd(&work->control.fight.lcd.frames, syw0ForceLcd);
                ThrWaitFrames(sequence, 104, 1, 10);
                FTBL.vfmDispatchControl(7, SYW0_RYO, (void *)0x8000048, 1);
                break;
            case -1:
                ThrChangeSeq(sequence, 107, 1);
                break;
            }
            break;
        case 104:
            Syw0ClearPracticeCamera(control);
            if (work->control.fight.fightSuspended) {
                work->control.fight.fightSuspended = 0;
                ResumeTrainingFight(work, player, dummy);
                FTBL.check_dead_status(1);
            } else {
                work->control.fight.fightSuspended = 0;
                FTBL.check_dead_status(1);
            }
            ThrWaitFrames(sequence, 105, 1, 2);
            break;
        case 105:
            FTBL.QueueExtraTelop("\263\260\314\347\304\272\311\252", 99);
            Syw0PrepareAuthorCharacters(work);
            FTBL.EV_authSceneCtrl(-11);
            Syw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '5'));
            ThrMakeChild(sequence, Syw0AwardSequence, SHEN_NAME4('T', 'E', 'L', 'P'), work, 0);
            ThrWaitAuthor(sequence, 106, 0);
            break;
        case 106:
            Syw0RestoreTrainingCharacters();
            ThrWaitFrames(sequence, 112, 1, 2);
            break;
        case 107:
            if (!*retry) {
                child = ThrMakeChild(sequence, Syw0AdviceFeedback, SHEN_NAME4('F', 'S', '4', 'S'), work, 1);
                ThrSetUserName(child, 0, *previous);
                switch (*previous) {
                case 0:
                    (*previous)++;
                    break;
                case 1:
                    (*previous)++;
                    break;
                default:
                    *previous = 0;
                    break;
                }
                *retry = 1;
            } else
                --*retry;
            ThrWaitMotion(sequence, 108, 1, player);
            break;
        case 108:
            ThrWaitFrames(sequence, 109, 1, 30);
            break;
        case 109:
            TrainingSuspendFight(work, player, dummy);
            ThrWaitFrames(sequence, 110, 1, 5);
            break;
        case 110:
            QueueTrainingReposition(sequence, 2, SYW0_RYO, 0, &syw0PlayerPracticePosition);
            QueueTrainingReposition(sequence, 6, SYW0_KNK, 1, &syw0DummyPracticePosition);
            ThrWaitFrames(sequence, 111, 1, 1);
            break;
        case 111:
            if (!TrainingIsRepositioning((TrainingWork *)work, 0) && !TrainingIsRepositioning((TrainingWork *)work, 1)) {
                control->restartMotion = 1;
                ThrChangeSeq(sequence, 101, 1);
            }
            break;
        case 112:
            Syw0ClearPracticeCamera(control);
            if (work->control.fight.fightSuspended) {
                work->control.fight.fightSuspended = 0;
                ResumeTrainingFight(work, player, dummy);
                FTBL.check_dead_status(1);
            } else {
                work->control.fight.fightSuspended = 0;
                FTBL.check_dead_status(1);
            }
            ThrSetReturnValue(sequence, continuation);
            ThrReturnToParent(sequence, 1);
            FTBL.qteBattleUtil(5, 0, 0, 0, 0);
            ThrKillTree(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));
}
shen_name syw0AuthorCharacters[] = {SYW0_SYE, SYW0_KNK, SYW0_KSM, SYW0_KSY, -1};
char syw0Package[] = "SYW0";
Vector3 syw0SmokePositions[2] = SYW0_SMOKE_POSITIONS_VALUES;
Vector3 syw0WeightPos = SYW0_PLAYER_WEIGHT_POSITION_VALUES;
Vector3 syw0WeightStudent = SYW0_OPPONENT_WEIGHT_POSITION_VALUES;
Vector3 syw0WeightDummy = SYW0_DUMMY_WEIGHT_POSITION_VALUES;
Vector3 syw0WeightTeacher = SYW0_TEACHER_WEIGHT_POSITION_VALUES;
int syw0WeightPlayerYaw = 49152;
int syw0WeightStudentYaw = 16384;
int syw0WeightDummyYaw = 16384;
int syw0WeightTeacherYaw = 32768;
Vector3 syw0ForcePos = SYW0_PLAYER_FORCE_POSITION_VALUES;
Vector3 syw0ForceStudent = SYW0_OPPONENT_FORCE_POSITION_VALUES;
Vector3 syw0ForceDummy = SYW0_DUMMY_FORCE_POSITION_VALUES;
Vector3 syw0ForceTeacher = SYW0_TEACHER_FORCE_POSITION_VALUES;
int syw0ForcePlayerYaw = 0;
int syw0ForceStudentYaw = 32768;
int syw0ForceDummyYaw = 32768;
int syw0ForceTeacherYaw = 49152;
Vector3 syw0PlayerPracticePosition = SYW0_GATE_PLAYER_POSITION_VALUES;
Vector3 syw0DummyPracticePosition = SYW0_GATE_OPPONENT_POSITION_VALUES;
Vector3 syw0GateDummy = SYW0_DUMMY_FORCE_POSITION_VALUES;
Vector3 syw0GateTeacher = SYW0_TEACHER_FORCE_POSITION_VALUES;
int syw0PlayerPracticeYaw = 0;
int syw0DummyPracticeYaw = 32768;
int syw0GateDummyYaw = 32768;
int syw0GateTeacherYaw = 49152;
Vector3i syw0SparRotation = {0, 0, 0}, syw0TeacherRotation = {0, 32768, 0};
Syw0ClipPoint syw0RainClip[] = SYW0_RAIN_CLIP_VALUES;
Syw0ClipPoint syw0ParticleClip[] = SYW0_PARTICLE_CLIP_VALUES;
Vector3 syw0DemoWeight = SYW0_DEMONSTRATION_WEIGHT_POSITION_VALUES;
Vector3i syw0DemoWeightRotation = {0, 61895, 0};
Vector3 syw0DemoForce = SYW0_DEMONSTRATION_FORCE_POSITION_VALUES;
Vector3i syw0DemoForceRotation = {0, 61895, 0};
unsigned char syw0WeightLcd[194] = SYW0_WEIGHT_LCD_VALUES;
unsigned char syw0ForceLcd[194] = SYW0_FORCE_LCD_VALUES;
Vector3 syw0FirePositions[10] __attribute__((section(".bss")));
unsigned syw0FireEffect __attribute__((section(".bss")));
EventDateTime syw0SavedDateTime __attribute__((section(".bss")));
unsigned syw0SmokeEffects[2];
