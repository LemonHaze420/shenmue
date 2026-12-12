#include "syw0_event_dc.h"
void Syw0Entry(void) {
    Syw0Start(g_entryPoint);
}
void Syw0QueueAuthor(shen_name author) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Syw0AuthorCallback, 4, 11, sizeof(Syw0AuthorWork), SYW0_TASK);
    Syw0AuthorWork *work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->phase = 1;
    work->author = author;
    Syw0DisablePlayer();
}
void Syw0AuthorCallback(void *data) {
    Syw0AuthorWork *work = data;
    switch (work->phase) {
    case 1:
        Syw0StartAuthor(work);
        break;
    case 3:
        Syw0ExitAuthor(work);
        break;
    }
}
void Syw0StartAuthor(Syw0AuthorWork *work) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Syw0AuthorLoop, 4, 11, sizeof(Syw0AuthorLoopWork), SYW0_TASK);
    Syw0AuthorLoopWork *loop = FTBL.HLib_GetTaskParameter(task);
    loop->parent = work;
    loop->frame = 0;

    if (work->author != SHEN_NAME4('A', 'U', '_', '1') && work->author != SHEN_NAME4('A', 'U', '_', '6'))
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_authSceneCtrl(work->author);
    work->phase = 2;
}
void Syw0AuthorLoop(void *data) {
    Syw0AuthorLoopWork *loop = data;
    loop->frame = FTBL.EV_authSceneCtrl(-6);

    if (loop->frame == 1) {
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SYW0_RYO), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SYW0_SYE), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SYW0_KNK), 1);
        Syw0SetupAuthorCharacters();
    }
    if (loop->parent->author == SHEN_NAME4('A', 'U', '_', '1') && loop->frame == FTBL.EV_authSceneCtrl(-5) - 30)
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    if (loop->parent->author == SHEN_NAME4('A', 'U', '_', '2')) {
        switch (loop->frame) {
        case 547:
            FTBL.ProcessAicaCommand(0x1200a0, 0);
            break;
        case 549:
            FTBL.QueueExtraTelop("\xb3\xb0\xcc\xe7\xc4\xba\xc9\xaa", 0);
            break;
        case 551:
            FTBL.EV_LoadAudio("0064A000", 0);
            break;
        default:
            break;
        }
    }
    if (loop->parent->author == SHEN_NAME4('A', 'U', '_', '5') && loop->frame == 1000 && FTBL.EV_GetShenmueFlag(255)) {
        FTBL.SetScenarioCharacterDrawControl(SYW0_RYO, 0, 0, 0);
        FTBL.SetScenarioCharacterDrawControl(SYW0_SYE, 0, 0, 0);
        FTBL.SetScenarioCharacterDrawControl(SYW0_KNK, 0, 0, 0);
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {

        if (loop->parent->author == SHEN_NAME4('A', 'U', '_', '5') && FTBL.EV_GetShenmueFlag(255)) {
            FTBL.SetScenarioCharacterDrawControl(SYW0_RYO, 1, 0, 0);
            FTBL.SetScenarioCharacterDrawControl(SYW0_SYE, 1, 0, 0);
            FTBL.SetScenarioCharacterDrawControl(SYW0_KNK, 1, 0, 0);
        }
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SYW0_RYO), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SYW0_SYE), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SYW0_KNK), 1);
        Syw0FinishAuthorCharacters();
        loop->parent->phase = 3;
        FTBL.HLib_DestroyCurrentEventTask();
    }
}
void Syw0DisablePlayer(void) {
    FTBL.SetPlayerControlEnabled(0);
}
void Syw0ExitAuthor(Syw0AuthorWork *work) {
    FTBL.HLib_DestroyTask(work->task);
}
void Syw0SetupAuthorCharacters(void) {
    int i;
    Syw0AuthorCharacter(SYW0_RYO);
    for (i = 0; syw0AuthorCharacters[i] != SYW0_INVALID; ++i)
        Syw0AuthorCharacter(syw0AuthorCharacters[i]);
}
void Syw0FinishAuthorCharacters(void) {
    int i;
    Syw0FinishAuthorCharacter(SYW0_RYO);
    for (i = 0; syw0AuthorCharacters[i] != SYW0_INVALID; ++i)
        Syw0FinishAuthorCharacter(syw0AuthorCharacters[i]);
}
void Syw0AuthorCharacter(shen_name character) {
    float values[4];
    values[0] = 1;
    values[1] = .3f;
    values[2] = .3f;
    values[3] = .3f;
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
    FTBL.SetScenarioReflectorBoardValues(character, values);
    FTBL.SetRefBoardParamsForCharaById(character, 1);
    FTBL.SetFaceFlagsForChara(FTBL.ctrlGetCharaByName(character), 0);
}
void Syw0FinishAuthorCharacter(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
}
const shen_name syw0Characters[] = {SYW0_RYO, SYW0_SYE, SYW0_KNK, SYW0_KSY, SYW0_KSM, -1};
