#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/KRCT/src/krct.h"

shen_name krctCharacters[] = {KRCT_SHENHUA, INVALID_CHARACTER};
Vector3 krctPlayerReturn = {160.0f, 96.8f, 360.9f};
Vector3i krctPlayerReturnAngle = {0, 0x5c71, 0};
int krctAlternateSound = 0;
Vector3 krctHousePosition = {156.8f, 100.25f, 392.0f};
Vector3i krctHouseRotation = {0, 0x471c, 0};
Vector3 krctShenhuaReturn = {157.18f, 500.0f, 362.0358f};
Vector3i krctReturnAngle = {0, 0x5c71, 0};
Vector3 krctRyoSeatPosition = {155.9f, 100.0f, 391.6f};
Vector3i krctRyoSeatRotation = {0, 0x58e3, 0};
Vector3 krctShenhuaSeatPosition = {154.9f, 100.0f, 393.5f};
Vector3i krctShenhuaSeatRotation = {0, 0, 0};
Vector3 krctReservedPosition0 = {144.0253f, 100.0742f, 400.9183f};
Vector3i krctReservedRotation0 = {0, 0x871c, 0};
Vector3 krctReservedPosition1 = {145.3f, 100.15f, 401.8433f};
Vector3i krctReservedRotation1 = {0, 0x871c, 0};
KrctGlobals krct __attribute__((section(".bss")));

void AreaMain(KrctRequest *request) {
    int initial = request->state;
    if (initial == 0) {
        krct.task = FTBL.HLib_EnqueueTaskWithoutParameter(KrctMainLoop, 4, 11, SHEN_NAME4('k', 'r', 'c', 't'));
        krct.scene = request->scene;
        krct.objects = request->objects;
        krct.character = request->character;
        krct.lighting = request->lighting;
        krct.state = 1;
        krct.authorSelection = initial;
        krct.reserved14 = initial;
        krct.reserved18 = initial;
        krct.admitted = 1;
        krct.trigger = initial;
    } else {
        FTBL.DebugLogToFileRemoved("called KRCT.EV2\n");
        krct.state = request->state;
        krct.authorSelection = -1;
    }
}

