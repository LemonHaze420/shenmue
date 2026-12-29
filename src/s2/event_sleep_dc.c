#include "s2/event_sleep_dc.h"
#include "s2/event_queued_dc.h"

#define SLEEP_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define SLEEP_BUTTON SHEN_NAME4('B', 'T', 'S', 'P')
#define SLEEP_IS_CHARACTER(name) (((name)&0xff000000U) == 0x5f000000U)
#if SHENMUE_EVENT_SLEEP_REVISION >= 3
#define SLEEP_ACTOR_PENDING(i) (SLEEP_IS_CHARACTER(sleepEventData.actors[i]) && (sleepEventData.pendingResources & 2 << (i)))
#else
#define SLEEP_ACTOR_PENDING(i) (sleepEventData.pendingResources & 2 << (i))
#endif

const int sleepEventReserved = 0;
#if SHENMUE_EVENT_SLEEP_REVISION < 0
SleepEventData sleepEventData;
#else
SleepEventData sleepEventData = {{0}};
#endif

#if SHENMUE_EVENT_SLEEP_REVISION >= 0
void SleepCopyString(char *destination, const char *source)
{
    if (source)
        while (*source)
            *destination++ = *source++;
    *destination = 0;
}
#endif

#if SHENMUE_EVENT_SLEEP_REVISION >= 0
void SleepCopyNames(shen_name *destination, const shen_name *source)
{
    if (source)
        while (*source)
            *destination++ = *source++;
    *destination = 0;
}
#endif

void AdvanceSleepToMorning(void)
{
    EventDateTime time;
    FTBL.GetCurrentDateTime((DateTime *)&time);
    if (time.hour > 7)
        time.day++;
    time.hour = 8;
    time.minute = 0;
#if SHENMUE_EVENT_SLEEP_REVISION >= 2
    time.second = 0;
#endif
    FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
    FTBL.EV_stepSetFlags(100, 0);
    FTBL.EV_stepSetFlags(303, 0);
#if SHENMUE_EVENT_SLEEP_REVISION > 0
    if (FTBL.EV_GetShenmueFlag(1072)) {
        time.hour = 7;
        time.minute = 45;
#if SHENMUE_EVENT_SLEEP_REVISION >= 2
        time.second = 0;
#endif
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
    }
#endif
#if SHENMUE_EVENT_SLEEP_REVISION >= 0
    FTBL.EV_setHoldStatesFlags(2);
#endif
}

#if SHENMUE_EVENT_SLEEP_REVISION < 0
void QueueSleepCallback(SleepContinuation accepted, SleepContinuation cancelled)
{
    EventDateTime time;
    sleepEventData.continuation = accepted;
    sleepEventData.cancelled = cancelled;
    FTBL.SetRenderClockAndCompassTo(1);
    FTBL.GetCurrentDateTime((DateTime *)&time);
    if ((unsigned char)(time.hour - 8) > 14)
        FTBL.SetSleepActionIcon(15);
    else if (time.hour > 19)
        FTBL.SetSleepActionIcon(271);
    else
        FTBL.SetSleepActionIcon(266);
    FTBL.shenSetTimeSimulationTo(0);
    FTBL.HLib_SetCurrentTaskTo(SleepSelectionCallback);
}
#else
void QueueSleepCallback(SleepContinuation accepted, SleepContinuation cancelled, int expectedSchedule, unsigned int flags)
{
    EventDateTime time;
    int icon;
    sleepEventData.continuation = accepted;
    sleepEventData.cancelled = cancelled;
    sleepEventData.flags = flags;
#if SHENMUE_EVENT_SLEEP_REVISION < 2
    FTBL.SetRenderClockAndCompassTo(1);
#endif
    FTBL.GetCurrentDateTime((DateTime *)&time);
#if SHENMUE_EVENT_SLEEP_REVISION <= 0
    if ((unsigned char)(time.hour - 8) > 14)
        icon = 2;
    else if (time.hour > 19)
        icon = 1;
    else
        icon = 3;
#else
    if (FTBL.shenGetMinutesUntilNextFrameMinute()) {
        if (time.hour < 7 || time.hour > 19)
            icon = 1;
        else
            icon = 3;
    } else
        icon = 2;
#endif
    if (expectedSchedule && expectedSchedule != FTBL.shenGetSleepScheduleFlag(0))
        icon = 3;
#if SHENMUE_EVENT_SLEEP_REVISION >= 2
    sleepEventData.icon = icon;
    FTBL.SetRenderClockAndCompassTo(1);
    FTBL.HLib_SetCurrentTaskTo(SleepIconCallback);
}

