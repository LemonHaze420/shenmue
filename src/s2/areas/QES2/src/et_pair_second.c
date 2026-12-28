#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/QES2/src/qes2.h"

static shen_name qes2SecondPairedCharacters[3];
static short qes2SecondPairedPhase;

void InitializeQes2SecondPairedSequence(float x, float y, float z, float degrees) {
    qes2SecondPairedPhase = 0;
    EVT_AT_SetPos(QES_BASE, QES_INVALID, x, y, z, 0);
    EVT_AT_SetAngY(QES_BASE, QES_INVALID, degrees, 0);
}

void SetQes2SecondPairedCharacters(shen_name first, shen_name second, shen_name third) {
    qes2SecondPairedCharacters[0] = first;
    qes2SecondPairedCharacters[1] = second;
    qes2SecondPairedCharacters[2] = third;
    FTBL.adfsSetCameraIdxForChara(second, SHEN_NAME4('d', 'a', 'm', 'y'));
    FTBL.adfsSetCameraIdxForChara(third, SHEN_NAME4('d', 'a', 'm', 'B'));
}

int UpdateQes2SecondPairedSequence(int *result) {
    int outcome = -1;
    switch (qes2SecondPairedPhase) {
    case 0:
        EVT_AT_CharaDisp(qes2SecondPairedCharacters[1], 0, 0);
        EVT_AT_CharaDisp(qes2SecondPairedCharacters[2], 0, 0);
        EVT_AT_SetPos(qes2SecondPairedCharacters[0], QES_BASE, 18.5f, 0, -7, 0);
        EVT_AT_SetAngY(qes2SecondPairedCharacters[0], QES_BASE, 180, 0);
        EVT_AT_SetPos(qes2SecondPairedCharacters[0], QES_BASE, 0, 0, -2.5f, 0);
        EVT_AT_SetAngY(qes2SecondPairedCharacters[0], QES_BASE, 180, 0);
        EVT_AT_SetPos(qes2SecondPairedCharacters[1], qes2SecondPairedCharacters[0], 1.9f, 0, -2.2f, 0);
        EVT_AT_SetAngY(qes2SecondPairedCharacters[1], qes2SecondPairedCharacters[0], 0, 0);
        EVT_AT_SetMot(qes2SecondPairedCharacters[0], 8151, 0, 1, 0x40000000U, 0);
        EVT_AT_SetMot(qes2SecondPairedCharacters[1], 8169, 0, 1, 0x40000000U, 0);
        EVT_AT_SetCam(8011, QES_BASE, QES_BASE, 0, 0, 0);
        QueueSkQteWait(result, 256, 24, 16, Qes2SecondPairFirstSuccess, Qes2SecondPairFirstFailure, 0);
        qes2SecondPairedPhase = 1;
        break;
    case 1:
        if (result[3])
            qes2SecondPairedPhase = 4;
        else
            qes2SecondPairedPhase = 2;
        break;
    case 2:
        EVT_AT_SetPos(qes2SecondPairedCharacters[1], qes2SecondPairedCharacters[0], 0.4f, 0, -1.7f, 10);
        EVT_AT_SetAngY(qes2SecondPairedCharacters[1], qes2SecondPairedCharacters[0], 0, 10);
        EVT_AT_SetMot(qes2SecondPairedCharacters[0], 8160, 0, 1, 0, 10);
        EVT_AT_SetMot(qes2SecondPairedCharacters[1], 8173, 0, 1, 0, 10);
        QueueSkQteWait(result, 512, 24, 16, Qes2SecondPairSplitSuccess, Qes2SecondPairDoubleFailure, 0);
        qes2SecondPairedPhase = 3;
        break;
    case 3:
        if (result[3])
            qes2SecondPairedPhase = 8;
        else
            qes2SecondPairedPhase = 9;
        break;
    case 4:
        EVT_AT_SetCam(8013, QES_BASE, QES_BASE, 0, 0, 0);
        QueueSkQteWait(result, 4, 24, 16, Qes2SecondPairRecovery, Qes2SecondPairFailure, 20);
        qes2SecondPairedPhase = 5;
        break;
    case 5:
        if (result[3])
            qes2SecondPairedPhase = 8;
        else
            qes2SecondPairedPhase = 6;
        break;
    case 6:
        EVT_AT_SetPos(qes2SecondPairedCharacters[2], qes2SecondPairedCharacters[0], -0.2f, 0, -1.8f, 20);
        EVT_AT_SetAngY(qes2SecondPairedCharacters[2], qes2SecondPairedCharacters[0], 0, 20);
        EVT_AT_SetMot(qes2SecondPairedCharacters[0], 8142, 0, 1, 0x40000000U, 20);
        EVT_AT_SetMot(qes2SecondPairedCharacters[2], 8177, 0, 1, 0x40000000U, 20);
        QueueSkQteWait(result, 512, 24, 16, Qes2SecondPairCounterSuccess, Qes2SecondPairCounterFailure, 0);
        qes2SecondPairedPhase = 7;
        break;
    case 7:
        if (result[3])
            qes2SecondPairedPhase = 8;
        else
            qes2SecondPairedPhase = 9;
        break;
    case 8:
        FTBL.ClearConversationTaskRegistration(qes2SecondPairedCharacters[1]);
        FTBL.ClearConversationTaskRegistration(qes2SecondPairedCharacters[2]);
        outcome = 1;
        break;
    case 9:
        FTBL.ClearConversationTaskRegistration(qes2SecondPairedCharacters[1]);
        FTBL.ClearConversationTaskRegistration(qes2SecondPairedCharacters[2]);
        outcome = 0;
        break;
    default:
        break;
    }
    return outcome;
}

