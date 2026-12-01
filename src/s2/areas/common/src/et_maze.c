#include "s2/areas/common/et_maze.h"
#if SHENMUE_MAZE_EVENT_AREA == 1
static int entryVariant;
shen_name characters[] = {SIN, 0xffffffffU};
MazeAreaEvent areaEvents[] = {{45, 2.0f, 845, 0, FollowSetupCallback}, {46, 2.0f, 441, 0, CollapseSetupCallback}, {10, 3.5f, 933, 0, IntroSetupCallback},
    {1, 2.0f, 222, 0, LeaveForestCallback}};
#endif

#if SHENMUE_MAZE_EVENT_AREA == 3
static unsigned int entryFlags;
shen_name characters[] = {SIN, 0xffffffffU};

MazeAreaEvent areaEvents[] = {

    {27, 7.0f, 718, 0, FollowSetupCallback},

    {95, 2.0f, 719, 0, BranchSetupCallback},

    {74, 2.0f, 458, 0, FlowerSetupCallback},

    {96, 2.0f, 448, 0, SpiderLeftSetupCallback},

    {97, 2.0f, 448, 0, SpiderRightSetupCallback},

    {37, 2.0f, 720, AdmitCollapseCallback, EventBombCallback},

    {99, 2.0f, 849, 0, SpringBranchSetupCallback},

    {75, 3.0f, 721, 0, SpringSetupCallback},

    {100, 2.0f, 722, 0, Herb1SetupCallback},

    {101, 2.0f, 723, 0, Herb2SetupCallback},

    {14, 5.0f, 859, AdmitRiverLeftCallback, EventBombCallback},

    {13, 5.0f, 860, AdmitRiverRightCallback, EventBombCallback},

    {1, 2.0f, 846, 0, EnterForest6Callback},

};

#endif

MazeEventParameters parameters;
MazeEventControl mazeEventControl;
void StartMazeEvents(const int *resume) {
#if SHENMUE_MAZE_EVENT_AREA == 1

    HLibTask *task;
    entryVariant = *resume;
    mazeEventControl.forceEvent = 0;
    mazeEventControl.debugEnabled = 0;
    if (entryVariant == 1) {
        FTBL.DebugLogToFileRemoved("time over\n");
        task = FTBL.HLib_EnqueueTaskWithoutParameter(IntroSetupCallback, 4, 11, TASK_BOMB);
        FTBL.shenToggleAreaFlags(1);
        FTBL.SetPlayerControlEnabled(0);
        FTBL.PTYCUtils(SIN, 3, 1);
        FTBL.EV_SetPlayerFlag(12, 902, 0);
        FTBL.EV_SetPlayerFlag(12, 901, 1);
        Queue_EVT_UTL_LoadNPCChara_3(characters, task);
    } else {
        if (FTBL.EV_GetShenmueFlag(457)) {
            FTBL.EV_stepSetFlags(457, 0);
            FTBL.shenToggleAreaFlags(1);
            FTBL.SetPlayerControlEnabled(1);
            {
                HLibTask *patchTask = FTBL.HLib_EnqueueTaskWithoutParameter(CompanionPatchCallback, 4, 11, SHEN_NAME4('S', 'p', 'a', 't'));
                FTBL.HLib_SetupTimedTask(patchTask, 2);
            }
        } else
            FTBL.SetPlayerControlEnabled(1);
        FTBL.HLib_EnqueueTaskWithoutParameter(EventBombCallback, 4, 11, TASK_BOMB);
    }

#elif SHENMUE_MAZE_EVENT_AREA == 3

    HLibTask *task;
    entryFlags = *resume;
    FTBL.DebugLogToFileRemoved("Resume %d\n", entryFlags);
    if (entryFlags & 1) {
        FTBL.DebugLogToFileRemoved("time over retry\n");
        task = FTBL.HLib_EnqueueTaskWithoutParameter(CollapseExitCallback, 4, 11, TASK_BOMB);
        FTBL.shenToggleAreaFlags(1);
        FTBL.SetPlayerControlEnabled(0);
        parameters.state = -1;
        Queue_EVT_UTL_LoadNPCChara_3(characters, task);
    } else {
        if (!entryFlags) {
            task = FTBL.HLib_EnqueueTaskWithoutParameter(StartCallback, 4, 11, TASK_BOMB);
            FTBL.HLib_SetupTimedTask(task, 0);
            Queue_EVT_UTL_LoadNPCChara_3(characters, task);
            FTBL.DebugLogToFileRemoved("task on \n");
        } else
            FTBL.HLib_EnqueueTaskWithoutParameter(EventBombCallback, 4, 11, TASK_BOMB);
    }
    mazeEventControl.forceEvent = 0;
    mazeEventControl.reserved04 = 0;

#else

    if (*resume)
        FTBL.HLib_EnqueueTaskWithoutParameter(EventBombCallback, 4, 11, TASK_BOMB);
    else {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(AfterQteSetupCallback, 4, 11, TASK_BOMB);
        FTBL.SetPlayerControlEnabled(0);
        Queue_EVT_UTL_LoadNPCChara_3(characters, task);
    }
    mazeEventControl.forceEvent = 0;
    mazeEventControl.reserved04[0] = 0;

#endif
}

