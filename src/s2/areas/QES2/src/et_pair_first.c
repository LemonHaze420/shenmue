#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/QES2/src/qes2.h"

static shen_name qes2FirstPairedCharacters[3];
static short qes2FirstPairedPhase;

void InitializeQes2FirstPairedSequence(float x, float y, float z, float degrees) {
    qes2FirstPairedPhase = 0;
    EVT_AT_SetPos(QES_BASE, QES_INVALID, x, y, z, 0);
    EVT_AT_SetAngY(QES_BASE, QES_INVALID, degrees, 0);
}

void SetQes2FirstPairedCharacters(shen_name first, shen_name second, shen_name third) {
    qes2FirstPairedCharacters[0] = first;
    qes2FirstPairedCharacters[1] = second;
    qes2FirstPairedCharacters[2] = third;
    FTBL.adfsSetCameraIdxForChara(second, SHEN_NAME4('d', 'a', 'm', 'y'));
    FTBL.adfsSetCameraIdxForChara(third, SHEN_NAME4('d', 'a', 'm', 'B'));
}

int UpdateQes2FirstPairedSequence(int *result) {
    int outcome = -1;
    switch (qes2FirstPairedPhase) {
    case 0:
        EVT_AT_CharaDisp(qes2FirstPairedCharacters[1], 0, 0);
        EVT_AT_CharaDisp(qes2FirstPairedCharacters[2], 0, 1);
        EVT_AT_SetPos(qes2FirstPairedCharacters[0], QES_BASE, 0, 0, 2.5f, 0);
        EVT_AT_SetAngY(qes2FirstPairedCharacters[0], QES_BASE, 0, 0);
        EVT_AT_SetPos(qes2FirstPairedCharacters[1], qes2FirstPairedCharacters[0], -2.3f, 0, -2.7f, 0);
        EVT_AT_SetAngY(qes2FirstPairedCharacters[1], qes2FirstPairedCharacters[0], 0, 0);
        EVT_AT_SetMot(qes2FirstPairedCharacters[0], 8152, 0, 1, 0x40000000U, 0);
        EVT_AT_SetMot(qes2FirstPairedCharacters[1], 8170, 0, 1, 0x40000000U, 0);
        QueueSkQteWait(result, 256, 24, 16, Qes2PairFirstSuccess, Qes2PairFirstFailure, 10);
        EVT_AT_SetCam(7000, QES_BASE, QES_BASE, 0, 0, 0);
        qes2FirstPairedPhase = 1;
        break;
    case 1:
        if (result[3])
            qes2FirstPairedPhase = 4;
        else
            qes2FirstPairedPhase = 2;
        break;
    case 2:
        EVT_AT_CharaDisp(qes2FirstPairedCharacters[2], 0, 0);
        EVT_AT_SetPos(qes2FirstPairedCharacters[2], QES_BASE, -2.9000001f, 0, -1.2f, 0);
        EVT_AT_SetAngY(qes2FirstPairedCharacters[2], QES_BASE, 180, 0);
        EVT_AT_SetMot(qes2FirstPairedCharacters[2], 8190, 0, 1, 0x40000000U, 0);
        QueueSkQteWait(result, 512, 24, 16, Qes2PairSplitSuccess, Qes2PairDoubleFailure, 0);
        EVT_AT_SetCam(7001, QES_BASE, QES_BASE, 0, 0, 0);
        qes2FirstPairedPhase = 3;
        break;
    case 3:
        if (result[3])
            qes2FirstPairedPhase = 8;
        else
            qes2FirstPairedPhase = 9;
        break;
    case 4:
        EVT_AT_SetPos(qes2FirstPairedCharacters[2], qes2FirstPairedCharacters[0], 0.5f, 0, -2, 30);
        EVT_AT_SetAngY(qes2FirstPairedCharacters[2], qes2FirstPairedCharacters[0], 0, 30);
        EVT_AT_SetMot(qes2FirstPairedCharacters[0], 8154, 0, 1, 0x40000000U, 30);
        EVT_AT_SetMot(qes2FirstPairedCharacters[2], 8184, 0, 1, 0x40000000U, 30);
        QueueSkQteWait(result, 64, 24, 16, Qes2PairSecondRecovery, Qes2PairSecondFailure, 20);
        EVT_AT_SetCam(7005, QES_BASE, QES_BASE, 0, 0, 30);
        qes2FirstPairedPhase = 5;
        break;
    case 5:
        if (result[3])
            qes2FirstPairedPhase = 8;
        else
            qes2FirstPairedPhase = 6;
        break;
    case 6:
        EVT_AT_SetPos(qes2FirstPairedCharacters[2], qes2FirstPairedCharacters[0], 1.5f, 0, 0.8f, 0);
        EVT_AT_SetAngY(qes2FirstPairedCharacters[2], qes2FirstPairedCharacters[0], 0, 0);
        EVT_AT_SetMot(qes2FirstPairedCharacters[0], 8143, 0, 1, 0x40000000U, 0);
        EVT_AT_SetMot(qes2FirstPairedCharacters[2], 8178, 0, 1, 0x40000000U, 0);
        EVT_AT_SetCam(7007, QES_BASE, QES_BASE, 0, 0, 0);
        QueueSkQteWait(result, 512, 24, 16, Qes2PairCounterSuccess, Qes2PairCounterFailure, 0);
        qes2FirstPairedPhase = 7;
        break;
    case 7:
        if (result[3])
            qes2FirstPairedPhase = 8;
        else
            qes2FirstPairedPhase = 9;
        break;
    case 8:
        FTBL.ClearConversationTaskRegistration(qes2FirstPairedCharacters[1]);
        FTBL.ClearConversationTaskRegistration(qes2FirstPairedCharacters[2]);
        outcome = 1;
        break;
    case 9:
        FTBL.ClearConversationTaskRegistration(qes2FirstPairedCharacters[1]);
        FTBL.ClearConversationTaskRegistration(qes2FirstPairedCharacters[2]);
        outcome = 0;
        break;
    default:
        break;
    }
    return outcome;
}

