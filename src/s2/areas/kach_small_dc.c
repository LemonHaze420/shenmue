#include "s2/areas/kach_small_dc.h"

Vector3 kachSmallChoices[4] = {
    {0.36000001430511475f, 0.8299999833106995f, 0.11999999731779099f},
    {0.36000001430511475f, 0.8299999833106995f, 0.3199999928474426f},
    {0.2600000202655792f, 0.8299999833106995f, 0.2199999988079071f},
    {0.46000000834465027f, 0.8299999833106995f, 0.2199999988079071f},
};
Vector3 kachSmallExitPositions[7] = {
    {286.29998779296875f, 103.5999984741211f, 132.39999389648438f},
    {286.29998779296875f, 110.79999542236328f, 132.39999389648438f},
    {286.29998779296875f, 118.0f, 132.39999389648438f},
    {286.29998779296875f, 125.19999694824219f, 132.39999389648438f},
    {286.29998779296875f, 132.40000915527344f, 132.39999389648438f},
    {286.29998779296875f, 139.60000610351562f, 132.39999389648438f},
    {252.8000030517578f, 110.79999542236328f, 228.0f},
};
int kachSmallExitAngles[7] = {
    270,
    270,
    270,
    270,
    270,
    270,
    90,
};
Vector3 kachSmallBoardOrigins[7] = {
    {280.44000244140625f, 103.5999984741211f, 132.4199981689453f},
    {280.44000244140625f, 110.79999542236328f, 132.4199981689453f},
    {280.44000244140625f, 118.0f, 132.4199981689453f},
    {280.44000244140625f, 125.19999694824219f, 132.4199981689453f},
    {280.44000244140625f, 132.40000915527344f, 132.4199981689453f},
    {280.44000244140625f, 139.60000610351562f, 132.4199981689453f},
    {253.39999389648438f, 109.5999984741211f, 228.6999969482422f},
};
int kachSmallBoardAngles[7] = {
    90,
    90,
    90,
    90,
    90,
    90,
    270,
};

const char *kachSmallResultNames[4] = {"花", "鳥", "月", "風"};