#if SHENMUE_MAZE_EVENT_AREA == 1
void CompanionPatchCallback(void *data) {
    if (FTBL.ctrlGetCharaByName(SIN)) {
        FTBL.DebugLogToFileRemoved("comecome!!!!\n");
        FTBL.PTYCUtils(SIN, 3, 1);
        FTBL.PTYCUtils(SIN, 1, 45);
        FTBL.EV_SetPlayerFlag(12, 902, 1);
        FTBL.EV_SetPlayerFlag(12, 901, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        FTBL.HLib_DestroyCurrentTask();
    }
}
#endif

#if SHENMUE_MAZE_EVENT_AREA == 3
void StartCallback(void *data) {
    Vector3 player = {-395.20001220703125f, 3.598599910736084f, -398.70001220703125f};
    int yaw = 51427;
    Vector3 companion = {-401.92999267578125f, 2.6605000495910645f, -399.9313049316406f};
    Vector3i angle = {0, yaw, 0};
    if (FTBL.DoesScenarioCharacterExist(RYO)) {
        FTBL.SetPlayerControlEnabled(0);
        FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(RYO), &player, yaw, 5, 0);
        RestoreActor(SIN, &companion, &angle);
        FTBL.HLib_SetCurrentTaskTo(StartWaitCallback);
    }
}

