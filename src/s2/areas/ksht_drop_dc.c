#include "ksht_event_dc.h"

void QueueKshtRabbitDropAuthor(KshtAuthorController *parent) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(RabbitDropCallback, 4, 0x0b, sizeof(KshtAuthorLoop), SHEN_NAME4('E', 'V', 'N', 'T'));
    KshtAuthorLoop *loop = (KshtAuthorLoop *)(FTBL.HLib_GetTaskParameter(task));
    loop->parent = parent;
    loop->frame = 0;

    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    PrepareKshtRabbitDrop();
    FTBL.EV_authSceneCtrl(kshtAuthorIds[parent->selection]);
    parent->state = 3;
}
void RabbitDropCallback(void *data) {
    KshtAuthorLoop *loop = (KshtAuthorLoop *)(data);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        loop->parent->state = 4;
        RestoreKshtRabbitDrop();
        FTBL.HLib_DestroyCurrentEventTask();
    }
}
void SetupKshtRabbitDropAuthor(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_FreeAuthorPak(1, "0545");
    FTBL.EV_authSceneCtrl(-8);
}
void ExitKshtRabbitDropAuthor(KshtAuthorController *parent) {
    FTBL.EV_FreeAuthorPak(0, "0545");
    *parent->result = -1;
    EVT_UTL_FreeNPCChara(kshtCompanionList);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_DestroyTask(parent->task);
}
void PrepareKshtRabbitDrop(void) {
    PrepareKshtActor(KSHT_RYO);
    PrepareKshtActor(KSHT_SIN);
}
void RestoreKshtRabbitDrop(void) {
    RestoreKshtActor(KSHT_RYO);
    RestoreKshtActor(KSHT_SIN);
}
