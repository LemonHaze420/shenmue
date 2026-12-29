#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/QES2/src/qes2.h"

static int qes2TinState;
static short qes2EntryMode;
static float qes2FloorHeight;
const EventMoveWaypoint qes2MovementWaypoints[25] = {
    {{246.3f, 100, 125.4f}, 90},
    {{221.9f, 100, 125.3f}, 90},
    {{-1, -1, -1}, 0},
    {{246, 100, 126.6f}, 90},
    {{221.2f, 100, 125.9f}, 90},
    {{-1, -1, -1}, 0},
    {{248.4f, 100, 148.2f}, 90},
    {{235.9f, 100, 147.6f}, 90},
    {{-1, -1, -1}, 0},
    {{223.4f, 100, 159.1f}, 150},
    {{-1, -1, -1}, 0},
    {{215.4f, 100, 174.4f}, 110},
    {{-1, -1, -1}, 0},
    {{218.3f, 100, 142.6f}, 240},
    {{248.4f, 100, 148.5f}, 90},
    {{-1, -1, -1}, 0},
    {{248.6f, 100, 148.7f}, 180},
    {{249.9f, 100, 167}, 270},
    {{256.2f, 100, 168.2f}, 270},
    {{-1, -1, -1}, 0},
    {{247.4f, 100, 127.3f}, 180},
    {{247.2f, 100, 139.8f}, 270},
    {{-1, -1, -1}, 0},
    {{199.9f, 100, 147.5f}, 270},
    {{-1, -1, -1}, 0},
};
const int qes2TinParts[47] = {198, 181, 187, 192, 193, 194, 191, 196, 197, 195, 182, 184, 183, 185, 186, 188, 189, 190, 180, 159, 155, 163, 168, 172,
                              176, 179, 158, 162, 164, 154, 167, 171, 175, 177, 152, 160, 156, 165, 169, 173, 178, 153, 161, 157, 166, 174, 170};
const unsigned int qes2MovementMotions[7] = {0, 0, 8136, 0, 8136, 0, 8136};
shen_name qes2ReadCharacters[] = {QES_RYO, QES_REN, QES_YUA, QES_INVALID};
shen_name qes2FirstCharacters[] = {QES2_SCX, QES2_SBO, QES2_KU5, QES_INVALID};
shen_name qes2SecondCharacters[] = {QES2_RKN, QES2_MRC, QES2_KK4, QES_INVALID};
shen_name qes2SurroundCharacters[] = {QES2_TB2, QES2_SD7, QES2_WD4, QES2_AD4, QES2_KD7, QES_INVALID};

void *memset(void *, int, unsigned int);

static __inline__ int Qes2GetEntryMode(void) {
    return g_entryPoint & 1;
}

void Qes2Main(short entry) {
    FTBL.SetLoadingBusy();
    if (g_currentMap == QES2_AREA) {
        qes2EntryMode = Qes2GetEntryMode();
        FTBL.EV_lightLoad(0);
        FTBL.PushGlobalLightingProgram();
        FTBL.SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    } else {
        qes2EntryMode = entry;
    }
    FTBL.SetPlayerControlEnabled(0);
    QueueClearNpcs(Qes2Enqueue, 0);
}

void Qes2Enqueue(void *data) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Qes2Callback, 4, 11, sizeof(Qes2EventWork), TASK_EVNT);
    Qes2EventWork *work = FTBL.HLib_GetTaskParameter(task);
    memset(work, 0, sizeof(*work));
    work->task = task;
    work->characters = Queue_EVT_AT_ReadChr(task, qes2ReadCharacters);
    work->phase = 0;
    EventDebugRegister(3, Qes2PrepareCleanup, work, 300000);
}

int Qes2Initialize(Qes2EventWork *work) {
    Vector3 attachPosition = {.202f, .1f, -.044f};
    Vector3i attachRotation = {3731, 56251, 35862};
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "QES2", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "QES2", 0, 0);
    FTBL.CreateEventCharacter(3, 0, QES_BASE);
    FTBL.CreateEventCharacter(3, 0, QES_DUMMY);
    SaveSkSound();
    FTBL.EV_LoadCutsceneFromCurrentScene("0291A000");
    FTBL.EV_LoadAudio("0291A000", 0);
    FTBL.EV_spmBeginSampleExecute(0);
    ResetSkQteRetryCount();
    InitializeQesSound(1951);
    FTBL.SetScenarioCharacterFlag40(QES_RYO, 0);
    FTBL.EV_FreeAuthorPak(1, "0295");
    FTBL.EV_FreeAuthorPak(1, "S2BV");
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(QES_RYO));
    FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(QES_RYO));
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(QES_RYO), 1);
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(QES_REN), 1);
    FTBL.SetFacialBlinkDelay(FTBL.ctrlGetCharaByName(QES_RYO), 0);
    FTBL.SetFacialBlinkDelay(FTBL.ctrlGetCharaByName(QES_REN), 0);
    EVT_UTL_SetNPCLowQualityHands(0);
    EVT_MV_ResetMoveMain();
    if (g_currentMap == QES2_AREA) {
        qes2FloorHeight = 100;
    } else {
        Vector3 position;
        FTBL.GetCharaPosition(QES_RYO, QES_INVALID, &position, 0x40000000);
        qes2FloorHeight = position.y;
    }
    FTBL.qteBattleUtil(1, 0, 0, 0, 0);
    FTBL.qteBattleUtil(0, 0, 0, 0, 0);
    FTBL.qteBattleUtil(2, 0, 0, 0, 0);
    Queue_EVT_AT_Cling(QES2_CHAINSAW, QES_YUA, 14, &attachPosition, &attachRotation, 0, 0);
    work->phase = 1;
    EVT_UTL_SaveDateTime();
    EventDebugCheck(3, 4);
    return 0;
}

void Qes2PrepareCleanup(void *data) {
    Qes2Cleanup(data);
}

int Qes2Finish(Qes2EventWork *work) {
    int wait = 0;
    if (g_currentMap == QES2_AREA) {
        EVT_AT_MenCtrl(30, 255, 0, 0, 0, 0, 0, 0, 0, 60);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        SHENMUE_EVENT_USE(work);
        wait = 60;
        EVT_MV_CancelAllMoveMain();
        if (qes2EntryMode)
            work->phase = 1;
        else
            work->phase = 1;
        work->subphase = 0;
    } else {
        wait = 60;
        FTBL.spmFadeOut(0);
        FTBL.HLib_SetCurrentTaskTo(Qes2Cleanup);
    }
    return wait;
}

void Qes2Cleanup(void *data) {
    Qes2EventWork *work = data;
    EVT_UTL_FreeNPCChara(qes2FirstCharacters);
    EVT_UTL_FreeNPCChara(qes2SecondCharacters);
    EVT_UTL_FreeNPCChara(qes2SurroundCharacters);
    FTBL.qteBattleUtil(5, 0, 0, 0, 0);
    FTBL.EV_FreeAuthorPak(0, "0295");
    FTBL.EV_FreeAuthorPak(0, "S2BV");
    StopQesSound();
    FTBL.SetScenarioCharacterFlag40(QES_RYO, 1);
    FTBL.SetFacialBlinkDelay(FTBL.ctrlGetCharaByName(QES_RYO), 90);
    FTBL.SetFacialBlinkDelay(FTBL.ctrlGetCharaByName(QES_REN), 90);
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(QES_RYO));
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(QES_REN));
    FTBL.EV_stepSetFlags(354, 0);
    FTBL.EV_stepSetFlags(395, 0);
    Queue_EVT_AT_Cling(QES2_CHAINSAW, 0, 0, 0, 0, 0, 1);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    FTBL.SetScenarioCharacterKillMode(QES_BASE, 1);
    FTBL.SetScenarioCharacterKillMode(QES_DUMMY, 1);
    ET_AT_KillWork(work->characters);
    EVT_AT_SetPos(QES_RYO, QES_INVALID, 241.4f, 157.6f, 126.4f, 0);
    EVT_AT_SetAngY(QES_RYO, QES_INVALID, 270, 0);
    EVT_AT_SetMot(QES_RYO, 0xf003, 0, 1, 0x40000000U, 0);
    RestoreSkSound();
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "QES2", 0, 0);
    FTBL.scenFreeEvent("QES2.EV3");
    EventDebugUnregister(3);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.FinishLoading();
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
}

void Qes2Callback(void *data) {
    Qes2EventWork *work = data;
    int delay = 0;
    if (!work->subphase && work->phase != 0 && work->phase != 14)
        Qes2HideCharacters();
    switch (work->phase) {
    case 0:
        delay = Qes2Initialize(work);
        break;
    case 1:
        delay = Qes2FirstChase(work);
        break;
    case 2:
        delay = Qes2FirstPairedFight(work);
        break;
    case 3:
        delay = Qes2FirstFloorboard(work);
        break;
    case 4:
        delay = Qes2SecondFloorboard(work);
        break;
    case 7:
        delay = Qes2Drawers(work);
        break;
    case 8:
        delay = Qes2SecondPairedFight(work);
        break;
    case 9:
        delay = Qes2TinEncounter(work);
        break;
    case 10:
        delay = Qes2TinClear(work);
        break;
    case 11:
        delay = Qes2ShopEscape(work);
        break;
    case 12:
        delay = Qes2Surrounded(work);
        break;
    case 13:
        delay = Qes2DefeatAudio(work);
        break;
    case 14:
        delay = Qes2Finish(work);
        break;
    }
    if (delay > 0)
        FTBL.HLib_SetupTaskDelay(delay);
}

int Qes2FirstChase(Qes2EventWork *work) {
    int delay = 0;
    if (!work->subphase) {
        EVT_UTL_RestoreDateTime();
        EVT_UTL_FreeNPCChara(qes2SecondCharacters);
        EVT_UTL_FreeNPCChara(qes2SurroundCharacters);
        Queue_EVT_UTL_LoadNPCChara_3(qes2FirstCharacters, work->task);
        ++work->subphase;
    } else {
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        Qes2ShowCharacter(QES_REN, 1);
        Qes2ShowCharacter(QES_YUA, 1);
        Qes2ShowCharacter(QES2_KU5, 0);
        EVT_AT_CharaDisp(QES2_KU5, 105, 0);
        Queue_EVT_AT_PlayDynamix(QES2_TIN, "ITTO", 2, 3, 47, qes2TinParts, 1, 0);
        EVT_AT_SetMot(QES_RYO, 0xf003, 0, 1, 0x40000000U, 0);
        EVT_AT_SetMot(QES_RYO, 8136, 0, 1, 0, 50);
        EVT_AT_SetMot(QES_REN, 0xf003, 0, 1, 0x40000000U, 0);
        EVT_AT_SetMot(QES_REN, 8136, 0, 1, 0, 45);
        EVT_AT_SetMot(QES_REN, 8165, 0, 1, 0, 147);
        EVT_AT_SetMot(QES_REN, 8148, 0, 0.9f, 0, 165);
        EVT_AT_SetMot(QES2_KU5, 8136, 0, 1, 0, 105);
        EVT_AT_SetMot(QES2_KU5, 8175, 0, 1, 0, 127);
        EVT_AT_SetMot(QES2_KU5, 8130, 0, 0.9f, 0, 165);
        EVT_AT_SetMot(QES_YUA, 8194, 0, 1, 0x60000000U, 0);
        EVT_AT_SetPos(QES_BASE, QES_INVALID, 249.2f, qes2FloorHeight, 167.2f, 0);
        EVT_AT_SetAngY(QES_BASE, QES_INVALID, 0, 0);
        EVT_AT_SetPos(QES_RYO, QES_BASE, -0.699999988079071f, 0, -7.800000190734863f, 0);
        EVT_AT_SetAngY(QES_RYO, QES_BASE, 0, 0);
        EVT_AT_SetPos(QES_REN, QES_BASE, 0.4000000059604645f, 0, -11.800000190734863f, 0);
        EVT_AT_SetAngY(QES_REN, QES_BASE, 0, 0);
        EVT_AT_SetPos(QES_YUA, QES_BASE, 1.5f, 0, 0.1f, 0);
        EVT_AT_SetAngY(QES_YUA, QES_BASE, 90, 0);
        EVT_AT_SetPos(QES2_KU5, QES_BASE, -26.8f, 0, -20.5f, 105);
        EVT_AT_SetAngY(QES2_KU5, QES_BASE, 270, 105);
        EVT_AT_SetFaceLooks(QES_RYO, 1, 0, 1, 0);
        EVT_AT_SetFaceLooks(QES_REN, 1, 0, 1, 0);
        EVT_AT_SetAngY(QES_REN, QES2_KU5, 180, 165);
        EVT_AT_SetAngY(QES2_KU5, QES2_KU5, 180, 127);
        EVT_AT_SetAngY(QES2_KU5, QES2_KU5, 180, 165);
        EVT_AT_SetVoice("0295B001", 0);
        EVT_AT_SetVoice("0295C002", 65);
        EVT_AT_SetVoice("0295C003", 120);
        EVT_AT_SetCam(1001, QES_BASE, QES_BASE, 0, 0, 0);
        EVT_AT_SetCam(-2, 0, 0, -5, 0, 45);
        EVT_AT_SetCam(1002, QES_BASE, QES_BASE, 0, 0, 105);
        QueueQesAngle(QES_RYO, 6, 15, 85);
        QueueQesAngle(QES_REN, 3, 30, 60);
        QueueQesSoundIntensity(20, 80, 150, 0);
        work->subphase = 0;
        work->phase = 2;
    }
    delay = 150;
    return delay;
}