void StartWaitCallback(void *data) {
    if (!FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 58, 1)) {
        FTBL.DebugLogToFileRemoved("walk end\n");
        FTBL.PTYCUtils(SIN, 3, 0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}
#endif

void EventBombCallback(void *data) {
#if SHENMUE_MAZE_EVENT_AREA != 2

#if SHENMUE_MAZE_EVENT_AREA == 1
    if (mazeEventControl.forceEvent || FTBL.GetParentMenu()) {
#else
    if (mazeEventControl.forceEvent || FTBL.ryoNotBusy()) {
#endif
        UpdatePlayerFlags();
        if (!TryChangePosition() && !CheckAreaEvent())
            CheckTimeOver();
    }

#else

    if ((mazeEventControl.forceEvent || FTBL.ryoNotBusy()) && !CheckAreaEvent())
        CheckTimeOver();

#endif
}

int CheckAreaEvent(void) {
    int i;
    for (i = 0; i < MAZE_EVENT_COUNT; i++) {
        if (FTBL.CheckIfCharaIsInRadiusOf(FTBL.ctrlGetCharaByName(RYO), areaEvents[i].marker, areaEvents[i].radius) &&
            FTBL.EV_GetShenmueFlag(areaEvents[i].flag)) {
            FTBL.DebugLogToFileRemoved(MAZE_EVENT_NAME " EVENT FUNCTION NO %d\n", i);
#if SHENMUE_MAZE_EVENT_AREA == 3
            if (areaEvents[i].setup)
                areaEvents[i].setup();
            else {
                FTBL.shenToggleAreaFlags(2);
                FTBL.SetPlayerControlEnabled(0);
            }
#else
            FTBL.shenToggleAreaFlags(2);
            FTBL.SetPlayerControlEnabled(0);
            if (areaEvents[i].setup)
                areaEvents[i].setup();
#endif
            FTBL.HLib_SetCurrentTaskTo(areaEvents[i].callback);
            if (!mazeEventControl.forceEvent) {
                if (i == MAZE_FOREST_EXIT_INDEX) {
                    FTBL.spmFadeOut(60);
                    FTBL.SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
                    FTBL.HLib_SetupTaskDelay(60);
                }
#if SHENMUE_MAZE_EVENT_AREA != 2
                else if (FTBL.EV_GetPlayerFlag(11, 902) && ((int (*)(shen_name, int, int))FTBL.PTYCUtils)(SIN, 4, 0)) {
                    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                    FTBL.HLib_SetupTaskDelay(60);
                }
#endif
                else {
                    FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
                    FTBL.HLib_SetupTaskDelay(15);
                }
            }
            mazeEventControl.forceEvent = 0;
            return 1;
        }
    }
    return 0;
}

#if SHENMUE_MAZE_EVENT_AREA == 3
void AdmitRiverLeftCallback(void) {
    FTBL.EV_stepSetFlags(859, 0);
    mazeEventControl.forceEvent = 1;
}
void AdmitRiverRightCallback(void) {
    FTBL.EV_stepSetFlags(860, 0);
    mazeEventControl.forceEvent = 1;
}
void AdmitCollapseCallback(void) {
    FTBL.EV_stepSetFlags(720, 0);
    mazeEventControl.forceEvent = 1;
}
#endif

void RestoreActor(shen_name character, Vector3 *position, const Vector3i *rotation) {
    position->y = 500.0f;
    position->y = FTBL.shenFindIntersectionWithScene(position);
    FTBL.EV_AT_SetPos(character, 0x38000000, position);
    FTBL.EV_AT_SetAngY_0(character, 0x38000000, (Vector3i *)rotation, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(character), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 13, 0);
    if (character == RYO)
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf003, 0);
    else
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SIN), 0x9502, 0);
}

void RestorePlayerControl(void) {
    FTBL.camCtrlUtil(15, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
#if SHENMUE_MAZE_EVENT_AREA == 3
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(RYO), 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(RYO), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(RYO), 0, 1, 0);
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(SIN), 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SIN), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SIN), 0, 1, 0);
#endif
    FTBL.InitiateCleanupForSceneChara(SIN);
    FTBL.shenToggleAreaFlags(2);
    FTBL.SetPlayerControlEnabled(1);
}

#if SHENMUE_MAZE_EVENT_AREA != 2
void AssignMazeEvent(int state, float x, float y, float z, unsigned int yaw, int unit) {
    Vector3i rotation = {0, 0, 0};
    Vector3 position;
    int index;
    FTBL.shenToggleAreaFlags(0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 13, 0);
    FTBL.PTYCUtils(SIN, 3, 1);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf003, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SIN), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SIN), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SIN), 13, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SIN), 0x9502, 0);
    parameters.state = state;
    parameters.position.x = x;
    parameters.position.y = y;
    parameters.position.z = z;
    parameters.yaw = yaw;
    if (unit == -1)
        index = FTBL.mazeCheckInsideQuad(FTBL.ctrlGetCharaByName(RYO));
    else
        index = unit;
    FTBL.GetMazeObjectPosition(index, &position);
    rotation.y = FTBL.GetMazeObjectYaw(index);
    FTBL.ApplyScenarioTranslationAndRotation(&position, &rotation, &parameters.position);
    parameters.yaw += rotation.y;
}
#endif

void AssignEventParameters(int state, float x, float y, float z, unsigned int yaw) {
    FTBL.shenToggleAreaFlags(0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf003, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 13, 0);
    FTBL.PTYCUtils(SIN, 3, 1);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SIN), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SIN), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SIN), 13, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SIN), 0x9502, 0);
    parameters.state = state;
    parameters.position.x = x;
#if SHENMUE_MAZE_EVENT_AREA == 1
    parameters.position.y = y + 1.0f;
#else
    parameters.position.y = y;
#endif
    parameters.position.z = z;
