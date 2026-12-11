#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/KRCT/src/krct.h"

void BeginPhotoConversation(KrctAuthorWork *work) {
    HLibTask *task;
    KrctAuthorLoopWork *loop;
    task = FTBL.HLib_EnqueueTaskWithParameter(PhotoConversationLoop, 4, 11, sizeof(KrctAuthorLoopWork), TASK_EVNT);
    loop = FTBL.HLib_GetTaskParameter(task);
    loop->parent = work;
    loop->frame = 0;
    switch (work->selection) {
    case 2:
        FTBL.EV_authSceneCtrl(-11);
    case 5:
        FTBL.EV_authSceneCtrl(-8);
        FTBL.clmdUtil(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 5);
        break;
    case 3:
        FTBL.EV_authSceneCtrl(-8);
        FTBL.clmdUtil(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 8);
        break;
    }
    if (work->selection == 2)
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    ConfigurePhotoCharacters(loop->parent->selection);
    FTBL.EV_authSceneCtrl(krctAuthorNames[work->selection]);
    work->state = 2;
}

void PhotoConversationLoop(void *data) {
    KrctAuthorLoopWork *loop = data;
    loop->frame = FTBL.EV_authSceneCtrl(-6);
    switch (loop->parent->selection) {
    case 4:
    case 6:
        if (loop->frame == FTBL.EV_authSceneCtrl(-5) - 2) {
            FTBL.EV_authSceneCtrl(-2);
            FTBL.spmFadeOut(17);
            FTBL.HLib_SetCurrentTaskTo(PhotoConversationResume);
            FTBL.HLib_SetupTaskDelay(15);
        }
        break;
    case 5:
        break;
    default:
        if (loop->frame == FTBL.EV_authSceneCtrl(-5) - 15)
            FTBL.spmFadeOut(15);
        break;
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        RestorePhotoCharacters(loop->parent->selection);
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        loop->parent->state = 4;
        FTBL.EV_authSceneCtrl(-7);
        FTBL.HLib_DestroyCurrentTask();
    }
}

void PhotoConversationResume(void *data) {
    FTBL.EV_authSceneCtrl(-3);
    FTBL.HLib_SetCurrentTaskTo(PhotoConversationLoop);
}

void PreparePhotoConversation(int selection) {
    FTBL.SetPlayerControlEnabled(0);
    if (selection != 5) {
        FTBL.EV_LoadCutsceneFromCurrentScene("0509A000");
        FTBL.EV_LoadAudio("0509A000", 0);
    }
}

void FinishPhotoConversation(KrctAuthorWork *work) {
    FTBL.clmdUtil(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 0);
    *work->result = -1;
    FTBL.HLib_DestroyTask(work->task);
}

void ConfigurePhotoCharacters(int selection) {
    SuspendCharacter(KRCT_RYO);
    SuspendCharacter(KRCT_SHENHUA);
    switch (selection) {
    case 2:
        SuspendProp(SHEN_NAME4('a', '5', '2', '8'));
        SuspendProp(SHEN_NAME4('a', '5', '2', '6'));
        break;
    case 4:
        SuspendProp(SHEN_NAME4('a', '5', '4', '0'));
        break;
    case 6:
        SuspendProp(SHEN_NAME4('a', '4', '3', '6'));
        break;
    case 3:
    case 5:
        break;
    }
}

void RestorePhotoCharacters(int selection) {
    RestoreCharacter(KRCT_RYO);
    RestoreCharacter(KRCT_SHENHUA);
    RestoreProp(SHEN_NAME4('a', '5', '4', '0'));
    if (selection == 6)
        RestoreProp(SHEN_NAME4('a', '4', '3', '6'));
    RestoreProp(SHEN_NAME4('a', '5', '2', '8'));
    RestoreProp(SHEN_NAME4('a', '5', '2', '6'));
}
#endif