int Qes2SecondPairFirstSuccess(void) {
    EVT_AT_DispBlur(qes2SecondPairedCharacters[0], 5, 15, 2, 0, 30, 0);
    EVT_AT_SetCam(8000, QES_BASE, QES_BASE, 0, 0, 30);
    EVT_AT_SetPos(qes2SecondPairedCharacters[2], QES_BASE, -2.2f, 0, 1.3f, 30);
    EVT_AT_SetAngY(qes2SecondPairedCharacters[2], QES_BASE, 270, 30);
    EVT_AT_SetMot(qes2SecondPairedCharacters[2], 8189, 0, 1, 0x40000000U, 30);
    EVT_AT_SetVoice("S2BVA001", 0);
    EVT_AT_SetVoice("S2BVC023", 40);
    return 50;
}

int Qes2SecondPairFirstFailure(void) {
    EVT_AT_SetPos(qes2SecondPairedCharacters[1], qes2SecondPairedCharacters[0], 1.9f, 0, -2.2f, 0);
    EVT_AT_SetAngY(qes2SecondPairedCharacters[1], qes2SecondPairedCharacters[0], 0, 0);
    EVT_AT_SetPos(qes2SecondPairedCharacters[2], QES_BASE, -1.2f, 0, 1.3f, 0);
    EVT_AT_SetAngY(qes2SecondPairedCharacters[2], QES_BASE, 270, 0);
    EVT_AT_SetMot(qes2SecondPairedCharacters[0], 8156, 20, 1, 0x44000000U, 0);
    EVT_AT_SetMot(qes2SecondPairedCharacters[1], 8171, 20, 1, 0x44000000U, 0);
    EVT_AT_SetMot(qes2SecondPairedCharacters[2], 8189, 0, 1, 0x40000000U, 0);
    EVT_AT_SetCam(8002, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetVoice("S2BVC007", 0);
    return 20;
}

int Qes2SecondPairSplitSuccess(void) {
    EVT_AT_DispBlur(qes2SecondPairedCharacters[0], 5, 15, 2, 0, 10, 0);
    EVT_AT_DispBlur(qes2SecondPairedCharacters[0], 6, 15, 2, 0, 10, 30);
    EVT_AT_SetPos(qes2SecondPairedCharacters[2], qes2SecondPairedCharacters[0], -0.2f, 0, -3.4000001f, 0);
    EVT_AT_SetAngY(qes2SecondPairedCharacters[2], qes2SecondPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qes2SecondPairedCharacters[2], 8187, 15, 1, 0x44000000U, 0);
    EVT_AT_SetCam(8004, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCam(8017, QES_BASE, QES_BASE, 0, 0, 45);
    EVT_AT_CharaDisp(QES_REN, 45, 1);
    EVT_AT_SetVoice("S2BVC029", 10);
    EVT_AT_SetVoice("S2BVB027", 40);
    return 90;
}

int Qes2SecondPairDoubleFailure(void) {
    EVT_AT_SetPos(qes2SecondPairedCharacters[1], qes2SecondPairedCharacters[0], 0.4f, 0, -1.7f, 0);
    EVT_AT_SetAngY(qes2SecondPairedCharacters[1], qes2SecondPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qes2SecondPairedCharacters[0], 8162, 15, 1, 0x44000000U, 0);
    EVT_AT_SetMot(qes2SecondPairedCharacters[1], 8175, 15, 1, 0x44000000U, 0);
    EVT_AT_SetCam(8003, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetVoice("S2BVA012", 0);
    return 60;
}

int Qes2SecondPairRecovery(void) {
    EVT_AT_SetPos(qes2SecondPairedCharacters[2], qes2SecondPairedCharacters[0], 1.1f, 0, -1.5f, 0);
    EVT_AT_SetAngY(qes2SecondPairedCharacters[2], qes2SecondPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qes2SecondPairedCharacters[0], 8153, 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(qes2SecondPairedCharacters[2], 8183, 0, 1, 0x40000000U, 0);
    EVT_AT_DispBlur(qes2SecondPairedCharacters[0], 6, 15, 2, 0, 10, 10);
    EVT_AT_SetCam(8008, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCam(8015, QES_BASE, QES_BASE, 0, 0, 30);
    EVT_AT_SetVoice("S2BVA002", 5);
    EVT_AT_SetVoice("S2BVC026", 35);
    return 80;
}

int Qes2SecondPairFailure(void) {
    EVT_AT_SetPos(qes2SecondPairedCharacters[2], qes2SecondPairedCharacters[0], -0.3f, 0, -1.7f, 0);
    EVT_AT_SetAngY(qes2SecondPairedCharacters[2], qes2SecondPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qes2SecondPairedCharacters[0], 8158, 10, 1, 0x44000000U, 0);
    EVT_AT_SetMot(qes2SecondPairedCharacters[2], 8185, 10, 1, 0x44000000U, 0);
    EVT_AT_SetCam(8005, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetVoice("S2BVB011", 10);
    return 30;
}

int Qes2SecondPairCounterSuccess(void) {
    EVT_AT_DispBlur(qes2SecondPairedCharacters[0], 6, 15, 2, 0, 10, 5);
    EVT_AT_SetCam(8009, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCam(8016, QES_BASE, QES_BASE, 0, 0, 20);
    EVT_AT_SetVoice("S2BVC019", 10);
    EVT_AT_SetVoice("S2BVC030", 15);
    return 50;
}

int Qes2SecondPairCounterFailure(void) {
    EVT_AT_SetPos(qes2SecondPairedCharacters[2], qes2SecondPairedCharacters[0], -0.2f, 0, -1.8f, 0);
    EVT_AT_SetAngY(qes2SecondPairedCharacters[2], qes2SecondPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qes2SecondPairedCharacters[0], 8144, 10, 1, 0x44000000U, 0);
    EVT_AT_SetMot(qes2SecondPairedCharacters[2], 8179, 10, 1, 0x44000000U, 0);
    EVT_AT_SetCam(8012, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetVoice("S2BVB007", 15); // @text EN: "Take this!" | JA: "くらえっ！"
    return 60;
}
#endif