void SleepIconCallback(void *taskData)
{
    if (FTBL.GetLoadingPhaseFlags() & 0x100)
        return;
    FTBL.EV_SetPlayerFlag(12, 1022, 1);
    FTBL.shenSetTimeSimulationTo(0);
    switch (sleepEventData.icon) {
#else
#if SHENMUE_EVENT_SLEEP_REVISION > 0
    FTBL.EV_SetPlayerFlag(12, 1022, 1);
#endif
    switch (icon) {
#endif
    case 2:
        FTBL.SetSleepActionIcon(15);
        break;
    case 1:
        FTBL.SetSleepActionIcon(271);
        break;
    default:
        FTBL.SetSleepActionIcon(266);
        break;
    }
#if SHENMUE_EVENT_SLEEP_REVISION < 2
    FTBL.shenSetTimeSimulationTo(0);
#endif
    FTBL.HLib_SetCurrentTaskTo(SleepSelectionCallback);
}

#endif

#if SHENMUE_EVENT_SLEEP_REVISION >= 0
void FinishSleepSelection(void)
{
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.shenSetTimeSimulationTo(1);
    if (sleepEventData.flags & 2) {
#if SHENMUE_EVENT_SLEEP_REVISION > 0 || !defined(SHENMUE_EVENT_SLEEP_GAMEJAM_EARLY)
        FTBL.spmFadeOut(0);
#endif
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetupTaskDelay(32);
    }
}
#endif

void SleepSelectionCallback(void *taskData)
{
    int result = FTBL.GetSleepActionIconResult();
    if (result == 2) {
#if SHENMUE_EVENT_SLEEP_REVISION < 0
        FTBL.SetRenderClockAndCompassTo(0);
        FTBL.shenSetTimeSimulationTo(1);
        FTBL.HLib_SetCurrentTaskTo((HLibTaskCallback)sleepEventData.continuation);
#else
#if SHENMUE_EVENT_SLEEP_REVISION > 0
        FTBL.EV_SetPlayerFlag(12, 1022, 0);
#endif
        FTBL.HLib_SetCurrentTaskTo((HLibTaskCallback)sleepEventData.continuation);
        FinishSleepSelection();
#endif
    } else if (result == 1) {
#if SHENMUE_EVENT_SLEEP_REVISION > 0
        FTBL.EV_SetPlayerFlag(12, 1022, 0);
#endif
#if SHENMUE_EVENT_SLEEP_REVISION >= 0
        FTBL.HLib_SetCurrentTaskTo((HLibTaskCallback)sleepEventData.cancelled);
#endif
        FTBL.SetRenderClockAndCompassTo(0);
        FTBL.shenSetTimeSimulationTo(1);
#if SHENMUE_EVENT_SLEEP_REVISION < 0
        FTBL.HLib_SetCurrentTaskTo((HLibTaskCallback)sleepEventData.cancelled);
#endif
    }
}

void QueueRandomSleepAuthor(const shen_name *authors, int count, SleepContinuation continuation, unsigned int flags)
{
    int author;
    sleepEventData.continuation = continuation;
    sleepEventData.flags = flags;
    author = authors[FTBL.shenGetRandomInt32(count)];
#if SHENMUE_EVENT_SLEEP_REVISION <= 0
    if (FTBL.EVT_GetControllerInput(0, 0) & 4) {
        EventDateTime time;
        FTBL.GetCurrentDateTime((DateTime *)&time);
        author = authors[time.day % count];
    }
    FTBL.DebugLogToFileRemoved("Author:%c%c%c%c\n", author, author >> 8, (short)(author >> 16), author >> 24);
#else
    FTBL.DebugLogToFileRemoved("Author:%c%c%c%c\n", author, author >> 8, author >> 16, author >> 24);
#endif
    if (sleepEventData.flags & 1)
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if SHENMUE_EVENT_SLEEP_REVISION <= 0
    if (sleepEventData.flags & 32)
        FTBL.EV_authSceneCtrl(-11);
#endif
    if (!(sleepEventData.flags & 64)) {
        sleepEventData.savedFilmBars = FTBL.EV_authSceneCtrl(-9);
        FTBL.EV_authSceneCtrl(-8);
    }
#if SHENMUE_EVENT_SLEEP_REVISION > 0
    if (sleepEventData.flags & 32)
        FTBL.EV_authSceneCtrl(-11);
    else if (sleepEventData.flags & 128)
        FTBL.EV_authSceneCtrl(-10);
    else
#endif
#if SHENMUE_EVENT_SLEEP_REVISION > 0 || !defined(SHENMUE_EVENT_SLEEP_GAMEJAM_EARLY)
        FTBL.EV_authSceneCtrl(-16);
#endif
    FTBL.EV_authSceneCtrl(author);
    FTBL.HLib_SetCurrentTaskTo(SleepAuthorWaitCallback);
}

void SleepAuthorWaitCallback(void *taskData)
{
    int frame = FTBL.EV_authSceneCtrl(-6);
    if (frame == FTBL.EV_authSceneCtrl(-5) - 31 && (sleepEventData.flags & 2))
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        int i;
        for (i = 0; sleepEventData.actors[i]; i++)
            HideSleepActor(sleepEventData.actors[i]);
#if SHENMUE_EVENT_SLEEP_REVISION <= 0
        if (sleepEventData.flags & 32)
            FTBL.EV_authSceneCtrl(-10);
#else
        FTBL.EV_authSceneCtrl(-10);
#endif
#if SHENMUE_EVENT_SLEEP_REVISION >= 3
        if (sleepEventData.flags & 256)
            FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
#endif
        if (!(sleepEventData.flags & 64))
            FTBL.EV_authSceneCtrl(-7);
        FTBL.HLib_SetCurrentTaskTo((HLibTaskCallback)sleepEventData.continuation);
    }
}

