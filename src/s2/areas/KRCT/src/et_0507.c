#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/KRCT/src/krct.h"

void BeginFirstConversation(KrctAuthorWork *work) {
    HLibTask *task;
    KrctAuthorLoopWork *loop;
    task = FTBL.HLib_EnqueueTaskWithParameter(FirstConversationLoop, 4, 11, sizeof(KrctAuthorLoopWork), TASK_EVNT);
    loop = FTBL.HLib_GetTaskParameter(task);
    loop->parent = work;
    loop->frame = 0;
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    ConfigureFirstCharacters();
    FTBL.EV_authSceneCtrl(krctAuthorNames[work->selection]);
    work->state = 2;
}

void FirstConversationLoop(void *data) {
    KrctAuthorLoopWork *loop = data;
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        RestoreFirstCharacters();
        loop->parent->state = 4;
        FTBL.HLib_DestroyCurrentTask();
    }
}

void PrepareFirstConversation(int selection) {
    FTBL.EV_LoadCutsceneFromCurrentScene("0507A000");
    FTBL.SetMapModelEnabled(0, 4);
    FTBL.SetMapModelEnabled(0, 0);
}

void FinishFirstConversation(KrctAuthorWork *work) {
    FTBL.SetMapModelEnabled(1, 4);
    FTBL.SetMapModelEnabled(1, 0);
    *work->result = -1;
    FTBL.HLib_DestroyTask(work->task);
    FTBL.ProcessAicaCommand(0xaa0, 1);
}

void ConfigureFirstCharacters(void) {
    SuspendCharacter(KRCT_RYO);
    SuspendCharacter(KRCT_SHENHUA);
    SuspendProp(SHEN_NAME4('a', '3', '5', '0'));
}

void RestoreFirstCharacters(void) {
    RestoreCharacter(KRCT_RYO);
    RestoreCharacter(KRCT_SHENHUA);
    RestoreProp(SHEN_NAME4('a', '3', '5', '0'));
}
#endif
