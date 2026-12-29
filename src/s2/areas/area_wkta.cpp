#include "s2/areas/area_wkta.hpp"
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/door.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/game_runtime.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/sound_program.hpp"
#include "s2/step_event.hpp"
#include <cstring>

namespace shenmue::s2 {
#define WKTA_PACKAGE "WKTA"
#define WKTA_EVENT_FILE "WKTA.EV3"
#else
#include <stddef.h>
static const char wktaDoorCloseStart[] = "WKTA Door Close Start\n";
static const char wktaNotEvent[] = "WKTA Not Event\n";
static const char WKTA_PACKAGE[] = "WKTA";
static const char WKTA_EVENT_FILE[] = "WKTA.EV3";
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#define WKTA_DOOR_Z (-0.26256999373435974f)
#define WKTA_PLAYER_MOTION 0xf003
#else
#define WKTA_DOOR_Z (-0.3f)
#define WKTA_PLAYER_MOTION 0xf002
#endif
void *memset(void *dest, int value, unsigned int count);
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void WktaInit() {
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) WktaMain(unsigned int argument) {
    HLibTask *task;
    WktaWork *work;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(WKTA_RYO), 0xf003, 0);
#else
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(WKTA_RYO), 0xf002, 0);
    do {
        FTBL.spmFadeOut(0);
    } while (0);
#endif
    do {
        task = FTBL.HLib_EnqueueTaskWithParameter(WktaOpeningCallback, 4, 11, sizeof(WktaWork), TASK_EVNT);
    } while (0);
    work = (WktaWork *)FTBL.HLib_GetTaskParameter(task);
    FTBL.SetPlayerControlEnabled(0);
    memset(work, 0, sizeof(WktaWork));
    work->self = task;
    work->phase = 1;
    work->response = argument;
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0024E000.smp");
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, WKTA_PACKAGE, 0, 0);
    FTBL.EV_LoadAudio("0024E000", 0);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_FreeAuthorPak(1, "0024");
}
#else
void WktaMain(std::uintptr_t argument) {
    mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(WKTA_RYO)), 0xf002, MotionRegion::LowerBody);
    spmFadeOut();
    HLib::Task *task = HLib::EnqueueTaskWithParameter(WktaOpeningCallback, 4, 0x0b, sizeof(WktaWork), WKTA_EVENT);
    auto *work = static_cast<WktaWork *>(HLib::GetTaskParameter(task));
    SetPlayerControlEnabled(0);
    std::memset(reinterpret_cast<std::byte *>(work) + 8, 0, sizeof(WktaWork) - 8);
    work->self = task;
    work->phase = 1;
    work->response = static_cast<std::int32_t>(argument);
    EV_SetNewSceneIndex();
    (void)EV_LoadCutsceneFromCurrentScene("0024E000.smp");
    (void)EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("WKTA"), 0);
    (void)EV_LoadAudio("0024E000", 0);
    (void)EV_spmBeginSampleExecute();
    (void)EV_FreeAuthorPak(1, "0024");
}
#endif

// @verified - p
void FinishWkta(WktaWork *work) {
    FTBL.camCtrlSetState(0);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.SetPlayerControlEnabled(1);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, WKTA_PACKAGE, 0, 0);
    FTBL.scenFreeEvent(WKTA_EVENT_FILE);
    FTBL.HLib_DestroyTask(work->self);
    FTBL.EV_FreeAuthorPak(0, "0024");
}

