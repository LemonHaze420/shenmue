#include "ksht_event_dc.h"

void QueueKshtDepartureAuthor(KshtAuthorController *parent) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(DepartureCallback, 4, 0x0b, sizeof(parent), SHEN_NAME4('E', 'V', 'N', 'T'));
    *(KshtAuthorController **)(FTBL.HLib_GetTaskParameter(task)) = parent;
    switch (parent->selection) {
    case 19:
        FTBL.SetMapModelDataDefaultVertexShader();
        FTBL.EV_lightLoad(SHEN_NAME4('l', '3', '7', '1'));
        FTBL.PushGlobalLightingProgram();
        break;
    case 20:
        kshtAuthorMapLighting[0] = 1;
        kshtAuthorMapLighting[1] = 2;
        FTBL.ExecuteCurrAreaMainFunc_Wrapper(1, kshtAuthorMapLighting);
        FTBL.EV_lightLoad(SHEN_NAME4('l', '3', '7', '2'));
        FTBL.AssignLightProgram(3);
    }
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    PrepareDeparture(parent->selection);
    FTBL.EV_authSceneCtrl(kshtAuthorIds[parent->selection]);
    parent->state = 3;
}
void DepartureCallback(void *data) {
    KshtAuthorController **task = data;
    if (!FTBL.EV_authSceneCtrl(-1)) {
        if ((*task)->selection == 19) {
            (*task)->selection = 20;
            (*task)->state = 1;
        } else {
            RestoreDeparture((*task)->selection);
            (*task)->state = 4;
        }
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentEventTask();
    }
}
void SetupKshtDepartureAuthor() {
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_LoadCutsceneFromCurrentScene("0537A000");
    FTBL.EV_LoadAudio("0537A000", 0);
    FTBL.EV_authSceneCtrl(-8);
    FTBL.EV_FreeAuthorPak(1, "0537");
}
void ExitKshtDepartureAuthor(KshtAuthorController *parent) {
    FTBL.EV_FreeAuthorPak(0, "0537");
    kshtAuthorMapLighting[0] = 1;
    kshtAuthorMapLighting[1] = 1;
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(1, kshtAuthorMapLighting);
    EVT_AT_SetPos(KSHT_RYO, KSHT_INVALID, 142.97000122070312f, 100, 210, 0);
    EVT_AT_SetAng(KSHT_RYO, KSHT_INVALID, 0, 0, 0, 0);

    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 13, 0);
    *parent->result = -1;
    FTBL.HLib_DestroyTask(parent->task);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EV_LoadAudio("KSH1_000", 1);
    FTBL.EV_spmBeginSampleExecute(30);
    EVT_UTL_FreeNPCChara(kshtCompanionList);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlUtil(15, 0);
    FTBL.camCtrlSetState(0);
    FTBL.SetScenarioCharacterTransparency(KSHT_RYO, 1);
    FTBL.SetPlayerGameFlags(5, 1);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.FinishLoading();
    FTBL.SetPlayerControlEnabled(1);
}
void PrepareDeparture(int selection) {
    PrepareKshtActor(KSHT_RYO);
    PrepareKshtActor(KSHT_SIN);
    PrepareKshtProp(SHEN_NAME4('a', '7', '2', '6'));
    PrepareKshtProp(SHEN_NAME4('a', '7', '2', '8'));
    PrepareKshtProp(SHEN_NAME4('a', 'a', '6', '2'));
    PrepareKshtProp(SHEN_NAME4('a', 'a', '6', '3'));
    switch (selection) {
    case 19:
        PrepareKshtProp(SHEN_NAME4('a', 'a', '4', '4'));
        PrepareKshtProp(SHEN_NAME4('a', 'a', '4', '5'));
        break;
    case 20:
        FTBL.charaSetDisplayEnabledFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('a', '7', '2', '6')), 1);
        FTBL.charaSetDisplayEnabledFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('a', '7', '2', '8')), 1);
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', 'a', '4', '4'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', 'a', '4', '5'));
    }
}
void RestoreDeparture(int selection) {
    RestoreKshtActor(KSHT_RYO);
    RestoreKshtActor(KSHT_SIN);
    RestoreKshtProp(SHEN_NAME4('a', '7', '2', '6'));
    RestoreKshtProp(SHEN_NAME4('a', '7', '2', '8'));
    RestoreKshtProp(SHEN_NAME4('a', 'a', '6', '2'));
    RestoreKshtProp(SHEN_NAME4('a', 'a', '6', '3'));
    RestoreKshtProp(SHEN_NAME4('a', 'a', '4', '4'));
    RestoreKshtProp(SHEN_NAME4('a', 'a', '4', '5'));
}
