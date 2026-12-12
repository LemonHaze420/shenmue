#include "mfw0_event_dc.h"
#include "training_hand_poses_dc.h"

shen_name mfw0AuthorCharacters[] = {MFW0_TKR, MFW0_INVALID};

void RunMfw0Event(int entry) {
    QueueMfw0Event(entry);
}

void Mfw0QueueAuthor(shen_name author) {
    HLibTask *task;
    Mfw0AuthorWork *work;
    FTBL.DebugLogToFileRemoved("Auth Start %c%c%c%c\n", author & 255, (author >> 8) & 255, (author >> 16) & 255, author >> 24);
    task = FTBL.HLib_EnqueueTaskWithParameter(Mfw0AuthorCallback, 4, 11, sizeof(Mfw0AuthorWork), MFW0_TASK);
    work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->phase = 1;
    work->author = author;
    Mfw0BeginAuthor();
    switch (work->author) {
    case SHEN_NAME4('A', 'U', '_', '8'):
    case SHEN_NAME4('A', 'U', '_', '0'):
    case SHEN_NAME4('A', 'U', '_', '6'):
    case SHEN_NAME4('A', 'U', '_', '7'):
    case SHEN_NAME4('A', 'U', '_', '9'):
    case SHEN_NAME4('A', 'U', '_', 'A'):
        FTBL.EV_authSceneCtrl(-7);
        break;
    default:
        FTBL.EV_authSceneCtrl(-8);
        break;
    }
    Mfw0AuthorCallback(work);
}

void Mfw0AuthorCallback(void *data) {
    Mfw0AuthorWork *work = data;
    switch (work->phase) {
    case 1:
        Mfw0QueueAuthorLoop(work);
        break;
    case 3:
        Mfw0EndAuthor(work);
        break;
    }
}

void Mfw0QueueAuthorLoop(Mfw0AuthorWork *work) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Mfw0AuthorLoop, 4, 11, sizeof(Mfw0AuthorLoopWork), MFW0_TASK);
    Mfw0AuthorLoopWork *loop = FTBL.HLib_GetTaskParameter(task);
    loop->parent = work;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    loop->frame = 0;
#endif
    FTBL.EV_authSceneCtrl(work->author);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    Mfw0PrepareAuthorCharacters();
#endif
    work->phase = 2;
    Mfw0AuthorLoop(loop);
}

void Mfw0AuthorLoop(void *data) {
    Mfw0AuthorLoopWork *loop = data;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    loop->frame = (short)FTBL.EV_authSceneCtrl(-6);
    switch (loop->frame) {
    case 0:
        Mfw0PrepareAuthorCharacters();
        break;
    case 1:
        ResetTrainingAuthorCharacter(MFW0_RYO);
        ResetTrainingAuthorCharacter(MFW0_TKR);
        break;
    }
#else
    short frame = (short)FTBL.EV_authSceneCtrl(-6);
    if (frame == 1) {
        ResetTrainingAuthorCharacter(MFW0_RYO);
        ResetTrainingAuthorCharacter(MFW0_TKR);
    }
#endif
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (loop->parent->author == SHEN_NAME4('A', 'U', '_', 'A') && frame == 358)
        Mfw0CreateSplash();
#endif
    if (!FTBL.EV_authSceneCtrl(-1)) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (loop->parent->author == SHEN_NAME4('A', 'U', '_', '1') || loop->parent->author == SHEN_NAME4('A', 'U', '_', 'B')) {
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MFW0_RYO), 1, (void *)mfw0HandPose, 0);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MFW0_RYO), 0, (void *)mfw0HandPose, 0);
        }
