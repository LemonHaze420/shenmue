#include "ksht_event_dc.h"

void StartKshtSubtitles() {
    subtitleState.task = FTBL.HLib_EnqueueTaskWithoutParameter(KshtSubtitleCallback, 4, 0x0b, (int)(SHEN_NAME4('k', 's', 'h', 'S')));
    subtitleState.read = 0;
    subtitleState.write = 0;
    subtitleState.count = 0;
    subtitleState.active = 0;
    subtitleState.countdown = 0;
    {
        int i;
        for (i = 0; i < 16; i++) {
            subtitleState.messages[i] = 0;
            subtitleState.delays[i] = 0;
        }
    }
}
void QueueKshtSerif(int message, int delay) {
    if (subtitleState.count < 16) {
        ++subtitleState.count;
        subtitleState.messages[subtitleState.write] = message;
        subtitleState.delays[subtitleState.write] = delay;
        subtitleState.write = (subtitleState.write + 1) & 15;
    }
}
void KshtSubtitleCallback(void *data) {
    if (subtitleState.active == 1) {
        if (subtitleState.delays[subtitleState.read]) {
            --subtitleState.delays[subtitleState.read];
            return;
        }
        --subtitleState.countdown;
        if (FTBL.GetCurrentControlInput(1) & 0x600)
            subtitleState.countdown = 0;
        if (subtitleState.countdown > 0)
            return;
        FTBL.ctrlStopSubtitles();
        --subtitleState.count;
        subtitleState.active = 0;
        subtitleState.read = (subtitleState.read + 1) & 15;
    } else if (subtitleState.count) {
        subtitleState.active = 1;
        subtitleState.countdown = subtitles[subtitleState.messages[subtitleState.read]].frames;
        FTBL.dbgPrintEventMessage(subtitles[subtitleState.messages[subtitleState.read]].text);
    }
}
void KshtStartTalk(void *data) {
    talkCallbacks[scene.selection * 2](data);
    FTBL.HLib_SetCurrentTaskTo(talkCallbacks[scene.selection * 2 + 1]);
}
void SetupKshtConversationPose(void) {
    FTBL.EV_AT_SetPos(KSHT_DUMMY, 0x78000000, &POSE(0).position);
    FTBL.EV_AT_SetAngY_0(KSHT_DUMMY, 0x78000000, &POSE(0).rotation, 0);
    FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 0);
    FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 3, 0);
    FTBL.AT_SetLocalBaseChara(KSHT_RYO, KSHT_DUMMY);
    FTBL.EV_AT_SetPos(KSHT_RYO, 0x38000000, &POSE(1).position);
    FTBL.EV_AT_SetAngY_0(KSHT_RYO, 0x38000000, &POSE(1).rotation, 0);

    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 13, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KSHT_RYO), POSE(1).motion, 0);
    FTBL.SetMotionLayerLoopStartTime(FTBL.scenFindMotionwork(KSHT_RYO), POSE(1).time, 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KSHT_RYO), 1, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 3, 2);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(KSHT_RYO), 1);
    FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(KSHT_RYO));
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(KSHT_RYO), 1, 0, 0);
    FTBL.SetFaceFlagsForChara(FTBL.ctrlGetCharaByName(KSHT_RYO), 0);
    FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(KSHT_RYO), 0, 0, 1);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_RYO), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_RYO), 1, 1, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KSHT_RYO), 0, kshtDefaultHand, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KSHT_RYO), 1, kshtDefaultHand, 0);
    FTBL.EV_SetCharaControllerFlags(KSHT_SIN, 2, 0);
    FTBL.EV_SetCharaControllerFlags(KSHT_SIN, 3, 0);
    FTBL.AT_SetLocalBaseChara(KSHT_SIN, KSHT_DUMMY);
    FTBL.EV_AT_SetPos(KSHT_SIN, 0x38000000, &POSE(2).position);
    FTBL.EV_AT_SetAngY_0(KSHT_SIN, 0x38000000, &POSE(2).rotation, 0);

    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_SIN), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_SIN), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_SIN), 13, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KSHT_SIN), POSE(2).motion, 0);
    FTBL.SetMotionLayerLoopStartTime(FTBL.scenFindMotionwork(KSHT_SIN), POSE(2).time, 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KSHT_SIN), 1, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_SIN), 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_SIN), 3, 2);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(KSHT_SIN), 1);
    FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(KSHT_SIN));
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(KSHT_SIN), 1, 0, 0);
    FTBL.SetFaceFlagsForChara(FTBL.ctrlGetCharaByName(KSHT_SIN), 0);
    FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(KSHT_SIN), 0, 0, 1);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_SIN), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_SIN), 1, 1, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KSHT_SIN), 0, kshtDefaultHand, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KSHT_SIN), 1, kshtDefaultHand, 0);
    FTBL.EVS_LoopCamera(kshtCameraIds[scene.selection], KSHT_DUMMY, KSHT_DUMMY);
}
void SetupKshtPlayerPose(void) {
    FTBL.EV_AT_SetPos(KSHT_DUMMY, 0x78000000, &POSE(0).position);
    FTBL.EV_AT_SetAngY_0(KSHT_DUMMY, 0x78000000, &POSE(0).rotation, 0);
    FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 0);
    FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 3, 0);
    FTBL.AT_SetLocalBaseChara(KSHT_RYO, KSHT_DUMMY);
    FTBL.EV_AT_SetPos(KSHT_RYO, 0x38000000, &POSE(1).position);
    FTBL.EV_AT_SetAngY_0(KSHT_RYO, 0x38000000, &POSE(1).rotation, 0);

    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 13, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KSHT_RYO), POSE(1).motion, 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KSHT_RYO), 1, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 3, 2);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(KSHT_RYO), 1);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 6, 2);
    FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(KSHT_RYO));
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(KSHT_RYO), 1, 0, 0);
    FTBL.SetFaceFlagsForChara(FTBL.ctrlGetCharaByName(KSHT_RYO), 0);
    FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(KSHT_RYO), 0, 0, 1);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_RYO), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_RYO), 1, 1, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KSHT_RYO), 0, kshtDefaultHand, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KSHT_RYO), 1, kshtDefaultHand, 0);
}
void KshtEyeCallback(void *data) {
    KshtEyeRequest *r = data;
    FTBL.AT_SetEyeCtrl(FTBL.ctrlGetCharaByName(r->character), r->frames, r->left, r->right);
    if (r->cleanup)
        FTBL.HLib_DestroyCurrentTask();
}
void QueueKshtEye(shen_name actor, float frame, float right, float left, int delay) {
    if (delay) {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(KshtEyeCallback, 6, 11, sizeof(KshtEyeRequest), SHEN_NAME4('E', 'V', 'N', 'T'));
        KshtEyeRequest *r;
        if (delay > 0)
            FTBL.HLib_SetupTimedTask(task, delay);
        r = FTBL.HLib_GetTaskParameter(task);
        r->cleanup = 1;
        r->character = actor;
        r->frames = frame;
        r->right = right;
        r->left = left;
    } else {
        KshtEyeRequest r;
        r.cleanup = 0;
        r.character = actor;
        r.frames = frame;
        r.right = right;
        r.left = left;
        KshtEyeCallback(&r);
    }
}
void StartKshtZodiacConversation(void *data) {
    SetupKshtConversationPose();
    EVT_AT_SetVoice("0521A005", 10);
    EVT_AT_SetVoice("0521B007", 70);
    EVT_AT_SetVoice("0521A006", 160);
    EVT_AT_SetVoice("0521B008", 280);
    EVT_AT_SetVoice("0521B009", 370);
    EVT_AT_SetVoice("0521A007", 490);
    EVT_AT_SetVoice("0521B010", 550);
    EVT_AT_SetVoice("0521A008", 730);
    EVT_AT_SetCam(210, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 60);
    EVT_AT_SetCam(220, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 280);
    EVT_AT_SetCam(230, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 550);
}
void WaitKshtZodiac(void *data) {
    if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 65, 1, 0)) {
        FTBL.HLib_SetCurrentTaskTo(KshtExitCallback);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetupTaskDelay(30);
    }
}
void StartKshtWeatherConversation(void *data) {
    SetupKshtConversationPose();
    EVT_AT_SetVoice("0521A052", 10);
    EVT_AT_SetVoice("0521B034", 55);
    EVT_AT_SetVoice("0521B035", 115);
    EVT_AT_SetVoice("0521A053", 205);
    EVT_AT_SetVoice("0521B036", 265);
    EVT_AT_SetVoice("0521B037", 385);
    EVT_AT_SetVoice("0521A054", 430);
    EVT_AT_SetVoice("0521B038", 475);
    EVT_AT_SetCam(710, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 55);
    EVT_AT_SetCam(720, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 430);
    EVT_AT_SetCam(730, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 455);
    EVT_AT_SetCam(740, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 520);
}
void WaitKshtWeather(void *data) {
    if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 65, 1, 0)) {
        FTBL.HLib_SetCurrentTaskTo(KshtExitCallback);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetupTaskDelay(30);
    }
}
void StartKshtNamesConversation(void *data) {
    SetupKshtConversationPose();
    EVT_AT_SetVoice("0521A001", 10);
    EVT_AT_SetVoice("0521B001", 70);
    EVT_AT_SetVoice("0521A002", 160);
    EVT_AT_SetVoice("0521B002", 220);
    EVT_AT_SetVoice("0521A003", 340);
    EVT_AT_SetVoice("0521B003", 400);
    EVT_AT_SetVoice("0521B004", 550);
    EVT_AT_SetVoice("0521A004", 670);
    EVT_AT_SetVoice("0521B005", 730);
    EVT_AT_SetVoice("0521B006", 790);
    EVT_AT_SetCam(310, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 180);
    EVT_AT_SetCam(320, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 350);
}
void WaitKshtNames(void *data) {
    if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 65, 1, 0)) {
        FTBL.HLib_SetCurrentTaskTo(KshtExitCallback);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetupTaskDelay(30);
    }
}
void StartKshtBadFeelingConversation(void *data) {
    SetupKshtConversationPose();
    EVT_AT_SetVoice("0521A009", 10);
    EVT_AT_SetVoice("0521B011", 70);
    EVT_AT_SetVoice("0521A010", 190);
    EVT_AT_SetVoice("0521B012", 250);
    EVT_AT_SetVoice("0521A011", 295);
    EVT_AT_SetVoice("0521B013", 340);
    EVT_AT_SetVoice("0521B014", 460);
    EVT_AT_SetVoice("0521A012", 610);
    EVT_AT_SetVoice("0521B015", 690);
    EVT_AT_SetVoice("0521A013", 840);
    EVT_AT_SetVoice("0521B016", 905);
    EVT_AT_SetVoice("0521B017", 1000);
    EVT_AT_SetVoice("0521A014", 1150);
    EVT_AT_SetCam(410, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 300);
    EVT_AT_SetCam(420, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 600);
    EVT_AT_SetCam(430, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 650);
    EVT_AT_SetCam(440, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 1100);
    QueueKshtEye(KSHT_SIN, 60, 1, 1, 905);
    QueueKshtEye(KSHT_SIN, 30, 0, 0, 1150);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
}
void WaitKshtBadFeeling(void *data) {
    if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 65, 1, 0)) {
        FTBL.HLib_SetCurrentTaskTo(KshtExitCallback);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetupTaskDelay(30);
    }
}
void StartKshtDreamConversation(void *data) {
    SetupKshtConversationPose();
    EVT_AT_SetVoice("0521A015", 10);
    EVT_AT_SetVoice("0521B018", 70);
    EVT_AT_SetVoice("0521B019", 130);
    EVT_AT_SetVoice("0521A016", 250);
    EVT_AT_SetVoice("0521B020", 310);
    EVT_AT_SetVoice("0521A017", 430);
    EVT_AT_SetVoice("0521B021", 490);
    EVT_AT_SetVoice("0521B022", 550);
    EVT_AT_SetVoice("0521B023", 670);
    EVT_AT_SetVoice("0521B024", 790);
    EVT_AT_SetVoice("0521A018", 910);
    EVT_AT_SetVoice("0521B025", 1000);
    EVT_AT_SetVoice("0521A019", 1120);
    EVT_AT_SetCam(510, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 95);
    EVT_AT_SetCam(520, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 205);
    EVT_AT_SetCam(530, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 475);
    EVT_AT_SetCam(540, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 775);
    EVT_AT_SetCam(550, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 905);
}
void WaitKshtDream(void *data) {
    if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 65, 1, 0)) {
        FTBL.HLib_SetCurrentTaskTo(KshtExitCallback);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetupTaskDelay(30);
    }
}
void StartKshtDestinyConversation(void *data) {
    SetupKshtConversationPose();
    EVT_AT_SetVoice("0521A046", 10);
    EVT_AT_SetVoice("0521B026", 70);
    EVT_AT_SetVoice("0521A047", 190);
    EVT_AT_SetVoice("0521B027", 250);
    EVT_AT_SetVoice("0521B028", 370);
    EVT_AT_SetVoice("0521A048", 430);
    EVT_AT_SetVoice("0521B029", 490);
    EVT_AT_SetVoice("0521A049", 580);
    EVT_AT_SetVoice("0521B030", 640);
    EVT_AT_SetVoice("0521B031", 790);
    EVT_AT_SetVoice("0521B032", 850);
    EVT_AT_SetVoice("0521A050", 970);
    EVT_AT_SetVoice("0521B033", 1015);
    EVT_AT_SetVoice("0521A051", 1135);
    EVT_AT_SetCam(810, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 190);
    EVT_AT_SetCam(820, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 250);
    EVT_AT_SetCam(830, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 490);
    EVT_AT_SetCam(840, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 640);
    EVT_AT_SetCam(850, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 970);
    EVT_AT_SetCam(860, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 1015);
}
void WaitKshtDestiny(void *data) {
    if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 65, 1, 0)) {
        FTBL.HLib_SetCurrentTaskTo(KshtExitCallback);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetupTaskDelay(30);
    }
}
void KshtPrepareShortConversation(void *data) {
    SetupKshtPlayerPose();
    QueueKshtSerif(0, 15);
    QueueKshtSerif(1, 15);
    EVT_AT_SetCam(610, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 0);
    EVT_AT_SetCam(620, KSHT_SIN, KSHT_SIN, 0, 0, 60);
    EVT_AT_SetFaceLooks(KSHT_RYO, 0, 0, 1, 0);
    EVT_AT_SetFaceLooks(KSHT_SIN, 1, 45, 1, 30);
    EVT_AT_SetFaceLooks(KSHT_RYO, 0, 150, 1, 0);
    EVT_AT_SetPoint(KSHT_RYO, KSHT_SIN, 5, 3, 0, 0, 150, 0);
    EVT_AT_SetPoint(KSHT_SIN, KSHT_RYO, 5, 1, 2, 45, 150, 0);
    scene.delay = 150;
}
void KshtWaitShortConversation(void *data) {
    if (--scene.delay <= 0) {
        FTBL.HLib_SetCurrentTaskTo(KshtSimpleExitCallback);
        FTBL.shenSetFreeQuestInactive();
    }
}
void KshtPrepareHelp(void *data) {
    SetupKshtPlayerPose();
    EVT_AT_SetCam(610, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 0);
}
void KshtWaitHelp(void *data) {
    if (!FTBL.GetShouldRenderIcons(2))
        FTBL.HLib_SetCurrentTaskTo(KshtSimpleExitCallback);
}
void KshtPrepareInstructions(void *data) {
    SetupKshtPlayerPose();
    QueueKshtSerif(2, 15);
    QueueKshtSerif(3, 15);
    QueueKshtSerif(4, 15);
    EVT_AT_SetCam(620, KSHT_SIN, KSHT_SIN, 0, 0, 0);
    EVT_AT_SetCam(610, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 75);
    EVT_AT_SetCam(620, KSHT_SIN, KSHT_SIN, 0, 0, 130);
    EVT_AT_SetFaceLooks(KSHT_SIN, 1, 0, 1, 30);
    EVT_AT_SetFaceLooks(KSHT_RYO, 0, 75, 1, 30);
    EVT_AT_SetFaceLooks(KSHT_SIN, 0, 130, 1, 30);
    EVT_AT_SetPoint(KSHT_SIN, KSHT_RYO, 5, 1, 2, 0, 160, 0);
    EVT_AT_SetPoint(KSHT_RYO, KSHT_SIN, 5, 3, 0, 0, 300, 0);
    scene.delay = 260;
}
void KshtWaitInstructions(void *data) {
    if (--scene.delay <= 0)
        FTBL.HLib_SetCurrentTaskTo(KshtSimpleExitCallback);
}
void KshtPrepareFinalConversation(void *data) {
    SetupKshtPlayerPose();
    QueueKshtSerif(6, 45);
    EVT_AT_SetCam(900, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 0);
    EVT_AT_SetCam(910, KSHT_DUMMY, KSHT_DUMMY, 0, 0, 60);
    scene.delay = 150;
}
void KshtWaitFinalConversation(void *data) {
    if (--scene.delay <= 0)
        FTBL.HLib_SetCurrentTaskTo(KshtSimpleExitCallback);
}
void KshtWaitReturnCallback(void *data) {
    Vector3 position = {136.1f, 100, 210.4f};
    Vector3i rotation = {0, 0x3000, 0};
    if (scene.author == -1) {
        FTBL.DebugLogToFileRemoved("jump to KWW4\n");
        FTBL.EV_authSceneCtrl(-10);
        FTBL.HLib_DestroyCurrentTask();
        FTBL.EV_stepSetFlags(0x2d9, 0);
        FTBL.EV_SetPlayerFlag(12, 1495, 0);
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('K', 'W', 'W', '4'), 0);
    }
}
void KshtWaitDrawingCallback(void *data) {
    char reserved[12];
    if (scene.author == -1) {
        FTBL.HLib_SetCurrentTaskTo(DrawingFirstWait);
        FTBL.HLib_SetupTaskDelay(120);
    }
}
void DrawingFirstWait(void *data) {
    FTBL.HLib_SetCurrentTaskTo(DrawingNewDay);
}
void DrawingNewDay(void *data) {
    DateTime date;
    if (scene.author != -1)
        return;
    FTBL.GetCurrentDateTime(&date);
    if (date.hour >= 19)
        ++date.day;
    date.hour = 8;
    date.minute = 0;
    FTBL.Shenmue_SetCurrentDateTimeTo(&date);
    FTBL.EV_stepSetFlags(100, 0);
    FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('N', 'D', 'A', 'Y'));
    FTBL.HLib_SetCurrentTaskTo(DrawingMorning);
    kshtAuthorMapLighting[0] = 1;
    kshtAuthorMapLighting[1] = 1;
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(1, kshtAuthorMapLighting);
    FTBL.HLib_SetupTaskDelay(120);
}
void DrawingMorning(void *data) {
    FTBL.ST_LoadTitleFade();
    scene.author = 22;
    QueueKshtAuthor(&scene.author);
    FTBL.HLib_SetCurrentTaskTo(DrawingRestore);
}
void DrawingRestore(void *data) {
    Vector3 position = {147.10001f, 100.5f, 210.10001f};
    Vector3i rotation = {0, 0, 0};
    if (scene.author != -1)
        return;
    position.y = 500;
    position.y = FTBL.shenFindIntersectionWithScene(&position);
    FTBL.EV_AT_SetPos(KSHT_RYO, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(KSHT_RYO, 0x38000000, &rotation, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KSHT_RYO), 0xf003, 0);

    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 13, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlUtil(15, 0);
    FTBL.camCtrlSetState(0);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.EV_LoadCutsceneFromCurrentScene("KSH1");
    FTBL.EV_LoadAudio("KSH1_000", 0);
    FTBL.EV_spmBeginSampleExecute(30);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(DrawingExit);
    FTBL.HLib_SetupTaskDelay(30);
}
void DrawingExit(void *data) {
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.FinishLoading();
    FTBL.HLib_DestroyCurrentTask();
}
void KshtWaitAuthorCallback(void *data) {
    if (scene.author != -1)
        return;
    kshtAuthorMapLighting[0] = 1;
    kshtAuthorMapLighting[1] = 1;
    FTBL.SetDisplayFlagForProp(SHEN_NAME4('M', '4', '0', '8'), 1);
    FTBL.SetDisplayFlagForProp(SHEN_NAME4('M', '3', '0', '1'), 1);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(1, kshtAuthorMapLighting);
    FTBL.EV_authSceneCtrl(-10);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlUtil(15, 0);
    FTBL.camCtrlSetState(0);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.HLib_DestroyCurrentTask();
    FTBL.shenSetFreeQuestInactive();
}
void KshtFreeTalkCallback(void *data) {

    if (talk.selection != -1)
        return;
    switch (talk.phase) {
    case 0:
        talk.selection = -1;
        talk.phase = 1;
        FTBL.ProcessAicaCommand(0xaa0, 30);
        FTBL.HLib_SetupTaskDelay(31);
        break;
    case 1:
        FTBL.ResetScenarioCharacterAttachment(SHEN_NAME4('a', '7', '2', '6'));
        FTBL.ResetScenarioCharacterAttachment(SHEN_NAME4('a', '7', '2', '8'));
        EVT_UTL_FreeNPCChara(kshtCompanionList);
        talk.selection = 7;
        talk.phase = 7;
        FTBL.EV_stepSetFlags(0x371, 0);
        QueueKshtAuthor(&talk.selection);
        FTBL.DebugLogToFileRemoved("IWAO KAISOU AUTH\n");
        break;
    case 2:
        talk.selection = -1;
        talk.phase = 3;
        FTBL.EV_stepSetFlags(0x372, 0);
        FTBL.EV_SetPlayerFlag(12, 1004, 0);
        FTBL.ProcessAicaCommand(0xaa0, 15);
        FTBL.HLib_SetupTaskDelay(16);
        break;
    case 3:
        FTBL.ResetScenarioCharacterAttachment(SHEN_NAME4('a', '7', '2', '6'));
        FTBL.ResetScenarioCharacterAttachment(SHEN_NAME4('a', '7', '2', '8'));
        talk.selection = 6;
        talk.phase = 4;
        QueueKshtAuthor(&talk.selection);
        break;
    case 4:
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KSHT_SIN), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KSHT_RYO), 1);
        FTBL.FinishLoading();
        FTBL.SetRenderClockAndCompassTo(0);
        talk.selection = 0;
        FTBL.HLib_DestroyCurrentTask();
        break;
    case 5:
        FTBL.DebugLogToFileRemoved("FREE TALK EXIT\n");
        talk.selection = -1;
        talk.phase = 6;
        FTBL.camCtrlUtil(15, 0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        EVT_UTL_FreeNPCChara(freeTalkList);
        FTBL.npcLockUnlock(KSHT_DUMMY);
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.EV_stepSetFlags(0x372, 0);
        FTBL.EV_SetPlayerFlag(12, 1004, 0);
        break;
    case 6:
        talk.selection = 0;
        FTBL.SetPlayerControlEnabled(1);
        FTBL.SetRenderClockAndCompassTo(0);
        FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.HLib_DestroyCurrentTask();
        break;
    case 7: {
        FTBL.DebugLogToFileRemoved("----------------------------\n");
        FTBL.scenCvsCtrlFree(((void *(*)(shen_name))FTBL.GetConverseDataForChara)(KSHT_SIN));
        FTBL.scenCvsCtrlFree(((void *(*)(shen_name))FTBL.GetConverseDataForChara)(KSHT_RYO));
        if (FTBL.EV_GetPlayerFlag(11, 1515))
            FTBL.SetScreenFilmFade(30, 255, 255, 255, 255, 0, 255, 255, 255);
        else
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.CheckWarmStartNpcRoute(KSHT_DUMMY);
        FTBL.camCtrlUtil(15, 0);
        FTBL.camCtrlSetFovTransitionTo(1);
        kshtAuthorMapLighting[0] = 1;
        kshtAuthorMapLighting[1] = 1;
        FTBL.ExecuteCurrAreaMainFunc_Wrapper(1, kshtAuthorMapLighting);
        FTBL.EVS_LoopCamera(1000, 0, 0);
        PrepareKshtFreeTalkActors();
        FTBL.SetRenderClockAndCompassTo(0);
        {
            int parameters[2];
            do {
                parameters[0] = 0;
                parameters[1] = 0;
                FTBL.camCtrlUtil(17, (int)parameters);
            } while (0);
        }
        FTBL.DebugLogToFileRemoved("HELP\n");
        FTBL.HLib_SetupTaskDelay(60);
        talk.selection = -1;
        talk.phase = 8;
        break;
    }
    case 8:
        FTBL.camCtrlSetState(27);
        if (FTBL.StartScenarioFreeTalkRecord(KSHT_SIN, -1) == 1) {
            talk.selection = -1;
            talk.phase = 9;
            {
                HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(KshtSetHighHands, 4, 0x0b, SHEN_NAME4('S', 'H', 'I', 'G'));
                FTBL.HLib_SetupTimedTask(task, 2);
            }
            FTBL.FinishLoading();
            FTBL.DebugLogToFileRemoved("\nUnPlayableFreeTalk!! START\n\n");
        } else
            FTBL.DebugLogToFileRemoved("UnPlayableFreeTalk!! RETRY\n");
        break;
    case 9:
        talk.indicator = 0;
        if (FTBL.EV_GetShenmueFlag(0x371)) {
            talk.indicator = 1;
            talk.phase = 10;
            talk.next = 0;
        }
        if (FTBL.EV_GetShenmueFlag(0x372)) {
            talk.indicator = 2;
            talk.phase = 10;
            talk.next = 2;
        }
        if (!talk.indicator)
            return;
        FTBL.EVS_LoopCamera(2000, 0, 0);
        FTBL.StopScenarioFreeTalkRecord(KSHT_SIN);
        FTBL.SetRenderClockAndCompassTo(1);
        FTBL.SetLoadingBusy();
        FTBL.HLib_SetupTaskDelay(3);
        break;
    case 10:
        FTBL.DebugLogToFileRemoved("\nUnPlayableFreeTalk EXIT = %d\n\n", talk.indicator);
        if (FTBL.EV_GetShenmueFlag(0x371))
            FTBL.SetScreenFilmFade(30, 0, 255, 255, 255, 255, 255, 255, 255);
        if (FTBL.EV_GetShenmueFlag(0x372))
            FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.CheckWarmStartNpcRoute(KSHT_DUMMY);
        FTBL.EV_SetPlayerFlag(12, 1004, 0);
        talk.phase = talk.next;
        talk.indicator = 0;
        break;
    default:
        break;
    }
}
void KshtSetHighHands(void *data) {

    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_RYO), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_RYO), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KSHT_RYO), 1, kshtHighLeftHand, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KSHT_RYO), 0, kshtHighRightHand, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_SIN), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_SIN), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KSHT_SIN), 1, kshtHighLeftHand, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KSHT_SIN), 0, kshtHighRightHand, 0);
    FTBL.HLib_DestroyCurrentTask();
}
void PrepareKshtFreeTalkActors() {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 0);
    FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 3, 0);
    FTBL.EV_AT_SetPos(KSHT_RYO, 0x38000000, &playerPos);
    FTBL.EV_AT_SetAngY_0(KSHT_RYO, 0x38000000, &playerAng, 0);

    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 13, 0);

    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KSHT_RYO), 0x2001, 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KSHT_RYO), 1, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 3, 2);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(KSHT_RYO), 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_RYO), 66, 0, 0);
    FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 1, 0);
    FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(KSHT_RYO, 0);
    FTBL.SetFaceFlagsForChara(FTBL.ctrlGetCharaByName(KSHT_RYO), 1);

    FTBL.AttachScenarioCharacter(SHEN_NAME4('a', '7', '2', '6'), KSHT_RYO, 14, &playerAttachPos, &playerAttachAng);
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '7', '2', '6'));
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KSHT_RYO), 0, kshtHighRightHand, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KSHT_RYO), 0, 3);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KSHT_RYO), 0, 0);
    FTBL.EV_SetCharaControllerFlags(KSHT_SIN, 2, 0);
    FTBL.EV_SetCharaControllerFlags(KSHT_SIN, 3, 0);
    FTBL.EV_AT_SetPos(KSHT_SIN, 0x38000000, &companionPos);
    FTBL.EV_AT_SetAngY_0(KSHT_SIN, 0x38000000, &companionAng, 0);
    FTBL.clmdUtil(FTBL.ctrlGetCharaByName(KSHT_SIN), 14);

    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_SIN), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_SIN), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_SIN), 13, 0);

    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KSHT_SIN), 0x2002, 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KSHT_SIN), 1, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_SIN), 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_SIN), 3, 2);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(KSHT_SIN), 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KSHT_SIN), 66, 0, 0);
    FTBL.EV_SetCharaControllerFlags(KSHT_SIN, 1, 0);
    FTBL.EV_SetCharaControllerFlags(KSHT_SIN, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_SIN), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(KSHT_SIN, 0);
    FTBL.SetFaceFlagsForChara(FTBL.ctrlGetCharaByName(KSHT_SIN), 1);

    FTBL.AttachScenarioCharacter(SHEN_NAME4('a', '7', '2', '8'), KSHT_SIN, 14, &companionAttachPos, &companionAttachAng);
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '7', '2', '8'));
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KSHT_SIN), 0, kshtHighRightHand, 0);
}
void KshtExitCallback(void *data) {
    FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 1);
    FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 3, 1);
    FTBL.AT_SetLocalBaseChara(KSHT_RYO, KSHT_INVALID);
    if (FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 59, 1))
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KSHT_RYO), 0, 0);
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(KSHT_RYO));
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(KSHT_RYO), 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_RYO), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_RYO), 0, 1, 0);

    FTBL.EV_SetCharaControllerFlags(KSHT_SIN, 2, 1);
    FTBL.EV_SetCharaControllerFlags(KSHT_SIN, 3, 1);
    FTBL.AT_SetLocalBaseChara(KSHT_SIN, KSHT_INVALID);
    if (FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_SIN), 59, 1))
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KSHT_SIN), 0, 0);
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(KSHT_SIN));
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(KSHT_SIN), 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_SIN), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_SIN), 0, 1, 0);

    EVT_UTL_FreeNPCChara(kshtTalkActors);
    FTBL.npcLockUnlock(SHEN_NAME4('M', '0', '1', '_'));
    FTBL.EV_FreeAuthorPak(0, kshtTalkBank);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlUtil(15, 0);
    FTBL.camCtrlSetState(0);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(KshtExitWaitCallback);
}
void KshtExitWaitCallback(void *data) {
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.HLib_DestroyCurrentTask();
}
void KshtSimpleExitCallback(void *data) {
    FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 2, 1);
    FTBL.EV_SetCharaControllerFlags(KSHT_RYO, 3, 1);
    FTBL.AT_SetLocalBaseChara(KSHT_RYO, KSHT_INVALID);
    if (FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_RYO), 59, 1))
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KSHT_RYO), 0, 0);
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(KSHT_RYO));
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(KSHT_RYO), 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_RYO), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_RYO), 0, 1, 0);

    FTBL.EV_SetCharaControllerFlags(KSHT_SIN, 2, 1);
    FTBL.EV_SetCharaControllerFlags(KSHT_SIN, 3, 1);
    FTBL.AT_SetLocalBaseChara(KSHT_SIN, KSHT_INVALID);
    if (FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KSHT_SIN), 59, 1))
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KSHT_SIN), 0, 0);
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(KSHT_SIN));
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(KSHT_SIN), 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_SIN), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KSHT_SIN), 0, 1, 0);

    FTBL.npcLockUnlock(KSHT_SIN);
    FTBL.npcLockUnlock(SHEN_NAME4('M', '0', '1', '_'));
    FTBL.EV_FreeAuthorPak(0, kshtTalkBank);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlUtil(15, 0);
    FTBL.camCtrlSetState(0);
    FTBL.HLib_SetCurrentTaskTo(KshtExitWaitCallback);
}
KshtTalk talk __attribute__((section(".bss")));
unsigned kshtBreathEffects[2] __attribute__((section(".bss")));
KshtSubtitleState subtitleState;
