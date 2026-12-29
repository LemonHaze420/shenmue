#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#include "s2/author.hpp"
#include "s2/battle_qte.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/debug.hpp"
#include "s2/door.hpp"
#include "s2/elevator.hpp"
#include "s2/event_movement.hpp"
#include "s2/event_runtime.hpp"
#include "s2/face.hpp"
#include "s2/fight.hpp"
#include "s2/flag.hpp"
#include "s2/game_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/map_control.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
namespace shenmue::s2::areas {
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_CHASE_CLEANUP)
static __inline__ int YcpaEveningDestination(void) {
    if (FTBL.EV_GetShenmueFlag(1021))
        return 0;
    if (FTBL.EV_GetShenmueFlag(1022))
        return 1;
    return 2;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t EveningDestination() {
    if (EV_GetShenmueFlag(0x3fd))
        return 0;
    return 2 - (EV_GetShenmueFlag(0x3fe) != 0);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void QueueEveningArea(bool rewindMorning) {
    constexpr shen_name areas[]{SHEN_NAME(QA11), SHEN_NAME(Q100), SHEN_NAME(QE01)};
    constexpr std::int32_t times[]{19, 0, 19, 30, 20, 0};
    const std::int32_t destination = EveningDestination();
    DateTime time;
    shenGetCurrentDateTime(time);
    if (rewindMorning && time.hour < 8)
        --time.day;
    time.hour = static_cast<std::int8_t>(times[destination * 2]);
    time.minute = static_cast<std::int8_t>(times[destination * 2 + 1]);
    SetCurrentDateTimeTo(time);
    EV_scenQueueLoad(g_actNumber, areas[destination], 0);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void RestorePlayer(shen_name parent, const Vector3 &position, float yaw) {
    EVT_AT_SetPos(YCPA_RYO, parent, position, 0);
    EVT_AT_SetAngY(YCPA_RYO, parent, yaw, 0);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void CommitChaseOutcome() {
    std::int32_t flag = -1;
    switch (ycpaEvent) {
    case 3:
        SetCurrentElevatorFloor(SHEN_NAME(R598), 1);
        SetElevatorIndicatorFlag(SHEN_NAME(R598), 1, 0);
        doorLoopRigidMotion(SHEN_NAME(R598), 0xf0cf, 0, 100);
        flag = 1;
        break;
    case 4:
        flag = 2;
        break;
    case 6:
        flag = 4;
        break;
    case 7:
    case 8:
        flag = 5;
        break;
    case 11:
        SetCurrentElevatorFloor(SHEN_NAME(R594), 4);
        SetElevatorIndicatorFlag(SHEN_NAME(R594), 0, 0);
        doorLoopRigidMotion(SHEN_NAME(R594), 0xf0cf, 0, 100);
        flag = 8;
        break;
    case 13:
        flag = 9;
        break;
    case 14:
        flag = 10;
        break;
    case 100:
        flag = 39;
        break;
    case 101:
        flag = 40;
        break;
    case 102:
        flag = 41;
        break;
    case 103:
        flag = 42;
        break;
    case 104:
        flag = 43;
        break;
    case 105:
        flag = 44;
        break;
    case 106:
        flag = 45;
        break;
    default:
        break;
    }
    if (flag >= 0)
        SetAuthorStateFlag(flag, 1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void YcpaStopChaseCallback(void *) {
    CommitChaseOutcome();
    HLib::SetupTaskDelay(30);
    HLib::SetCurrentTaskTo(YcpaEndChaseCallback);
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_CHASE_CLEANUP)
void YcpaEndChaseCallback(void *data) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    DateTime dateTime;
#endif
    YcpaWork *work = data;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int timeLimit = 5;
#endif
    EVT_MV_CancelAllMoveMain();
#if !defined(YCPA_GAMEJAM_SUB)
    FTBL.EV_authSceneCtrl(-7);
    FTBL.EV_authSceneCtrl(-10);
#endif
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(YCPA_RYO), 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.DoesScenarioCharacterExist(YCPA_REN))
        FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(YCPA_REN));
    if (FTBL.DoesScenarioCharacterExist(YCPA_YUA))
        FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(YCPA_YUA));
    FTBL.qteBattleUtil(5, 0, 0, 0, 0);
#endif
    ET_AT_KillWork(work->characters);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    do {
#endif
        FTBL.SetScenarioCharacterKillMode(YCPA_BASE, 1);
        FTBL.SetScenarioCharacterKillMode(YCPA_RYOB, 1);
        FTBL.SetScenarioCharacterKillMode(YCPA_YUAB, 1);
        FTBL.SetScenarioCharacterKillMode(YCPA_RENB, 1);
        FTBL.SetScenarioCharacterKillMode(SHEN_NAME4('D', 'U', 'M', '_'), 1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    } while (0);
#endif
    EventDebugUnregister(3);
    FTBL.scenFreeEvent("YCPA.EV3");
    FTBL.EV_FreeAuthorPak(0, "0235");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "YCPA", 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if !defined(YCPA_GAMEJAM_SUB)
    FTBL.npcSetCycleTimeLimitExpiry(SHEN_NAME4('c', 'y', 'l', 'f'), 20);
    FTBL.EV_SetPlayerFlag(12, 1900, 0);
    if (g_currentMap == SHEN_NAME4('Q', '1', '0', '0')) {
        FTBL.EV_SetPlayerFlag(12, 1233, 1);
        FTBL.SetFightModeFlags(0x80);
    }
    if ((unsigned int)(ycpaSavedEvent - 13) < 2) {
        shen_name areas[3] = {SHEN_NAME4('Q', 'A', '1', '1'), SHEN_NAME4('Q', '1', '0', '0'), SHEN_NAME4('Q', 'E', '0', '1')};
        int times[6] = {19, 0, 19, 30, 20, 0};
        int destination;
        FTBL.SetPlayerControlEnabled(0);
        FTBL.EV_stepSetFlags(680, 0);
        destination = YcpaEveningDestination();
        FTBL.GetCurrentDateTime(&dateTime);
        dateTime.hour = times[destination * 2];
        dateTime.minute = times[destination * 2 + 1];
        FTBL.Shenmue_SetCurrentDateTimeTo(&dateTime);
        FTBL.EV_scenQueueLoad(g_actNumber, areas[destination], 0);
        return;
    }
#endif
#else
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "YCPAMAIN", 0, 0);
    switch (ycpaSavedEvent) {
    case 9:
        timeLimit = 11;
        break;
    case 3:
    case 4:
    case 11:
        timeLimit = 15;
        break;
    case 6:
    case 100:
        timeLimit = 10;
        break;
    case 101:
        timeLimit = 17;
        break;
    case 103:
        timeLimit = 12;
        break;
    case 7:
    case 8:
    case 105:
        timeLimit = 5;
        break;
    case 102:
    case 104:
    case 106:
    default:
        timeLimit = 20;
        break;
    }
    FTBL.npcSetCycleTimeLimitExpiry(SHEN_NAME4('c', 'y', 'l', 'f'), (short)timeLimit);
    FTBL.DebugLogToFileRemoved("=========================\n");
    FTBL.DebugLogToFileRemoved("    SetTimeLimit %d\n", timeLimit);
    FTBL.DebugLogToFileRemoved("=========================\n");
    FTBL.EV_SetPlayerFlag(12, 1900, 0);
    FTBL.EV_SetPlayerFlag(12, 2068, 0);
    if (g_currentMap == SHEN_NAME4('Q', '1', '0', '0')) {
        FTBL.EV_SetPlayerFlag(12, 1233, 1);
        FTBL.SetFightModeFlags(128);
    }
    if (ycpaSavedEvent == 106)
        FTBL.EV_stepSetFlags(0x3d0, 0);
    if (ycpaSavedEvent == 13 || ycpaSavedEvent == 14) {
        DateTime dateTime;
        shen_name areas[3] = {SHEN_NAME4('Q', 'A', '1', '1'), SHEN_NAME4('Q', '1', '0', '0'), SHEN_NAME4('Q', 'E', '0', '1')};
        int times[6] = {19, 0, 19, 30, 20, 0};
        int destination;
        FTBL.SetPlayerControlEnabled(0);
        FTBL.EV_stepSetFlags(0x2a8, 0);
        if (FTBL.EV_GetShenmueFlag(0x3fd))
            destination = 0;
        else if (FTBL.EV_GetShenmueFlag(0x3fe))
            destination = 1;
        else
            destination = 2;
        FTBL.GetCurrentDateTime(&dateTime);
        if (dateTime.hour < 8)
            --dateTime.day;
        dateTime.hour = times[destination * 2];
        dateTime.minute = times[destination * 2 + 1];
        FTBL.Shenmue_SetCurrentDateTimeTo(&dateTime);
        FTBL.EV_scenQueueLoad(g_actNumber, areas[destination], 0);
        goto done;
    }
#endif
    if (ycpaSavedEvent == 4 && work->finished) {
        FTBL.SetPlayerControlEnabled(0);
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('Q', '1', '0', '0'), 8);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return;
#else
        goto done;
#endif
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if !defined(YCPA_GAMEJAM_SUB)
    if (ycpaSavedEvent == 9 && work->finished) {
        EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 293, 100, 76.6f, 0);
        EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 180, 0);
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.EV_NPC_NewLoadSw_0(1);
        if (g_currentMap == SHEN_NAME4('Q', '1', '0', '0'))
            return;
        if (FTBL.EV_GetScreenFilmIsNotShowing())
            return;
        FTBL.SetScreenFilmFade(60, 255, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
#endif
#else

    if (ycpaSavedEvent == 9 && work->finished) {
        EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 293, 100, 76.6f, 0);
        EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 180, 0);
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.EV_NPC_NewLoadSw_0(1);
        if (g_currentMap == SHEN_NAME4('Q', '1', '0', '0') || FTBL.EV_GetScreenFilmIsNotShowing())
            goto done;
        FTBL.SetScreenFilmFade(60, 255, 0, 0, 0, 0, 0, 0, 0);
        goto done;
    }

#endif
    switch (ycpaSavedEvent) {
    case 3:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(YCPA_GAMEJAM_SUB)
        do {
            EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 255.7f, 121.6f, 204.2f, 0);
            EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 270, 0);
        } while (0);
