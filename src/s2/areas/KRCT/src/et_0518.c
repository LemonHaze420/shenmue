#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/KRCT/src/krct.h"

unsigned short krctFirePalette[16] = {785, 785, 1041, 1297, 1554, 1810, 2610, 2866, 2882, 3152, 3440, 3696, 3712, 4000, 4035, 4054};
int krctTorchReserved[3] = {0, 0, 0};
float krctFireHeight = 0.3f;
unsigned int krctFire __attribute__((section(".bss")));
unsigned int krctHandFire __attribute__((section(".bss")));

void BeginTorchConversation(KrctAuthorWork *work) {
    HLibTask *task;
    KrctAuthorLoopWork *loop;
    task = FTBL.HLib_EnqueueTaskWithParameter(TorchConversationLoop, 4, 11, sizeof(KrctAuthorLoopWork), TASK_EVNT);
    loop = FTBL.HLib_GetTaskParameter(task);
    loop->parent = work;
    loop->frame = 0;
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.clmdUtil(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 11);
    FTBL.EV_authSceneCtrl(SHEN_NAME4('A', '1', '8', '0'));
    work->state = 2;
}

void TorchConversationLoop(void *data) {
    KrctAuthorLoopWork *loop = data;
    unsigned short frame;
    Vector3 root, position = {0, .03f, 0};
    Vector3i rotation;
    frame = FTBL.EV_authSceneCtrl(-6);
    switch (frame) {
    case 0:
        frame = 0;
        FTBL.SetLightSceneIntensity(27, krctFireHeight);
        break;
    case 1003:
        FTBL.ResumeParticleEffect(4, krctHandFire);
        break;
    case 1150:
        FTBL.ResumeParticleEffect(4, krctFire);
        FTBL.SuspendParticleEffect(4, krctHandFire);
        FTBL.SetPlayerGameFlags(4, 0);
        break;
    case 1240:
        FTBL.SetFireFalloffScalar(krctFire, -.27058825f);
        FTBL.SetParticleEffectSize(4, krctFire, .27450982f, .50980395f);
        break;
    case 2679:
        FTBL.SetLightEntryIndex(32, 1);
        FTBL.ResumeParticleEffect(4, krctHandFire);
        break;
    }
    if (frame >= 624) {
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KRCT_RYO), 1);
    } else {
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 0);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KRCT_RYO), 0);
    }
    if ((unsigned short)(frame - 1240) < 260) {
        krctFireHeight += .0015384615f;
        FTBL.SetLightSceneIntensity(27, krctFireHeight);
    } else if (frame == 1500) {
        krctFireHeight = .6f;
        FTBL.SetLightSceneIntensity(27, krctFireHeight);
    }
    FTBL.GetCharaPosition(SHEN_NAME4('a', '4', '3', '5'), -1, &root, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(SHEN_NAME4('a', '4', '3', '5'), &rotation, 0x40000000);
    FTBL.ApplyScenarioTranslationAndRotation(&root, &rotation, &position);
    FTBL.SetParticleEffectPosition(4, krctHandFire, &position, &position);
    if ((unsigned short)(frame - 1003) < 67 || frame > 2678)
        FTBL.SetLightRuntimePosition(32, &root);
    else if (frame == 1070) {
        root.x = 154.5f;
        root.y = 101.69f;
        root.z = 392.75f;
        FTBL.SetLightRuntimePosition(32, &root);
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.SetPlayerGameFlags(4, 0);
        RestoreTorchCharacters();
        loop->parent->state = 4;
        FTBL.HLib_DestroyCurrentEventTask();
    }
}

void PrepareTorchConversation(int selection) {
    Vector3 position = {154.78f, 100.14f, 392.16f};
    krctFire = FTBL.CreateFireEffect(&position, .5f, .5f, 0, 0);
    FTBL.SetFirePalette(krctFire, krctFirePalette);
    FTBL.SetFireFalloff(krctFire, 3.1764705f, 6.7843137f, .7058824f);
    FTBL.SetFireFalloffScalar(krctFire, -.29803923f);
    FTBL.SetParticleEffectSize(4, krctFire, .50980395f, 1.0196079f);
    FTBL.SetParticleEffectPosition(4, krctFire, &position, &position);
    krctHandFire = FTBL.CreateFireEffect(&position, .5f, .5f, 0, 0);
    FTBL.SetFirePalette(krctHandFire, krctFirePalette);
    FTBL.SetFireFalloffScalar(krctHandFire, -.05f);
    FTBL.SetFireFalloff(krctHandFire, 3.14f, 4.94f, .78f);
    FTBL.SetParticleEffectSize(4, krctHandFire, .025f, .05f);
    FTBL.EV_LoadCutsceneFromCurrentScene("0518A000");
    FTBL.EV_SetWeatherInstruction(12, 0);
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.EV_lightLoad(SHEN_NAME4('l', '1', '8', '0'));
    FTBL.PushGlobalLightingProgram();
    FTBL.SetDefaultVSByIndex(4);
}

void FinishTorchConversation(KrctAuthorWork *work) {
    FTBL.clmdUtil(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 0);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KRCT_SHENHUA), 0);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KRCT_RYO), 0);
    FTBL.EV_SetWeatherInstruction(12, 1);
    FTBL.SuspendParticleEffect(4, krctFire);
    FTBL.SuspendParticleEffect(4, krctHandFire);
    FTBL.FreeParticleEffect(4, krctFire);
    FTBL.FreeParticleEffect(4, krctHandFire);
    *work->result = -1;
    FTBL.HLib_DestroyTask(work->task);
    FTBL.ProcessAicaCommand(0xaa0, 1);
}

void ConfigureTorchCharacters(void) {
    SuspendCharacter(KRCT_RYO);
    SuspendCharacter(KRCT_SHENHUA);
    SuspendProp(SHEN_NAME4('a', '0', '1', '6'));
    SuspendProp(SHEN_NAME4('a', '4', '3', '5'));
    SuspendProp(SHEN_NAME4('a', '4', '6', '6'));
    SuspendProp(SHEN_NAME4('a', '4', '6', '8'));
    SuspendProp(SHEN_NAME4('a', '4', '7', '0'));
}

void RestoreTorchCharacters(void) {
    RestoreCharacter(KRCT_RYO);
    RestoreCharacter(KRCT_SHENHUA);
    RestoreProp(SHEN_NAME4('a', '4', '3', '5'));
    RestoreProp(SHEN_NAME4('a', '4', '6', '6'));
    RestoreProp(SHEN_NAME4('a', '4', '6', '8'));
    RestoreProp(SHEN_NAME4('a', '4', '7', '0'));
}
#endif
