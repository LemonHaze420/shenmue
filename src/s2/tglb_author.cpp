#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/tglb_author.hpp"
shen_name tglbAuthorDefault[6]={SHEN_NAME4('J','O','P','_'),SHEN_NAME4('S','G','T','_'),SHEN_NAME4('R','E','N','_'),SHEN_NAME4('W','O','N','_'),SHEN_NAME4('T','G','Y','_'),0xffffffff};
shen_name tglbAuthorFinal[3]={SHEN_NAME4('T','G','Y','_'),SHEN_NAME4('S','Y','E','_'),0xffffffff};
shen_name tglbAuthorVictory[7]={SHEN_NAME4('J','O','P','_'),SHEN_NAME4('S','G','T','_'),SHEN_NAME4('R','E','N','_'),SHEN_NAME4('W','O','N','_'),SHEN_NAME4('T','G','Y','_'),SHEN_NAME4('S','R','Y','_'),0xffffffff};
#else
#include "s2/tglb_author.hpp"

#include "s2/author.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_runtime.hpp"
#include "s2/extra_telop.hpp"
#include "s2/map_assets.hpp"
#include "s2/motion_work.hpp"
#include "s2/pak.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"

namespace shenmue::s2 {

#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_AUTHOR)
void QueueTglbAuthorMain(shen_name command) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(TglbAuthorMain_Callback, 4, 11, sizeof(TglbAuthorContext), TGLB_TASK);
    TglbAuthorContext *work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->state = 1;
    work->command = command;
    InitializeTglbAuthor();
    TglbAuthorMain_Callback(work);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
TglbAuthorContext *QueueTglbAuthorMain(shen_name command) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(TglbAuthorMain_Callback, 4, 0x0b, sizeof(TglbAuthorContext), EVENT_CHARACTER_TASK);
    TglbAuthorContext *const context = static_cast<TglbAuthorContext *>(HLib::GetTaskParameter(task));
    context->task = task;
    context->state = 1;
    context->authorCmd = command;
    QueueTglbAuthorLoop(context);
    return context;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_AUTHOR)