#else
        do {
            EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 269.1f, 121.6f, 203.5f, 0);
            EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 270, 0);
        } while (0);
#endif
#else
        EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 269.1f, 121.6f, 203.5f, 0);
        EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 270, 0);
#endif
        break;
    case 4:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        do {
#endif
            EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 177.9f, 100, 135.8f, 0);
            EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 67.5f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        } while (0);
#endif
        break;
    case 6:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(YCPA_GAMEJAM_SUB)
        do {
            EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 193.5f, 100, 99.9f, 0);
            EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 0, 0);
        } while (0);
#else
        do {
            EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 194.7f, 100, 99.4f, 0);
            EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 320, 0);
        } while (0);
#endif
#else
        EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 194.7f, 100, 99.4f, 0);
        EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 320, 0);
#endif
        break;
    case 7:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(YCPA_GAMEJAM_SUB)
        do {
            EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 278.6f, 100, 88.6f, 0);
            EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 247.5f, 0);
        } while (0);
#else
        do {
            EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 278.3f, 100, 90.5f, 0);
            EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 247.5f, 0);
        } while (0);
#endif
#else
        EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 278.3f, 100, 90.5f, 0);
        EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 247.5f, 0);
#endif
        break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if !defined(YCPA_GAMEJAM_SUB)
    case 8:
        do {
            EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 282.6f, 100, 107.8f, 0);
            EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 0, 0);
        } while (0);
        break;
