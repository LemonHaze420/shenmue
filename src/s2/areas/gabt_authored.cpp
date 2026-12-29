#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_gabt.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/gabt_authored.hpp"
#include "s2/author.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/inventory.hpp"
#include "s2/lighting.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/snapshot.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include "s2/weather.hpp"
#include "s2/world_render.hpp"
namespace shenmue::s2::areas {






} // namespace shenmue::s2::areas
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtAuthorMainCallback(void *data) {
    GabtAuthorWork *work = data;
    switch (work->state) {
    case 1:
        GabtAuthorStart(work);
        break;
    case 3:
        GabtAuthorExit(work);
        break;
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void GabtAuthorMainCallback(void *data) {
    GabtAuthorWork &work = *static_cast<GabtAuthorWork *>(data);
    if (work.state == 1) {
        HLib::Task *task = HLib::EnqueueTaskWithParameter(GabtAuthorLoopCallback, 4, 0x0b, 0x10, GABT_AUTHOR_TASK);
        GabtAuthorLoopWork &loop = *static_cast<GabtAuthorLoopWork *>(HLib::GetTaskParameter(task));
        loop.frame = 0;
        loop.owner = &work;
        EV_LoadAudio("0232A000", 0);
        GabtPrepareAuthorCharacters();
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(work.author.name));
        work.state = 2;
    } else if (work.state == 3)
        HLib::DestroyTask(work.task);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtAuthorStart(GabtAuthorWork *work) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(GabtAuthorLoopCallback, 4, 11, sizeof(GabtAuthorLoopWork), GABT_TASK);
    GabtAuthorLoopWork *loop = FTBL.HLib_GetTaskParameter(task);
    loop->owner = work;
    loop->frame = 0;
    FTBL.EV_LoadAudio("0232A000", 0);
    GabtPrepareAuthorCharacters();
    FTBL.EV_authSceneCtrl(work->author);
    work->state = 2;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtAuthorLoopCallback(void *data) {
    GabtAuthorLoopWork *loop = data;
    loop->frame = FTBL.EV_authSceneCtrl(-6);
    if (loop->frame == 1 && loop->owner->author == GABT_PRACTICE)
        FTBL.SetScreenFilmFade(5, 255, 0, 0, 0, 0, 0, 0, 0);
    if (loop->owner->author == GABT_PRACTICE && loop->frame == 1355)
        FTBL.SetIsSkySetup(0);
    if (loop->owner->author == GABT_RESULT) {
        if (loop->frame == 5520)
            FTBL.AddInventoryItem(8000, 1, 1);
    } else if (loop->owner->author == GABT_PRACTICE) {
        if (loop->frame == 1300) {
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '3', '3', '3'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '3', '3', '9'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '3', '4', '0'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '5', '5', '8'));
        }
    } else if (loop->owner->author == GABT_INTRO) {
        switch (loop->frame) {
        case 1:
            FTBL.SetScenarioCharacterDrawControl(GABT_RYO, 0, 0, 0.0f);
            break;
        case 1100:
            FTBL.SetRefBoardParamsForCharaById(GABT_SCENERY, 1);
            FTBL.SetScenarioReflectorBoardValues(GABT_SCENERY, gabtAuthorReflector);
            FTBL.SetScenarioCharacterDrawControl(GABT_RYO, 1, 0, 0.0f);
            break;
        }
    }
    if (loop->owner->author == GABT_PRACTICE && loop->frame == FTBL.EV_authSceneCtrl(-5) - 30)
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    if (loop->owner->author == GABT_INTRO && loop->frame == FTBL.EV_authSceneCtrl(-5) - 15)
        FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        if (loop->owner->author == GABT_PRACTICE)
            FTBL.SetIsSkySetup(1);
        loop->owner->state = 3;
        GabtRestoreAuthorCharacters();
        FTBL.HLib_DestroyCurrentEventTask();
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void GabtAuthorLoopCallback(void *data) {
    GabtAuthorLoopWork &loop = *static_cast<GabtAuthorLoopWork *>(data);
    GabtAuthorWork &work = *loop.owner;
    loop.frame = static_cast<std::int16_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    if (work.author.name == GABT_AUTHOR_INTRO.name) {
        if (loop.frame == 1)
            snapSetDesc(1);
        else if (loop.frame == 590)
            snapSetDesc(0);
    }
    if (loop.frame == 1 && work.author.name == GABT_AUTHOR_PRACTICE.name)
        SetScreenFilmFade(5, 255, 0, 0, 0, 0, 0, 0, 0);
    if (work.author.name == GABT_AUTHOR_PRACTICE.name && loop.frame == 1355)
        SetIsSkySetup(0);
    if (work.author.name == GABT_AUTHOR_RESULT.name) {
        if (loop.frame == 5520)
            AddInventoryItem(0x1f40, 1, 1);
    } else if (work.author.name == GABT_AUTHOR_PRACTICE.name) {
        if (loop.frame == 1300)
            for (std::size_t i = 0; i < 4; ++i)
                EV_DisableCharacterDisplay(GABT_AUTHOR_SCENERY[i]);
    } else if (work.author.name == GABT_AUTHOR_INTRO.name) {
        if (loop.frame == 1)
            SetScenarioCharacterDrawControl(GABT_AUTHOR_RYO, 0, 0);
        else if (loop.frame == 1100) {
            EV_SetRefBoardParamsFor(GABT_AUTHOR_SCENERY[3], 1);
            SetScenarioReflectorBoardValues(GABT_AUTHOR_SCENERY[3], &GABT_AUTHOR_REFLECTOR);
            SetScenarioCharacterDrawControl(GABT_AUTHOR_RYO, 1, 0);
        }
    }
    if (work.author.name == GABT_AUTHOR_PRACTICE.name && loop.frame == EV_authSceneCtrl(AuthSceneCtrl::GetFramesRemaining) - 30)
        SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    if (work.author.name == GABT_AUTHOR_INTRO.name && loop.frame == EV_authSceneCtrl(AuthSceneCtrl::GetFramesRemaining) - 15)
        SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        if (work.author.name == GABT_AUTHOR_PRACTICE.name)
            SetIsSkySetup(1);
        work.state = 3;
        GabtRestoreAuthorCharacters();
        HLib::DestroyCurrentTask();
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtPrepareAuthorLighting(GabtAuthorWork *work) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetWeatherUpdateEnabledTo(0);
    FTBL.SetMapModelDataDefaultVertexShader();
    switch (work->author) {
    case GABT_PRACTICE:
    case GABT_INTRO:
        FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "GABT", 0, 0);
        FTBL.EV_lightLoad(SHEN_NAME4('l', '3', '0', '4'));
        break;
    case GABT_RESULT:
        FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "GABT", 0, 0);
        FTBL.EV_lightLoad(SHEN_NAME4('l', '7', '0', '1'));
        break;
    }
    FTBL.PushGlobalLightingProgram();
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void GabtPrepareAuthorLighting(GabtAuthorWork *work) {
    SetPlayerControlEnabled(0);
    SetWeatherUpdateEnabledTo(0);
    EV_SetModelDataDefaultVertexShader();
    if (work->author.name == GABT_AUTHOR_INTRO.name || work->author.name == GABT_AUTHOR_PRACTICE.name) {
        EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("GABT"), 0);
        EV_lightLoad(GABT_AUTHOR_LIGHT_INTRO);
    } else if (work->author.name == GABT_AUTHOR_RESULT.name) {
        EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("GABT"), 0);
        EV_lightLoad(GABT_AUTHOR_LIGHT_RESULT);
    }
    PushGlobalLightingProgram();
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtAuthorExit(GabtAuthorWork *work) {
    FTBL.HLib_DestroyTask(work->task);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtPrepareAuthorCharacters(void) {
    int i;
    GabtPrepareAuthorCharacter(GABT_RYO);
    GabtPrepareAuthorProp(SHEN_NAME4('a', '3', '3', '3'));
    GabtPrepareAuthorProp(SHEN_NAME4('a', '3', '3', '9'));
    GabtPrepareAuthorProp(SHEN_NAME4('a', '3', '4', '0'));
    GabtPrepareAuthorProp(SHEN_NAME4('a', '5', '5', '8'));
    GabtPrepareAuthorProp(SHEN_NAME4('a', '2', '1', '0'));
    GabtPrepareAuthorProp(SHEN_NAME4('a', '2', '1', '1'));
    GabtPrepareAuthorProp(SHEN_NAME4('a', '4', '0', '9'));
    FTBL.SetScenarioCharacterDrawControl(GABT_RYO, 1, 0, 0.0f);
    if (gabtAdmittedCharacters[0] != (shen_name)-1) {
        i = 0;
        do {
            GabtPrepareAuthorCharacter(gabtAdmittedCharacters[i]);
            ++i;
        } while (gabtAdmittedCharacters[i] != (shen_name)-1);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void GabtPrepareAuthorCharacters() {
    GabtPrepareAuthorCharacter(GABT_AUTHOR_RYO);
    for (shen_name scenery : GABT_AUTHOR_SCENERY) {
        EV_EnableCharacterDisplay(scenery);
        EV_SetCharaControllerFlags(scenery, UpdateHeight, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(scenery, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
        EV_SetCharacterAlphaEnabled(scenery, false);
    }
    SetScenarioCharacterDrawControl(GABT_AUTHOR_RYO, 1, 0);
    GabtPrepareAuthorCharacter(GABT_AUTHOR_GAI);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtRestoreAuthorCharacters(void) {
    int i;
    GabtRestoreAuthorCharacter(GABT_RYO);
    GabtRestoreAuthorProp(SHEN_NAME4('a', '3', '3', '3'));
    GabtRestoreAuthorProp(SHEN_NAME4('a', '3', '3', '9'));
    GabtRestoreAuthorProp(SHEN_NAME4('a', '3', '4', '0'));
    GabtRestoreAuthorProp(SHEN_NAME4('a', '5', '5', '8'));
    GabtRestoreAuthorProp(SHEN_NAME4('a', '2', '1', '0'));
    GabtRestoreAuthorProp(SHEN_NAME4('a', '2', '1', '1'));
    GabtRestoreAuthorProp(SHEN_NAME4('a', '4', '0', '9'));
    if (gabtAdmittedCharacters[0] != (shen_name)-1) {
        i = 0;
        do {
            GabtRestoreAuthorCharacter(gabtAdmittedCharacters[i]);
            ++i;
        } while (gabtAdmittedCharacters[i] != (shen_name)-1);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void GabtRestoreAuthorCharacters() {
    EV_EnableCharacterDisplay(GABT_AUTHOR_RYO);
    mtwkSetExtraFlag(scenFindMotionwork(GABT_AUTHOR_RYO), 6, 0);
    for (shen_name scenery : GABT_AUTHOR_SCENERY)
        EV_EnableCharacterDisplay(scenery);
    EV_EnableCharacterDisplay(GABT_AUTHOR_GAI);
    mtwkSetExtraFlag(scenFindMotionwork(GABT_AUTHOR_GAI), 6, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtPrepareAuthorCharacter(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(character), 0, 8, 16);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(character), 1, 8, 16);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void GabtPrepareAuthorCharacter(shen_name character) {
    EV_EnableCharacterDisplay(character);
    EV_SetCharaControllerFlags(character, UpdateHeight, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    mtwkSetExtraFlag(scenFindMotionwork(character), 6, 2);
    EV_SetCharacterAlphaEnabled(character, false);
    hmdlSetFlagsFor(ctrlGetScenarioChara(character), 0, 8, 16);
    hmdlSetFlagsFor(ctrlGetScenarioChara(character), 1, 8, 16);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtRestoreAuthorCharacter(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtPrepareAuthorProp(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtRestoreAuthorProp(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
