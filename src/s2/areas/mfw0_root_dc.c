#include "mfw0_event_dc.h"
const shen_name mfw0TrainingCharacters[] = {MFW0_RYO, MFW0_TKR, MFW0_INVALID};
Vector3 mfw0InitialRyoPosition = {165.30000305175781f, 100.0f, 237.30000305175781f};
Vector3 mfw0InitialTeacherPosition = {163.30000305175781f, 100.0f, 235.69999694824219f};
int mfw0InitialRyoYaw = 8192;
int mfw0InitialTeacherYaw = 16384;

void QueueMfw0Event(int entry) {
    HLibTask *task;
    Mfw0WorkPrefix *work;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    task = FTBL.HLib_EnqueueTaskWithParameter(Mfw0RootCallback, 4, 11, MFW0_WORK_BYTES, MFW0_TASK);
    work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->selector = entry;
    work->state = 0;
    work->frames = 0;
    work->active = 1;
    ((TrainingWork *)work)->control.fight.fightSuspended = 0;
    work->characters = Queue_EVT_AT_ReadChr(task, mfw0TrainingCharacters);
    Mfw0LoadResources(work);
    EventDebugRegister(3, Mfw0CleanupCallback, work, 36000);
    FTBL.DebugLogToFileRemoved("wd : %x\n", work);
    FTBL.DebugLogToFileRemoved("hdw : %x\n", &((TrainingWork *)work)->control);
    FTBL.DebugLogToFileRemoved("htask : %x\n", work->task);
    FTBL.DebugLogToFileRemoved("End of initialyze\n");
}

void Mfw0LoadResources(Mfw0WorkPrefix *work) {
    if (FTBL.IsFightActive())
        FTBL.check_dead_status(1);
    work->motions[0] = 0;
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "MFW0", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "MFW0", 0, 0);
    FTBL.CreateEventCharacter(3, 0, MFW0_BASE);
    FTBL.EV_FreeAuthorPak(1, "0050");
    FTBL.SetMapControlStatusFlag(0, 1);
    FTBL.SetWeatherUpdateEnabledTo(1);
    FTBL.RefreshWeatherForCurrentTime(0);
    FTBL.UpdateWeather();
    FTBL.FinishLoading();
    FTBL.SetRenderClockAndCompassTo(1);
}

void Mfw0CleanupCallback(void *data) {
    Mfw0Cleanup(data);
}

void Mfw0Cleanup(Mfw0WorkPrefix *work) {
    Mfw0Calendar date;
    int index;
    FTBL.EV_stepSetFlags(153, 0);
    EventDebugUnregister(3);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(MFW0_TKR));
#endif
    ET_AT_KillWork(work->characters);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScenarioCharacterKillMode(MFW0_BASE, 1);

    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(MFW0_RYO), 71, 0, 0);
    index = 0;
    while (work->motions[index]) {
        FTBL.DeleteMotion(work->motions[index]);
        index++;
    }
    FTBL.EV_FreeAuthorPak(0, "0050");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "MFW0", 0, 0);
    FTBL.EV_LoadCutsceneFromCurrentScene("AK00");
    FTBL.GetCurrentDateTime((DateTime *)&date);
    if (date.hour < 19)
        FTBL.EV_LoadAudio("AK00_000", 0);
    else
        FTBL.EV_LoadAudio("AK00_000", 1);
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.camCtrlSetState(0);
    FTBL.camCtrlSetFovTransitionTo(1);
}

void Mfw0RootCallback(void *data) {
    Mfw0WorkPrefix *work = data;
    switch (work->state) {
    case 0:
        FTBL.DebugLogToFileRemoved("MODE_INIT2\n");
        work->state = 2;
        break;
    case 2:
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(MFW0_TKR));
#endif
        FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "MFW0", 0, 0);
        FTBL.LoadBlurModelForCharacter_0(MFW0_RYO, "RYO_B.MT7", 1.0f);
        FTBL.LoadBlurModelForCharacter_0(MFW0_TKR, "TKR_B.MT7", 1.0f);
        FTBL.SetLoadingBusy();
        work->sequence = ThrCreate(Mfw0TrainingSequence, SHEN_NAME4('S', 'E', 'Q', 'P'), work);
        FTBL.DebugLogToFileRemoved("MODE_MAIN\n");
        work->state = 3;
        break;
    case 3:
        if (!work->active) {
            FTBL.DebugLogToFileRemoved("MODE_MAIN2\n");
            work->state = 4;
        }
        break;
    case 4:
        FTBL.DebugLogToFileRemoved("MODE_EXIT\n");
        work->state = 5;
        break;
    case 5:
        if (((TrainingWork *)work)->control.fight.fightSuspended) {
            ResumeTrainingFight((TrainingWork *)work, MFW0_RYO, TRAINING_DEKU);
            FTBL.check_dead_status(1);
        }
        FTBL.FinishLoading();
        FTBL.DebugLogToFileRemoved("MODE_EXIT2\n");
        work->state = 6;
        break;
    case 6:
        Mfw0Cleanup(work);
        break;
    default:
        FTBL.DebugLogToFileRemoved("mode error ! : %d\n", work->state);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.EventAssertNullsub("./src/et_toku.c", 536);
#else
        FTBL.EventAssertNullsub("./src/et_toku.c", 590);
#endif
        break;
    }
    IncrementTrainingFrames((TrainingWork *)work);
}

void Mfw0InitializeActorsSequence(void *data) {
    Thr *thr = data;
    float reflector[4] = {1, .5f, .5f, .5f};
    FTBL.EV_DisableCharacterDisplay(MFW0_RYO);
    FTBL.EV_EnableCharacterDisplay(MFW0_TKR);
    FTBL.EV_DisableCharacterDisplay(TRAINING_DEKU);
    DisableTrainingAlpha(MFW0_RYO);
    DisableTrainingAlpha(MFW0_TKR);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(MFW0_RYO), 0, 0, 16);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(MFW0_RYO), 1, 0, 16);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MFW0_RYO), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MFW0_RYO), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MFW0_RYO), 0, (void *)mfw0HandPose, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MFW0_RYO), 1, (void *)mfw0HandPose, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MFW0_TKR), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MFW0_TKR), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MFW0_TKR), 0, (void *)mfw0TeacherHandPose, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MFW0_TKR), 1, (void *)mfw0TeacherHandPose, 0);
#endif
    do {
        FTBL.EV_SetCharaControllerFlags(MFW0_RYO, 2, 0);
        FTBL.EV_SetCharaControllerFlags(MFW0_RYO, 3, 0);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(MFW0_TKR, 2, 0);
        FTBL.EV_SetCharaControllerFlags(MFW0_TKR, 3, 0);
    } while (0);
    FTBL.EV_SetCharaControllerFlags(TRAINING_DEKU, 2, 0);
    FTBL.EV_SetCharaControllerFlags(TRAINING_DEKU, 3, 0);
    FTBL.EV_SetCharaControllerFlags(MFW0_RYO, 1, 0);
    FTBL.EV_SetCharaControllerFlags(MFW0_TKR, 1, 0);
    FTBL.SetScenarioCharacterDrawControl(MFW0_RYO, 1, 1, 0.0f);
    FTBL.SetScenarioCharacterDrawControl(MFW0_TKR, 1, 1, 0.0f);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(MFW0_RYO), 1);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(MFW0_TKR), 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(MFW0_RYO), 1.0f, 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(MFW0_TKR), 1.0f, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(MFW0_RYO), 1);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(MFW0_TKR), 1);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(MFW0_RYO), 8, 0);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(MFW0_TKR), 8, 0);
    FTBL.SetScenarioReflectorBoardValues(MFW0_RYO, reflector);
    FTBL.SetScenarioReflectorBoardValues(MFW0_TKR, reflector);
    FTBL.SetRefBoardParamsForCharaById(MFW0_RYO, 1);
    FTBL.SetRefBoardParamsForCharaById(MFW0_TKR, 1);
    FTBL.EV_AT_SetPos(MFW0_RYO, 0x78000000, &mfw0InitialRyoPosition);
    SetTrainingCharacterYaw(MFW0_RYO, mfw0InitialRyoYaw);
    ClearTrainingMotionFlag(MFW0_RYO);
    FTBL.EV_AT_SetPos(MFW0_TKR, 0x78000000, &mfw0InitialTeacherPosition);
    SetTrainingCharacterYaw(MFW0_TKR, mfw0InitialTeacherYaw);
    ClearTrainingMotionFlag(MFW0_TKR);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 4999, 0);
    ThrSignalParent(thr, 1);
    ThrKillOwn(thr);
}