#if SHENMUE_EVENT_SLEEP_REVISION < 0
void SelectBadEndingState(SleepContinuation continuation)
{
    sleepEventData.continuation = continuation;
    sleepEventData.subtitleFrames = 200;
    FTBL.EV_setHoldStatesFlags(2);
    AdvanceSleepToMorning();
    if (GetBadEndingState()) {
        FTBL.HLib_SetCurrentTaskTo(SleepSubtitleStartCallback);
        FTBL.HLib_SetupTaskDelay(260);
    } else {
        FTBL.HLib_SetCurrentTaskTo(SleepSubtitleStartCallback);
        FTBL.HLib_SetupTaskDelay(60);
    }
}
#else
void SelectBadEndingState(SleepContinuation continuation)
{
    sleepEventData.continuation = continuation;
    sleepEventData.subtitleFrames = 200;
    AdvanceSleepToMorning();
    switch (GetBadEndingState()) {
    case 1:
        FTBL.HLib_SetCurrentTaskTo(SleepBadEndNoticeCallback);
        FTBL.HLib_SetupTaskDelay(60);
        break;
    case 2:
        FTBL.HLib_SetCurrentTaskTo(SleepBadEndCallback);
        break;
    default:
        FTBL.HLib_SetCurrentTaskTo(SleepSubtitleStartCallback);
        FTBL.HLib_SetupTaskDelay(60);
        break;
    }
}
#endif

#if SHENMUE_EVENT_SLEEP_REVISION >= 0
void SleepBadEndCallback(void *taskData)
{
    FTBL.scenSetTaskFlags(8);
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('0', '5', '4', '9'), 1);
}
#endif

#if SHENMUE_EVENT_SLEEP_REVISION >= 0
void SleepBadEndNoticeCallback(void *taskData)
{
    FTBL.EV_FreeAuthorPak(1, "0549");
#if SHENMUE_EVENT_SLEEP_REVISION > 0
    SleepCopyString(sleepEventData.package + 16, FTBL.GetCurrentBgm());
    FTBL.EV_LoadCutsceneFromCurrentScene("0549A000");
    FTBL.EV_authSceneCtrl(-10);
#endif
    FTBL.EV_authSceneCtrl(SHEN_NAME4('N', 'B', 'A', 'D'));
    FTBL.HLib_SetCurrentTaskTo(SleepNoticeWaitCallback);
}
#endif

#if SHENMUE_EVENT_SLEEP_REVISION >= 0
void SleepNoticeWaitCallback(void *taskData)
{
    if (!FTBL.EV_authSceneCtrl(-1)) {
#if SHENMUE_EVENT_SLEEP_REVISION > 0
        FTBL.EV_LoadCutsceneFromCurrentScene(sleepEventData.package + 16);
#endif
        FTBL.EV_FreeAuthorPak(0, "0549");
        FTBL.HLib_SetCurrentTaskTo(SleepSubtitleStartCallback);
    }
}
#endif