int Qes2FirstPairedFight(Qes2EventWork *work) {
    int delay = 0;
    if (!work->subphase) {
        Qes2ShowCharacter(QES_REN, 1);
        Qes2ShowCharacter(QES2_KU5, 1);
        Qes2ShowCharacter(QES2_SCX, 1);
        Qes2ShowCharacter(QES2_SBO, 1);
        InitializeQes2FirstPairedSequence(224.9f, qes2FloorHeight, 147, 90);
        SetQes2FirstPairedCharacters(QES_RYO, QES2_SCX, QES2_SBO);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES_RYO), 0, 0, 16);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES_RYO), 1, 0, 16);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES2_KU5), 0, 0, 16);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES2_KU5), 1, 0, 16);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES2_SCX), 0, 0, 16);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES2_SCX), 1, 0, 16);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES2_SBO), 0, 0, 16);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES2_SBO), 1, 0, 16);
        ++work->subphase;
    } else {
        int result = UpdateQes2FirstPairedSequence(work->qteResult);
        if (result != -1) {
            FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES_RYO), 0, 2, 16);
            FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES_RYO), 1, 2, 16);
            if (result == 1) {
                EVT_AT_CharaDisp(QES2_SCX, 0, 1);
                EVT_AT_CharaDisp(QES2_SBO, 0, 1);
                EVT_UTL_FreeNPCChara(qes2FirstCharacters);
                Queue_EVT_UTL_LoadNPCChara_3(qes2SecondCharacters, 0);
                work->phase = 3;
            } else {
                work->phase = 13;
                IncrementSkQteRetryCount();
                EVT_MV_CancelAllMoveMain();
                FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                delay = 30;
            }
            work->subphase = 0;
        }
    }
    return delay;
}

int Qes2FirstFloorboard(Qes2EventWork *work) {
    int delay = 0;
    switch (work->subphase) {
    case 0:
        Qes2ShowCharacter(QES_REN, 1);
        EVT_AT_SetCam(-2, 0, 0, -5, 0, 0);
        EVT_AT_SetPosAng(QES_RYO, QES_INVALID, 224.5f, 151.1f, 157.5f, 0);
        EVT_AT_SetPosAng(QES_REN, QES_INVALID, 225.2f, 149, 170, 0);
        EVT_AT_SetMot(QES_RYO, 8136, 0, 1, 0x40000000U, 0);
        EVT_AT_SetMot(QES_REN, 8136, 0, 1.5f, 0x40000000U, 0);
        QueueQesAngle(QES_REN, -3, 5, 15);
        EVT_AT_SetVoice("0295C004", 0);
        delay = 30;
        ++work->subphase;
        break;
    case 1:
        Qes2ShowCharacter(QES_REN, 1);
        EVT_AT_SetPos(QES_BASE, QES_INVALID, 220.9f, qes2FloorHeight, 167, 0);
        EVT_AT_SetAngY(QES_BASE, QES_INVALID, 150, 0);
        EVT_AT_SetPos(QES_FLOORBOARD, QES_INVALID, 220.3f, qes2FloorHeight, 167.3f, 0);
        EVT_AT_SetAngY(QES_FLOORBOARD, QES_INVALID, 180, 0);
        Qes2QueueFloorboardQte(work);
        ++work->subphase;
        break;
    case 2:
        EVT_AT_SetCam(-2, 0, 0, -5, 0, 0);
        EVT_AT_CharaDisp(QES_REN, 0, 0);
        EVT_AT_SetPosAng(QES_RYO, QES_INVALID, 219.8f, 170, 135, 0);
        EVT_AT_SetPosAng(QES_REN, QES_INVALID, 218.6f, 172.5f, 112.5f, 0);
        EVT_AT_SetMot(QES_RYO, 8136, 0, 1, 0x40000000U, 0);
        EVT_AT_SetMot(QES_REN, 8136, 0, 1, 0x40000000U, 0);
        EVT_AT_SetVoice("0295C007", 0);
        QueueQesAngle(QES_RYO, -1, 20, 10);
        QueueQesAngle(QES_REN, -1, 10, 30);
        work->phase = 4;
        work->subphase = 0;
        delay = 30;
        break;
    }
    return delay;
}

int Qes2SecondFloorboard(Qes2EventWork *work) {
    switch (work->subphase) {
    case 0:
        EVT_MV_CancelAllMoveMain();
        EVT_AT_SetVoice("0295C008", 10);
        Qes2ShowCharacter(QES_REN, 1);
        EVT_AT_SetPos(QES_BASE, QES_INVALID, 208.2f, qes2FloorHeight, 178.2f, 0);
        EVT_AT_SetAngY(QES_BASE, QES_INVALID, 90, 0);
        EVT_AT_SetPos(QES_FLOORBOARD, QES_INVALID, 206.3f, qes2FloorHeight, 178.4f, 0);
        EVT_AT_SetAngY(QES_FLOORBOARD, QES_INVALID, 90, 0);
        Qes2QueueFloorboardQte(work);
        ++work->subphase;
        break;
    case 1:
        work->phase = 7;
        work->subphase = 0;
        break;
    }
    return 0;
}

