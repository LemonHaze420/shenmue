#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/WB88/src/wb88.h"
void Wb88Main(int *source) {
    int i;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.DebugLogToFileRemoved("WB88-EVENT\n");
    wb88Work.self = FTBL.HLib_EnqueueTaskWithoutParameter(Wb88Opening, 4, 11, SHEN_NAME4('h', 'a', 'p', 'M'));
    wb88Work.moveTask = FTBL.HLib_EnqueueTaskWithoutParameterWrapper(Wb88MoveLeaves, 12, TASK_EVNT);
    FTBL.HLib_SetupTimedTask(wb88Work.moveTask, 0);
    wb88Work.entry = *source;
    wb88Work.round = 0;
    wb88Work.selected = 0;
    wb88Work.caughtChain = 0;
    wb88Work.duckTokens = 0;
    wb88Work.duckCaught = 0;
    wb88Work.alphaMode = 0;
    wb88Work.remainingFrames = 10800;
    FTBL.EV_EventSetUpHelpIcon_0(75, 0);
    for (i = 20; i--;) {
        FTBL.DebugLogToFileRemoved("%d\n", i);
        FTBL.AT_SetLocalBaseChara(wb88LeafNames[i], SHEN_NAME4('D', 'U', 'M', 'Y'));
        FTBL.LoadBlurModelForCharacter_0(wb88LeafNames[i], 0, .6f);
    }
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "WB88", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "WB88", 0, 0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_FreeAuthorPak(1, "0037");
    FTBL.EV_LoadCutsceneFromCurrentScene("0037A000");
    FTBL.EV_LoadAudio("0037A000", 0);
    Queue_EVT_UTL_LoadNPCChara_3(wb88Characters, wb88Work.self);
    FTBL.SetLoadingBusy();
    FTBL.CheckHelpIcon(0, 0, 0);
    EventDebugRegister(3, Wb88AbortEvent, 0, 0x7fffffff);
    EventDebugGetState(3, 4);
}
void Wb88AbortEvent(void *data) {
    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.HLib_SetupTimedTask(wb88Work.self, 30);
    FTBL.HLib_AssignCallbackForTask(wb88Work.self, Wb88Exit);
}
void Wb88Opening(void *data) {
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('K', 'U', 'N', '_'));
    if (wb88Work.entry == 0) {
        Wb88BeginAuthor(0, Wb88MainInit);
        wb88Work.showHelp = 0;
    } else {
        Wb88SkipOpening();
        wb88Work.showHelp = 0;
    }
}
void Wb88MainInit(void *data) {
    int i = 20;
    Vector3 ryoPosition = {0, 0, 3};
    Vector3i ryoRotation = {0, 0, 0};
    Vector3 rudePosition = {.4f, 1.2f, 3.2f};
    Vector3i rudeRotation = {0, 0, 0};
    DateTime time;
    FTBL.GetCurrentDateTime(&time);
    if (time.hour >= 19) {
        FTBL.ProcessAicaCommand(0xaa0, 30);
        FTBL.HLib_SetCurrentTaskTo(Wb88Exit);
        FTBL.HLib_SetupTaskDelay(30);
    } else {
        Wb88SetupRyo();
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('R', 'Y', 'O', '_'));
        FTBL.EV_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0x38000000, &ryoPosition);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('R', 'Y', 'O', '_'), 0x38000000, &ryoRotation, 0);
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('R', 'U', 'D', 'E'));
        FTBL.EV_AT_SetPos(SHEN_NAME4('R', 'U', 'D', 'E'), 0x38000000, &rudePosition);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('R', 'U', 'D', 'E'), 0x38000000, &rudeRotation, 0);
        for (; i--;)
            Wb88SetupLeaf(i);
        wb88ZoomDelay = 0;
        wb88NoVisible = 0;
        wb88VisibleState = 0;
        FTBL.EVS_LoopCamera(1000, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(Wb88MainInit2);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        if (wb88Work.showHelp) {
            HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameterWrapper(Wb88HideHelp, 12, TASK_EVNT);
            FTBL.HLib_SetupTimedTask(task, 30);
            wb88Work.showHelp = 0;
        }
    }
}
void Wb88HideHelp(void *data) {
    FTBL.SetHelpIconState();
    FTBL.HLib_DestroyCurrentTask();
}
void Wb88MainInit2(void *data) {
    FTBL.FinishLoading();
    FTBL.CheckHelpIcon(1, 0, 0);
    EventDebugCheck(3, 4);
    wb88Work.alphaMode = 0;
    FTBL.HLib_ResolveDeferredCallback(wb88Work.moveTask);
    FTBL.EV_LoadAudio(FTBL.shenGetCurrentSbt(), FTBL.GetSelectedSoundSceneIndex());
    FTBL.camCtrlSetUpdateCallback(Wb88CameraInitialize);
    FTBL.camCtrlSetState(26);
    FTBL.HLib_SetCurrentTaskTo(Wb88MainLoop);
}
void Wb88MainLoop(void *data) {
    if (Wb88CheckEnd()) {
        EventDebugGetState(3, 4);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(Wb88Exit);
        FTBL.HLib_SetupTaskDelay(30);
    } else {
        Wb88InspectLeaves();
        Wb88UpdateBlur();
        wb88PreviousZoom = Wb88CameraControl(3);
        wb88ZoomPercent = Wb88CameraControl(4);
        Wb88UpdateZoom();
        if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'C', 'C'))) {
            EventDebugGetState(3, 4);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_SetCurrentTaskTo(Wb88PreExit);
            FTBL.HLib_SetupTaskDelay(30);
        } else {
            FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'C', 'C'));
            if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'B', 'A'))) {
                EventDebugGetState(3, 4);
                Wb88StartCatch();
            } else
                FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'B', 'A'));
        }
    }
}
int Wb88CheckEnd(void) {
    DateTime time;
    int result;
    FTBL.GetCurrentControlInput(5);
    FTBL.GetCurrentControlInput(6);
    wb88Work.remainingFrames--;
    FTBL.GetCurrentDateTime(&time);
    if (time.hour > 18)
        wb88Work.remainingFrames = 0;
    result = 0;
    if (wb88ZoomPercent < 21 && wb88Work.remainingFrames < 1) {
        FTBL.DebugLogToFileRemoved("TIME OUT GO!!!!\n");
        result = 1;
    }
    return result;
}
void Wb88UpdateZoom(void) {
    if (wb88NoVisible == 1) {
        if (wb88PreviousZoom != 2 && wb88ZoomPercent) {
            Wb88CameraControl(2);
            wb88ZoomDelay = 30;
        }
    } else if (!wb88ZoomDelay) {
        int x = FTBL.GetCurrentControlInput(5);
        int y = FTBL.GetCurrentControlInput(6);
        if (x != 128 && y != 128) {
            if (wb88ZoomPercent != 100)
                Wb88CameraControl(1);
            if (wb88ZoomPercent > 89 && wb88VisibleState == 1)
                wb88VisibleState = 2;
        }
        if (wb88PreviousZoom == 1) {
            Vector3 eye;
            FTBL.camCtrlGetTargetPosition(&eye);
            if (Wb88FindHit(&eye)) {
                if (wb88Misses) {
                    Vector3 point;
                    float inverse, x;
                    FTBL.GetCharaPosition(wb88LeafNames[wb88Work.selected], -1, &point, 0x40000000);
                    x = point.x - eye.x;
                    inverse = 1.0f / (float)(6 - wb88Misses);
                    Wb88SetCameraOffset(x * inverse, (point.y - eye.y) * inverse);
                } else
                    Wb88SetCameraOffset(0, 0);
            }
        }
    }
    wb88ZoomDelay--;
    if (wb88ZoomDelay < 0)
        wb88ZoomDelay = 0;
}
void Wb88InspectLeaves(void) {
    int previous = wb88VisibleState;
    int i;
    wb88VisibleState = 0;
    for (i = 20; i--;)
        Wb88InspectLeaf(i);
    if (wb88VisibleState == 0) {
        FTBL.Loop3DSoundEffect(959);
        FTBL.Loop3DSoundEffect(961);
        wb88NoVisible = 1;
    } else if (wb88VisibleState == 1) {
        if (previous)
            wb88VisibleState = previous;
        wb88NoVisible = 0;
    }
}
void Wb88InspectLeaf(int index) {
    Vector3 position;
    float rectangle[4];
    float screen[2];
    register float factor __asm__("fr2");
    float width;
    FTBL.GetCharaPosition(wb88LeafNames[index], -1, &position, 0);
    factor = (float)wb88ZoomPercent;
    factor *= 1.4f;
    factor = 101 - factor;
    if (!(100.0f > factor))
        factor = 100.0f;
    SHENMUE_EVENT_USE(factor);
    rectangle[0] = (width = (factor /= 100) * 200) + 0;
    rectangle[1] = 639 - width;
    rectangle[2] = (factor *= 150) + 0;
    rectangle[3] = 479 - factor;
    FTBL.GetCharaPosition(wb88LeafNames[index], -1, &position, 0x40000000);
    FTBL.Vector4_ProjectToScreen(&position, screen);
    if (screen[0] < rectangle[0] || screen[0] > rectangle[1] || screen[1] < rectangle[2] || screen[1] > rectangle[3]) {
        wb88Work.leaves[index].inside = 0;
    } else {
        int inside = 1;
        SHENMUE_EVENT_OPAQUE(inside);
        if (inside) {
            wb88VisibleState = 1;
            wb88Work.leaves[index].inside = 1;
        } else
            wb88Work.leaves[index].inside = 0;
    }
}
static __inline__ void Wb88SetLeafBlur(int i, int inside) {
    FTBL.figpAssignModeFor(wb88LeafNames[i], inside);
    FTBL.figpSetFlagsBlendForBlur(wb88LeafNames[i], 10, inside);
}
void Wb88UpdateBlur(void) {
    int i;
    for (i = 20; i--;) {
        int inside = wb88Work.leaves[i].inside;
        if (inside == 1) {
            if (wb88ZoomPercent > 89 && wb88VisibleState) {
                FTBL.CheckHelpIcon(4, 0, 3);
                Wb88SetLeafBlur(i, inside);
                if (!wb88Work.leaves[i].reserved34) {
                    ((int (*)(unsigned int))FTBL.Loop3DSoundEffect)(2419);
                    wb88Work.leaves[i].reserved34 = inside;
                }
            } else {
                FTBL.figpSetFlagModesFor(wb88LeafNames[i], 2, 1);
                wb88Work.leaves[i].reserved34 = 0;
            }
        } else {
            FTBL.figpSetFlagModesFor(wb88LeafNames[i], 2, 1);
            wb88Work.leaves[i].reserved34 = 0;
        }
    }
}
void Wb88AimHand(int hit, Vector3 *position) {
    Vector3i rotation = {0, 0, 0};
    Vector3 unusedPosition, endpoint, target, origin, eye;
    float screen[2];
    int yaw;
    FTBL.camCtrlGetTargetPosition(&eye);
    FTBL.camCtrlGetNextCamPos(&origin);
    yaw = FTBL.InverseFixedAtan2(eye.x - origin.x, eye.z - origin.z);
    if (hit == 1) {
        FTBL.GetCharaPosition(wb88LeafNames[wb88Work.selected], -1, &target, 0x40000000);
        wb88Work.caughtHeight = target.y;
    } else {
        float offset = (float)(100 - Wb88CameraControl(4)) / 500.0f;
        FTBL.camCtrlGetTargetPosition(&target);
        {
            unsigned char input = FTBL.GetCurrentControlInput(5);
            target.x += -FTBL.CalculateFixedCosine(input * 128) * (offset + .12f);
            input = FTBL.GetCurrentControlInput(6);
            target.y += FTBL.CalculateFixedCosine(input * 128) * (offset + .12f);
        }
        wb88Work.caughtHeight = target.y;
    }
    FTBL.Vector4_ProjectToScreen(&target, screen);
    if ((float)yaw / 182.04445f >= 90)
        yaw = 0;
    screen[0] = (640 - screen[0]) * .0625f;
    screen[1] = (240 - screen[1]) / 7;
    rotation.y = ((int)(((screen[0] + 20) + (float)yaw / 182.04445f / 1.5f) * 8192 / 45)) & 65535;
    rotation.x = ((int)(screen[1] * 8192 / 45)) & 65535;
    FTBL.EV_AT_SetAngY_0(RUDE, 0x78000000, &rotation, 0);
    FTBL.scenApplyPosOrRotToChildId(RUDE, 152, &endpoint, 0, 2);
    FTBL.ApplyScenarioTranslationAndRotation(position, &rotation, &endpoint);
    wb88Work.delta.x = target.x - endpoint.x;
    wb88Work.delta.y = target.y - endpoint.y;
    wb88Work.delta.z = target.z - endpoint.z;
    if (wb88Work.approach) {
        position->x += wb88Work.delta.x / (float)wb88Work.approach;
        position->y += wb88Work.delta.y / (float)wb88Work.approach;
        position->z += wb88Work.delta.z / (float)wb88Work.approach;
    } else {
        position->x += wb88Work.delta.x;
        position->y += wb88Work.delta.y;
        position->z += wb88Work.delta.z;
    }
    FTBL.EV_AT_SetPos(RUDE, 0x78000000, position);
}
void Wb88StartCatch(void) {
    Vector3 eye, origin;
    int hit;
    Wb88CameraControl(0);
    FTBL.EVS_LoopCamera(1017, 0, 0);
    FTBL.EV_EnableCharacterDisplay(RUDE);
    FTBL.camCtrlGetTargetPosition(&eye);
    FTBL.camCtrlGetNextCamPos(&origin);
    hit = Wb88FindHit(&eye);
    FTBL.InverseFixedAtan2(eye.x - origin.x, eye.z - origin.z);
    if (wb88ZoomPercent >= 90 && wb88VisibleState && hit) {
        wb88Misses--;
        if (wb88Misses < 0)
            wb88Misses = 0;
        wb88Work.leaves[wb88Work.selected].state = 2;
        wb88Work.reserved600 = 1;
        wb88Work.approach = 5;
        eye.x = origin.x + .12f;
        eye.y = eye.y - .11f;
        eye.z = 234.39999f;
        FTBL.EV_AT_SetPos(RUDE, 0x78000000, &eye);
        Wb88AimHand(1, &eye);
        FTBL.HLib_SetCurrentTaskTo(Wb88CatchLoop);
        FTBL.Loop3DSoundEffect(555);
        FTBL.LoadBlurModelForCharacter_0(RUDE, 0, .6f);
        FTBL.figpAssignModeFor(RUDE, 1);
        FTBL.figpSetFlagsBlendForBlur(RUDE, 5, 2);
        FTBL.DebugLogToFileRemoved("Hit!!\n");
    } else {
        wb88Misses++;
        if (wb88Misses > 4)
            wb88Misses = 5;
        if (wb88ZoomPercent >= 55) {
            wb88Work.reserved600 = 0;
            wb88Work.caughtChain = 0;
            wb88Work.approach = 5;
            eye.x = origin.x + .12f;
            eye.y = eye.y - .11f;
            eye.z = 234.39999f;
            FTBL.EV_AT_SetPos(RUDE, 0x78000000, &eye);
            Wb88AimHand(0, &eye);
            FTBL.HLib_SetCurrentTaskTo(Wb88MissLoop);
            FTBL.Loop3DSoundEffect(962);
            FTBL.DebugLogToFileRemoved("------NG1\n");
        } else {
            Wb88StartReplay(4);
            FTBL.DebugLogToFileRemoved("------NG2\n");
        }
    }
}
int Wb88FindHit(Vector3 *point) {
    float nearest = 0;
    int count = 0;
    int i;
    Vector3 position;
    for (i = 20; i--;)
        if (wb88Work.leaves[i].inside) {
            if (!count) {
                FTBL.GetCharaPosition(wb88LeafNames[i], -1, &position, 0x40000000);
                nearest = FTBL.GetSquaredEuclideanDistance(point, &position);
                wb88Work.selected = i;
            } else {
                FTBL.GetCharaPosition(wb88LeafNames[i], -1, &position, 0x40000000);
                if (FTBL.GetSquaredEuclideanDistance(point, &position) < nearest)
                    wb88Work.selected = i;
            }
            count++;
        }
    return count;
}
void Wb88CatchLoop(void *data) {
    Vector3i rotation = {0, 0, 0};
    Vector3 position, endpoint, next;
    int count;
    wb88Work.leaves[wb88Work.selected].inside = 0;
    FTBL.GetCharaPosition(RUDE, -1, &position, 0x40000000);
    Wb88AimHand(1, &position);
    wb88Work.approach--;
    if (wb88Work.approach >= 0)
        return;
    FTBL.figpSetFlagModesFor(wb88LeafNames[wb88Work.selected], 2, 1);
    wb88Work.leaves[wb88Work.selected].state = 3;
    if (wb88LeafNames[wb88Work.selected] == SHEN_NAME4('H', 'A', 'P', 'J'))
        wb88Work.duckCaught = 1;
    FTBL.camCtrlGetTargetPosition(&position);
    if (FTBL.EV_GetShenmueFlag(163))
        count = Wb88FindHit(&position);
    else
        count = 0;
    FTBL.Loop3DSoundEffect(554);
    if (count) {
        FTBL.GetCharaPosition(RUDE, -1, &position, 0x40000000);
        FTBL.scenApplyPosOrRotToChildId(RUDE, 152, &endpoint, 0, 2);
        FTBL.ApplyScenarioTranslationAndRotation(&position, &rotation, &endpoint);
        FTBL.GetCharaPosition(wb88LeafNames[wb88Work.selected], -1, &next, 0x40000000);
        wb88Work.delta.x = next.x - endpoint.x;
        wb88Work.delta.y = next.y - endpoint.y;
        wb88Work.delta.z = next.z - endpoint.z;
        wb88Work.reserved600++;
        wb88Work.approach = 3;
        FTBL.DebugLogToFileRemoved("Hit%d!!\n", wb88Work.reserved600 + 1);
        if (wb88Work.reserved600 > 1 && ++wb88Work.caughtChain > 1 && FTBL.EV_GetShenmueFlag(1124)) {
            wb88Work.duckTokens += 2;
            EVT_AT_SetSound(1109, 60);
            FTBL.DebugLogToFileRemoved("\244\254\244\241\244\254\244\241\245\342\241\274\245\311\243\317\243\316 %d\n", wb88Work.duckTokens);
        }
    } else {
        FTBL.HLib_SetCurrentTaskTo(Wb88Replay0);
        FTBL.HLib_SetupTaskDelay(1);
    }
}
void Wb88Replay0(void *data) {
    Wb88StartReplay(0);
}
void Wb88MissLoop(void *data) {
    Vector3 position;
    FTBL.GetCharaPosition(RUDE, -1, &position, 0x40000000);
    Wb88AimHand(0, &position);
    wb88Work.approach--;
    if (wb88Work.approach < 0) {
        FTBL.HLib_SetCurrentTaskTo(Wb88Replay6);
        FTBL.HLib_SetupTaskDelay(1);
    }
}
void Wb88Replay6(void *data) {
    Wb88StartReplay(6);
}
void Wb88PreExit(void *data) {
    DateTime time;
    FTBL.GetCurrentDateTime(&time);
    if (time.hour >= 19)
        FTBL.HLib_SetCurrentTaskTo(Wb88Exit);
    else {
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        EVT_AT_KsIcon_Enqueue(65535, 152, WB88_EXIT_PRACTICE_ICON, 65535, 10800, 65535, 2, 0);
        EVT_AT_SetCam(1200, DUMMY, DUMMY, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(Wb88PreExit2);
        FTBL.HLib_SetupTaskDelay(30);
    }
}
void Wb88PreExit2(void *data) {
    if (!FTBL.GetShouldRenderIcons(2)) {
        if (FTBL.shenGetCtrlSpeakIconFlag() == 152) {
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_SetCurrentTaskTo(Wb88MainInit);
            FTBL.HLib_SetupTaskDelay(30);
        } else {
            FTBL.HLib_SetCurrentTaskTo(Wb88Exit);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.ProcessAicaCommand(0xaa0, 30);
            FTBL.HLib_SetupTaskDelay(30);
        }
    }
}
void Wb88Exit(void *data) {
    int i;
    FTBL.DebugLogToFileRemoved("EXIT come on!!\n");
    FTBL.EV_DisableCharacterDisplay(RUDE);
    FTBL.CheckHelpIcon(0, 0, 0);
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.FinishLoading();
    for (i = 20; i--;)
        FTBL.AT_SetLocalBaseChara(wb88LeafNames[i], -1);
    FTBL.AT_SetLocalBaseChara(RYO, -1);
    do {
        FTBL.EV_SetCharaControllerFlags(RYO, 1, 1);
        FTBL.EV_SetCharaControllerFlags(RYO, 2, 1);
        FTBL.EV_SetCharaControllerFlags(RYO, 3, 1);
    } while (0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(RYO, 1);
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(RYO));
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(RYO), 0, 0);
    FTBL.EV_EnableCharacterDisplay(RYO);
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(RYO));
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(RYO), 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(RYO), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(RYO), 0, 1, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf003, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 13, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 2, 0);
    FTBL.EV_FreeAuthorPak(0, "0037");
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EV_LoadAudio(FTBL.shenGetCurrentSbt(), FTBL.GetSelectedSoundSceneIndex());
    FTBL.HLib_DestroyTaskInternal(wb88Work.moveTask);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "WB88", 0, 0);
    EVT_UTL_FreeNPCChara(wb88Characters);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.HLib_SetCurrentTaskTo(Wb88Exit2);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlUtil(15, 0);
    FTBL.camCtrlSetState(0);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_SetupTaskDelay(30);
}
void Wb88Exit2(void *data) {
    FTBL.SetPlayerControlEnabled(1);
    FTBL.DebugLogToFileRemoved("EXITEXIT\n");
    EventDebugUnregister(3);
    FTBL.HLib_MarkCurrentTaskForCleanup();
}
short wb88SavedWeather __attribute__((section(".bss")));
int wb88NoVisible, wb88Misses, wb88VisibleState, wb88PreviousZoom, wb88ZoomPercent, wb88ZoomDelay;
Wb88Work wb88Work;
#endif