void SleepSubtitleStartCallback(void *taskData)
{
#if SHENMUE_EVENT_SLEEP_REVISION > 0
    shen_name title = 0;
    if (g_currentMap == SHEN_NAME4('A', 'R', '0', '1'))
        title = SHEN_NAME4('A', 'R', 'K', '0');
    if (g_currentMap == SHEN_NAME4('W', 'S', 'Y', '0'))
        title = SHEN_NAME4('W', 'S', 'Y', '1');
    if (g_currentMap == SHEN_NAME4('W', 'T', 'A', '0'))
        title = SHEN_NAME4('W', 'T', 'S', 'H');
    if (g_currentMap == SHEN_NAME4('A', 'B', '0', '0'))
        title = SHEN_NAME4('A', 'B', 'B', '0');
    if (title)
        FTBL.Queue_ST_LoadTitleFadeIn(title);
#endif
    FTBL.Queue_ST_LoadTitleFadeIn(0);
    FTBL.HLib_SetCurrentTaskTo(SleepSubtitleWaitCallback);
}

void SleepSubtitleWaitCallback(void *taskData)
{
    if (--sleepEventData.subtitleFrames == 31)
        FTBL.ST_LoadTitleFade();
#if SHENMUE_EVENT_SLEEP_REVISION > 0 || !defined(SHENMUE_EVENT_SLEEP_GAMEJAM_EARLY)
    if (sleepEventData.subtitleFrames == 120)
        FTBL.EV_spmBeginSampleExecute(0);
#endif
    if (!sleepEventData.subtitleFrames)
        FTBL.HLib_SetCurrentTaskTo((HLibTaskCallback)sleepEventData.continuation);
}

void QueueSleepMemo(SleepContinuation continuation, unsigned int flags)
{
    sleepEventData.flags = flags;
    sleepEventData.continuation = continuation;
#if SHENMUE_EVENT_SLEEP_REVISION == 0
    if (sleepEventData.flags & 1)
#else
    if (flags & 1)
#endif
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.RefreshPadTaskData(0);
    FTBL.HLib_SetCurrentTaskTo(SleepMemoWaitCallback);
}

void SleepMemoWaitCallback(void *taskData)
{
    if (!FTBL.IsItemSelectable())
        FTBL.HLib_SetCurrentTaskTo((HLibTaskCallback)sleepEventData.continuation);
}

void QueueSleepPackageActors(const char *package, const shen_name *actors, SleepContinuation continuation)
{
    int i;
#if SHENMUE_EVENT_SLEEP_REVISION < 0
    sleepEventData.continuation = continuation;
    sleepEventData.package = package;
    sleepEventData.pendingResources = 0;
    if (actors)
        sleepEventData.actors = actors;
    else
        sleepEventData.actors = (const shen_name *)&sleepEventReserved;
    if (sleepEventData.package) {
        sleepEventData.pendingResources |= 1;
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)sleepEventData.package, 0);
    }
#else
    sleepEventData.continuation = continuation;
    sleepEventData.pendingResources = 0;
    SleepCopyString(sleepEventData.package, package);
    SleepCopyNames(sleepEventData.actors, actors);
#endif
    for (i = 0; sleepEventData.actors[i]; i++) {
#if SHENMUE_EVENT_SLEEP_REVISION >= 3
        if (!SLEEP_IS_CHARACTER(sleepEventData.actors[i]))
            continue;
#endif
        sleepEventData.pendingResources |= 2 << i;
        FTBL.CheckWarmStartNpcRoute(sleepEventData.actors[i]);
#if SHENMUE_EVENT_SLEEP_REVISION < 0
        FTBL.ForceLoadNpc(sleepEventData.actors[i]);
#endif
    }
#if SHENMUE_EVENT_SLEEP_REVISION < 0
    FTBL.HLib_SetCurrentTaskTo(SleepPackageWaitCallback);
#else
    if (sleepEventData.package[0]) {
        sleepEventData.pendingResources |= 1;
        FTBL.HLib_SetCurrentTaskTo(SleepPackageRetryCallback);
    } else
        FTBL.HLib_SetCurrentTaskTo(SleepPackageWaitCallback);
#endif
}

#if SHENMUE_EVENT_SLEEP_REVISION >= 0
void SleepPackageRetryCallback(void *taskData)
{
    if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)sleepEventData.package, 0)) {
        FTBL.DebugLogToFileRemoved("sl:PakLoad(%d)\n", g_frameCounter);
        FTBL.HLib_SetCurrentTaskTo(SleepPackageWaitCallback);
    } else
        FTBL.DebugLogToFileRemoved("sl:PakWait(%d)\n", g_frameCounter);
}
#endif

