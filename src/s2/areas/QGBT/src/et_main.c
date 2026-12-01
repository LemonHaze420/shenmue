#if defined(SHENMUE_EVENT_OVERLAY)

#include "s2/areas/common/et_street_watch.h"
static Vector3 preAuthorPosition = {339.0400085449219f, 82.27999877929688f, 120.70999908447266f};
static int preAuthorAdmitted;
static StreetFightStartParameters preAuthor;
static int preAuthorBusy;
unsigned int qgbtStartParameters;
HLibTask *qgbtWatchTask;
void AreaCleanup(int night);
void LoadAreaSceneSound(int night);
void MainCallback(void *data);
void TryPreAuthor(void);
void CheckPreAuthor(void);
void PreAuthorCallback(void *data);
void AreaMain(unsigned int parameters) {
    qgbtStartParameters = parameters;
    preAuthorAdmitted = 0;
    FTBL.HLib_EnqueueTaskWithoutParameter(MainCallback, 4, 11, TASK_EVNT);
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    qgbtWatchTask = QueueStreetWatch(parameters);
}
void AreaCleanup(int night) {
    if (night) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(STREET_FIGHT_RYO), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(WATCH_FIGHTER), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(WATCH_PARTNER), 1);
    } else {
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
    }
    LoadAreaSceneSound(night);
}
void LoadAreaSceneSound(int night) {
}
void MainCallback(void *data) {
    if (FTBL.ryoNotBusy())
        TryPreAuthor();
}
void TryPreAuthor(void) {
    CheckPreAuthor();
}
void CheckPreAuthor(void) {
    if (!preAuthorAdmitted && FTBL.EV_GetShenmueFlag(294) && !FTBL.EV_GetPlayerFlag(11, 2220)) {
        Vector3 position;
        FTBL.GetCharaPosition(STREET_FIGHT_RYO, STREET_FIGHT_INVALID, &position, 0);
        if (FTBL.GetSquaredDistanceXZ(&preAuthorPosition, &position) < 9.0f) {
            HLibTask *task;
            FTBL.SetPlayerControlEnabled(0);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.spmFadeOut(0);
            preAuthorBusy = 1;
            preAuthorAdmitted = 1;
            FTBL.EV_SetPlayerFlag(12, 1234, 1);
            FTBL.EV_SetPlayerFlag(12, 2220, 1);
            task = FTBL.HLib_EnqueueTaskWithoutParameter(PreAuthorCallback, 5, 11, TASK_EVNT);
            FTBL.HLib_SetupTimedTask(task, 30);
        }
    }
}
void PreAuthorCallback(void *data) {
    int blocked = FTBL.EV_GetPlayerFlag(11, 1234);
    if (!blocked) {
        preAuthor.area = SHEN_NAME4('S', 'F', 'W', 'F');
        preAuthor.scene = blocked;
        preAuthor.subScene = 99;
        StartStreetWatchFight(&preAuthor, &preAuthorBusy);
        FTBL.HLib_DestroyCurrentTask();
    }
}

#endif
