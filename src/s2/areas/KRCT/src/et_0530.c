#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/KRCT/src/krct.h"

shen_name krctMorningCharacters[] = {KRCT_SHENHUA, INVALID_CHARACTER};
shen_name krctMorningReservedCharacters[] = {KRCT_SHENHUA, INVALID_CHARACTER};

void BeginMorningConversation(KrctAuthorWork *work) {
    HLibTask *task;
    KrctAuthorLoopWork *loop;
    task = FTBL.HLib_EnqueueTaskWithParameter(MorningConversationLoop, 4, 11, sizeof(KrctAuthorLoopWork), TASK_EVNT);
    loop = FTBL.HLib_GetTaskParameter(task);
    loop->parent = work;
    loop->frame = 0;
    FTBL.SetPlayerGameFlags(4, 1);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.ST_LoadTitleFade();
    FTBL.EV_authSceneCtrl(krctAuthorNames[work->selection]);
    work->state = 2;
}

void MorningConversationLoop(void *data) {
    KrctAuthorLoopWork *loop = data;
    loop->frame = FTBL.EV_authSceneCtrl(-6);
    if (loop->frame == 0)
        ConfigureMorningCharacters();
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        RestoreMorningCharacters();
        loop->parent->state = 4;
        FTBL.HLib_DestroyCurrentEventTask();
    }
}

void PrepareMorningConversation(int selection) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.ReinitializeLights(1);
    FTBL.SetLightFlagForIndex(0, 2);
    FTBL.SetLightEntryIndex(0, 1);
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.SetMapModelEnabled(0, 0);
}

void FinishMorningConversation(KrctAuthorWork *work) {
    FTBL.SetMapModelEnabled(1, 0);
    *work->result = -1;
    FTBL.HLib_DestroyTask(work->task);
}

void ConfigureMorningCharacters(void) {
    int i;
    SuspendCharacter(KRCT_RYO);
    SuspendCharacter(KRCT_SHENHUA);
    SuspendProp(SHEN_NAME4('a', '1', '9', '9'));
    SuspendProp(SHEN_NAME4('a', '1', '9', '7'));
    SuspendProp(SHEN_NAME4('a', '2', '7', '1'));
    SuspendProp(SHEN_NAME4('a', '2', '7', '2'));
    SuspendProp(SHEN_NAME4('a', '2', '7', '3'));
    for (i = 0; krctMorningCharacters[i] != -1; ++i)
        SuspendCharacter(krctMorningCharacters[i]);
}

void RestoreMorningCharacters(void) {
    RestoreCharacter(KRCT_RYO);
    RestoreCharacter(KRCT_SHENHUA);
    RestoreProp(SHEN_NAME4('a', '1', '9', '9'));
    RestoreProp(SHEN_NAME4('a', '1', '9', '7'));
    RestoreProp(SHEN_NAME4('a', '2', '7', '1'));
    RestoreProp(SHEN_NAME4('a', '2', '7', '2'));
    RestoreProp(SHEN_NAME4('a', '2', '7', '3'));
    RestoreProp(SHEN_NAME4('a', '0', '1', '6'));
}
#endif
