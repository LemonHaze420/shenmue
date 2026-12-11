#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/KRCT/src/krct.h"

void BeginBranchConversation(KrctAuthorWork *work) {
    HLibTask *task;
    KrctAuthorLoopWork *loop;
    task = FTBL.HLib_EnqueueTaskWithParameter(BranchConversationLoop, 4, 11, sizeof(KrctAuthorLoopWork), TASK_EVNT);
    loop = FTBL.HLib_GetTaskParameter(task);
    loop->parent = work;
    loop->frame = 0;
    FTBL.clmdUtil(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 1);
    FTBL.EV_authSceneCtrl(-11);
    if (work->selection == 9) {
        FTBL.EV_LoadAudio("0525A000", 0);
        FTBL.EV_spmBeginSampleExecute(30);
        FTBL.DebugLogToFileRemoved("event bgm request\n");
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.ST_LoadTitleFade();
    }
    FTBL.EV_authSceneCtrl(krctAuthorNames[work->selection]);
    if (work->selection == 10)
        work->state = 3;
    else
        work->state = 2;
}

void BranchConversationLoop(void *data) {
    KrctAuthorLoopWork *loop = data;
    loop->frame = FTBL.EV_authSceneCtrl(-6);
    switch (loop->frame) {
    case 0:
        ConfigureBranchCharacters();
        break;
    case 45:
        if (loop->parent->selection == 11)
            FTBL.scenCvsCtrlFree(((void *(*)(shen_name))FTBL.GetConverseDataForChara)(KRCT_SHENHUA));
        break;
    case 1200:
        if (loop->parent->selection == 9)
            loop->parent->state = 3;
        break;
    case 1501:
        if (loop->parent->selection == 10)
            FTBL.CLMD(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 2);
        ConfigureBranchCharacters();
        break;
    case 2450:
        if (loop->parent->selection == 10)
            loop->parent->state = 2;
        break;
    }
    if (FTBL.EV_authSceneCtrl(-1))
        return;
    switch (loop->parent->selection) {
    case 9:
        loop->parent->state = 1;
        loop->parent->selection = 10;
        FTBL.HLib_DestroyCurrentEventTask();
        break;
    case 10:
        loop->parent->state = 1;
        loop->parent->selection = 12;
        FTBL.HLib_DestroyCurrentEventTask();
        FTBL.EV_authSceneCtrl(-10);
        break;
    case 11:
        loop->parent->selection = 12;
        FTBL.EV_authSceneCtrl(krctAuthorNames[loop->parent->selection]);
        FTBL.EV_authSceneCtrl(-10);
        break;
    case 12:
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        RestoreBranchCharacters();
        loop->parent->state = 4;
        FTBL.HLib_DestroyCurrentEventTask();
        break;
    }
}

void PrepareBranchConversation(int selection) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_LoadCutsceneFromCurrentScene("0525A000");
    FTBL.EV_SetWeatherInstruction(12, 0);
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.EV_lightLoad(SHEN_NAME4('l', '2', '5', '0'));
    FTBL.PushGlobalLightingProgram();
    FTBL.SetDefaultVSByIndex(4);
}

void FinishBranchConversation(KrctAuthorWork *work) {
    FTBL.EV_SetWeatherInstruction(0x780, 1);
    FTBL.EV_SetWeatherInstruction(12, 1);
    FTBL.clmdUtil(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 0);
    *work->result = -1;
    FTBL.HLib_DestroyTask(work->task);
}

void ConfigureBranchCharacters(void) {
    SuspendCharacter(KRCT_RYO);
    SuspendCharacter(KRCT_SHENHUA);
}

void RestoreBranchCharacters(void) {
    RestoreCharacter(KRCT_RYO);
    RestoreCharacter(KRCT_SHENHUA);
}
#endif
