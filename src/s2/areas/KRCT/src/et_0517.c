#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/KRCT/src/krct.h"

void BeginReturnConversation(KrctAuthorWork *work) {
    HLibTask *task;
    KrctAuthorLoopWork *loop;
    task = FTBL.HLib_EnqueueTaskWithParameter(ReturnConversationLoop, 4, 11, sizeof(KrctAuthorLoopWork), TASK_EVNT);
    loop = FTBL.HLib_GetTaskParameter(task);
    loop->parent = work;
    loop->frame = 0;
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_authSceneCtrl(krctAuthorNames[work->selection]);
    work->state = 2;
}

void ReturnConversationLoop(void *data) {
    KrctAuthorLoopWork *loop = data;
    loop->frame = FTBL.EV_authSceneCtrl(-6);
    if (loop->frame == 0)
        SuspendParty();
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        loop->parent->state = 4;
        RestoreParty();
        FTBL.HLib_DestroyCurrentTask();
    }
}

void PrepareNullsub(int selection) {
}

void FinishReturnConversation(KrctAuthorWork *work) {
    FTBL.EV_authSceneCtrl(-7);
    FTBL.EV_stepSetFlags(952, 0);
    *work->result = -1;
    FTBL.HLib_DestroyTask(work->task);
    FTBL.spmFadeOut(0);
}

void SuspendParty(void) {
    SuspendCharacter(KRCT_RYO);
    SuspendCharacter(KRCT_SHENHUA);
}

void RestoreParty(void) {
    RestoreCharacter(KRCT_RYO);
    RestoreCharacter(KRCT_SHENHUA);
}
#endif