#endif
        Mfw0RestoreAuthorCharacters();
        loop->parent->phase = 3;
        FTBL.HLib_DestroyCurrentTask();
    }
}

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
unsigned mfw0SplashEffect __attribute__((section(".bss")));
unsigned short mfw0SplashFrames = 0;
void Mfw0CreateSplash(void) {
    Vector3 volume, velocity, variance, position;
    volume.x = .2f;
    volume.y = 0;
    volume.z = .2f;
    velocity.x = .0074509755f;
    velocity.y = .059999995f;
    velocity.z = .016078435f;
    variance.x = .015294112f;
    variance.y = .041176476f;
    variance.z = .039607845f;
    position.x = 160.66f;
    position.y = 99.800003f;
    position.z = 231.60001f;
    FTBL.HLib_EnqueueTaskWithoutParameter(Mfw0SplashCallback, 4, 11, MFW0_TASK);
    mfw0SplashEffect = FTBL.CreateSplashEffect(&position, &volume, 1000, .02f, 0, 98, 0, 0);
    FTBL.SetParticleEffectColour(1, mfw0SplashEffect, 255, 175, 175, 255);
    FTBL.SetParticleEffectPosition(1, mfw0SplashEffect, &position, &volume);
    FTBL.SetParticleEffectVelocity(1, mfw0SplashEffect, &velocity, &variance);
    FTBL.SetParticleEffectBirthRate(1, mfw0SplashEffect, .1f);
    FTBL.SetParticleEffectSize(1, mfw0SplashEffect, .012549019418656826f, .012549019418656826f);
    FTBL.ResumeParticleEffect(1, mfw0SplashEffect);
}
void Mfw0SplashCallback(void *data) {
    switch (mfw0SplashFrames) {
    case 20:
        FTBL.SetParticleEffectBirthRate(1, mfw0SplashEffect, 0);
        break;
    case 45:
        mfw0SplashFrames = 0;
        FTBL.SuspendParticleEffect(1, mfw0SplashEffect);
        FTBL.FreeParticleEffect(1, mfw0SplashEffect);
        FTBL.HLib_DestroyCurrentTask();
        return;
    default:
        if (!FTBL.EV_authSceneCtrl(-1))
            FTBL.HLib_DestroyCurrentTask();
        break;
    }
    ++mfw0SplashFrames;
}
#endif
void Mfw0BeginAuthor(void) {
    char reserved[12];
    FTBL.SetPlayerControlEnabled(0);
}

void Mfw0EndAuthor(Mfw0AuthorWork *work) {
    FTBL.HLib_DestroyTask(work->task);
    FTBL.EV_authSceneCtrl(-8);
}

void Mfw0PrepareAuthorCharacters(void) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    Vector3 zero = {0, 0, 0};
#endif
    int index;
    Mfw0AuthorCharacter(MFW0_RYO);
    Mfw0RestoreAuthorProp(MFW0_AB10);
    Mfw0RestoreAuthorProp(MFW0_AB11);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MFW0_RYO), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MFW0_RYO), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MFW0_TKR), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MFW0_TKR), 1, 0, 0);
#endif
    index = 0;
    if (mfw0AuthorCharacters[0] != MFW0_INVALID) {
        do {
            Mfw0AuthorCharacter(mfw0AuthorCharacters[index]);
            index++;
        } while (mfw0AuthorCharacters[index] != MFW0_INVALID);
    }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_AT_SetPos(MFW0_AB10, 0x78000000, &zero);
    FTBL.EV_AT_SetPos(MFW0_AB10, 0x78000000, &zero);
    FTBL.EV_AT_SetPos(MFW0_AB11, 0x78000000, &zero);
#endif
}

void Mfw0RestoreAuthorCharacters(void) {
    int index;
    Mfw0RestoreAuthorCharacter(MFW0_RYO);
    Mfw0HideAuthorProp(MFW0_AB10);
    Mfw0HideAuthorProp(MFW0_AB11);
    index = 0;
    if (mfw0AuthorCharacters[0] != MFW0_INVALID) {
        do {
            Mfw0RestoreAuthorCharacter(mfw0AuthorCharacters[index]);
            index++;
        } while (mfw0AuthorCharacters[index] != MFW0_INVALID);
    }
}

void Mfw0AuthorCharacter(shen_name character) {
    float reflector[4] = {1, .5f, .5f, .5f};
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
    FTBL.SetScenarioReflectorBoardValues(character, reflector);
    FTBL.SetRefBoardParamsForCharaById(character, 1);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(character), 0, 8, 16);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(character), 1, 8, 16);
}

void Mfw0RestoreAuthorCharacter(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, MFW0_AUTHOR_RESTORE_ALPHA);
}

void Mfw0RestoreAuthorProp(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}

void Mfw0HideAuthorProp(shen_name character) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_EnableCharacterDisplay(character);
    do {
        FTBL.EV_SetCharaControllerFlags(character, 1, 1);
        FTBL.EV_SetCharaControllerFlags(character, 2, 1);
        FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    } while (0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
#else
    FTBL.EV_DisableCharacterDisplay(character);
#endif
}

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
const int mfw0TeacherHandPose[19][3] = TRAINING_HAND_TEACHER;
const int mfw0HandPose[19][3] = TRAINING_HAND_OPEN;
#endif
