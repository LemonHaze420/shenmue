#include "s2/areas/area_kbrg.hpp"
#include "s2/area_names.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/numeric_event.hpp"
#include "s2/author.hpp"
#include "s2/battle_qte.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/help.hpp"
#include "s2/hlib.hpp"
#include "s2/map_control.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include <algorithm>

namespace shenmue::s2::areas {
namespace {
std::int32_t bridgeState, bridgeSucceeded, bridgeFailures;
DateTime savedDate;
std::byte dateTail[5];
const shen_name bridgeCharacters[2]{KBRG_SHENHUA, KBRG_INVALID};
inline constexpr shen_name bridgeNextMap{SHEN_NAME(KMZ4)};
void ResetBridgeWork() {
    bridgeState = 0;
    bridgeSucceeded = 0;
    bridgeFailures = 0;
    savedDate = {};
    for (std::byte &byte : dateTail)
        byte = std::byte{};
}
void RevealBridgeScene() {
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
}
} // namespace
// @verified - p
void AreaKBRGInit() {
    ResetBridgeWork();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
static BridgeWork bridge;
static const shen_name bridgeCharacters[];
void *memset(void *, int, unsigned int);

void __attribute__((section(".text.entry"))) AreaKBRGMain(unsigned int parameter) {
    register shen_name player __asm__("r8");
    BridgeWork *work = &bridge;
    HLibTask *task = 0;
    SHENMUE_EVENT_OPAQUE(task);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetCharaControllerFlags(player = KBRG_PLAYER, 2, 0);
    FTBL.EV_SetCharaControllerFlags(player, 3, 0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0540A000");
    FTBL.EV_FreeAuthorPak(1, "0540");
    FTBL.LoadBlurModelForCharacter_0(player, "RYO_B.MT7", 1.0f);
    memset(work, 0, sizeof(*work));
    work->state = 0;
    switch (parameter) {
    case 0:
        task = FTBL.HLib_EnqueueTaskWithoutParameter(KBRGStoryCallback, 5, 11, KBRG_TASK);
        break;
    case 1:
        task = FTBL.HLib_EnqueueTaskWithoutParameter(KBRGQteCallback, 5, 11, KBRG_TASK);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_KBRG.c", 149);
        break;
    }
    Queue_EVT_UTL_LoadNPCChara_3(bridgeCharacters, task);
    FTBL.SetRenderClockAndCompassTo(1);
    FTBL.GetCurrentDateTime((DateTime *)&work->date);
}

void KBRGRestoreGameplay(void) {
    register shen_name companion __asm__("r11");
    FTBL.LoadCutsceneAndSoundProgramForArea();
    KBRGRestoreCharacter(KBRG_PLAYER);
    KBRGRestoreCharacter(KBRG_SHENHUA);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.EV_SetCanDoAreaJumpTo(0);
    FTBL.EV_SetCharaControllerFlags(KBRG_PLAYER, 2, 1);
    FTBL.EV_SetCharaControllerFlags(KBRG_PLAYER, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_EventSetUpHelpIcon_0(0x3f, 0);
    FTBL.HLib_DestroyCurrentTask();
    FTBL.scenFreeEvent("KBRG");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "KBRG", 0, 0);
    FTBL.ActivatePartyCompanion(companion = KBRG_SHENHUA);
    FTBL.PTYCUtils(companion, 3, 1);
    {
        Vector3 position = {-21.620001f, -1.0f, -33.599998f};
        Vector3i rotation = {0, 54613, 0};
        FTBL.EV_AT_SetPos(companion, 0x78000000, &position);
        FTBL.EV_AT_SetAngY_0(companion, 0x78000000, &rotation, 0);
        FTBL.EV_EnableCharacterDisplay(companion);
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&bridge.date);
        FTBL.shenSetTimeSimulationTo(0);
    }
}
#else
// @verified - p
void AreaKBRGMain(std::uintptr_t parameter) {
    const std::int32_t entry = static_cast<std::int32_t>(parameter);
    HLib::Task *task = nullptr;
    SetPlayerControlEnabled(0);
    EV_SetCharaControllerFlags(KBRG_PLAYER, ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(KBRG_PLAYER, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetNewSceneIndex();
    EV_LoadCutsceneFromCurrentScene("0540A000");
    EV_FreeAuthorPak(1, "0540");
    LoadBlurModelForCharacter(KBRG_PLAYER, "RYO_B.MT7", 1.0f);
    ResetBridgeWork();
    if (entry == 0)
        task = HLib::EnqueueTaskWithoutParameter(KBRGStoryCallback, 5, 0x0b, static_cast<std::int32_t>(KBRG_TASK.name));
    else if (entry == 1)
        task = HLib::EnqueueTaskWithoutParameter(KBRGQteCallback, 5, 0x0b, static_cast<std::int32_t>(KBRG_TASK.name));
    AssignAreaNpcLoadContext(bridgeCharacters, task);
    g_usingCustomAuthorCharacterList = 0;
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    if (task)
        HLib::SetupTimedTask(task, 0);
    HLib::EnqueueTaskWithoutParameter(EVT_UTL_LoadNPCChara_Callback_2, 6, 0x0b, static_cast<std::int32_t>(KBRG_LOAD_TASK.name));
    shenSetClockAndCompassRenderTo(1);
    shenGetCurrentDateTime(savedDate);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void KBRGPrepareCharacter(shen_name character) {
    EV_EnableCharacterDisplay(character);
    EV_SetCharaControllerFlags(character, UpdateHeight, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    mtwkSetExtraFlag(scenFindMotionwork(character), 6, 2);
    EV_SetCharacterAlphaEnabled(character, false);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void KBRGStoryCallback(void *data) {
    BridgeWork *work = &bridge;
    switch (work->state) {
    case 0:
        KBRGPrepareCharacter(KBRG_PLAYER);
        KBRGPrepareCharacter(KBRG_SHENHUA);
        FTBL.PTYCUtils(KBRG_SHENHUA, 3, 1);
        work->state = 1;
        break;
    case 1:
        FTBL.EV_authSceneCtrl(SHEN_NAME4('S', 'T', 'R', '0'));
        if (FTBL.EV_GetPlayerFlag(11, 1662))
            FTBL.EV_authSceneCtrl(-16);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_spmBeginSampleExecute(0);
        work->state = 2;
        break;
    case 2: {
        register int authorActive __asm__("r2") = FTBL.EV_authSceneCtrl(-1);
        if (!authorActive) {
            register shen_name player __asm__("r9");
            Vector3 position = {-18.620001f, -1.0f, -34.27f};
            Vector3i rotation = {authorActive, 54613, authorActive};
            FTBL.EV_AT_SetPos(player = KBRG_PLAYER, 0x78000000, &position);
            FTBL.EV_AT_SetAngY_0(player, 0x78000000, &rotation, 0);
            SHENMUE_EVENT_CLOBBER("r12");
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(player), 0xf003, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(player), 71, 0, 0);
            FTBL.EV_SetCharaControllerFlags(player, 2, 1);
            FTBL.EV_SetCharaControllerFlags(player, 3, 1);
            SHENMUE_EVENT_BOUNDARY();
            FTBL.camCtrlSetFovTransitionTo(1);
            FTBL.camCtrlSetState(0);
            FTBL.EV_DisableCharacterDisplay(KBRG_SHENHUA);
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            FTBL.HLib_SetupTaskDelay(30);
            work->state = 5;
        }
        break;
    }
    case 5:
        KBRGRestoreGameplay();
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_KBRG.c", 275);
        break;
    }
}
#else
// @verified - p
void KBRGStoryCallback(void *) {
    using enum CameraState;
    switch (bridgeState) {
    case 0:
        KBRGPrepareCharacter(KBRG_PLAYER);
        KBRGPrepareCharacter(KBRG_SHENHUA);
        EV_PTYCUtils(KBRG_SHENHUA, 3, 1);
        bridgeState = 1;
        break;
    case 1:
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(KBRG_STORY_AUTHOR.name));
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1662)) {
            EV_authSceneCtrl(static_cast<AuthSceneCtrl>(-16));
            EV_SetAuthorActiveTo(1);
        }
        RevealBridgeScene();
        EV_spmBeginSampleExecute();
        bridgeState = 2;
        break;
    case 2:
        if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
            EV_AT_SetPos(KBRG_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3{-18.620001f, -1.0f, -34.27f});
            EV_AT_SetAngY(KBRG_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3i{0, 54613, 0});
            mtwkRequestMotion(scenFindMotionwork(KBRG_PLAYER), 0xf003, MotionRegion::LowerBody);
            mtwkSetRegionFlag(scenFindMotionwork(KBRG_PLAYER), 71, 0, MotionRegion::LowerBody);
            EV_SetCharaControllerFlags(KBRG_PLAYER, ApplyGravity, NpcCharacterControllerState::Enabled);
            EV_SetCharaControllerFlags(KBRG_PLAYER, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
            camCtrlSetFovTransitionTo(true);
            camCtrlSetState(Init);
            EV_DisableCharacterDisplay(KBRG_SHENHUA);
            RevealBridgeScene();
            HLib::SetupTaskDelay(30);
            bridgeState = 6;
        }
        break;
    case 6:
        KBRGRestoreGameplay();
        break;
    default:
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void KBRGQteCallback(void *data) {
    BridgeWork *work = &bridge;
    switch (work->state) {
    case 0:
        FTBL.EV_authSceneCtrl(-11);
        FTBL.SetPlayerGameFlags(4, 1);
        KBRGPrepareCharacter(KBRG_PLAYER);
        KBRGPrepareCharacter(KBRG_SHENHUA);
        FTBL.PTYCUtils(KBRG_SHENHUA, 3, 1);
        work->state = 1;
        break;
    case 1:
        FTBL.EV_authSceneCtrl(SHEN_NAME4('Q', 'T', 'E', '0'));
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.HLib_SetupTaskDelay(535);
        work->state = 3;
        break;
    case 3: {
        int failures;
        FTBL.qteBattleUtil(0, 0, 0, 0, 0);
        FTBL.qteBattleUtil(2, 0, 0, 0, 0);
        failures = work->failures;
        if (failures > 2)
            failures = 2;
        FTBL.qteBattleUtil(8, 8, 6, failures * 6 + 24, 0);
        FTBL.DebugLogToFileRemoved("-------- retry %d --------- \n", failures);
        FTBL.qteBattleUtil(9, 1, 1, 256, 0);
        FTBL.qteBattleUtil(10, 0, 0, 0, 0);
        FTBL.qteBattleUtil(1, 0, 0, 0, 0);
        FTBL.qteBattleUtil(3, 0, 0, 0, 0);
        work->state = 4;
        break;
    }
    case 4:
        if (FTBL.qteBattleUtil(4, 0, 0, 0, 0)) {
            if (FTBL.qteBattleUtil(6, 0, 0, 0, 0) == 3)
                work->succeeded = 1;
            else {
                work->succeeded = 0;
                work->failures++;
            }
            FTBL.qteBattleUtil(5, 0, 0, 0, 0);
            work->state = 2;
        }
        break;
    case 2:
        if (!FTBL.EV_authSceneCtrl(-1)) {
            if (work->succeeded == 1)
                FTBL.EV_authSceneCtrl(SHEN_NAME4('Q', 'T', 'E', '1'));
            else {
                FTBL.SetPlayerGameFlags(4, 0);
                FTBL.EV_authSceneCtrl(SHEN_NAME4('Q', 'T', 'E', '2'));
            }
            work->state = 5;
        }
        break;
    case 5:
        if (!FTBL.EV_authSceneCtrl(-1)) {
            if (work->succeeded == 1) {
                EventDateTime date;
                unsigned int seconds;
                FTBL.shenSetTimeSimulationTo(1);
                FTBL.GetCurrentDateTime((DateTime *)&date);
                FTBL.Shenmue_ComputeSecondsSince1980((DateTime *)&date, &seconds);
                seconds += 1800;
                FTBL.IncrementDateTimeBySeconds(seconds, (DateTime *)&date);
                FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&date);
                FTBL.EV_scenQueueLoad(g_actNumber, AREA_KMZ4, 0);
                FTBL.EV_stepSetFlags(577, 0);
                FTBL.EV_authSceneCtrl(-10);
            } else
                work->state = 0;
        }
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_KBRG.c", 380);
        break;
    }
}
#else
// @verified - p
void KBRGQteCallback(void *) {
    switch (bridgeState) {
    case 0:
        EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
        SetPlayerGameFlags(PlayerGameFlagMode::Bit5, reinterpret_cast<void *>(1));
        KBRGPrepareCharacter(KBRG_PLAYER);
        KBRGPrepareCharacter(KBRG_SHENHUA);
        EV_PTYCUtils(KBRG_SHENHUA, 3, 1);
        bridgeState = 1;
        break;
    case 1:
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(KBRG_QTE_AUTHORS[0].name));
        RevealBridgeScene();
        EV_spmBeginSampleExecute();
        bridgeState = 5;
        break;
    case 2:
        if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
            if (bridgeSucceeded == 1)
                EV_authSceneCtrl(static_cast<AuthSceneCtrl>(KBRG_QTE_AUTHORS[1].name));
            else {
                if (bridgeFailures > 0)
                    EV_SetAuthorActiveTo(1);
                ++bridgeFailures;
                SetPlayerGameFlags(PlayerGameFlagMode::Bit5, nullptr);
                EV_authSceneCtrl(static_cast<AuthSceneCtrl>(KBRG_QTE_AUTHORS[2].name));
            }
            bridgeState = 6;
        }
        break;
    case 3:
        EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
        qteBattleUtil(BattleQteMode::Load);
        qteBattleUtil(BattleQteMode::Queue);
        qteBattleUtil(BattleQteMode::SetWait, 8, 6, 6 * (std::min(bridgeFailures, 2) + 4));
        qteBattleUtil(BattleQteMode::SetFirstCommands, 1, 1, 256);
        qteBattleUtil(BattleQteMode::SetLastCommands);
        qteBattleUtil(BattleQteMode::ResetStates);
        qteBattleUtil(BattleQteMode::Start);
        bridgeState = 4;
        break;
    case 4:
        EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
        if (qteBattleUtil(BattleQteMode::GetResult)) {
            bridgeSucceeded = qteBattleUtil(BattleQteMode::GetCompletedCount) == 3;
            qteBattleUtil(BattleQteMode::RetireAndFree);
            bridgeState = 2;
        }
        break;
    case 5:
        if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
            bridgeState = 3;
        break;
    case 6:
        if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
            if (bridgeSucceeded == 1) {
                shenSetTimeSimulationTo(1);
                DateTime date;
                shenGetCurrentDateTime(date);
                const std::uint32_t seconds = static_cast<std::uint32_t>(ComputeSecondsSince1980(date)) + 1800U;
                IncrementDateTimeBySeconds(seconds, date);
                SetCurrentDateTimeTo(date);
                EV_scenQueueLoad(g_actNumber, bridgeNextMap, 0);
                EV_stepSetFlags(0, 577);
                EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
            } else
                bridgeState = 0;
        }
        break;
    default:
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void KBRGPrepareCharacter(shen_name name) {
    FTBL.EV_EnableCharacterDisplay(name);
    FTBL.EV_SetCharaControllerFlags(name, 1, 0);
    FTBL.EV_SetCharaControllerFlags(name, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}

void KBRGRestoreCharacter(shen_name name) {
    do {
        FTBL.EV_EnableCharacterDisplay(name);
    } while (0);
    FTBL.EV_SetCharaControllerFlags(name, 1, 1);
    FTBL.EV_SetCharaControllerFlags(name, 2, 1);
    FTBL.EV_SetCharaControllerFlags(name, 3, 1);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}

static const shen_name bridgeCharacters[] = {KBRG_SHENHUA, 0xffffffffU};
#else
// @verified - p
void KBRGRestoreGameplay() {
    sbtLoadProgram();
    EnableCharDisplayAndSetMotionworkData(KBRG_PLAYER);
    EnableCharDisplayAndSetMotionworkData(KBRG_SHENHUA);
    SetPlayerControlEnabled(1);
    EV_SetCanDoAreaJumpTo(0);
    EV_SetCharaControllerFlags(KBRG_PLAYER, ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(KBRG_PLAYER, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_EventSetUpHelpIcon_0(0x3f, 0);
    HLib::DestroyCurrentTask();
    scenFreeEvent("KBRG");
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("KBRG"), 0);
    ActivatePartyCompanion(KBRG_SHENHUA);
    EV_PTYCUtils(KBRG_SHENHUA, 3, 1);
    EV_AT_SetPos(KBRG_SHENHUA, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3{-21.620001f, -1.0f, -33.599998f});
    EV_AT_SetAngY(KBRG_SHENHUA, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3i{0, 54613, 0});
    EV_EnableCharacterDisplay(KBRG_SHENHUA);
    SetCurrentDateTimeTo(savedDate);
    shenSetTimeSimulationTo(0);
}
const ScriptAreaDefinition areaKBRGScriptDefinition{.areaId = AREA_KBRG, .field04 = 0, .init = AreaKBRGInit, .main = AreaKBRGMain};
} // namespace shenmue::s2::areas
#endif