#if defined(SHENMUE_EVENT_OVERLAY)
void WktaOpeningCallback(void *data) {
    WktaWork *work = (WktaWork *)data;
    int delay = 0;
    switch (work->phase) {
    case 1: {
        register shen_name character __asm__("r9");
        if (FTBL.ForceLoadNpc(character = WKTA_KKI) == 1) {
            work->savedAnimation = FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(character), 0);
            do {
                FTBL.EV_DisableCharacterDisplay(character);
            } while (0);
            {
                int controllerOffset = offsetof(EventFunctionTable, EV_SetCharaControllerFlags) - 2 * sizeof(void *);
                EventFunctionTable *api = &FTBL;
                __asm__("" : "+r"(api) : "r"(controllerOffset));
                api->EV_SetCharaControllerFlags(character, 2, 0);
                api->EV_SetCharaControllerFlags(character, 3, 0);
            }
            FTBL.CheckWarmStartNpcRoute(character);
            FTBL.UnknownCharaFunc(character);
            FTBL.EV_SetCharacterAlphaEnabled(character, 0);
            FTBL.EV_SetPlayerFlag(12, 955, 0);
            FTBL.EV_SetPlayerFlag(12, 1167, 1);
            work->phase = 2;
        }
        break;
    }
    case 2:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.DebugLogToFileRemoved("WKTA Door Open Start\n");
#endif
        FTBL.GetCharaPosition(WKTA_KKI, -1, &work->originalPosition, 0x40000000);
        EVT_AT_SetCam(100, WKTA_DOOR_BASE, WKTA_DOOR_BASE, 0, 0, delay);
        EVT_AT_SetPos(WKTA_RYO, WKTA_PLAYER_BASE, .08f, 0, 1.76f, delay);
        EVT_AT_SetPos(WKTA_KKI, WKTA_DOOR_BASE, .80949003f, 0, WKTA_DOOR_Z, delay);
        EVT_AT_SetAngY(WKTA_KKI, WKTA_DOOR_BASE, -138.4445f, delay);
        EVT_AT_SetAngY(WKTA_RYO, WKTA_PLAYER_BASE, 0, delay);
        EVT_AT_SetMot(WKTA_RYO, WKTA_PLAYER_MOTION, 0, 1, 0x40000000, delay);
        work->phase = 3;
        break;
    case 3:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.DebugLogToFileRemoved("WKTA Door Open Start2\n");
#endif
        FTBL.EV_EnableCharacterDisplay(WKTA_KKI);
        EVT_AT_SetPoint(WKTA_KKI, WKTA_RYO, 2, 1, 0, 0, 0, 0x20000000);
        FTBL.doorLoopRigidMotion(WKTA_DOOR, 0x1309, 0, 1);
        EVT_AT_SetMot(WKTA_KKI, 0x1304, 0, 1, 0x40000000, 0);
        FTBL.DebugLogToFileRemoved("WKTA MODE = %d\n", work->response);
        if (work->response)
            EVT_AT_SetVoice("0024B002", delay + 60);
        else {
            EVT_AT_SetVoice("0024B001", delay + 100);
            EVT_AT_SetVoice("0024A001", delay + 195);
        }
        FTBL.EV_FREETALK_RESET(WKTA_KKI);
        delay += 232;
        work->phase = 4;
        break;
    case 4:
        EVT_AT_SetMot(WKTA_KKI, 0x1303, 0, 1, 0, 0);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.npcUpdateFlags(WKTA_KKI);
        FTBL.HLib_SetCurrentTaskTo(WktaClosingCallback);
        work->phase = 5;
        break;
    case 5:
        work->phase = 6;
        break;
    case 6:
        work->phase = 8;
        break;
    case 7:
    case 9:
        break;
    case 8:
        EVT_AT_SetMot(WKTA_KKI, work->savedAnimation, 0, 1, 0, 0);
        FinishWkta(work);
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
#else
// @verified - p
void WktaOpeningCallback(void *data) {
    using enum CameraState;
    auto &work = *static_cast<WktaWork *>(data);
    switch (work.phase) {
    case 1:
        if (EV_ForceLoadNpc(WKTA_KKI) == 1) {
            work.savedAnimation = mtwkGetAnimationId(FindMotionWork(ctrlGetScenarioChara(WKTA_KKI)), MotionRegion::LowerBody);
            EV_DisableCharacterDisplay(WKTA_KKI);
            EV_SetCharaControllerFlags(WKTA_KKI, ApplyGravity, NpcCharacterControllerState::Disabled);
            EV_SetCharaControllerFlags(WKTA_KKI, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
            (void)EV_CheckWarmStartNpcRoute(WKTA_KKI);
            (void)EV_npcUnknownFunc(WKTA_KKI);
            EV_SetCharacterAlphaEnabled(WKTA_KKI, false);
            EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 955, 0);
            EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1167, 1);
            work.phase = 2;
        }
        break;
    case 2:
        EV_GetCharaPosition(WKTA_KKI, 0xffffffffU, &work.originalPosition, EventTransformFlags::World);
        EVT_AT_SetCam(100, WKTA_DOOR_BASE, WKTA_DOOR_BASE, 0, 0, 0);
        EVT_AT_SetPos(WKTA_RYO, WKTA_PLAYER_BASE, {0.08f, 0, 1.76f}, 0);
        EVT_AT_SetPos(WKTA_KKI, WKTA_DOOR_BASE, {0.80949003f, 0, -0.3f}, 0);
        EVT_AT_SetAngY(WKTA_KKI, WKTA_DOOR_BASE, -138.4445f, 0);
        EVT_AT_SetAngY(WKTA_RYO, WKTA_PLAYER_BASE, 0, 0);
        (void)EVT_AT_SetMot(WKTA_RYO, 0xf002, 0, 1, 0x40000000U, 0);
        work.phase = 3;
        break;
    case 3:
        EV_EnableCharacterDisplay(WKTA_KKI);
        EVT_AT_SetPoint(WKTA_KKI, WKTA_RYO, 2, 1, 0, 0, 0, 0x20000000U);
        (void)doorLoopRigidMotion(WKTA_DOOR, 0x1309, 0, 1);
        (void)EVT_AT_SetMot(WKTA_KKI, 0x1304, 0, 1, 0x40000000U, 0);
        if (work.response)
            EVT_AT_SetVoice("0024B002", 1, 60); // @text EN: "=@what is it?" | JA: "ふああ…うるせえな…"
        else {
            EVT_AT_SetVoice("0024B001", 1, 100); // @text EN: "What do you want?" | JA: "なんだ、うるせえな！"
            EVT_AT_SetVoice("0024A001", 1, 195); // @text EN: "Excuse me." | JA: "すいません。"
        }
        InitiateCleanupForSceneChara(WKTA_KKI);
        work.phase = 4;
        HLib::SetupTaskDelay(232);
        break;
    case 4:
        (void)EVT_AT_SetMot(WKTA_KKI, 0x1303, 0, 1, 0, 0);
        (void)camCtrlSetState(Init);
        SetPlayerControlEnabled(1);
        (void)EV_npcUpdateFlags(WKTA_KKI);
        HLib::SetCurrentTaskTo(WktaClosingCallback);
        work.phase = 5;
        break;
    case 5:
        work.phase = 6;
        break;
    case 6:
        work.phase = 8;
        break;
    case 8:
        (void)EVT_AT_SetMot(WKTA_KKI, work.savedAnimation, 0, 1, 0, 0);
        FinishWkta(&work);
        break;
    default:
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void WktaClosingCallback(void *data) {
    WktaWork *work = (WktaWork *)data;
    int delay = 0;
    switch (work->phase) {
    case 2:
        work->phase = 3;
        break;
    case 3:
        work->phase = 4;
        break;
    case 4:
        work->phase = 5;
        break;
    case 5:
        if (FTBL.EV_GetPlayerFlag(11, 955) == 1) {
            FTBL.CheckWarmStartNpcRoute(WKTA_KKI);
            FTBL.UnknownCharaFunc(WKTA_KKI);
            FTBL.SetPlayerControlEnabled(0);
            ++delay;
            work->phase = 6;
        }
        break;
    case 6:
        EVT_AT_SetCam(200, WKTA_DOOR_BASE, WKTA_DOOR_BASE, 0, 0, delay);
        EVT_AT_SetPos(WKTA_KKI, WKTA_PLAYER_BASE, -.2281f, 0, .8251f, delay);
        EVT_AT_SetAngY(WKTA_KKI, WKTA_PLAYER_BASE, 172.55679f, delay);
        FTBL.doorPlayRigidMotion(WKTA_DOOR, 0x1308, 0, 1);
        EVT_AT_SetMot(WKTA_KKI, 0x1302, 0, 1, 0x40000000, delay);
        EVT_AT_SetSound(0x831, delay + 55);
        EVT_AT_SetSound(0x263, delay + 102);
        delay += 115;
        EVT_AT_CharaDisp(WKTA_KKI, delay, 1);
        work->phase = 7;
        break;
    case 7:
        FTBL.ProcessAicaCommand(0xaa0, 30);
        work->phase = 8;
        delay += 30;
        break;
    case 8:
        FTBL.EV_EnableCharacterDisplay(WKTA_KKI);
        FTBL.EV_SetCharacterAlphaEnabled(WKTA_KKI, 1);
        FTBL.EV_SetCharaControllerFlags(WKTA_KKI, 1, 1);
        FTBL.npcFree(WKTA_KKI);
        FTBL.npcLockUnlock(WKTA_KKI);
        FTBL.EV_SetPlayerFlag(12, 955, 0);
        FTBL.EV_SetPlayerFlag(12, 1167, 0);
        FinishWkta(work);
        break;
    case 9:
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
#else
// @verified - p
void WktaClosingCallback(void *data) {
    auto &work = *static_cast<WktaWork *>(data);
    switch (work.phase) {
    case 2:
        work.phase = 3;
        break;
    case 3:
        work.phase = 4;
        break;
    case 4:
        work.phase = 5;
        break;
    case 5:
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 955) == 1) {
            (void)EV_CheckWarmStartNpcRoute(WKTA_KKI);
            (void)EV_npcUnknownFunc(WKTA_KKI);
            SetPlayerControlEnabled(0);
            work.phase = 6;
            HLib::SetupTaskDelay(1);
        }
        break;
    case 6: {
        EVT_AT_SetCam(200, WKTA_DOOR_BASE, WKTA_DOOR_BASE, 0, 0, 0);
        EVT_AT_SetPos(WKTA_KKI, WKTA_PLAYER_BASE, {-0.2281f, 0, 0.8251f}, 0);
        EVT_AT_SetAngY(WKTA_KKI, WKTA_PLAYER_BASE, 172.55679f, 0);
        (void)doorPlayRigidMotion(WKTA_DOOR, 0x1308, 0, 1);
        (void)EVT_AT_SetMot(WKTA_KKI, 0x1302, 0, 1, 0x40000000U, 0);
        (void)EVT_AT_SetSound(0x831, 55);
        (void)EVT_AT_SetSound(0x263, 102);
        HLib::Task *task = HLib::EnqueueTaskWithParameter(EVT_AT_ObjectDisp_Callback, 6, 0x0b, sizeof(StepObjectDisplayWork), WKTA_EVENT);
        RegisterEventTask(task);
        *static_cast<StepObjectDisplayWork *>(HLib::GetTaskParameter(task)) = {1, WKTA_KKI, 1, 115.0f};
        work.phase = 7;
        HLib::SetupTaskDelay(115);
        break;
    }
    case 7:
        (void)ProcessAicaCommand(0xaa0, 30);
        work.phase = 8;
        HLib::SetupTaskDelay(30);
        break;
    case 8:
        EV_EnableCharacterDisplay(WKTA_KKI);
        EV_SetCharacterAlphaEnabled(WKTA_KKI, true);
        EV_SetCharaControllerFlags(WKTA_KKI, UpdateHeight, NpcCharacterControllerState::Enabled);
        (void)EV_npcFree(WKTA_KKI);
        (void)EV_npcLockUnlock(WKTA_KKI);
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 955, 0);
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1167, 0);
        FinishWkta(&work);
        break;
    default:
        break;
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
const ScriptAreaDefinition wktaScriptDefinition{.areaId = AREA_WKTA, .field04 = 0, .init = WktaInit, .main = WktaMain};
#undef WKTA_PACKAGE
#undef WKTA_EVENT_FILE
} // namespace shenmue::s2
#endif