void Mfw0RestorePlayerSequence(void *data) {
    Thr *thr = data;
    FTBL.EV_EnableCharacterDisplay(MFW0_RYO);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 5021, 0);
    ThrSignalParent(thr, 1);
    ThrKillOwn(thr);
}

void Mfw0FaceTeacherSequence(void *data) {
    Thr *thr = data;
    Vector3 position;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrSignalParent(thr, 1);
            FTBL.GetCharaPosition(MFW0_RYO, 5, &position, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_TKR), &position, 0);
            ThrWaitFrames(thr, 101, 1, 10);
            break;
        case 101:
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_TKR), 0, 0);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(MFW0_TKR), 0);
            FTBL.GetCharaPosition(MFW0_RYO, MFW0_INVALID, &position, 0x40000000);
            ThrWaitTurn(thr, 102, 1, MFW0_TKR, &position, 0);
            break;
        case 102:
            TrainingSubtractCharacterYaw(MFW0_TKR, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 4994, 0);
            FTBL.GetCharaPosition(MFW0_RYO, 5, &position, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_TKR), &position, 0);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0SignalBeginMotion(void *data) {
    Thr *thr = data;
    ThrSignalParent(thr, 1);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 0x1395, 0);
    ThrKillOwn(thr);
}

void Mfw0SignalRepeatMotion(void *data) {
    Thr *thr = data;
    ThrSignalParent(thr, 1);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 0x1395, 0);
    ThrKillOwn(thr);
}

void Mfw0PlaceTeacherAtPlayer(void *data) {
    Thr *thr = data;
    Vector3 position;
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
            FTBL.GetCharaPosition(MFW0_RYO, 5, &position, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_TKR), &position, 0);
            ThrWaitFrames(thr, 102, 1, 10);
            break;
        case 102:
            ThrWaitMotion(thr, 103, 1, MFW0_TKR);
            break;
        case 103:
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(MFW0_TKR), 0);
            FTBL.GetCharaPosition(MFW0_RYO, MFW0_INVALID, &position, 0x40000000);
            ThrWaitTurn(thr, 104, 1, MFW0_TKR, &position, (unsigned short *)0);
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

void Mfw0RestoreActorPositions(void *data) {
    Thr *thr = data;
    Vector3 position;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrSignalParent(thr, 1);
            FTBL.EV_AT_SetPos(MFW0_RYO, 0x78000000, &mfw0SavedRyoPosition);
            SetTrainingCharacterYaw(MFW0_RYO, mfw0SavedRyoYaw);
            FTBL.EV_AT_SetPos(MFW0_TKR, 0x78000000, &mfw0SavedTeacherPosition);
            SetTrainingCharacterYaw(MFW0_TKR, mfw0SavedTeacherYaw);
            ThrWaitFrames(thr, 101, 1, 1);
            break;
        case 101:
            FTBL.GetCharaPosition(MFW0_RYO, 5, &position, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_TKR), &position, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 0x1399, 0);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0TurnActorPair(void *data) {
    Thr *thr = data;
    Vector3 position;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrSignalParent(thr, 1);
            FTBL.GetCharaPosition(MFW0_RYO, 5, &position, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_TKR), &position, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 0x1399, 0);
            ThrWaitMotion(thr, 101, 1, MFW0_RYO);
            break;
        case 101:
            FTBL.GetCharaPosition(MFW0_RYO, MFW0_INVALID, &position, 0x40000000);
            ThrWaitTurn(thr, 102, 1, MFW0_TKR, &position, (unsigned short *)0);
            break;
        case 102:
            FTBL.GetCharaPosition(MFW0_TKR, MFW0_INVALID, &position, 0x40000000);
            ThrWaitTurn(thr, 103, 1, MFW0_RYO, &position, (unsigned short *)0);
            break;
        case 103:
            TrainingSubtractCharacterYaw(MFW0_TKR, 0xd555);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 0x138b, 0);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0PlayRyoMotionPair(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrSignalParent(thr, 1);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 0x1397, 0);
            ThrWaitMotion(thr, 101, 1, MFW0_RYO);
            break;
        case 101:
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 0x1396, 0);
            ThrWaitMotion(thr, 102, 1, MFW0_RYO);
            break;
        case 102:
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0RestorePlayerMotionRate(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrSignalParent(thr, 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(MFW0_TKR), 0);
            FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(MFW0_RYO), 30, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 0x1399, 0);
            ThrWaitMotion(thr, 101, 1, MFW0_RYO);
            break;
        case 101:
            FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(MFW0_RYO), 8, 0);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0FollowTeacherSequence(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    Thr *child;
    Vector3 position;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrSetBuffer0(thr, 0, ThrGetUser(thr, 0));
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            child = ThrMakeChild(thr, TrainingFollowSequence, SHEN_NAME4('T', 'R', 'M', 'S'), work, 0);
            ThrSetUser(child, 0, MFW0_TKR);
            ThrSetUserName(child, 1, MFW0_INVALID);
            ThrWaitFrames(thr, 101, 1, ThrGetBuffer0(thr, 0));
            break;
        case 101:
            FTBL.GetCharaPosition(MFW0_TKR, MFW0_INVALID, &position, 0x40000000);
            ThrWaitTurn(thr, 102, 1, MFW0_RYO, &position, (unsigned short *)0);
            break;
        case 102:
            ThrWaitMotion(thr, 103, 1, MFW0_RYO);
            break;
        case 103:
            ThrKillOtherTree(ThrGetChild(thr, 0), SHEN_NAME4('T', 'R', 'M', 'S'));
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

void Mfw0TeacherDemonstrationSequence(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    Thr *child;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrSignalParent(thr, 1);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_TKR), (Vector3 *)0, 0);
            FTBL.EV_AT_SetPos(MFW0_RYO, 0x78000000, &mfw0DemoRyoPosition);
            SetTrainingCharacterYaw(MFW0_RYO, mfw0DemoRyoYaw);
            FTBL.EV_AT_SetPos(MFW0_TKR, 0x78000000, &mfw0DemoTeacherPosition);
            SetTrainingCharacterYaw(MFW0_TKR, mfw0DemoTeacherYaw);
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(MFW0_TKR), 1.0f, 0);
            child = ThrMakeChild(thr, Mfw0FollowTeacherSequence, SHEN_NAME4('T', 'R', 'T', 'S'), work, 0);
            ThrSetUserName(child, 0, 45);
            ThrSetChildDone(thr, 0, 0);
            ClearTrainingMotionFlag(MFW0_TKR);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(MFW0_TKR), 1);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 0x138c, 0);
            ThrWaitFrames(thr, 101, 1, 120);
            break;
        case 101:
            ThrWaitChildResult(thr, 102, 1, 0);
            break;
        case 102:
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0DemonstrationSequence(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MFW0_RYO), 1, mfw0HandPose, 0);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MFW0_RYO), 0, mfw0HandPose, 0);
#endif
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TrainingSetLookCamera((TrainingWork *)work, 9005, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_AT_SetPos(MFW0_RYO, 0x78000000, &mfw0SavedRyoPosition);
            SetTrainingCharacterYaw(MFW0_RYO, mfw0SavedRyoYaw);
            FTBL.EV_AT_SetPos(MFW0_TKR, 0x78000000, &mfw0SavedTeacherPosition);
            SetTrainingCharacterYaw(MFW0_TKR, mfw0SavedTeacherYaw);
            FTBL.EV_DisableCharacterDisplay(MFW0_TKR);
            ThrChangeSeq(thr, 101, 1);
            break;
        case 101:
            FTBL.figpSetFlagsBlendForBlur(MFW0_RYO, 8, 2);
            TrainingAssignFigure(MFW0_RYO, 4);
            ClearTrainingMotionFlag(MFW0_RYO);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(MFW0_RYO), 1);
            TrainingSetMotion(MFW0_RYO, 0x1398, -1.0f, 10.0f, 40.0f, 0.7f);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(MFW0_RYO), 69, 0, 0);
            ThrWaitMotion(thr, 102, 1, MFW0_RYO);
            break;
        case 102:
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(MFW0_RYO), 1.0f, 0);
            TrainingClearFigure(MFW0_RYO);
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

