#include "s2/areas/etrk_event.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/door.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/map_assets.hpp"
#include "s2/motion.hpp"
#include "s2/npc.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include <cstring>
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/scene_data.hpp"
#include "s2/math.hpp"
#include "s2/map_control.hpp"
namespace shenmue::s2::areas {
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY)
void InitializeEtrk() {
}
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void RunEtrk(unsigned int entry) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(EtrkMain, 4, 11, sizeof(EtrkWork), ETRK_TASK);
    EtrkWork *work = FTBL.HLib_GetTaskParameter(task);
    memset(work, 0, sizeof(*work));
    work->task = task;
    work->entry = entry;
    work->selection = 4;
    work->switches = etrkSwitches;
    work->keys = etrkKeys;
    switch (g_currentMap) {
    case ETRK_QF00:
        if (FTBL.EV_GetPlayerFlag(11, 1909)) {
            work->key = 3;
            work->state = 4;
        } else
            work->state = 0;
        break;
    case ETRK_QUG0:
        if (FTBL.EV_GetPlayerFlag(11, 1910)) {
            work->key = 4;
            work->state = 4;
        } else
            work->state = 0;
        break;
    }
    EtrkSetUp(work);
}
#else
void RunEtrk(std::uintptr_t entry) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(EtrkMain, 4, 0x0b, sizeof(EtrkWork), ETRK_TASK);
    EtrkWork *const work = static_cast<EtrkWork *>(HLib::GetTaskParameter(task));
    std::memset(work, 0, sizeof(*work));
    work->task = task;
    work->keys = etrkKeys;
    work->switches = etrkSwitches;
    work->entry = static_cast<std::int32_t>(entry);
    work->selection = 4;
    if (g_currentMap.name == ETRK_QF00.name) {
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1909)) {
            work->key = 3;
            work->state = 4;
        }
    } else if (g_currentMap.name == ETRK_QUG0.name) {
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1910)) {
            work->key = 4;
            work->state = 4;
        }
    }
    EtrkSetUp(*work);
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void EtrkSetUp(EtrkWork *work) {
    FTBL.SetPlayerControlEnabled(0);
    do {
        register shen_name player __asm__("r8");
        FTBL.EV_SetCharaControllerFlags(player = ETRK_RYO, 2, 0);
        FTBL.EV_SetCharaControllerFlags(player, 3, 0);
    } while (0);
    FTBL.SetPlayerGameFlags(2, 0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "ETRK", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "ETRK", 0, 0);
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(ETRK_RYO));
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ETRK_RYO), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ETRK_RYO), 0, etrkRelaxedHand, 0);
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(ETRK_HAND));
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ETRK_HAND), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ETRK_HAND), 0, etrkRelaxedHand, 0);
    FTBL.ExecuteCleanupFuncForAreaWithCachedScene();
    FTBL.EV_FreeAuthorPak(1, "0304");
    switch (g_currentMap) {
    case ETRK_QF00:
        work->board = ETRK_QF_BOARD;
        FTBL.SetDisplayFlagForProp(ETRK_QF_PROP, 0);
        break;
    case ETRK_QUG0:
        FTBL.SetDisplayFlagForProp(ETRK_QUG_PROP, 0);
        work->board = ETRK_QUG_BOARD;
        break;
    }
    EVT_AT_SetPos(work->board, ETRK_BOARD, 0, 0, 0, 0);
    EVT_AT_SetAng(work->board, ETRK_BOARD, 0, 0, 0, 0);
    EtrkSetParts(work, 0);
}
#else
void EtrkSetUp(EtrkWork &work) {
    SetPlayerControlEnabled(0);
    EV_SetCharaControllerFlags(ETRK_RYO, ApplyGravity, NpcCharacterControllerState ::Disabled);
    EV_SetCharaControllerFlags(ETRK_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState ::Disabled);
    SetPlayerGameFlags(PlayerGameFlagMode::Bit2, nullptr);
    EV_SetNewSceneIndex();
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("ETRK"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("ETRK"), 0);
    SetLowQualityHands(ctrlGetScenarioChara(ETRK_RYO));
    SetHighModelXYZ(ctrlGetScenarioChara(ETRK_RYO), 1, 0, 0);
    ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(ETRK_RYO), 0, reinterpret_cast<std::byte *>(etrkRelaxedHand), 0);
    SetLowQualityHands(ctrlGetScenarioChara(ETRK_HAND));
    SetHighModelXYZ(ctrlGetScenarioChara(ETRK_HAND), 1, 0, 0);
    ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(ETRK_HAND), 0, reinterpret_cast<std::byte *>(etrkRelaxedHand), 0);
    ExecuteCleanupFuncForAreaWithCachedScene();
    EV_FreeAuthorPak(1, "0304");
    if (g_currentMap.name == ETRK_QF00.name) {
        work.board = ETRK_QF_BOARD;
        SetDisplayFlagForProp(ETRK_QF_PROP, 0);
    } else if (g_currentMap.name == ETRK_QUG0.name) {
        SetDisplayFlagForProp(ETRK_QUG_PROP, 0);
        work.board = ETRK_QUG_BOARD;
    }
    EVT_AT_SetPos(work.board, ETRK_BOARD, Vector3{}, 0);
    EventSetRawAngle angle{.cleanup = 0, .character = work.board, .parent = ETRK_BOARD, .rotation = {}, .delay = 0};
    EVT_AT_SetAng_Callback(&angle);
    EtrkSetParts(work, 0);
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_PART == 2
#if defined(SHENMUE_EVENT_OVERLAY)
void EtrkIntroduction(EtrkWork *work) {
    int delay = 0, choice;
    EVT_AT_CharaDisp(ETRK_RYO, 0, 0);
    EVT_AT_SetPos(ETRK_RYO, work->board, -.11f, -1.355f, .805f, 0);
    EVT_AT_SetAngY(ETRK_RYO, work->board, 0, 0);
    EVT_AT_SetMot(ETRK_RYO, 0xf003, 0, 1, ETRK_MOTION_FLAGS, 0);
    EVT_AT_CharaDisp(ETRK_HAND, 0, 1);
    switch (g_currentMap) {
    case ETRK_QF00:
        if (FTBL.EV_GetShenmueFlag(0x308)) {
            FTBL.EV_stepSetFlags(0x308, 0);
            EVT_AT_SetCam(1100, work->board, work->board, 0, 0, delay);
            EVT_AT_SetVoice("0304A045", delay);
            delay += 60;
            EVT_AT_SetCam(1101, work->board, work->board, 0, 0, delay);
            EVT_AT_SetVoice("0304A047", delay);
            delay += 70;
        } else if ((choice = FTBL.shenGetRandomInt32(2)) == 0) {
            EVT_AT_SetCam(1100, work->board, work->board, 0, choice, delay);
            EVT_AT_SetVoice("0304A031", delay);
            delay += 60;
            EVT_AT_SetCam(1101, work->board, work->board, 0, choice, delay);
            EVT_AT_SetVoice("0304A048", delay);
            delay += 70;
        } else {
            EVT_AT_SetCam(1100, work->board, work->board, 0, 0, delay);
            EVT_AT_SetVoice("0304A010", delay);
            delay += 60;
            EVT_AT_SetCam(1101, work->board, work->board, 0, 0, delay);
            EVT_AT_SetVoice("0304A049", delay);
            delay += 70;
        }
        break;
    case ETRK_QUG0:
        if (FTBL.EV_GetShenmueFlag(0x422)) {
            FTBL.EV_stepSetFlags(0x422, 0);
            EVT_AT_SetCam(1100, work->board, work->board, 0, 0, delay);
            EVT_AT_SetVoice("0304A030", delay);
            delay += 60;
            EVT_AT_SetCam(1101, work->board, work->board, 0, 0, delay);
            EVT_AT_SetVoice("0304A031", delay);
            delay += 70;
        } else if ((choice = FTBL.shenGetRandomInt32(2)) == 0) {
            EVT_AT_SetCam(1100, work->board, work->board, 0, choice, delay);
            EVT_AT_SetVoice("0304A031", delay);
            delay += 60;
            EVT_AT_SetCam(1101, work->board, work->board, 0, choice, delay);
            EVT_AT_SetVoice("0304A032", delay);
            delay += 70;
        } else {
            EVT_AT_SetCam(1100, work->board, work->board, 0, 0, delay);
            EVT_AT_SetVoice("0304A033", delay);
            delay += 60;
            EVT_AT_SetCam(1101, work->board, work->board, 0, 0, delay);
            EVT_AT_SetVoice("0304A049", delay);
            delay += 70;
        }
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
#else
void EtrkIntroduction(EtrkWork &work) {
    EV_EnableCharacterDisplay(ETRK_RYO);
    EVT_AT_SetPos(ETRK_RYO, work.board, Vector3{-.11f, -1.355f, .80500001f}, 0);
    EVT_AT_SetAngY(ETRK_RYO, work.board, 0, 0);
    EVT_AT_SetMot(ETRK_RYO, ETRK_IDLE_MOTION, 0, 1, ETRK_MOTION_FLAGS, 0);
    EV_DisableCharacterDisplay(ETRK_HAND);
    const char *first;
    const char *second;
    if (g_currentMap.name == ETRK_QF00.name) {
        if (EV_GetShenmueFlag(0x308)) {
            EV_stepSetFlags(0, 0x308);
            first = "0304A045"; // @text EN: "Huh?" | JA: "ん…？"
            second = "0304A047"; // @text EN: "I think I can open it with a key." | JA: "カギを使えば開けられそうだ。"
        } else if (shenGetRandomInt32(2)) {
            first = "0304A010"; // @text EN: "I think I can use a key to open it." | JA: "カギを使って開けられそうだな。"
            second = "0304A049"; // @text EN: "The power switch should be inside=@" | JA: "電源スイッチはこの中に…"
        } else {
            first = "0304A031"; // @text EN: "The switchboard." | JA: "配電盤だ。"
            second = "0304A048"; // @text EN: "There's an opening for a key." | JA: "カギ穴があいてる…"
        }
    } else if (g_currentMap.name == ETRK_QUG0.name) {
        if (EV_GetShenmueFlag(0x422)) {
            EV_stepSetFlags(0, 0x422);
            first = "0304A030"; // @text EN: "I found it!" | JA: "んっ…あった！"
            second = "0304A031"; // @text EN: "The switchboard." | JA: "配電盤だ。"
        } else if (shenGetRandomInt32(2)) {
            first = "0304A033"; // @text EN: "If I use the key=@" | JA: "カギを使えば…"
            second = "0304A049"; // @text EN: "The power switch should be inside=@" | JA: "電源スイッチはこの中に…"
        } else {
            first = "0304A031"; // @text EN: "The switchboard." | JA: "配電盤だ。"
            second = "0304A032"; // @text EN: "The key should open it." | JA: "カギで開けられるはずだ…"
        }
    } else
        return;
    EVT_AT_SetCam(1100, work.board, work.board, 0, 0, 0);
    EVT_AT_SetVoice(first, 1, 0);
    EVT_AT_SetCam(1101, work.board, work.board, 0, 0, 60);
    EVT_AT_SetVoice(second, 1, 60);
    HLib::SetupTaskDelay(130);
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void EtrkPrepareExit(EtrkWork *work) {
    Vector3 position;
    Vector3i rotation;
    FTBL.ExecuteCleanupFuncForAreaWithCachedScene();
    position.x = .2f;
    position.y = 0;
    position.z = .08f;
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = 0;
    FTBL.scenApplyPosOrRotToChildId(work->board, 153, &position, &rotation, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ETRK_RYO), 0, 0, 0);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(ETRK_RYO));
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ETRK_HAND), 0, 0, 0);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(ETRK_HAND));
    FTBL.EV_EnableCharacterDisplay(ETRK_RYO);
    EVT_AT_SetMot(ETRK_RYO, 0xf003, 0, 1, ETRK_MOTION_FLAGS, 0);
    FTBL.camCtrlSetState(0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.EV_DisableCharacterDisplay(ETRK_HAND);
    switch (g_currentMap) {
    case ETRK_QF00:
        FTBL.SetDisplayFlagForProp(ETRK_QF_PROP, 1);
        break;
    case ETRK_QUG0:
        FTBL.SetDisplayFlagForProp(ETRK_QUG_PROP, 1);
        break;
    }
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_SetupTaskDelay(30);
}
#else
void EtrkPrepareExit(EtrkWork &work) {
    using enum CameraState;
    ExecuteCleanupFuncForAreaWithCachedScene();
    Vector3 position{.2f, 0, .079999998f};
    Vector3i rotation{};
    EV_scenApplyPosOrRotToPartOf(work.board, 153, &position, &rotation, EventCharacterPartTransformMode::Absolute);
    SetHighModelXYZ(ctrlGetScenarioChara(ETRK_RYO), 0, 0, 0);
    hndlSetFlags(ctrlGetScenarioChara(ETRK_RYO));
    SetHighModelXYZ(ctrlGetScenarioChara(ETRK_HAND), 0, 0, 0);
    hndlSetFlags(ctrlGetScenarioChara(ETRK_HAND));
    EV_EnableCharacterDisplay(ETRK_RYO);
    EVT_AT_SetMot(ETRK_RYO, ETRK_IDLE_MOTION, 0, 1, ETRK_MOTION_FLAGS, 0);
    GetMotionFrameCount(ETRK_IDLE_MOTION);
    camCtrlSetState(Init);
    camCtrlSetFovTransitionTo(true);
    EV_EventSetUpHelpIcon_0(0, 0);
    EV_DisableCharacterDisplay(ETRK_HAND);
    if (g_currentMap.name == ETRK_QF00.name)
        SetDisplayFlagForProp(ETRK_QF_PROP, 1);
    else if (g_currentMap.name == ETRK_QUG0.name)
        SetDisplayFlagForProp(ETRK_QUG_PROP, 1);
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    HLib::SetupTaskDelay(30);
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void EtrkExit(EtrkWork *unused) {
    FTBL.SetPlayerControlEnabled(1);
    do {
        register shen_name player __asm__("r8");
        FTBL.EV_SetCharaControllerFlags(player = ETRK_RYO, 2, 1);
        FTBL.EV_SetCharaControllerFlags(player, 3, 1);
    } while (0);
    FTBL.SetPlayerGameFlags(2, 1);
    FTBL.AT_SetLocalBaseChara(ETRK_RYO, ETRK_INVALID);
    FTBL.AT_SetLocalBaseChara(ETRK_HAND, ETRK_INVALID);
    FTBL.AT_SetLocalBaseChara(ETRK_CAMERA, ETRK_INVALID);
    FTBL.AT_SetLocalBaseChara(ETRK_KEY_BASE, ETRK_INVALID);
    FTBL.scenFreeEvent("ETRK");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "ETRK", 0, 0);
    FTBL.EV_FreeAuthorPak(0, "0289");
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.HLib_MarkCurrentTaskForCleanup();
}
#else
void EtrkExit() {
    SetPlayerControlEnabled(1);
    EV_SetCharaControllerFlags(ETRK_RYO, ApplyGravity, NpcCharacterControllerState ::Enabled);
    EV_SetCharaControllerFlags(ETRK_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState ::Enabled);
    SetPlayerGameFlags(PlayerGameFlagMode::Bit2, reinterpret_cast<void *>(1));
    AT_SetLocalBaseChara(ETRK_RYO, ETRK_INVALID);
    AT_SetLocalBaseChara(ETRK_HAND, ETRK_INVALID);
    AT_SetLocalBaseChara(ETRK_CAMERA, ETRK_INVALID);
    AT_SetLocalBaseChara(ETRK_KEY_BASE, ETRK_INVALID);
    scenFreeEvent("ETRK");
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("ETRK"), 0);
    EV_FreeAuthorPak(0, "0289");
    sbtLoadProgram();
    EV_NPC_NewLoadSw(1);
    EV_CleanupMapControlTask();
    HLib::MarkCurrentTaskForCleanup();
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void EtrkMain(void *data) {
    EtrkWork *work = data;
    int result;
    void (*callback)(EtrkWork *);
    switch (work->state) {
    case 0:
        EtrkIntroduction(work);
        goto restartKeys;
    case 1:
        result = EtrkPrepareKeys(work);
        if (result != -1) {
            if (result != 1)
                return;
            work->state = 2;
            return;
        }
        goto exitBoard;
    case 2:
        result = EtrkPollKeys(work);
        if (result != -1) {
            if (result != 1)
                return;
            work->state = 3;
            return;
        }
        goto exitBoard;
    case 3:
        result = EtrkTryKey(work);
        if (result) {
            if (result != 1)
                return;
            work->state = 4;
            return;
        }
    restartKeys:
        work->state = 1;
        break;
    case 4:
        callback = EtrkOpenBoard;
        goto prepareSwitches;
    case 5:
        EtrkPrepareSwitches(work);
        work->state = 6;
        break;
    case 6:
        result = EtrkPollSwitches(work);
        if (result != -1) {
            if (result != 1)
                return;
            work->state = 7;
            return;
        }
    exitBoard:
        work->state = 8;
        break;
    case 7:
        callback = EtrkPressSwitch;
    prepareSwitches:
        callback(work);
        work->state = 5;
        break;
    case 8:
        EtrkPrepareExit(work);
        work->state = 9;
        break;
    case 9:
        EtrkExit(work);
        break;
    }
}
#else
void EtrkMain(void *data) {
    EtrkWork &work = *static_cast<EtrkWork *>(data);
    std::int32_t result;
    switch (work.state) {
    case 0:
        EtrkIntroduction(work);
        work.state = 1;
        break;
    case 1:
        result = EtrkPrepareKeys(work);
        if (result == -1)
            work.state = 8;
        else if (result == 1)
            work.state = 2;
        break;
    case 2:
        result = EtrkPollKeys(work);
        if (result == -1)
            work.state = 8;
        else if (result == 1)
            work.state = 3;
        break;
    case 3:
        result = EtrkTryKey(work);
        if (!result)
            work.state = 1;
        else if (result == 1)
            work.state = 4;
        break;
    case 4:
        EtrkOpenBoard(work);
        work.state = 5;
        break;
    case 5:
        EtrkPrepareSwitches(work);
        work.state = 6;
        break;
    case 6:
        result = EtrkPollSwitches(work);
        if (result == -1)
            work.state = 8;
        else if (result == 1)
            work.state = 7;
        break;
    case 7:
        EtrkPressSwitch(work);
        work.state = 5;
        break;
    case 8:
        EtrkPrepareExit(work);
        work.state = 9;
        break;
    case 9:
        EtrkExit();
        break;
    default:
        break;
    }
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