void TglbAuthorMain_Callback(void *data) {
    TglbAuthorContext *work = data;
    switch (work->state) {
    case 1:
        QueueTglbAuthorLoop(work);
        break;
    case 3:
        EndTglbAuthor(work);
        break;
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void TglbAuthorMain_Callback(void *taskData) {
    TglbAuthorContext *const context = static_cast<TglbAuthorContext *>(taskData);
    if (context->state == 1)
        QueueTglbAuthorLoop(context);
    else if (context->state == 3)
        HLib::DestroyTask(context->task);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_AUTHOR)
void QueueTglbAuthorLoop(TglbAuthorContext *context) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(TglbAuthorLoop_Callback, 4, 11, sizeof(TglbAuthorLoopWork), TGLB_TASK);
    TglbAuthorLoopWork *work = FTBL.HLib_GetTaskParameter(task);
    work->context = context;
    switch (context->command) {
    case TGLB_AU0:
        FTBL.SetScreenFilmFade(15, 255, 0, 0, 0, 0, 0, 0, 0);
        break;
    case TGLB_AU7:
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        break;
    case TGLB_AU8:
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        break;
    }
    FTBL.SetMapModelEnabled(0, 0);
    FTBL.SetMapModelEnabled(0, 1);
    FTBL.SetMapModelEnabled(0, 2);
    FTBL.SetMapModelEnabled(0, 3);
    SetupTglbAuthorCharacters(context);
    FTBL.EV_authSceneCtrl(context->command);
    context->state = 2;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
std::int64_t QueueTglbAuthorLoop(TglbAuthorContext *context) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(TglbAuthorLoop_Callback, 4, 0x0b, sizeof(TglbAuthorLoopWork), EVENT_CHARACTER_TASK);
    TglbAuthorLoopWork *const work = static_cast<TglbAuthorLoopWork *>(HLib::GetTaskParameter(task));
    work->context = context;
    switch (context->authorCmd.name) {
    case TGLB_AUTHOR_AU_0.name:
        SetScreenFilmFade(15, 255, 0, 0, 0, 0, 0, 0, 0);
        break;
    case TGLB_AUTHOR_AU_7.name:
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        break;
    case TGLB_AUTHOR_AU_8.name:
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
        break;
    default:
        break;
    }
    SetMapModelCommandRoutingEnabled(0, 0);
    SetMapModelCommandRoutingEnabled(0, 1);
    SetMapModelCommandRoutingEnabled(0, 2);
    SetMapModelCommandRoutingEnabled(0, 3);
    SetupTglbAuthorCharacters(context);
    const std::int64_t result = EV_authSceneCtrl(static_cast<AuthSceneCtrl>(context->authorCmd.name));
    context->state = 2;
    return result;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_AUTHOR)
void TglbAuthorLoop_Callback(void *data) {
    TglbAuthorLoopWork *work = data;
    int frame = FTBL.EV_authSceneCtrl(-6);
    if (work->context->command == TGLB_AU1) {
        if (frame == 350)
            FTBL.QueueExtraTelop("外門頂肘", 0xc0000000);
        if (frame == FTBL.EV_authSceneCtrl(-5) - 15) {
            FTBL.spmFadeOut(0);
            FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
        }
    }
    if (work->context->command == TGLB_AU2 && frame == FTBL.EV_authSceneCtrl(-5) - 30)
        FTBL.spmFadeOut(0);
    if (work->context->command == TGLB_AU8) {
        switch (frame) {
        case 242: {
            FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "TGLB", 0, 0);
            FTBL.EV_lightLoad(SHEN_NAME4('l', '5', '0', '1'));
            break;
        }
        case 510: {
            FTBL.ReinitializeLights(1);
            FTBL.SetLightFlagForIndex(0, 2);
            FTBL.SetLightEntryIndex(0, 1);
            break;
        }
        }
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        work->context->state = 3;
        RestoreTglbAuthorCharacters(work->context);
        FTBL.HLib_DestroyCurrentEventTask();
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void TglbAuthorLoop_Callback(void *taskData) {
    TglbAuthorLoopWork *const work = static_cast<TglbAuthorLoopWork *>(taskData);
    TglbAuthorContext *const context = work->context;
    const std::uint32_t frame = static_cast<std::uint32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    if (context->authorCmd.name == TGLB_AUTHOR_AU_1.name) {
        if (frame == 350)
            QueueExtraTelop("AAAAAAAA", static_cast<std::int32_t>(0xc0000000U));
        if (frame == static_cast<std::uint32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFramesRemaining)) - 15U) {
            spmFadeOut();
            SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
        }
    }
    if (context->authorCmd.name == TGLB_AUTHOR_AU_2.name && frame == static_cast<std::uint32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFramesRemaining)) - 30U)
        spmFadeOut();
    if (context->authorCmd.name == TGLB_AUTHOR_AU_8.name) {
        if (frame == 242) {
            EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("TGLB"), 0);
            EV_lightLoad(TGLB_AUTHOR_LIGHT);
        } else if (frame == 510) {
            EV_ReinitLights(1);
            EV_SetLightFlagForIndex(0, 2);
            EV_SetIndexForLightEntry(0, 1);
        }
    }
    if (static_cast<std::uint32_t>(EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) == 0) {
        context->state = 3;
        RestoreTglbAuthorCharacters(context);
        HLib::DestroyCurrentTask();
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_AUTHOR)
void InitializeTglbAuthor(void) {
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_AUTHOR)
void EndTglbAuthor(TglbAuthorContext *context) {
    FTBL.HLib_DestroyTask(context->task);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_AUTHOR)