#endif
#else
    case 8:
        EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 282.6f, 100, 107.8f, 0);
        EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 0, 0);
        break;
#endif
    case 9:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(YCPA_GAMEJAM_SUB)
        do {
            EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 291.5f, 100, 74.5f, 0);
            EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 45, 0);
        } while (0);
#else
        do {
            EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 291.5f, 100, 76.2f, 0);
            EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 0, 0);
        } while (0);
#endif
#else
        EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 291.5f, 100, 76.2f, 0);
        EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 0, 0);
#endif
        break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(YCPA_GAMEJAM_SUB)
    case 10:
#else
    case 11:
#endif
        do {
#else
    case 11:
#endif
            EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 296.1f, 100, 102, 0);
            EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 180, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        } while (0);
#endif
        break;
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (ycpaSavedEvent > 99)
#else
    FTBL.ExecuteCleanupFuncForAreaWithCachedScene();
    if (ycpaEvent < 100)
        FTBL.EV_spmBeginSampleExecute(0);
    else
#endif
        EVT_AT_SetAngY(YCPA_RYO, YCPA_RYO, 180, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.LoadCutsceneAndSoundProgramForArea();
#if !defined(YCPA_GAMEJAM_SUB)
    FTBL.EV_spmBeginSampleExecute(0);
#endif
#endif
    FTBL.EV_NPC_NewLoadSw_0(1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if !defined(YCPA_GAMEJAM_SUB)
    if (g_currentMap != SHEN_NAME4('Q', '1', '0', '0') && !FTBL.EV_GetScreenFilmIsNotShowing())
#endif
#else

    if (g_currentMap != SHEN_NAME4('Q', '1', '0', '0') && !FTBL.EV_GetScreenFilmIsNotShowing()) {
#endif
        FTBL.SetScreenFilmFade(60, 255, 0, 0, 0, 0, 0, 0, 0);
}
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

done:
    FTBL.SetSoundListenerUsesCamera(0);
}
#endif
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaEndChaseCallback(void *data) {
    YcpaWork &work = *static_cast<YcpaWork *>(data);
    for (std::int32_t index = 0; index < 20; ++index)
        CancelEventMovement(index);
    EV_authSceneCtrl(AuthSceneCtrl::ShowFilmBars);
    EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
    SetFaceFlagsForChara_0(ctrlGetScenarioChara(YCPA_RYO), FacialNodeOriginal);
    if (DoesScenarioCharacterExist(YCPA_REN))
        hndlSetFlags(ctrlGetScenarioChara(YCPA_REN));
    if (DoesScenarioCharacterExist(YCPA_YUA))
        hndlSetFlags(ctrlGetScenarioChara(YCPA_YUA));
    std::int32_t timeLimit = 5;
    qteBattleUtil(BattleQteMode::RetireAndFree);
    ET_AT_KillWork(work.characters);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work.task);
    for (shen_name character : {YCPA_BASE, YCPA_RYOB, YCPA_YUAB, YCPA_RENB, YCPA_RYOD})
        SetCharaKill(character, 1);
    scenFreeEvent("YCPA.EV3");
    EV_FreeAuthorPak(0, "0235");
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("YCPA"), 0);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("YCPAMAIN"), 0);
    switch (ycpaSavedEvent) {
    case 3:
    case 4:
    case 11:
        timeLimit = 15;
        break;
    case 6:
    case 100:
        timeLimit = 10;
        break;
    case 7:
    case 8:
    case 105:
        break;
    case 9:
        timeLimit = 11;
        break;
    case 101:
        timeLimit = 17;
        break;
    case 103:
        timeLimit = 12;
        break;
    default:
        timeLimit = 20;
        break;
    }
    npcSetCycleTimeLimitExpiry(SHEN_NAME(cylf), static_cast<std::int16_t>(timeLimit));
    EV_debug_log("YCPA\\eYCPA_et_yuan_pa.c", 407, "=========================\n");
    EV_debug_log("YCPA\\eYCPA_et_yuan_pa.c", 408, "    SetTimeLimit %d\n", timeLimit);
    EV_debug_log("YCPA\\eYCPA_et_yuan_pa.c", 409, "=========================\n");
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1900, 0);
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 2068, 0);
    if (g_currentMap.name == SHEN_NAME(Q100)) {
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1233, 1);
        SetFightModeFlags(128);
    }
    if (ycpaSavedEvent == 106)
        EV_stepSetFlags(0, 0x3d0);
    if (ycpaSavedEvent == 13 || ycpaSavedEvent == 14) {
        SetPlayerControlEnabled(0);
        EV_stepSetFlags(0, 0x2a8);
        QueueEveningArea(true);
        SetSoundListenerUsesCamera(0);
        return;
    }
    if (ycpaSavedEvent == 4 && work.finished) {
        SetPlayerControlEnabled(0);
        EV_scenQueueLoad(g_actNumber, SHEN_NAME(Q100), 8);
        SetSoundListenerUsesCamera(0);
        return;
    }
    bool resumeSamples = false;
    if (ycpaSavedEvent == 9 && work.finished) {
        RestorePlayer(YCPA_INVALID, Vector3{.x = 293, .y = 100, .z = 76.59999847412109375f}, 180);
        sbtLoadProgram();
        EV_LoadAudio("QAE1_000.sbt", 0);
        resumeSamples = true;
    } else {
        switch (ycpaSavedEvent) {
        case 3:
            RestorePlayer(YCPA_INVALID, Vector3{.x = 269.100006103515625f, .y = 121.59999847412109375f, .z = 203.5f}, 270);
            break;
        case 4:
            RestorePlayer(YCPA_INVALID, Vector3{.x = 177.899993896484375f, .y = 100, .z = 135.8000030517578125f}, 67.5f);
            break;
        case 6:
            RestorePlayer(YCPA_INVALID, Vector3{.x = 194.6999969482421875f, .y = 100, .z = 99.40000152587890625f}, 320);
            break;
        case 7:
            RestorePlayer(YCPA_INVALID, Vector3{.x = 278.29998779296875f, .y = 100, .z = 90.5f}, 247.5f);
            break;
        case 8:
            RestorePlayer(YCPA_INVALID, Vector3{.x = 282.600006103515625f, .y = 100, .z = 107.8000030517578125f}, 0);
            break;
        case 9:
            RestorePlayer(YCPA_INVALID, Vector3{.x = 291.5f, .y = 100, .z = 76.1999969482421875f}, 0);
            break;
        case 11:
            RestorePlayer(YCPA_INVALID, Vector3{.x = 296.100006103515625f, .y = 100, .z = 102}, 180);
            break;
        default:
            break;
        }
        ExecuteCleanupFuncForAreaWithCachedScene();
        if (ycpaEvent >= 100)
            EVT_AT_SetAngY(YCPA_RYO, YCPA_RYO, 180, 0);
        else
            resumeSamples = true;
    }
    if (resumeSamples)
        EV_spmBeginSampleExecute();
    EV_NPC_NewLoadSw(1);
    if (g_currentMap.name != SHEN_NAME(Q100) && !EV_GetScreenFilmIsNotShowing())
        SetScreenFilmFade(60, 255, 0, 0, 0, 0, 0, 0, 0);
    SetSoundListenerUsesCamera(0);
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_ADVICE_CLEANUP)
void YcpaEndAdviceCallback(void *unused) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.SetScenarioCharacterKillMode(YCPA_BASE, 1);
    FTBL.SetScenarioCharacterKillMode(SHEN_NAME4('D', 'U', 'M', '_'), 1);
    FTBL.SetScenarioCharacterKillMode(YCPA_YUAB, 1);
    FTBL.SetScenarioCharacterKillMode(YCPA_RENB, 1);
    FTBL.npcSetAreaName(SHEN_NAME4('a', 'r', 'e', 'a'), 0, 0, 0);
    FTBL.npcFree(YCPA_REN);
    FTBL.npcLockUnlock(YCPA_REN);
