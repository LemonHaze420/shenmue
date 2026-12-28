#if defined(SHENMUE_EVENT_OVERLAY)

#include "s2/areas/common/et_street_watch.h"
#include "s2/areas/area_0059.hpp"

static struct {
    SleepTriggerBox box;
    unsigned short facingAngle;
} abSleep = {
    {{116.85f, 93.79f, 546.36f}, {122.18f, 93.79f, 546.36f, 116.85f, 95.24f, 550.42f}, {122.18f, 95.24f, 550.42f}, {121.56f, 94.89f, 548.7f}, 0}, 0xc000};
static char shipPackage[] = "SHIP";
static shen_name shipActors[] = {AREA_0059_WON, 0};
static shen_name wonActors[] = {AREA_0059_WON, 0};
void SleepRunCallback(void *taskData);
void SleepAdmissionCallback(void *taskData);
void WonSleepCallback(void *taskData);
void WonLoopCallback(void *taskData);
void InitializeSleep(void);
void TrySleep(void);
void SleepPackageCallback(void);
void SleepExit(void);
void SleepAuthorCallback(void);
void SleepAfterAuthorCallback(void);
void WakeAuthorCallback(void);
void WakeAfterAuthorCallback(void);
void SleepCompleteCallback(void);
void WonAuthorCallback(void);
void WonAfterAuthorCallback(void);

void InitializeSleep(void) {
}

void TrySleep(void) {
    if (shenTrySleepTrigger(&abSleep.box))
        QueueInitialSleep(0);
}

void SleepRunCallback(void *taskData) {
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    if (FTBL.EV_GetShenmueFlag(122))
        FTBL.HLib_SetCurrentTaskTo(WonSleepCallback);
    else
        QueueSleepCallback(SleepPackageCallback, SleepExit, 504, 2);
}

void SleepAdmissionCallback(void *taskData) {
    FTBL.DebugLogToFileRemoved("-NPCWait-\n");
    if (FTBL.GetNpcNewLoadState())
        FTBL.HLib_SetCurrentTaskTo(SleepRunCallback);
}

void QueueInitialSleep(int flags) {
    DisableSleepControl();
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(STREET_FIGHT_RYO), 0xf002, 0);
    if (flags & 8) {
        FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(SleepAdmissionCallback, 4, 11, TASK_EVNT), 10);
    } else
        FTBL.HLib_EnqueueTaskWithoutParameter(SleepRunCallback, 4, 11, SLEEP_EVENT_TASK);
}

void SleepPackageCallback(void) {
    QueueSleepPackageActors(shipPackage, shipActors, SleepAuthorCallback);
}

void SleepAuthorCallback(void) {
    shen_name authors[] = {SHEN_NAME4('S', 'L', 'P', '0'), SHEN_NAME4('S', 'L', 'P', '1'), SHEN_NAME4('S', 'L', 'P', '2')};
    FTBL.EV_FreeAuthorPak(1, "0055");
    FTBL.EV_LoadCutsceneFromCurrentScene("0055A010");
    FTBL.EV_LoadAudio("0055A010", 0);
    FTBL.EV_spmBeginSampleExecute(0);
    QueueRandomSleepAuthor(authors, 3, SleepAfterAuthorCallback, 0x80);
}

void SleepAfterAuthorCallback(void) {
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.ReinitializeLights(1);
    FTBL.SetLightFlagForIndex(0, 2);
    FTBL.SetLightEntryIndex(0, 1);
    FTBL.SetObjectFlagByIndex(11, 0);
    FTBL.SetObjectFlagByIndex(10, 1);
    ((void (*)(SleepContinuation, unsigned int))SelectBadEndingState)(WakeAuthorCallback, 4);
}

void WakeAuthorCallback(void) {
    shen_name authors[] = {SHEN_NAME4('W', 'U', 'P', '0'), SHEN_NAME4('W', 'U', 'P', '1'), SHEN_NAME4('W', 'U', 'P', '2')};
    QueueRandomSleepAuthor(authors, 3, WakeAfterAuthorCallback, 0);
}

void WakeAfterAuthorCallback(void) {
    Vector3 pos = {120.0f, 94.3f, 550.7f};
    Vector3i rot = {0, 43691, 0};
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.EV_SetCharaControllerFlags(STREET_FIGHT_RYO, 1, 1);
    FTBL.EV_SetCharaControllerFlags(STREET_FIGHT_RYO, 2, 1);
    FTBL.EV_SetCharaControllerFlags(STREET_FIGHT_RYO, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(STREET_FIGHT_RYO), 71, 0, 0);
    FTBL.EV_AT_SetPos(STREET_FIGHT_RYO, 0x38000000, &pos);
    FTBL.EV_AT_SetAngY_0(STREET_FIGHT_RYO, 0x38000000, &rot, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(STREET_FIGHT_RYO), 0xf002, 0);
    QueueSleepMemo(SleepCompleteCallback, 1);
}

void SleepCompleteCallback(void) {
    AreaCleanup(0);
    FTBL.EV_FreeAuthorPak(0, "0055");
    FreeSleepPackageActors();
    EnableSleepControl();
    FTBL.EV_LoadCutsceneFromCurrentScene("AB00");
    FTBL.EV_LoadAudio("AB00_000", 0);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.DebugLogToFileRemoved("SleepEvent_Exit2\n");
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.HLib_DestroyCurrentTask();
}

void SleepExit(void) {
    EnableSleepControl();
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.DebugLogToFileRemoved("SleepEvent_Exit\n");
    FTBL.HLib_DestroyCurrentTask();
}

void WonSleepCallback(void *taskData) {
    FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
    FTBL.spmFadeOut(0);
    FTBL.EV_FreeAuthorPak(1, "0143");
    QueueSleepPackageActors("0143", wonActors, WonAuthorCallback);
}

void WonLoopCallback(void *taskData) {
    switch (FTBL.EV_authSceneCtrl(-6)) {
    case 570:
        FTBL.SetChildObjectFlagByIndex(FTBL.ctrlGetCharaByName(STREET_FIGHT_RYO), 4);
        break;
    case 802:
        FTBL.SetChildObjectFlagByIndex(FTBL.ctrlGetCharaByName(STREET_FIGHT_RYO), 0);
        break;
    }
    if (!FTBL.EV_authSceneCtrl(-1))
        FTBL.HLib_DestroyCurrentTask();
}

void WonAuthorCallback(void) {
    shen_name authors[] = {SHEN_NAME4('0', '0', '0', '0')};
    FTBL.EV_LoadCutsceneFromCurrentScene("0143A000");
    FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(WonLoopCallback, 4, 11, SLEEP_EVENT_TASK), 40);
    QueueRandomSleepAuthor(authors, 1, WonAfterAuthorCallback, 0xc0);
}

void WonAfterAuthorCallback(void) {
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(STREET_FIGHT_RYO), 0xf002, 0);
    FreeSleepPackageActors();
    FTBL.spmFadeOut(0);
    FTBL.EV_FreeAuthorPak(0, "0143");
    FTBL.EV_stepSetFlags(122, 0);
    FTBL.HLib_SetupTaskDelay(30);
    FTBL.HLib_SetCurrentTaskTo((void (*)(void *))SleepPackageCallback);
}

#endif
