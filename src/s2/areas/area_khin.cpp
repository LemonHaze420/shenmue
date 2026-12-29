#include "s2/areas/area_khin.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/khin_tables.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/face.hpp"
#include "s2/game_runtime.hpp"
#include "s2/help.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#include "s2/search.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"

namespace shenmue::s2 {
std::uint32_t khinSelector;
namespace {
void SelectKhinCallback(void *);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_KHIN_PART == 0
#include "s2/areas/khin_tables.hpp"
void RunKhinEvent(KhinInput *) __attribute__((section(".text.entry")));
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KHIN_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void RunKhinEvent(KhinInput *input) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    register KhinInput *eventInput __asm__("r9") = input;
#endif
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(SelectKhinCallback, 5, 11, sizeof(KhinWork), TASK_EVNT);
    KhinWork *work = (KhinWork *)FTBL.HLib_GetTaskParameter(task);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->task = task;
    work->state = 0;
    khinSelector = eventInput->selector;
    work->caller = FTBL.HLib_GetCurrentTask();
    FTBL.EV_setHoldStatesFlags(0);
    __asm__("" : "+r"(work) : : "r8");
    FTBL.EV_setHoldStatesFlags(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.SetPlayerControlEnabled(0);
    FTBL.HLib_SetupTaskDelay(-1);
    SHENMUE_EVENT_BOUNDARY();
#else
    work->task = task;
    work->state = 0;
    khinSelector = input->selector;
    work->caller = FTBL.HLib_GetCurrentTask();
    FTBL.EV_setHoldStatesFlags(0);
    __asm__("" : "+r"(work) : : "r8");
    FTBL.EV_SetNewSceneIndex();
    FTBL.SetPlayerControlEnabled(0);
    SHENMUE_EVENT_BOUNDARY();
#endif
    {
        register shen_name player __asm__("r8") = KHIN_RYO;
        FTBL.EV_SetCharaControllerFlags(player, 2, 0);
        FTBL.EV_SetCharaControllerFlags(player, 3, 0);
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "KHIN", 0, 0);
    EventDebugRegister(3, KhinPurchaseExitCallback, work, 2000000000);
#else
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "KHIN", 0, 0);
    if (!FTBL.EV_GetPlayerFlag(11, 1014)) {
        FTBL.EV_FreeAuthorPak(1, "0185");
        FTBL.EV_FreeAuthorPak(1, "0112");
    }
    EventDebugRegister(3, KhinPurchaseExitCallback, work, 2000000000);
#endif
}
#else
void RunKhinEvent(std::uintptr_t argument) {
    HLib::Task *task = HLib::EnqueueTaskWithParameter(SelectKhinCallback, 5, 0x0b, sizeof(KhinWork), KHIN_TASK);
    KhinWork *work = static_cast<KhinWork *>(HLib::GetTaskParameter(task));
    work->task = task;
    work->state = 0;
    khinSelector = reinterpret_cast<const KhinInput *>(argument)->selector;
    work->caller = HLib::GetCurrentTask();
    EV_setHoldStatesFlags(0);
    EV_SetNewSceneIndex();
    SetPlayerControlEnabled(0);
    EV_SetCharaControllerFlags(KHIN_RYO, ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(KHIN_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("KHIN"), 0);
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014)) {
        EV_FreeAuthorPak(1, "0185");
        EV_FreeAuthorPak(1, "0112");
    }
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KHIN_PART == 0
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void SelectKhinCallback(void *data) {
    FTBL.DebugLogToFileRemoved("----- START KHIN PA mode [%d] -----\n", khinSelector);
    switch (khinSelector) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        FTBL.EV_NPC_NewLoadSw_0(0);
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        EventDebugCheck(3, 4);
        FTBL.HLib_SetCurrentTaskTo(KhinPurchaseCallback);
        break;
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.HLib_SetCurrentTaskTo(KhinSlotCallback);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_KHIN.c", 301);
        break;
#else
        FTBL.EV_EventSetUpHelpIcon_0(26, 0);
        FTBL.HLib_SetCurrentTaskTo(KhinSlotCallback);
        break;
    case 38:
        FTBL.HLib_SetCurrentTaskTo(KhinReturnToMenuCallback);
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_EU)
        FTBL.EventAssertNullsub("./src/et_KHIN.c", 355);
#else
        FTBL.EventAssertNullsub("./src/et_KHIN.c", 353);
#endif
        break;
#endif
    }
}
#else
void SelectKhinCallback(void *) {
    if (khinSelector <= 22) {
        if (khinSelector <= 5)
            EV_NPC_NewLoadSw(0);
        HLib::SetCurrentTaskTo(KhinPurchaseCallback);
    } else if (khinSelector == 38)
        HLib::SetCurrentTaskTo(KhinReturnToMenuCallback);
    else if (khinSelector <= 41) {
        EV_EventSetUpHelpIcon_0(26, 0);
        HLib::SetCurrentTaskTo(KhinSlotCallback);
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_KHIN_PART == 0
#include "s2/areas/khin_purchase.cpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void InitializeKhinEvent() {
    khinSelector = 0;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KHIN_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void KhinSlotCallback(void *data) {
    KhinWork *work = (KhinWork *)data;
    float reflector[4] = {1, .3f, .3f, .3f};
    int frames = 0;
    int (*callback)(KhinWork *);
    switch (work->state) {
    case 0:
        work->row = &khinCharacters[khinSelector];
        FTBL.CheckWarmStartNpcRoute(work->row->character);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KHIN_RYO), 0xf003, 0);
        work->state = 1;
        break;
    case 1:
        if (FTBL.ForceLoadNpc(work->row->character)) {
            FTBL.srchReset();
            FTBL.SetScenarioReflectorBoardValues(KHIN_RYO, reflector);
            FTBL.SetRefBoardParamsForCharaById(KHIN_RYO, 1);
            FTBL.SetScenarioReflectorBoardValues(work->row->character, reflector);
            FTBL.SetRefBoardParamsForCharaById(work->row->character, 1);
            FTBL.SetRefBoardParamsForCharaById(KHIN_RYO, 1);
            FTBL.SetRefBoardParamsForCharaById(work->row->character, 1);
            FTBL.EV_SetCharacterAlphaEnabled(KHIN_RYO, 0);
            FTBL.EV_SetCharacterAlphaEnabled(work->row->character, 0);
            FTBL.EV_SetCharaControllerFlags(work->row->character, 2, 0);
            FTBL.EV_SetCharaControllerFlags(work->row->character, 3, 0);
            work->state = 2;
        }
        break;
    case 2:
        switch (khinSelector) {
        case 24:
            callback = KhinXhgWithdrawal;
            break;
        case 23:
            callback = KhinXhgDeposit;
            break;
        case 25:
            callback = KhinXhgLeave;
            break;
        case 26:
            callback = KhinXhgCancel;
            break;
        case 29:
            callback = KhinGstWithdrawal;
            break;
        case 28:
            callback = KhinGstDeposit;
            break;
        case 30:
            callback = KhinGstLeave;
            break;
        case 31:
            callback = KhinGstCancel;
            break;
        case 34:
            callback = KhinAgnWithdrawal;
            break;
        case 33:
            callback = KhinAgnDeposit;
            break;
        case 35:
            callback = KhinAgnLeave;
            break;
        case 36:
            callback = KhinAgnCancel;
            break;
        case 27:
        case 32:
        case 37:
            callback = KhinTokensGreeting;
            break;
        default:
            goto UpdateSelector;
        }
        frames = callback(work);
    UpdateSelector:
        if (khinSelector == 27) {
            if (FTBL.EV_GetPlayerFlag(11, 1809))
                khinSelector = 23;
            else
                khinSelector = 25;
        } else if (khinSelector == 32) {
            if (FTBL.EV_GetPlayerFlag(11, 1809))
                khinSelector = 28;
            else
                khinSelector = 30;
        } else if (khinSelector == 37) {
            if (FTBL.EV_GetPlayerFlag(11, 1809))
                khinSelector = 33;
            else
                khinSelector = 35;
        } else
            goto FinishSelector;
        work->row = &khinCharacters[khinSelector];
        break;
    FinishSelector:
        work->state = 3;
        break;
    case 3:
        FTBL.HLib_SetCurrentTaskTo(KhinSlotExitCallback);
        break;
    }
    if (frames)
        FTBL.HLib_SetupTaskDelay(frames);
}
#else
void KhinSlotCallback(void *data) {
    KhinWork &work = *static_cast<KhinWork *>(data);
    switch (work.state) {
    case 0:
        work.row = &khinCharacters[khinSelector];
        EV_CheckWarmStartNpcRoute(work.row->character);
        mtwkRequestMotion(scenFindMotionwork(KHIN_RYO), 0xf003, MotionRegion::LowerBody);
        work.state = 1;
        break;
    case 1:
        if (!EV_ForceLoadNpc(work.row->character))
            break;
        srchReset();
        SetScenarioReflectorBoardValues(KHIN_RYO, &khinReflector);
        EV_SetRefBoardParamsFor(KHIN_RYO, 1);
        SetScenarioReflectorBoardValues(work.row->character, &khinReflector);
        EV_SetRefBoardParamsFor(work.row->character, 1);
        EV_SetRefBoardParamsFor(KHIN_RYO, 1);
        EV_SetRefBoardParamsFor(work.row->character, 1);
        EV_SetCharacterAlphaEnabled(KHIN_RYO, false);
        EV_SetCharacterAlphaEnabled(work.row->character, false);
        EV_SetCharaControllerFlags(work.row->character, ApplyGravity, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(work.row->character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
        work.state = 2;
        break;
    case 2: {
        std::int32_t delay = 0;
        switch (khinSelector) {
        case 23:
            delay = KhinXhgDeposit(work);
            break;
        case 24:
            delay = KhinXhgWithdrawal(work);
            break;
        case 25:
            delay = KhinXhgLeave(work);
            break;
        case 26:
            delay = KhinXhgCancel(work);
            break;
        case 27:
        case 32:
        case 37:
            delay = KhinTokensGreeting(work);
            break;
        case 28:
            delay = KhinGstDeposit(work);
            work.nextSelector = 40;
            break;
        case 29:
            delay = KhinGstWithdrawal(work);
            break;
        case 30:
            delay = KhinGstLeave(work);
            break;
        case 31:
            delay = KhinGstCancel(work);
            break;
        case 33:
            delay = KhinAgnDeposit(work);
            break;
        case 34:
            delay = KhinAgnWithdrawal(work);
            break;
        case 35:
            delay = KhinAgnLeave(work);
            break;
        case 36:
            delay = KhinAgnCancel(work);
            break;
        case 39:
            delay = KhinXhgAward(work);
            break;
        case 40:
            delay = KhinGstAward(work);
            break;
        case 41:
            delay = KhinAgnAward(work);
            break;
        default:
            break;
        }
        switch (khinSelector) {
        case 23:
            work.remaining = delay;
            work.nextSelector = 39;
            work.state = 3;
            return;
        case 28:
            work.remaining = delay;
            work.nextSelector = 40;
            work.state = 3;
            return;
        case 33:
            work.remaining = delay;
            work.nextSelector = 41;
            work.state = 3;
            return;
        case 27:
        case 32:
        case 37:
            khinSelector -= EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1809) ? 4 : 2;
            work.row = &khinCharacters[khinSelector];
            break;
        default:
            work.state = 4;
            break;
        }
        if (delay)
            HLib::SetupTaskDelay(delay);
        break;
    }
    case 3: {
        if (authGetFinished()) {
            EV_CleanupMapControlTask();
            work.remaining = 0;
        }
        const std::int32_t previous = work.remaining--;
        if (previous <= 0) {
            khinSelector = work.nextSelector;
            work.state = 2;
        }
        break;
    }
    case 4:
        HLib::SetCurrentTaskTo(KhinSlotExitCallback);
        break;
    default:
        break;
    }
}
#endif
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_KHIN_PART == 1
#include "s2/areas/khin_withdrawal.cpp"
#include "s2/areas/khin_tokens.cpp"
#define SHENMUE_KHIN_DISPLAY_TOKENS 1
#include "s2/areas/khin_withdrawal.cpp"
#undef SHENMUE_KHIN_DISPLAY_TOKENS
#include "s2/areas/khin_medals.cpp"
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KHIN_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KhinPurchaseExitCallback(void *data) {
    KhinWork *work = (KhinWork *)data;
    if (g_currentMap == KHIN_QJBT)
        FTBL.EV_SetPlayerFlag(12, 1233, 1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    switch (khinSelector) {
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 12:
    case 13:
    case 14:
    case 16:
    case 17:
    case 18:
    case 20:
    case 21:
    case 22:
        EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, 0, 0, 0, 0);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, -50, 0);
        break;
    case 0:
        EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, -.15f, 0, 0, 0);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, -50, 0);
        break;
    case 3:
    case 4:
        EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, -.15f, 0, 0, 0);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, -60, 0);
        break;
    case 11:
    case 15:
    case 19:
        EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, 0, 0, 0, 0);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, -20, 0);
        break;
    }
