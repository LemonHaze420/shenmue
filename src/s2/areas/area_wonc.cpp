#include "s2/areas/area_wonc.hpp"
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
namespace shenmue::s2 {
const WoncAuthorDescriptor woncAuthors[]{{WONC_ALL_CHARACTERS, WONC_AUT1, 1, "0012", "0012E011", "WONCHSE1", 0, 16384},
    {WONC_SECOND_CHARACTERS, WONC_AUT2, 1, "0012", "0012E011", "WONCHSE1", 0, 0}, {WONC_SECOND_CHARACTERS, WONC_AUT3, 1, "0012", "0012E011", "WONCHSE1", 0, 0},
    {WONC_LAST_CHARACTERS, WONC_AUT4, -1, "0013", "0013A000", "WONCHSE2", 0, 0}};
const WoncAuthorDescriptor *woncCurrentAuthor{};
std::int32_t woncPauseFrames{};
Vector3i woncPlayerRotation{};
#else
static shen_name woncAllCharacters[] = {WONC_WONG, WONC_CLIFF, WONC_LILLY, WONC_SAM, 0xffffffffU};
static shen_name woncSecondCharacters[] = {WONC_WONG, WONC_LILLY, WONC_SAM, 0xffffffffU};
static shen_name woncLastCharacters[] = {WONC_WONG, WONC_CLIFF, 0xffffffffU};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static shen_name woncReleasedCharacters[] = {WONC_CLIFF, WONC_LILLY, WONC_SAM, 0xffffffffU};
#endif
static WoncAuthorDescriptor woncAuthors[] = {{woncAllCharacters, WONC_AUT1, 1, "0012", "0012E011", "WONCHSE1", 0, 16384},
    {woncSecondCharacters, WONC_AUT2, 1, "0012", "0012E011", "WONCHSE1", 0, 0}, {woncSecondCharacters, WONC_AUT3, 1, "0012", "0012E011", "WONCHSE1", 0, 0},
    {woncLastCharacters, WONC_AUT4, -1, "0013", "0013A000", "WONCHSE2", 1, 0}};
static Vector3i woncPlayerRotation = {0, 0, 0};
static WoncAuthorDescriptor *woncCurrentAuthor;
static int woncPauseFrames;
void WoncPauseCallback(void *data);
void WoncPlayAuthorCallback(void *data);
void WoncWaitAuthorCallback(void *data);
void WoncCompleteAuthorCallback(void);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void WoncEndCallback(void *data);
void WoncEndFadeCallback(void *data);
#endif
void PrepareWoncCharacters(void);
void RestoreWoncCharacters(void);
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void WoncInit() {
    woncCurrentAuthor = nullptr;
    woncPauseFrames = 0;
    woncPlayerRotation = {};
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) WoncMain(int argument) {
    HLibTask *task;
    woncCurrentAuthor = woncAuthors + argument;
    woncPauseFrames = 32;
    FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(WONC_PLAYER), 0xf003, 0);
    task = FTBL.HLib_EnqueueTaskWithoutParameter(WoncPauseCallback, 6, 11, SHEN_NAME4('w', 'o', 'n', 'c'));
    Queue_EVT_UTL_LoadNPCChara_3(woncCurrentAuthor->characters, task);
}
#else
// @verified - p
void WoncMain(std::uintptr_t argument) {
    woncPauseFrames = 32;
    woncCurrentAuthor = woncAuthors + static_cast<std::int32_t>(argument);
    SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
    SetPlayerControlEnabled(0);
    (void)mtwkRequestMotion(scenFindMotionwork(WONC_PLAYER), 0xf003, MotionRegion::LowerBody);
    HLib::Task *const task = HLib::EnqueueTaskWithoutParameter(WoncPauseCallback, 6, 0x0b, static_cast<std::int32_t>(WONC_TASK.name));
    (void)Queue_EVT_UTL_LoadNPCChara_3(woncCurrentAuthor->characters, task);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void WoncPauseCallback(void *data) {
    if (--woncPauseFrames <= 0 && EVT_UTL_IsNPCCharaLoaded()) {
        FTBL.ProcessAicaCommand(0x1200a0, 0);
        FTBL.FinishLoading();
        FTBL.SetHelpIconState();
        FTBL.HLib_SetCurrentTaskTo(WoncPlayAuthorCallback);
    }
}
#else
// @verified - p
void WoncPauseCallback(void *) {
    if (--woncPauseFrames <= 0 && g_usingCustomAuthorCharacterList) {
        (void)ProcessAicaCommand(0x1200a0, 0);
        FinishLoading();
        SetHelpIconState();
        HLib::SetCurrentTaskTo(WoncPlayAuthorCallback);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void WoncPlayAuthorCallback(void *data) {
    PrepareWoncCharacters();
    FTBL.EV_FreeAuthorPak(1, woncCurrentAuthor->authorBank);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene(woncCurrentAuthor->soundProgram);
    if (woncCurrentAuthor->audioScene > 0) {
        FTBL.EV_LoadAudio(woncCurrentAuthor->soundProgram, woncCurrentAuthor->audioScene);
        FTBL.EV_spmBeginSampleExecute(0);
    }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_SetPlayerFlag(12, 2228, 1);
#endif
    FTBL.EV_authSceneCtrl(woncCurrentAuthor->author);
    if (woncCurrentAuthor->npcLoad)
        FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(WoncWaitAuthorCallback);
}
#else
// @verified - p
void WoncPlayAuthorCallback(void *) {
    PrepareWoncCharacters();
    (void)EV_FreeAuthorPak(1, woncCurrentAuthor->authorBank);
    (void)EV_SetNewSceneIndex();
    (void)EV_LoadCutsceneFromCurrentScene(woncCurrentAuthor->soundProgram);
    if (woncCurrentAuthor->audioScene > 0) {
        (void)EV_LoadAudio(woncCurrentAuthor->soundProgram, woncCurrentAuthor->audioScene);
        (void)EV_spmBeginSampleExecute();
    }
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 0x8b4, 1);
    EV_SetAuthorActiveTo(1);
    (void)EV_authSceneCtrl(static_cast<AuthSceneCtrl>(woncCurrentAuthor->author.name));
    (void)EV_NPC_NewLoadSw(woncCurrentAuthor->npcLoad != 0);
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    HLib::SetCurrentTaskTo(WoncWaitAuthorCallback);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void PrepareWoncCharacters() {
    constexpr Vector4 reflector{1.0F, 0.3F, 0.3F, 0.3F};
    EV_EnableCharacterDisplay(WONC_PLAYER);
    EV_SetCharaControllerFlags(WONC_PLAYER, ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(WONC_PLAYER, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharacterAlphaEnabled(WONC_PLAYER, false);
    EV_SetRefBoardParamsFor(WONC_PLAYER, 1);
    (void)SetScenarioReflectorBoardValues(WONC_PLAYER, &reflector);
    (void)SetScenarioCharacterFlag40(WONC_PLAYER, 0);
    for (const shen_name *character = woncCurrentAuthor->characters; character->name != WONC_INVALID.name; ++character) {
        (void)SetScenarioReflectorBoardValues(*character, &reflector);
        (void)SetScenarioCharacterFlag40(*character, 0);
    }
    EV_DisableCharacterDisplay(WONC_HIDDEN);
    (void)CreateEventCharacter(CharacterCreationHighModel, nullptr, WONC_TEMPORARY);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void WoncWaitAuthorCallback(void *data) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!FTBL.EV_authSceneCtrl(-1))
        WoncCompleteAuthorCallback();
#else
    int frame;
    if (!FTBL.EV_authSceneCtrl(-1)) {
        WoncCompleteAuthorCallback();
        return;
    }
    if (woncCurrentAuthor->author != WONC_AUT2 && woncCurrentAuthor->author != WONC_AUT3)
        return;
    frame = FTBL.EV_authSceneCtrl(-6);
    switch (frame) {
    case 1: {
        EventDateTime date;
        FTBL.EV_DisableCharacterDisplay(WONC_WONG);
        FTBL.GetCurrentDateTime((DateTime *)&date);
        if (date.hour < 19)
            return;
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_PLAYER), 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_PLAYER), 0, 1, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_WONG), 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_WONG), 0, 1, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_SAM), 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_SAM), 0, 1, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_LILLY), 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_LILLY), 0, 1, 0);
        break;
    }
    case 75:
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_LILLY), 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_LILLY), 0, 1, 0);
        break;
    case 190:
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_SAM), 0, 0, 0);
        break;
    case 211:
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_PLAYER), 0, 1, 0);
        FTBL.EV_DisableCharacterDisplay(WONC_LILLY);
        break;
    case 215:
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_SAM), 0, 1, 0);
        break;
    case 225:
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_PLAYER), 0, 0, 0);
        break;
    case 310:
        FTBL.EV_EnableCharacterDisplay(WONC_WONG);
        break;
    case 636:
        FTBL.EV_EnableCharacterDisplay(WONC_LILLY);
        break;
    case 674:
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_WONG), 0, 0, 0);
        break;
    case 688:
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WONC_WONG), 0, 1, 0);
        break;
    default:
        break;
    }