void Qes2QueueFloorboardQte(Qes2EventWork *work) {
    EVT_AT_SetPos(QES_RYO, QES_BASE, 0, 0, 5, 0);
    EVT_AT_SetAngY(QES_RYO, QES_BASE, 0, 0);
    EVT_AT_SetPos(QES_REN, QES_BASE, 0, 0, 0, 0);
    EVT_AT_SetAngY(QES_REN, QES_BASE, 0, 0);
    EVT_AT_SetCam(2000, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetMot(QES_RYO, 0xf006, 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(QES_REN, 8135, 40, 1, 0x40000000U, 0);
    EVT_AT_SetMot(QES_REN, 0xf006, 0, 1, 0, 20);
    Queue_EVT_AT_PlayDynamix(QES_FLOORBOARD, "FLBD", 2, 3, 10, 0, 1, 0);
    QueueSkQteWait(work->qteResult, 256, 24, 16, Qes2FloorboardSuccess, Qes2FloorboardFailure, 0);
}

int Qes2FloorboardSuccess(void) {
    EVT_AT_SetPosAng(QES_RYO, QES_BASE, 0, 0, 1.5f, 0);
    EVT_AT_SetMot(QES_RYO, 8167, 10, 1, 0x40000000U, 0);
    EVT_AT_DispBlur(QES_RYO, 1, 7, 1, 0, 40, 0);
    EVT_AT_CharaDisp(QES_REN, 0, 1);
    EVT_AT_SetCam(2003, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetVoice("0295A002", 0);
    return 20;
}

int Qes2FloorboardFailure(void) {
    EVT_AT_SetPosAng(QES_RYO, QES_BASE, 0, 0, 1.5f, 0);
    EVT_AT_SetPos(QES_RYO, QES_RYO, 0.5f, 0, 0, 45);
    EVT_AT_SetPos(QES_REN, QES_BASE, -0.5f, 0, -3.5f, 0);
    EVT_AT_SetPos(QES_REN, QES_RYO, -0.56f, 0, -0.95999998f, 45);
    EVT_AT_SetPos(QES_DUMMY, QES_FLOORBOARD, 0, -0.6f, 0, 0);
    EVT_AT_SetMot(QES_RYO, 8147, 0, 1, 0, 0);
    EVT_AT_SetMot(QES_RYO, 8139, 60, 1, 0x44000000U, 45);
    EVT_AT_SetMot(QES_REN, 8134, 50, 1, 0, 0);
    EVT_AT_SetMot(QES_REN, 8131, 60, 1, 0x44000000U, 45);
    Queue_EVT_AT_PlayDynamix(QES_FLOORBOARD, "FLBD", 2, 206, 10, 0, 2, 10);
    QueueEventSmoke(0, QES_DUMMY, QES_INVALID, 20, 2, 0, 108);
    EVT_AT_SetCam(2001, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCam(2002, QES_BASE, QES_BASE, 0, 0, 45);
    EVT_AT_SetVoice("0295A004", 0);
    if (FTBL.shenGetRandomInt32(2))
        EVT_AT_SetVoice("0295C006", 45);
    else
        EVT_AT_SetVoice("0295C009", 45);
    return 130;
}

int Qes2Drawers(Qes2EventWork *work) {
    int delay = 0;
    switch (work->subphase) {
    case 0:
        QueueQesSoundIntensity(-1, 60, 120, 0);
        Qes2ShowCharacter(QES_REN, 1);
        EVT_AT_SetPos(QES_BASE, QES_INVALID, 198.2f, qes2FloorHeight, 173.7f, 0);
        EVT_AT_SetAngY(QES_BASE, QES_INVALID, 0, 0);
        EVT_AT_SetPos(QES_RYO, QES_INVALID, 205.8f, qes2FloorHeight, 178.6f, 0);
        EVT_AT_SetAngY(QES_RYO, QES_INVALID, 90, 0);
        EVT_AT_SetPos(QES_REN, QES_INVALID, 204.1f, qes2FloorHeight, 179, 0);
        EVT_AT_SetAngY(QES_REN, QES_INVALID, 90, 0);
        EVT_AT_SetPos(QES2_DRA0, QES_INVALID, 198.1f, qes2FloorHeight, 172.5f, 0);
        EVT_AT_SetPos(QES2_DRA1, QES_INVALID, 199.2f, qes2FloorHeight, 166.1f, 0);
        EVT_AT_SetPos(QES2_DRA2, QES_INVALID, 197.7f, qes2FloorHeight + 0.9f, 172.1f, 0);
        EVT_AT_SetPos(QES2_DRA3, QES_INVALID, 199.4f, qes2FloorHeight + 0.9f, 165.3f, 0);
        EVT_AT_SetPos(QES2_DRA4, QES_INVALID, 199.5f, qes2FloorHeight, 165, 0);
        EVT_AT_SetPos(QES_BASE, QES2_DRA0, 0, 0, 0, 0);
        EVT_AT_SetAngY(QES_BASE, QES2_DRA0, 0, 0);
        EVT_AT_SetMot(QES_RYO, 8150, 0, 1, 0x40000000U, 0);
        EVT_AT_SetMot(QES_REN, 8150, 0, 1, 0x40000000U, 0);
        EVT_AT_SetMot(QES_REN, 8155, 0, 1, 0x20000000U, 40);
        EVT_AT_SetMot(QES_REN, 8150, 0, 1, 0, 70);
        QueueQesAngle(QES_RYO, -6, 15, 20);
        QueueQesAngle(QES_REN, -6, 15, 10);
        EVT_AT_SetCam(-2, 0, 0, -5, 0, 0);
        QueueSkQteWait(work->qteResult, 4, 24, 16, Qes2FirstDrawerSuccess, Qes2FirstDrawerFailure, 10);
        EVT_AT_SetVoice("0295C010", 20);
        ++work->subphase;
        break;
    case 1:
        EVT_AT_SetPos(QES_BASE, QES2_DRA1, 0, 0, 0, 0);
        EVT_AT_SetAngY(QES_BASE, QES2_DRA1, 0, 0);
        EVT_AT_SetPos(QES_RYO, QES_INVALID, 199.3f, qes2FloorHeight, 175, 0);
        EVT_AT_SetAngY(QES_RYO, QES_INVALID, 0, 0);
        EVT_AT_SetMot(QES_RYO, 8150, 0, 1, 0x40000000U, 0);
        EVT_AT_SetCam(-2, 0, 0, -5, 0, 0);
        QueueSkQteWait(work->qteResult, 64, 24, 16, Qes2SecondDrawerSuccess, Qes2SecondDrawerFailure, 0);
        ++work->subphase;
        break;
    case 2:
        if (!EVT_UTL_IsNPCCharaLoaded())
            break;
        Qes2ShowCharacter(QES2_RKN, 1);
        EVT_AT_SetCam(3100, QES_BASE, QES_BASE, 0, 0, 0);
        EVT_AT_SetCam(3101, QES_BASE, QES_BASE, 0, 0, 30);
        EVT_AT_SetCam(-2, 0, 0, -5, 0, 40);
        EVT_AT_CharaDisp(QES_RYO, 0, 1);
        EVT_AT_CharaDisp(QES_RYO, 40, 0);
        EVT_AT_SetPos(QES_RYO, QES_INVALID, 198.7f, qes2FloorHeight, 163.8f, 0);
        EVT_AT_SetAngY(QES_RYO, QES_INVALID, 0, 0);
        EVT_AT_SetPos(QES_RYO, QES_INVALID, 199.2f, qes2FloorHeight, 159.8f, 40);
        EVT_AT_SetAngY(QES_RYO, QES_INVALID, 0, 40);
        EVT_AT_SetPos(QES_REN, QES_INVALID, 198.5f, qes2FloorHeight, 158, 0);
        EVT_AT_SetAngY(QES_REN, QES_INVALID, 0, 0);
        EVT_AT_SetPos(QES_REN, QES_INVALID, 196.2f, qes2FloorHeight, 151.8f, 40);
        EVT_AT_SetAngY(QES_REN, QES_INVALID, 315, 40);
        EVT_AT_SetPos(QES2_KK4, QES_INVALID, 201.7f, qes2FloorHeight, 147.9f, 0);
        EVT_AT_SetAngY(QES2_KK4, QES_INVALID, 90, 0);
        EVT_AT_SetPos(QES2_KK4, QES_INVALID, 198.8f, qes2FloorHeight, 149.2f, 40);
        EVT_AT_SetAngY(QES2_KK4, QES_INVALID, 135, 40);
        EVT_AT_SetAngY(QES_REN, QES_REN, -45, 30);
        EVT_AT_SetAngY(QES2_KK4, QES2_KK4, -45, 30);
        EVT_AT_SetMot(QES_RYO, 8150, 0, 1, 0x40000000U, 40);
        EVT_AT_SetMot(QES_REN, 8133, 0, 1.5f, 0x40000000U, 30);
        EVT_AT_SetMot(QES_REN, 8133, 30, 1.5f, 0, 40);
        EVT_AT_SetMot(QES_REN, 8140, 0, 1, 0, 60);
        EVT_AT_SetMot(QES2_KK4, 8189, 15, 1, 0x40000000U, 0);
        EVT_AT_SetMot(QES2_KK4, 0xf006, 0, 0.7f, 0, 40);
        EVT_AT_SetMot(QES2_KK4, 8164, 0, 1, 0, 70);
        EVT_AT_SetMot(QES2_KK4, 8129, 0, 1, 0x20000000U, 85);
        EVT_AT_SetVoice("0295C011", 30);
        work->subphase = 0;
        work->phase = 8;
        delay = 70;
        break;
    }
    return delay;
}

int Qes2FirstDrawerSuccess(void) {
    EVT_AT_SetPosAng(QES_RYO, QES_BASE, 0, 2.5f, 0, 0);
    EVT_AT_SetMot(QES_RYO, 8155, 0, 1, 0, 0);
    EVT_AT_SetCam(3008, QES_BASE, QES_BASE, 0, 0, 0);
    return 30;
}

int Qes2FirstDrawerFailure(void) {
    EVT_AT_SetPosAng(QES_RYO, QES_BASE, .6f, 1.7f, 0, 0);
    EVT_AT_SetMot(QES_RYO, 8141, 50, 1, 0x60000000U, 0);
    EVT_AT_SetCam(3005, QES_BASE, QES_BASE, 0, 0, 0);
    return 20;
}

int Qes2SecondDrawerSuccess(void) {
    EVT_AT_SetPosAng(QES_RYO, QES_BASE, 0, 2.5f, 0, 0);
    EVT_AT_SetMot(QES_RYO, 8155, 0, 1, 0x20000000U, 0);
    EVT_AT_SetCam(3004, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetVoice("0295A002", 0);
    return 30;
}

int Qes2SecondDrawerFailure(void) {
    EVT_AT_SetPosAng(QES_RYO, QES_BASE, -.6f, 1.7f, 0, 0);
    EVT_AT_SetMot(QES_RYO, 8141, 50, 1, 0x40000000U, 0);
    EVT_AT_SetCam(3010, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetVoice("0295A008", 0);
    return 20;
}

int Qes2SecondPairedFight(Qes2EventWork *work) {
    int delay = 0;
    if (!work->subphase) {
        QueueQesSoundIntensity(-1, 30, 90, 0);
        Qes2ShowCharacter(QES2_RKN, 1);
        Qes2ShowCharacter(QES2_MRC, 1);
        InitializeQes2SecondPairedSequence(198.4f, qes2FloorHeight, 147.7f, 180);
        SetQes2SecondPairedCharacters(QES_RYO, QES2_RKN, QES2_MRC);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES_RYO), 0, 0, 16);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES_RYO), 1, 0, 16);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES2_RKN), 0, 0, 16);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES2_RKN), 1, 0, 16);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES2_MRC), 0, 0, 16);
        FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES2_MRC), 1, 0, 16);
        ++work->subphase;
    } else {
        int result = UpdateQes2SecondPairedSequence(work->qteResult);
        if (result != -1) {
            FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES_RYO), 0, 2, 16);
            FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(QES_RYO), 1, 2, 16);
            if (result == 1) {
                EVT_UTL_FreeNPCChara(qes2SecondCharacters);
                work->subphase = 0;
                work->phase = 9;
            } else {
                work->phase = 13;
                IncrementSkQteRetryCount();
                FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                delay = 30;
            }
            work->subphase = 0;
        }
    }
    return delay;
}

