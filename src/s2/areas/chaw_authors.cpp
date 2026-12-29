#include "s2/areas/area_chaw.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_api_pc.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/door.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/help.hpp"
#include "s2/hlib.hpp"
#include "s2/map_control.hpp"
#include "s2/model_image.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
namespace shenmue::s2 {
namespace {
void LoadPack(const char *name, FilepathGenMode directory) {
    EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(directory)), reinterpret_cast<std::uintptr_t>(name));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
}
void RestoreCharacter(shen_name name) {
    EV_EnableCharacterDisplay(name);
    EV_SetCharaControllerFlags(name, 1, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(name, 2, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(name, 3, NpcCharacterControllerState::Enabled);
    EV_SetCharacterAlphaEnabled(name, true);
}
void FreeCharacters(const shen_name *list) {
    for (; list->name != CHAW_INVALID.name; ++list)
        if (DoesScenarioCharacterExist(*list)) {
            EV_npcLockUnlock(*list);
            EV_npcFree(*list);
        }
}
void ReleasePack(const char *name) {
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(name), 0);
}
} // namespace

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void ChawSuccessAuthorCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    HLibTask *task;
    const char *resource;
    task = FTBL.HLib_GetCurrentTask();
    FTBL.EV_DisableCharacterDisplay(0x31646e68);
    FTBL.EV_ToggleCharacterFlag(0x31646e68);
    FTBL.EV_ResetFreeTalkFlags();
    resource = FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, resource, ("TOSHOKEN"), 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(ChawPlaySuccessAuthorCallback);
    Queue_EVT_UTL_LoadNPCChara_3((shen_name *)(chawToshokenCharacters), task);
    ChawRestoreLighting(work);
}
#else
void ChawSuccessAuthorCallback(void *data) {
    HLib::Task *root = HLib::GetCurrentTask();
    EV_DisableCharacterDisplay(CHAW_HAND);
    EV_ToggleCharacterFlag(CHAW_HAND);
    EV_ResetFreeTalkFlags();
    LoadPack("TOSHOKEN", FilepathGenMode::SceneDirectory);
    HLib::SetCurrentTaskTo(ChawPlaySuccessAuthorCallback);
    Queue_EVT_UTL_LoadNPCChara_3(CHAW_TOSHOKEN_CHARACTERS, root);
    ChawRestoreLighting(static_cast<ChawEventWork *>(data));
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawPlaySuccessAuthorCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    int cup;
    if (FTBL.DoesScenarioCharacterExist(0x30327763)) {
        ChawCreateAuthorCups("WSC0AC5G");
    } else {
        ChawCreateAuthorCups("CWJN2G2G");
        for (cup = 0; cup < 4; cup++)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.scenApplyPosOrRotToChildId(work->cups[cup], 154, &chawToshokenCupZero, 0, 3);
#else
            FTBL.scenApplyPosOrRotToChildId(work->cups[cup], 154, &chawCupZero, 0, 3);
#endif
    }
    FTBL.CreateEventCharacter(3, 0, 0x30323061);
    FTBL.CreateEventCharacter(3, 0, 0x32323061);
    FTBL.CreateEventCharacter(3, 0, 0x31323061);
    FTBL.EV_DisableCharacterDisplay(0x30323061);
    FTBL.EV_DisableCharacterDisplay(0x32323061);
    FTBL.EV_DisableCharacterDisplay(0x31323061);
    FTBL.EV_ToggleCharacterFlag(0x30323061);
    FTBL.EV_ToggleCharacterFlag(0x32323061);
    FTBL.EV_ToggleCharacterFlag(0x31323061);
    ChawSetupAuthorCharacter(CHAW_RYO);
    ChawSetupAuthorCharacter(0x5f4f4843);
    ChawLoadAuthorCups(work);
    FTBL.SetDoorSubjectEnabled(0x39323152, 0);
    FTBL.EV_LoadAudio("0038E000", 2);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_authSceneCtrl(0x53454353);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(ChawFinishSuccessAuthorCallback);
}
#else
void ChawPlaySuccessAuthorCallback(void *data) {
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    if (DoesScenarioCharacterExist(SHEN_NAME(cw20)))
        ChawCreateAuthorCups("WSC0AC5G");
    else {
        ChawCreateAuthorCups("CWJN2G2G");
        Vector3 zero{};
        for (shen_name cup : work->cups)
            EV_scenApplyPosOrRotToPartOf(cup, 154, &zero, nullptr, EventCharacterPartTransformMode::Set);
    }
    for (shen_name prop : CHAW_TOSHOKEN_PROPS)
        CreateEventCharacter(CharacterCreationHighModel, nullptr, prop);
    for (shen_name prop : CHAW_TOSHOKEN_PROPS)
        EV_DisableCharacterDisplay(prop);
    for (shen_name prop : CHAW_TOSHOKEN_PROPS)
        EV_ToggleCharacterFlag(prop);
    ChawSetupAuthorCharacter(CHAW_RYO);
    ChawSetupAuthorCharacter(SHEN_NAME(CHO_));
    ChawLoadAuthorCups(work);
    SetDoorSubjectEnabled(SHEN_NAME(R129), 0);
    EV_LoadAudio("0038E000", 2);
    EV_spmBeginSampleExecute();
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(SHEN_NAME(SCES)));
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    HLib::SetCurrentTaskTo(ChawFinishSuccessAuthorCallback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawFinishSuccessAuthorCallback(void *data) {
    if (FTBL.EV_authSceneCtrl(-1) == 0) {
        FTBL.SetDoorSubjectEnabled(0x39323152, 1);
        ChawFreeAuthorCups();
        FTBL.SetScenarioCharacterKillMode(0x30323061, 1);
        FTBL.SetScenarioCharacterKillMode(0x32323061, 1);
        FTBL.SetScenarioCharacterKillMode(0x31323061, 1);
        ChawRestoreCharacter(CHAW_RYO);
        ChawRestoreCharacter(0x5f4f4843);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "TOSHOKEN", 0, 0);
        FTBL.camCtrlSetState(0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(CHAW_RYO), 0xf003, 0);
        FTBL.EnterDoorSubscene(0);
        FTBL.EV_AT_SetPos(CHAW_RYO, 0x78000000, (Vector3 *)(&chawYamiutiExit));
        FTBL.EV_AT_SetAngY_0(CHAW_RYO, 0x38000000, (Vector3i *)(&chawYamiutiRotation), 0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(ChawFinishCallback);
    }
}
#else
void ChawFinishSuccessAuthorCallback(void *) {
    using enum CameraState;
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        return;
    SetDoorSubjectEnabled(SHEN_NAME(R129), 1);
    for (shen_name cup : CHAW_AUTHOR_CUPS)
        SetCharaKill(cup, 1);
    for (shen_name prop : CHAW_TOSHOKEN_PROPS)
        SetCharaKill(prop, 1);
    RestoreCharacter(CHAW_RYO);
    RestoreCharacter(SHEN_NAME(CHO_));
    ReleasePack("TOSHOKEN");
    camCtrlSetState(Init);
    mtwkRequestMotion(scenFindMotionwork(CHAW_RYO), 0xf003, MotionRegion::LowerBody);
    doorLoadAuthorSilently(shen_name{});
    EV_AT_SetPos(CHAW_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, {213.85f, 104.5f, 209.2f});
    EV_AT_SetAngY(CHAW_RYO, EventTransformFlags::AllAxes, {0, 64322, 0});
    camCtrlSetFovTransitionTo(true);
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    HLib::SetCurrentTaskTo(ChawFinishCallback);
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 2
#if defined(SHENMUE_EVENT_OVERLAY)
void ChawGotoYamiutiCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int replaceProp;
#endif
    HLibTask *task;
    const char *directory;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    DateTime date;
#endif
    task = FTBL.HLib_GetCurrentTask();
    FTBL.EV_DisableCharacterDisplay(0x31646e68);
    FTBL.EV_ToggleCharacterFlag(0x31646e68);
    ChawLoadAuthorCups(work);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    replaceProp = 0;
#endif
    switch (work->entry) {
    case 9:
        chawAuthor = 0x30485441;
        chawAmbushCharacters[0] = 0x5f4d4b54;
        chawMapProp = 0x34373461;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        chawPrize = 37;
#endif
        FTBL.EV_stepSetFlags(0x2b3, 0);
        break;
    case 0:
        chawAuthor = 0x36485441;
        chawAmbushCharacters[0] = 0x5f43494b;
        chawMapProp = 0x34373461;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        chawPrize = 37;
#endif
        FTBL.EV_stepSetFlags(230, 0);
        break;
    case 3:
        chawAuthor = 0x37485441;
        chawAmbushCharacters[0] = 0x5f594c43;
        chawMapProp = 0x33386161;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_stepSetFlags(0x302, 0);
#else
        FTBL.GetCurrentDateTime(&date);
        replaceProp = 0;
        if (date.hour < 19) {
            replaceProp = 1;
            chawPrize = 40;
            FTBL.EV_stepSetFlags(0x302, 0);
        } else {
            chawPrize = 38;
            FTBL.EV_stepSetFlags(0x302, 1);
        }
#endif
        break;
    case 11:
        chawAuthor = 0x38485441;
        chawAmbushCharacters[0] = 0x5f525548;
        chawMapProp = 0x34373461;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        chawPrize = 37;
#endif
        FTBL.EV_stepSetFlags(230, 0);
        break;
    }
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.CheckHelpIcon(0, 0, 0);
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    directory = FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, directory, "0039", 0);

    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (replaceProp) {
        FTBL.UnknownScenarioGeometryLightA(chawMapProp, "TOSM29JI", 0);
    }
#endif
    FTBL.HLib_SetCurrentTaskTo(ChawPlayYamiutiCallback);
    Queue_EVT_UTL_LoadNPCChara_3(chawAmbushCharacters, task);
}
#else
void ChawGotoYamiutiCallback(void *data) {
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    HLib::Task *root = HLib::GetCurrentTask();
    EV_DisableCharacterDisplay(CHAW_HAND);
    EV_ToggleCharacterFlag(CHAW_HAND);
    ChawLoadAuthorCups(work);
    bool replace = false;
    switch (work->entry) {
    case 0:
        chawAuthor = SHEN_NAME(ATH6);
        chawAmbushCharacters[0] = SHEN_NAME(KIC_);
        chawMapProp = SHEN_NAME(a474);
        chawPrize = 37;
        EV_stepSetFlags(0, 0xe6);
        break;
    case 3: {
        chawAuthor = SHEN_NAME(ATH7);
        chawAmbushCharacters[0] = SHEN_NAME(CLY_);
        chawMapProp = SHEN_NAME(aa83);
        DateTime date;
        shenGetCurrentDateTime(date);
        replace = date.hour < 19;
        chawPrize = replace ? 40 : 38;
        EV_stepSetFlags(replace ? 0 : 1, 0x302);
        break;
    }
    case 9:
        chawAuthor = SHEN_NAME(ATH0);
        chawAmbushCharacters[0] = SHEN_NAME(TKM_);
        chawMapProp = SHEN_NAME(a474);
        chawPrize = 37;
        EV_stepSetFlags(0, 0x2b3);
        break;
    case 11:
        chawAuthor = SHEN_NAME(ATH8);
        chawAmbushCharacters[0] = SHEN_NAME(HUR_);
        chawMapProp = SHEN_NAME(a474);
        chawPrize = 37;
        EV_stepSetFlags(0, 0xe6);
        break;
    default:
        break;
    }
    EV_EventSetUpHelpIcon_0(0, 0);
    CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    LoadPack("0039", FilepathGenMode::PackDirectory);
    if (replace)
        ReplaceScenarioImageModule(chawMapProp, "TOSM29JI", 0);
    HLib::SetCurrentTaskTo(ChawPlayYamiutiCallback);
    Queue_EVT_UTL_LoadNPCChara_3(chawAmbushCharacters, root);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawPlayYamiutiCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    ChawSetupAuthorCharacter(CHAW_RYO);
    FTBL.EV_SetCharaControllerFlags(chawMapProp, 2, 0);
    FTBL.EV_SetCharaControllerFlags(chawMapProp, 3, 0);
    FTBL.EV_FreeAuthorPak(1, "0039");
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_LoadAudio("0038E000", 2);
    FTBL.EV_spmBeginSampleExecute(0);
#else
    FTBL.EV_LoadCutsceneFromCurrentScene("0039A000");
#endif
    ChawRestoreLighting(work);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_authSceneCtrl(-17);
#endif
    FTBL.EV_authSceneCtrl(chawAuthor);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(ChawFinishYamiutiCallback);
}
#else
void ChawPlayYamiutiCallback(void *data) {
    ChawSetupAuthorCharacter(CHAW_RYO);
    EV_SetCharaControllerFlags(chawMapProp, 2, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(chawMapProp, 3, NpcCharacterControllerState::Disabled);
    EV_FreeAuthorPak(1, "0039");
    EV_LoadCutsceneFromCurrentScene("0039A000");
    ChawRestoreLighting(static_cast<ChawEventWork *>(data));
    EV_authSceneCtrl(AuthSceneCtrl::ApplyYangleOffset);
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(chawAuthor.name));
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    HLib::SetCurrentTaskTo(ChawFinishYamiutiCallback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawFinishYamiutiCallback(void *data) {
    if (FTBL.EV_authSceneCtrl(-1) == 0) {
        ChawRestoreCharacter(CHAW_RYO);
        EVT_UTL_FreeNPCChara(chawAmbushCharacters);
        FTBL.camCtrlSetState(0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(CHAW_RYO), 0xf003, 0);
        FTBL.HLib_SetCurrentTaskTo(ChawFinishCallback);
        FTBL.EV_FreeAuthorPak(0, "0039");
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0039", 0, 0);
    }
}
#else
void ChawFinishYamiutiCallback(void *) {
    using enum CameraState;
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        RestoreCharacter(CHAW_RYO);
        FreeCharacters(chawAmbushCharacters);
        camCtrlSetState(Init);
        mtwkRequestMotion(scenFindMotionwork(CHAW_RYO), 0xf003, MotionRegion::LowerBody);
        HLib::SetCurrentTaskTo(ChawFinishCallback);
        EV_FreeAuthorPak(0, "0039");
        ReleasePack("0039");
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawGotoDokuhebiCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int exists;
#endif
    const char *directory;
    shen_name character;
    int cup;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    DateTime date;
#endif
    ChawLoadAuthorCups(work);
    ChawCleanup(work, 0);
    cup = 0;
    do {
        SHENMUE_EVENT_BOUNDARY();
        character = chawPlacements[work->entry].character + cup * 0x1000000;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        exists = FTBL.DoesScenarioCharacterExist(character);
        if (exists != 0) {
#else
        if (FTBL.DoesScenarioCharacterExist(character) != 0) {
#endif
            FTBL.EV_DisableCharacterDisplay(character);
        }
        cup = cup + 1;
    } while (cup < 4);
    ChawRestoreLighting(work);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetCurrentDateTime(&date);
    FTBL.npcAdvanceTime((int)date.hour, (int)date.minute);
#endif
    directory = FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, directory, "AHQB", 0);
#else
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, directory, ("AHQB"), 0);
#endif
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.ExecuteCurrAreaMainFunc("AHQB.EV2", 0);
}
#else
void ChawGotoDokuhebiCallback(void *data) {
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    ChawLoadAuthorCups(work);
    ChawCleanup(work, false);
    for (std::int32_t cup = 0; cup < 4; ++cup) {
        const shen_name original{chawPlacements[work->entry].character.name + (static_cast<std::uint32_t>(cup) << 24)};
        if (DoesScenarioCharacterExist(original))
            EV_DisableCharacterDisplay(original);
    }
    ChawRestoreLighting(work);
    SetPlayerControlEnabled(0);
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    DateTime date;
    shenGetCurrentDateTime(date);
    npcAdvanceTime(date.hour, date.minute);
    LoadPack("AHQB", FilepathGenMode::PackDirectory);
    ExecuteCurrAreaMainFunc("AHQB.EV2", 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawGotoSeiyaCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    DateTime date;
#endif
    ChawLoadAuthorCups(work);
    ChawCleanup(work, 0);
    ChawRestoreLighting(work);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetCurrentDateTime(&date);
    FTBL.npcAdvanceTime((int)date.hour, (int)date.minute);
#endif
    FTBL.LoadAreaFunc_Wrapper_0("WRSQ.EV2", 0);
    FTBL.ExecuteCurrAreaMainFunc("WRSQ.EV2", 0);
}
#else
void ChawGotoSeiyaCallback(void *data) {
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    ChawLoadAuthorCups(work);
    ChawCleanup(work, false);
    ChawRestoreLighting(work);
    SetPlayerControlEnabled(0);
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    DateTime date;
    shenGetCurrentDateTime(date);
    npcAdvanceTime(date.hour, date.minute);
    shenLoadEventFrom("WRSQ.EV2", EventFunctionType::Event2);
    ExecuteCurrAreaMainFunc("WRSQ.EV2", 0);
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 3
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void ChawGotoKunCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    const char *directory;
    HLibTask *task;

    FTBL.EV_DisableCharacterDisplay(0x31646e68);
    FTBL.EV_ToggleCharacterFlag(0x31646e68);
    ChawLoadAuthorCups(work);
    ChawRestoreLighting(work);
    FTBL.EV_LoadCutsceneFromCurrentScene("AKS1");
    FTBL.EV_LoadAudio("AKS1_000", 0);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.CheckHelpIcon(0, 0, 0);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    directory = FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, directory, ("KUN_HELP"), 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, (void *)0x0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(ChawPlayKunCallback);
    task = FTBL.HLib_GetCurrentTask();
    Queue_EVT_UTL_LoadNPCChara_3((shen_name *)(chawKunCharacters), task);
    FTBL.EV_stepSetFlags(0x43d, 0);
    return;
}
#endif
#else
void ChawGotoKunCallback(void *data) {
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    EV_DisableCharacterDisplay(CHAW_HAND);
    EV_ToggleCharacterFlag(CHAW_HAND);
    ChawLoadAuthorCups(work);
    ChawRestoreLighting(work);
    EV_LoadCutsceneFromCurrentScene("AKS1");
    EV_LoadAudio("AKS1_000", 0);
    EV_spmBeginSampleExecute();
    EV_EventSetUpHelpIcon_0(0, 0);
    CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
    SetPlayerControlEnabled(0);
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    LoadPack("KUN_HELP", FilepathGenMode::SceneDirectory);
    HLib::SetCurrentTaskTo(ChawPlayKunCallback);
    Queue_EVT_UTL_LoadNPCChara_3(CHAW_KUN_CHARACTERS, HLib::GetCurrentTask());
    EV_stepSetFlags(0, 0x43d);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void ChawPlayKunCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    ChawSetupAuthorCharacter(CHAW_RYO);
    FTBL.EV_FreeAuthorPak(1, "0194");
    ChawRestoreLighting(work);
    FTBL.EV_authSceneCtrl(0x48545541);
    FTBL.SetScreenFilmFade(0x1e, 0xff, '\0', '\0', '\0', '\0', '\0', '\0', '\0');
    FTBL.HLib_SetCurrentTaskTo(ChawFinishKunCallback);
    return;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void ChawFinishKunCallback(void *data) {

    if (FTBL.EV_authSceneCtrl(-1) == 0) {
        ChawRestoreCharacter(CHAW_RYO);
        EVT_UTL_FreeNPCChara((shen_name *)(chawKunCharacters));
        FTBL.camCtrlSetState(0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(CHAW_RYO), 0xf003, 0);
        FTBL.HLib_SetCurrentTaskTo(ChawFinishCallback);
        FTBL.EV_FreeAuthorPak(0, "0194");
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "KUN_HELP", 0, 0);
    }
    return;
}
#endif
#else
void ChawFinishKunCallback(void *) {
    using enum CameraState;
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        RestoreCharacter(CHAW_RYO);
        FreeCharacters(CHAW_KUN_CHARACTERS);
        camCtrlSetState(Init);
        mtwkRequestMotion(scenFindMotionwork(CHAW_RYO), 0xf003, MotionRegion::LowerBody);
        HLib::SetCurrentTaskTo(ChawFinishCallback);
        EV_FreeAuthorPak(0, "0194");
        ReleasePack("KUN_HELP");
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawGotoHyakusiCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    const char *directory;
    HLibTask *task;
    ChawLoadAuthorCups(work);
    FTBL.EV_DisableCharacterDisplay(0x31646e68);
    FTBL.EV_ToggleCharacterFlag(0x31646e68);
    FTBL.EV_stepSetFlags(0x2c1, 0);
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.CheckHelpIcon(0, 0, 0);
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    directory = FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, directory, ("HYAKUSI"), 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(ChawPlayHyakusiCallback);
    task = FTBL.HLib_GetCurrentTask();
    Queue_EVT_UTL_LoadNPCChara_3((shen_name *)(chawHyakusiCharacters), task);
}
#else
void ChawGotoHyakusiCallback(void *data) {
    ChawLoadAuthorCups(static_cast<ChawEventWork *>(data));
    EV_DisableCharacterDisplay(CHAW_HAND);
    EV_ToggleCharacterFlag(CHAW_HAND);
    EV_stepSetFlags(0, 0x2c1);
    EV_EventSetUpHelpIcon_0(0, 0);
    CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    LoadPack("HYAKUSI", FilepathGenMode::SceneDirectory);
    HLib::SetCurrentTaskTo(ChawPlayHyakusiCallback);
    Queue_EVT_UTL_LoadNPCChara_3(CHAW_HYAKUSI_CHARACTERS, HLib::GetCurrentTask());
}
#endif

void ChawPlayHyakusiCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    ChawSetupAuthorCharacter(CHAW_RYO);
    FTBL.EV_FreeAuthorPak(1, "0228");
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_LoadAudio("0228A000", 1);
    FTBL.EV_spmBeginSampleExecute(0);
#endif
    ChawRestoreLighting(work);
    FTBL.EV_authSceneCtrl(0x4b415948);
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
    FTBL.HLib_SetCurrentTaskTo(ChawFinishHyakusiCallback);
}

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawFinishHyakusiCallback(void *data) {
    if (FTBL.EV_authSceneCtrl(-1) == 0) {
        ChawRestoreCharacter(CHAW_RYO);
        EVT_UTL_FreeNPCChara((shen_name *)(chawHyakusiCharacters));
        FTBL.camCtrlSetState(0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(CHAW_RYO), 0xf003, 0);
        FTBL.EV_AT_SetPos(CHAW_RYO, 0x78000000, (Vector3 *)(&chawHyakusiExit));
        FTBL.EV_AT_SetAngY_0(CHAW_RYO, 0x38000000, (Vector3i *)(&chawHyakusiRotation), 0);
        FTBL.HLib_SetCurrentTaskTo(ChawFinishCallback);
        FTBL.EV_FreeAuthorPak(0, "0228");
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "HYAKUSI", 0, 0);
    }
}
#else
void ChawFinishHyakusiCallback(void *) {
    using enum CameraState;
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        RestoreCharacter(CHAW_RYO);
        FreeCharacters(CHAW_HYAKUSI_CHARACTERS);
        camCtrlSetState(Init);
        mtwkRequestMotion(scenFindMotionwork(CHAW_RYO), 0xf003, MotionRegion::LowerBody);
        EV_AT_SetPos(CHAW_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, {263.3f, 100.09f, 195.6f});
        EV_AT_SetAngY(CHAW_RYO, EventTransformFlags::AllAxes, {});
        HLib::SetCurrentTaskTo(ChawFinishCallback);
        EV_FreeAuthorPak(0, "0228");
        ReleasePack("HYAKUSI");
    }
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2
#endif