#endif
}
#else
// @verified - p
void WoncWaitAuthorCallback(void *) {
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        WoncCompleteAuthorCallback(nullptr);
        return;
    }
    if (((woncCurrentAuthor->author.name - WONC_AUT2.name) & 0xfeffffffU) != 0)
        return;
    const std::int32_t frame = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    switch (frame) {
    case 1: {
        EV_DisableCharacterDisplay(WONC_WONG);
        DateTime date;
        shenGetCurrentDateTime(date);
        if (date.hour < 19)
            return;
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_PLAYER), 0, 0, 0);
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_PLAYER), 0, 1, 0);
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_WONG), 0, 0, 0);
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_WONG), 0, 1, 0);
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_SAM), 0, 0, 0);
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_SAM), 0, 1, 0);
        break;
    }
    case 75:
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_LILLY), 0, 0, 0);
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_LILLY), 0, 1, 0);
        break;
    case 190:
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_SAM), 0, 0, 0);
        break;
    case 211:
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_PLAYER), 0, 1, 0);
        EV_DisableCharacterDisplay(WONC_LILLY);
        break;
    case 215:
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_SAM), 0, 1, 0);
        break;
    case 225:
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_PLAYER), 0, 0, 0);
        break;
    case 310:
        EV_EnableCharacterDisplay(WONC_WONG);
        break;
    case 636:
        EV_EnableCharacterDisplay(WONC_LILLY);
        break;
    case 674:
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_WONG), 0, 0, 0);
        break;
    case 688:
        (void)SetHighModelXYZ(ctrlGetScenarioChara(WONC_WONG), 0, 1, 0);
        break;
    default:
        break;
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void WoncDormantNullsub() {
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void WoncCompleteAuthorCallback(void) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetLoadingBusy();
    FTBL.EV_ResetFreeTalkFlags();
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.SetScenarioFollowCharacter(WONC_WONG);
#endif
    RestoreWoncCharacters();
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, woncCurrentAuthor->package, 0, 0);
    FTBL.EV_FreeAuthorPak(0, woncCurrentAuthor->authorBank);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_DestroyCurrentTask();