#if SHENMUE_MAZE_EVENT_AREA == 1
    if (!(FTBL.shenFindIntersectionWithScene(&parameters.position) > -3.4028234663852886e38f))
        parameters.position.y = y;
    else
        parameters.position.y = FTBL.shenFindIntersectionWithScene(&parameters.position);
#else
    parameters.position.y = FTBL.shenFindIntersectionWithScene(&parameters.position);
#endif
    parameters.yaw = yaw;
}

int CheckTimeOver(void) {
    EventDateTime date;
#if SHENMUE_MAZE_EVENT_AREA == 3
    if (!FTBL.EV_GetShenmueFlag(MAZE_TIMEOVER_FLAG) && !FTBL.EV_GetShenmueFlag(1110))
#else
    if (!FTBL.EV_GetShenmueFlag(MAZE_TIMEOVER_FLAG))
#endif
        return 0;
    FTBL.GetCurrentDateTime((DateTime *)&date);
    if (FTBL.EV_GetPlayerFlag(11, 902)) {
#if SHENMUE_MAZE_EVENT_AREA != 2
        if ((date.hour < 16 || date.minute < 30) && date.hour < 17)
#else
        if (date.hour < 16 || date.minute < 30)
#endif
            return 0;
    } else if (date.hour < 17)
        return 0;
    if (!FTBL.GetParentMenu()) {
        FTBL.DebugLogToFileRemoved("event enable 3 return\n");
        return 0;
    }
    FTBL.DebugLogToFileRemoved(MAZE_EVENT_NAME " TIMEOVER check\n");
    FTBL.srchSetLookMode();
#if SHENMUE_MAZE_EVENT_AREA == 3
    FTBL.shenToggleAreaFlags(3);
#else
    FTBL.shenToggleAreaFlags(2);
#endif
    FTBL.SetPlayerControlEnabled(0);
    FTBL.HLib_SetCurrentTaskTo(TimeOverLockcheckCallback);
#if SHENMUE_MAZE_EVENT_AREA == 3
    FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.HLib_SetupTaskDelay(15);
#else
    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.HLib_SetupTaskDelay(30);
#endif
    return 1;
}

void TimeOverLockcheckCallback(void *data) {
    FTBL.HLib_SetCurrentTaskTo(TimeOverSetupCallback);
    if (!FTBL.DoesScenarioCharacterExist(SIN)) {
        FTBL.HLib_SetupTaskDelay(0);
        Queue_EVT_UTL_LoadNPCChara_3(characters, FTBL.HLib_GetCurrentTask());
    }
}

void TimeOverSetupCallback(void *data) {
    if (FTBL.EV_GetPlayerFlag(11, 902)) {
        FTBL.DebugLogToFileRemoved(MAZE_EVENT_NAME "-4 all skips\n");
        FTBL.spmFadeOut(0);
        FTBL.HLib_SetCurrentTaskTo(TimeOverToForest4Callback);
    } else {
        FTBL.DebugLogToFileRemoved(MAZE_EVENT_NAME " TIMEOVER RETRY\n");
#if SHENMUE_MAZE_EVENT_AREA == 1
        AssignEventParameters(32, -236.600006103515625f, 16.100000381469727f, -197.5f, 6371);
#elif SHENMUE_MAZE_EVENT_AREA == 3
        AssignEventParameters(32, -87.4000015258789f, 100.0f, -448.29998779296875f, 26396);
#else
        AssignEventParameters(32, -502.0f, 100.0f, -401.0f, 43690);
#endif
        FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
        FTBL.HLib_SetCurrentTaskTo(TimeOverExitCallback);
    }
}

void TimeOverExitCallback(void *data) {
    if (parameters.state == -1) {
        FTBL.spmFadeOut(0);
        FTBL.HLib_SetCurrentTaskTo(TimeOverTo552ECallback);
#if SHENMUE_MAZE_EVENT_AREA == 3
        FTBL.SetRenderClockAndCompassTo(1);
#endif
        FTBL.HLib_SetupTaskDelay(90);
    }
}

void TimeOverTo552ECallback(void *data) {
    EventDateTime date;
    FTBL.GetCurrentDateTime((DateTime *)&date);
    date.hour += 2;
    FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&date);
    FTBL.shenToggleAreaFlags(1);
    FTBL.scenSetTaskFlags(8);
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('5', '5', '2', 'E'), 0);
}

