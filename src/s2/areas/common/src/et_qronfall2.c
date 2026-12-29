#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
#include "s2/event_queued_dc.h"

#define FALL_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define FALL_DUMMY SHEN_NAME4('_', 'd', 'u', 'm')

void *memset(void *destination, int value, unsigned int size);

typedef struct RoomFallDirection {
    unsigned int begin, recover, fail;
    int camera, failureCamera;
    unsigned int qte;
} RoomFallDirection;
typedef struct RoomFallExit {
    Vector3 position;
    shen_name scene;
    int entry;
} RoomFallExit;
typedef struct RoomFallMap {
    shen_name map;
    RoomFallExit exits[6];
    Vector3 lookPositions[3];
} RoomFallMap;
typedef struct RoomFallState {
    HLibTask *task;
    int state;
    Vector3 intersection;
    short intersectionPitch, intersectionYaw;
    Vector3 savedPosition;
    Vector3i savedRotation, motionRotation;
    int direction, qteFrames, releaseFrames, cooldown;
    RoomFallDirection *configuration;
    shen_name exitScene;
    int exitEntry;
    Vector3 exitPosition;
    Vector3i exitRotation;
    Vector3 lookPosition;
    Vector3i lookRotation;
    short cameraRotation[4];
    Vector3 cameraEye, cameraTarget, filteredTarget;
    Vector3i targetRotation;
    RoomFallMap *map;
} RoomFallState;
typedef struct FallCameraWork {
    Vector3 startEye, startTarget, eye, target;
    int frames, totalFrames;
} FallCameraWork;
typedef struct FixLeafWork {
    shen_name character;
    int bone, frames;
} FixLeafWork;

RoomFallDirection roomDirections[] = {
    {10625, 10628, 10631, 4000, 3020, 16},
    {10635, 10630, 10631, 4010, 3020, 64},
    {10634, 10629, 10631, 4020, 3020, 4},
};
RoomFallMap roomFallMaps[] = {
    {SHEN_NAME4('Q', 'D', '0', '0'),
        {{{168.3000030517578f, 100.0f, 102.5999984741211f}, SHEN_NAME4('Q', 'D', '0', '1'), 4},
            {{175.5f, 100.0f, 102.5999984741211f}, SHEN_NAME4('Q', 'D', '0', '1'), 4},
            {{168.3000030517578f, 100.0f, 91.80000305175781f}, SHEN_NAME4('Q', 'D', '0', '1'), 4},
            {{175.5f, 0.0f, 91.80000305175781f}, SHEN_NAME4('Q', 'D', '0', '1'), 4},
            {{206.10000610351562f, 0.0f, 76.5f}, SHEN_NAME4('Q', 'D', '0', '1'), 5},
            {{206.10000610351562f, 0.0f, 84.5999984741211f}, SHEN_NAME4('Q', 'D', '0', '1'), 5}},
        {{171.89999389648438f, 100.0f, 91.80000305175781f}, {171.89999389648438f, 100.0f, 102.5999984741211f},
            {206.10000610351562f, 100.0f, 81.0f}}},
};
static RoomFallState roomFall;

void RoomFallCallback(void *data);
void FindRoomFallTargets(void);
float fabsf(float value);
float InterpolateFallCamera(float first, float last, float fraction);
void FallCameraCallback(void *parameter);
void QueueFallLookCamera(int frames);
void MoveFallLookTarget(void);
void FixLeafCallback(void *parameter);
void QueueFixLeaf(shen_name character, int bone, int frames, int delay);

void QueueRoomFallEvent(void) {
    RoomFallState *state = &roomFall;
    HLibTask *task;
    RoomFallMap *map;
    int index;
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY), (int)"FALL", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.LoadBlurModelForCharacter_0(FALL_RYO, "RYO_B.MT7", 1.0f);
    task = FTBL.HLib_EnqueueTaskWithoutParameter(RoomFallCallback, 4, 11, SHEN_NAME4('_', '_', 'k', 'f'));
    memset(state, 0, sizeof(*state));
    state->task = task;
    state->map = 0;
    for (index = 0, map = roomFallMaps; index < 1; index++, map++)
        if (map->map == g_currentMap) {
            state->map = map;
            break;
        }
    if (!state->map)
        FTBL.EventAssertNullsub(__FILE__, 247);
    state->qteFrames = 18;
    FTBL.AT_SetLocalBaseChara(FALL_DUMMY, FALL_RYO);
    EVT_AT_SetPos(FALL_DUMMY, FALL_RYO, 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(FALL_DUMMY, FALL_RYO, 0.0f, 0);
}
void RoomFallCallback(void *data) {
    Vector3 probe, point, position;
    Vector3i rotation;
    Vector3 offset;
    RoomFallState *state = &roomFall;
    int delay = 0, distant, near;
    switch (roomFall.state) {
    case 0: {
        if (!FTBL.ryoNotBusy())
            break;
        distant = 0;
        near = 0;
        FTBL.GetCharaPosition(FALL_RYO, 0xffffffff, &state->savedPosition, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(FALL_RYO, &state->savedRotation, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(FALL_RYO, &state->motionRotation, 0x42000000);
        probe = state->savedPosition;
        probe.y += 0.6f;
        FTBL.flddPushIntersectionFlag(3);
        if (FTBL.IsWithinRadiusFromVector3PolyIntersectTest(&probe, 1.2f)) {
            FTBL.TransformAgainstIntersectionResult(&state->intersection);
            FTBL.transformIntersectionResult(&state->intersectionPitch);
            FindRoomFallTargets();
            FTBL.flddToggleFlag(2);
            FTBL.flddPushIntersectionFlag(1);
            if (!FTBL.FindNearestRayIntersection(&point, &state->intersection, &probe)) {
                float dx = state->intersection.x - state->savedPosition.x, dz = state->intersection.z - state->savedPosition.z;
                if (dx * dx + dz * dz < 0.36f)
                    near = 1;
                else
                    distant = 1;
            }
        }
        if (near && state->cooldown <= 0) {
            short delta = (short)state->motionRotation.y - state->intersectionYaw;
            if (delta > 8192) {
                state->direction = 1;
                state->targetRotation.y = state->intersectionYaw + 16384;
            } else if (delta > -8192) {
                state->direction = 0;
                state->targetRotation.y = state->intersectionYaw;
            } else {
                state->direction = 2;
                state->targetRotation.y = state->intersectionYaw - 16384;
            }
            state->configuration = &roomDirections[state->direction];
            FTBL.SetPlayerControlEnabled(0);
            FTBL.SetLoadingBusy();
            FTBL.SetRefBoardParamsForCharaById(FALL_RYO, 1);
            FTBL.EV_SetCharaControllerFlags(FALL_RYO, 2, 0);
            FTBL.EV_SetCharaControllerFlags(FALL_RYO, 3, 0);
            state->state = 1;
        }
        state->cooldown--;
        if (distant) {
            Vector3i *look = &state->lookRotation;
            int *yaw = &look->y;
            short diff = state->motionRotation.y - *yaw;
            if ((unsigned short)(diff + 8191) <= 16382) {
                FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'L', 'D'));
                if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'L', 'D'))) {
                    FTBL.SetPlayerControlEnabled(0);
                    SHENMUE_EVENT_CLOBBER("r8");
                    FTBL.SetLoadingBusy();
                    FTBL.EV_SetCharaControllerFlags(FALL_RYO, 2, 0);
                    FTBL.EV_SetCharaControllerFlags(FALL_RYO, 3, 0);
                    state->state = 5;
                }
            }
        }
        break;
    }
    case 5:
        EVT_AT_SetMot(FALL_RYO, 0xf01b, 0.0f, 1.0f, 0x40000000, 0);
        state->state = 6;
        break;
    case 6:
        QueueFallLookCamera(60);
        delay = 70;
        state->state = 7;
        break;
    case 7:
        FTBL.camCtrlGetRot(state->cameraRotation);
        FTBL.camCtrlGetNextCamPos(&state->cameraEye);
        FTBL.camCtrlGetTargetPosition(&state->cameraTarget);
        FTBL.camCtrlGetTargetPosition(&state->filteredTarget);
        FTBL.camCtrlToggleSmoothing(1);
        FTBL.camCtrlSetMotionScaleFactor(1.5f);
        state->state = 8;
        break;
    case 8:
        FTBL.CheckHelpIcon(320, 0, 3);
        FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'C', 'C'));
        if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'C', 'C'))) {
            EVT_AT_SetMot(FALL_RYO, 0xf01a, 0.0f, 1.0f, 0x40000000, 0);
            FTBL.camCtrlToggleSmoothing(0);
            FTBL.camCtrlSetFovTransitionTo(0);
            FTBL.camCtrlSetState(0);
            delay = 35;
            state->state = 9;
        } else
            MoveFallLookTarget();
        break;
    case 1:
        FTBL.SetShowQteFlagForButtonType(state->configuration->qte, state->qteFrames, 0);
        switch (state->direction) {
        case 1:
            FTBL.SetQteButtonState(0x4000);
            break;
        case 0:
            FTBL.SetQteButtonState(0x2000);
            break;
        case 2:
            FTBL.SetQteButtonState(0x8000);
            break;
        }
        state->releaseFrames = 10;
        FTBL.DebugLogToFileRemoved("---- QTE frame [%d] ----\n", state->qteFrames);
        FTBL.EV_AT_SetPos(FALL_RYO, 0x78000000, &state->savedPosition);
        FTBL.EV_AT_SetAngY_0(FALL_RYO, 0x78000000, &state->targetRotation, 0);
        FTBL.AT_SetLocalBaseChara(FALL_DUMMY, 0xffffffff);
        EVT_AT_SetMot(FALL_RYO, state->configuration->begin, 0.0f, 1.0f, 0x40000000, 0);
        FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "FALL", 0, 0);
        EVT_AT_SetCam(state->configuration->camera, FALL_DUMMY, FALL_DUMMY, 0, 0, 1);
        FTBL.figpSetFlagsBlendForBlur(FALL_RYO, 5, 1);
        FTBL.figpAssignModeFor(FALL_RYO, 1);
        state->state = 2;
        break;
    case 2:
        if (state->releaseFrames <= 0)
            FTBL.SetQteButtonState(0xffff);
        state->releaseFrames--;
        if (!FTBL.GetShouldRenderIcons(3)) {
            if ((FTBL.GetCurrentQteStatus() & 0xfff) == state->configuration->qte)
                state->state = 3;
            else
                state->state = 4;
        }
        break;
    case 3:
        FTBL.SetRefBoardParamsForCharaById(FALL_RYO, 0);
        FTBL.figpAssignModeFor(FALL_RYO, 0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        if (!state->direction) {
            point = state->intersection;
            point.y = state->savedPosition.y;
            position.x = 0.0f;
            position.y = 0.0f;
            position.z = 0.9f;
            rotation.x = 0;
            rotation.y = state->intersectionYaw;
            rotation.z = 0;
            FTBL.ApplyScenarioTranslationAndRotation(&point, &rotation, &position);
        } else {
            point = state->savedPosition;
            point.y += 0.6f;
            FTBL.RaycastInWorldGrid(&position, &point, 0.65f);
            position.y -= 0.6f;
        }
        FTBL.EV_AT_SetPos(FALL_RYO, 0x78000000, &position);
        state->cooldown = 60;
        switch (state->direction) {
        case 2:
            QueueFixLeaf(FALL_RYO, 30, 60, 1);
            QueueFixLeaf(FALL_RYO, 25, 60, 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(FALL_RYO), 0);
            break;
        case 1:
            QueueFixLeaf(FALL_RYO, 30, 60, 1);
            QueueFixLeaf(FALL_RYO, 25, 60, 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(FALL_RYO), 0);
            break;
        case 0:
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(FALL_RYO), 0);
            break;
        }
        EVT_AT_SetMot(FALL_RYO, state->configuration->recover, 0.0f, 1.0f, 0x40000000, 0);
        delay = 60;
        state->state = 9;
        break;
    case 9: {
        register shen_name player __asm__("r9");
        FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(player = FALL_RYO), 1);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.FinishLoading();
        FTBL.EV_SetCharaControllerFlags(player, 2, 1);
        FTBL.EV_SetCharaControllerFlags(player, 3, 1);
        SHENMUE_EVENT_USE(&FTBL.AT_SetLocalBaseChara);
        FTBL.AT_SetLocalBaseChara(FALL_DUMMY, player);
        EVT_AT_SetPos(FALL_DUMMY, player, 0.0f, 0.0f, 0.0f, 0);
        EVT_AT_SetAngY(FALL_DUMMY, player, 0.0f, 0);
        state->state = 0;
        break;
    }
    case 4:
        FTBL.EV_FreeAuthorPak(1, "0100");
        FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(FALL_RYO), 4, 10, 1.0f);
        FTBL.SetFacialMouthExpression(FTBL.ctrlGetCharaByName(FALL_RYO), 1, 10, 1.0f);
        FTBL.figpSetFlagsBlendForBlur(FALL_RYO, 5, 1);
        FTBL.figpAssignModeFor(FALL_RYO, 1);
        FTBL.AT_SetLocalBaseChara(FALL_DUMMY, FALL_RYO);
        offset.x = 0.0f;
        offset.y = -0.6f;
        offset.z = -1.5f;
        FTBL.ApplyScenarioTranslationAndRotation(&state->intersection, &state->exitRotation, &offset);
        FTBL.EV_AT_SetPos(FALL_RYO, 0x78000000, &offset);
        FTBL.EV_AT_SetAngY_0(FALL_RYO, 0x78000000, &state->exitRotation, 0);
        FTBL.AT_SetLocalBaseChara(FALL_DUMMY, 0xffffffff);
        EVT_AT_SetMot(FALL_RYO, state->configuration->fail, 0.0f, 0.7f, 0x40000000, 0);
        FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "FALL", 0, 0);
        EVT_AT_SetCam(state->configuration->failureCamera, FALL_DUMMY, FALL_DUMMY, 0, 0, 1);
        EVT_AT_SetVoice("0100A080", delay + 20);
        delay = 60;
        EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, delay);
        delay += 60;
        state->state = 10;
        break;
    case 10:
        FTBL.EV_scenQueueLoad(g_actNumber, state->exitScene, state->exitEntry);
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
void FindRoomFallTargets(void) {
    RoomFallState *state = &roomFall;
    int index, closest;
    float distance, dx, dz, d;
    index = 0;
    distance = 3.4028234663852886e38f;
    closest = 6;
    for (; index < 6; index++) {
        dx = state->map->exits[index].position.x - state->intersection.x;
        dz = state->map->exits[index].position.z - state->intersection.z;
        d = dx * dx + dz * dz;
        if (d < distance) {
            distance = d;
            closest = index;
        }
    }
    state->exitPosition = state->map->exits[closest].position;
    dx = state->exitPosition.x - state->savedPosition.x;
    dz = state->exitPosition.z - state->savedPosition.z;
    state->exitRotation.x = 0;
    state->exitRotation.y = FTBL.InverseFixedAtan2(dx, dz);
    state->exitRotation.z = 0;
    state->exitScene = state->map->exits[closest].scene;
    state->exitEntry = state->map->exits[closest].entry;
    index = 0;
    distance = 3.4028234663852886e38f;
    closest = 3;
    for (; index < 6; index++) {
        dx = state->map->lookPositions[index].x - state->intersection.x;
        dz = state->map->lookPositions[index].z - state->intersection.z;
        d = dx * dx + dz * dz;
        if (d < distance) {
            distance = d;
            closest = index;
        }
    }
    state->lookPosition = state->map->lookPositions[closest];
    dx = state->lookPosition.x - state->savedPosition.x;
    dz = state->lookPosition.z - state->savedPosition.z;
    state->lookRotation.x = 0;
    state->lookRotation.y = FTBL.InverseFixedAtan2(dx, dz);
    state->lookRotation.z = 0;
}
float InterpolateFallCamera(float first, float last, float fraction) {
    float s, d;
    fraction = (fraction < 0.0f ? 0.0f : fraction) < 1.0f ? (fraction < 0.0f ? 0.0f : fraction) : 1.0f;
    s = fraction * 3.0f * fraction - (fraction + fraction) * fraction * fraction;
    d = last - first;
    if (fabsf(d) < 1.1920928955078125e-7f)
        return first;
    return s * d + first;
}
void FallCameraCallback(void *parameter) {
    FallCameraWork *work = parameter;
    Vector3 eye, target;
    if (work->frames > 0) {
        float fraction = (float)(work->totalFrames - work->frames) / (float)work->totalFrames;
        eye.x = InterpolateFallCamera(work->startEye.x, work->eye.x, fraction);
        eye.y = InterpolateFallCamera(work->startEye.y, work->eye.y, fraction);
        eye.z = InterpolateFallCamera(work->startEye.z, work->eye.z, fraction);
        target.x = InterpolateFallCamera(work->startTarget.x, work->target.x, fraction);
        target.y = InterpolateFallCamera(work->startTarget.y, work->target.y, fraction);
        target.z = InterpolateFallCamera(work->startTarget.z, work->target.z, fraction);
        FTBL.camCtrlSetNextPosition(&eye);
        FTBL.camCtrlSetTargetPosition(&target);
        work->frames--;
    } else {
        FTBL.camCtrlSetNextPosition(&work->eye);
        FTBL.camCtrlSetTargetPosition(&work->target);
        FTBL.HLib_DestroyCurrentTask();
    }
}
void QueueFallLookCamera(int frames) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(FallCameraCallback, 4, 11, sizeof(FallCameraWork), TASK_EVNT);
    FallCameraWork *work = FTBL.HLib_GetTaskParameter(task);
    Vector3 position;
    Vector3i rotation;
    work->frames = frames;
    work->totalFrames = frames;
    FTBL.GetCharaPosition(FALL_RYO, 5, &position, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(FALL_RYO, &rotation, 0x42000000);
    work->eye.x = 0.0f;
    work->eye.y = -0.3f;
    work->eye.z = -2.0f;
    FTBL.ApplyScenarioTranslationAndRotation(&position, &rotation, &work->eye);
    work->target.x = 0.0f;
    work->target.y = -30.0f;
    work->target.z = -15.0f;
    FTBL.ApplyScenarioTranslationAndRotation(&position, &rotation, &work->target);
    FTBL.camCtrlGetNextCamPos(&work->startEye);
    FTBL.camCtrlGetTargetPosition(&work->startTarget);
    FTBL.camCtrlSetState(9);
}
void MoveFallLookTarget(void) {
    RoomFallState *state = &roomFall;
    Vector3 target, offset;
    short x, y;
    float perspective = (float)FTBL.camCtrlGetPerspective() / 182.04444885253906f;
    if ((FTBL.GetCurrentControlInput(4) & 0x40) && perspective < 90.0f)
        perspective += 2.0f;
    else if ((FTBL.GetCurrentControlInput(3) & 0x80) && perspective > 20.0f)
        perspective -= 2.0f;
    FTBL.camCtrlSetPerspective((short)(perspective * 8192.0f / 45.0f));
    x = FTBL.GetCurrentControlInput(5) - 128;
    y = 128 - FTBL.GetCurrentControlInput(6);
    x = (x < -127 ? -127 : x) > 126 ? 127 : (x < -127 ? -127 : x);
    y = (y < -127 ? -127 : y) > 126 ? 127 : (y < -127 ? -127 : y);
    x = x * (y + 127) / 127;
    offset.x = ((float)x * 0.1f < -10.0f ? -10.0f : (float)x * 0.1f) < 15.0f ? ((float)x * 0.1f < -10.0f ? -10.0f : (float)x * 0.1f) : 15.0f;
    offset.y = ((float)y * 0.1f < -10.0f ? -10.0f : (float)y * 0.1f) < 15.0f ? ((float)y * 0.1f < -10.0f ? -10.0f : (float)y * 0.1f) : 15.0f;
    offset.z = 0.0f;
    FTBL.matrix_stack_Matrix4x4_Push(0);
    FTBL.matrix_stack_UnitCurrentMatrix();
    FTBL.matrix_stack_TranslateVector(&state->cameraTarget);
    FTBL.Matrix4x4_RotateAroundY_Wrapper(state->cameraRotation[1]);
    FTBL.Matrix4x4_RotateAroundX_Wrapper(state->cameraRotation[0]);
    FTBL.matrix_stack_TranslateVector(&offset);
    FTBL.Matrix4x4_GetTranslationRow(&target);
    FTBL.PopCurrentMatrix(1);
    target.x = (target.x - state->filteredTarget.x) * 0.1f + state->filteredTarget.x;
    target.y = (target.y - state->filteredTarget.y) * 0.1f + state->filteredTarget.y;
    target.z = (target.z - state->filteredTarget.z) * 0.1f + state->filteredTarget.z;
    state->filteredTarget.x = target.x;
    state->filteredTarget.y = target.y;
    state->filteredTarget.z = target.z;
    FTBL.camCtrlSetTargetPosition(&target);
}
void FixLeafCallback(void *parameter) {
    FixLeafWork *work = parameter;
    if (work->frames <= 0)
        FTBL.HLib_DestroyCurrentTask();
    else {
        FTBL.GetParentBoneWrapper(FTBL.scenFindMotionwork(work->character), work->bone | 0x40000000);
        --work->frames;
    }
}
void QueueFixLeaf(shen_name character, int bone, int frames, int delay) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(FixLeafCallback, 4, 11, 12, TASK_EVNT);
    FixLeafWork *work = FTBL.HLib_GetTaskParameter(task);
    work->character = character;
    work->bone = bone;
    work->frames = frames;
    if (delay)
        FTBL.HLib_SetupTimedTask(task, delay);
    else
        FTBL.GetParentBoneWrapper(FTBL.scenFindMotionwork(work->character), work->bone | 0x40000000);
}
#endif