#else
    FTBL.ForceLoadNpc(WONC_WONG);
    FTBL.HLib_SetCurrentTaskTo(WoncEndCallback);
#endif
}
#else
// @verified - p
void WoncCompleteAuthorCallback(void *) {
    using enum CameraState;
    WoncDormantNullsub();
    (void)EV_ResetFreeTalkFlags();
    (void)EV_NPC_NewLoadSw(0);
    SetScenarioFollowCharacter(WONC_WONG);
    RestoreWoncCharacters();
    (void)camCtrlSetFovTransitionTo(true);
    (void)camCtrlSetState(Init);
    (void)EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(woncCurrentAuthor->package), 0);
    (void)EV_FreeAuthorPak(0, woncCurrentAuthor->authorBank);
    (void)EV_ForceLoadNpc(WONC_WONG);
    HLib::SetCurrentTaskTo(WoncEndCallback);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void RestoreWoncCharacters() {
    for (const shen_name *character = WONC_ALL_CHARACTERS; character->name != WONC_INVALID.name; ++character) {
        if (DoesScenarioCharacterExist(*character)) {
            (void)EV_npcLockUnlock(*character);
            (void)EV_npcFree(*character);
        }
    }
    woncPlayerRotation.y = woncCurrentAuthor->playerYaw;
    (void)EV_AT_SetAngY(WONC_PLAYER, EventTransformFlags::AllAxes, woncPlayerRotation, nullptr);
    (void)mtwkRequestMotion(scenFindMotionwork(WONC_PLAYER), 0xf003, MotionRegion::LowerBody);
    EV_SetCharaControllerFlags(WONC_PLAYER, ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(WONC_PLAYER, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharacterAlphaEnabled(WONC_PLAYER, true);
    EV_SetRefBoardParamsFor(WONC_PLAYER, 0);
    (void)SetScenarioCharacterFlag40(WONC_PLAYER, 1);
    EV_EnableCharacterDisplay(WONC_HIDDEN);
    SetScenarioCharacterKillMode(WONC_TEMPORARY, 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void WoncEndCallback(void *data) {
    if (FTBL.ForceLoadNpc(WONC_WONG)) {
        FTBL.EV_SetPlayerFlag(12, 2228, 0);
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(WoncEndFadeCallback);
    }
}
#endif
#else
// @verified - p
void WoncEndCallback(void *) {
    if (EV_ForceLoadNpc(WONC_WONG)) {
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 0x8b4, 0);
        (void)sbtLoadProgram();
        (void)EV_spmBeginSampleExecute();
        (void)EV_NPC_NewLoadSw(1);
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        HLib::SetCurrentTaskTo(WoncEndFadeCallback);
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
// @verified - p
void WoncEndFadeCallback(void *data) {
    if (!FTBL.filmCheckFadeTrackColour()) {
        FTBL.FinishLoading();
        FTBL.SetPlayerControlEnabled(1);
        FTBL.HLib_DestroyCurrentTask();
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareWoncCharacters(void) {
    float reflector[] = {1.0f, .3f, .3f, .3f};
    shen_name *character;
    do {
        register shen_name player __asm__("r9");
        do {
            FTBL.EV_EnableCharacterDisplay(player = WONC_PLAYER);
        } while (0);
        FTBL.EV_SetCharaControllerFlags(player, 2, 0);
        FTBL.EV_SetCharaControllerFlags(player, 3, 0);
    } while (0);
    FTBL.EV_SetCharacterAlphaEnabled(WONC_PLAYER, 0);
    FTBL.SetRefBoardParamsForCharaById(WONC_PLAYER, 1);
    FTBL.SetScenarioReflectorBoardValues(WONC_PLAYER, reflector);
    do {
        FTBL.SetScenarioCharacterFlag40(WONC_PLAYER, 0);
    } while (0);
    for (character = woncCurrentAuthor->characters; *character != 0xffffffffU; character++) {
        FTBL.SetScenarioReflectorBoardValues(*character, reflector);
        FTBL.SetScenarioCharacterFlag40(*character, 0);
    }
    FTBL.EV_DisableCharacterDisplay(WONC_HIDDEN);
    FTBL.CreateEventCharacter(3, 0, WONC_TEMPORARY);
}
void RestoreWoncCharacters(void) {
    EventFunctionTable *api;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    register EventFunctionTable *initialApi __asm__("r8") = &FTBL;
    {
        register shen_name unlockedCompanion __asm__("r4");
        register int (*unlockCompanion)(shen_name) __asm__("r1") = initialApi->npcLockUnlock;
        unlockCompanion(unlockedCompanion = WONC_WONG);
    }
    SHENMUE_EVENT_OPAQUE(initialApi);
    api = initialApi;
    EVT_UTL_FreeNPCChara(woncReleasedCharacters);
#else
    api = &FTBL;
    EVT_UTL_FreeNPCChara(woncAllCharacters);
#endif
    woncPlayerRotation.y = woncCurrentAuthor->playerYaw;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    do {
#endif
        {
            register shen_name player __asm__("r9");
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            api->EV_AT_SetAngY_0(player = WONC_PLAYER, 0x38000000, &woncPlayerRotation, 0);
#else
            do {
                api->EV_AT_SetAngY_0(player = WONC_PLAYER, 0x38000000, &woncPlayerRotation, 0);
            } while (0);
#endif
            api->mtwkRequestMotion(api->scenFindMotionwork(player), 0xf003, 0);
            api->EV_SetCharaControllerFlags(player, 2, 1);
            api->EV_SetCharaControllerFlags(player, 3, 1);
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        {
            register shen_name companion __asm__("r9") = WONC_WONG;
            api->EV_SetCharaControllerFlags(companion, 2, 1);
            api->EV_SetCharaControllerFlags(companion, 3, 1);
        }
    } while (0);
#endif
    FTBL.EV_SetCharacterAlphaEnabled(WONC_PLAYER, 1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_SetCharacterAlphaEnabled(WONC_WONG, 1);
#endif
    FTBL.SetRefBoardParamsForCharaById(WONC_PLAYER, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetRefBoardParamsForCharaById(WONC_WONG, 0);
#endif
    FTBL.SetScenarioCharacterFlag40(WONC_PLAYER, 1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetScenarioCharacterFlag40(WONC_WONG, 1);
    FTBL.SetPlayerControlEnabled(1);
#endif
    FTBL.EV_EnableCharacterDisplay(WONC_HIDDEN);
    FTBL.SetScenarioCharacterKillMode(WONC_TEMPORARY, 1);
}
#else
const ScriptAreaDefinition woncScriptDefinition{.areaId = AREA_WONC, .field04 = 0, .init = WoncInit, .main = WoncMain};
} // namespace shenmue::s2
#endif