int Qes2TinEncounter(Qes2EventWork *work) {
    int delay = 0;
    switch (work->subphase) {
    case 0:
        EVT_AT_SetPos(QES_BASE, QES_INVALID, 217, qes2FloorHeight, 144, 0);
        EVT_AT_SetAngY(QES_BASE, QES_INVALID, 180, 0);
        EVT_AT_SetPos(QES_RYO, QES_BASE, 21.5f, 0, -3.8f, 0);
        EVT_AT_SetAngY(QES_RYO, QES_BASE, 90, 0);
        Queue_EVT_AT_PlayDynamix(QES2_TIN, "ITTO", 2, 3, 47, qes2TinParts, 1, 0);
        EVT_AT_SetPos(QES2_TIN, QES_BASE, 4.8f, 0, -2.4f, 0);
        EVT_AT_SetAngY(QES2_TIN, QES_BASE, 270, 0);
        EVT_AT_SetMot(QES_RYO, 8150, 0, 1, 0x40000000U, 0);
        EVT_AT_SetCam(5014, QES_BASE, QES_BASE, 0, 0, 0);
        qes2TinState = 0;
        delay = 45;
        ++work->subphase;
        break;
    case 1:
        Qes2ShowCharacter(QES_REN, 1);
        Qes2ShowCharacter(QES_YUA, 1);
        EVT_AT_SetVoice("0295C012", 0);
        EVT_AT_SetVoice("0295C013", 50);
        EVT_AT_CharaDisp(QES_RYO, 0, 1);
        EVT_AT_CharaDisp(QES_YUA, 0, 1);
        EVT_AT_CharaDisp(QES2_CHAINSAW, 0, 1);
        EVT_AT_CharaDisp(QES_REN, 0, 0);
        EVT_AT_CharaDisp(QES_RYO, 60, 0);
        EVT_AT_CharaDisp(QES_YUA, 100, 0);
        EVT_AT_CharaDisp(QES2_CHAINSAW, 100, 0);
        EVT_AT_SetPos(QES_RYO, QES_BASE, 6.8f, 0, -3.3f, 60);
        EVT_AT_SetAngY(QES_RYO, QES_BASE, 90, 60);
        EVT_AT_SetPos(QES_REN, QES_BASE, 1.2f, 0, -2.4f, 0);
        EVT_AT_SetAngY(QES_REN, QES_BASE, 30, 0);
        EVT_AT_SetPos(QES_YUA, QES_BASE, 18, 0, -5.3f, 100);
        EVT_AT_SetAngY(QES_YUA, QES_BASE, 180, 100);
        EVT_AT_SetAngY(QES_YUA, QES_YUA, -90, 140);
        EVT_AT_SetMot(QES_RYO, 8168, 0, 1, 0x40000000U, 60);
        EVT_AT_SetMot(QES_REN, 8132, 0, 1, 0x40000000U, 0);
        EVT_AT_SetMot(QES_YUA, 8194, 0, 1, 0x20000000U, 100);
        EVT_AT_SetMot(QES_YUA, 8193, 0, 1, 0x20000000U, 140);
        EVT_AT_SetCam(5005, QES_BASE, QES_BASE, 0, 0, 0);
        EVT_AT_SetCam(5000, QES_BASE, QES_BASE, 0, 0, 60);
        QueueQesSoundIntensity(-1, 20, 60, 60);
        delay = 120;
        ++work->subphase;
        break;
    case 2:
        FTBL.qteBattleUtil(8, 0, 6, GetSkQteRetryCount() * 4 + 16, 0);
        FTBL.qteBattleUtil(9, 4, 256, 0, 0);
        FTBL.qteBattleUtil(3, 0, 0, 0, 0);
        ++work->subphase;
        break;
    case 3:
        if (!FTBL.qteBattleUtil(4, 0, 0, 0, 0))
            break;
        if (FTBL.qteBattleUtil(4, 0, 0, 0, 0) == 1) {
            delay = Qes2TinSuccess();
            work->phase = 10;
        } else {
            Queue_EVT_UTL_LoadNPCChara_3(qes2SurroundCharacters, 0);
            delay = Qes2TinFailure();
            work->phase = 12;
        }
        work->subphase = 0;
        break;
    }
    return delay;
}