#endif
    FTBL.EV_setHoldStatesFlags(1);
    FTBL.EV_setHoldStatesFlags(1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetFaceLooks(KHIN_RYO, 0, 10, 1, 0);
#endif
    EVT_AT_SetFaceLooks(work->row->character, 0, 10, 1, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetPoint(KHIN_RYO, 0, 0, 1, 0, 0, 0, 0x50000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KHIN_RYO), 0, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(work->row->character), 0, 0);
#endif
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(KHIN_RYO));
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(work->row->character));
    FTBL.EV_SetCharacterAlphaEnabled(KHIN_RYO, 1);
    FTBL.EV_SetCharacterAlphaEnabled(work->row->character, 1);
    EVT_AT_CharaDisp(KHIN_RYO, 0, 0);
    FTBL.AT_SetLocalBaseChara(KHIN_HAND, KHIN_INVALID);
    FTBL.SetRefBoardParamsForCharaById(KHIN_RYO, 0);
    FTBL.SetRefBoardParamsForCharaById(KHIN_HAND, 0);
    FTBL.SetRefBoardParamsForCharaById(work->row->character, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KHIN_RYO), 0, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(work->row->character), 0, 0);
#endif
    FTBL.npcFree(work->row->character);
    FTBL.npcLockUnlock(work->row->character);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    EVT_AT_MenCtrl(8, 255, 0, 0, 0, 0, 0, 0, 0, 0);
    EventDebugUnregister(3);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetRefBoardParamsForCharaById(KHIN_RYO, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KHIN_RYO), 0, 0);
    do {
        FTBL.EV_SetCharaControllerFlags(KHIN_RYO, 2, 1);
        FTBL.EV_SetCharaControllerFlags(KHIN_RYO, 3, 1);
    } while (0);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.EV_FreeAuthorPak(0, "0185");