void SleepPackageWaitCallback(void *taskData)
{
    int i;
    if ((sleepEventData.pendingResources & 1) && !FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOAD_PENDING, 0, 0, 0))
        sleepEventData.pendingResources &= ~1;
    for (i = 0; sleepEventData.actors[i]; i++)
        if (SLEEP_ACTOR_PENDING(i) && FTBL.ForceLoadNpc(sleepEventData.actors[i]))
            sleepEventData.pendingResources &= ~(2 << i);
    if (!sleepEventData.pendingResources) {
        for (i = 0; sleepEventData.actors[i]; i++)
            HideSleepActor(sleepEventData.actors[i]);
        HideSleepActor(SLEEP_RYO);
        FTBL.HLib_SetCurrentTaskTo((HLibTaskCallback)sleepEventData.continuation);
    }
}

void FreeSleepPackageActors(void)
{
    int i;
#if SHENMUE_EVENT_SLEEP_REVISION < 0
    if (sleepEventData.package)
#else
    if (sleepEventData.package[0])
#endif
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, sleepEventData.package, 0, 0);
    for (i = 0; sleepEventData.actors[i]; i++) {
#if SHENMUE_EVENT_SLEEP_REVISION >= 3
        if (!SLEEP_IS_CHARACTER(sleepEventData.actors[i]))
            continue;
#endif
        FTBL.npcFree(sleepEventData.actors[i]);
        FTBL.npcLockUnlock(sleepEventData.actors[i]);
    }
}

void DisableSleepControl(void)
{
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_setHoldStatesFlags(0);
}

void EnableSleepControl(void)
{
    FTBL.SetPlayerControlEnabled(1);
    FTBL.EV_setHoldStatesFlags(1);
}

void QueueSleepSceneChange(shen_name scene, int entry, unsigned int flags)
{
    HLibTask *task;
    sleepEventData.flags = flags;
    sleepEventData.nextScene = scene;
    sleepEventData.nextEntry = entry;
    task = FTBL.HLib_EnqueueTaskWithoutParameter(SleepSceneChangeCallback, 4, 11, SLEEP_EVENT_TASK);
    if (sleepEventData.flags & 2) {
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetupTimedTask(task, 31);
    }
}

void SleepSceneChangeCallback(void *taskData)
{
    FTBL.EV_scenQueueLoad(g_actNumber, sleepEventData.nextScene, sleepEventData.nextEntry);
    FTBL.HLib_DestroyCurrentTask();
}

void HideSleepActor(shen_name actor)
{
#if defined(SHENMUE_EVENT_AB00)
    Vector3 position = {-1000.0f, -1000.0f, -1000.0f};
#else
    Vector3 position;
    position.x = -1000.0f;
    position.y = -1000.0f;
    position.z = -1000.0f;
#endif
#if SHENMUE_EVENT_SLEEP_REVISION >= 3
    if (SLEEP_IS_CHARACTER(actor)) {
        FTBL.EV_SetCharacterAlphaEnabled(actor, 0);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(actor), 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(actor), 71, 0, 0);
    }
    FTBL.EV_SetCharaControllerFlags(actor, 1, 0);
    FTBL.EV_SetCharaControllerFlags(actor, 2, 0);
    FTBL.EV_SetCharaControllerFlags(actor, 3, 0);
#else
    FTBL.EV_SetCharaControllerFlags(actor, 1, 0);
    FTBL.EV_SetCharacterAlphaEnabled(actor, 0);
    FTBL.EV_SetCharaControllerFlags(actor, 2, 0);
    FTBL.EV_SetCharaControllerFlags(actor, 3, 0);
#if defined(SHENMUE_EVENT_AB00)
    SHENMUE_EVENT_BOUNDARY();
#endif
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(actor), 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(actor), 71, 0, 0);
#endif
    FTBL.EV_AT_SetPos(actor, 0x38000000, &position);
}

