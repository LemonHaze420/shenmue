#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/WB88/src/wb88.h"
void Wb88SetupRyo(void) {
    Vector3 position = {0, 0, 3};
    Vector3i rotation = {0, 0, 0};
    register shen_name character __asm__("r8");
    FTBL.AT_SetLocalBaseChara(RYO, DUMMY);
    FTBL.EV_EnableCharacterDisplay(RYO);
    character = RYO;
    SHENMUE_EVENT_USE(character);
    do {
        FTBL.EV_SetCharaControllerFlags(character, 1, 0);
        FTBL.EV_SetCharaControllerFlags(character, 2, 0);
        FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    } while (0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
    FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(character));
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(character), 1, 0, 0);
    FTBL.EV_AT_SetPos(character, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(character, 0x38000000, &rotation, 0);
    FTBL.SetFaceFlagsForChara(FTBL.ctrlGetCharaByName(character), 1);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(character), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(character), 0, wb88HandPoseCommands[24], 0);
}
void Wb88SkipOpening(void) {
    Vector3 position = {0, 0, 3};
    Vector3i rotation = {0, 0, 0};
    Wb88SetupRyo();
    FTBL.EV_AT_SetPos(RYO, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(RYO, 0x38000000, &rotation, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 17, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 6, 2);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0x100b, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 13, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 0, 0);
    FTBL.EV_DisableCharacterDisplay(RUDE);
    FTBL.EVS_LoopCamera(1018, 0, 0);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    if (FTBL.EV_GetShenmueFlag(163) && FTBL.EV_GetShenmueFlag(1124))
        EVT_AT_SetSound(3104, 180);
    FTBL.HLib_SetCurrentTaskTo(Wb88MainInit);
    FTBL.HLib_SetupTaskDelay(300);
}
void Wb88StartReplay(int replay) {
    Vector3 position;
    Wb88SetupRyo();
    if (!replay) {
        Wb88AttachCaughtLeaves();
        wb88Work.alphaMode = 1;
    } else
        wb88Work.alphaMode = 2;
    FTBL.Loop3DSoundEffect(959);
    FTBL.Loop3DSoundEffect(961);
    FTBL.GetCurrentControlInput(6);
    FTBL.GetCharaPosition(wb88LeafNames[wb88Work.selected], -1, &position, 0x40000000);
    wb88Work.replay = replay;
    FTBL.SetLoadingBusy();
    FTBL.CheckHelpIcon(0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(Wb88Replay);
    FTBL.HLib_SetupTaskDelay(Wb88PlayReplay(replay));
}
int Wb88PlayReplay(int index) {
    int duration, i;
    if (index < 4) {
        FTBL.EVS_LoopCamera(wb88Shots[index].camera, DUMMY, DUMMY);
        FTBL.LoadBlurModelForCharacter_0(RYO, 0, 1);
        EVT_AT_DispBlur(RYO, 4, 7, 3, 0, 27, 0);
        if (index & 1) {
            duration = (int)(wb88Shots[index].end - wb88Shots[index].begin);
            if (wb88Work.entry == 2)
                duration += 31;
            else if ((!wb88Work.round && FTBL.EV_GetShenmueFlag(47)) || wb88Work.round == 2)
                duration += 34;
            else
                duration += 61;
            EVT_AT_SetPoint(RYO, RYO, 14, 5, 0, 0, duration, 0x40000000);
        } else {
            EVT_AT_SetPoint(RYO, RYO, 14, 5, 0, 0, (int)(wb88Shots[index].end - wb88Shots[index].begin), 0x40000000);
        }
        FTBL.Loop3DSoundEffect(555);
        for (i = wb88Work.reserved600; i--;)
            EVT_AT_SetSound(554, i * 2 + 6);
    } else {
        FTBL.EVS_LoopCamera(FTBL.shenGetRandomInt32(3) + wb88Shots[index].camera, DUMMY, DUMMY);
        FTBL.LoadBlurModelForCharacter_0(RYO, 0, 1);
        if (index < 6)
            EVT_AT_DispBlur(RYO, 4, 7, 3, 0, 15, 0);
        else
            EVT_AT_DispBlur(RYO, 4, 7, 3, 0, 5, 0);
        EVT_AT_SetSound(962, 10);
    }
    FTBL.EV_EnableCharacterDisplay(RYO);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), wb88Shots[index].animation, 0);
    FTBL.SetMotionRegionEvalTime(FTBL.scenFindMotionwork(RYO), wb88Shots[index].begin, 0);
    if (index < 4) {
        FTBL.SetMotionLayerEndFrame(FTBL.scenFindMotionwork(RYO), wb88Shots[index].end, 0);
        Wb88GoodVoice(index);
    } else {
        Queue_EVT_AT_CtrlHandUp_1(RYO, 0, wb88HandPoseCommands[0], 40, 70);
        Queue_EVT_AT_CtrlHandUp_1(RYO, 0, wb88HandPoseCommands[1], 20, 85);
        Wb88BadVoice(index);
    }
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 17, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 13, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 0, 0);
    FTBL.EV_DisableCharacterDisplay(RUDE);
    return (int)(wb88Shots[index].end - wb88Shots[index].begin);
}
void Wb88Replay(void *data) {
    if (wb88Shots[wb88Work.replay].next) {
        wb88Work.replay++;
        FTBL.HLib_SetupTaskDelay(Wb88PlayReplay(wb88Work.replay));
        EVT_AT_SetSound(963, 55);
    } else {
        FTBL.figpSetFlagModesFor(RYO, 2, 1);
        if (wb88Work.replay < 4) {
            switch (wb88Work.entry) {
            case 0:
                wb88Work.round++;
                FTBL.HLib_SetCurrentTaskTo(Wb88AuthorCheck);
                if (FTBL.EV_GetShenmueFlag(47))
                    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                FTBL.HLib_SetupTaskDelay(30);
                break;
            case 1:
                wb88Work.round++;
                FTBL.HLib_SetCurrentTaskTo(Wb88AuthorCheck);
                if (FTBL.EV_GetShenmueFlag(47))
                    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                FTBL.HLib_SetupTaskDelay(30);
                break;
            case 2:
            default:
                if (FTBL.EV_GetShenmueFlag(163) && wb88Work.duckCaught) {
                    FTBL.HLib_SetCurrentTaskTo(Wb88Auto1);
                    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                    FTBL.HLib_SetupTaskDelay(30);
                } else {
                    FTBL.HLib_SetCurrentTaskTo(Wb88MainInit);
                    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                    FTBL.HLib_SetupTaskDelay(30);
                }
                break;
            }
        } else {
            wb88Work.round = 0;
            FTBL.HLib_SetCurrentTaskTo(Wb88MainInit);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_SetupTaskDelay(30);
        }
    }
}
void Wb88AuthorCheck(void *data) {
    switch (wb88Work.round) {
    case 1:
        if (FTBL.EV_GetShenmueFlag(47)) {
            wb88Work.round = 0;
            FTBL.EV_stepSetFlags(47, 0);
            Wb88BeginAuthor(4, Wb88MainInit);
        } else {
            FTBL.HLib_SetCurrentTaskTo(Wb88MainInit);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_SetupTaskDelay(30);
        }
        break;
    case 2:
        FTBL.HLib_SetCurrentTaskTo(Wb88MainInit);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetupTaskDelay(30);
        break;
    default:
        Wb88BeginAuthor(1, Wb88Exit);
        switch (wb88Work.entry) {
        case 0:
            FTBL.EV_stepSetFlags(162, 0);
        case 1:
            FTBL.EV_stepSetFlags(710, 0);
            FTBL.EV_stepSetFlags(575, 0);
            break;
        }
        break;
    }
}
void Wb88Auto1(void *data) {
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_EnsureCharacterDraw(DUCK);
    FTBL.EV_EnableCharacterDisplay(DUCK);
    FTBL.ConfigureScenarioNodeMotion(DUCK, 7426, 0, 32767, 0, 1, 0);
    FTBL.ConfigureScenarioNodeMotion(DUCK, 0, -1, -1, -1, 32767, 4);
    EVT_AT_SetCam(1100, DUMMY, DUMMY, 0, 0, 0);
    EVT_AT_SetCam(1110, DUMMY, DUMMY, 0, 0, 120);
    EVT_AT_SetCam(1120, DUMMY, DUMMY, 0, 0, 420);
    EVT_AT_SetVoice("0037A056", 60);
    EVT_AT_SetSound(1109, 300);
    EVT_AT_SetSound(3104, 360);
    EVT_AT_SetVoice("0037A057", 330);
    EVT_AT_SetPoint(RYO, RYO, 14, 5, 0, 0, 270, 0x20000000);
    EVT_AT_SetPoint(RYO, DUCK, -1, 1, 0, 300, 120, 0x20000000);
    EVT_AT_KsIcon_Enqueue(65535, 461, WB88_CANCEL_DUCK_ICON, 65535, 10800, 65535, 2, 420);
    FTBL.HLib_SetCurrentTaskTo(Wb88Auto2);
    FTBL.HLib_SetupTaskDelay(420);
}
void Wb88Auto2(void *data) {
    Vector3 position;
    if (!FTBL.GetShouldRenderIcons(2)) {
        if (FTBL.shenGetCtrlSpeakIconFlag() == 461) {
            do {
                FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                FTBL.HLib_SetCurrentTaskTo(Wb88Auto3);
                FTBL.HLib_SetupTaskDelay(30);
            } while (0);
        } else {
            FTBL.HLib_SetCurrentTaskTo(Wb88Exit);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_SetupTaskDelay(30);
        }
    }
    FTBL.GetCharaPosition(DUCK, -1, &position, 0x40000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(RYO), &position, 1280);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(RYO), 0, 3);
}
void Wb88Auto3(void *data) {
    Vector3 position = {.1244f, 0, 2.89f};
    int i;
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(RYO), 0, 0);
    for (i = 20; i--;)
        Wb88SetupLeaf(i);
    EVT_AT_SetCam(1130, DUMMY, DUMMY, 0, 0, 0);
    FTBL.EV_AT_SetPos(RYO, 0x38000000, &position);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 13, 0);
    EVT_AT_SetMot(RYO, 306, 0, 1, 0, 0);
    EVT_AT_SetVoice("0037A038", 30);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(Wb88Auto4);
    FTBL.HLib_SetupTaskDelay(60);
}
void Wb88Auto4(void *data) {
    int frames;
    EVT_AT_DispBlur(RYO, 1, 7, 3, 0, 70, 20);
    EVT_AT_SetCamRot(.5f, .2f, .5f, 17);
    EVT_AT_SetCamRot(.3f, .3f, .4f, 44);
    EVT_AT_SetCamRot(.5f, .5f, .4f, 58);
    EVT_AT_SetSound(1109, 17);
    EVT_AT_SetSound(1109, 45);
    EVT_AT_SetSound(1109, 59);
    EVT_AT_SetSound(1821, 10);
    EVT_AT_SetSound(1821, 37);
    EVT_AT_SetSound(1821, 50);
    EVT_AT_SetCam(1150, DUMMY, DUMMY, 0, 0, 0);
    EVT_AT_SetCam(1151, DUMMY, DUMMY, 0, 0, 165);
    EVT_AT_SetVoice("0037A045", 130);
    frames = EVT_AT_SetMot(RYO, 155, 0, 1, 0, 0);
    Queue_EVT_AT_CtrlHandUp_1(RYO, 0, wb88HandPoseCommands[1], 18, 15);
    Queue_EVT_AT_CtrlHandUp_1(RYO, 1, wb88HandPoseCommands[1], 18, 15);
    EVT_AT_SetPoint(RYO, RYO, -1, 5, 0, 0, 0, 0x10000000);
    EVT_AT_SetPoint(RYO, DUCK, -1, 5, 0, 120, frames + 407, 0x40000000);
    FTBL.HLib_SetCurrentTaskTo(Wb88Auto5A);
    FTBL.HLib_SetupTaskDelay(frames + 120);
}
void Wb88Auto5A(void *data) {
    EVT_AT_SetSound(3099, 0);
    EVT_AT_SetVoice("0037A044", 20);
    FTBL.HLib_SetCurrentTaskTo(Wb88Auto5);
    FTBL.HLib_SetupTaskDelay(40);
}
void Wb88Auto5(void *data) {
    Vector3 position = {331.8402f, 130, 232.832f};
    Vector3i rotation = {4551, 58345, 3640};
    EVT_AT_SetMot(RYO, 306, 0, 1, 0, 0);
    FTBL.EV_AT_SetPos(DUCK, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(DUCK, 0x38000000, &rotation, 0);
    FTBL.ConfigureScenarioNodeMotion(DUCK, 7427, 0, 32767, 0, 1, 0);
    FTBL.ConfigureScenarioNodeMotion(DUCK, 0, -1, -1, -1, 32767, 4);
    wb88DuckFallVelocity = 0;
    wb88DuckFallAcceleration = .01f;
    EVT_AT_SetSound(3101, 3);
    EVT_AT_SetSound(3104, 0);
    EVT_AT_SetCam(1160, DUMMY, DUMMY, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(Wb88Auto6);
}
void Wb88Auto6(void *data) {
    Vector3 position;
    Vector3i rotation = {0, 1001, 0};
    FTBL.GetCharaPosition(DUCK, -1, &position, 0);
    wb88DuckFallVelocity += wb88DuckFallAcceleration;
    position.y -= wb88DuckFallVelocity;
    if (position.y <= 127.13f) {
        EVT_AT_SetSound(3100, 0);
        position.y = 127.13f;
        FTBL.HLib_SetCurrentTaskTo(Wb88Auto7);
        FTBL.EV_AT_SetAngY_0(DUCK, 0x38000000, &rotation, 0);
        FTBL.ConfigureScenarioNodeMotion(DUCK, 7425, 0, 32767, 0, 1, 0);
        FTBL.ConfigureScenarioNodeMotion(DUCK, 0, -1, -1, -1, 32767, 4);
        FTBL.EV_stepSetFlags(1124, 0);
        EVT_AT_SetCam(1140, DUMMY, DUMMY, 0, 0, 0);
        EVT_AT_SetVoice("0037A042", 210);
        FTBL.HLib_SetupTaskDelay(330);
    }
    FTBL.EV_AT_SetPos(DUCK, 0x38000000, &position);
}
void Wb88Auto7(void *data) {
    FTBL.HLib_SetCurrentTaskTo(Wb88Exit);
    FTBL.StopScenarioNodeMotion(DUCK);
    FTBL.AddInventoryItem(80, 1, 1);
    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.HLib_SetupTaskDelay(60);
    FTBL.ProcessAicaCommand(0xaa0, 30);
}
void Wb88GoodVoice(unsigned replay) {
    if (!(replay & 1))
        return;
    if (FTBL.EV_GetShenmueFlag(163) && wb88Work.duckCaught) {
        EVT_AT_SetVoice("0037A044", 12);
        return;
    }
    switch ((int)FTBL.shenGetRandomInt32(3)) {
    case 0:
        EVT_AT_SetVoice("0037A041", 12);
        break;
    case 1:
        EVT_AT_SetVoice("0037A042", 12);
        break;
    default:
        EVT_AT_SetVoice("0037A043", 12);
        break;
    }
    if (FTBL.EV_GetShenmueFlag(710)) {
        if (!wb88Work.round) {
            if (!FTBL.shenGetRandomInt32(2))
                EVT_AT_SetVoice("0037A047", 70);
            else
                EVT_AT_SetVoice("0037A048", 70);
        } else if (wb88Work.round == 1) {
            if (!FTBL.shenGetRandomInt32(2))
                EVT_AT_SetVoice("0037A049", 70);
            else
                EVT_AT_SetVoice("0037A050", 70);
        }
    }
}
void Wb88BadVoice(int replay) {
    int first = FTBL.shenGetRandomInt32(3);
    switch (first) {
    case 0:
        EVT_AT_SetVoice("0037A045", 12);
        break;
    case 1:
        EVT_AT_SetVoice("0037A046", 12);
        break;
    default:
        EVT_AT_SetVoice("0037A044", 12);
        break;
    }
    if (FTBL.EV_GetShenmueFlag(710)) {
        if (wb88Work.round == 2) {
            int second = FTBL.shenGetRandomInt32(2);
            if (!first)
                second = 1;
            if (!second)
                EVT_AT_SetVoice("0037A051", 70);
            else
                EVT_AT_SetVoice("0037A052", 70);
        } else {
            switch ((int)FTBL.shenGetRandomInt32(3)) {
            case 0:
                EVT_AT_SetVoice("0037A053", 70);
                break;
            case 1:
                EVT_AT_SetVoice("0037A054", 70);
                break;
            default:
                EVT_AT_SetVoice("0037A055", 70);
                break;
            }
        }
    } else {
        switch ((int)FTBL.shenGetRandomInt32(3)) {
        case 0:
            EVT_AT_SetVoice("0037A053", 70);
            break;
        case 1:
            EVT_AT_SetVoice("0037A054", 70);
            break;
        default:
            EVT_AT_SetVoice("0037A055", 70);
            break;
        }
    }
}
float wb88DuckFallVelocity, wb88DuckFallAcceleration;
#endif
