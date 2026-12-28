#include "ksht_event_dc.h"

void QueueKshtMorningAuthor(KshtAuthorController *parent) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(MorningCallback, 4, 0x0b, sizeof(KshtAuthorLoop), SHEN_NAME4('E', 'V', 'N', 'T'));
    KshtAuthorLoop *loop = (KshtAuthorLoop *)(FTBL.HLib_GetTaskParameter(task));
    loop->parent = parent;
    loop->frame = 0;

    FTBL.EV_authSceneCtrl(-8);
    if (parent->selection == 21)
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    PrepareKshtMorning();
    FTBL.EV_authSceneCtrl(kshtAuthorIds[parent->selection]);
    parent->state = 3;
}
void MorningCallback(void *data) {
    KshtAuthorLoop *loop = (KshtAuthorLoop *)(data);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        loop->parent->state = 4;
        RestoreKshtMorning();
        FTBL.HLib_DestroyCurrentTask();
    }
}
void SetupKshtMorningAuthor(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_LoadCutsceneFromCurrentScene("0543A010");
    FTBL.EV_FreeAuthorPak(1, "0543");
}
void ExitKshtMorningAuthor(KshtAuthorController *parent) {
    FTBL.EV_FreeAuthorPak(0, "0543");
    FTBL.EV_authSceneCtrl(-7);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    *parent->result = -1;
    EVT_UTL_FreeNPCChara(kshtCompanionList);
    FTBL.HLib_DestroyTask(parent->task);
}
void PrepareKshtMorning(void) {
    PrepareKshtActor(KSHT_RYO);
    PrepareKshtActor(KSHT_SIN);
}
void RestoreKshtMorning(void) {
    RestoreKshtActor(KSHT_RYO);
    RestoreKshtActor(KSHT_SIN);
}
