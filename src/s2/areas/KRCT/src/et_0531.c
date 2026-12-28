#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/KRCT/src/krct.h"

shen_name krctWindObjects[] = {SHEN_NAME4('a', '9', '8', '8'), SHEN_NAME4('a', '9', '9', '0'), SHEN_NAME4('a', '9', '9', '2'), SHEN_NAME4('a', '9', '9', '4'),
    SHEN_NAME4('a', 'a', '5', '1'), SHEN_NAME4('a', 'a', '5', '2'), SHEN_NAME4('a', 'a', '5', '3'), SHEN_NAME4('a', 'a', '5', '4'),
    SHEN_NAME4('a', 'a', '5', '5'), SHEN_NAME4('a', 'a', '5', '6'), SHEN_NAME4('a', 'a', '5', '7'), SHEN_NAME4('a', 'a', '5', '8'),
    SHEN_NAME4('a', 'a', '5', '9'), SHEN_NAME4('a', 'a', '6', '0'), SHEN_NAME4('a', 'a', '6', '1'), INVALID_CHARACTER};
int krctFireTicks = 0;
int krctFirePhaseStep = 0;
int krctFirePhase = 0;
shen_name krctWindReservedCharacters[] = {KRCT_SHENHUA, INVALID_CHARACTER};
int krctWindReserved[14] = {0};

void BeginWindConversation(KrctAuthorWork *work) {
    HLibTask *task;
    KrctAuthorLoopWork *loop;
    task = FTBL.HLib_EnqueueTaskWithParameter(WindConversationLoop, 4, 11, sizeof(KrctAuthorLoopWork), TASK_EVNT);
    loop = FTBL.HLib_GetTaskParameter(task);
    loop->parent = work;
    loop->frame = 0;
    FTBL.EV_LoadAudio("0531A000", 0);
    FTBL.EV_spmBeginSampleExecute(30);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    ConfigureWindCharacters();
    FTBL.EV_authSceneCtrl(krctAuthorNames[work->selection]);
    work->state = 2;
}

void WindConversationLoop(void *data) {
    KrctAuthorLoopWork *loop = data;
    float low, high;
    low = FTBL.CalculateFixedSine(krctFirePhase) * .05f + .5f;
    high = FTBL.CalculateFixedSine(krctFirePhase) * .05f + .9f;
    if (--krctFireTicks < 1) {
        krctFireTicks = FTBL.shenGetRandomInt32(60);
        krctFireTicks += 30;
        {
            int *step = &krctFirePhaseStep;
            *step = FTBL.shenGetRandomInt32(2048);
            *step += 2048;
        }
    }
    krctFirePhase += krctFirePhaseStep;
    FTBL.SetLightSceneIntensity(1, high);
    FTBL.SetLightSceneIntensity(3, low);
    FTBL.SetLightSceneIntensity(4, low);
    loop->frame = FTBL.EV_authSceneCtrl(-6);
    switch (loop->frame) {
    case 410:
        FTBL.SetNewWindPhaseAndSpeed(4096, .2f);
        break;
    case 559:
        FTBL.SyncWindWithWDATWeatherState();
        break;
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.spmFadeOut(30);
        RestoreWindCharacters();
        loop->parent->state = 4;
        FTBL.HLib_DestroyCurrentEventTask();
    }
}

void PrepareWindConversation(int selection) {
    Vector3 position = {154.77999877929688f, 99.9000015258789f, 392.1600036621094f};
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_lightLoad(SHEN_NAME4('M', '0', '0', '1'));
    FTBL.AssignLightProgram(0);
    FTBL.AssignLightProgram(6);
    FTBL.AssignLightProgram(7);
    FTBL.AssignLightProgram(8);
    FTBL.EV_lightLoad(SHEN_NAME4('l', '3', '1', '0'));
    FTBL.AssignLightProgram(3);
    FTBL.AssignLightProgram(5);
    FTBL.EV_LoadCutsceneFromCurrentScene("0531A000");
}

void FinishWindConversation(KrctAuthorWork *work) {
    *work->result = -1;
    FTBL.HLib_DestroyTask(work->task);
}

void ConfigureWindCharacters(void) {
    int i;
    SuspendCharacter(KRCT_RYO);
    SuspendCharacter(KRCT_SHENHUA);
    for (i = 0; krctWindObjects[i] != -1; ++i)
        SuspendProp(krctWindObjects[i]);
}

void RestoreWindCharacters(void) {
    int i;
    RestoreCharacter(KRCT_RYO);
    RestoreCharacter(KRCT_SHENHUA);
    for (i = 0; krctWindObjects[i] != -1; ++i)
        RestoreProp(krctWindObjects[i]);
}
#endif
