#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/KRCT/src/krct.h"

void BeginLateConversation(KrctAuthorWork *work) {
    HLibTask *task;
    KrctAuthorLoopWork *loop;
    task = FTBL.HLib_EnqueueTaskWithParameter(LateConversationLoop, 4, 11, sizeof(KrctAuthorLoopWork), TASK_EVNT);
    loop = FTBL.HLib_GetTaskParameter(task);
    loop->parent = work;
    loop->frame = 0;
    FTBL.ST_LoadTitleFade();
    ConfigureLateCharacters();
    FTBL.SetObjectFlagByIndex(7, 0);
    if (work->selection == 7)
        FTBL.EV_authSceneCtrl(-11);
    FTBL.EV_authSceneCtrl(krctAuthorNames[work->selection]);
    work->state = 2;
}

void LateConversationLoop(void *data) {
    KrctAuthorLoopWork *loop = data;
    if (!FTBL.EV_authSceneCtrl(-1)) {
        RestoreLateCharacters();
        loop->parent->state = 4;
        FTBL.HLib_DestroyCurrentEventTask();
    }
}

void LateConversationResume(void *data) {
    FTBL.EV_authSceneCtrl(-3);
    FTBL.HLib_SetCurrentTaskTo(LateConversationLoop);
}

void PrepareLateConversation(int selection) {
    FTBL.SetPlayerControlEnabled(0);
    if (selection == 7) {
        FTBL.EV_LoadCutsceneFromCurrentScene("0524A000");
        FTBL.EV_SetWeatherInstruction(12, 0);
        FTBL.SetMapModelDataDefaultVertexShader();
        FTBL.EV_lightLoad(SHEN_NAME4('l', '2', '4', '0'));
        FTBL.PushGlobalLightingProgram();
        FTBL.SetDefaultVSByIndex(4);
        FTBL.DebugLogToFileRemoved("0524 setup \n");
    }
}

void FinishLateConversation(KrctAuthorWork *work) {
    FTBL.clmdUtil(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 0);
    *work->result = -1;
    FTBL.HLib_DestroyTask(work->task);
}

void ConfigureLateCharacters(void) {
    SuspendCharacter(KRCT_RYO);
    SuspendCharacter(KRCT_SHENHUA);
}

void RestoreLateCharacters(void) {
    RestoreCharacter(KRCT_RYO);
    RestoreCharacter(KRCT_SHENHUA);
}
#endif