unsigned int shenTrySleepTrigger(SleepTriggerBox *box)
{
#if SHENMUE_EVENT_SLEEP_REVISION >= 0
    unsigned int result = 0;
#endif
    EventDateTime date;
    Vector3 position;
    Vector3i rotation;
    FTBL.GetCurrentDateTime((DateTime *)&date);
    FTBL.GetCharaPosition(SLEEP_RYO, -1, &position, 0);
    FTBL.GetScenarioCharacterEulerAngles(SLEEP_RYO, &rotation, 0);
    if (box->minimum.y < position.y && position.y < box->maximum.y) {
        if (FTBL.ryoNotBusy() &&
#if SHENMUE_EVENT_SLEEP_REVISION <= 0
            (unsigned char)(date.hour - 6) > 13
#else
            (date.hour < 7 || date.hour > 19)
#endif
        ) {
#if SHENMUE_EVENT_SLEEP_REVISION <= 0
            Vector3 minimum = {box->minimum.x - 0.5f, box->minimum.y - 0.5f, box->minimum.z - 0.5f};
            Vector3 maximum = {box->maximum.x + 0.5f, box->maximum.y + 0.5f, box->maximum.z + 0.5f};
#else
            float minimum[3] = {box->minimum.x - 0.5f, box->minimum.y - 0.5f, box->minimum.z - 0.5f};
            float maximum[3] = {box->maximum.x + 0.5f, box->maximum.y + 0.5f, box->maximum.z + 0.5f};
#endif
#if SHENMUE_EVENT_SLEEP_REVISION <= 0
            if (!FTBL.TestCharaPositionWithinRange(SLEEP_RYO, &minimum, &maximum, 0))
#else
            if (!FTBL.TestCharaPositionWithinRange(SLEEP_RYO, (Vector3 *)minimum, (Vector3 *)maximum, 0))
#endif
                box->state &= ~1;
            if (FTBL.TestCharaPositionWithinRange(SLEEP_RYO, &box->minimum, &box->maximum, 0) && (box->state & 1) == 0) {
                box->state |= 1;
#if SHENMUE_EVENT_SLEEP_REVISION < 0
                return 1;
#elif defined(SHENMUE_EVENT_AB00)
                if (!FTBL.shenGetMinutesUntilNextFrameMinute())
                    result = 2;
                else
                    result = 1;
#else
                result = 1;
#if SHENMUE_EVENT_SLEEP_REVISION <= 0
                if ((unsigned char)(date.hour - 8) > 14)
#else
                if (!FTBL.shenGetMinutesUntilNextFrameMinute())
#endif
                    result = 2;
#endif
            }
        }
#if SHENMUE_EVENT_SLEEP_REVISION <= 0
        if (FTBL.ComputeAngle(&position, 3.0f, rotation.y, 0x3000, (Vector3 *)box->reserved30) && FTBL.ryoNotBusy() &&
#if SHENMUE_EVENT_SLEEP_REVISION >= 0
            FTBL.TestCharaPositionWithinRange(SLEEP_RYO, &box->minimum, &box->maximum, 0) &&
#endif
            (!(box->state & 2) || FTBL.ComputeAngle((Vector3 *)box->reserved30, 3.0f, box->facingAngle, 0x371c, &position))) {
#else
        if (FTBL.TestCharaPositionWithinRange(SLEEP_RYO, &box->minimum, &box->maximum, 0) && FTBL.ryoNotBusy()) {
#endif
            FTBL.GetBattleDataConfig(0, SLEEP_BUTTON);
            if (FTBL.GetBattleDataConfig(2, SLEEP_BUTTON))
#if SHENMUE_EVENT_SLEEP_REVISION < 0
                return 1;
#else
                result = 3;
#endif
        }
    }
#if SHENMUE_EVENT_SLEEP_REVISION < 0
    return 0;
#else
    return result;
#endif
}

void QueueSleepPromptTask(SleepPromptCallback callback)
{
    EventDateTime time;
    sleepEventData.prompt = callback;
    FTBL.SetRenderClockAndCompassTo(1);
    FTBL.GetCurrentDateTime((DateTime *)&time);
#if SHENMUE_EVENT_SLEEP_REVISION <= 0
    if ((unsigned char)(time.hour - 8) > 14)
        FTBL.SetSleepActionIcon(15);
    else if (time.hour > 19)
        FTBL.SetSleepActionIcon(271);
    else
        FTBL.SetSleepActionIcon(266);
#else
    if (!FTBL.shenGetMinutesUntilNextFrameMinute())
        FTBL.SetSleepActionIcon(15);
    else if (time.hour < 7 || time.hour > 19)
        FTBL.SetSleepActionIcon(271);
    else
        FTBL.SetSleepActionIcon(266);
#endif
    FTBL.shenSetTimeSimulationTo(0);
    FTBL.HLib_EnqueueTaskWithoutParameter(SleepPromptTaskCallback, 4, 11, SLEEP_EVENT_TASK);
}

void SleepPromptTaskCallback(void *taskData)
{
    int result = FTBL.GetSleepActionIconResult();
    if (result == 2) {
        FTBL.SetRenderClockAndCompassTo(0);
        FTBL.shenSetTimeSimulationTo(1);
        if (sleepEventData.prompt)
            sleepEventData.prompt(1);
        FTBL.HLib_DestroyCurrentTask();
    } else if (result == 1) {
        FTBL.SetRenderClockAndCompassTo(0);
        FTBL.shenSetTimeSimulationTo(1);
        if (sleepEventData.prompt)
            sleepEventData.prompt(0);
        FTBL.HLib_DestroyCurrentTask();
    }
}

void QueueRandomSleepAuthorTask(const shen_name *authors, int count, SleepContinuation continuation, unsigned int flags)
{
    int author;
    sleepEventData.continuation = continuation;
    sleepEventData.flags = flags;
    author = authors[FTBL.shenGetRandomInt32(count)];
#if SHENMUE_EVENT_SLEEP_REVISION <= 0
    if (FTBL.EVT_GetControllerInput(0, 0) & 4) {
        EventDateTime time;
        FTBL.GetCurrentDateTime((DateTime *)&time);
        author = authors[time.day % count];
    }
    FTBL.DebugLogToFileRemoved("Author:%c%c%c%c\n", author, author >> 8, (short)(author >> 16), author >> 24);
#else
    FTBL.DebugLogToFileRemoved("Author:%c%c%c%c\n", author, author >> 8, author >> 16, author >> 24);
#endif
    if (sleepEventData.flags & 1)
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    if (sleepEventData.flags & 32)
        FTBL.EV_authSceneCtrl(-11);
    if (!(sleepEventData.flags & 64)) {
        sleepEventData.savedFilmBars = FTBL.EV_authSceneCtrl(-9);
        FTBL.EV_authSceneCtrl(-8);
    }
    FTBL.EV_authSceneCtrl(author);
    FTBL.HLib_EnqueueTaskWithoutParameter(SleepAuthorTaskCallback, 4, 11, SLEEP_EVENT_TASK);
}

void SleepAuthorTaskCallback(void *taskData)
{
    int frame = FTBL.EV_authSceneCtrl(-6);
    if (frame == FTBL.EV_authSceneCtrl(-5) - 31 && (sleepEventData.flags & 2))
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        int i;
        for (i = 0; sleepEventData.actors[i]; i++)
            HideSleepActor(sleepEventData.actors[i]);
        if (sleepEventData.flags & 32)
            FTBL.EV_authSceneCtrl(-10);
        if (!(sleepEventData.flags & 64))
            FTBL.EV_authSceneCtrl(-7);
        if (sleepEventData.continuation)
            sleepEventData.continuation();
        FTBL.HLib_DestroyCurrentTask();
    }
}