void SetupTglbAuthorCharacters(TglbAuthorContext *context) {
    int i;
    PrepareTglbAuthorCharacter(TGLB_RYO);
    HideTglbAuthorProp(SHEN_NAME4('a', '3', '3', '4'));
    HideTglbAuthorProp(SHEN_NAME4('a', '3', '7', '2'));
    HideTglbAuthorProp(SHEN_NAME4('a', '5', '3', '2'));
    HideTglbAuthorProp(SHEN_NAME4('a', 'a', '7', '2'));
    i = 0;
    if (context->command == TGLB_AU7) {
        for (i = 0; tglbAuthorVictory[i] != 0xffffffffu; ++i) {
            PrepareTglbAuthorCharacter(tglbAuthorVictory[i]);
        }
    } else if (context->command == TGLB_AU8) {
        for (i = 0; tglbAuthorFinal[i] != 0xffffffffu; ++i) {
            PrepareTglbAuthorCharacter(tglbAuthorFinal[i]);
        }
    } else {
        i = 0;
        for (i = 0; tglbAuthorDefault[i] != 0xffffffffu; ++i) {
            PrepareTglbAuthorCharacter(tglbAuthorDefault[i]);
        }
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void SetupTglbAuthorCharacters(TglbAuthorContext *context) {
    EV_EnableCharacterDisplay(TGLB_AUTHOR_RYO);
    EV_EnsureCharacterDraw(TGLB_AUTHOR_RYO);
    mtwkSetExtraFlag(FindMotionWork(ctrlGetCharaByName(TGLB_AUTHOR_RYO)), 6, 2);
    EV_SetCharacterAlphaEnabled(TGLB_AUTHOR_RYO, false);
    for (shen_name name : tglbAuthorProps) {
        EV_EnableCharacterDisplay(name);
        EV_EnsureCharacterDraw(name);
        EV_SetCharacterAlphaEnabled(name, false);
    }
    const shen_name *names = tglbAuthorDefaultCharacters.data();
    if (context->authorCmd.name == TGLB_AUTHOR_AU_7.name)
        names = tglbAuthorVictoryCharacters.data();
    else if (context->authorCmd.name == TGLB_AUTHOR_AU_8.name)
        names = tglbAuthorFinalCharacters.data();
    for (std::size_t index = 0; names[index].name != EVENT_CHARACTER_INVALID.name; ++index) {
        const shen_name name = names[index];
        EV_EnableCharacterDisplay(name);
        EV_EnsureCharacterDraw(name);
        mtwkSetExtraFlag(FindMotionWork(ctrlGetCharaByName(name)), 6, 2);
        EV_SetCharacterAlphaEnabled(name, false);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_AUTHOR)
void RestoreTglbAuthorCharacters(TglbAuthorContext *context) {
    int i;
    RestoreTglbAuthorCharacter(TGLB_RYO);
    RestoreTglbAuthorProp(SHEN_NAME4('a', '3', '3', '4'));
    RestoreTglbAuthorProp(SHEN_NAME4('a', '3', '7', '2'));
    RestoreTglbAuthorProp(SHEN_NAME4('a', '5', '3', '2'));
    RestoreTglbAuthorProp(SHEN_NAME4('a', 'a', '7', '2'));
    i = 0;
    if (context->command == TGLB_AU7) {
        for (i = 0; tglbAuthorVictory[i] != 0xffffffffu; ++i) {
            RestoreTglbAuthorCharacter(tglbAuthorVictory[i]);
        }
    } else if (context->command == TGLB_AU8) {
        for (i = 0; tglbAuthorFinal[i] != 0xffffffffu; ++i) {
            RestoreTglbAuthorCharacter(tglbAuthorFinal[i]);
        }
    } else {
        i = 0;
        for (i = 0; tglbAuthorDefault[i] != 0xffffffffu; ++i) {
            RestoreTglbAuthorCharacter(tglbAuthorDefault[i]);
        }
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
std::int64_t RestoreTglbAuthorCharacters(TglbAuthorContext *context) {
    mtwkSetExtraFlag(FindMotionWork(ctrlGetCharaByName(TGLB_AUTHOR_RYO)), 6, 0);
    for (shen_name name : tglbAuthorProps)
        EV_SetCharacterAlphaEnabled(name, false);
    const shen_name *names = tglbAuthorDefaultCharacters.data();
    if (context->authorCmd.name == TGLB_AUTHOR_AU_7.name)
        names = tglbAuthorVictoryCharacters.data();
    else if (context->authorCmd.name == TGLB_AUTHOR_AU_8.name)
        names = tglbAuthorFinalCharacters.data();
    std::size_t index = 0;
    do {
        mtwkSetExtraFlag(FindMotionWork(ctrlGetCharaByName(names[index])), 6, 0);
        ++index;
    } while (names[index].name != EVENT_CHARACTER_INVALID.name);
    return names[index].name;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_AUTHOR)
void PrepareTglbAuthorCharacter(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_EnsureCharacterDraw(character);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_AUTHOR)
void RestoreTglbAuthorCharacter(shen_name character) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_AUTHOR)
void HideTglbAuthorProp(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_EnsureCharacterDraw(character);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_AUTHOR)
void RestoreTglbAuthorProp(shen_name character) {
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)


} // namespace shenmue::s2

#endif
