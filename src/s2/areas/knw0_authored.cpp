#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_knw0.hpp"
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(KNW0_NATIVE_AUTHOR)
void Knw0QueueAuthor(shen_name author) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Knw0AuthorMainCallback, 4, 11, sizeof(Knw0AuthorWork), KNW0_TASK);
    Knw0AuthorWork *work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->state = 1;
    work->author = author;
    Knw0DisableAuthorControls();
}

void Knw0AuthorMainCallback(void *data) {
    Knw0AuthorWork *work = data;
    switch (work->state) {
    case 1:
        Knw0StartAuthorLoop(work);
        break;
    case 3:
        Knw0EndAuthor(work);
        break;
    }
}

void Knw0StartAuthorLoop(Knw0AuthorWork *work) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Knw0AuthorLoopCallback, 4, 11, sizeof(work), KNW0_TASK);
    *(Knw0AuthorWork **)FTBL.HLib_GetTaskParameter(task) = work;
    Knw0PrepareAuthorCharacters();
    FTBL.EV_authSceneCtrl(work->author);
    work->state = 2;
}

void Knw0AuthorLoopCallback(void *data) {
    Knw0AuthorWork **owner = data;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int frame = FTBL.EV_authSceneCtrl(-6);
    if ((*owner)->author == SHEN_NAME4('A', 'U', '_', '4')) {
        switch (frame) {
        case 78:
            FTBL.ProcessAicaCommand(0x1200a0, 0);
            break;
        case 80:
            FTBL.QueueExtraTelop("沖捶", 0);
            break;
        case 81:
            FTBL.EV_LoadAudio("0069A000", 0);
            break;
        }
    }
#endif
    if (!FTBL.EV_authSceneCtrl(-1)) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if ((*owner)->author == SHEN_NAME4('A', 'U', '_', '3')) {
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KNW0_RYO), 1, Knw0ChestHand, 0);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KNW0_RYO), 0, Knw0ChestHand, 0);
        }
#endif
        Knw0RestoreAuthorCharacters();
        (*owner)->state = 3;
        FTBL.HLib_DestroyCurrentTask();
    }
}

void Knw0DisableAuthorControls(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetObjectFlagByIndex(2, 0);
    FTBL.SetObjectFlagByIndex(4, 0);
}

void Knw0EndAuthor(Knw0AuthorWork *work) {
    FTBL.HLib_DestroyTask(work->task);
}

void Knw0PrepareAuthorCharacters(void) {
    Knw0PrepareAuthorCharacter(KNW0_RYO);
    Knw0PrepareAuthorCharacter(KNW0_KNK);
    Knw0PrepareAuthorProp(SHEN_NAME4('a', '2', '5', '0'));
    Knw0PrepareAuthorProp(SHEN_NAME4('a', '2', '6', '6'));
    Knw0PrepareAuthorProp(SHEN_NAME4('a', '2', '5', '1'));
    Knw0PrepareAuthorProp(SHEN_NAME4('a', '2', '6', '4'));
    Knw0PrepareAuthorProp(SHEN_NAME4('a', '2', '5', '2'));
    Knw0PrepareAuthorProp(SHEN_NAME4('a', '2', '6', '5'));
    Knw0PrepareAuthorProp(SHEN_NAME4('a', '2', '5', '3'));
    Knw0PrepareAuthorProp(SHEN_NAME4('a', '2', '6', '3'));
    Knw0PrepareAuthorProp(SHEN_NAME4('a', '2', '5', '4'));
    Knw0PrepareAuthorProp(SHEN_NAME4('a', '2', '6', '2'));
    Knw0PrepareAuthorProp(SHEN_NAME4('a', '2', '5', '5'));
    Knw0PrepareAuthorProp(SHEN_NAME4('a', '2', '6', '1'));
}