void QueueSleepSubtitleTask(SleepContinuation continuation)
{
    sleepEventData.continuation = continuation;
    sleepEventData.subtitleFrames = 200;
    AdvanceSleepToMorning();
#if SHENMUE_EVENT_SLEEP_REVISION < 0
    FTBL.EV_setHoldStatesFlags(2);
    if (GetBadEndingState())
        FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(SleepSubtitleTaskStartCallback, 4, 11, SLEEP_EVENT_TASK), 260);
    else
#endif
        FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(SleepSubtitleTaskStartCallback, 4, 11, SLEEP_EVENT_TASK), 60);
}

void SleepSubtitleTaskStartCallback(void *taskData)
{
    FTBL.Queue_ST_LoadTitleFadeIn(0);
    FTBL.HLib_SetCurrentTaskTo(SleepSubtitleTaskWaitCallback);
}

void SleepSubtitleTaskWaitCallback(void *taskData)
{
    if (--sleepEventData.subtitleFrames == 31)
        FTBL.ST_LoadTitleFade();
    if (!sleepEventData.subtitleFrames) {
        if (sleepEventData.continuation)
            sleepEventData.continuation();
        FTBL.HLib_DestroyCurrentTask();
    }
}

void QueueSleepMemoTask(SleepContinuation continuation, unsigned int flags)
{
    sleepEventData.flags = flags;
    sleepEventData.continuation = continuation;
#if SHENMUE_EVENT_SLEEP_REVISION == 0
    if (sleepEventData.flags & 1)
#else
    if (flags & 1)
#endif
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.RefreshPadTaskData(0);
    FTBL.HLib_EnqueueTaskWithoutParameter(SleepMemoTaskCallback, 4, 11, SLEEP_EVENT_TASK);
}

void SleepMemoTaskCallback(void *taskData)
{
    if (!FTBL.IsItemSelectable()) {
        if (sleepEventData.continuation)
            sleepEventData.continuation();
        FTBL.HLib_DestroyCurrentTask();
    }
}

