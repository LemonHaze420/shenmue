#include "ksht_event_dc.h"

void QueueKshtCloudAuthor(KshtAuthorController *parent) {
    HLibTask *task;
    KshtAuthorLoop *loop;
    kshtLeafEffect = -1;
    kshtBreathEffects[0] = 0xffffffffU;
    kshtBreathEffects[1] = 0xffffffffU;
    if (parent->state == 1)
        SelectKshtCloudPackage(parent->selection);
    if (parent->state == 2) {
        task = FTBL.HLib_EnqueueTaskWithParameter(CloudAuthorCallback, 4, 0x0b, sizeof(KshtAuthorLoop), SHEN_NAME4('0', '5', '1', 'B'));
        loop = (KshtAuthorLoop *)(FTBL.HLib_GetTaskParameter(task));
        loop->parent = parent;
        loop->frame = 0;
        EVT_AT_SetPos(KSHT_RYO, KSHT_INVALID, 0, 0, 0, 0);
        if (parent->selection == 1)
            CreateKshtLeaves(1);
        else if (parent->selection != 7)
            CreateKshtLeaves(0);
        switch (parent->selection) {
        case 0:
            FTBL.EV_LoadCutsceneFromCurrentScene("0510A000");
            FTBL.EV_LoadAudio("0510A000", 0);
            break;
        case 1:
            FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 0);
            FTBL.EV_LoadCutsceneFromCurrentScene("0511A000");
            break;
        case 2:
            FTBL.EV_LoadCutsceneFromCurrentScene("0510A000");
            FTBL.EV_LoadAudio("0510A000", 1);
            break;
        case 3:
            FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 0);
            FTBL.EV_LoadCutsceneFromCurrentScene("0511A000");
            FTBL.EV_LoadAudio("0511A000", 0);
            break;
        case 4:
            FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 0);
            FTBL.EV_LoadCutsceneFromCurrentScene("0511A000");
            FTBL.EV_LoadAudio("0511A000", 2);
            break;
        case 5:
            FTBL.clmdUtil(FTBL.ctrlGetCharaByName(KSHT_SIN), 14);
            {
                FTBL.EV_LoadCutsceneFromCurrentScene("0511A000");
                {
                    unsigned (*f)(const char *, unsigned) = (unsigned (*)(const char *, unsigned))FTBL.EV_LoadAudio;
                    f("0511A000", 3);
                }
            }
            break;
        case 6: {
            FTBL.EV_LoadCutsceneFromCurrentScene("0511A000");
            {
                unsigned (*f)(const char *, unsigned) = (unsigned (*)(const char *, unsigned))FTBL.LoadSoundProgramWithoutSelectedRecord;
                f("0511A000", 3);
            }
        } break;
        case 7:
            FTBL.EV_LoadCutsceneFromCurrentScene("0509A004");
            break;
        default:
            break;
        }
        switch (parent->selection) {
        case 0:
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            FTBL.EV_SetWeatherInstruction(12, 0);
            FTBL.SetMapModelDataDefaultVertexShader();
            FTBL.EV_lightLoad(SHEN_NAME4('l', '1', '0', '2'));
            break;
        case 2:
            FTBL.EV_SetWeatherInstruction(12, 0);
            FTBL.SetMapModelDataDefaultVertexShader();
            FTBL.EV_lightLoad(SHEN_NAME4('l', '1', '0', '1'));
            FTBL.PushGlobalLightingProgram();
            FTBL.SetAllMapFieldDepthSlotsEnabled(0);
            break;
        case 5:
            FTBL.EV_authSceneCtrl(-11);
            FTBL.DebugLogToFileRemoved("dis enable\n");
            kshtAuthorMapLighting[0] = 1;
            kshtAuthorMapLighting[1] = 1;
            FTBL.ExecuteCurrAreaMainFunc_Wrapper(1, kshtAuthorMapLighting);
            break;
        case 3:
        case 6:
            kshtAuthorMapLighting[0] = 1;
            kshtAuthorMapLighting[1] = 1;
            FTBL.ExecuteCurrAreaMainFunc_Wrapper(1, kshtAuthorMapLighting);
            FTBL.SetObjectFlagByIndex(1, 1);
            FTBL.EV_authSceneCtrl(-10);
            break;
        case 7:
            FTBL.EV_authSceneCtrl(-11);
            CreateKshtBreath();
            FTBL.EV_SetWeatherInstruction(12, 0);
            FTBL.SetMapModelDataDefaultVertexShader();
            FTBL.EV_lightLoad(SHEN_NAME4('l', '1', '0', '5'));
            FTBL.PushGlobalLightingProgram();
            break;
        default:
            FTBL.SetMapModelDataDefaultVertexShader();
            FTBL.SetWeatherUpdateEnabledTo(1);
            FTBL.ReinitializeLights(1);
            FTBL.SetLightFlagForIndex(0, 2);
            FTBL.SetLightEntryIndex(0, 1);
            break;
        }
        PrepareKshtCloudCharacters(parent->selection);
        FTBL.EV_authSceneCtrl(kshtAuthorIds[parent->selection]);
        parent->state = 3;
    } else
        parent->state = 2;
}
void SelectKshtCloudPackage(int selection) {
    KshtAuthorController *p = &kshtAuthorController;
    switch (selection) {
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
        p->state = 2;
        break;
    case 1:
        FTBL.EV_SetCinemaBarVisibility(1, 1);
        FTBL.EV_FreeAuthorPak(0, "0509");
        FTBL.EV_FreeAuthorPak(0, "0510");
        FTBL.EV_FreeAuthorPak(0, "0511");
        FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 0);
        FTBL.SetObjectFlagByIndex(0, 0);
        FTBL.SetObjectFlagByIndex(1, 0);
        FTBL.SetObjectFlagByIndex(2, 0);
        FTBL.SetObjectFlagByIndex(3, 0);
        FTBL.SetObjectFlagByIndex(4, 0);
        FTBL.SetObjectFlagByIndex(5, 0);
        EVT_UTL_FreeNPCChara(kshtCompanionList);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "MPK01", 0, 0);
        FTBL.DebugLogToFileRemoved("MPK01 Free!!\n");
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"MAP_KSH3", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        Queue_EVT_UTL_LoadNPCChara_3(kshtParentList, p->task);
        FTBL.SetObjectFlagByIndex(0, 1);
        FTBL.SetObjectFlagByIndex(1, 1);
        FTBL.SetObjectFlagByIndex(2, 1);
        FTBL.SetObjectFlagByIndex(3, 1);
        FTBL.SetObjectFlagByIndex(4, 1);
        FTBL.EV_FreeAuthorPak(1, "0509");
        FTBL.EV_FreeAuthorPak(1, "0510");
        FTBL.EV_FreeAuthorPak(1, "0511");
        FTBL.EventSystemNullsub();
        FTBL.DebugLogToFileRemoved("MAP_KSH3 LOAD and NPC LOAD\n");
        break;
    case 2:
        FTBL.EV_SetCinemaBarVisibility(1, 1);
        FTBL.EV_FreeAuthorPak(0, "0509");
        FTBL.EV_FreeAuthorPak(0, "0510");
        FTBL.EV_FreeAuthorPak(0, "0511");
        FTBL.SetObjectFlagByIndex(0, 0);
        FTBL.SetObjectFlagByIndex(1, 0);
        FTBL.SetObjectFlagByIndex(2, 0);
        FTBL.SetObjectFlagByIndex(3, 0);
        FTBL.SetObjectFlagByIndex(4, 0);
        EVT_UTL_FreeNPCChara(kshtParentList);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "MAP_KSH3", 0, 0);
        FTBL.DebugLogToFileRemoved("MAP_KSH3 Free!!\n");
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"MPK01", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        Queue_EVT_UTL_LoadNPCChara_3(kshtCompanionAndChildList, p->task);
        FTBL.SetObjectFlagByIndex(0, 1);
        FTBL.SetObjectFlagByIndex(1, 1);
        FTBL.SetObjectFlagByIndex(2, 1);
        FTBL.SetObjectFlagByIndex(3, 1);
        FTBL.SetObjectFlagByIndex(4, 0);
        FTBL.SetObjectFlagByIndex(5, 1);
        FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 1);
        FTBL.EV_FreeAuthorPak(1, "0509");
        FTBL.EV_FreeAuthorPak(1, "0510");
        FTBL.EV_FreeAuthorPak(1, "0511");
        FTBL.EventSystemNullsub();
        FTBL.DebugLogToFileRemoved("MPK01 LOAD and NPC LOAD\n");
        break;
    case 7:
        FTBL.EV_FreeAuthorPak(0, "0509");
        FTBL.EV_FreeAuthorPak(0, "0510");
        FTBL.EV_FreeAuthorPak(0, "0511");
        FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 0);
        FTBL.SetObjectFlagByIndex(0, 0);
        FTBL.SetObjectFlagByIndex(1, 0);
        FTBL.SetObjectFlagByIndex(2, 0);
        FTBL.SetObjectFlagByIndex(3, 0);
        FTBL.SetObjectFlagByIndex(4, 0);
        FTBL.SetObjectFlagByIndex(5, 0);
        EVT_UTL_FreeNPCChara(kshtCompanionList);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "MPK01", 0, 0);
        FTBL.DebugLogToFileRemoved("MPK01 Free!!\n");
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"MAP_KSH5", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        Queue_EVT_UTL_LoadNPCChara_3(kshtGuestList, p->task);
        FTBL.SetObjectFlagByIndex(0, 1);
        FTBL.EV_FreeAuthorPak(1, "0509");
        FTBL.EV_FreeAuthorPak(1, "0510");
        FTBL.EV_FreeAuthorPak(1, "0511");
        FTBL.EventSystemNullsub();
        FTBL.DebugLogToFileRemoved("MAP_KSH5 LOAD and NPC LOAD\n");
        break;
    case 102:
        FTBL.EV_FreeAuthorPak(0, "0509");
        FTBL.EV_FreeAuthorPak(0, "0510");
        FTBL.EV_FreeAuthorPak(0, "0511");
        FTBL.SetObjectFlagByIndex(0, 0);
        FTBL.scenCvsCtrlFree(((void *(*)(shen_name))FTBL.GetConverseDataForChara)(SHEN_NAME4('I', 'W', 'A', '_')));
        FTBL.scenCvsCtrlFree(((void *(*)(shen_name))FTBL.GetConverseDataForChara)(SHEN_NAME4('L', 'R', 'Y', '_')));
        EVT_UTL_FreeNPCChara(kshtGuestList);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "MAP_KSH5", 0, 0);
        FTBL.DebugLogToFileRemoved("MAP_KSH5 Free!!\n");
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"MPK01", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        Queue_EVT_UTL_LoadNPCChara_3(kshtCompanionList, p->task);
        FTBL.SetObjectFlagByIndex(0, 1);
        FTBL.SetObjectFlagByIndex(1, 1);
        FTBL.SetObjectFlagByIndex(2, 1);
        FTBL.SetObjectFlagByIndex(3, 1);
        FTBL.SetObjectFlagByIndex(4, 0);
        FTBL.SetObjectFlagByIndex(5, 1);
        FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 1);
        FTBL.EV_FreeAuthorPak(1, "0509");
        FTBL.EV_FreeAuthorPak(1, "0510");
        FTBL.EV_FreeAuthorPak(1, "0511");
        FTBL.EventSystemNullsub();
        FTBL.DebugLogToFileRemoved("MPK01 LOAD and NPC LOAD\n");
        break;
    }
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "MPK00", 0, 0);
}
void CloudAuthorCallback(void *data) {
    KshtAuthorLoop *loop = data;
    Vector3 position;
    Vector3 velocity = {0, .003f, 0};
    int frame = FTBL.EV_authSceneCtrl(-6);
    switch (loop->parent->selection) {
    case 0:
        if (!frame)
            FTBL.SetObjectFlagByIndex(4, 0);
        if (frame <= 480) {
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KSHT_SIN), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KSHT_RYO), 1);
        } else {
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KSHT_SIN), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KSHT_RYO), 0);
        }
        break;
    case 5:
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KSHT_RYO), 1);
        if (frame <= 244)
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KSHT_SIN), 0);
        else
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KSHT_SIN), 1);
        break;
    case 6:
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KSHT_SIN), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KSHT_RYO), 1);
        break;
    }
    if (loop->parent->selection == 7) {
        FTBL.GetCharaPosition(SHEN_NAME4('a', '9', '0', '4'), -1, &position, 0x40000000);
        FTBL.SetParticleEffectPosition(0, kshtBreathEffects[0], &position, &velocity);
        FTBL.GetCharaPosition(SHEN_NAME4('a', '9', '0', '6'), -1, &position, 0x40000000);
        FTBL.SetParticleEffectPosition(0, kshtBreathEffects[1], &position, &velocity);
        switch (frame) {
        case 311:
            FTBL.SuspendParticleEffect(0, kshtBreathEffects[0]);
            FTBL.SuspendParticleEffect(0, kshtBreathEffects[1]);
            break;
        case 801:
            FTBL.SuspendParticleEffect(0, kshtBreathEffects[0]);
            FTBL.SuspendParticleEffect(0, kshtBreathEffects[1]);
            break;
        case 0:
        case 681:
        case 1111:
            FTBL.ResumeParticleEffect(0, kshtBreathEffects[0]);
            FTBL.ResumeParticleEffect(0, kshtBreathEffects[1]);
            break;
        case 1211:
            FTBL.SuspendParticleEffect(0, kshtBreathEffects[0]);
            FTBL.SuspendParticleEffect(0, kshtBreathEffects[1]);
            break;
        }
    }
    if (FTBL.EV_authSceneCtrl(-1))
        return;
    if (kshtLeafEffect != 0xffffffffU)
        FTBL.FreeParticleEffect(3, kshtLeafEffect);
    if (kshtBreathEffects[0] != 0xffffffffU) {
        FTBL.FreeParticleEffect(0, kshtBreathEffects[0]);
        kshtBreathEffects[0] = 0xffffffffU;
    }
    if (kshtBreathEffects[1] != 0xffffffffU) {
        FTBL.FreeParticleEffect(0, kshtBreathEffects[1]);
        kshtBreathEffects[1] = 0xffffffffU;
    }
    RestoreKshtCloudCharacters(loop->parent->selection);
    switch (loop->parent->selection) {
    case 6:
        FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 1);
    case 5:
        FTBL.SetObjectFlagByIndex(1, 1);
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        loop->parent->state = 4;
        break;
    case 7:
        FTBL.SetScreenFilmFade(0, 0, 255, 255, 255, 255, 255, 255, 255);
        loop->parent->state = 4;
        break;
    case 0:
    case 1:
    case 3:
    case 4:
        FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 1);
        FTBL.SetAllMapFieldDepthSlotsEnabled(1);
        FTBL.SetScreenFilmFade(0, 0, 255, 255, 255, 255, 255, 255, 255);
        loop->parent->state = 1;
        ++loop->parent->selection;
        break;
    case 2:
        FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 1);
    default:
        if (loop->parent->selection == 2)
            FTBL.EV_stepSetFlags(243, 0);
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        loop->parent->state = 1;
        ++loop->parent->selection;
        break;
    }
    FTBL.HLib_DestroyCurrentEventTask();
}
void CreateKshtLeaves(signed char alternate) {
    Vector3 position, spawn = {2.5f, .02f, 2.5f}, velocity = {.01f, .015f, .01f}, variance = {.01f, .005f, .01f};
    float height, rate;
    if (!alternate) {
        position.x = 164.66f;
        position.y = 110.4f;
        position.z = 192.4f;
        height = 96.6f;
        rate = .4f;
    } else {
        position.x = 56.1f;
        position.y = 104.4f;
        position.z = 51.9f;
        height = 99.3f;
        rate = .2f;
    }
    kshtLeafEffect = FTBL.CreateFallingParticleEffect(&position, &spawn, 300, rate, 0, "misc", "SHENLEAF.pvr", height);
    FTBL.SetParticleEffectSize(3, kshtLeafEffect, .05f, .05f);
    FTBL.SetParticleEffectVelocity(3, kshtLeafEffect, &velocity, &variance);
    FTBL.ResumeParticleEffect(3, kshtLeafEffect);
}
void SetupKshtCloudAuthor() {
    FTBL.EV_SetNewSceneIndex();
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_FreeAuthorPak(1, "0509");
    FTBL.EV_FreeAuthorPak(1, "0510");
    FTBL.EV_FreeAuthorPak(1, "0511");
}
void CreateKshtBreath(void) {
    Vector3 position = {0}, spawn = {0, .003f, 0}, velocity = {0, .003f, 0}, variance = {0, .003f, 0};
    int i;
    for (i = 0; i < 2; i++) {
        kshtBreathEffects[i] = FTBL.CreateSmokeEffect(&position, &spawn, 40, .08f, 0, 0);
        FTBL.SetSmokeEffectFadeFactor(kshtBreathEffects[i], 10);
        FTBL.SetSmokeEffectFalloff(kshtBreathEffects[i], 144);
        FTBL.SetParticleEffectColour(0, kshtBreathEffects[i], 0, 255, 255, 255);
        FTBL.SetParticleEffectInitialScale(0, kshtBreathEffects[i], .5f);
        FTBL.SetParticleEffectSize(0, kshtBreathEffects[i], .3f, .3f);
        FTBL.SetParticleEffectBirthRate(0, kshtBreathEffects[i], .003f);
        FTBL.SetParticleEffectVelocity(0, kshtBreathEffects[i], &velocity, &variance);
        FTBL.ResumeParticleEffect(0, kshtBreathEffects[i]);
    }
}
void ExitKshtCloudAuthor(KshtAuthorController *parent) {
    Vector3 position = {147.67999f, 100.45f, 205.60001f};
    Vector3i rotation = {0, 55523, 0};
    FTBL.LoadCutsceneAndSoundProgramForArea();
    if (parent->selection != 7)
        FTBL.clmdUtil(FTBL.ctrlGetCharaByName(KSHT_SIN), 0);
    FTBL.EV_SetWeatherInstruction(12, 1);
    FTBL.EV_FreeAuthorPak(0, "0509");
    FTBL.EV_FreeAuthorPak(0, "0510");
    FTBL.EV_FreeAuthorPak(0, "0511");
    FTBL.SetObjectFlagByIndex(0, 1);
    FTBL.SetObjectFlagByIndex(1, 0);
    FTBL.SetObjectFlagByIndex(2, 1);
    FTBL.SetObjectFlagByIndex(3, 1);
    FTBL.SetObjectFlagByIndex(4, 0);
    FTBL.SetObjectFlagByIndex(5, 1);
    if (parent->selection == 6) {
        FTBL.SetObjectFlagByIndex(1, 1);
        EVT_UTL_FreeNPCChara(kshtCompanionList);
        FTBL.EV_AT_SetPos(KSHT_RYO, 0x78000000, &position);
        FTBL.EV_AT_SetAngY_0(KSHT_RYO, 0x78000000, &rotation, 0);

        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 17, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 13, 0);
        FTBL.camCtrlUtil(15, 0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        *parent->result = -1;
        FTBL.HLib_DestroyTask(parent->task);
        FTBL.SetScenarioCharacterTransparency(KSHT_RYO, 1);
        FTBL.SetPlayerGameFlags(5, 1);
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.EV_LoadCutsceneFromCurrentScene("KSH1");
        FTBL.EV_LoadAudio("KSH1_000", 0);
        FTBL.EV_spmBeginSampleExecute(30);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.SetPlayerControlEnabled(1);
    } else if (parent->selection == 7) {
        SelectKshtCloudPackage(102);
        parent->state = 5;
    } else {
        FTBL.npcLockUnlock(SHEN_NAME4('S', 'N', '5', '_'));
        FTBL.npcFree(SHEN_NAME4('S', 'N', '5', '_'));
        *parent->result = -1;
        FTBL.EV_LoadCutsceneFromCurrentScene("KSH1");
        FTBL.EV_LoadAudio("KSH1_000", 0);
        FTBL.EV_spmBeginSampleExecute(30);
        FTBL.HLib_DestroyTask(parent->task);
        FTBL.SetScenarioCharacterTransparency(KSHT_RYO, 1);
        FTBL.SetPlayerGameFlags(5, 1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    }
}
void FinishKshtCloudAuthor(KshtAuthorController *p) {
    *p->result = -1;
    FTBL.HLib_DestroyTask(p->task);
    FTBL.SetScenarioCharacterTransparency(KSHT_RYO, 1);
    FTBL.SetPlayerGameFlags(5, 1);
    FTBL.EV_LoadCutsceneFromCurrentScene("KSH1");
    FTBL.EV_LoadAudio("KSH1_000", 0);
    FTBL.EV_spmBeginSampleExecute(30);
    FTBL.DebugLogToFileRemoved(" 0517 ---7777\n");
}
void PrepareKshtCloudCharacters(int selection) {
    switch (selection) {
    case 0:
        FTBL.DebugLogToFileRemoved("0510-000\n");
        PrepareKshtActor(KSHT_RYO);
        PrepareKshtActor(KSHT_SIN);
        break;
    case 1:
        FTBL.DebugLogToFileRemoved("0510-001\n");
        PrepareKshtActor(SHEN_NAME4('S', 'N', 'P', '_'));
        PrepareKshtActor(SHEN_NAME4('S', 'N', 'M', '_'));
        break;
    case 2:
        FTBL.DebugLogToFileRemoved("0510-002\n");
        PrepareKshtActor(KSHT_RYO);
        PrepareKshtActor(KSHT_SIN);
        PrepareKshtProp(SHEN_NAME4('a', '2', '4', '6'));
        PrepareKshtProp(SHEN_NAME4('a', '3', '4', '9'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '2', '4', '6'));
        break;
    case 3:
    case 5:
    case 6:
        FTBL.DebugLogToFileRemoved("0510-356\n");
        PrepareKshtProp(SHEN_NAME4('a', 'b', '0', '9'));
        PrepareKshtProp(SHEN_NAME4('a', '7', '2', '6'));
        PrepareKshtProp(SHEN_NAME4('a', '7', '2', '8'));
        FTBL.ApplyCharacterGeometryLighting(FTBL.ctrlGetCharaByName(SHEN_NAME4('a', 'b', '0', '9')), 1);
        FTBL.ApplyCharacterGeometryLighting(FTBL.ctrlGetCharaByName(SHEN_NAME4('a', '7', '2', '6')), 1);
        FTBL.ApplyCharacterGeometryLighting(FTBL.ctrlGetCharaByName(SHEN_NAME4('a', '7', '2', '8')), 1);
        FTBL.charaSetDisplayEnabledFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('a', '7', '2', '6')), 0);
        FTBL.charaSetDisplayEnabledFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('a', '7', '2', '8')), 0);
        PrepareKshtActor(KSHT_RYO);
        PrepareKshtActor(KSHT_SIN);
        break;
    case 4:
        FTBL.DebugLogToFileRemoved("0510-004\n");
        FTBL.EV_DisableCharacterDisplay(KSHT_SIN);
        PrepareKshtActor(SHEN_NAME4('S', 'N', '5', '_'));
        PrepareKshtProp(SHEN_NAME4('a', '3', '4', '5'));
        break;
    case 7:
        PrepareKshtActor(SHEN_NAME4('I', 'W', 'A', '_'));
        PrepareKshtActor(SHEN_NAME4('L', 'R', 'Y', '_'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '0', '4'));
        PrepareKshtProp(SHEN_NAME4('a', 'b', '2', '1'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '3', '2'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '0', '6'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '0', '8'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '1', '8'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '2', '0'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '1', '2'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '1', '4'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '1', '6'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '0', '2'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '0', '0'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '1', '0'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '3', '8'));
        PrepareKshtProp(SHEN_NAME4('a', '9', '4', '0'));
        break;
    default:
        break;
    }
}
void RestoreKshtCloudCharacters(int selection) {
    switch (selection) {
    case 0:
        RestoreKshtActor(KSHT_RYO);
        RestoreKshtActor(KSHT_SIN);
        break;
    case 2:
        RestoreKshtActor(KSHT_RYO);
        RestoreKshtActor(KSHT_SIN);
        RestoreKshtProp(SHEN_NAME4('a', '2', '4', '6'));
        RestoreKshtProp(SHEN_NAME4('a', '3', '4', '9'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '2', '4', '6'));
        break;
    case 3:
    case 5:
    case 6:
        RestoreKshtActor(KSHT_RYO);
        RestoreKshtActor(KSHT_SIN);
        RestoreKshtProp(SHEN_NAME4('a', 'b', '0', '9'));
        RestoreKshtProp(SHEN_NAME4('a', '7', '2', '6'));
        RestoreKshtProp(SHEN_NAME4('a', '7', '2', '8'));
        break;
    case 1:
        RestoreKshtActor(SHEN_NAME4('S', 'N', 'P', '_'));
        RestoreKshtActor(SHEN_NAME4('S', 'N', 'M', '_'));
        break;
    case 4:
        RestoreKshtActor(SHEN_NAME4('S', 'N', '5', '_'));
        FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('S', 'N', '5', '_'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('S', 'N', '5', '_'));
        RestoreKshtProp(SHEN_NAME4('a', '3', '4', '5'));
        break;
    case 7:
        RestoreKshtActor(SHEN_NAME4('I', 'W', 'A', '_'));
        RestoreKshtActor(SHEN_NAME4('L', 'R', 'Y', '_'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '0', '4'));
        RestoreKshtProp(SHEN_NAME4('a', 'b', '2', '1'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '3', '2'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '0', '6'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '0', '8'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '1', '8'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '2', '0'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '1', '2'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '1', '4'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '1', '6'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '0', '2'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '0', '0'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '1', '0'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '3', '8'));
        RestoreKshtProp(SHEN_NAME4('a', '9', '4', '0'));
        break;
    default:
        break;
    }
}