void __attribute__((section(".text.entry"))) QueueKachSmall(int board) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.DebugLogToFileRemoved("==== KaChou-Fuu-GeTu ====\n");
    kachMainTask = FTBL.HLib_EnqueueTaskWithoutParameter(KachSmallInitialize, 4, 13, KACH_TASK);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(KACH_RYO), 1);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(KACH_RYO), 15, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KACH_RYO), 0xf002, 0);
    kachSmallWork.phase = 0;
    kachSmallWork.boardIndex = board;
    kachDealer = SHEN_NAME4('K', 'Y', 'O', '_');
    QueueEventAbort(3, KachSmallExit, 0, 999999);
}
void KachSmallInitialize(void *data) {
    Vector3 position;
    Vector3i rotation;
    switch (kachSmallWork.phase) {
    case 0:
        kachSmallWork.phase = 2;
    case 1:
        FTBL.DebugLogToFileRemoved(".");
        if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOAD_PENDING, 0, 0, 0))
            return;
        kachSmallWork.phase++;
        break;
    case 2:
        FTBL.DebugLogToFileRemoved("npc load\n");
        FTBL.CheckWarmStartNpcRoute(kachDealer);
        kachSmallWork.phase++;
        break;
    case 3:
        FTBL.DebugLogToFileRemoved(".");
        if (FTBL.ForceLoadNpc(kachDealer))
            kachSmallWork.phase++;
        break;
    case 4:
        FTBL.DebugLogToFileRemoved("\nINIT\n");
        FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "KACH", 0, 0);
        FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "KACH", 0, 0);
        FTBL.EV_SetNewSceneIndex();
        FTBL.EV_LoadCutsceneFromCurrentScene("0292A000");
        FTBL.EV_LoadAudio("0292A000", 0);
        FTBL.Loop3DSoundEffect(189);
        position = kachSmallBoardOrigins[kachSmallWork.boardIndex];
        rotation.x = 0;
        rotation.y = (int)((float)(kachSmallBoardAngles[kachSmallWork.boardIndex] * 8192) / 45) & 65535;
        rotation.z = 0;
        if ((unsigned int)(kachSmallWork.boardIndex - 2) < 3) {
            kachSavedFloor = FTBL.GetQronNextStream();
            position = kachSmallBoardOrigins[1];
            rotation.x = 0;
            rotation.y = (int)((float)(kachSmallBoardAngles[1] * 8192) / 45) & 65535;
            rotation.z = 0;
            FTBL.qronRepositionPlayerForFloor(3);
        }
        FTBL.EV_AT_SetPos(KACH_BASE, 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(KACH_BASE, 0x38000000, &rotation, 0);
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.EV_SetCharaControllerFlags(KACH_BOWL, 1, 0);
        FTBL.EV_SetCharaControllerFlags(KACH_BALL, 1, 0);
        FTBL.EV_SetCharaControllerFlags(kachDealer, 1, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'L', 'T', 'H'), 1, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('T', 'A', 'B', 'L'), 1, 0);
        do {
            FTBL.EV_SetCharaControllerFlags(KACH_BOWL, 2, 0);
            FTBL.EV_SetCharaControllerFlags(KACH_BOWL, 3, 0);
        } while (0);
        do {
            FTBL.EV_SetCharaControllerFlags(KACH_BALL, 2, 0);
            FTBL.EV_SetCharaControllerFlags(KACH_BALL, 3, 0);
        } while (0);
        do {
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'L', 'T', 'H'), 2, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'L', 'T', 'H'), 3, 0);
        } while (0);
        do {
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('T', 'A', 'B', 'L'), 2, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('T', 'A', 'B', 'L'), 3, 0);
        } while (0);
        do {
            FTBL.EV_SetCharaControllerFlags(kachDealer, 2, 0);
            FTBL.EV_SetCharaControllerFlags(kachDealer, 3, 0);
        } while (0);
        FTBL.EV_EnableCharacterDisplay(KACH_RYO);
        FTBL.EV_EnableCharacterDisplay(KACH_BALL);
        FTBL.EV_EnableCharacterDisplay(KACH_BOWL);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('T', 'A', 'B', 'L'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('C', 'L', 'T', 'H'));
        FTBL.EV_EnsureCharacterDraw(KACH_HAND);
        FTBL.EV_DisableCharacterDisplay(KACH_HAND);
        position.x = position.y = position.z = 0.5f;
        FTBL.mtwkSetMotionworkScale3(KACH_BALL, &position);
        FTBL.AT_SetLocalBaseChara(KACH_RYO, KACH_BASE);
        FTBL.AT_SetLocalBaseChara(KACH_BOWL, KACH_BASE);
        FTBL.AT_SetLocalBaseChara(KACH_BALL, KACH_BASE);
        FTBL.AT_SetLocalBaseChara(kachDealer, KACH_BASE);
        FTBL.AT_SetLocalBaseChara(KACH_HAND, KACH_BASE);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('C', 'L', 'T', 'H'), KACH_BASE);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('T', 'A', 'B', 'L'), KACH_BASE);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('d', 'u', 'm', 'y'), KACH_BASE);
        FTBL.SetRefBoardParamsForCharaById(KACH_RYO, 1);
        FTBL.SetRefBoardParamsForCharaById(kachDealer, 1);
        FTBL.SetScenarioCharacterDrawControl(KACH_BALL, 2, 0, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(kachDealer), 71, 0, 0);
        position.x = 0;
        position.y = -0.08f;
        position.z = -0.68f;
        rotation.x = 0;
        rotation.y = 32768;
        rotation.z = 0;
        FTBL.EV_AT_SetPos(kachDealer, 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(kachDealer, 0x38000000, &rotation, 0);
        position.x = 0;
        position.y = 0;
        position.z = 0.85f;
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.EV_AT_SetPos(SHEN_NAME4('d', 'u', 'm', 'y'), 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('d', 'u', 'm', 'y'), 0x38000000, &rotation, 0);
        position.x = 0.31f;
        position.y = 0.85f;
        position.z = 0.3f;
        rotation.x = 0x3555;
        rotation.y = 0xe2d8;
        rotation.z = 0x905b;
        FTBL.EV_AT_SetPos(KACH_HAND, 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(KACH_HAND, 0x38000000, &rotation, 0);
        position.x = 0.1f;
        position.y = 0.1f;
        position.z = 0.1f;
        FTBL.mtwkSetMotionworkScale3(KACH_HAND, &position);
        position.x = 0.31f;
        position.y = 0.76f;
        position.z = 0.14f;
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.EV_AT_SetPos(SHEN_NAME4('C', 'L', 'T', 'H'), 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('C', 'L', 'T', 'H'), 0x38000000, &rotation, 0);
        position.x = 0;
        position.y = 0;
        position.z = 0;
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.EV_AT_SetPos(SHEN_NAME4('T', 'A', 'B', 'L'), 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('T', 'A', 'B', 'L'), 0x38000000, &rotation, 0);
        FTBL.SetScenarioCharacterDrawControl(SHEN_NAME4('C', 'L', 'T', 'H'), 0, 0, 0);
        KachSmallResetBall();
        SetEventAbortFlags(3, 4);
        KachSmallNext(KachSmallGreeting);
    default:
        return;
    }
}
void KachSmallGreeting(void *data) {
    Vector3 position;
    kachSmallWork.timer++;
    switch (kachSmallWork.phase) {
    case 0:
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(kachDealer), 0x1e08, 0);
        FTBL.GetCharaPosition(SHEN_NAME4('d', 'u', 'm', 'y'), -1, &position, 0x40000000);
        FTBL.CopyMotionTransition(
            FTBL.scenFindMotionwork(KACH_RYO), &position, ((int)((float)(kachSmallBoardAngles[kachSmallWork.boardIndex] * 8192) / 45)) & 65535, 0, 0);
        EVT_AT_SetCam(1001, KACH_BASE, KACH_BASE, 0, 0);
        kachSmallWork.timer = 0;
        kachSmallWork.phase++;
        break;
    case 1:
        if (kachSmallWork.timer > 99)
            kachSmallWork.phase++;
        break;
    case 2:
        KachSmallNextAfter(KachSmallRules, 1);
        break;
    }
}
void KachSmallRules(void *data) {
    switch (kachSmallWork.phase) {
    case 0:
        QueueEventMessage("こいつは＆『花鳥風月』ってんだ。", 0, 58);
        QueueEventMessage("ルールを聞くかい？", 60, 58);
        EVT_AT_KsIcon_Enqueue(65535, 72, 73, 65535, 999999, 73, 0, 120);
        FTBL.HLib_SetupTaskDelay(120);
        kachSmallWork.phase++;
        break;
    case 1:
        if (FTBL.shenGetCtrlSpeakIconFlag() == 72) {
            FTBL.EV_DisableCharacterDisplay(KACH_RYO);
            QueueEventMessage("●青教えてくれ。", 0, 58);
            EVT_AT_SetCam(1021, KACH_BASE, KACH_BASE, 0, 60);
            QueueEventMessage("これはな『花鳥風月』って＆ギャンブルだ。", 60, 58);
            QueueEventMessage("花、鳥、風、月、どこか＆１つを選んで張る。", 120, 58);
            QueueEventMessage("張った絵柄に玉が入れば＆あんたの勝ちで、４倍だ。", 180, 58);
            KachSmallNextAfter(KachSmallJoin, 240);
        }
        if (FTBL.shenGetCtrlSpeakIconFlag() == 73)
            KachSmallNextAfter(KachSmallJoin, 60);
        break;
    }
}
void KachSmallJoin(void *data) {
    switch (kachSmallWork.phase) {
    case 0:
        FTBL.EV_EnableCharacterDisplay(KACH_RYO);
        EVT_AT_SetCam(1024, KACH_BASE, KACH_BASE, 0, 0);
        QueueEventMessage("どうだ、勝負するかい？", 0, 58);
        EVT_AT_KsIcon_Enqueue(65535, 74, 75, 65535, 999999, 75, 0, 60);
        FTBL.DebugLogToFileRemoved("select %d \n", FTBL.shenGetCtrlSpeakIconFlag());
        FTBL.HLib_SetupTaskDelay(60);
        kachSmallWork.phase++;
        break;
    case 1:
        if (FTBL.shenGetCtrlSpeakIconFlag() == 74) {
            QueueEventMessage("●青ああ、やってみよう。", 0, 58);
            FTBL.EV_DisableCharacterDisplay(KACH_RYO);
            EVT_AT_SetCam(1022, KACH_BASE, KACH_BASE, 0, 60);
            QueueEventMessage("よし。で、兄ちゃん、＆いくら張る？", 60, 58);
            KachSmallNextAfter(KachSmallBet, 120);
        }
        if (FTBL.shenGetCtrlSpeakIconFlag() == 75) {
            QueueEventMessage("●青いや、またにするよ…", 0, 58);
            KachSmallNextAfter(KachSmallExit, 60);
        }
        break;
    }
}
void KachSmallBet(void *data) {
    switch (kachSmallWork.phase) {
    case 0:
        FTBL.SetMoneyRelatedUIElementAlternative((short)FTBL.GetPlayerStat(2), 9999, 10);
        kachSmallWork.phase++;
        break;
    case 1:
        if (!FTBL.GetShouldRenderIcons(4)) {
            kachSmallWork.bet = FTBL.GetNumBet();
            if (kachSmallWork.bet) {
                FTBL.SetPlayerStat(2, FTBL.GetPlayerStat(2) - kachSmallWork.bet);
                QueueEventMessage("さあ、どこに賭けるか決めてくれ", 0, 58);
                KachSmallNextAfter(KachSmallSelect, 60);
            } else
                KachSmallNext(KachSmallCancel);
        }
        break;
    }
}
void KachSmallSelect(void *data) {
    switch (kachSmallWork.phase) {
    case 0:
        EVT_AT_SetCam(1020, KACH_BASE, KACH_BASE, 0, 0);
        kachSmallWork.selection = 0;
        kachSmallWork.handPosition.x = kachSmallChoices[kachSmallWork.selection].x;
        kachSmallWork.handPosition.y = kachSmallChoices[kachSmallWork.selection].y;
        kachSmallWork.handPosition.z = kachSmallChoices[kachSmallWork.selection].z;
        kachSmallWork.handTarget.x = 0;
        kachSmallWork.handTarget.y = 0;
        kachSmallWork.handTarget.z = 0;
        FTBL.EV_EnableCharacterDisplay(KACH_HAND);
        kachSmallWork.phase++;
        break;
    case 1: {
        unsigned int input = FTBL.GetCurrentControlInput(7);
        if (input == 0x1000)
            kachSmallWork.selection = 0;
        if (input == 0x2000)
            kachSmallWork.selection = 1;
        if (input == 0x4000)
            kachSmallWork.selection = 2;
        if (input == 0x8000)
            kachSmallWork.selection = 3;
        if (input == 0x400) {
            FTBL.EV_DisableCharacterDisplay(KACH_HAND);
            KachSmallNext(KachSmallThrow);
        }
        kachSmallWork.handTarget.x = kachSmallChoices[kachSmallWork.selection].x;
        kachSmallWork.handTarget.y = kachSmallChoices[kachSmallWork.selection].y;
        kachSmallWork.handTarget.z = kachSmallChoices[kachSmallWork.selection].z;
        kachSmallWork.handPosition.x = kachSmallWork.handTarget.x * 0.2f + kachSmallWork.handPosition.x * 0.8f;
        kachSmallWork.handPosition.y = kachSmallWork.handTarget.y * 0.2f + kachSmallWork.handPosition.y * 0.8f;
        kachSmallWork.handPosition.z = kachSmallWork.handTarget.z * 0.2f + kachSmallWork.handPosition.z * 0.8f;
        FTBL.EV_AT_SetPos(KACH_HAND, 0x38000000, &kachSmallWork.handPosition);
        break;
    }
    }
}
void KachSmallThrow(void *data) {
    kachSmallWork.timer++;
    FTBL.SetDebugScreenTextPosition(2, 6);
    FTBL.DebugLogToScreen("%d\n", kachSmallWork.timer);
    switch (kachSmallWork.phase) {
    case 0:
        QueueEventMessage("よし。はいります！", 0, 58);
        kachSmallWork.result = 0;
        kachSmallWork.timer = 0;
        kachSmallWork.phase++;
        break;
    case 1:
        if (kachSmallWork.timer == 1) {
            KachSmallResetBall();
            EVT_AT_SetCam(1003, KACH_BASE, KACH_BASE, 0, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(kachDealer), 71, 0, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(kachDealer), 0x1e03, 0);
        }
        if (kachSmallWork.timer == 44) {
            FTBL.HLib_EnqueueTaskWithoutParameter(KachSmallRoll, 4, 13, KACH_TASK);
            FTBL.Loop3DSoundEffect(1219);
        }
        if (kachSmallWork.timer == 96) {
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(kachDealer), 1);
            kachSmallWork.result = 0;
            kachSmallWork.phase++;
        }
        break;
    case 2:
        if (kachSmallWork.result) {
            kachSmallWork.result &= 3;
            FTBL.DebugLogToFileRemoved("ret:%d\n", kachSmallWork.result);
            EVT_AT_SetCam(1023, KACH_BALL, KACH_BALL, 0, 0);
            QueueEventMessage(kachSmallResultNames[kachSmallWork.result], 0, 58);
            if (kachSmallWork.selection == kachSmallWork.result)
                KachSmallNextAfter(KachSmallWin, 60);
            else
                KachSmallNextAfter(KachSmallLose, 60);
        }
        break;
    }
}
void KachSmallWin(void *data) {
    if (kachSmallWork.phase == 0) {
        const char *reactions[3];
        FTBL.AddThisToCashOrSegaCoins(kachSmallWork.bet << 2, MONEY_CASH);
        reactions[0] = "やられちまった。";
        reactions[1] = "あちゃちゃちゃちゃ。";
        reactions[2] = "まいった、＆こいつはやられたぜ。";
        QueueEventMessage(reactions[FTBL.shenGetRandomInt32(3)], 0, 58);
        {
            const char *invitations[2] = {0, 0};
            invitations[0] = "もういっちょう勝負するか？";
            invitations[1] = "もう１回どうだい？";
            QueueEventMessage(invitations[FTBL.shenGetRandomInt32(2)], 60, 58);
        }
        {
            const char *taunts[2] = {0, 0};
            taunts[0] = "勝ち逃げって手はねえよな。";
            taunts[1] = "今、ツキはそっちにあるぜ。";
            QueueEventMessage(taunts[FTBL.shenGetRandomInt32(2)], 120, 58);
        }
        KachSmallNextAfter(KachSmallAgain, 180);
    }
}
void KachSmallLose(void *data) {
    if (kachSmallWork.phase == 0) {
        const char *reactions[3];
        reactions[0] = "兄ちゃん。";
        reactions[1] = "残念だったな。";
        reactions[2] = "勝負は時の運だ。";
        QueueEventMessage(reactions[FTBL.shenGetRandomInt32(3)], 0, 58);
        reactions[0] = "毎度あり。";
        reactions[1] = "これがギャンブルだよ。";
        reactions[2] = "ツキがなかったな。";
        QueueEventMessage(reactions[FTBL.shenGetRandomInt32(3)], 60, 58);
        {
            const char *invitations[2] = {0, 0};
            invitations[0] = "もう１回行くかい？";
            invitations[1] = "どうだ、もうひと勝負？";
            QueueEventMessage(invitations[FTBL.shenGetRandomInt32(2)], 120, 58);
        }
        {
            const char *taunts[2] = {0, 0};
            taunts[0] = "このままじゃ帰れねぇだろぉ。";
            taunts[1] = "次は取り戻せるかもよ。";
            QueueEventMessage(taunts[FTBL.shenGetRandomInt32(2)], 180, 58);
        }
        KachSmallNextAfter(KachSmallAgain, 240);
    }
}
void KachSmallAgain(void *data) {
    switch (kachSmallWork.phase) {
    case 0:
        EVT_AT_KsIcon_Enqueue(65535, 74, 75, 65535, 999999, 75, 0, 0);
        EVT_AT_SetCam(1024, KACH_BASE, KACH_BASE, 0, 0);
        kachSmallWork.phase++;
        break;
    case 1:
        if (FTBL.shenGetCtrlSpeakIconFlag() == 74) {
            FTBL.EV_DisableCharacterDisplay(KACH_RYO);
            QueueEventMessage("●青ああ、やろう。", 0, 58);
            EVT_AT_SetCam(1022, KACH_BASE, KACH_BASE, 0, 60);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(kachDealer), 0x1e07, 0);
            QueueEventMessage("そうこなくっちゃな！", 60, 58);
            QueueEventMessage("さあ、張った張った！", 120, 58);
            KachSmallNextAfter(KachSmallBet, 180);
        }
        if (FTBL.shenGetCtrlSpeakIconFlag() == 75) {
            QueueEventMessage("●青いや、やめとこう。", 0, 58);
            QueueEventMessage("何でぇ…度胸がねぇなあ。", 60, 58);
            KachSmallNextAfter(KachSmallExit, 120);
        }
        break;
    }
}
void KachSmallCancel(void *data) {
    QueueEventMessage("●青またにするか…", 0, 58);
    KachSmallNextAfter(KachSmallExit, 60);
}
void KachSmallExit(void *data) {
    Vector3 position;
    int rotation[3];
    FTBL.camCtrlSetFovTransitionTo(0);
    FTBL.camCtrlSetState(0);
    FTBL.AT_SetLocalBaseChara(KACH_RYO, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KACH_RYO), 71, 0, 0);
    position = kachSmallExitPositions[kachSmallWork.boardIndex];
    rotation[0] = 0;
    rotation[1] = (int)((float)(rotation[kachSmallWork.boardIndex] * 8192) / 45) & 65535;
    rotation[2] = 0;
    FTBL.EV_AT_SetPos(KACH_RYO, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(KACH_RYO, 0x38000000, (Vector3i *)rotation, 0);
    if ((unsigned int)(kachSmallWork.boardIndex - 2) < 3)
        FTBL.qronSetFloor(kachSavedFloor);
    do {
        FTBL.npcFree(kachDealer);
        FTBL.npcLockUnlock(kachDealer);
        FTBL.EV_SetCharaControllerFlags(KACH_RYO, 1, 1);
        FTBL.EV_SetCharaControllerFlags(KACH_RYO, 2, 1);
        FTBL.EV_SetCharaControllerFlags(KACH_RYO, 3, 1);
    } while (0);
    FTBL.EV_EnableCharacterDisplay(KACH_RYO);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EV_refreshPadControlData(0, 1);
    FTBL.EV_refreshPadControlData(1, 1);
    CancelEventAbort(3);
    FTBL.EV_HLKillOtherHierarchyTask(kachMainTask);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "KACH", 0, 0);
    FTBL.SetPlayerControlEnabled(1);
}
void KachSmallResetBall(void) {
    Vector3 position;
    Vector3i rotation;
    kachSmallWork.ballPosition.x = -0.12f;
    kachSmallWork.ballPosition.y = 0.86300004f;
    kachSmallWork.ballPosition.z = 0;
    kachSmallWork.bowlOrigin.x = 0;
    kachSmallWork.bowlOrigin.y = 0.75f;
    kachSmallWork.bowlOrigin.z = 0;
    kachSmallWork.ballVelocity.x = 0;
    kachSmallWork.ballVelocity.z = -0.6f - FTBL.GetRandomNumberInRange(0.2f);
    kachSmallWork.ballVelocity.y = -kachSmallWork.ballVelocity.z / 3;
    kachSmallWork.soundFlags = 0;
    UpdateKachBall(&kachSmallWork.ballPosition, &kachSmallWork.ballVelocity, &kachSmallWork.bowlOrigin, 8192);
    position.x = position.y = position.z = 0;
    FTBL.EV_AT_SetPos(KACH_BALL, 0x38000000, &position);
    rotation.x = 0;
    rotation.y = 8192;
    rotation.z = 0;
    FTBL.EV_AT_SetPos(KACH_BOWL, 0x38000000, &kachSmallWork.bowlOrigin);
    FTBL.EV_AT_SetAngY_0(KACH_BOWL, 0x38000000, &rotation, 0);
}
void KachSmallRoll(void *data) {
    kachSmallWork.result = UpdateKachBall(&kachSmallWork.ballPosition, &kachSmallWork.ballVelocity, &kachSmallWork.bowlOrigin, 8192);
    FTBL.EV_AT_SetPos(KACH_BALL, 0x38000000, &kachSmallWork.ballPosition);
    if (kachSmallWork.result >> 8) {
        FTBL.DebugLogToFileRemoved("on \n");
        FTBL.SetDebugScreenTextPosition(0, 8);
        FTBL.DebugLogToScreen("****");
        if (!(kachSmallWork.soundFlags & 0xff00)) {
            FTBL.SetDebugScreenTextPosition(0, 10);
            FTBL.DebugLogToScreen("HIT");
            FTBL.DebugLogToFileRemoved("HIT\n");
            if (kachSmallWork.soundFlags & 2)
                FTBL.Loop3DSoundEffect(1264);
            else {
                kachSmallWork.soundFlags |= 2;
                FTBL.Loop3DSoundEffect(1261);
            }
            kachSmallWork.soundFlags = (kachSmallWork.soundFlags & 255) | 4096;
        }
    }
    if (kachSmallWork.soundFlags & 0xff00)
        kachSmallWork.soundFlags -= 256;
    kachSmallWork.result &= 255;
    if (kachSmallWork.result)
        FTBL.HLib_DestroyCurrentTask();
}
void KachSmallNextAfter(HLibTaskCallback callback, int frames) {
    kachSmallWork.phase = 0;
    kachSmallWork.result = 0;
    kachSmallWork.timer = 0;
    FTBL.HLib_SetCurrentTaskTo(callback);
    if (frames)
        FTBL.HLib_SetupTaskDelay(frames);
}
void KachSmallNext(HLibTaskCallback callback) {
    kachSmallWork.phase = 0;
    kachSmallWork.result = 0;
    kachSmallWork.timer = 0;
    FTBL.HLib_SetCurrentTaskTo(callback);
}

int kachSavedFloor;
HLibTask *kachMainTask;
shen_name kachDealer;
KachSmallWork kachSmallWork;