void QueueSleepPackageActorsTask(const char *package, const shen_name *actors, SleepContinuation continuation)
{
    int i;
#if SHENMUE_EVENT_SLEEP_REVISION < 0
    sleepEventData.continuation = continuation;
    sleepEventData.package = package;
    sleepEventData.pendingResources = 0;
    if (actors)
        sleepEventData.actors = actors;
    else
        sleepEventData.actors = (const shen_name *)&sleepEventReserved;
    if (sleepEventData.package) {
        sleepEventData.pendingResources |= 1;
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)sleepEventData.package, 0);
    }
#else
    sleepEventData.continuation = continuation;
    sleepEventData.pendingResources = 0;
    SleepCopyString(sleepEventData.package, package);
    SleepCopyNames(sleepEventData.actors, actors);
#endif
    for (i = 0; sleepEventData.actors[i]; i++) {
#if SHENMUE_EVENT_SLEEP_REVISION >= 3
        if (!SLEEP_IS_CHARACTER(sleepEventData.actors[i]))
            continue;
#endif
        sleepEventData.pendingResources |= 2 << i;
        FTBL.CheckWarmStartNpcRoute(sleepEventData.actors[i]);
        FTBL.ForceLoadNpc(sleepEventData.actors[i]);
    }
#if SHENMUE_EVENT_SLEEP_REVISION < 0
    FTBL.HLib_EnqueueTaskWithoutParameter(SleepPackageTaskWaitCallback, 4, 11, SLEEP_EVENT_TASK);
#else
    if (sleepEventData.package[0]) {
        sleepEventData.pendingResources |= 1;
        FTBL.HLib_EnqueueTaskWithoutParameter(SleepPackageTaskRetryCallback, 4, 11, SLEEP_EVENT_TASK);
    } else
        FTBL.HLib_EnqueueTaskWithoutParameter(SleepPackageTaskWaitCallback, 4, 11, SLEEP_EVENT_TASK);
#endif
}

#if SHENMUE_EVENT_SLEEP_REVISION >= 0
void SleepPackageTaskRetryCallback(void *taskData)
{
    if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)sleepEventData.package, 0))
        FTBL.HLib_SetCurrentTaskTo(SleepPackageTaskWaitCallback);
    else
        FTBL.DebugLogToFileRemoved("sl:PakWait(%d)\n", g_frameCounter);
}
#endif

void SleepPackageTaskWaitCallback(void *taskData)
{
    int i;
    if ((sleepEventData.pendingResources & 1) && !FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOAD_PENDING, 0, 0, 0))
        sleepEventData.pendingResources &= ~1;
    for (i = 0; sleepEventData.actors[i]; i++)
        if (SLEEP_ACTOR_PENDING(i) && FTBL.ForceLoadNpc(sleepEventData.actors[i]))
            sleepEventData.pendingResources &= ~(2 << i);
    if (!sleepEventData.pendingResources) {
        for (i = 0; sleepEventData.actors[i]; i++)
            HideSleepActor(sleepEventData.actors[i]);
        HideSleepActor(SLEEP_RYO);
        if (sleepEventData.continuation)
            sleepEventData.continuation();
        FTBL.HLib_DestroyCurrentTask();
    }
}

#if SHENMUE_EVENT_SLEEP_REVISION < 0
void ShowSleepDebugMessage(const char *message, int delay);
void EndSleepDebugMessage(void *taskData);
#endif
int GetBadEndingState(void)
{
    EventDateTime date;
    FTBL.GetCurrentDateTime((DateTime *)&date);
    if (date.month >= 7 && FTBL.EV_GetShenmueFlag(929)) {
        FTBL.EV_stepSetFlags(929, 0);
#if SHENMUE_EVENT_SLEEP_REVISION < 0
        ShowSleepDebugMessage("予兆オーサ", 200);
#endif
        return 1;
    }
    if (date.month >= 8 && FTBL.EV_GetShenmueFlag(930)) {
#if SHENMUE_EVENT_SLEEP_REVISION < 0
        ShowSleepDebugMessage("バッドエンディング", 120);
#endif
        return 2;
    }
    return 0;
}

#if SHENMUE_EVENT_SLEEP_REVISION < 0
void ShowSleepDebugMessage(const char *message, int delay)
{
    FTBL.dbgPrintEventMessage(message);
    FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(EndSleepDebugMessage, 4, 11, SLEEP_EVENT_TASK), delay);
}

void EndSleepDebugMessage(void *taskData)
{
    FTBL.ctrlStopSubtitles();
    FTBL.HLib_DestroyCurrentTask();
}
#endif
