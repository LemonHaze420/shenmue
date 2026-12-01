#if defined(SHENMUE_EVENT_OVERLAY)

#include "s2/areas/common/et_street_watch.h"
#include "s2/areas/area_elevator.hpp"
typedef struct QronFloorProp {
    shen_name name;
    unsigned int floorMasks[4];
    int aboveEnabled, currentEnabled, belowEnabled;
    void *node;
} QronFloorProp;
typedef struct QronFloorDescriptor {
    void (*callback)(Vector3 *, unsigned int);
    QronFloorProp *props;
} QronFloorDescriptor;
void MainCallback(void *data);
void SetFloorProp(shen_name character, int enabled);
void FloorChanged(Vector3 *position, unsigned int floor);
void AreaCleanup(int night);
int IsBattleMotionAvailable(void);
void StartInitialAuthor(void);
void AuthorAdmissionCallback(void *data);
void AuthorBeginCallback(void *data);
void AuthorWaitCallback(void *data);
void AuthorCompleteCallback(void *data);
static QronFloorProp floorProps[] = {{SHEN_NAME4('F', '0', '0', '1'), {0, 0, 0, 0}, 0, 0, 0, 0}, {SHEN_NAME4('F', '0', '0', '4'), {32768, 8, 0, 0}, 0, 0, 0, 0},
    {SHEN_NAME4('F', '0', '0', '5'), {4096, 1, 0, 0}, 0, 0, 0, 0}, {SHEN_NAME4('F', '0', '0', '6'), {0, 0, 0, 0}, 0, 0, 0, 0}, {0, {0, 0, 0, 0}, 0, 0, 0, 0}};
static QronFloorDescriptor floorDescriptor = {FloorChanged, floorProps};
static int authorBusy;
void AreaMain(unsigned int parameters) {
    FTBL.SetMapControlStatusFlag(0, 0);
    ElevatorStuff();
    FTBL.SetObjectFlagByIndex(0, 0);
    FTBL.SetObjectFlagByIndex(1, 0);
    FTBL.SetObjectFlagByIndex(2, 0);
    FTBL.AttachMapLightingPlacement(1, 0);
    FTBL.AttachMapLightingPlacement(2, 5);
    FTBL.AttachMapLightingPlacement(2, 10);
    FTBL.AttachMapLightingPlacement(0, 15);
    FTBL.qronSetFloorDescriptor(&floorDescriptor);
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    FTBL.SetPlayerControlEnabled(0);
    QueueStreetWatch(parameters);
    if (g_entryPoint == 99)
        StartInitialAuthor();
    FTBL.HLib_EnqueueTaskWithoutParameter(MainCallback, 4, 11, SHEN_NAME4('m', 'a', 'i', 'n'));
    FTBL.SetPlayerControlEnabled(1);
}
void MainCallback(void *data) {
    if (IsBattleMotionAvailable() && FTBL.vfmDispatchControl(6, 0, 0, -1) != 5 && FTBL.shenGetMinutesUntilNextFrameMinute()) {
        if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'L', 'D')))
            FTBL.vfmDispatchControl(5, WATCH_FIGHTER, 0, 1);
        else
            FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'L', 'D'));
    }
}
void SetFloorProp(shen_name character, int enabled) {
    FTBL.ToggleFlagOnFieldEntity(character, enabled);
    if ((char)character == 'R') {
        FTBL.SetDoorSubjectEnabled(character, enabled);
        if ((char)(character >> 8) == '5')
            FTBL.SetElevatorDisplayMode(character, 0, enabled);
    } else
        FTBL.SetDisplayFlagForProp(character, enabled);
}
void FloorChanged(Vector3 *position, unsigned int floor) {
    UpdateAreaElevatorBindings(position, (int)floor);
    if ((int)floor < 1)
        SetFloorProp(SHEN_NAME4('F', '0', '0', '2'), 1);
    else
        SetFloorProp(SHEN_NAME4('F', '0', '0', '2'), 0);
    if ((int)floor > 1)
        SetFloorProp(SHEN_NAME4('F', '0', '0', '7'), 1);
    else
        SetFloorProp(SHEN_NAME4('F', '0', '0', '7'), 0);
    if (floor < 5) {
        SetFloorProp(SHEN_NAME4('F', '0', '0', '3'), 0);
        SetFloorProp(SHEN_NAME4('R', '5', '9', '5'), 1);
    } else {
        SetFloorProp(SHEN_NAME4('F', '0', '0', '3'), 1);
        SetFloorProp(SHEN_NAME4('R', '5', '9', '5'), 0);
    }
}
void AreaCleanup(int night) {
    Vector3 position = {0, 0, 0};
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(STREET_FIGHT_RYO), 1);
    FTBL.EV_SetWeatherInstruction(15, 0);
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.EV_SetWeatherInstruction(0x1800, 0);
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.SetLightRootPosition(&position);
    FTBL.AssignLightProgram(0);
    position.y = FTBL.GetQronTemporaryFloorHeight() - 100.0f;
    FTBL.SetLightRootPosition(&position);
    FTBL.AssignLightProgram(1);
    FTBL.AssignLightProgram(2);
    FTBL.SetupLightConfig();
    FTBL.CheckIsArgEquZero(1, 1);
    FTBL.SetAreaFogParams();
}
int IsBattleMotionAvailable(void) {
    Vector3 first, second, position;
    Vector3i rotation;
    register int heading __asm__("r13");
    first.x = 273.0f;
    first.z = 235.0f;
    second.x = 271.0f;
    second.z = 230.0f;
    heading = 19478;
    FTBL.GetCharaPosition(STREET_FIGHT_RYO, STREET_FIGHT_INVALID, &position, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(STREET_FIGHT_RYO, &rotation, 0x40000000);
    if (FTBL.TestCharaPositionWithinRange(STREET_FIGHT_RYO, &first, &second, 0) && FTBL.GetQronNextStream() == 0 && rotation.y > heading - 12743) {
        int upper = 12743;
        upper += heading;
        if (rotation.y < upper)
            return 1;
    }
    return 0;
}
void StartInitialAuthor(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetFightModeFlags((unsigned short)(FTBL.GetFightModeFlags() | 1));
    FTBL.SetFightModeFlags((unsigned short)(FTBL.GetFightModeFlags() | 2));
    FTBL.HLib_EnqueueTaskWithoutParameter(AuthorAdmissionCallback, 5, 11, TASK_EVNT);
}
void AuthorAdmissionCallback(void *data) {
    if (!FTBL.EV_GetPlayerFlag(11, 1233)) {
        FTBL.EV_SetPlayerFlag(12, 1234, 1);
        FTBL.HLib_SetCurrentTaskTo(AuthorBeginCallback);
    }
}
void AuthorBeginCallback(void *data) {
    int blocked = FTBL.EV_GetPlayerFlag(11, 1234);
    if (!blocked) {
        authorBusy = 1;
        streetWatchSelection.area = SHEN_NAME4('S', 'F', 'J', 'F');
        streetWatchSelection.scene = blocked;
        streetWatchSelection.subScene = 99;
        StartStreetWatchFight(&streetWatchSelection, &authorBusy);
        FTBL.HLib_SetCurrentTaskTo(AuthorWaitCallback);
    }
}
void AuthorWaitCallback(void *data) {
    if (!authorBusy)
        FTBL.HLib_SetCurrentTaskTo(AuthorCompleteCallback);
}
void AuthorCompleteCallback(void *data) {
    if (!FTBL.EV_GetPlayerFlag(11, 1233)) {
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.HLib_DestroyCurrentTask();
    }
}

#endif
