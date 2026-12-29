#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/QES3/src/qes3.h"
void *memset(void *, int, unsigned int);
static void *qes3MotionHandle;
static int qes3Reserved;
static float qes3FloorHeight;
static shen_name qes3ReadCharacters[] = {QES_RYO, QES_REN, SHEN_NAME4('K', 'T', '8', '_'), QES_YUA, 0xffffffffU};
static float qes3RetryCanSkip = 0;
static shen_name qes3CleanupCharacters[] = {SHEN_NAME4('K', 'T', '2', '_'), SHEN_NAME4('A', 'D', '1', '_'), SHEN_NAME4('K', 'T', 'A', '_'), 0xffffffffU};
void Qes3Enqueue(void *data) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Qes3Callback, 5, 11, sizeof(Qes3EventWork), TASK_EVNT);
    Qes3EventWork *work = FTBL.HLib_GetTaskParameter(task);
    memset(work, 0, sizeof(Qes3EventWork));
    work->task = task;
    work->characters = Queue_EVT_AT_ReadChr(task, qes3ReadCharacters);
    work->phase = 0;
    Qes3AdmissionNoop(3, Qes3PrepareCleanup, work, 300000);
}
int Qes3Initialize(Qes3EventWork *work) {
    Vector3 position;
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "QES3", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "QES3", 0, 0);
    FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('B', 'A', 'S', 'E'));
    FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('D', 'D', 'U', 'M'));
    SaveSkSound();
    FTBL.EV_LoadCutsceneFromCurrentScene("0296E000");
    FTBL.EV_LoadAudio("0296E000", 0);
    FTBL.EV_spmBeginSampleExecute(0);
    InitializeQes3Sound(1951);
    ResetSkQteRetryCount();
    FTBL.EV_FreeAuthorPak(1, "0296");
    FTBL.EV_FreeAuthorPak(1, "0271");
    FTBL.EV_FreeAuthorPak(1, "0364");
    FTBL.EV_FreeAuthorPak(1, "S2BV");
    FTBL.qteBattleUtil(8, 0, 6, 16, 0);
    FTBL.qteBattleUtil(9, 16, 256, 0, 0);
    FTBL.qteBattleUtil(10, 0, 0, 0, 0);
    FTBL.qteBattleUtil(1, 0, 0, 0, 0);
    FTBL.qteBattleUtil(0, 0, 0, 0, 0);
    FTBL.qteBattleUtil(2, 0, 0, 0, 0);
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(QES_RYO));
    FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(QES_RYO));
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(QES_REN));
    FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(QES_REN));
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(QES_YUA));
    FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(QES_YUA));
    FTBL.SetFacialBlinkDelay(FTBL.ctrlGetCharaByName(QES_RYO), 0);
    FTBL.SetFacialBlinkDelay(FTBL.ctrlGetCharaByName(QES_REN), 0);
    if (g_currentMap == QES3_AREA)
        qes3FloorHeight = 100;
    else {
        FTBL.GetCharaPosition(QES_RYO, 0xffffffffU, &position, 0x40000000);
        qes3FloorHeight = position.y;
    }
    work->phase = 1;
    FTBL.SetAnimatedObjectState(SHEN_NAME4('R', '5', '9', '6'), 17);
    InitializeQes3Sparks();
    Qes3ReturnZero0(3, 4);
    return 0;
}
void Qes3PrepareCleanup(void *data) {
    Qes3Cleanup(data);
}
int Qes3Exit(Qes3EventWork *work) {
    int frames = 0;
    if (g_currentMap == QES3_AREA) {
        EVT_AT_MenCtrl(30, 255, 0, 0, 0, 0, 0, 0, 0, 60);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        work->phase = 1;
        work->subphase = 0;
        frames = 60;
    } else {
        if (FTBL.EV_GetScreenFilmIsNotShowing())
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        frames = 30;
        FTBL.spmFadeOut(0);
        FTBL.HLib_SetCurrentTaskTo(Qes3Cleanup);
    }
    return frames;
}
void Qes3Cleanup(void *data) {
    Qes3EventWork *work = data;
    if (qes3MotionHandle != (void *)-1)
        FTBL.DeleteMotion(qes3MotionHandle);
    FTBL.SetAnimatedObjectState(SHEN_NAME4('R', '5', '9', '6'), 8);
    EVT_UTL_FreeNPCChara(qes3CleanupCharacters);
    StopQes3Sound();
    FreeAllQes3Sparks();
    FTBL.SetFacialBlinkDelay(FTBL.ctrlGetCharaByName(QES_RYO), 90);
    FTBL.SetFacialBlinkDelay(FTBL.ctrlGetCharaByName(QES_REN), 90);
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(QES_RYO));
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(QES_REN));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(QES_RYO));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(QES_REN));
    Queue_EVT_AT_Cling(SHEN_NAME4('a', '3', '9', '2'), 0, 0, 0, 0, 0, 1);
    Queue_EVT_AT_Cling(QES3_POLE, 0, 0, 0, 0, 0, 1);
    FTBL.AT_SetLocalBaseChara(QES3_POLE, 0xffffffffU);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    FTBL.SetScenarioCharacterKillMode(SHEN_NAME4('B', 'A', 'S', 'E'), 1);
    FTBL.SetScenarioCharacterKillMode(SHEN_NAME4('D', 'D', 'U', 'M'), 1);
    FTBL.DeactivatePartyCompanion(QES_REN);
    ET_AT_KillWork(work->characters);
    if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "QES3QTE", 0, 0))
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "QES3QTE", 0, 0);
    if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "QES3BTL", 0, 0))
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "QES3BTL", 0, 0);
    if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "QES3END", 0, 0))
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "QES3END", 0, 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "QES3", 0, 0);
    FTBL.scenFreeEvent("QES3.EV3");
    FTBL.EV_FreeAuthorPak(0, "0296");
    FTBL.EV_FreeAuthorPak(0, "0271");
    FTBL.EV_FreeAuthorPak(0, "0364");
    FTBL.EV_FreeAuthorPak(0, "S2BV");
    Qes3UnregisterCallback(3);
    EVT_AT_SetMot(QES_RYO, 0xf003, 0, 1, 0x40000000, 0);
    FTBL.FinishLoading();
    if (qes3RetryCanSkip != 0) {
        RestoreSkSound();
        FTBL.EV_spmBeginSampleExecute(0);
        EVT_AT_SetPos(QES_RYO, 0xffffffffU, 254, qes3FloorHeight, 140.8f, 0);
        EVT_AT_SetAngY(QES_RYO, 0xffffffffU, 90, 0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_NPC_NewLoadSw_0(1);
    } else {
        FTBL.EV_NPC_NewLoadSw_0(0);
        EVT_AT_SetPos(QES_RYO, 0xffffffffU, 223.2f, qes3FloorHeight, 179.4f, 0);
        EVT_AT_SetAngY(QES_RYO, 0xffffffffU, 0, 0);
        FTBL.SetPlayerControlEnabled(0);
        FTBL.EV_stepSetFlags(299, 0);
        FTBL.qronSetFloor(18);
        FTBL.qronRepositionPlayerForFloor(18);
    }
}
void Qes3Callback(void *data) {
    Qes3EventWork *work = data;
    int frames = 0;
    switch (work->phase) {
    case 0:
        frames = Qes3Initialize(work);
        break;
    case 1:
        frames = Qes3Chase(work);
        break;
    case 2:
        frames = Qes3PoleQte(work);
        break;
    case 3:
        frames = Qes3ChainsawQtes(work);
        break;
    case 4:
        frames = Qes3Fight(work);
        break;
    case 5:
        frames = Qes3CommandOutcome(work);
        break;
    case 6:
        frames = Qes3Finish(work);
        break;
    case 7:
        frames = Qes3Exit(work);
        break;
    }
    if (frames > 0)
        FTBL.HLib_SetupTaskDelay(frames);
}
int Qes3Chase(Qes3EventWork *work) {
    Vector3 attachment = {.1f, 0, .1f};
    Vector3i rotation = {24576, 49152, 8192};
    int frames = 0;
    switch ((short)work->subphase) {
    case 0:
        EVT_UTL_FreeNPCChara(qes3CleanupCharacters);
        if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "QES3BTL", 0, 0))
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "QES3BTL", 0, 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"QES3QTE", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_LoadAudio("0296E000", 0);
        EVT_AT_CharaDisp(SHEN_NAME4('a', '3', '9', '2'), 0, 0);
        EVT_AT_CharaDisp(QES3_POLE, 0, 1);
        EVT_AT_CharaDisp(SHEN_NAME4('K', 'T', '8', '_'), 0, 1);
        EVT_AT_SetPos(SHEN_NAME4('B', 'A', 'S', 'E'), 0xffffffffU, 224.5f, qes3FloorHeight, 146.4f, 0);
        EVT_AT_SetAngY(SHEN_NAME4('B', 'A', 'S', 'E'), 0xffffffffU, 0, 0);
        EVT_AT_SetPos(QES_YUA, SHEN_NAME4('B', 'A', 'S', 'E'), 24.5f, 0, 3, 0);
        EVT_AT_SetAngY(QES_YUA, SHEN_NAME4('B', 'A', 'S', 'E'), 0, 0);
        EVT_AT_SetPos(SHEN_NAME4('K', 'T', '8', '_'), SHEN_NAME4('B', 'A', 'S', 'E'), -4.1f, 0, 22.6f, 0);
        EVT_AT_SetAngY(SHEN_NAME4('K', 'T', '8', '_'), SHEN_NAME4('B', 'A', 'S', 'E'), 0, 0);
        EVT_AT_SetAngY(QES_YUA, QES_YUA, 90, 40);
        EVT_AT_SetMot(SHEN_NAME4('K', 'T', '8', '_'), 8449, 0, 0, 0, 0);
        EVT_AT_SetMot(QES_YUA, 8463, 0, 1, 0, 0);
        EVT_AT_SetMot(QES_YUA, 8484, 0, 1, 0, 40);
        Queue_EVT_AT_Cling(SHEN_NAME4('a', '3', '9', '2'), QES_YUA, 14, &attachment, &rotation, 0, 0);
        EVT_AT_SetVoice("0296B001", 10);
        EVT_AT_SetCam(1000, SHEN_NAME4('B', 'A', 'S', 'E'), SHEN_NAME4('B', 'A', 'S', 'E'), 0, 0, 0);
        QueueQes3SoundIntensity(40, 30, 60, 0);
        frames = 60;
        work->subphase++;
        break;
    case 1:
        EVT_AT_SetFaceLooks(QES_RYO, 1, 10, 1, 0);
        EVT_AT_SetFaceLooks(QES_REN, 0, 10, 1, 0);
        EVT_AT_SetFaceLooks(QES_REN, 1, 10, 1, 10);
        EVT_AT_SetPos(QES_RYO, SHEN_NAME4('B', 'A', 'S', 'E'), -1.7f, 0, -2.4f, 0);
        EVT_AT_SetAngY(QES_RYO, SHEN_NAME4('B', 'A', 'S', 'E'), 247.5f, 0);
        EVT_AT_SetPos(QES_REN, SHEN_NAME4('B', 'A', 'S', 'E'), -3.5f, 0, -1.6f, 0);
        EVT_AT_SetAngY(QES_REN, SHEN_NAME4('B', 'A', 'S', 'E'), 270, 0);
        EVT_AT_SetMot(QES_RYO, 0xf003, 0, 1, 0x40000000, 0);
        EVT_AT_SetMot(QES_REN, 0xf003, 0, 1, 0x40000000, 0);
        EVT_AT_SetVoice("0296C001", 0);
        EVT_AT_SetCam(1001, SHEN_NAME4('B', 'A', 'S', 'E'), SHEN_NAME4('B', 'A', 'S', 'E'), 0, 0, 0);
        QueueQes3SoundIntensity(70, 50, 50, 0);
        frames = 80;
        work->subphase++;
        break;
    case 2:
        EVT_AT_SetVoice("0296C002", 0);
        EVT_AT_SetPos(QES_YUA, SHEN_NAME4('B', 'A', 'S', 'E'), 12.3f, 0, 1.1f, 0);
        EVT_AT_SetAngY(QES_YUA, SHEN_NAME4('B', 'A', 'S', 'E'), 90, 0);
        EVT_AT_SetMot(QES_RYO, 8481, 0, 1, 0, 10);
        EVT_AT_SetMot(QES_REN, 8479, 0, 1, 0, 0);
        QueueQesAngle(QES_RYO, -4, 20, 10);
        QueueQesAngle(QES_REN, -5, 20, 0);
        EVT_AT_SetCam(1002, SHEN_NAME4('B', 'A', 'S', 'E'), SHEN_NAME4('B', 'A', 'S', 'E'), 0, 0, 0);
        QueueQes3SoundIntensity(40, 30, 60, 0);
        frames = 60;
        work->phase = 2;
        work->subphase = 0;
        break;
    default:
        break;
    }
    return frames;
}
int Qes3PoleQte(Qes3EventWork *work) {
    Vector3 attachment = {.12f, .02f, -.04f};
    Vector3i rotation = {45056, 45056, 20480};
    int frames = 0;
    switch (work->subphase) {
    case 0:
        QueueQes3SoundIntensity(70, 70, 0, 0);
        FTBL.AT_SetLocalBaseChara(QES3_POLE, SHEN_NAME4('D', 'D', 'U', 'M'));
        EVT_AT_CharaDisp(SHEN_NAME4('K', 'T', '8', '_'), 0, 0);
        EVT_AT_CharaDisp(QES3_POLE, 0, 0);
        Queue_EVT_AT_Cling(QES3_POLE, SHEN_NAME4('K', 'T', '8', '_'), 14, &attachment, &rotation, 0, 0);
        EVT_AT_SetPos(SHEN_NAME4('B', 'A', 'S', 'E'), 0xffffffffU, 220.4f, qes3FloorHeight, 168.4f, 0);
        EVT_AT_SetAngY(SHEN_NAME4('B', 'A', 'S', 'E'), 0xffffffffU, 0, 0);
        EVT_AT_SetPos(QES_RYO, SHEN_NAME4('B', 'A', 'S', 'E'), -.2f, 0, -12, 0);
        EVT_AT_SetAngY(QES_RYO, SHEN_NAME4('B', 'A', 'S', 'E'), 180, 0);
        EVT_AT_SetPos(QES_REN, SHEN_NAME4('B', 'A', 'S', 'E'), .2f, 0, -9, 0);
        EVT_AT_SetAngY(QES_REN, SHEN_NAME4('B', 'A', 'S', 'E'), 180, 0);
        EVT_AT_SetPos(SHEN_NAME4('K', 'T', '8', '_'), SHEN_NAME4('B', 'A', 'S', 'E'), -1.4f, 0, 1.7f, 0);
        EVT_AT_SetAngY(SHEN_NAME4('K', 'T', '8', '_'), SHEN_NAME4('B', 'A', 'S', 'E'), 270, 0);
        EVT_AT_SetAngY(SHEN_NAME4('K', 'T', '8', '_'), SHEN_NAME4('B', 'A', 'S', 'E'), 0, 40);
        EVT_AT_SetMot(QES_RYO, 0xf006, 0, 1, 0, 0);
        EVT_AT_SetMot(QES_REN, 0xf006, 0, 1, 0, 0);
        EVT_AT_SetMot(QES_REN, 8454, 0, 1, 0, 45);
        EVT_AT_SetMot(QES_REN, 0xf006, 0, 1, 0, 75);
        EVT_AT_SetMot(SHEN_NAME4('K', 'T', '8', '_'), 8461, 25, 1, 0x40000000, 0);
        EVT_AT_SetMot(SHEN_NAME4('K', 'T', '8', '_'), 8449, 0, 1, 0, 40);
        EVT_AT_SetCam(2000, SHEN_NAME4('B', 'A', 'S', 'E'), SHEN_NAME4('B', 'A', 'S', 'E'), 0, 0, 0);
        QueueSkQteWait(&work->elapsed, 16, 24, 20, Qes3PoleSuccess, Qes3PoleFailure, 40);
        EVT_AT_SetVoice("S2BVB008", 10);
        QueueQesAngle(QES_REN, -3, 10, 70);
        QueueQesAngle(QES_REN, -3, 20, 120);
        work->subphase++;
        break;
    case 1:
        if (work->timer)
            work->subphase = 10;
        else
            work->subphase = 11;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    case 10:
        work->phase = 3;
        work->subphase = 0;
        break;
    case 11:
        qes3RetryCanSkip = 1;
        work->phase = 7;
        work->subphase = 0;
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        frames = 90;
        break;
    }
    return frames;
}
int Qes3PoleSuccess(void) {
    QueueQes3SoundIntensity(70, 40, 40, 0);
    EVT_AT_SetPos(QES_RYO, QES3_KT8, 0, 0, -1.5f, 0);
    EVT_AT_SetAngY(QES_RYO, QES3_KT8, 180, 0);
    Queue_EVT_AT_Cling(QES3_POLE, 0, 0, 0, 0, 20, 1);
    EVT_AT_SetPos(QES3_DUMMY, 0xffffffffU, 219.9f, qes3FloorHeight, 169, 0);
    EVT_AT_SetAng(QES3_DUMMY, 0xffffffffU, 0, 0, 0, 0);
    EVT_AT_SetMot(QES_RYO, 8450, 10, 1, 0x40000000U, 0);
    EVT_AT_SetMot(QES3_KT8, 8449, 15, 1, 0x40000000U, 0);
    Queue_EVT_AT_PlayDynamix(QES3_POLE, "PIPE", 70, 200, 0, 0, 1.4f, 20);
    EVT_AT_SetSound(535, 40);
    EVT_AT_SetCam(2001, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetVoice("0296A004", 10);
    EVT_AT_SetVoice("S2BVB031", 30);
    return 40;
}
int Qes3PoleFailure(void) {
    EVT_AT_SetPos(QES_RYO, QES3_KT8, -.2f, 0, -2.2f, 0);
    EVT_AT_SetAngY(QES_RYO, QES3_KT8, 180, 0);
    EVT_AT_SetAngY(QES_RYO, QES3_KT8, 180, 5);
    EVT_AT_SetAngY(QES3_KT8, QES3_KT8, 45, 0);
    EVT_AT_SetMot(QES_RYO, 0xf006, 0, 1, 0x40000000, 0);
    EVT_AT_SetMot(QES_RYO, 8451, 10, 1, 0, 5);
    EVT_AT_SetMot(QES3_KT8, 8452, 10, 1, 0x40000000, 0);
    EVT_AT_SetCam(2002, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetVoice("0296A003", 10);
    return 60;
}
int Qes3ChainsawQtes(Qes3EventWork *work) {
    Vector3 attachment = {.115f, -.043f, -.021f};
    Vector3i rotation = {31572, 0, 31253};
    int frames = 0;
    switch (work->subphase) {
    case 0:
        QueueQes3SoundIntensity(40, 2, 50, 0);
        EVT_AT_CharaDisp(QES_YUA, 0, 1);
        EVT_AT_CharaDisp(QES_YUA, 50, 0);
        EVT_AT_CharaDisp(SHEN_NAME4('a', '3', '9', '2'), 0, 1);
        EVT_AT_CharaDisp(SHEN_NAME4('a', '3', '9', '2'), 50, 0);
        EVT_AT_CharaDisp(QES3_POLE, 0, 0);
        EVT_AT_SetPos(SHEN_NAME4('B', 'A', 'S', 'E'), 0xffffffffU, 219.9f, qes3FloorHeight, 171.3f, 0);
        EVT_AT_SetAngY(SHEN_NAME4('B', 'A', 'S', 'E'), 0xffffffffU, 0, 0);
        EVT_AT_SetPos(QES_RYO, SHEN_NAME4('B', 'A', 'S', 'E'), 1, 0, -4.8f, 0);
        EVT_AT_SetAngY(QES_RYO, SHEN_NAME4('B', 'A', 'S', 'E'), 175, 0);
        EVT_AT_SetPos(QES_RYO, SHEN_NAME4('B', 'A', 'S', 'E'), -.3f, 0, -1.4f, 20);
        EVT_AT_SetAngY(QES_RYO, SHEN_NAME4('B', 'A', 'S', 'E'), 180, 20);
        EVT_AT_SetPos(QES_YUA, QES_RYO, 0, 0, 2, 50);
        EVT_AT_SetAngY(QES_YUA, QES_RYO, 0, 50);
        Queue_EVT_AT_Cling(QES3_POLE, QES_RYO, 14, &attachment, &rotation, 30, 0);
        EVT_AT_SetMot(QES_RYO, 0xf006, 0, 1, 0, 0);
        EVT_AT_SetMot(QES_RYO, 8458, 0, .9f, 0x40000000, 20);
        EVT_AT_SetMot(QES_YUA, 8470, 0, .9f, 0x40000000, 50);
        QueueSkQteWait(&work->elapsed, 1, 24, 20, Qes3FirstChainsawSuccess, Qes3FirstChainsawFailure, 30);
        EVT_AT_SetCam(-1, 0xffffffffU, 0xffffffffU, 0, 0, 0);
        EVT_AT_SetCam(3000, SHEN_NAME4('B', 'A', 'S', 'E'), SHEN_NAME4('B', 'A', 'S', 'E'), 0, 0, 20);
        EVT_AT_SetCam(3008, SHEN_NAME4('B', 'A', 'S', 'E'), SHEN_NAME4('B', 'A', 'S', 'E'), 0, 0, 50);
        work->subphase = 1;
        break;
    case 1:
        if (work->timer)
            work->subphase = 4;
        else
            work->subphase = 11;
        break;
    case 2:
    case 3:
    case 6:
    case 7:
        break;
    case 4:
        EVT_AT_SetMot(QES_RYO, 8459, 0, .9f, 0, 15);
        EVT_AT_SetMot(QES_YUA, 8471, 0, .9f, 0, 15);
        QueueSkQteWait(&work->elapsed, 4, 24, 20, Qes3SecondChainsawSuccess, Qes3SecondChainsawFailure, 0);
        work->subphase = 5;
        break;
    case 5:
        if (work->timer)
            work->subphase = 8;
        else
            work->subphase = 11;
        break;
    case 8:
        EVT_AT_SetCam(3010, SHEN_NAME4('B', 'A', 'S', 'E'), SHEN_NAME4('B', 'A', 'S', 'E'), 0, 0, 35);
        EVT_AT_SetPos(QES_YUA, QES_RYO, .09f, 0, 1.55f, 30);
        EVT_AT_SetAngY(QES_YUA, QES_RYO, 0, 30);
        EVT_AT_SetMot(QES_RYO, 8460, 0, .9f, 0, 15);
        EVT_AT_SetMot(QES_RYO, 8457, 0, .9f, 0, 30);
        EVT_AT_SetMot(QES_YUA, 8472, 0, .9f, 0, 15);
        EVT_AT_SetMot(QES_YUA, 8466, 0, .9f, 0, 30);
        EVT_AT_QTE(0, 16, 0, 42, 4);
        work->subphase = 9;
        frames = 42;
        break;
    case 9: {
        int result = FTBL.qteBattleUtil(4, 0, 0, 0, 0);
        if (!result)
            return frames;
        if (result == 1) {
            work->subphase = 10;
            frames = Qes3ThirdChainsawSuccess();
        } else {
            work->subphase = 11;
            frames = Qes3ThirdChainsawFailure();
        }
        break;
    }
    case 10:
        Queue_EVT_AT_Cling(SHEN_NAME4('a', '3', '9', '2'), 0, 0, 0, 0, 0, 1);
        Queue_EVT_AT_Cling(QES3_POLE, 0, 0, 0, 0, 0, 1);
        FTBL.AT_SetLocalBaseChara(QES3_POLE, 0xffffffffU);
        FTBL.EV_LoadAudio("0296E000", 1);
        QueueSkAuthorStart(work->task, SHEN_NAME4('Q', 'T', 'E', '_'), Qes3AuthorAudioCallback, 0, 0);
        work->phase = 4;
        work->subphase = 0;
        break;
    case 11:
        Queue_EVT_AT_Cling(QES3_POLE, 0, 0, 0, 0, 30, 1);
        EVT_AT_CharaDisp(QES_RYO, 30, 0);
        QueueQesRetryFade(0);
        qes3RetryCanSkip = 1;
        work->phase = 7;
        work->subphase = 0;
        frames = 90;
        break;
    }
    return frames;
}
int Qes3FirstChainsawSuccess(void) {
    Vector3 attachPosition = {.323f, .094f, .016f};
    Vector3i attachRotation = {-3453, -13721, -27505};
    EVT_AT_SetPos(QES_YUA, QES_RYO, .26f, 0, 1.94f, 0);
    EVT_AT_SetAngY(QES_YUA, QES_RYO, 0, 0);
    Queue_EVT_AT_Cling(QES_CHAINSAW, QES_YUA, 14, &attachPosition, &attachRotation, 0, 0);
    EVT_AT_SetMot(QES_RYO, 8455, 0, .9f, 0, 0);
    EVT_AT_SetMot(QES_YUA, 8464, 0, .9f, 0, 0);
    EVT_AT_SetCam(3001, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetSound(1386, 10);
    EVT_AT_SetVoice("0296A002", 10);
    {
        Vector3 offset = {0, .3f, 0};
        QueueQes3Spark(0, &offset, qes3FloorHeight, 20, 20, 0);
    }
    return 0;
}
int Qes3FirstChainsawFailure(void) {
    Vector3 position = {.193f, .197f, .098f};
    Vector3i rotation = {1396, 56023, 40636};
    Queue_EVT_AT_Cling(QES_CHAINSAW, QES_YUA, 14, &position, &rotation, 0, 0);
    EVT_AT_SetPos(QES_YUA, QES_BASE, .13f, 0, -.47f, 0);
    EVT_AT_SetAngY(QES_YUA, QES_BASE, 150, 0);
    EVT_AT_SetMot(QES_YUA, 8467, 0, .5f, 0, 0);
    EVT_AT_SetCam(3005, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCamRot(.4f, .4f, .7f, 10);
    EVT_AT_SetSound(1387, 15);
    EVT_AT_SetVoice("0296A006", 10);
    return 20;
}
int Qes3SecondChainsawSuccess(void) {
    QueueQes3SoundIntensity(1, 1, 0, 5);
    QueueQes3SoundIntensity(2, 2, 0, 50);
    EVT_AT_SetPos(QES_YUA, QES_RYO, .09f, 0, 1.55f, 0);
    EVT_AT_SetAngY(QES_YUA, QES_RYO, 0, 0);
    EVT_AT_SetMot(QES_RYO, 8456, 0, .9f, 0, 0);
    EVT_AT_SetMot(QES_YUA, 8465, 0, .9f, 0, 0);
    EVT_AT_SetCam(3002, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetSound(1386, 5);
    EVT_AT_SetVoice("0296A004", 0);
    {
        Vector3 offset = {0, .3f, 0};
        QueueQes3Spark(1, &offset, qes3FloorHeight, 45, 70, 5);
    }
    return 40;
}
int Qes3SecondChainsawFailure(void) {
    Vector3 position = {.254f, .167f, -.192f};
    Vector3i rotation = {48046, 61921, 56769};
    EVT_AT_SetPos(QES_YUA, QES_BASE, .02f, 0, -.87f, 0);
    EVT_AT_SetAngY(QES_YUA, QES_BASE, 180, 0);
    Queue_EVT_AT_Cling(QES_CHAINSAW, QES_YUA, 14, &position, &rotation, 0, 0);
    EVT_AT_SetMot(QES_YUA, 8468, 0, 1, 0, 0);
    EVT_AT_SetCam(3006, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCamRot(.6f, .2f, .7f, 10);
    EVT_AT_SetSound(1387, 10);
    EVT_AT_SetVoice("0296A006", 10);
    return 20;
}
int Qes3ThirdChainsawSuccess(void) {
    EVT_AT_SetPos(QES_YUA, QES_RYO, .09f, 0, 1.55f, 0);
    EVT_AT_SetAngY(QES_YUA, QES_RYO, 0, 0);
    EVT_AT_SetMot(QES_RYO, 8457, 0, .9f, 0x40000000U, 0);
    EVT_AT_SetMot(QES_YUA, 8466, 0, .9f, 0x40000000U, 0);
    EVT_AT_SetCam(3003, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCam(3009, QES_BASE, QES_BASE, 0, 0, 30);
    EVT_AT_SetCam(3004, QES_BASE, QES_BASE, 0, 0, 90);
    EVT_AT_SetSound(1386, 15);
    QueueQes3SoundIntensity(1, 1, 0, 5);
    QueueQes3SoundIntensity(2, 2, 0, 110);
    EVT_AT_SetVoice("0296A005", 120);
    {
        Vector3 offset = {0, .3f, 0};
        QueueQes3Spark(2, &offset, qes3FloorHeight, 80, 45, 15);
    }
    return 140;
}
int Qes3ThirdChainsawFailure(void) {
    Vector3 position = {.335f, .058f, -.055f};
    Vector3i rotation = {20264, 50791, 11494};
    EVT_AT_CharaDisp(QES_RYO, 0, 1);
    EVT_AT_SetPos(QES_YUA, QES_BASE, -.22f, 0, -.88f, 0);
    EVT_AT_SetAngY(QES_YUA, QES_BASE, 0, 0);
    Queue_EVT_AT_Cling(QES_CHAINSAW, QES_YUA, 14, &position, &rotation, 0, 0);
    EVT_AT_SetMot(QES_RYO, 0xf003, 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(QES_YUA, 8469, 0, 1, 0, 0);
    EVT_AT_SetCam(3007, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCamRot(.2f, .4f, .7f, 10);
    EVT_AT_SetSound(1387, 10);
    EVT_AT_SetVoice("0296A006", 10);
    return 20;
}
int Qes3CommandOutcome(Qes3EventWork *work) {
    int frames = 0;
    if (FTBL.qteBattleUtil(6, 0, 0, 0, 0) == 4)
        work->phase = 4;
    else {
        frames = Qes3FirstChainsawFailure();
        Queue_EVT_AT_Cling(QES3_POLE, 0, 0, 0, 0, frames + 30, 1);
        QueueQesRetryFade(frames);
        frames += 90;
        qes3RetryCanSkip = 1;
        work->phase = 7;
    }
    return frames;
}
int Qes3Fight(Qes3EventWork *work) {
    int frames = 0;
    switch (work->subphase) {
    case 0:
        if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "QES3QTE", 0, 0))
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "QES3QTE", 0, 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"QES3BTL", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        qes3MotionHandle = FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "TOG_YUA.MOT");
        FTBL.EV_LoadAudio("0296E000", 2);
        FTBL.EV_spmBeginSampleExecute(0);
        QueueQes3SoundIntensity(0, 0, 0, 0);
        FreeAllQes3Sparks();
        EVT_AT_SetCam(4000, 0xffffffffU, 0xffffffffU, 0, 0, 0);
        EVT_AT_SetPos(SHEN_NAME4('B', 'A', 'S', 'E'), 0xffffffffU, 224.5f, qes3FloorHeight, 146.4f, 0);
        EVT_AT_SetAngY(SHEN_NAME4('B', 'A', 'S', 'E'), 0xffffffffU, 0, 0);
        EVT_AT_SetSound(2973, 0);
        EVT_AT_SetMot(QES_REN, 32519, 400, 1, 0x40000000, 0);
        EVT_AT_SetMot(QES_RYO, 306, 0, 1, 0x40000000, 0);
        EVT_AT_SetMot(QES_YUA, 2091, 0, 1, 0x60000000, 0);
        EVT_AT_SetAng(QES_RYO, 0xffffffffU, 0, 26.1749267578125f, 0, 0);
        EVT_AT_SetAng(QES_YUA, 0xffffffffU, 0, 206.1749267578125f, 0, 0);
        work->subphase++;
        break;
    case 1: {
        void *player;
        int health;
        FTBL.qteBattleUtil(5, 0, 0, 0, 0);
        FTBL.shenStartFGST(10, 10, 0, 0);
        player = FTBL.ctrlGetCharaByName(QES_RYO);
        health = FTBL.vfmDispatchControl(14, 141, 0, -1) * 100 + 200;
        FTBL.shenInitFightData(player, 0, 0, 0, health, 0);
        FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(QES_YUA), 0, 1, 1, 400, 10);
        FTBL.vfCopyPosFromEntity(0, 0, 220.8f, 174.7f, 3.5f);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_vfBattleUtil(3, 0x800, 1);
        FTBL.vfmQueueFightStart(2, 99, 1, 0, -1);
        FTBL.vfmDispatchControl(8, 0, (void *)13, 1);
        work->subphase++;
        break;
    }
    case 2: {
        int health = FTBL.btlGetCharaFlag(1, FTBL.ctrlGetCharaByName(QES_YUA), 0);
        if (FTBL.IsFightActive() && health > 20)
            goto done;
        RestoreQes3FightCharacter(QES_RYO);
        RestoreQes3FightCharacter(QES_YUA);
        EVT_AT_CharaDisp(QES_REN, 0, 0);
        if (health <= 20) {
            EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 0);
            FTBL.EV_lightLoad(SHEN_NAME4('l', '0', '0', '1'));
            frames = 30;
            work->subphase++;
        } else {
            int count = FTBL.vfmDispatchControl(14, 77, 0, -1);
            if (count > 0)
                count--;
            FTBL.vfmDispatchControl(14, 77, (void *)count, 1);
            count = FTBL.vfmDispatchControl(14, 141, 0, -1);
            if (count < 15)
                count++;
            FTBL.vfmDispatchControl(14, 141, (void *)count, 1);
            FTBL.qteBattleUtil(0, 0, 0, 0, 0);
            FTBL.qteBattleUtil(2, 0, 0, 0, 0);
            EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 0);
            FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('R', 'T', 'R', '2'));
            qes3RetryCanSkip = 1;
            work->phase = 6;
            work->subphase = 0;
            frames = 60;
            goto done;
        }
        break;
    }
    case 3:
        if (FTBL.IsFightActive())
            FTBL.check_dead_status(1);
        QueueSkAuthorStart(work->task, SHEN_NAME4('B', 'T', 'L', '_'), Qes3AfterFightAuthorCallback, 0, 0);
        EVT_AT_MenCtrl(30, 255, 0, 0, 0, 0, 0, 0, 0, 0);
        work->subphase++;
        break;
    case 4:
        FTBL.EV_cuffsSetFlags();
        FTBL.DeleteMotion(qes3MotionHandle);
        qes3MotionHandle = (void *)-1;
        if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "QES3BTL", 0, 0))
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "QES3BTL", 0, 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"QES3END", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        Queue_EVT_UTL_LoadNPCChara_3(qes3CleanupCharacters, work->task);
        work->subphase++;
        break;
    case 5:
        FTBL.EV_LoadCutsceneFromCurrentScene("0364A000");
        FTBL.EV_LoadAudio("0364A000", 0);
        QueueSkAuthorStart(work->task, SHEN_NAME4('E', 'N', 'D', '_'), 0, 0, 0);
        work->subphase = 0;
        work->phase = 7;
        break;
    }
done:
    return frames;
}
int Qes3Finish(Qes3PhaseWork *work) {
    FTBL.ST_LoadTitleFade();
    work->phase = 7;
    return 30;
}
void QesAngleCallback(void *data) {
    QesAngleWork *work = data;
    if (work->frames-- > 0)
        EVT_AT_SetAngY(work->character, work->character, work->degrees, 0);
    else
        FTBL.HLib_DestroyCurrentTask();
}
void QueueQesAngle(shen_name character, float degrees, int frames, int delay) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(QesAngleCallback, 6, 11, sizeof(QesAngleWork), TASK_EVNT);
    QesAngleWork *work;
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(task, delay);
    work = FTBL.HLib_GetTaskParameter(task);
    work->character = character;
    work->degrees = degrees;
    work->frames = frames;
}
void QueueQes3Spark(short index, const Vector3 *offset, float floorHeight, int frames, int totalFrames, int delay) {
    Vector3 zero = {0, 0, 0};
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Qes3SparkCallback, 6, 11, sizeof(Qes3SparkWork), TASK_EVNT);
    Qes3SparkWork *work;
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(task, delay);
    work = FTBL.HLib_GetTaskParameter(task);
    work->index = index;
    work->frames = frames;
    work->retireFrames = totalFrames - frames;
    work->offset = *offset;
    CreateQes3Sparks(work->index, &zero, floorHeight, 4);
}
void Qes3SparkCallback(void *data) {
    Qes3SparkWork *work = data;
    Vector3 position, point;
    Vector3i rotation;
    if (work->frames-- > 0) {
        FTBL.GetCharaPosition(QES3_POLE, 0xffffffffU, &position, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(QES3_POLE, &rotation, 0x40000000);
        point = work->offset;
        FTBL.ApplyScenarioTranslationAndRotation(&position, &rotation, &point);
        UpdateQes3Sparks(work->index, &point);
    } else {
        StopQes3Sparks(work->index);
        if (work->retireFrames-- < 0) {
            FreeQes3Sparks(work->index);
            FTBL.HLib_DestroyCurrentTask();
        }
    }
}
void RestoreQes3FightCharacter(shen_name character) {
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(character), 3);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(character), 7, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(character), 69, 2, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 55, 2);
}
void Qes3AuthorAudioCallback(void *data) {
    int frame = FTBL.EV_authSceneCtrl(-6);
    Vector3 position = {0, .3f, 0};
    if (frame == 70)
        QueueQes3SoundIntensity(0, 0, 0, 0);
}
void Qes3AfterFightAuthorCallback(void *data) {
    switch ((short)FTBL.EV_authSceneCtrl(-6)) {
    case 0:
        FTBL.EV_SetMapLightingPlacementEnabled(3, 0);
        break;
    case 581:
        FTBL.EV_cuffsAttach(QES_RYO, 0, QES_YUA, 1, .3f);
        break;
    case 881:
        FTBL.EV_cuffsSetFlags();
        break;
    case 1001:
        FTBL.EV_cuffsAttach(QES_RYO, 0, QES_YUA, 1, .3f);
        break;
    case 1050:
        FTBL.EV_cuffsSetFlags();
        break;
    case 1311:
        FTBL.EV_cuffsAttach(QES_RYO, 0, QES_YUA, 1, .3f);
        break;
    case 1341:
        FTBL.EV_cuffsSetFlags();
        break;
    case 1511:
        FTBL.EV_cuffsAttach(QES_RYO, 0, QES_YUA, 1, .3f);
        break;
    case 1631:
        FTBL.EV_cuffsSetFlags();
        break;
    case 1711:
        FTBL.EV_cuffsAttach(QES_RYO, 0, QES_YUA, 1, .3f);
        break;
    case 1926:
        FTBL.EV_cuffsSetFlags();
        break;
    case 2030:
        FTBL.EV_cuffsAttach(QES_RYO, 0, QES_YUA, 1, .3f);
        FTBL.EV_SetMapLightingPlacementEnabled(3, 1);
        break;
    case 2221:
        FTBL.EV_cuffsSetFlags();
        break;
    }
}
void QueueQesRetryFade(int delay) {
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    enum { fadeComponent = 255 };
#else
    enum { fadeComponent = 0 };
#endif
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 255, fadeComponent, fadeComponent, delay);
    EVT_AT_MenCtrl(30, 255, 255, fadeComponent, fadeComponent, 255, 0, 0, 0, delay + 60);
}
#endif