void DrawKrctCharacterInfo(void) {
    Vector3 position;
    Vector3i rotation;
    if (FTBL.ctrlGetCharaByName(KRCT_SHENHUA)) {
        FTBL.GetCharaPosition(KRCT_SHENHUA, 0xffffffffU, &position, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(KRCT_SHENHUA, &rotation, 0x40000000);
        FTBL.SetDebugScreenTextPosition(29, 16);
        FTBL.DebugLogToScreen("X %9.4f", position.x);
        FTBL.SetDebugScreenTextPosition(29, 17);
        FTBL.DebugLogToScreen("Y %9.4f", position.y);
        FTBL.SetDebugScreenTextPosition(29, 18);
        FTBL.DebugLogToScreen("Z %9.4f", position.z);
        FTBL.SetDebugScreenTextPosition(29, 19);
        FTBL.DebugLogToScreen("R %9.4f", rotation.y / 182.04445f);
    } else {
        FTBL.SetDebugScreenTextPosition(29, 16);
        FTBL.DebugLogToScreen("X .........");
        FTBL.SetDebugScreenTextPosition(29, 17);
        FTBL.DebugLogToScreen("Y .........");
        FTBL.SetDebugScreenTextPosition(29, 18);
        FTBL.DebugLogToScreen("Z .........");
        FTBL.SetDebugScreenTextPosition(29, 19);
        FTBL.DebugLogToScreen("R .........");
    }
    FTBL.SetDebugScreenTextPosition(29, 20);
    FTBL.DebugLogToScreen("%s", FTBL.GetNpcNewLoadState() ? "ON" : "OFF");
    FTBL.SetDebugScreenTextPosition(29, 21);
    FTBL.DebugLogToScreen("%s", FTBL.IsNpcRouteLoadedOrVisible(KRCT_SHENHUA) ? "LOCK" : "unlock");
    FTBL.SetDebugScreenTextPosition(29, 22);
    FTBL.DebugLogToScreen("%s", FTBL.NpcWait() ? "LOAD" : "....");
}

void KrctMainLoop(void *data) {
    HLibTask *task;
    int result;
    EventDateTime time;
    Vector3 position;

    if (krct.authorSelection != -1) {
        return;
    }
    switch (krct.state) {
    default:
        FTBL.DebugLogToFileRemoved("KRCT Control Error!!\n");
        break;
    case 21:
        FTBL.SetLoadingBusy();
        FTBL.SetRenderClockAndCompassTo(1);
        krctAlternateSound = 0;
        FTBL.DebugLogToFileRemoved("A0517 in\n");
        krct.state = 22;
        FTBL.HLib_SetupTaskDelay(0);
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.ptycCharaUnlock(KRCT_SHENHUA);
        FTBL.npcLockUnlock(KRCT_SHENHUA);
        FTBL.npcFree(KRCT_SHENHUA);
        Queue_EVT_UTL_LoadNPCChara_3(krctCharacters, krct.task);
        break;
    case 22:
        FTBL.DebugLogToFileRemoved("AUTH 0517 in2\n");
        krct.authorSelection = 15;
        krct.state = 29;
        QueueKrctAuthor(&krct.authorSelection);
        break;
    case 2:
        FTBL.DebugLogToFileRemoved("A0507 in\n");
        FTBL.PTYCUtils(KRCT_SHENHUA, 3, 1);
        FTBL.SetLoadingBusy();
        FTBL.SetRenderClockAndCompassTo(1);
        krct.state = 3;
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.npcLockUnlock(KRCT_M01);
        FTBL.ptycCharaUnlock(KRCT_SHENHUA);
        FTBL.npcLockUnlock(KRCT_SHENHUA);
        FTBL.npcFree(KRCT_SHENHUA);
        FTBL.HLib_SetupTaskDelay(0);
        Queue_EVT_UTL_LoadNPCChara_3(krctCharacters, krct.task);
        break;
    case 3:
        FTBL.DebugLogToFileRemoved("AUTH 0507\n");
        krct.authorSelection = 0;
        krct.state = 4;
        QueueKrctAuthor(&krct.authorSelection);
        break;
    case 4:
        FTBL.DebugLogToFileRemoved("AUTH 0518\n");
        KrctSetCharacters(0);
        krct.authorSelection = 1;
        krct.state = 5;
        QueueKrctAuthor(&krct.authorSelection);
        break;
    case 5:
        FTBL.DebugLogToFileRemoved("EVENT MAKI\n");
        FTBL.EV_AT_SetPos(KRCT_HOUSE, 0x38000000, &krctHousePosition);
        FTBL.EV_AT_SetAngY_0(KRCT_HOUSE, 0x38000000, &krctHouseRotation, 0);
        FTBL.UpdateWeatherForMinute(0, 0, 150, 1.0f);
        FTBL.UpdateWeatherForMinute(1, 0, 200, 0.699999988079071f);
        KrctSetObjects(1);
        KrctSetLighting(1);
        KrctSetScene(1);
        FTBL.EV_LoadCutsceneFromCurrentScene("KRC1");
        FTBL.EV_LoadAudio("KRC1_000", 1);
        FTBL.EV_spmBeginSampleExecute(30);
        FTBL.EV_stepSetFlags(236, 0);
        FTBL.EV_stepSetFlags(308, 0);
        krct.authorSelection = 0;
        krct.state = 6;
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"MAKI", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        FTBL.SetRenderClockAndCompassTo(0);
        FTBL.FinishLoading();
        FTBL.ExecuteCurrAreaMainFunc_Wrapper(3, &krct.authorSelection);
        break;
    case 6:
        FTBL.SetRenderClockAndCompassTo(1);
        FTBL.SetLoadingBusy();
        FTBL.GetCurrentDateTime((DateTime *)&time);
        time.minute += 20;
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
        KrctSetScene(1);
        KrctSetObjects(1);
        KrctSetLighting(1);
        krct.authorSelection = 2;
        krct.state = 32;
        FTBL.EV_stepSetFlags(414, 0);
        QueueKrctAuthor(&krct.authorSelection);
        FTBL.DebugLogToFileRemoved("AUTH 0509-00\n");
        break;
    case 7:
        krct.authorSelection = 4;
        krct.state = 32;
        FTBL.EV_stepSetFlags(415, 0);
        QueueKrctAuthor(&krct.authorSelection);
        FTBL.DebugLogToFileRemoved("AUTH 0509-02\n");
        break;
    case 8:
        krct.authorSelection = 5;
        krct.state = 32;
        FTBL.EV_stepSetFlags(419, 0);
        QueueKrctAuthor(&krct.authorSelection);
        krctAlternateSound = 1;
        FTBL.DebugLogToFileRemoved("AUTH 0509-04\n");
        break;
    case 9:
        krct.authorSelection = 3;
        krct.state = 32;
        FTBL.EV_stepSetFlags(416, 0);
        QueueKrctAuthor(&krct.authorSelection);
        FTBL.DebugLogToFileRemoved("0509-01A\n");
        break;
    case 10:
        if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "SHASHIN", 0, 0) != 0) {
            return;
        }
        if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOAD_PENDING, 0, 0, 0) != 0) {
            return;
        }
        if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"SHASHIN", 0) != (void *)1) {
            return;
        }
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        krct.authorSelection = 6;
        krct.state = 34;
        FTBL.EV_stepSetFlags(420, 0);
        if (FTBL.GetItemState(8007))
            FTBL.EV_SetupImageModule(KRCT_PHOTO, "SHAS506I");
        else if (FTBL.GetItemState(8008))
            FTBL.EV_SetupImageModule(KRCT_PHOTO, "SHAS504I");
        else if (FTBL.GetItemState(8009))
            FTBL.EV_SetupImageModule(KRCT_PHOTO, "SHAS505I");
        else if (FTBL.GetItemState(8010))
            FTBL.EV_SetupImageModule(KRCT_PHOTO, "SHAS507I");
        else if (FTBL.GetItemState(8011))
            FTBL.EV_SetupImageModule(KRCT_PHOTO, "SHAS508I");
        QueueKrctAuthor(&krct.authorSelection);
        FTBL.DebugLogToFileRemoved("AUTH 0509-05\n");
        break;
    case 34:
        krct.state = 32;
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "SHASHIN", 0, 0);
        break;
    case 11:
        krct.authorSelection = 3;
        krct.state = 32;
        FTBL.EV_stepSetFlags(410, 0);
        QueueKrctAuthor(&krct.authorSelection);
        FTBL.DebugLogToFileRemoved("0509-01B\n");
        break;
    case 12:
        krct.authorSelection = 14;
        krct.state = 13;
        KrctSetScene(1);
        KrctSetCharacters(1);
        KrctSetObjects(1);
        KrctSetLighting(0);
        FTBL.EV_stepSetFlags(421, 0);
        QueueKrctAuthor(&krct.authorSelection);
        FTBL.DebugLogToFileRemoved("AUTH 0531\n");
        break;
    case 13:
        krct.state = 23;
        FTBL.HLib_SetupTaskDelay(60);
        break;
    case 23:
        krct.state = 14;
        FTBL.GetCurrentDateTime((DateTime *)&time);
        time.hour += 2;
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
        FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('F', 'H', 'L', '1'));
        KrctSetObjects(0);
        KrctSetLighting(0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlUtil(15, 0);
        FTBL.camCtrlSetState(0);
        FTBL.HLib_SetupTaskDelay(60);
        break;
    case 14:
        FTBL.EV_EnableCharacterDisplay(KRCT_HOUSE);
        FTBL.UpdateTempHourMinTimeScale((int)time.hour, (int)time.minute, -1.0f);
        FTBL.SetWeatherUpdateEnabledTo(1);
        FTBL.SetIsSkySetup(1);
        FTBL.UpdateWeatherForMinute(0, 0, 0, 0.20000000298023224f);
        FTBL.UpdateWeatherForMinute(1, 0, 0, 0.0f);
        KrctSetScene(1);
        KrctSetCharacters(1);
        KrctSetObjects(1);
        KrctSetLighting(0);
        krct.authorSelection = 7;
        krct.state = 32;
        FTBL.EV_stepSetFlags(363, 0);
        QueueKrctAuthor(&krct.authorSelection);
        krctAlternateSound = 1;
        FTBL.DebugLogToFileRemoved("AUTH 0524\n");
        break;
    case 15:
        krct.authorSelection = 8;
        krct.state = 16;
        QueueKrctAuthor(&krct.authorSelection);
        FTBL.DebugLogToFileRemoved("AUTH 0524_2\n");
        break;
    case 16:
        krct.state = 24;
        FTBL.HLib_SetupTaskDelay(60);
        break;
    case 24:
        krct.state = 17;
        FTBL.GetCurrentDateTime((DateTime *)&time);
        time.hour += 2;
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
        FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('F', 'H', 'L', '1'));
        KrctSetObjects(0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlUtil(15, 0);
        FTBL.camCtrlSetState(0);
        FTBL.HLib_SetupTaskDelay(60);
        break;
    case 17:
        FTBL.EV_EnableCharacterDisplay(KRCT_HOUSE);
        FTBL.UpdateTempHourMinTimeScale((int)time.hour, (int)time.minute, -1.0f);
        FTBL.GetCurrentDateTime((DateTime *)&time);
        time.hour = 1;
        time.minute = 40;
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
        FTBL.SetWeatherUpdateEnabledTo(1);
        FTBL.SetIsSkySetup(1);
        FTBL.UpdateWeatherForMinute(0, 0, 0, 0.10000000149011612f);
        FTBL.UpdateWeatherForMinute(1, 0, 0, 0.0f);
        FTBL.EV_EnableCharacterDisplay(KRCT_HOUSE);
        KrctSetScene(1);
        KrctSetCharacters(1);
        KrctSetObjects(1);
        KrctSetLighting(0);
        krct.authorSelection = 9;
        krct.state = 18;
        FTBL.EV_stepSetFlags(398, 0);
        FTBL.EV_stepSetFlags(716, 0);
        QueueKrctAuthor(&krct.authorSelection);
        FTBL.DebugLogToFileRemoved("0525-00\n");
        break;
    case 18:
        FTBL.DebugLogToFileRemoved("0530_0\n");
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.spmFadeOut(0);
        krct.state = 19;
        FTBL.EV_stepSetFlags(399, 0);
        FTBL.HLib_SetupTaskDelay(60);
        break;
    case 19:
        FTBL.EV_LoadCutsceneFromCurrentScene("0530A000");
        FTBL.EV_LoadAudio("0530A000", 0);
        FTBL.EV_spmBeginSampleExecute(30);
        FTBL.EV_SetPlayerFlag(12, 1495, 0);
        FTBL.GetCurrentDateTime((DateTime *)&time);
        if (time.hour > 18) {
            time.day++;
        }
        time.hour = 8;
        time.minute = 0;
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
        KrctSetScene(0);
        KrctSetCharacters(1);
        KrctSetObjects(0);
        FTBL.EV_stepSetFlags(100, 0);
        FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('N', 'D', 'A', 'Y'));
        krct.state = 20;
        FTBL.HLib_SetupTaskDelay(60);
        break;
    case 20:
        krct.authorSelection = 13;
        krct.state = 25;
        QueueKrctAuthor(&krct.authorSelection);
        break;
    case 25:
        krct.authorSelection = -1;
        KrctSetObjects(0);
        KrctSetCharacters(1);
        KrctSetScene(0);
        FTBL.EV_LoadCutsceneFromCurrentScene("KRC1");
        FTBL.EV_LoadAudio("KRC1_000", 0);
        FTBL.EV_spmBeginSampleExecute(30);
        FTBL.EV_SetPlayerFlag(12, 1495, 0);
        FTBL.npcLockUnlock(KRCT_M01);
        FTBL.npcFree(KRCT_M01);
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.PTYCUtils(KRCT_SHENHUA, 3, 1);
        KrctConfigureRestoredParty();
        FTBL.ActivatePartyCompanion(KRCT_SHENHUA);
        FTBL.PTYCUtils(KRCT_SHENHUA, 3, 0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlUtil(15, 0);
        FTBL.camCtrlSetState(0);
        krct.state = 27;
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_FREETALK_RESET(KRCT_SHENHUA);
        FTBL.SetRenderClockAndCompassTo(0);
        FTBL.HLib_SetupTaskDelay(30);
        break;
    case 27:
        krct.state = 28;
        FTBL.SetPlayerControlEnabled(1);
        FTBL.HLib_SetupTaskDelay(2);
        break;
    case 28:
        result = FTBL.IsScenarioBusy();
        if (result != 0) {
            FTBL.DebugLogToFileRemoved("player mode clear\n");
            FTBL.shenToggleAreaFlags(0);
            FTBL.FinishLoading();
            FTBL.HLib_DestroyCurrentTask();
        }
        break;
    case 29:
        krct.authorSelection = -1;
        FTBL.EV_LoadCutsceneFromCurrentScene("KRC1");
        FTBL.EV_LoadAudio("KRC1_000", 1);
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.EV_AT_SetPos(KRCT_RYO, 0x38000000, &krctPlayerReturn);
        FTBL.EV_AT_SetAngY_0(KRCT_RYO, 0x38000000, &krctPlayerReturnAngle, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_RYO), 17, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KRCT_RYO), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_RYO), 13, 0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlUtil(15, 0);
        FTBL.camCtrlSetState(0);
        EVT_UTL_FreeNPCChara(krctCharacters);
        FTBL.npcLockUnlock(KRCT_M01);
        Queue_EVT_UTL_LoadNPCChara_3(krctCharacters, krct.task);
        FTBL.HLib_SetupTaskDelay(0);
        krct.state = 30;
        break;
    case 30: {
        register shen_name chara __asm__("r8");
        FTBL.DebugLogToFileRemoved("444444\n");
        krct.authorSelection = 0;
        krct.state = 1;
        krctShenhuaReturn.y = FTBL.shenFindIntersectionWithScene(&krctShenhuaReturn) + 0.2f;
        FTBL.EV_AT_SetPos(chara = KRCT_SHENHUA, 0x38000000, &krctShenhuaReturn);
        FTBL.EV_AT_SetAngY_0(chara, 0x38000000, &krctReturnAngle, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(chara), 17, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(chara), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(chara), 13, 0);
        FTBL.EV_SetCharaControllerFlags(chara, 1, 1);
        FTBL.EV_SetCharaControllerFlags(chara, 2, 1);
        FTBL.EV_SetCharaControllerFlags(chara, 3, 1);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.PTYCUtils(KRCT_SHENHUA, 3, 0);
        FTBL.EV_FREETALK_RESET(KRCT_SHENHUA);
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.SetRenderClockAndCompassTo(0);
        FTBL.FinishLoading();
        break;
    }
    case 32:
        result = FTBL.EV_GetShenmueFlag(715);
        if (result != 0) {
            krct.state = 12;
            FTBL.EV_stepSetFlags(415, 0);
            FTBL.EV_stepSetFlags(419, 0);
            FTBL.EV_stepSetFlags(416, 0);
            FTBL.EV_stepSetFlags(420, 0);
            FTBL.EV_stepSetFlags(410, 0);
        } else {
            FTBL.scenCvsCtrlFree((void *)((void *(*)(shen_name))FTBL.GetConverseDataForChara)(KRCT_SHENHUA));
            FTBL.scenCvsCtrlFree((void *)((void *(*)(shen_name))FTBL.GetConverseDataForChara)(KRCT_RYO));
            result = FTBL.EV_GetPlayerFlag(11, 680);
            if (result == 0) {
                FTBL.SetScreenFilmFade(15, 255, 0, 0, 0, 0, 0, 0, 0);
            }
            FTBL.CheckWarmStartNpcRoute(KRCT_SHENHUA);
            FTBL.CheckWarmStartNpcRoute(KRCT_M01);
            KrctSetObjects(1);
            KrctSetCharacters(0);
            result = FTBL.EV_GetShenmueFlag(398);
            if (result != 0) {
                KrctSetScene(1);
            }
            result = FTBL.EV_GetPlayerFlag(11, 680);
            if (result != 0) {
                FTBL.Loop3DSoundEffect(3145);
            }
            if (krctAlternateSound == 0) {
                FTBL.EV_LoadCutsceneFromCurrentScene("KRC1");
                FTBL.EV_LoadAudio("KRC1_000", 1);
                FTBL.EV_spmBeginSampleExecute(15);
            }
            KrctConfigureSeatedParty();
            FTBL.camCtrlUtil(15, 0);
            FTBL.camCtrlSetFovTransitionTo(1);
            result = FTBL.EV_GetPlayerFlag(11, 680);
            if (result != 0) {
                FTBL.EVS_LoopCamera(2000, 0, 0);
                FTBL.HLib_SetupTaskDelay(106);
                FTBL.DebugLogToFileRemoved("cam-motion 2000!!\n");
            } else {
                FTBL.EVS_LoopCamera(1000, 0, 0);
                FTBL.HLib_SetupTaskDelay(60);
                FTBL.DebugLogToFileRemoved("cam-motion 1000\n");
            }
            krct.authorSelection = -1;
            krct.state = 33;
        }
        break;
    case 33:
        FTBL.camCtrlSetState(27);
        FTBL.SetRenderClockAndCompassTo(0);
        FTBL.FinishLoading();
        result = FTBL.StartScenarioFreeTalkRecord(KRCT_SHENHUA, -1);
        if (result == 1) {
            krct.authorSelection = -1;
            krct.state = 35;
            task = FTBL.HLib_EnqueueTaskWithoutParameter(KrctRestoreHighModels, 4, 11, SHEN_NAME4('S', 'H', 'I', 'G'));
            FTBL.HLib_SetupTimedTask(task, 2);
            FTBL.EV_spmBeginSampleExecute(0);
            FTBL.DebugLogToFileRemoved("\nUnPlayableFreeTalk!! START\n\n");
        } else {
            FTBL.DebugLogToFileRemoved("UnPlayableFreeTalk!! RETRY\n");
        }
        break;
    case 35:
        krct.trigger = 0;
        result = FTBL.EV_GetShenmueFlag(415);
        if (result != 0) {
            krct.trigger = 1;
            krct.state = 36;
            krct.resumeState = 7;
        }
        result = FTBL.EV_GetShenmueFlag(419);
        if (result != 0) {
            krct.trigger = 3;
            krct.state = 36;
            krct.resumeState = 8;
        }
        result = FTBL.EV_GetShenmueFlag(420);
        if (result != 0) {
            krct.trigger = 4;
            krct.state = 36;
            krct.resumeState = 10;
        }
        result = FTBL.EV_GetShenmueFlag(421);
        if (result != 0) {
            krct.trigger = 6;
            krct.state = 36;
            krct.resumeState = 12;
        }
        result = FTBL.EV_GetShenmueFlag(363);
        if (result != 0) {
            krct.trigger = 7;
            krct.state = 36;
            krct.resumeState = 13;
        }
        result = FTBL.EV_GetShenmueFlag(398);
        if (result != 0) {
            krct.trigger = 8;
            krct.state = 36;
            krct.resumeState = 15;
        }
        result = FTBL.EV_GetShenmueFlag(416);
        if (result != 0) {
            krct.trigger = 9;
            krct.state = 36;
            krct.resumeState = 9;
        }
        result = FTBL.EV_GetShenmueFlag(410);
        if (result != 0) {
            krct.trigger = 10;
            krct.state = 36;
            krct.resumeState = 11;
        }
        result = FTBL.EV_GetShenmueFlag(399);
        if (result != 0) {
            krct.trigger = 11;
            krct.state = 36;
            krct.resumeState = 18;
        }
        if (krct.trigger != 0) {
            FTBL.EVS_LoopCamera(2000, 0, 0);
            FTBL.StopScenarioFreeTalkRecord(KRCT_SHENHUA);
            FTBL.EV_SetCharacterAlphaEnabled(KRCT_SHENHUA, 0);
        }
        break;
    case 36:
        FTBL.SetLoadingBusy();
        FTBL.SetRenderClockAndCompassTo(1);
        krctAlternateSound = 0;
        krct.state = 37;
        if (krct.trigger != 8) {
            FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
        }
        if ((krct.trigger != 3) && (krct.trigger != 8)) {
            FTBL.spmFadeOut(30);
        }
        FTBL.HLib_SetupTaskDelay(15);
        break;
    case 37:
        FTBL.DebugLogToFileRemoved("\nUnPlayableFreeTalk EXIT = %d\n\n", krct.trigger);
        FTBL.EV_authSceneCtrl(-10);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KRCT_RYO), 0, 3);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KRCT_RYO), 0, 0);
        FTBL.clmdUtil(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 0);
        FTBL.CheckWarmStartNpcRoute(KRCT_SHENHUA);
        FTBL.CheckWarmStartNpcRoute(KRCT_M01);
        FTBL.EV_SetPlayerFlag(12, 1004, 0);
        krct.state = krct.resumeState;
        krct.trigger = 0;
    }
    return;
}