int Qes2TinSuccess(void) {
    QueueEventSmoke(0, QES2_TIN, QES_INVALID, 25, 80, 0, 0);
    Queue_EVT_AT_PlayDynamix(QES2_TIN, "ITTO", 2, 90, 47, qes2TinParts, 1, 10);
    EVT_AT_SetSound(1207, 15);
    EVT_AT_SetPos(QES_RYO, QES_BASE, 3.1f, 0, -3.6f, 0);
    EVT_AT_SetAngY(QES_RYO, QES_BASE, 270, 0);
    EVT_AT_SetPos(QES_YUA, QES_BASE, 8.6f, 0, -3.3f, 40);
    EVT_AT_SetAngY(QES_YUA, QES_BASE, 90, 40);
    EVT_AT_SetAngY(QES_REN, QES_REN, -90, 0);
    EVT_AT_SetMot(QES_RYO, 8196, 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(QES_YUA, 8195, 0, 1, 0x40000000U, 40);
    EVT_AT_SetMot(QES_REN, 8137, 70, 1, 0x40000000U, 0);
    EVT_AT_DispBlur(QES_RYO, 6, 15, 2, 0, 30, 10);
    EVT_AT_SetVoice("0295A011", 0);
    EVT_AT_SetVoice("0295B003", 40);
    EVT_AT_SetVoice("0295B004", 60);
    EVT_AT_SetCam(5006, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCam(5002, QES_BASE, QES_BASE, 0, 0, 40);
    QueueQesSoundIntensity(10, 10, 0, 40);
    return 105;
}

int Qes2TinFailure(void) {
    EVT_AT_CharaDisp(QES_YUA, 0, 1);
    EVT_AT_CharaDisp(QES2_CHAINSAW, 0, 1);
    EVT_AT_CharaDisp(QES_RYO, 0, 1);
    EVT_AT_CharaDisp(QES_RYO, 60, 0);
    EVT_AT_SetPos(QES_RYO, QES_BASE, 3, 0, -3.5f, 0);
    EVT_AT_SetAngY(QES_RYO, QES_BASE, 90, 0);
    EVT_AT_SetPos(QES_REN, QES_BASE, 1.2f, 0, -2.4f, 0);
    EVT_AT_SetAngY(QES_REN, QES_BASE, 30, 0);
    EVT_AT_SetPos(QES_REN, QES_BASE, 1.2f, 0, -2.4f, 50);
    EVT_AT_SetAngY(QES_REN, QES_BASE, 120, 50);
    EVT_AT_SetMot(QES_RYO, 8136, 0, 1, 0x40000000U, 60);
    EVT_AT_SetMot(QES_REN, 8136, 5, 1, 0x40000000U, 50);
    QueueQesAngle(QES_RYO, 6, 15, 65);
    QueueQesAngle(QES_REN, 5, 12, 50);
    EVT_AT_SetVoice("0295C014", 0);
    EVT_AT_SetCam(5008, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCam(5009, QES_BASE, QES_BASE, 0, 0, 50);
    EVT_AT_SetCam(5010, QES_BASE, QES_BASE, 0, 0, 90);
    QueueQesSoundIntensity(70, 70, 0, 0);
    QueueQesSoundIntensity(70, 50, 40, 50);
    return 120;
}

int Qes2TinClear(Qes2EventWork *work) {
    Qes2ShowCharacter(QES_REN, 1);
    Qes2ShowCharacter(QES_YUA, 1);
    EVT_AT_CharaDisp(QES_RYO, 0, 1);
    EVT_AT_CharaDisp(QES_RYO, 20, 0);
    EVT_AT_CharaDisp(QES2_SHOH, 0, 0);
    EVT_AT_CharaDisp(QES2_SHOK, 0, 1);
    EVT_AT_SetPos(QES_RYO, QES_BASE, 4.8f, 0, -3, 20);
    EVT_AT_SetAngY(QES_RYO, QES_BASE, 90, 20);
    EVT_AT_SetPos(QES_REN, QES_BASE, 0.5f, 0, -1.7f, 0);
    EVT_AT_SetAngY(QES_REN, QES_BASE, 180, 0);
    EVT_AT_SetPos(QES2_SHOH, QES_BASE, -1.399999976158142f, 0.699999988079071f, 15.699999809265137f, 0);
    EVT_AT_SetAngY(QES2_SHOH, QES_BASE, 0, 0);
    EVT_AT_SetPos(QES2_SHOK, QES_BASE, -1.399999976158142f, 0.699999988079071f, 15.699999809265137f, 0);
    EVT_AT_SetAngY(QES2_SHOK, QES_BASE, 0, 0);
    EVT_AT_SetMot(QES_RYO, 8150, 0, 1, 0x40000000U, 20);
    EVT_AT_SetMot(QES_REN, 8136, 5, 1, 0x40000000U, 0);
    EVT_AT_SetCam(5001, QES_BASE, QES_BASE, 0, 0, 0);
    QueueQesAngle(QES_RYO, 3, 30, 23);
    QueueQesAngle(QES_REN, -6, 15, 60);
    QueueQesSoundIntensity(60, 60, 0, 50);
    work->phase = 11;
    return 50;
}

int Qes2ShopEscape(Qes2EventWork *work) {
    int delay = 0;
    switch (work->subphase) {
    case 0:
        EVT_AT_CharaDisp(QES2_SHOH, 0, 0);
        EVT_AT_CharaDisp(QES2_SHOK, 0, 1);
        EVT_AT_SetPos(QES2_SHOH, QES_BASE, -1.399999976158142f, 0.699999988079071f, 15.699999809265137f, 0);
        EVT_AT_SetAngY(QES2_SHOH, QES_BASE, 0, 0);
        EVT_AT_SetPos(QES2_SHOK, QES_BASE, -1.399999976158142f, 0.699999988079071f, 15.699999809265137f, 0);
        EVT_AT_SetAngY(QES2_SHOK, QES_BASE, 0, 0);
        Qes2ShowCharacter(QES_REN, 1);
        Qes2ShowCharacter(QES_YUA, 1);
        EVT_AT_CharaDisp(QES_RYO, 0, 1);
        EVT_AT_SetPos(QES_BASE, QES_INVALID, 217, qes2FloorHeight, 144, 0);
        EVT_AT_SetAngY(QES_BASE, QES_INVALID, 180, 0);
        EVT_AT_SetPos(QES_REN, QES_BASE, -0.4000000059604645f, 0, 17.5f, 0);
        EVT_AT_SetAngY(QES_REN, QES_BASE, 90, 0);
        EVT_AT_SetMot(QES_REN, 0xf003, 0, 1, 0x40000000U, 0);
        EVT_AT_SetPoint(QES_REN, QES2_SHOK, -1, 4, 1, 0, 45, 0);
        EVT_AT_SetVoice("0295C015", 0);
        EVT_AT_SetVoice("0295C016", 10);
        EVT_AT_SetCam(5003, QES_BASE, QES_BASE, 0, 0, 0);
        EVT_AT_SetCam(5011, QES_BASE, QES_BASE, 0, 0, 35);
        ++work->subphase;
        delay = 45;
        break;
    case 1:
        EVT_AT_CharaDisp(QES_RYO, 0, 0);
        EVT_AT_SetPos(QES_RYO, QES_BASE, -0.10000000149011612f, 0, 1, 0);
        EVT_AT_SetAngY(QES_RYO, QES_BASE, 180, 0);
        EVT_AT_SetMot(QES_RYO, 8136, 0, 1, 0x40000000U, 0);
        delay = 45;
        ++work->subphase;
        break;
    case 2:
        FTBL.qteBattleUtil(8, 0, 6, GetSkQteRetryCount() * 4 + 16, 0);
        FTBL.qteBattleUtil(9, 64, 1024, 0, 0);
        FTBL.qteBattleUtil(3, 0, 0, 0, 0);
        delay = 5;
        ++work->subphase;
        break;
    case 3:
        if (FTBL.qteBattleUtil(6, 0, 0, 0, 0) == 2) {
            delay = Qes2ShopSuccess();
            ++work->subphase;
        } else if (FTBL.qteBattleUtil(6, 0, 0, 0, 0) == 1) {
            IncrementSkQteRetryCount();
            delay = Qes2ShopFailure();
            work->phase = 1;
            work->subphase = 0;
        } else {
            delay = Qes2ShopMiss();
            Queue_EVT_UTL_LoadNPCChara_3(qes2SurroundCharacters, 0);
            work->phase = 12;
            work->subphase = 0;
        }
        break;
    case 4:
        QueueQesSoundIntensity(-1, 0, 30, 0);
        FTBL.EV_authSceneCtrl(-14);
        QueueSkAuthorStart(work->task, QES2_END_AUTHOR, 0, 0, 30);
        work->phase = 14;
        work->subphase = 0;
        break;
    }
    return delay;
}

int Qes2ShopSuccess(void) {
    Vector3 position = {.1f, .2f, 0};
    Vector3i rotation = {42780, 60074, 27306};
    EVT_AT_CharaDisp(QES2_SHOK, 180, 1);
    Queue_EVT_AT_Cling(QES2_SHOK, QES_RYO, 21, &position, &rotation, 60, 0);
    Queue_EVT_AT_Cling(QES2_SHOK, 0, 0, 0, 0, 200, 1);
    EVT_AT_SetSound(1213, 120);
    EVT_AT_SetPos(QES_RYO, QES_BASE, -0.699999988079071f, 0, 13.100000381469727f, 0);
    EVT_AT_SetAngY(QES_RYO, QES_BASE, 180, 0);
    EVT_AT_SetPos(QES_YUA, QES_BASE, -0.4000000059604645f, 0, -1.100000023841858f, 0);
    EVT_AT_SetAngY(QES_YUA, QES_BASE, 180, 0);
    EVT_AT_SetMot(QES_RYO, 8149, 0, 1, 0x20000000U, 0);
    EVT_AT_SetMot(QES_YUA, 8193, 0, 0.7f, 0, 0);
    EVT_AT_SetMot(QES_YUA, 8192, 350, 1, 0, 80);
    EVT_AT_SetCam(5004, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCam(5007, QES_BASE, QES_BASE, 0, 0, 80);
    EVT_AT_SetVoice("0295B009", 80);
    EVT_AT_SetVoice("0295B010", 140);
    QueueQesSoundIntensity(-1, 40, 80, 0);
    QueueQesSoundIntensity(20, 20, 0, 80);
    QueueQes2ExtinguisherSmoke(80, 120);
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 170);
    EVT_AT_CharaDisp(QES2_SHOH, 0, 1);
    EVT_AT_CharaDisp(QES2_SHOK, 0, 0);
    return 260;
}

int Qes2ShopFailure(void) {
    EVT_AT_SetPos(QES_RYO, QES_BASE, -0.699999988079071f, 0, 13.100000381469727f, 0);
    EVT_AT_SetAngY(QES_RYO, QES_BASE, 180, 0);
    EVT_AT_SetPos(QES_YUA, QES_BASE, 2.5f, 0, -3.2f, 0);
    EVT_AT_SetAngY(QES_YUA, QES_BASE, 90, 0);
    EVT_AT_SetPos(QES_YUA, QES_BASE, -0.4f, 0, 11.5f, 60);
    EVT_AT_SetAngY(QES_YUA, QES_BASE, 170, 60);
    EVT_AT_SetAngY(QES_YUA, QES_YUA, 90, 40);
    EVT_AT_SetMot(QES_RYO, 8149, 0, 1, 0x20000000U, 0);
    EVT_AT_SetMot(QES_RYO, 8149, 70, 0, 0x20000000U, 70);
    EVT_AT_SetMot(QES_YUA, 8194, 0, 1, 0, 0);
    EVT_AT_SetMot(QES_YUA, 8193, 0, 1, 0, 40);
    EVT_AT_SetMot(QES_YUA, 8191, 0, 1, 0, 60);
    EVT_AT_SetVoice("0295B012", 65);
    EVT_AT_SetVoice("0295A012", 85);
    EVT_AT_SetVoice("0295C017", 160);
    EVT_AT_SetCam(5012, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCam(5013, QES_BASE, QES_BASE, 0, 0, 60);
    QueueQesSoundIntensity(-1, 20, 60, 0);
    QueueQesSoundIntensity(10, 2, 10, 60);
    EVT_AT_CharaDisp(QES2_SHOH, 0, 1);
    EVT_AT_CharaDisp(QES2_SHOK, 0, 0);
    QueueQesRetryFade(160);
    return 250;
}

int Qes2ShopMiss(void) {
    return 0;
}

int Qes2Surrounded(Qes2EventWork *work) {
    if (!EVT_UTL_IsNPCCharaLoaded())
        return 0;
    EVT_MV_CancelAllMoveMain();
    Qes2ShowCharacter(QES_REN, 1);
    Qes2ShowCharacter(QES_YUA, 1);
    Qes2ShowCharacter(QES2_TB2, 1);
    Qes2ShowCharacter(QES2_SD7, 1);
    Qes2ShowCharacter(QES2_WD4, 1);
    Qes2ShowCharacter(QES2_AD4, 1);
    Qes2ShowCharacter(QES2_KD7, 1);
    EVT_AT_SetPos(QES_BASE, QES_INVALID, 217, qes2FloorHeight, 144, 0);
    EVT_AT_SetAngY(QES_BASE, QES_INVALID, 180, 0);
    EVT_AT_SetPos(QES_RYO, QES_BASE, -0.6000000238418579f, 0, 13, 0);
    EVT_AT_SetAngY(QES_RYO, QES_BASE, 180, 0);
    EVT_AT_SetPos(QES_REN, QES_BASE, 0.800000011920929f, 0, 14.5f, 0);
    EVT_AT_SetAngY(QES_REN, QES_BASE, 180, 0);
    EVT_AT_SetPos(QES_YUA, QES_BASE, -6.2f, 0, 18.1f, 110);
    EVT_AT_SetAngY(QES_YUA, QES_BASE, 90, 110);
    EVT_AT_SetPos(QES2_TB2, QES_BASE, -17.6f, 0, 18.8f, 70);
    EVT_AT_SetAngY(QES2_TB2, QES_BASE, 270, 70);
    EVT_AT_SetPos(QES2_SD7, QES_BASE, -18.2f, 0, 17.7f, 70);
    EVT_AT_SetAngY(QES2_SD7, QES_BASE, 270, 70);
    EVT_AT_SetPos(QES2_WD4, QES_BASE, -17.200000762939453f, 0, 18.200000762939453f, 0);
    EVT_AT_SetAngY(QES2_WD4, QES_BASE, 270, 0);
    EVT_AT_SetPos(QES2_AD4, QES_BASE, -17, 0, 17, 0);
    EVT_AT_SetAngY(QES2_AD4, QES_BASE, 270, 0);
    EVT_AT_SetPos(QES2_KD7, QES_BASE, -15.899999618530273f, 0, 18.899999618530273f, 0);
    EVT_AT_SetAngY(QES2_KD7, QES_BASE, 270, 0);
    EVT_AT_SetMot(QES_RYO, 0xf006, 5, 1, 0x40000000U, 0);
    EVT_AT_SetMot(QES_RYO, 0xf003, 5, 1, 0, 75);
    EVT_AT_SetMot(QES_REN, 0xf006, 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(QES_REN, 0xf003, 0, 1, 0, 75);
    EVT_AT_SetMot(QES2_TB2, 8198, 0, 1, 0x40000000U, 70);
    EVT_AT_SetMot(QES2_SD7, 8199, 0, 1, 0x40000000U, 70);
    EVT_AT_SetMot(QES2_WD4, 8198, 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(QES2_AD4, 8199, 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(QES2_KD7, 8200, 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(QES_YUA, 8191, 0, 1, 0, 110);
    EVT_AT_SetCam(6002, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCam(6000, QES_BASE, QES_BASE, 0, 0, 70);
    EVT_AT_SetCam(6001, QES_BASE, QES_BASE, 0, 0, 110);
    EVT_AT_SetCam(6003, QES_BASE, QES_BASE, 0, 0, 135);
    EVT_AT_CharaDisp(QES_RYO, 110, 1);
    EVT_AT_CharaDisp(QES_REN, 110, 1);
    EVT_AT_CharaDisp(QES_RYO, 290, 0);
    EVT_AT_CharaDisp(QES_REN, 290, 0);
    EVT_AT_SetVoice("0295C003", 60);
    EVT_AT_SetVoice("0295B006", 100);
    EVT_AT_SetVoice("0295B007", 200);
    EVT_AT_SetVoice("0295A013", 230);
    QueueQesSoundIntensity(-1, 20, 30, 0);
    QueueQesSoundIntensity(40, 30, 50, 30);
    QueueQesSoundIntensity(30, 10, 25, 80);
    QueueQesSoundIntensity(10, 2, 10, 105);
    QueueQesAngle(QES_RYO, -3, 30, 17);
    QueueQesAngle(QES_REN, -3, 30, 0);
    QueueQesRetryFade(210);
    IncrementSkQteRetryCount();
    work->phase = 1;
    return 300;
}

void QueueQes2ExtinguisherSmoke(int frames, int delay) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Qes2ExtinguisherSmokeCallback, 6, 11, sizeof(Qes2SmokeWork), TASK_EVNT);
    Qes2SmokeWork *work;
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(task, delay);
    work = FTBL.HLib_GetTaskParameter(task);
    work->frames = frames;
    work->phase = 0;
}

void Qes2ExtinguisherSmokeCallback(void *data) {
    Qes2SmokeWork *work = data;
    if (!work->phase) {
        Vector3 variance = {0, .01568627543747425f, 0};
        Vector3 position = {119.1f, 98.956f, 183.98f};
        Vector3 volume = {.005f, 0, .005f};
        Vector3 velocity = {0, 0, .1f};
        unsigned int effect;
        int falloff, scale, width, height, birth;
        falloff = 210;
        FTBL.GetCharaPosition(QES_RYO, 14, &position, 0x40000000);
        position.z += 3;
        effect = FTBL.CreateSmokeEffect(&position, &volume, 80, .0001f, 0, 0);
        work->effect = effect;
        FTBL.SetParticleEffectPosition(0, effect, &position, &volume);
        FTBL.SetSmokeEffectFadeFactor(work->effect, 112);
        FTBL.SetSmokeEffectFalloff(work->effect, falloff);
        FTBL.SetParticleEffectColour(0, work->effect, 0, 255, 255, 255);
        scale = 96;
        FTBL.SetParticleEffectInitialScale(0, work->effect, scale * .5f / 255);
        width = 67;
        height = 95;
        FTBL.SetParticleEffectSize(0, work->effect, width * 10.f / 255, height * 10.f / 255);
        birth = 76;
        FTBL.SetParticleEffectBirthRate(0, work->effect, birth * .1f / 255);
        FTBL.SetParticleEffectVelocity(0, work->effect, &velocity, &variance);
        FTBL.ResumeParticleEffect(0, work->effect);
        FTBL.HLib_SetupTaskDelay(work->frames);
        ++work->phase;
    } else {
        FTBL.FreeParticleEffect(0, work->effect);
        FTBL.HLib_DestroyCurrentTask();
    }
}

#define SHENMUE_EVENT_QES2_ANGLE 1
#include "s2/areas/qes_event.cpp"
#undef SHENMUE_EVENT_QES2_ANGLE

void Qes2HideCharacters(void) {
    int i;
    for (i = 1; qes2ReadCharacters[i] != QES_INVALID; i++) {
        FTBL.EV_DisableCharacterDisplay(qes2ReadCharacters[i]);
        FTBL.EV_ToggleCharacterFlag(qes2ReadCharacters[i]);
    }
    FTBL.EV_DisableCharacterDisplay(QES2_CHAINSAW);
    FTBL.EV_ToggleCharacterFlag(QES2_CHAINSAW);
}

void Qes2ShowCharacter(shen_name character, int show) {
    FTBL.EV_EnsureCharacterDraw(character);
    FTBL.SetScenarioCharacterFlag40(character, 0);
    if (show)
        FTBL.EV_EnableCharacterDisplay(character);
    if (character == QES_YUA) {
        FTBL.EV_ToggleCharacterFlag(QES2_CHAINSAW);
        if (show)
            FTBL.EV_EnableCharacterDisplay(QES2_CHAINSAW);
    }
    if (character != QES2_CHAINSAW)
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(character), 3);
}

#define SHENMUE_EVENT_QES2_RETRY 1
#include "s2/areas/qes_event.cpp"
#undef SHENMUE_EVENT_QES2_RETRY
#endif