void Mfw0SlowDemonstrationSequence(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MFW0_RYO), 1, mfw0HandPose, 0);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MFW0_RYO), 0, mfw0HandPose, 0);
#endif
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TrainingSetLookCamera((TrainingWork *)work, 9006, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_AT_SetPos(MFW0_RYO, 0x78000000, &mfw0SavedRyoPosition);
            SetTrainingCharacterYaw(MFW0_RYO, mfw0SavedRyoYaw);
            FTBL.EV_AT_SetPos(MFW0_TKR, 0x78000000, &mfw0SavedTeacherPosition);
            SetTrainingCharacterYaw(MFW0_TKR, mfw0SavedTeacherYaw);
            FTBL.EV_DisableCharacterDisplay(MFW0_TKR);
            ThrChangeSeq(thr, 101, 1);
            break;
        case 101:
            FTBL.figpSetFlagsBlendForBlur(MFW0_RYO, 8, 2);
            TrainingAssignFigure(MFW0_RYO, 4);
            ClearTrainingMotionFlag(MFW0_RYO);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(MFW0_RYO), 1);
            TrainingSetMotion(MFW0_RYO, 0x139e, -1.0f, 90.0f, 136.0f, 1.0f);
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(MFW0_RYO), 1.0f, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(MFW0_RYO), 69, 0, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            ThrWaitFrames(thr, 103, 1, 50);
#else
            ThrWaitFrames(thr, 103, 1, 49);
#endif
            break;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        case 102:
            TrainingSetMotion(MFW0_RYO, 0x1398, -1.0f, 35.0f, -1.0f, .8f);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(MFW0_RYO), 69, 0, 0);
            ThrWaitMotion(thr, 103, 1, MFW0_RYO);
            break;
        case 103:
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(MFW0_RYO), 1.0f, 0);
            TrainingClearFigure(MFW0_RYO);
            ThrSignalParent(thr, 1);
            ThrKillOwn(thr);
            break;
#else
        case 103:
            ThrSignalParent(thr, 1);
            ThrWaitFrames(thr, 104, 1, 1);
            break;
        case 104:
            FTBL.ProcessAicaCommand(0x1200a0, 0);
            FTBL.QueueExtraTelop("喧嘩アッパー", 2);
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(MFW0_RYO), 1.0f, 0);
            TrainingClearFigure(MFW0_RYO);
            ThrChangeSeq(thr, 105, 0);
            break;
        case 105:
            FTBL.EV_LoadAudio("0050A000", 0);
            ThrKillOwn(thr);
            break;
#endif
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Mfw0RepeatedDemonstrationSequence(void *data) {
    Thr *thr = data;
    Mfw0WorkPrefix *work = ThrGetWork(thr);
    unsigned short camera = (unsigned short)ThrGetUser(thr, 0);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MFW0_RYO), 1, mfw0HandPose, 0);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MFW0_RYO), 0, mfw0HandPose, 0);
#endif
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            TrainingSetLookCamera((TrainingWork *)work, camera, SHEN_NAME4('B', 'O', 'X', '_'));
            FTBL.EV_AT_SetPos(MFW0_RYO, 0x78000000, &mfw0SavedRyoPosition);
            SetTrainingCharacterYaw(MFW0_RYO, mfw0SavedRyoYaw);
            FTBL.EV_DisableCharacterDisplay(MFW0_TKR);
            ThrChangeSeq(thr, 101, 1);
            break;
        case 101:
            FTBL.figpSetFlagsBlendForBlur(MFW0_RYO, 8, 2);
            TrainingAssignFigure(MFW0_RYO, 4);
            ClearTrainingMotionFlag(MFW0_RYO);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(MFW0_RYO), 1);
            TrainingSetMotion(MFW0_RYO, 0x1398, -1.0f, 26.0f, 38.0f, 0.7f);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(MFW0_RYO), 69, 0, 0);
            ThrWaitMotion(thr, 102, 1, MFW0_RYO);
            break;
        case 102:
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(MFW0_RYO), 1.0f, 0);
            TrainingClearFigure(MFW0_RYO);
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