int Qes2PairFirstSuccess(void) {
    EVT_AT_DispBlur(qes2FirstPairedCharacters[0], 8, 10, 1, 0, 20, 0);
    EVT_AT_CharaDisp(qes2FirstPairedCharacters[2], 0, 0);
    EVT_AT_SetPos(qes2FirstPairedCharacters[2], QES_BASE, -2.9000001f, 0, -1.2f, 0);
    EVT_AT_SetAngY(qes2FirstPairedCharacters[2], QES_BASE, 180, 0);
    EVT_AT_SetMot(qes2FirstPairedCharacters[2], 8190, 0, 1, 0x40000000U, 0);
    EVT_AT_SetVoice("S2BVA005", 20);
    return 0;
}

int Qes2PairFirstFailure(void) {
    EVT_AT_SetPos(qes2FirstPairedCharacters[0], QES_BASE, 0, 0, 2.5f, 0);
    EVT_AT_SetAngY(qes2FirstPairedCharacters[0], QES_BASE, 0, 0);
    EVT_AT_SetPos(qes2FirstPairedCharacters[1], qes2FirstPairedCharacters[0], 0, 0, 0, 0);
    EVT_AT_SetAngY(qes2FirstPairedCharacters[1], qes2FirstPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qes2FirstPairedCharacters[0], 8157, 40, 1, 0x44000000U, 0);
    EVT_AT_SetMot(qes2FirstPairedCharacters[1], 8172, 40, 1, 0x44000000U, 0);
    EVT_AT_SetFaceLooks(qes2FirstPairedCharacters[0], 6, 8, 1, 10);
    EVT_AT_SetFaceLooks(qes2FirstPairedCharacters[0], 1, 8, 1, 30);
    EVT_AT_SetVoice("S2BVB008", 0);
    EVT_AT_SetCam(7013, QES_BASE, QES_BASE, 0, 0, 0);
    return 30;
}