#endif
    FTBL.HLib_MarkCurrentTaskForCleanup();
    EventDebugUnregister(3);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.scenFreeEvent("YCPASUB.EV3");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "YCPASUB", 0, 0);
#else
    FTBL.scenFreeEvent("YCPA.EV3");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "YCPA", 0, 0);
    FTBL.EV_FreeAuthorPak(0, "0235");
#endif
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetPlayerControlEnabled(1);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaEndAdviceCallback(void *) {
    using enum CameraState;
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    for (shen_name character : {YCPA_BASE, YCPA_RYOD, YCPA_YUAB, YCPA_RENB})
        SetCharaKill(character, 1);
    npcSetAreaName(SHEN_NAME(aera), nullptr, 0, 0);
    EV_npcFree(YCPA_REN);
    EV_npcLockUnlock(YCPA_REN);
    HLib::MarkCurrentTaskForCleanup();
    scenFreeEvent("YCPA.EV3");
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("YCPA"), 0);
    EV_FreeAuthorPak(0, "0235");
    EV_NPC_NewLoadSw(1);
    SetPlayerControlEnabled(1);
}
#endif


#if !defined(SHENMUE_EVENT_OVERLAY)
void YcpaChangeAreaAfterAdvice(void *) {
    using enum CameraState;
    camCtrlSetState(Init);
    spmFadeOut();
    npcSetAreaName(SHEN_NAME(aera), nullptr, 0, 0);
    for (shen_name character : {YCPA_BASE, YCPA_RYOD, YCPA_YUAB, YCPA_RENB})
        SetCharaKill(character, 1);
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1900, 0);
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 2068, 0);
    EV_npcFree(YCPA_REN);
    EV_npcLockUnlock(YCPA_REN);
    HLib::MarkCurrentTaskForCleanup();
    scenFreeEvent("YCPA.EV3");
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("YCPA"), 0);
    EV_FreeAuthorPak(0, "0235");
    EV_NPC_NewLoadSw(1);
    EV_stepSetFlags(0, 0x2a8);
    QueueEveningArea(false);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2::areas
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM) && defined(YCPA_NATIVE_ADVICE_CLEANUP)
void YcpaChangeAreaAfterAdvice(void *unused) {
    shen_name areas[3] = {SHEN_NAME4('Q', 'A', '1', '1'), SHEN_NAME4('Q', '1', '0', '0'), SHEN_NAME4('Q', 'E', '0', '1')};
    DateTime dateTime;
    int times[6] = {19, 0, 19, 30, 20, 0};
    int destination;
    FTBL.camCtrlSetState(0);
    FTBL.spmFadeOut(0);
    FTBL.npcSetAreaName(SHEN_NAME4('a', 'r', 'e', 'a'), 0, 0, 0);
    FTBL.SetScenarioCharacterKillMode(YCPA_BASE, 1);
    FTBL.SetScenarioCharacterKillMode(SHEN_NAME4('D', 'U', 'M', '_'), 1);
    FTBL.SetScenarioCharacterKillMode(YCPA_YUAB, 1);
    FTBL.SetScenarioCharacterKillMode(YCPA_RENB, 1);
    FTBL.EV_SetPlayerFlag(12, 1900, 0);
    FTBL.EV_SetPlayerFlag(12, 2068, 0);
    FTBL.npcFree(YCPA_REN);
    FTBL.npcLockUnlock(YCPA_REN);
    FTBL.HLib_MarkCurrentTaskForCleanup();
    EventDebugUnregister(3);
    FTBL.scenFreeEvent("YCPA.EV3");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "YCPA", 0, 0);
    FTBL.EV_FreeAuthorPak(0, "0235");
    FTBL.EV_NPC_NewLoadSw_0(1);
    if (FTBL.EV_GetShenmueFlag(0x3fd))
        destination = 0;
    else if (FTBL.EV_GetShenmueFlag(0x3fe))
        destination = 1;
    else
        destination = 2;
    FTBL.EV_stepSetFlags(0x2a8, 0);
    FTBL.GetCurrentDateTime(&dateTime);
    dateTime.hour = times[destination * 2];
    dateTime.minute = times[destination * 2 + 1];
    FTBL.Shenmue_SetCurrentDateTimeTo(&dateTime);
    FTBL.EV_scenQueueLoad(g_actNumber, areas[destination], 0);
}
#endif
