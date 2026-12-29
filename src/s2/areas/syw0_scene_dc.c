#include "syw0_event_dc.h"
void Syw0Start(int entry) {
    HLibTask *task;
    Syw0Work *work;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.GetCurrentDateTime((DateTime *)&syw0SavedDateTime);
    FTBL.shenSetTimeSimulationTo(0);
    task = FTBL.HLib_EnqueueTaskWithParameter(Syw0RootCallback, 4, 11, sizeof(Syw0Work), SYW0_TASK);
    work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->selector = entry;
    work->state = 0;
    work->frames = 0;
    work->opponent = SYW0_KNK;
    syw0FireEffect = 0;
    work->characters = Queue_EVT_AT_ReadChr(task, syw0Characters);
    Syw0LoadResources(work);
    QueueEventAbort(3, Syw0Abort, work, 36000);
    FTBL.DebugLogToFileRemoved("wd : %x\n", work);
    FTBL.DebugLogToFileRemoved("htask : %x\n", work->task);
    FTBL.DebugLogToFileRemoved("End of initialyze\n");
}
void Syw0LoadResources(Syw0Work *work) {
    if (FTBL.IsFightActive())
        FTBL.check_dead_status(1);
    work->motions[0] = 0;
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "SYW0", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "SYW0", 0, 0);
    FTBL.CreateEventCharacter(3, 0, SYW0_BASE);
    FTBL.EV_FreeAuthorPak(1, "0064");
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0064A000");
    FTBL.flddSetPointFlagOnGrid(SYW0_GRID, 0);
    FTBL.flddSetPointFlagOnGrid(SYW0_AREA, 1);
    FTBL.SetMapControlStatusFlag(0, 1);
    FTBL.SetWeatherUpdateEnabledTo(1);
    FTBL.RefreshWeatherForCurrentTime(0);
    FTBL.UpdateWeather();
    Syw0CreateFire();

    if (syw0SavedDateTime.hour >= 19)
        Syw0Lighting(1);
    else
        Syw0Lighting(0);
    FTBL.FinishLoading();
    FTBL.SetRenderClockAndCompassTo(1);
}
void Syw0SetupCharacters(Syw0Work *work) {
    Vector3i left, right;
    FTBL.EV_EnableCharacterDisplay(SYW0_RYO);
    FTBL.EV_EnableCharacterDisplay(SYW0_SYE);
    FTBL.EV_DisableCharacterDisplay(SYW0_KNK);
    EVT_AT_SetPos(SYW0_BASE, SYW0_INVALID, 332.3f, 126.97f, 234.3f, 0);
    EVT_AT_SetAngY(SYW0_BASE, SYW0_INVALID, 0, 0);
    FTBL.AT_SetLocalBaseChara(SYW0_RYO, SYW0_BASE);
    FTBL.AT_SetLocalBaseChara(SYW0_SYE, SYW0_BASE);
    FTBL.AT_SetLocalBaseChara(SYW0_KNK, SYW0_BASE);
    EVT_AT_SetMot(SYW0_RYO, 306, 0, 1, 0x40000000, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "SYW0", 0, 0);
    FTBL.LoadBlurModelForCharacter_0(SYW0_RYO, "RYO_B.MT7", 1);
    FTBL.LoadBlurModelForCharacter_0(SYW0_SYE, "SYE_B.MT7", 1);
    FTBL.LoadBlurModelForCharacter_0(SYW0_KNK, "KNK_B.MT7", 1);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SYW0_RYO), 1);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SYW0_SYE), 1);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SYW0_KNK), 1);

    left.x = 0;
    left.y = 16384;
    left.z = 0;
    right.x = 0;
    right.y = 49152;
    right.z = 0;
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('d', 'r', '1', 'L'), 0x38000000, &left, 0);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('d', 'r', '1', 'R'), 0x38000000, &right, 0);
}
void Syw0Abort(void *data) {
    Syw0Cleanup(data);
}
void Syw0Cleanup(Syw0Work *work) {
    int i;
    CancelEventAbort(3);
    FTBL.EV_stepSetFlags(133, 0);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SYW0_RYO), 0);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SYW0_SYE), 0);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SYW0_KNK), 0);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SYW0_RYO));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SYW0_SYE));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SYW0_KNK));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SYW0_KSY));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SYW0_KSM));
    ET_AT_KillWork(work->characters);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScenarioCharacterKillMode(SYW0_BASE, 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_RYO), 71, 0, 0);
    if (syw0FireEffect) {
        FTBL.FreeParticleEffect(4, syw0FireEffect);
        syw0FireEffect = 0;
    }
    FTBL.flddSetPointFlagOnGrid(SYW0_AREA, 0);
    FTBL.flddSetPointFlagOnGrid(SYW0_GRID, 1);

    for (i = 0; work->motions[i]; ++i)
        FTBL.DeleteMotion(work->motions[i]);
    FTBL.EV_FreeAuthorPak(0, "0064");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "SYW0", 0, 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "WB00", 0, 0);
    FTBL.shenSetTimeSimulationTo(1);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    FTBL.EV_SetPlayerFlag(16, 16, 85);
    FTBL.EV_SetPlayerFlag(16, 17, 85);
    FTBL.EV_SetPlayerFlag(16, 18, 85);
    FTBL.EV_SetPlayerFlag(16, 19, 85);
    FTBL.EV_SetPlayerFlag(16, 20, 85);
    FTBL.EV_SetPlayerFlag(16, 21, 85);
    FTBL.EV_SetPlayerFlag(16, 22, 85);
    FTBL.EV_SetPlayerFlag(16, 23, 85);
    FTBL.EV_SetPlayerFlag(16, 24, 85);
    FTBL.EV_SetPlayerFlag(16, 25, 85);
    FTBL.EV_SetPlayerFlag(16, 26, 85);
    FTBL.EV_SetPlayerFlag(16, 27, 85);
    FTBL.EV_SetPlayerFlag(16, 28, 85);
    FTBL.EV_SetPlayerFlag(16, 29, 85);
    FTBL.EV_SetPlayerFlag(16, 30, 85);
    FTBL.EV_SetPlayerFlag(16, 31, 85);
    if (FTBL.EV_GetShenmueFlag(0x431))
        FTBL.EV_scenQueueLoad(g_actNumber, SYW0_RETURN, 0);
    else {
        EventDateTime time;
        FTBL.GetCurrentDateTime((DateTime *)&time);
        if (time.hour >= 8)
            ++time.day;
        time.hour = 8;
        time.minute = 0;
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
        FTBL.EV_stepSetFlags(100, 0);
        FTBL.SetSceneInfos(3, SYW0_NEXT_SCENE, 0);
        FTBL.StartShowScreenOfId(4);
    }
}
void Syw0RootCallback(void *data) {
    Syw0Work *work = data;
    switch (work->state) {
    case 0:
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SYW0_RYO));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SYW0_SYE));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SYW0_KNK));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SYW0_KSY));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SYW0_KSM));

        FTBL.QueueExtraTelop("\xb3\xb0\xcc\xe7\xc4\xba\xc9\xaa", 99);
        SetEventAbortFlags(3, 4);
        Syw0SetupCharacters(work);
        work->sequence = ThrCreate(Syw0TrainingSequence, SYW0_SEQUENCE, work);
        work->active = 1;
        FTBL.DebugLogToFileRemoved("MODE_INIT2\n");
        work->state = 1;
        break;
    case 1:
        FTBL.DebugLogToFileRemoved("MODE_MAIN\n");
        work->state = 2;
        break;
    case 2:
        if (!work->active) {
            FTBL.DebugLogToFileRemoved("MODE_MAIN2\n");
            work->state = 3;
        }
        break;
    case 3:
        FTBL.DebugLogToFileRemoved("MODE_EXIT\n");
        work->state = 4;
        break;
    case 4:
        FTBL.DebugLogToFileRemoved("MODE_EXIT2\n");
        work->state = 5;
        break;
    case 5:
        Syw0Cleanup(work);
        break;
    default:
        FTBL.DebugLogToFileRemoved("mode error ! : %d\n", work->state);
        FTBL.EventAssertNullsub("./src/et_syuei.c", 571);
        break;
    }
}
void Syw0TrainingSequence(void *data) {
    Thr *thr = data;
    Syw0Work *work = ThrGetWork(thr);
    TrainingStats *control = &work->control;
    Thr *child;
    Vector3 position;
    Vector3i rotation;
    EventDateTime time;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            work->control.fight.fightSuspended = 0;
            control->lcdSequence = 0;
            control->firstFailures[0] = 0;
            control->firstFailures[1] = 0;
            control->firstFailures[2] = 0;
            work->greeting = 0;
            work->learnedMove = 0;
            work->finished = 0;
            control->restCount = 0;
            control->elapsed = 0;
            control->conversationActive = 0;
            control->retained5a0 = 0;
            control->demonstrationCamera = 0;
            TrainingClearFailures((TrainingWork *)work);
            if (!control->lcdSequence)
                control->lcdSequence = ThrMakeChild(thr, TrainingLcdSequence, SHEN_NAME4('D', 'L', 'C', 'D'), work, 1);
            Syw0CreateSmoke();
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"WB00", 0);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
            FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "WB00", 0, 0);
            FTBL.SetObjectFlagByIndex(2, 0);
            FTBL.SetObjectFlagByIndex(5, 0);
            FTBL.PushGlobalLightingProgram();
            FTBL.EV_LoadAudio("0064A000", 0);
            switch (work->selector) {
            case 98:
                FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
                ThrChangeSeq(thr, 108, 1);
                break;
            case 99:
                FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
                ThrChangeSeq(thr, 112, 1);
                break;
            default:
                ThrChangeSeq(thr, 100, 1);
                break;
            }
            break;
        case 100:
            ThrChangeSeq(thr, 102, 1);
            break;
        case 102:
            Syw0PrepareAuthorCharacters(work);
            Syw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '0'));
            ThrWaitAuthor(thr, 103, 0);
            break;
        case 103:
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "WB00", 0, 0);
            Syw0RestoreTrainingCharacters();
            FTBL.EV_SetCinemaBarVisibility(1, 1);
            ThrWaitFrames(thr, 104, 1, 32);
            break;
        case 104:
            FTBL.UpdateWeatherForMinute(1, 0, 0, 0);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"WBK1", 0);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
            FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "WBK1", 0, 0);
            FTBL.PushGlobalLightingProgram();
            Syw0PrepareAuthorCharacters(work);
            Syw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '6'));
            ThrWaitAuthor(thr, 105, 0);
            break;
        case 105:
            FTBL.UpdateWeatherForMinute(1, 1, 0, 0);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "WBK1", 0, 0);
            FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SYW0_RYO));
            FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SYW0_SYE));
            FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SYW0_KNK));
            FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SYW0_KSY));
            FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SYW0_KSM));
            FTBL.EV_SetCinemaBarVisibility(1, 1);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"WB00", 0);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
            FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "WB00", 0, 0);
            FTBL.SetObjectFlagByIndex(2, 0);
            FTBL.SetObjectFlagByIndex(5, 0);
            FTBL.PushGlobalLightingProgram();
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SYW0_RYO));
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SYW0_SYE));
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SYW0_KNK));
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SYW0_KSY));
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SYW0_KSM));
            Syw0RestoreTrainingCharacters();
            ThrWaitFrames(thr, 106, 1, 32);
            break;
        case 106:
            Syw0PrepareAuthorCharacters(work);
            Syw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '1'));
            ThrWaitAuthor(thr, 107, 0);
            break;
        case 107:
            Syw0RestoreTrainingCharacters();
            ThrWaitFrames(thr, 108, 1, 1);
            break;
        case 108:
            ThrMakeChild(thr, Syw0SparringSequence, SHEN_NAME4('B', 'S', 'B', 'T'), work, 0);
            ThrWaitChildExit(thr, 109, 1, 0);
            break;
        case 109:
            ThrChangeSeq(thr, 110, 1);
            break;
        case 110:
            Syw0PrepareAuthorCharacters(work);
            Syw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '2'));
            ThrWaitAuthor(thr, 111, 0);
            break;
        case 111:
            Syw0RestoreTrainingCharacters();
            ThrWaitFrames(thr, 112, 1, 1);
            break;
        case 112:
            FTBL.GetCharaPosition(SYW0_RYO, -1, &position, 0x40000000);
            FTBL.GetScenarioCharacterEulerAngles(SYW0_RYO, &rotation, 0x40000000);
            FTBL.AT_SetLocalBaseChara(SYW0_RYO, -1);
            FTBL.EV_AT_SetPos(SYW0_RYO, 0x78000000, &position);
            FTBL.EV_AT_SetAngY_0(SYW0_RYO, 0x78000000, &rotation, 0);
            FTBL.GetScenarioCharacterEulerAngles(SYW0_SYE, &rotation, 0x40000000);
            FTBL.GetCharaPosition(SYW0_SYE, -1, &position, 0x40000000);
            FTBL.AT_SetLocalBaseChara(SYW0_SYE, -1);
            FTBL.EV_AT_SetPos(SYW0_SYE, 0x78000000, &position);
            FTBL.EV_AT_SetAngY_0(SYW0_SYE, 0x78000000, &rotation, 0);
            FTBL.GetScenarioCharacterEulerAngles(SYW0_KNK, &rotation, 0x40000000);
            FTBL.GetCharaPosition(SYW0_KNK, -1, &position, 0x40000000);
            FTBL.AT_SetLocalBaseChara(SYW0_KNK, -1);
            FTBL.EV_AT_SetPos(SYW0_KNK, 0x78000000, &position);
            FTBL.EV_AT_SetAngY_0(SYW0_KNK, 0x78000000, &rotation, 0);

            FTBL.EV_EnableCharacterDisplay(SYW0_RYO);
            FTBL.EV_EnableCharacterDisplay(SYW0_SYE);
            FTBL.EV_DisableCharacterDisplay(SYW0_KNK);
            FTBL.EV_AT_SetPos(SYW0_SYE, 0x78000000, &syw0WeightTeacher);
            SetTrainingCharacterYaw(SYW0_SYE, syw0WeightTeacherYaw);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 8841, 0);
            ClearTrainingMotionFlag(SYW0_SYE);
            ThrChangeSeq(thr, 114, 1);
            break;
        case 113:
            ThrChangeSeq(thr, 120, 1);
            break;
        case 120:
            Syw0PrepareAuthorCharacters(work);
            Syw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '3'));
            ThrWaitAuthor(thr, 121, 0);
            break;
        case 121:
            Syw0RestoreTrainingCharacters();
            ThrWaitFrames(thr, 114, 1, 32);
            break;
        case 114:
            child = ThrMakeChild(thr, Syw0PracticeDecisionSequence, SHEN_NAME4('W', 'D', 'M', 'A'), work, 0);
            ThrSetUserName(child, 0, 0);
            ThrSetUserName(child, 1, 5);
            ThrSetUserName(child, 2, -1);
            ThrSetUserName(child, 3, 115);
            ThrSetUserName(child, 4, 116);
            ThrSetUserName(child, 5, 114);
            ThrSetUserName(child, 6, 113);
            ThrSetUserName(child, 7, 126);
            FTBL.EV_AT_SetPos(SYW0_SYE, 0x78000000, &syw0WeightTeacher);
            SetTrainingCharacterYaw(SYW0_SYE, syw0WeightTeacherYaw);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 8841, 0);
            ClearTrainingMotionFlag(SYW0_SYE);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildSequence(thr, 1, 0);
            break;
        case 115:
            child = ThrMakeChild(thr, Syw0PracticeDecisionSequence, SHEN_NAME4('W', 'D', 'M', 'A'), work, 0);
            ThrSetUserName(child, 0, 1);
            ThrSetUserName(child, 1, 6);
            ThrSetUserName(child, 2, -1);
            ThrSetUserName(child, 3, 116);
            ThrSetUserName(child, 4, 116);
            ThrSetUserName(child, 5, 115);
            ThrSetUserName(child, 6, 113);
            ThrSetUserName(child, 7, 126);
            FTBL.EV_AT_SetPos(SYW0_SYE, 0x78000000, &syw0WeightTeacher);
            SetTrainingCharacterYaw(SYW0_SYE, syw0WeightTeacherYaw);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 8841, 0);
            ClearTrainingMotionFlag(SYW0_SYE);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildSequence(thr, 1, 0);
            break;
        case 116:
            child = ThrMakeChild(thr, Syw0PracticeDecisionSequence, SHEN_NAME4('W', 'D', 'M', 'A'), work, 0);
            ThrSetUserName(child, 0, 2);
            ThrSetUserName(child, 1, 7);
            ThrSetUserName(child, 2, -1);
            ThrSetUserName(child, 3, 118);
            ThrSetUserName(child, 4, 118);
            ThrSetUserName(child, 5, 116);
            ThrSetUserName(child, 6, 113);
            ThrSetUserName(child, 7, 117);
            FTBL.EV_AT_SetPos(SYW0_SYE, 0x78000000, &syw0ForceTeacher);
            SetTrainingCharacterYaw(SYW0_SYE, syw0ForceTeacherYaw);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 8841, 0);
            ClearTrainingMotionFlag(SYW0_SYE);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildSequence(thr, 1, 0);
            break;

        case 117:
            Syw0Advice(2);
            child = ThrMakeChild(thr, Syw0GateSequence, SHEN_NAME4('W', 'Q', 'T', 'E'), work, 0);
            ThrSetUserName(child, 0, 118);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildSequence(thr, 1, 0);
            break;
        case 118:
            ThrChangeSeq(thr, 119, 1);
            break;
        case 119:
            if (work->control.fight.fightSuspended) {
                work->control.fight.fightSuspended = 0;
                ResumeTrainingFight((TrainingWork *)work, SYW0_RYO, work->opponent);
                FTBL.check_dead_status(1);
            }
            FTBL.AT_SetLocalBaseChara(SYW0_RYO, SYW0_BASE);
            FTBL.AT_SetLocalBaseChara(SYW0_KNK, SYW0_BASE);
            FTBL.AT_SetLocalBaseChara(SYW0_SYE, SYW0_BASE);
            FTBL.ProcessAicaCommand(2720, 120);
            ThrChangeSeq(thr, 127, 1);
            break;
        case 126:
            ThrMakeChild(thr, Syw0AwardSequence, SHEN_NAME4('T', 'E', 'L', 'P'), work, 0);
            ThrWaitChildExit(thr, 127, 1, 0);
            break;
        case 127:
            switch (work->selector) {
            case 98:
            case 99:
                if (control->lcdSequence) {
                    ThrKillChild(thr, SHEN_NAME4('D', 'L', 'C', 'D'), 1);
                    control->lcdSequence = 0;
                    FTBL.lcdmInit(0);
                    FTBL.CheckHelpIcon(2048, 2048, 2);
                }
                ThrChangeSeq(thr, 0, 1);
                break;
            default:
                if (syw0SavedDateTime.hour < 19 && FTBL.EV_GetShenmueFlag(1073))
                    ThrChangeSeq(thr, 128, 1);
                else {
                    FTBL.GetCurrentDateTime((DateTime *)&time);
                    ++time.hour;
                    FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
                    ThrChangeSeq(thr, 129, 1);
                }
            }
            break;
        case 128:
            ThrMakeChild(thr, Syw0NightSequence, SYW0_NIGHT, work, 0);
            ThrWaitChildExit(thr, 129, 1, 0);
            break;
        case 129:
            Syw0FreeSmoke();
            work->active = 0;
            if (control->lcdSequence) {
                ThrKillChild(thr, SHEN_NAME4('D', 'L', 'C', 'D'), 1);
                control->lcdSequence = 0;
                FTBL.lcdmInit(0);
                FTBL.CheckHelpIcon(2048, 2048, 2);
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
void Syw0LookAt(shen_name actor, shen_name target, int frames) {
    Vector3 position;
    FTBL.GetCharaPosition(target, 5, &position, 0x40000000);
    FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(actor), &position, frames, 2);
}
void Syw0RestoreAlpha(void *data) {
    FTBL.EV_SetCharacterAlphaEnabled(SYW0_SYE, 0);
    FTBL.HLib_DestroyCurrentTask();
}
void Syw0FirstDemonstrationSequence(void *data) {
    Thr *thr = data;
    int *frame = ThrGetBuffer1Address(thr, 0);
    Vector3i rotation;
    ThrSetDebugId(ThrGetId(thr));
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            FTBL.SetFightStateFlags();
            ThrWaitFrames(thr, 100, 1, 2);
            break;
        case 100:
            FTBL.EV_SetCharaControllerFlags(SYW0_RYO, 2, 0);
            FTBL.EV_SetCharaControllerFlags(SYW0_RYO, 3, 0);
            FTBL.EV_SetCharaControllerFlags(SYW0_SYE, 2, 0);
            FTBL.EV_SetCharaControllerFlags(SYW0_SYE, 3, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_RYO), 69, 2, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 69, 2, 0);
            FTBL.figpAssignModeFor(SYW0_RYO, 0);
            FTBL.figpAssignModeFor(SYW0_SYE, 0);
            FTBL.EV_AT_SetPos(SYW0_RYO, 0x78000000, &syw0DemoWeight);
            FTBL.EV_AT_SetPos(SYW0_SYE, 0x78000000, &syw0DemoWeight);
            FTBL.EV_AT_SetAngY_0(SYW0_RYO, 0x78000000, &syw0DemoWeightRotation, 0);
            FTBL.EV_AT_SetAngY_0(SYW0_SYE, 0x78000000, &syw0DemoWeightRotation, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_RYO), 0, 3);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_SYE), 0, 3);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_RYO), 0, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_SYE), 0, 0);
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SYW0_RYO), 55, 2);
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SYW0_SYE), 55, 2);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_RYO), 71, 0, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 71, 0, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_RYO), 2321, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 2323, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_RYO), 1, 1, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_RYO), 1, 0, 0);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SYW0_RYO), 1, (void *)syw0Open, 1);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SYW0_RYO), 0, (void *)syw0Open, 1);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_SYE), 1, 1, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_SYE), 1, 0, 0);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SYW0_SYE), 1, (void *)syw0Strike, 1);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SYW0_SYE), 0, (void *)syw0Closed, 1);
            FTBL.toggleOsagFlags(FTBL.ctrlGetCharaByName(SYW0_RYO));
            FTBL.toggleOsagFlags(FTBL.ctrlGetCharaByName(SYW0_SYE));
            FTBL.mtwkSetUseEnvFlag(1);
            EVT_AT_SetVoice("0064B007", 120);
            EVT_AT_SetVoice("0064A006", 150);
            EVT_AT_SetCam(9053, SYW0_RYO, SYW0_RYO, 0, 0, 0);
            FTBL.EV_SetCinemaBarVisibility(1, 5);
            *frame = 0;
            ThrChangeSeq(thr, 102, 0);
            break;
        case 102:
            switch (*frame) {
            case 1:
                FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SYW0_RYO), 55, 2);
                FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SYW0_SYE), 55, 2);
                Syw0LookAt(SYW0_RYO, SYW0_SYE, 1);
                Syw0LookAt(SYW0_SYE, SYW0_RYO, 1);
                FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(SYW0_RYO), 1, 5, 1);
                break;
            case 79:
            case 84:
                break;
            case 82:
                FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(SYW0_RYO), 11, 5, 1);
                break;
            case 110:
            case 130:
            case 150:
                Syw0LookAt(SYW0_RYO, SYW0_SYE, 5);
                Syw0LookAt(SYW0_SYE, SYW0_RYO, 5);
                break;
            case 185:
                FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(SYW0_RYO), 0, 5, 1);
                break;
            }
            if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 65, 1, 0))
                ThrChangeSeq(thr, 103, 1);
            break;
        case 103:
            FTBL.EV_SetCinemaBarVisibility(0, 5);
            FTBL.GetScenarioCharacterEulerAngles(SYW0_RYO, &rotation, 0x40000000);
            rotation.y = 49152;
            FTBL.EV_AT_SetAngY_0(SYW0_RYO, 0x78000000, &rotation, 0);
            FTBL.GetScenarioCharacterEulerAngles(SYW0_SYE, &rotation, 0x40000000);
            rotation.y = 16384;
            FTBL.EV_AT_SetAngY_0(SYW0_SYE, 0x78000000, &rotation, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_RYO), 0, 1, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_RYO), 0, 0, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_SYE), 0, 1, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_SYE), 0, 0, 0);
            FTBL.SetFightFrame(1);
            FTBL.EV_vfBattleUtil(4, 1, 0);
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(SYW0_RYO), 2);
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(SYW0_SYE), 2);

            FTBL.camCtrlSetState(10);
            FTBL.HLib_EnqueueTaskWithoutParameter(Syw0RestoreAlpha, 5, 11, SYW0_TASK);
            ThrChangeSeq(thr, 104, 1);
            break;
        case 104:
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
    ++*frame;
}
void Syw0SecondDemonstrationSequence(void *data) {
    Thr *thr = data;
    int *frame = ThrGetBuffer1Address(thr, 0);
    Vector3i rotation;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            FTBL.SetFightStateFlags();
            ThrWaitFrames(thr, 100, 1, 2);
            break;
        case 100:
            FTBL.EV_SetCharaControllerFlags(SYW0_RYO, 2, 0);
            FTBL.EV_SetCharaControllerFlags(SYW0_RYO, 3, 0);
            FTBL.EV_SetCharaControllerFlags(SYW0_SYE, 2, 0);
            FTBL.EV_SetCharaControllerFlags(SYW0_SYE, 3, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_RYO), 69, 2, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 69, 2, 0);
            FTBL.figpAssignModeFor(SYW0_RYO, 0);
            FTBL.figpAssignModeFor(SYW0_SYE, 0);
            FTBL.EV_AT_SetPos(SYW0_RYO, 0x78000000, &syw0DemoForce);
            FTBL.EV_AT_SetPos(SYW0_SYE, 0x78000000, &syw0DemoForce);
            FTBL.EV_AT_SetAngY_0(SYW0_RYO, 0x78000000, &syw0DemoForceRotation, 0);
            FTBL.EV_AT_SetAngY_0(SYW0_SYE, 0x78000000, &syw0DemoForceRotation, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_RYO), 0, 3);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_SYE), 0, 3);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_RYO), 0, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_SYE), 0, 0);
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SYW0_RYO), 55, 2);
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SYW0_SYE), 55, 2);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_RYO), 71, 0, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 71, 0, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_RYO), 2322, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 2324, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_RYO), 1, 1, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_RYO), 1, 0, 0);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SYW0_RYO), 1, (void *)syw0Open, 1);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SYW0_RYO), 0, (void *)syw0Open, 1);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_SYE), 1, 1, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_SYE), 1, 0, 0);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SYW0_SYE), 1, (void *)syw0Closed, 1);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SYW0_SYE), 0, (void *)syw0Strike, 1);
            FTBL.toggleOsagFlags(FTBL.ctrlGetCharaByName(SYW0_RYO));
            FTBL.toggleOsagFlags(FTBL.ctrlGetCharaByName(SYW0_SYE));
            FTBL.mtwkSetUseEnvFlag(1);
            EVT_AT_SetVoice("0064B008", 140);
            EVT_AT_SetVoice("0064A007", 170);
            EVT_AT_SetCam(9060, SYW0_RYO, SYW0_RYO, 0, 0, 0);
            FTBL.EV_SetCinemaBarVisibility(1, 5);
            *frame = 0;
            ThrChangeSeq(thr, 102, 0);
            break;
        case 102:
            switch (*frame) {
            case 1:
                FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SYW0_RYO), 55, 2);
                FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SYW0_SYE), 55, 2);
                Syw0LookAt(SYW0_RYO, SYW0_SYE, 1);
                Syw0LookAt(SYW0_SYE, SYW0_RYO, 1);
                break;
            case 43:
            case 54:
            case 55:
            case 83:
            case 84:
            case 119:
                break;
            case 92:
                FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(SYW0_RYO), 0, 5, 1);
                FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(SYW0_RYO), 11, 5, 1);
                break;
            case 150:
                Syw0LookAt(SYW0_RYO, SYW0_SYE, 5);
                Syw0LookAt(SYW0_SYE, SYW0_RYO, 5);
                break;
            case 185:
                FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(SYW0_RYO), 0, 5, 1);
                break;
            }
            if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 65, 1, 0))
                ThrChangeSeq(thr, 103, 1);
            break;
        case 103:
            FTBL.EV_SetCinemaBarVisibility(0, 5);
            FTBL.GetScenarioCharacterEulerAngles(SYW0_RYO, &rotation, 0x40000000);
            rotation.y = 0;
            FTBL.EV_AT_SetAngY_0(SYW0_RYO, 0x78000000, &rotation, 0);
            FTBL.GetScenarioCharacterEulerAngles(SYW0_SYE, &rotation, 0x40000000);
            rotation.y = 32768;
            FTBL.EV_AT_SetAngY_0(SYW0_SYE, 0x78000000, &rotation, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_RYO), 0, 1, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_RYO), 0, 0, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_SYE), 0, 1, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SYW0_SYE), 0, 0, 0);
            FTBL.SetFightFrame(1);
            FTBL.EV_vfBattleUtil(4, 1, 0);
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(SYW0_RYO), 2);
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(SYW0_SYE), 2);

            FTBL.camCtrlSetState(10);
            FTBL.HLib_EnqueueTaskWithoutParameter(Syw0RestoreAlpha, 5, 11, SYW0_TASK);
            ThrChangeSeq(thr, 104, 1);
            break;
        case 104:
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
    ++*frame;
}
void Syw0SparringSequence(void *data) {
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    int *frames = ThrGetBuffer1Address(thr, 0), *elapsed = ThrGetBuffer1Address(thr, 1), *phase = ThrGetBuffer1Address(thr, 2);
    Vector3 position;
    Vector3i rotation;
    Vector3 eye, target;
    Vector3i motion;
    ThrSetDebugId(ThrGetId(thr));
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            eye.x = 335.39011f;
            eye.y = 128.05009f;
            eye.z = 235.29111f;
            target.x = 331.73181f;
            target.y = 127.8009f;
            target.z = 233.3663f;
            FTBL.camCtrlSetState(9);
            FTBL.camCtrlSetNextPosition(&eye);
            FTBL.camCtrlSetTargetPosition(&target);
            FTBL.EV_EnableCharacterDisplay(SYW0_RYO);
            FTBL.EV_EnableCharacterDisplay(SYW0_SYE);
            FTBL.EV_DisableCharacterDisplay(SYW0_KNK);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.GetScenarioCharacterEulerAngles(SYW0_RYO, &motion, 0x02000000);
            FTBL.EV_AT_SetAngY_0(SYW0_RYO, 0x38000000, &motion, 0);
            FTBL.GetScenarioCharacterEulerAngles(SYW0_SYE, &motion, 0x02000000);
            FTBL.EV_AT_SetAngY_0(SYW0_SYE, 0x38000000, &motion, 0);
            FTBL.GetCharaPosition(SYW0_RYO, -1, &position, 0x40000000);
            FTBL.GetScenarioCharacterEulerAngles(SYW0_RYO, &rotation, 0x40000000);
            FTBL.AT_SetLocalBaseChara(SYW0_RYO, SYW0_INVALID);
            FTBL.EV_AT_SetPos(SYW0_RYO, 0x78000000, &position);
            FTBL.EV_AT_SetAngY_0(SYW0_RYO, 0x78000000, &rotation, 0);
            FTBL.GetScenarioCharacterEulerAngles(SYW0_SYE, &rotation, 0x40000000);
            FTBL.GetCharaPosition(SYW0_SYE, -1, &position, 0x40000000);
            FTBL.AT_SetLocalBaseChara(SYW0_SYE, SYW0_INVALID);
            FTBL.EV_AT_SetPos(SYW0_SYE, 0x78000000, &position);
            FTBL.EV_AT_SetAngY_0(SYW0_SYE, 0x78000000, &rotation, 0);

            FTBL.EV_AT_SetAngY_0(SYW0_RYO, 0x38000000, &syw0SparRotation, 0);
            FTBL.EV_AT_SetAngY_0(SYW0_SYE, 0x38000000, &syw0TeacherRotation, 0);
            ClearTrainingMotionFlag(SYW0_RYO);
            ClearTrainingMotionFlag(SYW0_SYE);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_RYO), 306, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_SYE), 8841, 0);
            ThrChangeSeq(thr, 101, 1);
            break;
        case 101:
            *frames = 0;
            *phase = 0;
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            FTBL.shenStartFGST(10, 10, 0, 0);
            FTBL.vfmDispatchControl(2, 0, "SYW0", 1);
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SYW0_RYO), 0, 0, 0, 0, 0);
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SYW0_SYE), 0, 1, 1, 20000, 15);
            FTBL.vfCopyPosFromEntity(0, 0, 331.9f, 235.3f, 3.3f);
            FTBL.vfmQueueFightStart(2, 99, 1, 0, -1);
            {
                int id = FTBL.AllocateVCDS_13(12, 0xffff, SYW0_RYO, 0, 150, 100, 1);
                FTBL.AssignNextTaskInQueueByDepth(id, Syw0CycleCamera);
            }
            FTBL.HLib_EnqueueTaskWithoutParameter(Syw0RestoreAlpha, 5, 11, SYW0_TASK);
            ThrChangeSeq(thr, 103, 1);
            break;
        case 102:
            if (!FTBL.IsFightActive()) {
                ThrChangeSeq(thr, 114, 1);
                break;
            }
            switch (*phase) {
            case 0:
            case 2:
                ++*phase;
                break;
            case 1:
                if (FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(SYW0_SYE), 0) == 2323 &&
                    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 65, 1, 0))
                    ++*phase;
                break;
            case 3:
                if (FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(SYW0_SYE), 0) == 2324 &&
                    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_SYE), 65, 1, 0))
                    ++*phase;
                break;
            case 4:
                if (*frames > 1500) {
                    FTBL.check_dead_status(1);
                    ++*phase;
                    ThrChangeSeq(thr, 113, 1);
                }
                break;
            }
            break;
        case 103:
            *frames = 0;
            ThrWaitFrames(thr, 104, 1, 600);
            break;
        case 104:
            FTBL.EV_vfBattleUtil(4, 1, 1);
            ThrChangeSeq(thr, 105, 1);
            break;
        case 105:
            ThrWaitFrames(thr, 106, 1, 1);
            break;
        case 106:
            ThrMakeChild(thr, Syw0FirstDemonstrationSequence, SHEN_NAME4('T', 'E', 'L', 'P'), work, 0);
            ThrWaitChildExit(thr, 107, 1, 0);
            break;
        case 107:
            *frames = 0;
            ThrWaitFrames(thr, 108, 1, 210);
            break;
        case 108:
            FTBL.EV_vfBattleUtil(4, 1, 1);
            ThrChangeSeq(thr, 109, 1);
            break;
        case 109:
            ThrWaitFrames(thr, 110, 1, 1);
            break;
        case 110:
            ThrMakeChild(thr, Syw0SecondDemonstrationSequence, SHEN_NAME4('T', 'E', 'L', 'P'), work, 0);
            ThrWaitChildExit(thr, 111, 1, 0);
            break;
        case 111:
            ThrWaitFrames(thr, 112, 1, 150);
            break;
        case 112:
            FTBL.check_dead_status(1);
            ThrChangeSeq(thr, 113, 1);
            break;
        case 113:
            if (!FTBL.IsFightActive())
                ThrChangeSeq(thr, 114, 1);
            break;
        case 114:
            FTBL.SetScreenFilmFade(5, 0, 0, 0, 0, 255, 0, 0, 0);
            ThrWaitFade(thr, 115, 1);
            break;
        case 115:
            FTBL.AT_SetLocalBaseChara(SYW0_RYO, SYW0_BASE);
            FTBL.AT_SetLocalBaseChara(SYW0_SYE, SYW0_BASE);
            FTBL.figpAssignModeFor(SYW0_RYO, 0);
            FTBL.figpAssignModeFor(SYW0_SYE, 0);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
    ++*frames;
    ++*elapsed;
}
int Syw0Cycle(const unsigned short *choices, unsigned short *index, int count) {
    short choice = choices[*index];
    if (++(*index) >= count)
        *index = 0;
    return choice;
}
int Syw0CycleCamera(void *index) {
    unsigned short cameras[] = {181, 182, 183};
    return Syw0Cycle(cameras, index, 3);
}
void Syw0PracticeSequence(void *data) {
    Thr *thr = data, *child;
    Syw0Work *work = ThrGetWork(thr);
    int instruction = (unsigned short)ThrGetUser(thr, 0), second = (unsigned short)ThrGetUser(thr, 1), practice = (unsigned short)ThrGetUser(thr, 2);

    Vector3 target;
    ThrSetDebugId(ThrGetId(thr));
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            work->following = 0;
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_RYO), 0, 0);
            FTBL.EV_SetCharaControllerFlags(SYW0_RYO, 2, 0);
            FTBL.EV_SetCharaControllerFlags(SYW0_RYO, 3, 0);
            FTBL.EV_SetCharaControllerFlags(SYW0_KNK, 2, 0);
            FTBL.EV_SetCharaControllerFlags(SYW0_KNK, 3, 0);
            FTBL.EV_SetCharaControllerFlags(SYW0_DEKU, 2, 0);
            FTBL.EV_SetCharaControllerFlags(SYW0_DEKU, 3, 0);
            SHENMUE_EVENT_BOUNDARY();
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(SYW0_RYO), 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(SYW0_KNK), 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(work->opponent), 1);
            ClearTrainingMotionFlag(SYW0_RYO);
            FTBL.DebugLogToFileRemoved("step %d\n", practice);
            if (practice == 2) {
                FTBL.EV_AT_SetPos(SYW0_RYO, 0x78000000, &syw0ForcePos);
                SetTrainingCharacterYaw(SYW0_RYO, syw0ForcePlayerYaw);
                FTBL.EV_AT_SetPos(SYW0_KNK, 0x78000000, &syw0ForceStudent);
                SetTrainingCharacterYaw(SYW0_KNK, syw0ForceStudentYaw);
                FTBL.EV_AT_SetPos(SYW0_DEKU, 0x78000000, &syw0ForceDummy);
                SetTrainingCharacterYaw(SYW0_DEKU, syw0ForceDummyYaw);
            } else {
                FTBL.EV_AT_SetPos(SYW0_RYO, 0x78000000, &syw0WeightPos);
                SetTrainingCharacterYaw(SYW0_RYO, syw0WeightPlayerYaw);
                FTBL.EV_AT_SetPos(SYW0_KNK, 0x78000000, &syw0WeightStudent);
                SetTrainingCharacterYaw(SYW0_KNK, syw0WeightStudentYaw);
                FTBL.EV_AT_SetPos(SYW0_DEKU, 0x78000000, &syw0WeightDummy);
                SetTrainingCharacterYaw(SYW0_DEKU, syw0WeightDummyYaw);
            }
            ClearTrainingMotionFlag(SYW0_RYO);
            ClearTrainingMotionFlag(SYW0_KNK);
            ClearTrainingMotionFlag(SYW0_DEKU);
            switch (practice) {
            case 0:
            case 1:
                FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_RYO), 69, 0, 0);
                FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_KNK), 69, 0, 0);
                break;
            case 2:
                FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_RYO), 69, 2, 0);
                FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_KNK), 69, 0, 0);
                break;
            }
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_RYO), 306, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_KNK), 2325, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SYW0_DEKU), 306, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_DEKU), 69, 2, 0);
            FTBL.FinishLoading();
            FTBL.CheckHelpIcon(1, 0, 1);
            ThrWaitFrames(thr, 100, 1, 10);
            break;
        case 100:
            ThrWaitFrames(thr, 101, 1, 1);
            break;
        case 101:
            FTBL.vfSetMoveInstructionConfiguration(SYW0_RYO, SYW0_KNK, (short)instruction, (short)second, &work->currentResult);
            FTBL.GetCharaPosition(SYW0_RYO, 5, &target, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SYW0_SYE), &target, 0);
            child = ThrMakeChild(thr, TrainingAttackSequence, SHEN_NAME4('B', 'A', 'T', 'T'), work, 0);
            ThrSetUser(child, 0, SYW0_RYO);
            if (practice == 2) {
                ThrSetUser(child, 1, SYW0_KNK);
                ThrSetUserName(child, 2, 1);
                ThrSetUserName(child, 3, 33);
                ThrSetUserLong(child, 4, (long)syw0Package);
            } else {
                ThrSetUser(child, 1, SYW0_DEKU);
                ThrSetUserName(child, 2, 0);
                ThrSetUserName(child, 3, 1);
                ThrSetUserLong(child, 4, (long)syw0Package);
            }
            ThrWaitFrames(thr, 102, 1, 10);
            break;
        case 102:
            if (work->currentResult.status == 2) {
                TrainingSuspendFight((TrainingWork *)work, SYW0_RYO, work->opponent);
                ThrChangeSeq(thr, 104, 1);
            }
            break;
        case 103:
            if (!FTBL.IsFightActive())
                ThrChangeSeq(thr, 104, 1);
            else
                TrainingSuspendFight((TrainingWork *)work, SYW0_RYO, work->opponent);
            break;
        case 104:
            if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SYW0_RYO), 70, 1, 0))
                FTBL.DebugLogToFileRemoved("MIR_SET\n");
            else
                FTBL.DebugLogToFileRemoved("MIR_CLR\n");
            ThrWaitChildExit(thr, 105, 1, 0);
            break;
        case 105:
            FTBL.SetLoadingBusy();
            FTBL.CheckHelpIcon(1, 1, 2);
            FTBL.EV_SetCharaControllerFlags(SYW0_RYO, 2, 0);
            FTBL.EV_SetCharaControllerFlags(SYW0_RYO, 3, 0);
            FTBL.EV_SetCharaControllerFlags(work->opponent, 2, 0);
            FTBL.EV_SetCharaControllerFlags(work->opponent, 3, 0);
            FTBL.DebugLogToFileRemoved(" stat %d//resutl %d//cause %d//m_line %d//pad %x//frm %d\n", work->currentResult.status, work->currentResult.phase,
                work->currentResult.error, work->currentResult.steps, work->currentResult.detail, (unsigned char)work->currentResult.timing);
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
void Syw0AwardSequence(void *data) {
    Thr *thr = data;
    TrainingWork *work = ThrGetWork(thr);
    int frames;
    int *active = ThrGetBuffer2Address(thr, 0);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrWaitFrames(thr, 101, 1, 137);
            break;
        case 101:
            FTBL.EV_authSceneCtrl(-2);
            FTBL.QueueExtraTelop("\xb3\xb0\xcc\xe7\xc4\xba\xc9\xaa", 0);
            ThrWaitFrames(thr, 102, 1, 1);
            break;
        case 102: {
            int learned = work->learnedMove;
            if (learned == -1)
                ThrChangeSeq(thr, 104, 1);
            else {
                if (learned == 5) {
                    FTBL.SetMoveLearningEntry(0, 1, 24, 12);
                    FTBL.SetNewEwzoTypeForMoveLearned(0, 1, 24);
                } else if (!work->learnedMove) {
                    FTBL.SetMoveLearningEntry(0, 1, 24, 1);
                    FTBL.SetNewEwzoTypeForMoveLearned(2, 1, 24);
                }
                FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SYW0_RYO), 4, 1);
                FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SYW0_SYE), 4, 1);
                FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SYW0_KNK), 4, 1);
                work->resultFrames = 150;
                *active = 1;
                ThrChangeSeq(thr, 103, 1);
            }
        } break;
        case 103:
            if (FTBL.GetCurrentControlInput(1) != 512 && (frames = work->resultFrames))
                work->resultFrames = frames - 1;
            else {
                FTBL.EV_authSceneCtrl(-3);
                FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SYW0_RYO), 4, 0);
                FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SYW0_SYE), 4, 0);
                FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SYW0_KNK), 4, 0);
                FTBL.SetNewEwzoTypeForMoveLearned(1, 0, 0);
                ThrChangeSeq(thr, 104, 1);
            }
            break;
        case 104:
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
void Syw0NightSequence(void *data) {
    Thr *thr = data;
    EventDateTime time;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            FTBL.SetPlayerControlEnabled(0);
            Syw0CreateFire();
            FTBL.GetCurrentDateTime((DateTime *)&time);
            time.hour = 20;
            time.minute = 0;
            FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
            Syw0Lighting(1);
            FTBL.CreateEventCharacter(3, 0, SYW0_NIGHT);
            FTBL.EV_DisableCharacterDisplay(SYW0_RYO);
            ThrWaitFrames(thr, 100, 1, 2);
            break;
        case 100:
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            FTBL.EV_authSceneCtrl(SYW0_NIGHT_AUTHOR);
            ThrWaitAuthor(thr, 101, 0);
            break;
        case 101:
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            ThrWaitFade(thr, 102, 1);
            break;
        case 102:
            FTBL.SuspendParticleEffect(4, syw0FireEffect);
            FTBL.FreeParticleEffect(4, syw0FireEffect);
            syw0FireEffect = 0;
            FTBL.SetScenarioCharacterKillMode(SYW0_NIGHT, 1);
            FTBL.EV_EnableCharacterDisplay(SYW0_RYO);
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
void Syw0Lighting(int night) {
    if (night) {
        FTBL.EV_lightLoad(SYW0_LIGHT);
        FTBL.PushGlobalLightingProgram();
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(2, 1);
        FTBL.SetObjectFlagByIndex(4, 1);
        FTBL.ResumeParticleEffect(4, syw0FireEffect);
    } else {
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(2, 0);
        FTBL.SetObjectFlagByIndex(4, 0);
    }
    FTBL.EV_wthrApplyRainGroups(syw0RainClip);
    FTBL.ConfigureWeatherVolume(syw0ParticleClip);
}
void Syw0CreateFire(void) {
    int i;
    syw0FirePositions[0].x = 343.5f;
    syw0FirePositions[0].z = 228.3f;
    syw0FirePositions[1].x = 343.5f;
    syw0FirePositions[1].z = 235.5f;
    syw0FirePositions[2].x = 327.1f;
    syw0FirePositions[2].z = 276;
    syw0FirePositions[3].x = 343.7f;
    syw0FirePositions[3].z = 267.9f;
    syw0FirePositions[4].x = 343.7f;
    syw0FirePositions[4].z = 276;
    syw0FirePositions[5].x = 327.1f;
    syw0FirePositions[5].z = 228.3f;
    syw0FirePositions[6].x = 327.1f;
    syw0FirePositions[6].z = 236.4f;
    syw0FirePositions[7].x = 327.1f;
    syw0FirePositions[7].z = 247.2f;
    syw0FirePositions[8].x = 327.1f;
    syw0FirePositions[8].z = 257.1f;
    syw0FirePositions[9].x = 327.1f;
    syw0FirePositions[9].z = 267.9f;
    syw0FirePositions[0].y = syw0FirePositions[1].y = 129.1f;
    syw0FirePositions[2].y = syw0FirePositions[3].y = syw0FirePositions[4].y = syw0FirePositions[5].y = 128.4f;
    syw0FirePositions[6].y = syw0FirePositions[7].y = syw0FirePositions[8].y = syw0FirePositions[9].y = 128.4f;
    syw0FireEffect = FTBL.CreateFireEffect(&syw0FirePositions[0], .3f, .4f, 0, 4);
    for (i = 1; i < 10; ++i)
        FTBL.SetFirePosition(syw0FireEffect, i, &syw0FirePositions[i]);
}
void Syw0PrepareAuthorCharacters(void *work) {
    FTBL.AT_SetLocalBaseChara(SYW0_RYO, SYW0_INVALID);
    FTBL.AT_SetLocalBaseChara(SYW0_SYE, SYW0_INVALID);
    FTBL.AT_SetLocalBaseChara(SYW0_KNK, SYW0_INVALID);
    FTBL.SetScenarioCharacterDrawControl(SYW0_RYO, 1, 0, 0);
    FTBL.SetScenarioCharacterDrawControl(SYW0_SYE, 1, 0, 0);
    FTBL.SetScenarioCharacterDrawControl(SYW0_KNK, 1, 0, 0);
    FTBL.SetScenarioCharacterDrawControl(SYW0_RYO, 2, 1, 0);
    FTBL.SetScenarioCharacterDrawControl(SYW0_SYE, 2, 1, 0);
    FTBL.SetScenarioCharacterDrawControl(SYW0_KNK, 2, 1, 0);
    FTBL.SetScenarioCharacterType(SYW0_RYO, 4);
    FTBL.SetScenarioCharacterType(SYW0_SYE, 4);
    FTBL.SetScenarioCharacterType(SYW0_KNK, 4);
    ResetTrainingAuthorCharacter(SYW0_RYO);
    ResetTrainingAuthorCharacter(SYW0_SYE);
    ResetTrainingAuthorCharacter(SYW0_KNK);
}
void Syw0RestoreTrainingCharacters(void) {
    FTBL.SetScenarioCharacterDrawControl(SYW0_RYO, 1, 0, 0);
    FTBL.SetScenarioCharacterDrawControl(SYW0_SYE, 1, 0, 0);
    FTBL.SetScenarioCharacterDrawControl(SYW0_KNK, 1, 0, 0);
    FTBL.SetScenarioCharacterDrawControl(SYW0_RYO, 2, 1, 0);
    FTBL.SetScenarioCharacterDrawControl(SYW0_SYE, 2, 1, 0);
    FTBL.SetScenarioCharacterDrawControl(SYW0_KNK, 2, 1, 0);
    FTBL.SetScenarioCharacterType(SYW0_RYO, 4);
    FTBL.SetScenarioCharacterType(SYW0_SYE, 4);
    FTBL.SetScenarioCharacterType(SYW0_KNK, 4);
    RestoreTrainingCharacter(SYW0_RYO);
    RestoreTrainingCharacter(SYW0_SYE);
    RestoreTrainingCharacter(SYW0_KNK);
    FTBL.EV_DisableCharacterDisplay(SYW0_KNK);
}
#define SYW0_SMOKE
#include "area_smoke_dc.h"
void Syw0FreeSmoke(void) {
    int i;
    for (i = 0; i < 2; i++)
        FTBL.FreeParticleEffect(0, syw0SmokeEffects[i]);
}
