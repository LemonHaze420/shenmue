#include "ksht_event_dc.h"

void QueueKshtRabbitAuthor(KshtAuthorController *parent) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(RabbitCallback, 4, 0x0b, sizeof(KshtAuthorLoop), SHEN_NAME4('E', 'V', 'N', 'T'));
    KshtAuthorLoop *loop = (KshtAuthorLoop *)(FTBL.HLib_GetTaskParameter(task));
    loop->parent = parent;
    loop->frame = 0;

    FTBL.EV_spmBeginSampleExecute(0);
    PrepareKshtRabbit();
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_authSceneCtrl(kshtAuthorIds[parent->selection]);
    parent->state = 3;
}
void RabbitCallback(void *data) {
    KshtAuthorLoop *loop = (KshtAuthorLoop *)(data);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        loop->parent->state = 4;
        RestoreKshtRabbit();
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentEventTask();
    }
}
void SetupKshtRabbitAuthor(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_FreeAuthorPak(1, "0528");
    FTBL.EV_authSceneCtrl(-8);
}
void ExitKshtRabbitAuthor(KshtAuthorController *parent) {
    FTBL.EV_FreeAuthorPak(0, "0528");
    *parent->result = -1;
    EVT_UTL_FreeNPCChara(kshtCompanionList);
    FTBL.HLib_DestroyTask(parent->task);
}
void PrepareKshtRabbit(void) {
    PrepareKshtActor(KSHT_RYO);
    PrepareKshtActor(KSHT_SIN);
    PrepareKshtProp(SHEN_NAME4('a', '3', '4', '9'));
    PrepareKshtProp(SHEN_NAME4('a', '6', '3', '6'));
}
void RestoreKshtRabbit(void) {
    RestoreKshtActor(KSHT_RYO);
    RestoreKshtActor(KSHT_SIN);
    RestoreKshtProp(SHEN_NAME4('a', '3', '4', '9'));
    RestoreKshtProp(SHEN_NAME4('a', '6', '3', '6'));
}
