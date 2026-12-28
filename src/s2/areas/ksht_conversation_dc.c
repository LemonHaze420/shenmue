#include "ksht_event_dc.h"

void QueueKshtConversationAuthor(KshtAuthorController *parent) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(ConversationCallback, 4, 0x0b, sizeof(parent), SHEN_NAME4('E', 'V', 'N', 'T'));
    *(KshtAuthorController **)(FTBL.HLib_GetTaskParameter(task)) = parent;
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    PrepareKshtConversation(parent->selection);
    FTBL.EV_authSceneCtrl(kshtAuthorIds[parent->selection]);
    parent->state = 3;
}
void ConversationCallback(void *data) {
    KshtAuthorController **task = data;
    if (!FTBL.EV_authSceneCtrl(-1)) {
        RestoreKshtConversation((*task)->selection);
        (*task)->state = 4;
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentEventTask();
    }
}
void SetupKshtConversationAuthor(void) {
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.EV_FreeAuthorPak(1, "0521");
}
void ExitKshtConversationAuthor(KshtAuthorController *parent) {
    FTBL.EV_FreeAuthorPak(0, "0521");

    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 13, 0);

    *parent->result = -1;
    FTBL.HLib_DestroyTask(parent->task);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EV_LoadAudio("KSH1_000", 1);
    EVT_UTL_FreeNPCChara(kshtCompanionList);
}
void PrepareKshtConversation(int selection) {
    PrepareKshtActor(KSHT_RYO);
    PrepareKshtActor(KSHT_SIN);
    PrepareKshtProp(SHEN_NAME4('a', 'a', '8', '4'));
    PrepareKshtProp(SHEN_NAME4('a', 'a', '8', '6'));
    EVT_AT_SetPos(SHEN_NAME4('a', 'a', '8', '4'), KSHT_INVALID, 0, 0, 0, 0);
    EVT_AT_SetPos(SHEN_NAME4('a', 'a', '8', '6'), KSHT_INVALID, 0, 0, 0, 0);
    FTBL.SetDisplayFlagForProp(SHEN_NAME4('M', '4', '0', '8'), 0);
    FTBL.SetDisplayFlagForProp(SHEN_NAME4('M', '3', '0', '1'), 0);
}
void RestoreKshtConversation(int selection) {
    RestoreKshtActor(KSHT_RYO);
    RestoreKshtActor(KSHT_SIN);
    RestoreKshtProp(SHEN_NAME4('a', 'a', '8', '4'));
    RestoreKshtProp(SHEN_NAME4('a', 'a', '8', '6'));
}
