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

#if SHENMUE_MAZE_EVENT_AREA == 4
static int drawLimit;
static HLibTask *dandelionTask;
static unsigned int entryFlags;

shen_name characters[] = {SIN, 0xffffffffU};

Vector3 cameraBounds[] = {
#include "s2/areas/kmz4_camera_bounds.inc"
};

Vector3 cameraPositions[] = {
#include "s2/areas/kmz4_camera_positions.inc"
};

MazeAreaEvent areaEvents[] = {

    {14, 5.0f, 724, 0, FollowSetupCallback},

    {52, 2.0f, 725, 0, Branch1SetupCallback},

    {41, 2.0f, 459, 0, DandelionSetupCallback},

    {54, 2.0f, 449, 0, CottonLeftSetupCallback},

    {55, 2.0f, 449, 0, CottonRightSetupCallback},

    {56, 1.7000000476837158f, 726, 0, Branch2SetupCallback},

    {42, 20.0f, 727, 0, WaterfallSetupCallback},

    {57, 2.0f, 792, 0, LastAuthorSetupCallback},

    {58, 2.0f, 792, 0, LastAuthorRouteSetupCallback},

    {1, 2.0f, 220, 0, FinishLastAuthorCallback},

};

float dandelionAccelerationZ[] = {
#include "s2/areas/kmz4_dandelion_acceleration_z.inc"
};

float dandelionAccelerationY[] = {
#include "s2/areas/kmz4_dandelion_acceleration_y.inc"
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

#elif SHENMUE_MAZE_EVENT_AREA == 4

    HLibTask *task;
    entryFlags = *resume;
    if (entryFlags & 2) {
        FTBL.DebugLogToFileRemoved("time over\n");
        task = FTBL.HLib_EnqueueTaskWithoutParameter(LastAuthorSetupCallback, 4, 11, TASK_BOMB);
        FTBL.SetPlayerControlEnabled(0);
        Queue_EVT_UTL_LoadNPCChara_3(characters, task);
    } else {
        if (entryFlags) {
            FTBL.DebugLogToFileRemoved("resume!\n");
            FTBL.HLib_EnqueueTaskWithoutParameter(EventBombCallback, 4, 11, TASK_BOMB);
        } else {
            FTBL.DebugLogToFileRemoved("normal!\n");
            task = FTBL.HLib_EnqueueTaskWithoutParameter(StartSetupCallback, 4, 11, TASK_BOMB);
            FTBL.SetPlayerControlEnabled(0);
            Queue_EVT_UTL_LoadNPCChara_3(characters, task);
        }
        dandelionTask = FTBL.HLib_EnqueueTaskWithParameter(DandelionInitCallback, 4, 11, 84000, SHEN_NAME4('b', 'o', 'm', 'R'));
        mazeEventControl.forceEvent = 0;
        mazeEventControl.reserved04 = 0;
        drawLimit = 0;
    }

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
#if SHENMUE_MAZE_EVENT_AREA == 4

    int camera = 0;
    Vector3 player;
    if (FTBL.mazeCheckInsideQuad(FTBL.ctrlGetCharaByName(RYO)) == 5) {
        FTBL.GetCharaPosition(RYO, 0xffffffffU, &player, 0x40000000);
        if (FTBL.EV_GetShenmueFlag(726)) {
            if (FTBL.TestCharaPositionWithinRange(RYO, &cameraBounds[0], &cameraBounds[1], 0) && player.y < 25.299999237060547f) {
                FTBL.camCtrlUtil(30, (int)&cameraPositions[0]);
                camera = 1;
            }
            if (!camera && FTBL.TestCharaPositionWithinRange(RYO, &cameraBounds[2], &cameraBounds[3], 0)) {
                FTBL.camCtrlUtil(30, (int)&cameraPositions[1]);
                camera = 2;
            }
            if (!camera)
                FTBL.camCtrlUtil(30, 0);
        } else {
            if (!camera && FTBL.TestCharaPositionWithinRange(RYO, &cameraBounds[4], &cameraBounds[5], 0)) {
                FTBL.camCtrlUtil(30, (int)&cameraPositions[2]);
                camera = 3;
            }
            if (!camera && FTBL.TestCharaPositionWithinRange(RYO, &cameraBounds[6], &cameraBounds[7], 0)) {
                FTBL.camCtrlUtil(30, (int)&cameraPositions[3]);
                camera = 4;
            }
            if (!camera)
                FTBL.camCtrlUtil(30, 0);
        }
    }
#endif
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
#if SHENMUE_MAZE_EVENT_AREA != 4
    FTBL.DebugLogToFileRemoved(MAZE_EVENT_NAME " TIMEOVER check\n");
#endif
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
#if SHENMUE_MAZE_EVENT_AREA == 4
        FTBL.DebugLogToFileRemoved(MAZE_EVENT_NAME " all skips\n");
#else
        FTBL.DebugLogToFileRemoved(MAZE_EVENT_NAME "-4 all skips\n");
#endif
        FTBL.spmFadeOut(0);
#if SHENMUE_MAZE_EVENT_AREA == 4
        FTBL.HLib_SetCurrentTaskTo(LastAuthorSetupCallback);
#else
        FTBL.HLib_SetCurrentTaskTo(TimeOverToForest4Callback);
#endif
    } else {
        FTBL.DebugLogToFileRemoved(MAZE_EVENT_NAME " TIMEOVER RETRY\n");
#if SHENMUE_MAZE_EVENT_AREA == 1
        AssignEventParameters(32, -236.600006103515625f, 16.100000381469727f, -197.5f, 6371);
#elif SHENMUE_MAZE_EVENT_AREA == 3
        AssignEventParameters(32, -87.4000015258789f, 100.0f, -448.29998779296875f, 26396);
#elif SHENMUE_MAZE_EVENT_AREA == 4
        AssignEventParameters(32, -282.20001220703125f, 100.0f, -781.29998779296875f, 28672);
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

#if SHENMUE_MAZE_EVENT_AREA != 4
void TimeOverToForest4Callback(void *data) {
    FTBL.shenToggleAreaFlags(1);
    FTBL.EV_stepSetFlags(220, 0);
    FTBL.scenSetTaskFlags(8);
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('K', 'M', 'Z', '4'), 99);
}
#endif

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

