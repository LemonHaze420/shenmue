#if defined(SHENMUE_EVENT_OVERLAY)

#include "s2/areas/common/et_street_watch.h"
static int preAuthorAdmitted;
static int reservedState;
static StreetFightStartParameters preAuthor;
static int preAuthorBusy;
unsigned int qkbtStartParameters;
HLibTask *qkbtWatchTask;
void AreaCleanup(int night);
void LoadAreaSceneSound(int night);
void MainCallback(void *data);
void AreaBusyNoop(void);
void QueuePreAuthor(void);
void PreAuthorCallback(void *data);
void UpdateBattleMotion(void);
int IsBattleMotionAvailable(void);
void AreaMain(unsigned int parameters) {
    qkbtStartParameters = parameters;
    preAuthorAdmitted = 0;
    FTBL.SetIsSkySetup(0);
    FTBL.SetMapControlStatusFlag(0, 0);
    FTBL.EV_SetWeatherInstruction(15, 0);
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.EV_SetWeatherInstruction(0x1800, 0);
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    FTBL.shenSetTimeSimulationTo(0);
    FTBL.SetRenderClockAndCompassTo(1);
    FTBL.SmokeTextureParticles();
    FTBL.EV_SetCharaControllerFlags(STREET_FIGHT_RYO, 2, 1);
    FTBL.HLib_EnqueueTaskWithoutParameter(MainCallback, 4, 11, TASK_EVNT);
    if (!parameters) {
        FTBL.SetFightModeFlags((unsigned short)(FTBL.GetFightModeFlags() | 1));
        FTBL.SetFightModeFlags((unsigned short)(FTBL.GetFightModeFlags() | 2));
        FTBL.SetFightModeFlags((unsigned short)(FTBL.GetFightModeFlags() | 4));
    }
    qkbtWatchTask = QueueStreetWatch(parameters);
    reservedState = 0;
}
void AreaCleanup(int night) {
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.PushGlobalLightingProgram();
    FTBL.CheckIsArgEquZero(1, 1);
    LoadAreaSceneSound(night);
}
void LoadAreaSceneSound(int night) {
}
void MainCallback(void *data) {
    if (FTBL.ryoNotBusy())
        AreaBusyNoop();
    UpdateBattleMotion();
    QueuePreAuthor();
}
void AreaBusyNoop(void) {
}
void QueuePreAuthor(void) {
    if (!preAuthorAdmitted && !FTBL.EV_GetPlayerFlag(11, 1233) && !qkbtStartParameters) {
        HLibTask *task;
        FTBL.SetPlayerControlEnabled(0);
        preAuthorBusy = 1;
        preAuthorAdmitted = 1;
        FTBL.EV_SetPlayerFlag(12, 1234, 1);
        task = FTBL.HLib_EnqueueTaskWithoutParameter(PreAuthorCallback, 5, 11, TASK_EVNT);
        FTBL.HLib_SetupTimedTask(task, 30);
    }
}
void PreAuthorCallback(void *data) {
    int blocked = FTBL.EV_GetPlayerFlag(11, 1234);
    if (!blocked) {
        preAuthor.area = SHEN_NAME4('S', 'F', 'L', 'U');
        preAuthor.scene = blocked;
        preAuthor.subScene = 99;
        StartStreetWatchFight(&preAuthor, &preAuthorBusy);
        FTBL.HLib_DestroyCurrentTask();
    }
}
void UpdateBattleMotion(void) {
    if (IsBattleMotionAvailable() && FTBL.vfmDispatchControl(6, 0, 0, -1) != 5 && FTBL.shenGetMinutesUntilNextFrameMinute()) {
        if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'L', 'D')))
            FTBL.vfmDispatchControl(5, WATCH_FIGHTER, 0, 1);
        else
            FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'L', 'D'));
    }
}
int IsBattleMotionAvailable(void) {
    Vector3 first, second, position;
    Vector3i rotation;
    register int heading __asm__("r13");
    first.x = 244.0f;
    first.z = 123.5f;
    second.x = 244.75f;
    second.z = 132.0f;
    heading = 0x4000;
    FTBL.GetCharaPosition(STREET_FIGHT_RYO, STREET_FIGHT_INVALID, &position, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(STREET_FIGHT_RYO, &rotation, 0x40000000);
    if (FTBL.TestCharaPositionWithinRange(STREET_FIGHT_RYO, &first, &second, 0) && position.y > 89.0f && rotation.y > heading - 10922) {
        int upper = 10922;
        upper += heading;
        if (rotation.y < upper)
            return 1;
    }
    return 0;
}

#endif
