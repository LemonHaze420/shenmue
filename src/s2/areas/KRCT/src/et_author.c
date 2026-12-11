#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/KRCT/src/krct.h"

KrctPrepare krctPrepare[16] = {PrepareFirstConversation, PrepareTorchConversation, PreparePhotoConversation, PreparePhotoConversation, PreparePhotoConversation,
    PreparePhotoConversation, PreparePhotoConversation, PrepareLateConversation, PrepareLateConversation, PrepareBranchConversation, PrepareBranchConversation,
    PrepareBranchConversation, PrepareBranchConversation, PrepareMorningConversation, PrepareWindConversation, PrepareNullsub};
KrctAction krctBegin[16] = {BeginFirstConversation, BeginTorchConversation, BeginPhotoConversation, BeginPhotoConversation, BeginPhotoConversation,
    BeginPhotoConversation, BeginPhotoConversation, BeginLateConversation, BeginLateConversation, BeginBranchConversation, BeginBranchConversation,
    BeginBranchConversation, BeginBranchConversation, BeginMorningConversation, BeginWindConversation, BeginReturnConversation};
KrctAction krctFinish[16] = {FinishFirstConversation, FinishTorchConversation, FinishPhotoConversation, FinishPhotoConversation, FinishPhotoConversation,
    FinishPhotoConversation, FinishPhotoConversation, FinishLateConversation, FinishLateConversation, FinishBranchConversation, FinishBranchConversation,
    FinishBranchConversation, FinishBranchConversation, FinishMorningConversation, FinishWindConversation, FinishReturnConversation};
shen_name krctAuthorNames[16] = {SHEN_NAME4('A', '0', '7', '0'), SHEN_NAME4('A', '1', '8', '0'), SHEN_NAME4('A', '0', '9', '0'), SHEN_NAME4('A', '0', '9', '1'),
    SHEN_NAME4('A', '0', '9', '2'), SHEN_NAME4('A', '0', '9', '3'), SHEN_NAME4('A', '0', '9', '4'), SHEN_NAME4('A', '2', '4', '0'),
    SHEN_NAME4('A', '2', '4', '1'), SHEN_NAME4('A', '2', '5', '0'), SHEN_NAME4('A', '2', '5', '1'), SHEN_NAME4('A', '2', '5', '2'),
    SHEN_NAME4('A', '2', '5', '3'), SHEN_NAME4('A', '3', '0', '0'), SHEN_NAME4('A', '3', '1', '0'), SHEN_NAME4('A', '1', '7', '0')};

void QueueKrctAuthor(int *result) {
    HLibTask *task;
    KrctAuthorWork *work;
    int selection;
    task = FTBL.HLib_EnqueueTaskWithParameter(KrctAuthorMain, 4, 11, sizeof(KrctAuthorWork), SHEN_NAME4('K', 'R', 'A', 'U'));
    work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->state = 1;
    selection = *result;
    work->selection = selection;
    work->result = result;
    krctPrepare[selection](selection);
}

void KrctAuthorMain(void *data) {
    KrctAuthorWork *work = data;
    switch (work->state) {
    case 1:
        krctBegin[work->selection](work);
        break;
    case 3:
        if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'F', 'T'))) {
            work->state = 1;
            work->selection = 11;
        } else {
            FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'F', 'T'));
            FTBL.CheckHelpIcon(0x100000, 0, 3);
        }
        break;
    case 4:
        krctFinish[work->selection](work);
        break;
    }
}

void SuspendCharacter(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}

void RestoreCharacter(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 1);
    FTBL.EV_SetCharaControllerFlags(character, 2, 1);
    FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
}

void SuspendProp(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
}

void RestoreProp(shen_name character) {
    FTBL.EV_DisableCharacterDisplay(character);
    do {
        FTBL.EV_SetCharaControllerFlags(character, 1, 1);
        FTBL.EV_SetCharaControllerFlags(character, 2, 1);
        FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    } while (0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif
