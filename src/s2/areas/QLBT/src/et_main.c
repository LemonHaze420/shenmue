#if defined(SHENMUE_EVENT_OVERLAY)

#include "s2/areas/common/et_street_watch.h"
void MainCallback(void *data);
void AreaCleanup(int night);
void LoadAreaSceneSound(int night);
void AreaBusyNoop(void);
int IsBattleMotionAvailable(void);
void StartInitialAuthor(void);
void AuthorAdmissionCallback(void *data);
void AuthorBeginCallback(void *data);
void AuthorWaitCallback(void *data);
void AuthorCompleteCallback(void *data);
void SetupLights(void);
void TrackLights(void);
void ComputeLightAngles(const Vector3 *direction, Vector3i *rotation);
void ResetLights(void);
void LoadLostActors(StreetWatchWork *work);
void UnloadLostActors(StreetWatchWork *work);
void LostSyunenCallback(void *data);
static HLibTask *qlbtWatchTask;
static StreetWatchWork *qlbtWatchWork;
static int qlbtAuthorBusy;
void AreaMain(unsigned int parameters) {
    FTBL.SetMapControlStatusFlag(0, 0);
    FTBL.EV_SetWeatherInstruction(15, 0);
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.EV_SetWeatherInstruction(0x1800, 0);
    FTBL.UpdateWeatherForMinute(1, 0, 0, 0);
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    SetupLights();
    FTBL.EV_LoadAudio("QLBT_000", 0);
    FTBL.SetIsSkySetup(0);
    FTBL.SetNewNpcBatchCountOverride(2, 5);
    qlbtWatchTask = QueueStreetWatch(parameters);
    qlbtWatchWork = (StreetWatchWork *)FTBL.HLib_GetTaskParameter(qlbtWatchTask);
    if (g_entryPoint == 99)
        StartInitialAuthor();
    FTBL.HLib_EnqueueTaskWithoutParameter(MainCallback, 4, 11, TASK_EVNT);
}
void AreaCleanup(int night) {
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(STREET_FIGHT_RYO), 1);
    if (night) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.AssignLightProgram(0);
        FTBL.SetDefaultVSByIndex(1);
        FTBL.CheckIsArgEquZero(1, 1);
    } else {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.AssignLightProgram(0);
        FTBL.SetDefaultVSByIndex(1);
        FTBL.CheckIsArgEquZero(1, 1);
    }
    LoadAreaSceneSound(night);
}
void LoadAreaSceneSound(int night) {
}
void MainCallback(void *data) {
    if (FTBL.ryoNotBusy())
        AreaBusyNoop();
    if (qlbtWatchWork->state < 25 || !streetWatchRestart)
        TrackLights();
    if (IsBattleMotionAvailable() && FTBL.vfmDispatchControl(6, 0, 0, -1) != 5 && FTBL.shenGetMinutesUntilNextFrameMinute()) {
        if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'L', 'D')))
            FTBL.vfmDispatchControl(5, WATCH_FIGHTER, 0, 1);
        else
            FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'L', 'D'));
    }
}
void AreaBusyNoop(void) {
}
int IsBattleMotionAvailable(void) {
    Vector3 first, second, position;
    Vector3i rotation;
    register int heading __asm__("r13");
    first.x = 240.0f;
    first.z = 90.0f;
    second.x = 230.0f;
    second.z = 85.5f;
    heading = 21299;
    FTBL.GetCharaPosition(STREET_FIGHT_RYO, STREET_FIGHT_INVALID, &position, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(STREET_FIGHT_RYO, &rotation, 0x40000000);
    if (!FTBL.EV_GetPlayerFlag(11, 531) && FTBL.TestCharaPositionWithinRange(STREET_FIGHT_RYO, &first, &second, 0) && position.y > 139.0f &&
        rotation.y > heading - 10922) {
        int upper = 10922;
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
        qlbtAuthorBusy = 1;
        streetWatchSelection.area = SHEN_NAME4('S', 'F', 'S', 'R');
        streetWatchSelection.scene = blocked;
        streetWatchSelection.subScene = 99;
        StartStreetWatchFight(&streetWatchSelection, &qlbtAuthorBusy);
        FTBL.HLib_SetCurrentTaskTo(AuthorWaitCallback);
    }
}
void AuthorWaitCallback(void *data) {
    if (!qlbtAuthorBusy) {
        RestartStreetWatch();
        FTBL.HLib_SetCurrentTaskTo(AuthorCompleteCallback);
    }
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