#else
    FTBL.SetRefBoardParamsForCharaById(KHIN_RYO, 0);
    do {
        FTBL.EV_SetCharaControllerFlags(KHIN_RYO, 2, 1);
        FTBL.EV_SetCharaControllerFlags(KHIN_RYO, 3, 1);
    } while (0);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.EV_FreeAuthorPak(0, "0185");
    FTBL.EV_FreeAuthorPak(0, "0112");
#endif
    FTBL.EVS_LoopCamera(0, 0, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.HLib_ResolveDeferredCallback(FTBL.HLib_GetCurrentParentTask());
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "KHIN", 0, 0);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
}
#else
void KhinPurchaseExitCallback(void *data) {
    using enum CameraState;
    KhinWork &work = *static_cast<KhinWork *>(data);
    if (g_currentMap.name == KHIN_QJBT.name)
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1233, 1);
    switch (khinSelector) {
    case 0:
    case 3:
    case 4:
        EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, {-.15f, 0, 0}, 0);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, khinSelector == 0 ? -50.0f : -60.0f, 0);
        break;
    case 11:
    case 15:
    case 19:
        EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, {0, 0, 0}, 0);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, -20.0f, 0);
        break;
    default:
        if (khinSelector <= 22) {
            EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, {0, 0, 0}, 0);
            EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, -50.0f, 0);
        }
        break;
    }
    EV_setHoldStatesFlags(1);
    EV_setHoldStatesFlags(1);
    SetHighModelAndFaceFlagsForChara(ctrlGetScenarioChara(work.row->character), Normal, 10, 1);
    EVT_AT_SetPoint(KHIN_RYO, KHIN_NONE, 0, 1, 0, 0, 0, 0x50000000U);
    mtwkUpdateWithPosition(scenFindMotionwork(KHIN_RYO), nullptr, 0);
    mtwkUpdateWithPosition(scenFindMotionwork(work.row->character), nullptr, 0);
    (void)FindMotionWork(ctrlGetScenarioChara(KHIN_RYO));
    (void)FindMotionWork(ctrlGetScenarioChara(work.row->character));
    EV_SetCharacterAlphaEnabled(KHIN_RYO, true);
    EV_SetCharacterAlphaEnabled(work.row->character, true);
    EV_EnableCharacterDisplay(KHIN_RYO);
    AT_SetLocalBaseChara(KHIN_HAND, KHIN_INVALID);
    EV_SetRefBoardParamsFor(KHIN_RYO, 0);
    EV_SetRefBoardParamsFor(KHIN_HAND, 0);
    EV_SetRefBoardParamsFor(work.row->character, 0);
    EV_npcFree(work.row->character);
    EV_npcLockUnlock(work.row->character);
    sbtLoadProgram();
    EVT_AT_MenCtrl({.frames = 8, .startAlpha = 255});
    EV_SetRefBoardParamsFor(KHIN_RYO, 0);
    EV_SetCharaControllerFlags(KHIN_RYO, ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(KHIN_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_NPC_NewLoadSw(1);
    EV_FreeAuthorPak(0, "0185");
    EV_FreeAuthorPak(0, "0112");
    EVS_LoopCamera(0, KHIN_NONE, KHIN_NONE);
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    SetPlayerControlEnabled(1);
    HLib::ResolveDeferredCallback(HLib::GetCurrentParentTask());
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("KHIN"), 0);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work.task);
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KHIN_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void KhinSlotExitCallback(void *data) {
    KhinWork *work = (KhinWork *)data;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {
        shen_name player = KHIN_RYO;
#else
    {
        register shen_name player __asm__("r9") = KHIN_RYO;
#endif
        EVT_AT_CharaDisp(player, 0, 0);
        FTBL.EV_SetCharaControllerFlags(player, 2, 1);
        FTBL.EV_SetCharaControllerFlags(player, 3, 1);
        FTBL.SetRefBoardParamsForCharaById(player, 0);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(player), 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetPoint(player, 0, 0, 1, 0, 0, 0, 0x50000000);
#endif
        FTBL.EV_SetCharacterAlphaEnabled(player, 1);
        FTBL.EV_SetCharacterAlphaEnabled(work->row->character, 1);
    }
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_SetCharaControllerFlags(work->row->character, 2, 1);
    FTBL.EV_SetCharaControllerFlags(work->row->character, 3, 1);
    FTBL.SetRefBoardParamsForCharaById(work->row->character, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(work->row->character), 0, 0);
    FTBL.npcFree(work->row->character);
    FTBL.npcLockUnlock(work->row->character);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    EventDebugUnregister(3);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.EV_FreeAuthorPak(0, "0185");
    FTBL.EVS_LoopCamera(0, 0, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {
        unsigned int controlOffset = (unsigned int)&((EventFunctionTable *)0)->SetPlayerControlEnabled;
        (*(void (**)(int))((char *)&FTBL + controlOffset))(1);
    }
    FTBL.HLib_ResolveDeferredCallback(work->caller);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "KHIN", 0, 0);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
#endif
    switch (khinSelector) {
    case 23:
        EVT_AT_MenCtrl(8, 255, 0, 0, 0, 0, 0, 0, 0, 0);
    case 25:
        FTBL.EV_setHoldStatesFlags(1);
        FTBL.EV_scenQueueLoad(g_actNumber, KHIN_WE00, 79);
        break;
    case 28:
        EVT_AT_MenCtrl(8, 255, 0, 0, 0, 0, 0, 0, 0, 0);
    case 30:
        FTBL.EV_setHoldStatesFlags(1);
        EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, 204.2f, 103.95f, 90.34f, 0);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 30, 0);
        EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x40000000, 0);
        FTBL.EVS_LoopCamera(0, 0, 0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        break;
    case 33:
        EVT_AT_MenCtrl(8, 255, 0, 0, 0, 0, 0, 0, 0, 0);
    case 35:
        FTBL.EV_setHoldStatesFlags(1);
        FTBL.EV_scenQueueLoad(g_actNumber, KHIN_QAW1, 99);
        break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 24:
    case 26:
    case 29:
    case 31:
    case 34:
    case 36:
        FTBL.SetScreenFilmFade(8, 255, 0, 0, 0, 0, 0, 0, 0);
        break;
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 24:
    case 26:
    case 29:
    case 31:
    case 34:
        EVT_AT_MenCtrl(8, 255, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
#endif
    }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetPlayerControlEnabled(1);
    FTBL.HLib_ResolveDeferredCallback(work->caller);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "KHIN", 0, 0);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    FTBL.DebugLogToFileRemoved("KHIN_PA_END\n");