#elif SHENMUE_MAZE_EVENT_AREA == 4
void StartSetupCallback(void *data) {
    AssignEventParameters(30, -400.6000061035156f, 100.0f, -801.2999877929688f, 0xe000);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.QueueImmediateNextFadeTask(0);
    FTBL.HLib_SetCurrentTaskTo(StartExitCallback);
}

void StartExitCallback(void *data) {
    Vector3 playerPosition = {-397.2825012207031f, 26.584999084472656f, -803.344970703125f};
    Vector3i playerRotation = {0, 0xe060, 0};
    Vector3 companionPosition = {-399.1600036621094f, 26.506000518798828f, -802.969970703125f};
    Vector3i companionRotation = {0, 0xd777, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 0);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 1);
        FTBL.PTYCUtils(SIN, 3, 0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void FollowSetupCallback(void *data) {
    AssignMazeEvent(27, -0.5684999823570251f, 0.0f, 11.86870002746582f, 44676, -1);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(FollowExitCallback);
}

void FollowExitCallback(void *data) {
    Vector3 companionPosition = {-268.17999267578125f, 27.024999618530273f, -810.4000244140625f};
    Vector3i companionRotation = {0, 0xe189, 0};
    Vector3 playerPosition = {-270.6099853515625f, 27.024999618530273f, -807.4199829101562f};
    Vector3i playerRotation = {0, 0xe0b6, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 1);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        FTBL.EV_stepSetFlags(0x2d4, 0);
        FTBL.PTYCUtils(SIN, 1, 0x34);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void Branch1SetupCallback(void *data) {
    FTBL.SetRenderClockAndCompassTo(1);
    AssignEventParameters(9, -210.60389709472656f, 100.0f, -750.6162109375f, 0xa71c);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(Branch1ChoiceCallback);
}

void Branch1ChoiceCallback(void *data) {
    if (parameters.state == -1 && !FTBL.GetShouldRenderIcons(2)) {
        if (FTBL.shenGetCtrlSpeakIconFlag() == 69) {
            FTBL.EV_stepSetFlags(725, 0);
            FTBL.PTYCUtils(SIN, 1, 41);
            AssignEventParameters(11, -210.60389709472656f, 100.0f, -750.6162109375f, 0xa000);
            FTBL.HLib_SetCurrentTaskTo(Branch1ExitCallback);
        } else {
            FTBL.EV_stepSetFlags(725, 1);
            FTBL.PTYCUtils(SIN, 1, 55);
            AssignEventParameters(12, -210.60389709472656f, 100.0f, -750.6162109375f, 0xa71c);
            FTBL.HLib_SetCurrentTaskTo(Branch1Exit2Callback);
        }
        FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    }
}

void Branch1ExitCallback(void *data) {
    Vector3 first = {-201.4199981689453f, 24.024999618530273f, -750.989990234375f};
    Vector3i firstRotation = {0, 58079, 0};
    Vector3 second = {-204.50999450683594f, 24.024999618530273f, -749.52001953125f};
    Vector3i secondRotation = {0, 54587, 0};

    if (parameters.state == -1) {
        FTBL.HLib_SetCurrentTaskTo(DandelionSetupCallback);
        FTBL.HLib_SetupTaskDelay(60);
    }
}

void Branch1Exit2Callback(void *data) {
    Vector3 companionPosition = {-205.55999755859375f, 24.024999618530273f, -743.1199951171875f};
    Vector3i companionRotation = {0, 0xe189, 0};
    Vector3 playerPosition = {-207.32000732421875f, 24.024999618530273f, -746.0399780273438f};
    Vector3i playerRotation = {0, 0x8fed, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 1);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        FTBL.SetRenderClockAndCompassTo(0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void DandelionInitCallback(void *data) {
    DandelionParticle *particles = data;
    int i;
    for (i = 0; i < 1000; i++) {
        particles[i].angleY = FTBL.shenGetRandomInt32(90);
        particles[i].angleX = particles[i].angleY;
        particles[i].state = 0;
    }
    FTBL.HLib_SetCurrentTaskTo(DandelionLoopCallback);
    FTBL.HLib_SetupTaskDelay(0);
}

void DandelionLoopCallback(void *data) {
    DandelionParticle *particles = data;
    Vector3 target, eye, reserved, player, ground;
    Vector3 zero = {0.0f, 0.0f, 0.0f};
    Vector3 scale = {3.0f, 3.0f, 3.0f};
    Vector3i rotation = {0, 0, 0};
    struct {
        float x, y;
    } screen;
    float distance;
    int drawn, i;
    FTBL.camCtrlGetTargetPosition(&target);
    FTBL.camCtrlGetNextCamPos(&eye);
    FTBL.camCtrlGetTargetPosition(&ground);
    ground.y = 100.0f;
    ground.y = FTBL.shenFindIntersectionWithScene(&ground);
    FTBL.EV_AT_SetPos(SHEN_NAME4('d', 'u', 'm', 'y'), 0x38000000, &zero);
    FTBL.GetCharaPosition(RYO, 0xffffffffU, &player, 0x40000000);
    drawn = 0;
    for (i = 0; i < 500; i++) {
        switch (particles[i].state) {
        case 0:
            if (particles[i].angleX > 0) {
                --particles[i].angleX;
                break;
            }
            {
                int yaw;
                float radius;
                particles[i].state = 1;
                yaw = FTBL.shenGetRandomInt32(65536);
                radius = FTBL.GetRandomNumberInRange(20.0f);
                particles[i].position.x = FTBL.CalculateFixedSine(yaw) * radius + eye.x + 0.699999988079071f;
                particles[i].position.y = ground.y;
                particles[i].position.z = FTBL.CalculateFixedCosine(yaw) * radius + eye.z + 1.0f;
                particles[i].velocity.x = 0.0f;
                particles[i].velocity.y = 0.0010000000474974513f;
                particles[i].velocity.z = 0.0f;
                particles[i].acceleration.x = 0.0f;
                particles[i].acceleration.y = dandelionAccelerationY[FTBL.shenGetRandomInt32(3)];
                particles[i].acceleration.z = dandelionAccelerationZ[FTBL.shenGetRandomInt32(4)];
                particles[i].reserved36 = 0;
                particles[i].rotationIncrement = 728;
                particles[i].reserved44 = 0;
                particles[i].rotation.x = 0;
                particles[i].rotation.y = 0;
                particles[i].rotation.z = 0;
                particles[i].angleX = 0;
                particles[i].angleY = 0;
            }
            break;
        case 1: {
            particles[i].rotation.y += particles[i].rotationIncrement;
            particles[i].angleX += 455;
            particles[i].angleX &= 65535;
            particles[i].angleY += 655;
            particles[i].angleY &= 65535;
            particles[i].rotation.x = (int)(FTBL.CalculateFixedSine(particles[i].angleX) * 36.0f * 8192.0f / 45.0f) & 65535;
            particles[i].rotation.z = (int)(FTBL.CalculateFixedCosine(particles[i].angleY) * 25.0f * 8192.0f / 45.0f) & 65535;
            particles[i].velocity.x += particles[i].acceleration.x;
            particles[i].velocity.y += particles[i].acceleration.y;
            particles[i].velocity.z += particles[i].acceleration.z;
            particles[i].position.x += particles[i].velocity.x;
            particles[i].position.y += particles[i].velocity.y;
            particles[i].position.z += particles[i].velocity.z;
            FTBL.Vector4_ProjectToScreen(&particles[i].position, &screen.x);
            distance = FTBL.GetSquaredEuclideanDistance(&eye, &particles[i].position);
            if (!(distance < 400.0f)) {
                particles[i].angleY = FTBL.shenGetRandomInt32(90);
                particles[i].angleX = particles[i].angleY;
                particles[i].state = 0;
            } else if (!(particles[i].position.y < (eye.y + target.y) * 0.5f + 5.0f)) {
                particles[i].angleY = FTBL.shenGetRandomInt32(90);
                particles[i].angleX = particles[i].angleY;
                particles[i].state = 0;
            } else {
                if (!(screen.x < 0.0f || screen.x > 639.0f || screen.y < 0.0f || screen.y > 479.0f) && distance < 225.0f && drawn < drawLimit) {
                    if (distance < 27.0f)
                        FTBL.Shenmue_ApplyTranslationRotationScaleXYZ_ToCharaByID(
                            SHEN_NAME4('t', 'm', 'p', 'h'), 1, &particles[i].position, &particles[i].rotation, &scale);
                    else if (distance < 64.0f)
                        FTBL.Shenmue_ApplyTranslationRotationScaleXYZ_ToCharaByID(
                            SHEN_NAME4('t', 'm', 'p', 'm'), 1, &particles[i].position, &particles[i].rotation, &scale);
                    else
                        FTBL.Shenmue_ApplyTranslationRotationScaleXYZ_ToCharaByID(
                            SHEN_NAME4('t', 'm', 'p', 'l'), 1, &particles[i].position, &particles[i].rotation, &scale);
                    ++drawn;
                }
            }
        } break;
        }
    }
}

void DandelionWakeCallback(void *data) {
    FTBL.HLib_ResolveDeferredCallback(dandelionTask);
    FTBL.HLib_DestroyCurrentTask();
}

void DandelionSetupCallback(void *data) {
    HLibTask *task;
    AssignMazeEvent(10, 0.0f, 0.0f, 23.92020034790039f, 0, 10);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    drawLimit = 300;
    task = FTBL.HLib_EnqueueTaskWithoutParameter(DandelionWakeCallback, 4, 11, SHEN_NAME4('b', 'o', 'm', 'W'));
    FTBL.HLib_SetupTimedTask(task, 1100);
    task = FTBL.HLib_EnqueueTaskWithoutParameter(DandelionKillCallback, 4, 11, SHEN_NAME4('b', 'o', 'm', 'W'));
    FTBL.HLib_SetupTimedTask(task, 2200);
    FTBL.HLib_SetCurrentTaskTo(DandelionExitCallback);
}

void DandelionExitCallback(void *data) {
    Vector3 companionPosition = {-169.42999267578125f, 22.799999237060547f, -785.469970703125f};
    Vector3i companionRotation = {0, 0xebec, 0};
    Vector3 playerPosition = {-170.41000366210938f, 22.550600051879883f, -782.7999877929688f};
    Vector3i playerRotation = {0, 0xf579, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.EV_stepSetFlags(0x1cb, 0);
        FTBL.PTYCUtils(SIN, 1, 0x36);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 1);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        FTBL.SetRenderClockAndCompassTo(0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void DandelionKillCallback(void *data) {
    drawLimit -= 2;
    if (drawLimit <= 0) {
        FTBL.HLib_DestroyTask(dandelionTask);
        FTBL.HLib_DestroyCurrentTask();
        FTBL.DebugLogToFileRemoved("WATA END\n");
    }
}

void CottonRightSetupCallback(void *data) {
    AssignMazeEvent(29, 2.5081999f, -0.030700000002980232f, -0.035f, 19901, -1);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(CottonExitCallback);
}

void CottonLeftSetupCallback(void *data) {
    AssignMazeEvent(28, -1.7697999f, -0.030700000002980232f, 2.8343999f, 62074, -1);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(CottonExitCallback);
}

void CottonExitCallback(void *data) {
    Vector3 companionPosition = {-107.3499984741211f, 22.024999618530273f, -805.1500244140625f};
    Vector3i companionRotation = {0, 0x91b, 0};
    Vector3 playerPosition = {-106.66999816894531f, 22.024999618530273f, -801.9199829101562f};
    Vector3i playerRotation = {0, 0x1f9, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.PTYCUtils(SIN, 1, 0x38);
        FTBL.EV_stepSetFlags(0x1c1, 0);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 1);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void Branch2SetupCallback(void *data) {
    FTBL.SetRenderClockAndCompassTo(1);
    AssignMazeEvent(23, 3.625699996948242f, 0.48429998755455017f, 12.621299743652344f, 0x4000, -1);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(Branch2ChoiceCallback);
}

void Branch2ChoiceCallback(void *data) {
    if (parameters.state == -1 && !FTBL.GetShouldRenderIcons(2)) {
        if (FTBL.shenGetCtrlSpeakIconFlag() == 398) {
            FTBL.EV_stepSetFlags(726, 1);
            FTBL.PTYCUtils(SIN, 1, 42);
            AssignMazeEvent(24, 0.7807999849319458f, 0.48429998755455017f, 12.673500061035156f, 63688, -1);
            FTBL.HLib_SetCurrentTaskTo(Branch2Exit2Callback);
        } else {
            FTBL.EV_stepSetFlags(726, 0);
            FTBL.PTYCUtils(SIN, 1, 58);
            AssignMazeEvent(25, 0.7807999849319458f, 0.48429998755455017f, 12.673500061035156f, 63688, -1);
            FTBL.HLib_SetCurrentTaskTo(Branch2ExitCallback);
        }
        FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    }
}

void Branch2ExitCallback(void *data) {
    Vector3 playerPosition = {-165.75999450683594f, 27.753400802612305f, -865.4500122070312f};
    Vector3i playerRotation = {0, 0x8fed, 0};
    Vector3 companionPosition = {-164.38999938964844f, 28.549999237060547f, -863.2899780273438f};
    Vector3i companionRotation = {0, 0x8e73, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 1);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        FTBL.SetRenderClockAndCompassTo(0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void Branch2Exit2Callback(void *data) {
    Vector3 first = {-165.72999572753906f, 26.024999618530273f, -877.5599975585938f};
    Vector3i firstRotation = {0, 1913, 0};
    Vector3 second = {-165.47000122070312f, 26.024999618530273f, -874.8200073242188f};
    Vector3i secondRotation = {0, 64598, 0};

    if (parameters.state == -1) {
        FTBL.HLib_SetCurrentTaskTo(WaterfallSetupCallback);
        FTBL.HLib_SetupTaskDelay(60);
    }
}

void WaterfallSetupCallback(void *data) {
    AssignMazeEvent(22, 0.0052999998442828655f, 0.0f, 15.769200325012207f, 0, 8);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(WaterfallExitCallback);
}

void WaterfallExitCallback(void *data) {
    Vector3 companionPosition = {-203.85000610351562f, 26.940000534057617f, -938.2849731445312f};
    Vector3i companionRotation = {0, 0x32c2, 0};
    Vector3 playerPosition = {-198.31500244140625f, 26.100000381469727f, -936.780029296875f};
    Vector3i playerRotation = {0, 0x3074, 0};
    if (parameters.state == -1) {
        RestoreActor(SIN, &companionPosition, &companionRotation);
        RestoreActor(RYO, &playerPosition, &playerRotation);
        FTBL.camCtrlUtil(0x1e, 0);
        FTBL.EV_stepSetFlags(0x2d7, 0);
        FTBL.EV_SetPlayerFlag(0xc, 0x386, 1);
        FTBL.EV_SetPlayerFlag(0xc, 0x385, 0);
        FTBL.PTYCUtils(SIN, 3, 0);
        FTBL.PTYCUtils(SIN, 1, 0x39);
        FTBL.camCtrlSetFarDistance(50.0f);
        FTBL.SetRenderClockAndCompassTo(0);
        RestorePlayerControl();
        FTBL.HLib_SetCurrentTaskTo(EventBombCallback);
    }
}

void LastAuthorRouteSetupCallback(void *data) {
    AssignMazeEvent(31, -0.819599986076355f, 0.0f, -0.16689999401569366f, 9178, 7);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    FTBL.HLib_SetCurrentTaskTo(LastAuthorExitCallback);
}

void LastAuthorSetupCallback(void *data) {
    AssignMazeEvent(4, -0.819599986076355f, 0.0f, -0.16689999401569366f, 9178, 7);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(2, &parameters);
    if (entryFlags & 2)
        FTBL.QueueImmediateNextFadeTask(0);
    FTBL.HLib_SetCurrentTaskTo(LastAuthorExitCallback);
}

void LastAuthorExitCallback(void *data) {
    Vector3 first = {-275.7200012207031f, 30.024999618530273f, -900.10400390625f};
    Vector3i firstRotation = {0, 16904, 0};
    Vector3 second = {-278.8900146484375f, 30.024999618530273f, -10.0f};
    Vector3i secondRotation = {0, 15463, 0};

    FTBL.camCtrlSetFarDistance(50.0f);
    if (parameters.state == -1)
        FinishLastAuthorCallback();
}

void FinishLastAuthorCallback(void) {
    EventDateTime date;
    FTBL.SetRenderClockAndCompassTo(1);
    FTBL.GetCurrentDateTime((DateTime *)&date);
    if (date.hour < 17) {
        date.hour = 17;
        date.minute = 2;
    }
    FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&date);
    FTBL.shenToggleAreaFlags(1);
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('K', 'S', 'H', '1'), 0);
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
