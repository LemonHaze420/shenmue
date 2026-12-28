#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/WB88/src/wb88.h"
void Wb88BeginAuthor(int scene, HLibTaskCallback callback) {
    FTBL.HLib_SetCurrentTaskTo(Wb88AuthorMain);
    wb88Work.authorFlags = 1;
    wb88Work.scene = scene;
    wb88Work.returnCallback = callback;
}
void Wb88AuthorMain(void *data) {
    switch (wb88Work.authorFlags) {
    case 0:
    case 2:
        break;
    case 1:
        Wb88AuthorStart();
        break;
    case 3:
        Wb88AuthorReturn();
        break;
    }
}
static inline void Wb88FadeIn(unsigned frames, int toBlack) {
    FTBL.SetScreenFilmFade(frames, toBlack ? 0 : 255, 0, 0, 0, toBlack ? 255 : 0, 0, 0, 0);
}
void Wb88AuthorStart(void) {
    int i = 20;
    HLibTaskCallback callbacks[] = {Wb88Author0, Wb88Author1, Wb88Author2, Wb88Author3, Wb88Author4};
    unsigned frames;
    FTBL.HLib_EnqueueTaskWithoutParameter(callbacks[wb88Work.scene], 4, 11, SHEN_NAME4('h', 'a', 'p', 'A'));
    wb88Work.currentAuthorFrame = 0;
    wb88Work.authorEffectHandle = 0;
    FTBL.EV_authSceneCtrl(-7);
    switch (wb88Work.scene) {
    case 0:
        Wb88FadeIn(30, 0);
        break;
    case 2:
        Wb88FadeIn(30, 0);
        break;
    case 1:
    case 3:
        Wb88FadeIn(0, 0);
        break;
    case 4:
        FTBL.EV_authSceneCtrl(-8);
    default:
        break;
    }
begin:
    FTBL.EV_authSceneCtrl(wb88Authors[wb88Work.scene]);
    wb88Work.authorFlags = 2;
    FTBL.HLib_SetupTimedTask(wb88Work.moveTask, 0);
    for (; i--;)
        Wb88SetupLeaf(i);
}
void Wb88Author0(void *data) {
    wb88Work.currentAuthorFrame = FTBL.EV_authSceneCtrl(-6);
    if (wb88Work.currentAuthorFrame == 0) {
        Wb88HideAuthorSubjects();
        Wb88CreateAuthorLeaves(&wb88Work.authorEffectHandle);
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.FreeParticleEffect(3, wb88Work.authorEffectHandle);
        Wb88RestoreAuthorSubjects(0);
        wb88Work.authorFlags = 3;
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentTask();
    }
}
void Wb88Author1(void *data) {
    wb88Work.currentAuthorFrame = FTBL.EV_authSceneCtrl(-6);
    if (wb88Work.currentAuthorFrame == 0) {
        Wb88CreateAuthorLeaves(&wb88Work.authorEffectHandle);
        Wb88HideAuthorSubjects();
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.FreeParticleEffect(3, wb88Work.authorEffectHandle);
        Wb88RestoreAuthorSubjects(0);
        wb88Work.authorFlags = 1;
        wb88Work.scene = 2;
        FTBL.HLib_SetupTimedTask(wb88Work.self, 60);
        FTBL.HLib_DestroyCurrentTask();
    }
}
void Wb88Author2(void *data) {
    wb88Work.currentAuthorFrame = FTBL.EV_authSceneCtrl(-6);
    switch (wb88Work.currentAuthorFrame) {
    case 0:
        Wb88HideAuthorSubjects();
        break;
    case 1762:
        FTBL.SetIsSkySetup(0);
        wb88SavedWeather = FTBL.GetCurrentWeather();
        if (wb88SavedWeather == 2)
            FTBL.UpdateWeatherForMinute(1, 0, 0, 0);
        break;
    case 1928:
        FTBL.SetIsSkySetup(1);
        if (wb88SavedWeather == 2) {
            wb88SavedWeather = 0;
            FTBL.GetWeatherRainPressure();
            FTBL.FreeWAIR();
            FTBL.UpdateWeather();
        }
        break;
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetIsSkySetup(1);
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        if (wb88SavedWeather == 2) {
            wb88SavedWeather = 0;
            FTBL.GetWeatherRainPressure();
            FTBL.FreeWAIR();
            FTBL.UpdateWeather();
        }
        Wb88RestoreAuthorSubjects(1);
        wb88Work.authorFlags = 3;
        FTBL.HLib_SetupTimedTask(wb88Work.self, 130);
        FTBL.AddInventoryItem(14, 1, 1);
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentTask();
    }
}
void Wb88Author3(void *data) {
    wb88Work.currentAuthorFrame = FTBL.EV_authSceneCtrl(-6);
    if (wb88Work.currentAuthorFrame == 0) {
        Wb88HideAuthorSubjects();
        Wb88CreateAuthorLeaves(&wb88Work.authorEffectHandle);
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.FreeParticleEffect(3, wb88Work.authorEffectHandle);
        Wb88RestoreAuthorSubjects(0);
        wb88Work.authorFlags = 3;
        FTBL.HLib_SetupTimedTask(wb88Work.self, 30);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentTask();
    }
}
void Wb88Author4(void *data) {
    wb88Work.currentAuthorFrame = FTBL.EV_authSceneCtrl(-6);
    if (wb88Work.currentAuthorFrame == 0) {
        Wb88CreateAuthorLeaves(&wb88Work.authorEffectHandle);
        Wb88HideAuthorSubjects();
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.FreeParticleEffect(3, wb88Work.authorEffectHandle);
        Wb88RestoreAuthorSubjects(0);
        wb88Work.authorFlags = 3;
        FTBL.HLib_SetupTimedTask(wb88Work.self, 30);
        FTBL.HLib_DestroyCurrentTask();
    }
}
void Wb88CreateAuthorLeaves(unsigned int *effect) {
    Vector3 position = {332.8f, 130.34f, 231.26f}, volume = {1.3f, .02f, 1.3f}, velocity = {0, -.03f, 0}, variance = {.002f, -.005f, .002f};
    *effect = FTBL.CreateFallingParticleEffect(&position, &volume, 50, .5f, 0x400, "misc", "REDLEAF.pvr", 126.4f);
    FTBL.SetParticleEffectVelocity(3, *effect, &velocity, &variance);
    FTBL.SetParticleEffectSize(3, *effect, .03f, .09f);
    FTBL.ResumeParticleEffect(3, *effect);
}
void Wb88AuthorReturn(void) {
    FTBL.HLib_SetCurrentTaskTo(wb88Work.returnCallback);
    switch (wb88Work.scene) {
    case 3:
        FTBL.SetPlayerControlEnabled(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 2:
        EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), -1, 340.8f, 127, 231.8f, 0);
        EVT_AT_SetAng(SHEN_NAME4('R', 'Y', 'O', '_'), -1, 0, 90, 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 0xf085, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 13, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 17, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 71, 0, 0);
        break;
    }
}
void Wb88HideAuthorSubjects(void) {
    FTBL.AT_SetLocalBaseChara(SHEN_NAME4('R', 'Y', 'O', '_'), -1);
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('R', 'U', 'D', 'E'));
    Wb88PrepareAuthorCharacter(SHEN_NAME4('R', 'Y', 'O', '_'));
    Wb88PrepareAuthorCharacter(SHEN_NAME4('S', 'Y', 'E', '_'));
    Wb88PrepareAuthorCharacter(SHEN_NAME4('S', 'R', 'Y', '_'));
    Wb88PrepareAuthorProp(SHEN_NAME4('a', '1', '1', '5'));
    Wb88PrepareAuthorProp(SHEN_NAME4('a', '0', '5', '4'));
    Wb88PrepareAuthorProp(SHEN_NAME4('a', '0', '5', '5'));
    Wb88PrepareAuthorProp(SHEN_NAME4('a', '0', '9', '2'));
    Wb88PrepareAuthorProp(SHEN_NAME4('a', '5', '3', '6'));
    Wb88PrepareAuthorProp(SHEN_NAME4('a', '5', '3', '8'));
    Wb88PrepareAuthorProp(SHEN_NAME4('a', '0', '5', '7'));
    Wb88PrepareAuthorProp(SHEN_NAME4('a', '4', '0', '4'));
    Wb88PrepareAuthorProp(SHEN_NAME4('a', '4', '0', '5'));
    Wb88PrepareAuthorProp(SHEN_NAME4('a', '4', '0', '3'));
    Wb88PrepareAuthorProp(SHEN_NAME4('a', '4', '0', '6'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('K', 'U', 'N', '_'));
}
void Wb88RestoreAuthorSubjects(int includeFourth) {
    Wb88RestoreAuthorCharacter(SHEN_NAME4('R', 'Y', 'O', '_'));
    Wb88RestoreAuthorCharacter(SHEN_NAME4('S', 'Y', 'E', '_'));
    Wb88RestoreAuthorCharacter(SHEN_NAME4('S', 'R', 'Y', '_'));
    Wb88RestoreAuthorProp(SHEN_NAME4('a', '1', '1', '5'));
    Wb88RestoreAuthorProp(SHEN_NAME4('a', '0', '5', '4'));
    Wb88RestoreAuthorProp(SHEN_NAME4('a', '0', '5', '5'));
    if (includeFourth)
        Wb88RestoreAuthorProp(SHEN_NAME4('a', '0', '9', '2'));
    Wb88RestoreAuthorProp(SHEN_NAME4('a', '5', '3', '6'));
    Wb88RestoreAuthorProp(SHEN_NAME4('a', '5', '3', '8'));
    Wb88RestoreAuthorProp(SHEN_NAME4('a', '0', '5', '7'));
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('K', 'U', 'N', '_'));
}
void Wb88PrepareAuthorCharacter(shen_name character) {
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
void Wb88RestoreAuthorCharacter(shen_name character) {
    FTBL.EV_DisableCharacterDisplay(character);
    do {
        FTBL.EV_SetCharaControllerFlags(character, 1, 1);
        FTBL.EV_SetCharaControllerFlags(character, 2, 1);
        FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    } while (0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
void Wb88PrepareAuthorProp(shen_name character) {
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
void Wb88RestoreAuthorProp(shen_name character) {
    FTBL.EV_DisableCharacterDisplay(character);
    do {
        FTBL.EV_SetCharaControllerFlags(character, 1, 1);
        FTBL.EV_SetCharaControllerFlags(character, 2, 1);
        FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    } while (0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif
