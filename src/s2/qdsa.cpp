#include "s2/qdsa.hpp"
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_EVENT_QDSA_PART == 1
static QdsaAuthorWork qdsaAuthor;
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/author.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/character.hpp"
#include "s2/door.hpp"
#include "s2/event_runtime.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
namespace shenmue::s2 {
namespace {
constexpr shen_name ryo{SHEN_NAME4('R', 'Y', 'O', '_')}, ren{SHEN_NAME4('R', 'E', 'N', '_')}, tgy{SHEN_NAME4('T', 'G', 'Y', '_')}, invalid{0xffffffffU};
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_QDSA_PART == 6
#if !defined(SHENMUE_EVENT_OVERLAY)
const
#endif
    shen_name entranceActors[] = {ren, invalid};
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_QDSA_PART == 7
#if !defined(SHENMUE_EVENT_OVERLAY)
const
#endif
    shen_name passageActors[] = {
        ren, tgy, SHEN_NAME4('Y', 'U', 'A', '_'), SHEN_NAME4('S', 'G', 'T', '_'), SHEN_NAME4('M', 'R', 'C', '_'), SHEN_NAME4('S', 'C', 'X', '_'), invalid};
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_QDSA_PART == 6
#if !defined(SHENMUE_EVENT_OVERLAY)
const
#endif
    shen_name entranceProps[] = {SHEN_NAME4('a', '3', '2', '1'), SHEN_NAME4('a', '4', '5', '4'), SHEN_NAME4('a', '8', '0', '6'), invalid};
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_QDSA_PART == 7
#if !defined(SHENMUE_EVENT_OVERLAY)
const
#endif
    shen_name passageProps[] = {SHEN_NAME4('a', '8', '3', '4'), SHEN_NAME4('a', '3', '9', '7'), SHEN_NAME4('a', '3', '9', '8'), invalid};
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
std::int64_t authorState, authorSelector;
const shen_name *authorActors;
const shen_name *authorProps;
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_QDSA_PART == 4
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareQdsaCharacter(shen_name character)
#else
void PrepareQdsaCharacter(shen_name character, bool actor)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
#else
    EV_EnableCharacterDisplay(character);
    EV_SetCharaControllerFlags(character, UpdateHeight, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    if (actor)
        mtwkSetExtraFlag(scenFindMotionwork(character), 6, 2);
    EV_SetCharacterAlphaEnabled(character, false);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreQdsaCharacter(shen_name character)
#else
void RestoreQdsaCharacter(shen_name character, bool actor)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 1);
    FTBL.EV_SetCharaControllerFlags(character, 2, 1);
    FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
#else
    EV_EnableCharacterDisplay(character);
    EV_SetCharaControllerFlags(character, UpdateHeight, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(character, ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
    if (actor)
        mtwkSetExtraFlag(scenFindMotionwork(character), 6, 0);
    EV_SetCharacterAlphaEnabled(character, true);
#endif
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_EVENT_QDSA_PART == 5
void PrepareQdsaProp(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}

void RestoreQdsaProp(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 1);
    FTBL.EV_SetCharaControllerFlags(character, 2, 1);
    FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_QDSA_PART == 3
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareQdsaCharacters(QdsaAuthorWork *work)
#else
void PrepareQdsaCharacters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    PrepareQdsaCharacter(QDSS_RYO);
    for (i = 0; work->actors[i] != 0xffffffff; i++)
        PrepareQdsaCharacter(work->actors[i]);
    for (i = 0; work->props[i] != 0xffffffff; i++)
        PrepareQdsaProp(work->props[i]);
#else
    PrepareQdsaCharacter(ryo, true);
    for (const shen_name *character = authorActors; character->name != invalid.name; ++character)
        PrepareQdsaCharacter(*character, true);
    for (const shen_name *character = authorProps; character->name != invalid.name; ++character)
        PrepareQdsaCharacter(*character, false);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreQdsaCharacters(QdsaAuthorWork *work)
#else
void RestoreQdsaCharacters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    RestoreQdsaCharacter(QDSS_RYO);
    for (i = 0; work->actors[i] != 0xffffffff; i++)
        RestoreQdsaCharacter(work->actors[i]);
    for (i = 0; work->props[i] != 0xffffffff; i++)
        RestoreQdsaProp(work->props[i]);
#else
    RestoreQdsaCharacter(ryo, true);
    for (const shen_name *character = authorActors; character->name != invalid.name; ++character)
        RestoreQdsaCharacter(*character, true);
    for (const shen_name *character = authorProps; character->name != invalid.name; ++character)
        RestoreQdsaCharacter(*character, false);
#endif
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void QdsaLight(shen_name light) {
    EV_lightLoad(light);
    PushGlobalLightingProgram();
    SetDefaultVSByIndex(1);
    EV_AssignLightParams(1, 1);
}
} // namespace
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_QDSA_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
int BeginQdsaAuthor(HLibTask *parent, int selector)
#else
void BeginQdsaAuthor(HLib::Task *parent, std::int32_t selector)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    QdsaAuthorWork *work = &qdsaAuthor;
    work->state = 0;
    work->actors = 0;
    work->props = 0;
    work->selector = selector;
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"QDSA", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "QDSA", 0, 0);
    switch (work->selector) {
    case 0:
        work->actors = entranceActors;
        work->props = entranceProps;
        break;
    case 1:
        work->actors = passageActors;
        work->props = passageProps;
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_auth.c", 139);
    }
    Queue_EVT_UTL_LoadNPCChara_3(work->actors, parent);
    return 1;
#else
    authorSelector = selector;
    authorState = 0;
    authorActors = nullptr;
    authorProps = nullptr;
    EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::SceneDirectory)),
        reinterpret_cast<std::uintptr_t>("QDSA"));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("QDSA"), 0);
    if (selector == 0) {
        authorActors = entranceActors;
        authorProps = entranceProps;
    } else if (selector == 1) {
        authorActors = passageActors;
        authorProps = passageProps;
    }
    Queue_EVT_UTL_LoadNPCChara_3(authorActors, parent);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
int UpdateQdsaAuthor(void)
#else
std::int32_t UpdateQdsaAuthor()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    QdsaAuthorWork *work = &qdsaAuthor;
    switch (work->selector) {
    case 0:
        return RunQdsaEntrance(work);
    case 1:
        return RunQdsaPassage(work);
    }
    return 0;
#else
    if (authorSelector == 0) {
        if (authorState == 0) {
            EV_SetNewSceneIndex();
            EV_LoadCutsceneFromCurrentScene("0247A000");
            QdsaLight(SHEN_NAME4('l', '0', '0', '1'));
            PrepareQdsaCharacters();
            EV_authSceneCtrl(static_cast<AuthSceneCtrl>(SHEN_NAME4('I', 'N', 'E', '0')));
            SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            EV_spmBeginSampleExecute();
            authorState = 1;
            return 0;
        }
        if (authorState == 1) {
            if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
                authorState = 4;
            return 0;
        }
        if (authorState == 4) {
            ExecuteCleanupFuncForAreaWithCachedScene();
            RestoreQdsaCharacters();
            EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("QDSA"), 0);
            return 1;
        }
        return 0;
    }
    if (authorSelector != 1)
        return 0;
    switch (authorState) {
    case 0:
        EV_LoadCutsceneFromCurrentScene("0247A000");
        QdsaLight(SHEN_NAME4('l', '2', '0', '1'));
        SetPluralControlFor(ctrlGetCharaByName(ren), 0);
        PrepareQdsaCharacters();
        LoadBlurModelForCharacter(ryo, "RYO_B.MT7", 1);
        LoadBlurModelForCharacter(ren, "REN_B.MT7", 1);
        LoadBlurModelForCharacter(tgy, "TGY_B.MT7", 1);
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(SHEN_NAME4('K', 'O', 'H', '0')));
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        EV_spmBeginSampleExecute();
        authorState = 1;
        return 0;
    case 1:
        if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
            SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
            spmFadeOut();
            authorState = 2;
        } else if (EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame) > 1060) {
            SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            spmFadeOut();
            authorState = 2;
        }
        return 0;
    case 2:
        if (!filmCheckFadeTrackColour()) {
            EV_LoadCutsceneFromCurrentScene("0248A000");
            EV_FreeAuthorPak(1, "0248");
            QdsaLight(SHEN_NAME4('S', 'G', 'T', '0'));
            EV_authSceneCtrl(static_cast<AuthSceneCtrl>(SHEN_NAME4('S', 'G', 'T', '0')));
            SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            EV_spmBeginSampleExecute();
            authorState = 3;
        } else if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
            SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        return 0;
    case 3:
        if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
            authorState = 4;
        return 0;
    case 4:
        EV_FreeAuthorPak(0, "0248");
        RestoreQdsaCharacters();
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("QDSA"), 0);
        return 1;
    default:
        return 0;
    }
#endif
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_EVENT_QDSA_PART == 2
int RunQdsaEntrance(QdsaAuthorWork *work) {
    switch (work->state) {
    case 0:
        FTBL.EV_SetNewSceneIndex();
        FTBL.EV_LoadCutsceneFromCurrentScene("0247A000");
        FTBL.EV_lightLoad(SHEN_NAME4('l', '0', '0', '1'));
        FTBL.PushGlobalLightingProgram();
        FTBL.SetDefaultVSByIndex(1);
        FTBL.AssignLightParams(1, 1);
        FTBL.CheckIsArgEquZero(1, 0);
        PrepareQdsaCharacters(work);
        FTBL.EV_authSceneCtrl(SHEN_NAME4('I', 'N', 'E', '0'));
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_spmBeginSampleExecute(0);
        work->state = 1;
        break;
    case 1:
        if (!FTBL.EV_authSceneCtrl(-1))
            work->state = 3;
        break;
    case 3:
        FTBL.ExecuteCleanupFuncForAreaWithCachedScene();
        RestoreQdsaCharacters(work);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "QDSA", 0, 0);
        return 1;
    }
    return 0;
}

int RunQdsaPassage(QdsaAuthorWork *work) {
    switch (work->state) {
    case 0:
        FTBL.EV_LoadCutsceneFromCurrentScene("0247A000");
        FTBL.EV_lightLoad(SHEN_NAME4('l', '2', '0', '1'));
        FTBL.PushGlobalLightingProgram();
        FTBL.SetDefaultVSByIndex(1);
        FTBL.AssignLightParams(1, 1);
        FTBL.CheckIsArgEquZero(1, 0);
        PrepareQdsaCharacters(work);
        FTBL.LoadBlurModelForCharacter_0(QDSS_RYO, "RYO_B.MT7", 1);
        FTBL.LoadBlurModelForCharacter_0(QDSS_REN, "REN_B.MT7", 1);
        FTBL.LoadBlurModelForCharacter_0(SHEN_NAME4('T', 'G', 'Y', '_'), "TGY_B.MT7", 1);
        FTBL.EV_authSceneCtrl(SHEN_NAME4('K', 'O', 'H', '0'));
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_spmBeginSampleExecute(0);
        work->state = 1;
        break;
    case 1:
        if (!FTBL.EV_authSceneCtrl(-1)) {
            FTBL.EV_LoadCutsceneFromCurrentScene("0248A000");
            FTBL.EV_FreeAuthorPak(1, "0248");
            FTBL.EV_lightLoad(SHEN_NAME4('S', 'G', 'T', '0'));
            FTBL.PushGlobalLightingProgram();
            FTBL.SetDefaultVSByIndex(1);
            FTBL.AssignLightParams(1, 1);
            FTBL.EV_authSceneCtrl(SHEN_NAME4('S', 'G', 'T', '0'));
            work->state = 2;
        }
        break;
    case 2:
        if (!FTBL.EV_authSceneCtrl(-1))
            work->state = 3;
        break;
    case 3:
        FTBL.EV_FreeAuthorPak(0, "0248");
        RestoreQdsaCharacters(work);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "QDSA", 0, 0);
        return 1;
    }
    return 0;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2
#endif
