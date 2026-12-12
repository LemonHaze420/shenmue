#include "ksht_event_dc.h"

void QueueKshtDrawingAuthor(KshtAuthorController *parent) {
    HLibTaskCallback callbacks[2] = {DrawingFirstCallback, DrawingSecondCallback};
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(callbacks[parent->selection - 8], 4, 0x0b, sizeof(KshtDrawingLoop), SHEN_NAME4('E', 'V', 'N', 'T'));
    KshtDrawingLoop *loop = (KshtDrawingLoop *)(FTBL.HLib_GetTaskParameter(task));
    loop->parent = parent;
    loop->frame = 0;
    loop->skyAlpha = 1;
    loop->propAlpha = 0;
    loop->sceneAlpha = 0;
    FTBL.EV_SetWeatherInstruction(12, 0);
    FTBL.SetMapModelDataDefaultVertexShader();
    switch (parent->selection - 8) {
    case 0:
        FTBL.EV_lightLoad(SHEN_NAME4('l', '1', '2', '0'));
        break;
    case 1:
        FTBL.EV_lightLoad(SHEN_NAME4('l', '1', '2', '1'));
    }
    FTBL.PushGlobalLightingProgram();
    FTBL.EV_LoadAudio("0512A000", 0);
    FTBL.EV_authSceneCtrl(kshtAuthorIds[parent->selection]);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    parent->state = 3;
}
void DrawingFirstCallback(void *data) {
    KshtDrawingLoop *loop = data;
    loop->frame = FTBL.EV_authSceneCtrl(-6);
    switch (loop->frame) {
    case 0:
        PrepareDrawingCharacters();
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '2', '2', '9'), loop->propAlpha);
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '0', '6', '7'), loop->skyAlpha);
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '4', '6', '0'), loop->sceneAlpha);
        break;
    case 721:
        FTBL.SetIsSkySetup(0);
        break;
    case 1240:
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '0', '6', '7'), 1);
        FTBL.SetIsSkySetup(1);
        break;
    }
    if ((unsigned short)(loop->frame - (1121 - 0)) <= 0x76U) {
        loop->propAlpha += 0.008299999870359898f;
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '2', '2', '9'), loop->propAlpha);
    } else if (loop->frame == 1240 - 0)
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '2', '2', '9'), 1);
    if ((unsigned short)(loop->frame - (1121 - 0)) <= 0x30U) {
        loop->sceneAlpha += 0.019999999552965164f;
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '4', '6', '0'), loop->sceneAlpha);
    } else if (loop->frame == 1170 - 0)
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '4', '6', '0'), 1);
    if ((unsigned short)(loop->frame - (1045 - 0)) <= 0x4aU) {
        loop->skyAlpha -= 0.0065999999642372131f;
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '0', '6', '7'), loop->skyAlpha);
    } else if (loop->frame == 1120 - 0)
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '0', '6', '7'), 0.5f);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetIsSkySetup(1);
        RestoreDrawingCharacters();
        loop->parent->state = 4;
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentEventTask();
    }
}
void DrawingSecondCallback(void *data) {
    KshtDrawingLoop *loop = data;
    loop->frame = FTBL.EV_authSceneCtrl(-6);
    switch (loop->frame) {
    case 0:
        PrepareDrawingCharacters();
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '2', '2', '9'), loop->propAlpha);
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '0', '6', '7'), loop->skyAlpha);
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '4', '6', '0'), loop->sceneAlpha);
        break;
    case 541:
        FTBL.SetIsSkySetup(0);
        break;
    case 1061:
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '0', '6', '7'), 1);
        FTBL.SetIsSkySetup(1);
        break;
    }
    if ((unsigned short)(loop->frame - (1121 - 180)) <= 0x76U) {
        loop->propAlpha += 0.008299999870359898f;
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '2', '2', '9'), loop->propAlpha);
    } else if (loop->frame == 1240 - 180)
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '2', '2', '9'), 1);
    if ((unsigned short)(loop->frame - (1121 - 180)) <= 0x30U) {
        loop->sceneAlpha += 0.019999999552965164f;
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '4', '6', '0'), loop->sceneAlpha);
    } else if (loop->frame == 1170 - 180)
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '4', '6', '0'), 1);
    if ((unsigned short)(loop->frame - (1045 - 180)) <= 0x4aU) {
        loop->skyAlpha -= 0.0065999999642372131f;
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '0', '6', '7'), loop->skyAlpha);
    } else if (loop->frame == 1120 - 180)
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '0', '6', '7'), 0.5f);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetIsSkySetup(1);
        RestoreDrawingCharacters();
        loop->parent->state = 4;
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentEventTask();
    }
}
void SetupKshtDrawingAuthor() {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_LoadCutsceneFromCurrentScene("0512A000");
    FTBL.EV_FreeAuthorPak(1, "0512");
}
void ExitKshtDrawingAuthor(KshtAuthorController *parent) {
    FTBL.EV_FreeAuthorPak(0, "0512");
    *parent->result = -1;
    EVT_UTL_FreeNPCChara(kshtCompanionList);
    FTBL.HLib_DestroyTask(parent->task);
}
void PrepareDrawingCharacters() {
    PrepareKshtActor(KSHT_RYO);
    PrepareKshtActor(KSHT_SIN);
    PrepareKshtProp(SHEN_NAME4('a', '0', '6', '7'));
    PrepareKshtProp(SHEN_NAME4('a', '4', '6', '0'));
    PrepareKshtProp(SHEN_NAME4('a', '4', '3', '1'));
    PrepareKshtProp(SHEN_NAME4('a', '2', '1', '4'));
    PrepareKshtProp(SHEN_NAME4('a', 'a', '2', '9'));
    PrepareKshtProp(SHEN_NAME4('a', '2', '2', '9'));
}
void RestoreDrawingCharacters() {
    RestoreKshtActor(KSHT_RYO);
    RestoreKshtActor(KSHT_SIN);
    RestoreKshtProp(SHEN_NAME4('a', '0', '6', '7'));
    RestoreKshtProp(SHEN_NAME4('a', '4', '6', '0'));
    RestoreKshtProp(SHEN_NAME4('a', '4', '3', '1'));
    RestoreKshtProp(SHEN_NAME4('a', '2', '1', '4'));
    RestoreKshtProp(SHEN_NAME4('a', 'a', '2', '9'));
    RestoreKshtProp(SHEN_NAME4('a', '2', '2', '9'));
}