void Knw0RestoreAuthorCharacters(void) {
    Knw0RestoreAuthorCharacter(KNW0_RYO);
    Knw0RestoreAuthorCharacter(KNW0_KNK);
    Knw0RestoreAuthorProp(SHEN_NAME4('a', '2', '5', '0'));
    Knw0RestoreAuthorProp(SHEN_NAME4('a', '2', '6', '6'));
    Knw0RestoreAuthorProp(SHEN_NAME4('a', '2', '5', '1'));
    Knw0RestoreAuthorProp(SHEN_NAME4('a', '2', '6', '4'));
    Knw0RestoreAuthorProp(SHEN_NAME4('a', '2', '5', '2'));
    Knw0RestoreAuthorProp(SHEN_NAME4('a', '2', '6', '5'));
    Knw0RestoreAuthorProp(SHEN_NAME4('a', '2', '5', '3'));
    Knw0RestoreAuthorProp(SHEN_NAME4('a', '2', '6', '3'));
    Knw0RestoreAuthorProp(SHEN_NAME4('a', '2', '5', '4'));
    Knw0RestoreAuthorProp(SHEN_NAME4('a', '2', '6', '2'));
    Knw0RestoreAuthorProp(SHEN_NAME4('a', '2', '5', '5'));
    Knw0RestoreAuthorProp(SHEN_NAME4('a', '2', '6', '1'));
}

void Knw0PrepareAuthorCharacter(shen_name character) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(character), 0, 0, 16);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(character), 1, 0, 16);
}

void Knw0RestoreAuthorCharacter(shen_name character) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
}

void Knw0PrepareAuthorProp(shen_name character) {
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}

void Knw0RestoreAuthorProp(shen_name character) {
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/knw0_authored.hpp"
#include "s2/author.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/extra_telop.hpp"
#include "s2/hand.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
namespace shenmue::s2::areas {
// @verified - p

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0PrepareAuthorCharacter(shen_name character) {
    mtwkSetExtraFlag(scenFindMotionwork(character), 6, 2);
    EV_SetCharacterAlphaEnabled(character, false);
    hmdlSetFlagsFor(ctrlGetScenarioChara(character), 0, 0, 16);
    hmdlSetFlagsFor(ctrlGetScenarioChara(character), 1, 0, 16);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

// @verified - p

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0PrepareAuthorCharacters() {
    Knw0PrepareAuthorCharacter(KNW0_AUTHOR_RYO);
    Knw0PrepareAuthorCharacter(KNW0_AUTHOR_KNK);
    for (shen_name prop : KNW0_AUTHOR_PROPS)
        EV_SetCharacterAlphaEnabled(prop, false);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

// @verified - p

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0StartAuthorLoop(Knw0AuthorWork *work) {
    HLib::Task *task = HLib::EnqueueTaskWithParameter(Knw0AuthorLoopCallback, 4, 0x0b, 8, KNW0_AUTHOR_TASK);
    *static_cast<Knw0AuthorWork **>(HLib::GetTaskParameter(task)) = work;
    work->savedPostFx = static_cast<std::int32_t>(GetPostFxBankValue(3));
    SelectPostFxBank(3, 0);
    Knw0PrepareAuthorCharacters();
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(work->author.name));
    work->state = 2;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

// @verified - p

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0AuthorMainCallback(void *data) {
    Knw0AuthorWork *work = static_cast<Knw0AuthorWork *>(data);
    if (work->state == 1)
        Knw0StartAuthorLoop(work);
    else if (work->state == 3)
        HLib::DestroyTask(work->task);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

// @verified - p

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0AuthorLoopCallback(void *data) {
    Knw0AuthorWork &work = **static_cast<Knw0AuthorWork **>(data);
    const std::int32_t frame = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    if (work.author.name == KNW0_AUTHOR_FOURTH.name) {
        if (frame == 78)
            ProcessAicaCommand(0x1200a0, 0);
        else if (frame == 80)
            QueueExtraTelop("GGGG", 0);
        else if (frame == 81)
            EV_LoadAudio("0069A000", 0);
    }
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        SelectPostFxBank(3, work.savedPostFx);
        if (work.author.name == KNW0_AUTHOR_THIRD.name) {
            ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(KNW0_AUTHOR_RYO), 0, reinterpret_cast<std::byte *>(chestHandPoseCommand), 0);
            ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(KNW0_AUTHOR_RYO), 1, reinterpret_cast<std::byte *>(chestHandPoseCommand), 0);
        }
        mtwkSetExtraFlag(scenFindMotionwork(KNW0_AUTHOR_RYO), 6, 0);
        mtwkSetExtraFlag(scenFindMotionwork(KNW0_AUTHOR_KNK), 6, 0);
        work.state = 3;
        HLib::DestroyCurrentTask();
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2::areas

#endif