void TimeOverToForest4Callback(void *data) {
    FTBL.shenToggleAreaFlags(1);
    FTBL.EV_stepSetFlags(220, 0);
    FTBL.scenSetTaskFlags(8);
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('K', 'M', 'Z', '4'), 99);
}

#if SHENMUE_MAZE_EVENT_AREA == 3
void RestartAtMorningCallback(void *data) {
    EventDateTime date;
    FTBL.GetCurrentDateTime((DateTime *)&date);
    date.hour = 9;
    date.minute = 30;
    FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&date);
    FTBL.shenToggleAreaFlags(1);
    FTBL.scenSetTaskFlags(8);
    FTBL.EV_scenQueueLoad(g_actNumber, g_currentMap, 98);
}
#endif

#if SHENMUE_MAZE_EVENT_AREA == 1
void IntroSetupCallback(void *data) {
    AssignMazeEvent(13, 2.1475000381469727f, 0.0f, -.9405999779701233f, 16980, 1);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    if (entryVariant == 1)
        FTBL.QueueImmediateNextFadeTask(0);
    FTBL.HLib_SetCurrentTaskTo(IntroExitCallback);
}
void IntroExitCallback(void *data) {
    Vector3 player = {-196.44000244140625f, 18.025f, -176.38600158691406f};
    Vector3i playerRotation = {0, 19076, 0};
    Vector3 companion = {-194.68080139160156f, 18.025f, -175.88699340820312f};
    Vector3i companionRotation = {0, 14330, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companion, &companionRotation);
        RestoreActor(RYO, &player, &playerRotation);
        FTBL.PTYCUtils(SIN, 1, 45);
        FTBL.EV_stepSetFlags(933, 0);
        FTBL.EV_SetPlayerFlag(12, 902, 0);
        FTBL.EV_SetPlayerFlag(12, 901, 1);
        FTBL.PTYCUtils(SIN, 3, 0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}
void FollowSetupCallback(void *data) {
    AssignMazeEvent(16, -1.0240999460220337f, 0.0f, 2.190500020980835f, 61427, 1);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(FollowExitCallback);
}
void FollowExitCallback(void *data) {
    Vector3 companion = {-183.88999938964844f, 18.025f, -174.78399658203125f};
    Vector3i companionRotation = {0, 49122, 0};
    Vector3 player = {-186.91000366210938f, 18.025f, -174.63999938964844f};
    Vector3i playerRotation = {0, 49516, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companion, &companionRotation);
        RestoreActor(RYO, &player, &playerRotation);
        FTBL.EV_stepSetFlags(845, 0);
        FTBL.PTYCUtils(SIN, 1, 46);
        FTBL.EV_SetPlayerFlag(12, 902, 1);
        FTBL.EV_SetPlayerFlag(12, 901, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}
void CollapseSetupCallback(void *data) {
    AssignMazeEvent(17, 0.0f, 0.0f, 8.461899757385254f, 0, 0);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(CollapseExitCallback);
}
void CollapseExitCallback(void *data) {
    Vector3 companion = {-112.89839935302734f, 14.025f, -219.9427947998047f};
    Vector3i companionRotation = {0, 28708, 0};
    Vector3 player = {-113.80000305175781f, 14.025f, -218.1199951171875f};
    Vector3i playerRotation = {0, 32942, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companion, &companionRotation);
        RestoreActor(RYO, &player, &playerRotation);
        FTBL.PTYCUtils(SIN, 1, 11);
        FTBL.EV_stepSetFlags(441, 0);
        FTBL.EV_SetPlayerFlag(12, 902, 0);
        FTBL.EV_SetPlayerFlag(12, 901, 1);
        FTBL.PTYCUtils(SIN, 3, 0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}
void LeaveForestCallback(void *data) {
    FTBL.shenToggleAreaFlags(1);
    FTBL.EV_stepSetFlags(222, 0);
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('K', 'R', 'K', '2'), 0);
}

#elif SHENMUE_MAZE_EVENT_AREA == 3
void FollowSetupCallback(void *data) {
    AssignMazeEvent(20, -1.5224f, 0.0f, 11.4321f, 44676, -1);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(FollowExitCallback);
}

void FollowExitCallback(void *data) {
    Vector3 playerPosition = {-92.79530334472656f, 10.5f, -482.7200012207031f};
    Vector3 companionPosition = {-93.26950073242188f, 10.5f, -486.302001953125f};
    Vector3i rotation = {0, 0x62f, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &rotation);
        RestoreActor(RYO, &playerPosition, &rotation);
        FTBL.EV_stepSetFlags(0x2ce, 0);
        FTBL.PTYCUtils(SIN, 1, 0x5f);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 1);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void BranchSetupCallback(void *data) {
    FTBL.SetRenderClockAndCompassTo(1);
    AssignMazeEvent(2, 0.0f, 0.0f, 0.0f, 13768, 7);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(BranchChoiceCallback);
}

void BranchChoiceCallback(void *data) {
    if (parameters.state == -1 && !FTBL.GetShouldRenderIcons(2)) {
        if (FTBL.shenGetCtrlSpeakIconFlag() != 398) {
            FTBL.EV_stepSetFlags(719, 1);
            AssignMazeEvent(15, .0458f, 0, 1.2312f, 17533, 7);
            FTBL.HLib_SetCurrentTaskTo(BranchExit2Callback);
        } else {
            FTBL.EV_stepSetFlags(719, 0);
            AssignMazeEvent(14, 0, 0, 0, 9241, 7);
            FTBL.HLib_SetCurrentTaskTo(BranchExitCallback);
        }
        FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    }
}

void BranchExitCallback(void *data) {
    Vector3 companionPosition = {-133.27549743652344f, 14.024999618530273f, -590.0f};
    Vector3i companionRotation = {0, 0xdc4d, 0};
    Vector3 playerPosition = {-135.06370544433594f, 14.024999618530273f, -588.02197265625f};
    Vector3i playerRotation = {0, 0xe116, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.PTYCUtils(SIN, 1, 0x4a);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 1);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        FTBL.SetRenderClockAndCompassTo(0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void BranchExit2Callback(void *data) {
    Vector3 companionPosition = {-143.1060028076172f, 14.024999618530273f, -581.8458862304688f};
    Vector3i companionRotation = {0, 0x6bec, 0};
    Vector3 playerPosition = {-139.697998046875f, 14.024999618530273f, -584.1199951171875f};
    Vector3i playerRotation = {0, 0x4d2f, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.PTYCUtils(SIN, 1, 0x61);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 1);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        FTBL.SetRenderClockAndCompassTo(0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void FlowerSetupCallback(void *data) {
    AssignMazeEvent(3, -0.34290001f, -0.0020999999f, 20.745899f, 64118, 6);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(FlowerExitCallback);
}

void FlowerExitCallback(void *data) {
    Vector3 companionPosition = {-153.8350067138672f, 8.449999809265137f, -645.3858032226562f};
    Vector3i companionRotation = {0, 0x406d, 0};
    Vector3 playerPosition = {-151.03550720214844f, 8.449999809265137f, -647.690185546875f};
    Vector3i playerRotation = {0, 0x4fc0, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.EV_stepSetFlags(0x1ca, 0);
        FTBL.PTYCUtils(SIN, 1, 0x60);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 1);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void SpiderRightSetupCallback(void *data) {
    AssignMazeEvent(19, -13.4542f, -0.36899999f, -0.1796f, 50621, -1);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(SpiderExitCallback);
}

void SpiderLeftSetupCallback(void *data) {
    AssignMazeEvent(18, -0.27880001f, -0.36899999f, 7.6160002f, 2545, -1);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(SpiderExitCallback);
}

void SpiderExitCallback(void *data) {
    Vector3 companionPosition = {-219.0f, 14.829999923706055f, -557.1500244140625f};
    Vector3i companionRotation = {0, 0x2a61, 0};
    Vector3 playerPosition = {-213.89999389648438f, 14.34000015258789f, -554.0399780273438f};
    Vector3i playerRotation = {0, 0x240d, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.EV_stepSetFlags(0x1c0, 0);
        FTBL.PTYCUtils(SIN, 1, 99);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 1);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void CollapseSetupCallback(void *data) {
    AssignMazeEvent(5, -1.5217000246047974f, 0.0f, -1.399399995803833f, 46386, -1);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(CollapseAfterAuthorCallback);
}

void CollapseAfterAuthorCallback(void *data) {
    Vector3 companionPosition = {-296.6000061035156f, 15.024999618530273f, -592.1199951171875f};
    Vector3i companionRotation = {0, 0x3c3c, 0};
    Vector3 playerPosition = {-293.1300048828125f, 15.024999618530273f, -592.3200073242188f};
    Vector3i playerRotation = {0, 0x4322, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.EV_stepSetFlags(0x2d0, 0);
        FTBL.PTYCUtils(SIN, 1, 0x27);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 1);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void SpringBranchSetupCallback(void *data) {
    AssignMazeEvent(8, -1.4541f, 0.0f, 3.6214001f, 61990, -1);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(SpringBranchExitCallback);
}

void SpringBranchExitCallback(void *data) {
    Vector3 companionPosition = {-357.9200134277344f, 17.024999618530273f, -628.5599975585938f};
    Vector3i companionRotation = {0, 0x3c3c, 0};
    Vector3 playerPosition = {-359.30999755859375f, 17.024999618530273f, -626.3499755859375f};
    Vector3i playerRotation = {0, 0xec0f, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.EV_stepSetFlags(0x351, 0);
        FTBL.PTYCUtils(SIN, 1, 0x4b);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 1);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        FTBL.SetMazeTimeParameters(4);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void SpringSetupCallback(void *data) {
    FTBL.SetRenderClockAndCompassTo(1);
    AssignMazeEvent(6, -7.0001001f, -0.14920001f, 8.4889002f, 6925, -1);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(SpringExitCallback);
}

void SpringExitCallback(void *data) {
    if (parameters.state == -1) {
        FTBL.PTYCUtils(SIN, 3, 1);
        FTBL.EV_stepSetFlags(448, 0);
        FTBL.PTYCUtils(SIN, 1, 37);
        FTBL.EV_SetPlayerFlag(12, 902, 0);
        FTBL.EV_SetPlayerFlag(12, 901, 1);
        FTBL.EV_stepSetFlags(721, 0);
        FTBL.HLib_SetCurrentTaskTo(SpringCollapseSetupCallback);
        FTBL.HLib_SetupTaskDelay(90);
    }
}

void CheckCollapseCallback(void *data) {
    int marker = ((int (*)(void *, float))FTBL.FindMazeObjectNearCharacter)(FTBL.ctrlGetCharaByName(RYO), 1.5f);
    FTBL.SetDebugScreenTextPosition(29, 8);
    FTBL.DebugLogToScreen("ID %08X", marker);
    if (FTBL.ryoNotBusy() && marker == 42) {
        FTBL.DebugLogToFileRemoved("GAKEKUZURE AUTH\n");
        FTBL.SetPlayerControlEnabled(0);
        FTBL.shenToggleAreaFlags(2);
        FTBL.PTYCUtils(SIN, 3, 1);
        FTBL.EV_stepSetFlags(448, 0);
        FTBL.PTYCUtils(SIN, 1, 37);
        FTBL.EV_SetPlayerFlag(12, 902, 0);
        FTBL.EV_SetPlayerFlag(12, 901, 1);
        FTBL.EV_stepSetFlags(721, 0);
        FTBL.HLib_SetCurrentTaskTo(SpringCollapseSetupCallback);
    }
}

void SpringCollapseSetupCallback(void *data) {
    AssignMazeEvent(7, -3.3440001f, 0.1007f, -18.2855f, 1689, 11);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(SpringContinueSetupCallback);
}

void SpringContinueSetupCallback(void *data) {
    if (parameters.state == -1) {
        AssignMazeEvent(26, 2.0943f, 0.0f, -0.58890003f, 19358, 12);
        FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
        FTBL.HLib_SetCurrentTaskTo(CollapseExitCallback);
    }
}

void CollapseExitCallback(void *data) {
    Vector3 playerPosition = {-369.05999755859375f, 17.024999618530273f, -617.9600219726562f};
    Vector3i playerRotation = {0, 0x6711, 0};
    Vector3 companionPosition = {-367.1549072265625f, 17.024999618530273f, -619.0629272460938f};
    Vector3i companionRotation = {0, 0x57eb, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        FTBL.PTYCUtils(SIN, 3, 0);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.SetRenderClockAndCompassTo(0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void Herb1SetupCallback(void *data) {
    AssignMazeEvent(0, -0.54790002f, -0.0099999998f, -0.3831f, 0, 14);
    FTBL.clmdUtil(FTBL.ctrlGetCharaByName(SIN), 22);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(Herb1ExitCallback);
}

void Herb1ExitCallback(void *data) {
    Vector3 playerPosition = {-406.44000244140625f, 20.024999618530273f, -488.0450134277344f};
    Vector3i playerRotation = {0, 0x4000, 0};
    Vector3 companionPosition = {-403.5400085449219f, 20.024999618530273f, -487.6700134277344f};
    Vector3i companionRotation = {0, 0x3c71, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.EV_DisableCharacterDisplay(0x30383961);
        FTBL.EV_DisableCharacterDisplay(0x34383961);
        FTBL.EV_DisableCharacterDisplay(0x32383961);
        FTBL.EV_DisableCharacterDisplay(0x36383961);
        FTBL.EV_stepSetFlags(0x2d2, 0);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 0);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 1);
        FTBL.PTYCUtils(SIN, 3, 0);
        FTBL.clmdUtil(FTBL.ctrlGetCharaByName(SIN), 0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void Herb2SetupCallback(void *data) {
    AssignMazeEvent(1, -0.23029999f, 0.0f, 1.0896f, 0, 19);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(Herb2ExitCallback);
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '9', '8', '0'));
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '9', '8', '4'));
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '9', '8', '2'));
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '9', '8', '6'));
}

void Herb2ExitCallback(void *data) {
    Vector3 playerPosition = {-497.2099914550781f, 26.024999618530273f, -545.5f};
    Vector3i playerRotation = {0, 0, 0};
    Vector3 companionPosition = {-498.06280517578125f, 26.024999618530273f, -543.872314453125f};
    Vector3i companionRotation = {0, 0xed9b, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.EV_DisableCharacterDisplay(0x36313061);
        FTBL.EV_DisableCharacterDisplay(0x30383961);
        FTBL.EV_DisableCharacterDisplay(0x34383961);
        FTBL.EV_DisableCharacterDisplay(0x32383961);
        FTBL.EV_DisableCharacterDisplay(0x36383961);
        FTBL.EV_stepSetFlags(0x2d3, 0);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 0);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 1);
        FTBL.PTYCUtils(SIN, 3, 0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void EnterForest6Callback(void *data) {
    FTBL.shenToggleAreaFlags(1);
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('K', 'R', 'K', '6'), 0);
}

#else
void AfterQteSetupCallback(void *data) {
    AssignEventParameters(21, -500.1f, 100.0f, -297.725f, 1820);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.QueueImmediateNextFadeTask(0);
    FTBL.HLib_SetCurrentTaskTo(AfterQteExitCallback);
}

void AfterQteExitCallback(void *data) {
    Vector3 player = {-501.2130126953125f, 1.005f, -305.20001220703125f};
    Vector3i playerAngle = {0, 1491, 0};
    Vector3 companion = {-501.8299865722656f, 1.005f, -302.9551086425781f};
    Vector3i companionAngle = {0, 63351, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companion, &companionAngle);
        RestoreActor(RYO, &player, &playerAngle);
        FTBL.PTYCUtils(SIN, 1, 4);
        FTBL.EV_SetPlayerFlag(12, 902, 0);
        FTBL.EV_SetPlayerFlag(12, 901, 1);
        FTBL.PTYCUtils(SIN, 3, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SIN), 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SIN), 0, 1, 0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void EnterForest3Callback(void *data) {
    FTBL.shenToggleAreaFlags(1);
    FTBL.EV_stepSetFlags(576, 0);
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('K', 'R', 'K', '4'), 0);
}

#endif