int Qes2PairSplitSuccess(void) {
    EVT_AT_SetPos(qes2FirstPairedCharacters[1], qes2FirstPairedCharacters[0], 0.3f, 0, -1.8f, 0);
    EVT_AT_SetAngY(qes2FirstPairedCharacters[1], qes2FirstPairedCharacters[0], 0, 0);
    EVT_AT_SetPos(qes2FirstPairedCharacters[2], qes2FirstPairedCharacters[0], 0, 0, -2.7f, 0);
    EVT_AT_SetAngY(qes2FirstPairedCharacters[2], qes2FirstPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qes2FirstPairedCharacters[0], 8161, 0, 1, 0x44000000U, 0);
    EVT_AT_SetMot(qes2FirstPairedCharacters[1], 8174, 0, 1, 0x44000000U, 0);
    EVT_AT_SetMot(qes2FirstPairedCharacters[2], 8188, 0, 1, 0x44000000U, 0);
    EVT_AT_DispBlur(qes2FirstPairedCharacters[0], 6, 10, 2, 0, 5, 0);
    EVT_AT_DispBlur(qes2FirstPairedCharacters[0], 6, 10, 2, 0, 10, 30);
    EVT_AT_CharaDisp(QES_REN, 30, 1);
    EVT_AT_SetCam(7003, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCam(7004, QES_BASE, QES_BASE, 0, 0, 30);
    EVT_AT_SetCam(7015, QES_BASE, QES_BASE, 0, 0, 60);
    EVT_AT_SetVoice("S2BVC020", 40);
    EVT_AT_SetVoice("S2BVB022", 50);
    return 100;
}

int Qes2PairDoubleFailure(void) {
    EVT_AT_SetPos(qes2FirstPairedCharacters[1], qes2FirstPairedCharacters[0], 0.2f, 0, -1.9f, 0);
    EVT_AT_SetAngY(qes2FirstPairedCharacters[1], qes2FirstPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qes2FirstPairedCharacters[0], 8163, 30, 1, 0x44000000U, 0);
    EVT_AT_SetMot(qes2FirstPairedCharacters[1], 8176, 30, 1, 0x44000000U, 0);
    EVT_AT_SetCam(7002, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetVoice("S2BVB009", 0);
    EVT_AT_SetFaceLooks(qes2FirstPairedCharacters[0], 6, 8, 1, 5);
    return 60;
}

int Qes2PairSecondRecovery(void) {
    EVT_AT_DispBlur(qes2FirstPairedCharacters[0], 1, 10, 2, 0, 15, 0);
    EVT_AT_DispBlur(qes2FirstPairedCharacters[0], 4, 10, 2, 0, 20, 20);
    EVT_AT_SetCam(7011, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCam(7014, QES_BASE, QES_BASE, 0, 0, 40);
    EVT_AT_SetFaceLooks(qes2FirstPairedCharacters[2], 6, 8, 1, 5);
    EVT_AT_SetVoice("S2BVA002", 0);
    EVT_AT_SetVoice("S2BVC023", 35);
    return 60;
}

int Qes2PairSecondFailure(void) {
    EVT_AT_SetCam(7006, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetPos(qes2FirstPairedCharacters[2], qes2FirstPairedCharacters[0], -0.2f, 0, -2.4000001f, 0);
    EVT_AT_SetAngY(qes2FirstPairedCharacters[2], qes2FirstPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qes2FirstPairedCharacters[0], 8159, 10, 1, 0, 0);
    EVT_AT_SetMot(qes2FirstPairedCharacters[2], 8186, 10, 1, 0, 0);
    EVT_AT_SetVoice("S2BVA009", 15);
    return 45;
}

int Qes2PairCounterSuccess(void) {
    EVT_AT_DispBlur(qes2FirstPairedCharacters[0], 1, 10, 2, 0, 20, 0);
    EVT_AT_SetCam(7008, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetVoice("S2BVC004", 0);
    EVT_AT_SetVoice("S2BVA003", 10);
    return 35;
}

int Qes2PairCounterFailure(void) {
    EVT_AT_SetAngY(qes2FirstPairedCharacters[0], qes2FirstPairedCharacters[0], -45, 0);
    EVT_AT_SetPos(qes2FirstPairedCharacters[2], qes2FirstPairedCharacters[0], 0.8f, 0, -1.5f, 0);
    EVT_AT_SetAngY(qes2FirstPairedCharacters[2], qes2FirstPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qes2FirstPairedCharacters[0], 8145, 20, 1, 0x44000000U, 0);
    EVT_AT_SetMot(qes2FirstPairedCharacters[2], 8180, 20, 1, 0x44000000U, 0);
    EVT_AT_SetFaceLooks(qes2FirstPairedCharacters[0], 6, 8, 1, 5);
    EVT_AT_SetCam(7010, QES_BASE, QES_BASE, 0, 0, 0);
    EVT_AT_SetCam(7012, QES_BASE, QES_BASE, 0, 0, 30);
    EVT_AT_SetVoice("S2BVC013", 0);
    EVT_AT_SetVoice("S2BVA012", 30);
    return 60;
}
#endif