#endif
}
#else
void KhinSlotExitCallback(void *data) {
    using enum CameraState;
    KhinWork &work = *static_cast<KhinWork *>(data);
    EV_EnableCharacterDisplay(KHIN_RYO);
    EV_SetCharaControllerFlags(KHIN_RYO, ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(KHIN_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetRefBoardParamsFor(KHIN_RYO, 0);
    mtwkUpdateWithPosition(scenFindMotionwork(KHIN_RYO), nullptr, 0);
    EVT_AT_SetPoint(KHIN_RYO, KHIN_NONE, 0, 1, 0, 0, 0, 0x50000000U);
    EV_SetCharacterAlphaEnabled(KHIN_RYO, true);
    EV_SetCharacterAlphaEnabled(work.row->character, true);
    EV_SetCharaControllerFlags(work.row->character, ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(work.row->character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetRefBoardParamsFor(work.row->character, 0);
    mtwkUpdateWithPosition(scenFindMotionwork(work.row->character), nullptr, 0);
    EV_npcFree(work.row->character);
    EV_npcLockUnlock(work.row->character);
    sbtLoadProgram();
    EV_NPC_NewLoadSw(1);
    EV_FreeAuthorPak(0, "0185");
    EVS_LoopCamera(0, KHIN_NONE, KHIN_NONE);
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    switch (khinSelector) {
    case 23:
    case 39:
        EVT_AT_MenCtrl({.frames = 8, .startAlpha = 255});
        [[fallthrough]];
    case 25:
        EV_setHoldStatesFlags(1);
        EV_scenQueueLoad(g_actNumber, KHIN_WE00, 79);
        break;
    case 24:
    case 26:
    case 29:
    case 31:
    case 34:
    case 36:
        SetScreenFilmFade(8, 255, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 28:
    case 40:
        EVT_AT_MenCtrl({.frames = 8, .startAlpha = 255});
        [[fallthrough]];
    case 30:
        EV_setHoldStatesFlags(1);
        EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, {204.2f, 103.95f, 90.34f}, 0);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 30, 0);
        EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x40000000U, 0);
        EVS_LoopCamera(0, KHIN_NONE, KHIN_NONE);
        camCtrlSetFovTransitionTo(true);
        camCtrlSetState(Init);
        break;
    case 33:
    case 41:
        EVT_AT_MenCtrl({.frames = 8, .startAlpha = 255});
        [[fallthrough]];
    case 35:
        EV_setHoldStatesFlags(1);
        EV_scenQueueLoad(g_actNumber, KHIN_QAW1, 99);
        break;
    default:
        break;
    }
    SetPlayerControlEnabled(1);
    HLib::ResolveDeferredCallback(work.caller);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("KHIN"), 0);
    HLib::EV_HLKillOtherHierarchyTask(work.task);
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KHIN_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void KhinReturnToMenuCallback(void *data) {
    KhinWork *work = (KhinWork *)data;
    int frames = 0, leave = 0;
    short choices[4];
    switch (work->state) {
    case 0:
        EVT_AT_SetCam(5000, KHIN_INVALID, KHIN_INVALID, 0, 0, 0);
        EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x80000000, 0);
#if defined(SHENMUE_TARGET_S2_DC_EU)
        switch (FTBL.GetGameLanguage()) {
        case GAME_LANGUAGE_GERMAN:
            FTBL.dbgPrintEventMessage("Zur\245\305ck zum Men\245\305?");
            break;
        case GAME_LANGUAGE_FRENCH:
            FTBL.dbgPrintEventMessage("Retourner au menu?");
            break;
        case GAME_LANGUAGE_SPANISH:
            FTBL.dbgPrintEventMessage("\245\256Quieres volver a men\245\340?");
            break;
        default:
            FTBL.dbgPrintEventMessage("Return to menu?");
            break;
        }
#else
        FTBL.dbgPrintEventMessage("メニューに戻りますか？");
#endif
        choices[0] = -1;
        choices[3] = -1;
        choices[1] = 82;
        choices[2] = 83;
        FTBL.SetupControlSpeakAndUI(choices, 200, 0, 2);
        work->state = 1;
        break;
    case 1:
        if (FTBL.GetShouldRenderIcons(2))
            break;
        if (FTBL.shenGetCtrlSpeakIconFlag() == 82) {
            EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 0);
            work->state = 3;
            frames = 16;
        } else {
            EVT_AT_SetMot(KHIN_RYO, 0xf024, 0, 1, 0x80000000, 0);
            EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, 0, 0, 0, 40);
            EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 180, 40);
            EVT_AT_SetMot(KHIN_RYO, 0xf005, 0, 1, 0x40000000, 40);
            frames = 70;
            work->state = 2;
        }
        break;
    case 3:
        leave = 1;
    case 2:
        FTBL.ctrlStopSubtitles();
        FTBL.DebugLogToFileRemoved(">>>>>>>>> Free Eyes <<<<<<<<<<\n");
        EVT_AT_SetPoint(KHIN_RYO, 0, 0, 3, 0, 0, 0, 0x50000000);
        FTBL.LoadCutsceneAndSoundProgramForArea();
        EventDebugUnregister(3);
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.HLib_ResolveDeferredCallback(FTBL.HLib_GetCurrentParentTask());
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "KHIN", 0, 0);
        FTBL.EV_HLKillOtherHierarchyTask(work->task);
        if (leave)
            FTBL.EV_scenQueueLoad(g_actNumber, KHIN_OMAK, 1);
        break;
    }
    if (frames)
        FTBL.HLib_SetupTaskDelay(frames);
}
#endif
#else
void KhinReturnToMenuCallback(void *data) {
    using enum CameraState;
    KhinWork &work = *static_cast<KhinWork *>(data);
    if (work.state == 0) {
        EVT_AT_SetCam(5000, KHIN_INVALID, KHIN_INVALID, 0, 0, 0);
        camCtrlDisableFilmBars();
        EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x80000000U, 0);
        dbgPrintEventMessage(GetLocalizedSceneText("UISMRETMENU").data()); // @text EN: "Return to menu?" | JA: "メニューに戻りますか？"
        std::int16_t choices[]{-1, 82, 83, -1};
        SetupControlSpeakAndUI(choices, 200, 0, 2);
        work.state = 1;
    } else if (work.state == 1) {
        if (GetShouldRenderIcons(RenderIconSlot::ActionSelector))
            return;
        if (shenGetCtrlSpeakIconFlag() == 82) {
            EVT_AT_MenCtrl({.frames = 16, .targetAlpha = 255});
            work.state = 3;
            HLib::SetupTaskDelay(16);
        } else {
            EVT_AT_SetMot(KHIN_RYO, 0xf024, 0, 1, 0x80000000U, 0);
            EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, {0, 0, 0}, 40);
            EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 180, 40);
            EVT_AT_SetMot(KHIN_RYO, 0xf005, 0, 1, 0x40000000U, 40);
            work.state = 2;
            HLib::SetupTaskDelay(70);
        }
    } else if (work.state == 2 || work.state == 3) {
        const bool leave = work.state == 3;
        ctrlStopSubtitles();
        EVT_AT_SetPoint(KHIN_RYO, KHIN_NONE, 0, 3, 0, 0, 0, 0x50000000U);
        sbtLoadProgram();
        if (!leave) {
            EV_SetCharaControllerFlags(KHIN_RYO, ApplyGravity, NpcCharacterControllerState::Enabled);
            EV_SetCharaControllerFlags(KHIN_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
        }
        EV_NPC_NewLoadSw(1);
        camCtrlSetState(Init);
        SetPlayerControlEnabled(1);
        HLib::ResolveDeferredCallback(HLib::GetCurrentParentTask());
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("KHIN"), 0);
        EV_CleanupMapControlTask();
        HLib::EV_HLKillOtherHierarchyTask(work.task);
        if (leave)
            EV_scenQueueLoad(g_actNumber, KHIN_OMAK, 1);
    }
}
#endif
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_KHIN_PART == 0 && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void KhinQueueMessage(void *data) {
    const char *message = (const char *)data;
    HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(KhinEndMessageCallback, 4, 11, TASK_EVNT);
    FTBL.dbgPrintEventMessage(message);
    FTBL.HLib_SetupTimedTask(task, 39);
}
void KhinEndMessageCallback(void *data) {
    FTBL.ctrlStopSubtitles();
    FTBL.HLib_DestroyCurrentTask();
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2
#endif