void KrctConfigureRestoredParty(void) {
    Vector3 playerPosition = {150.2f, 100.0f, 401.2f};
    Vector3i playerRotation = {0, 36864, 0};
    Vector3 companionPosition = {150.0f, 100.0f, 403.0f};
    Vector3i companionRotation = {0, 36864, 0};
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KRCT_RYO), 61573, 0);
    FTBL.EV_AT_SetPos(KRCT_RYO, 0x78000000, &playerPosition);
    FTBL.EV_AT_SetAngY_0(KRCT_RYO, 0x78000000, &playerRotation, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_RYO), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KRCT_RYO), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_RYO), 13, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KRCT_SHENHUA), 38147, 0);
    FTBL.EV_AT_SetPos(KRCT_SHENHUA, 0x38000000, &companionPosition);
    FTBL.EV_AT_SetAngY_0(KRCT_SHENHUA, 0x38000000, &companionRotation, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_SHENHUA), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KRCT_SHENHUA), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_SHENHUA), 13, 0);
    FTBL.shenToggleAreaFlags(3);
    FTBL.SetPlayerGameFlags(64, 1);
    FTBL.DebugLogToFileRemoved("morning set!!\n");
}

void KrctRestoreHighModels(void *data) {
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KRCT_RYO), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KRCT_RYO), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KRCT_RYO), 1, (void *)areaLoopHandPoses[KRCT_REST_HAND_POSE], 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KRCT_RYO), 0, (void *)areaLoopHandPoses[KRCT_REST_HAND_POSE], 0);
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(KRCT_RYO), 1);
    FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(KRCT_RYO), 0, 1, 1.0f);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 1, 0, 0);
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 1);
    FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 0, 1, 1.0f);
    FTBL.HLib_DestroyCurrentTask();
}