void Mfw0PracticeSequence(void *data) {
    Thr *thr = data;
    register shen_name player __asm__("r13");
    TrainingWork *work = ThrGetWork(thr);
    unsigned int instruction = (unsigned short)ThrGetUser(thr, 0);
    unsigned int second = (unsigned short)ThrGetUser(thr, 1);
    Thr *child;
    Vector3 position;
    ThrResetLoopCount(thr);
    player = MFW0_RYO;
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            work->following = 0;
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(player), (Vector3 *)0, 0);
            FTBL.EV_SetCharaControllerFlags(player, 2, 1);
            FTBL.EV_SetCharaControllerFlags(player, 3, 1);
            FTBL.EV_SetCharaControllerFlags(TRAINING_DEKU, 2, 1);
            FTBL.EV_SetCharaControllerFlags(TRAINING_DEKU, 3, 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(player), 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(MFW0_TKR), 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(TRAINING_DEKU), 1);
            ClearTrainingMotionFlag(player);
            FTBL.FinishLoading();
            FTBL.CheckHelpIcon(1, 0, 1);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrWaitFrames(thr, 101, 1, 1);
            break;
        case 101:
            FTBL.EV_AT_SetPos(TRAINING_DEKU, 0x38000000, &mfw0DekuPosition);
            FTBL.vfSetMoveInstructionConfiguration(player, MFW0_TKR, (short)instruction, (short)second, &work->currentResult);
            FTBL.GetCharaPosition(player, 5, &position, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_TKR), &position, 0);
            child = ThrMakeChild(thr, TrainingAttackSequence, SHEN_NAME4('B', 'A', 'T', 'T'), work, 0);
            ThrSetUser(child, 0, player);
            ThrSetUser(child, 1, TRAINING_DEKU);
            ThrSetUserName(child, 2, 0);
            ThrSetUserName(child, 3, 1);
            ThrSetUserLong(child, 4, (long)mfw0TrainingPackage);
            ThrWaitFrames(thr, 102, 1, 10);
            break;
        case 102:
            if (work->currentResult.status == 2) {
                TrainingSuspendFight(work, MFW0_RYO, TRAINING_DEKU);
                ThrChangeSeq(thr, 104, 1);
            }
            break;
        case 103:
            if (!FTBL.IsFightActive())
                ThrChangeSeq(thr, 104, 1);
            else
                TrainingSuspendFight(work, MFW0_RYO, TRAINING_DEKU);
            break;
        case 104:
            ThrWaitChildExit(thr, 105, 1, 0);
            break;
        case 105:
            FTBL.SetLoadingBusy();
            FTBL.CheckHelpIcon(1, 1, 2);
            FTBL.EV_SetCharaControllerFlags(player, 2, 0);
            FTBL.EV_SetCharaControllerFlags(player, 3, 0);
            FTBL.EV_SetCharaControllerFlags(TRAINING_DEKU, 2, 0);
            FTBL.EV_SetCharaControllerFlags(TRAINING_DEKU, 3, 0);
            FTBL.DebugLogToFileRemoved(" stat//resutl//cause//m_line : %d %d %d %d\n", work->currentResult.status, work->currentResult.phase,
                work->currentResult.error, work->currentResult.steps);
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

void Mfw0RestorePracticeActors(void *data) {
    Thr *thr = data;
    Vector3 position;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.EV_AT_SetPos(MFW0_RYO, 0x78000000, &mfw0SavedRyoPosition);
            SetTrainingCharacterYaw(MFW0_RYO, mfw0SavedRyoYaw);
            FTBL.EV_AT_SetPos(MFW0_TKR, 0x78000000, &mfw0SavedTeacherPosition);
            SetTrainingCharacterYaw(MFW0_TKR, mfw0SavedTeacherYaw);
            ClearTrainingMotionFlag(MFW0_RYO);
            ClearTrainingMotionFlag(MFW0_TKR);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_TKR), 4999, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MFW0_RYO), 0xf003, 0);
            ThrChangeSeq(thr, 101, 1);
            break;
        case 101:
            FTBL.GetCharaPosition(MFW0_RYO, 5, &position, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_TKR), &position, 0);
            FTBL.GetCharaPosition(MFW0_TKR, 5, &position, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MFW0_RYO), &position, 0);
            ThrChangeSeq(thr, 102, 1);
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

void Mfw0PrepareTrainingCharacters(Mfw0WorkPrefix *unused) {
    ResetTrainingAuthorCharacter(MFW0_RYO);
    ResetTrainingAuthorCharacter(MFW0_TKR);
}

void Mfw0RestoreTrainingCharacters(void) {
    RestoreTrainingCharacter(MFW0_RYO);
    RestoreTrainingCharacter(MFW0_TKR);
}