void KrctConfigureSeatedParty(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetCharaControllerFlags(KRCT_RYO, 2, 0);
    FTBL.EV_SetCharaControllerFlags(KRCT_RYO, 3, 0);
    if (FTBL.EV_GetPlayerFlag(11, 680)) {
        FTBL.DebugLogToFileRemoved("taikyoku setup\n");
        FTBL.EV_authSceneCtrl(-17);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_RYO), 17, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KRCT_RYO), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_RYO), 13, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KRCT_RYO), 4105, 0);
    } else {
        FTBL.DebugLogToFileRemoved("normal\n");
        FTBL.EV_AT_SetPos(KRCT_RYO, 0x38000000, &krctRyoSeatPosition);
        FTBL.EV_AT_SetAngY_0(KRCT_RYO, 0x38000000, &krctRyoSeatRotation, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_RYO), 17, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KRCT_RYO), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_RYO), 13, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KRCT_RYO), 4102, 0);
    }
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KRCT_RYO), 1.0f, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_RYO), 3, 2);
    FTBL.EV_SetCharaControllerFlags(KRCT_RYO, 1, 0);
    FTBL.EV_SetCharaControllerFlags(KRCT_RYO, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_RYO), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(KRCT_RYO, 0);
    FTBL.SetFaceFlagsForChara(FTBL.ctrlGetCharaByName(KRCT_RYO), 1);
    FTBL.EV_SetCharaControllerFlags(KRCT_SHENHUA, 2, 0);
    FTBL.EV_SetCharaControllerFlags(KRCT_SHENHUA, 3, 0);
    if (FTBL.EV_GetPlayerFlag(11, 680)) {
        FTBL.DebugLogToFileRemoved("taikyoku setup\n");
        FTBL.EV_authSceneCtrl(-17);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_SHENHUA), 17, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KRCT_SHENHUA), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_SHENHUA), 13, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KRCT_SHENHUA), 4106, 0);
    } else {
        FTBL.DebugLogToFileRemoved("normal\n");
        FTBL.EV_AT_SetPos(KRCT_SHENHUA, 0x38000000, &krctShenhuaSeatPosition);
        FTBL.EV_AT_SetAngY_0(KRCT_SHENHUA, 0x38000000, &krctShenhuaSeatRotation, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_SHENHUA), 17, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KRCT_SHENHUA), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_SHENHUA), 13, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KRCT_SHENHUA), 4104, 0);
    }
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KRCT_SHENHUA), 1.0f, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_SHENHUA), 3, 2);
    FTBL.EV_SetCharaControllerFlags(KRCT_SHENHUA, 1, 0);
    FTBL.EV_SetCharaControllerFlags(KRCT_SHENHUA, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KRCT_SHENHUA), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(KRCT_SHENHUA, 0);
    FTBL.SetFaceFlagsForChara(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 1);
    FTBL.clmdUtil(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 13);
}

void KrctSetScene(int enabled) {
    krct.scene(enabled);
}

void KrctSetObjects(int enabled) {
    krct.objects(enabled);
}

void KrctSetLighting(int enabled) {
    krct.lighting(enabled);
}

void KrctSetCharacters(int enabled) {
    krct.character(enabled);
}
#endif
