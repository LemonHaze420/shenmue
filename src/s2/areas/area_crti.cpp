#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#define CRTI_PLAYER SHEN_NAME4('R', 'Y', 'O', '_')
#define CRTI_REN SHEN_NAME4('R', 'E', 'N', '_')
#define CRTI_ABERDEEN SHEN_NAME4('A', 'R', '0', '2')
static int crtiEntry;
static char crtiDormantScratch0[12];
static shen_name crtiCharacter;
static int crtiStoryStep, crtiAct, crtiMode;
static void *crtiDialogue;
static shen_name crtiScene;
static int crtiState;
static char crtiDormantScratch1[12];
void CRTIRetryCallback(void *data);
void CRTIResumeChaseCallback(void *data);
void CRTIRestoreControl(void);
#define CRTI_WONG SHEN_NAME4('W', 'O', 'N', '_')
#define CRTI_TIGER SHEN_NAME4('T', 'G', 'I', '_')
#define CRTI_LARRY SHEN_NAME4('L', 'L', 'Y', '_')
#define CRTI_SAM SHEN_NAME4('S', 'A', 'M', '_')
#define CRTI_KOWLOON SHEN_NAME4('Q', 'R', '0', '0')
#define CRTI_WANCHAI SHEN_NAME4('A', 'K', '0', '0')
#else
#include "s2/areas/area_crti.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/hlib.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#endif
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
std::int32_t crtiMode;
std::int32_t crtiState;
std::int32_t crtiStoryStep;
std::int32_t crtiAct;
shen_name crtiCharacter;
shen_name crtiScene;
std::int32_t crtiEntry;
ConversationBuffer *crtiDialogue;
} // namespace

// @verified - p
void AreaCRTIInit() {
    crtiMode = 0;
    crtiState = 0;
    crtiStoryStep = 0;
    crtiAct = 0;
    crtiCharacter = {};
    crtiScene = {};
    crtiEntry = 0;
    crtiDialogue = nullptr;
    crtiDormantScratch0 = {};
    crtiDormantScratch1 = {};
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void CRTIRetryCallback(void *data)
#else
void CRTIRetryCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EventDateTime date;
    unsigned int seconds;
    switch (crtiState) {
    case 0:
#else
    if (crtiState) {
        if (crtiState != 1)
            return;
    } else {
#endif
        if (FTBL.cvsHasValidConverseData(crtiDialogue))
            return;
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
        crtiState++;
        break;
    case 1:
        break;
    default:
        return;
#else
        ++crtiState;
#endif
    }
    if (FTBL.filmCheckFadeTrackColour())
        return;
    if (crtiStoryStep)
        FTBL.EV_stepSetFlags(crtiStoryStep, 0);
    FTBL.EV_scenQueueLoad(crtiAct, crtiScene, crtiEntry);
#if defined(SHENMUE_EVENT_OVERLAY)
    switch (crtiMode) {
    case 0:
    case 8:
    case 10:
        seconds = FTBL.EV_GetPlayerFlag(15, 48) << 24;
        seconds += FTBL.EV_GetPlayerFlag(15, 49) << 16;
        seconds += FTBL.EV_GetPlayerFlag(15, 32) << 8;
        seconds = seconds + FTBL.EV_GetPlayerFlag(15, 33) - 300;
        FTBL.IncrementDateTimeBySeconds(seconds, (DateTime *)&date);
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&date);
        break;
    default:
        FTBL.GetCurrentDateTime((DateTime *)&date);
        FTBL.Shenmue_ComputeSecondsSince1980((DateTime *)&date, &seconds);
        FTBL.EV_SetPlayerFlag(16, 48, seconds >> 24);
        FTBL.EV_SetPlayerFlag(16, 49, (seconds >> 16) & 255);
        FTBL.EV_SetPlayerFlag(16, 32, (seconds >> 8) & 255);
        FTBL.EV_SetPlayerFlag(16, 33, seconds & 255);
        break;
#else
    DateTime dateTime;
    std::uint32_t seconds;
    if ((static_cast<std::uint32_t>(crtiMode) & 0xfffffff5U) || crtiMode == 2) {
        shenGetCurrentDateTime(dateTime);
        seconds = static_cast<std::uint32_t>(ComputeSecondsSince1980(dateTime));
        EV_SetPlayerFlag(PlayerFlagWriteMode::Stat, 48, seconds >> 24);
        EV_SetPlayerFlag(PlayerFlagWriteMode::Stat, 49, (seconds >> 16) & 0xffU);
        EV_SetPlayerFlag(PlayerFlagWriteMode::Stat, 32, (seconds >> 8) & 0xffU);
        EV_SetPlayerFlag(PlayerFlagWriteMode::Stat, 33, seconds & 0xffU);
    } else {
        seconds = EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 48) << 24;
        seconds += EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 49) << 16;
        seconds += EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 32) << 8;
        seconds = seconds + EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 33) - 300;
        IncrementDateTimeBySeconds(seconds, dateTime);
        SetCurrentDateTimeTo(dateTime);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    seconds = FTBL.EV_GetPlayerFlag(15, 34);
    FTBL.EV_SetPlayerFlag(16, 34, seconds + 1);
    CRTIRestoreControl();
#else
    const std::int32_t retries = EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 34);
    EV_SetPlayerFlag(PlayerFlagWriteMode::Stat, 34, retries + 1);
    FTBL.HLib_DestroyCurrentTask();
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetPlayerControlEnabled(1);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void CRTIResumeChaseCallback(void *data)
#else
void CRTIResumeChaseCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position = {0.0f, 0.0f, -1.2f};
    Vector3i rotation;
    switch (crtiState) {
    case 0:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        crtiState += 2;
        return;
#else
        crtiState++;
        break;
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 1:
#else
    case 2:
#endif
        FTBL.CheckWarmStartNpcRoute(crtiCharacter);
        FTBL.ForceLoadNpc(crtiCharacter);
        crtiState++;
        break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 2:
#else
    case 3:
#endif
        if (FTBL.ForceLoadNpc(crtiCharacter)) {
            if (crtiMode == 1) {
                position.x = 101.9f;
                position.y = 89.279999f;
                position.z = 151.2f;
                rotation.x = 0;
                rotation.y = 32768;
                rotation.z = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.EV_AT_SetAngY_0(CRTI_PLAYER, 0x78000000, &rotation, 0);
                FTBL.EV_AT_SetPos(CRTI_PLAYER, 0x78000000, &position);
#else
                FTBL.EV_AT_SetPos(CRTI_PLAYER, 0x78000000, &position);
                FTBL.EV_AT_SetAngY_0(CRTI_PLAYER, 0x78000000, &rotation, 0);
#endif
            }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.SetScenarioFollowCharacter(crtiCharacter);
#endif
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            crtiState++;
#else
    if (!crtiState) {
        crtiState = 2;
        return;
    }
    if (crtiState == 2) {
        EV_CheckWarmStartNpcRoute(crtiCharacter);
        EV_ForceLoadNpc(crtiCharacter);
        ++crtiState;
    } else if (crtiState == 3) {
        if (!EV_ForceLoadNpc(crtiCharacter))
            return;
        if (crtiMode == 1) {
            const Vector3 position{101.9f, 89.279999f, 151.2f};
            const Vector3i rotation{0, 0x8000, 0};
            EV_AT_SetPos(CRTI_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
            EV_AT_SetAngY(CRTI_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation, nullptr);
#endif
        }
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        else
            return;
#endif
        break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 3:
#else
    case 4:
#endif
        if (!FTBL.filmCheckFadeTrackColour()) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (crtiMode == 1 || crtiMode == 3)
                FTBL.EV_SetPlayerFlag(12, 1267, 0);
#endif
            FTBL.InitiateCleanupForSceneChara(crtiCharacter);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.SetScenarioFollowCharacter(crtiCharacter);
#endif
            FTBL.npcLockUnlock(crtiCharacter);
            CRTIRestoreControl();
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    default:
        return;
#else
        break;
#endif
#else
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        ++crtiState;
    } else if (crtiState == 4 && !FTBL.filmCheckFadeTrackColour()) {
        if ((static_cast<std::uint32_t>(crtiMode - 1) & 0xfffffffdU) == 0)
            EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1267, 0);
        InitiateCleanupForSceneChara(crtiCharacter);
        SetScenarioFollowCharacter(crtiCharacter);
        EV_npcLockUnlock(crtiCharacter);
        FTBL.HLib_DestroyCurrentTask();
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.SetPlayerControlEnabled(1);
#endif
    }
}
#if defined(SHENMUE_EVENT_OVERLAY)
void CRTIRestoreControl(void) {
    FTBL.HLib_DestroyCurrentTask();
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetPlayerControlEnabled(1);
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) AreaMain(int mode)
#else
void AreaCRTIMain(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int zero = 0;
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_ControlPackageResources(0, 6, "CRTI", 0, zero);
#else
    const std::int32_t mode = static_cast<std::int32_t>(argument);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("CRTI"), 0);
#endif
    crtiMode = mode;
#if defined(SHENMUE_EVENT_OVERLAY)
    crtiState = zero;
    crtiStoryStep = zero;
#else
    crtiState = 0;
    crtiStoryStep = 0;
#endif
    FTBL.SetPlayerControlEnabled(0);
#if !defined(SHENMUE_EVENT_OVERLAY)
    HLib::TaskCallback callback = CRTIRetryCallback;
#endif
    switch (mode) {
    case 0:
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DebugLogToFileRemoved("チェイスリトライ発生\n");
#endif
        crtiCharacter = CRTI_WONG;
        crtiDialogue = FTBL.EV_PlayDialogue("0011A011");
        crtiAct = 1;
        crtiScene = CRTI_ABERDEEN;
        crtiEntry = 25;
#if defined(SHENMUE_EVENT_OVERLAY)
        if (FTBL.EV_GetPlayerFlag(11, 9))
#else
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 9))
#endif
            crtiEntry = 91;
#if defined(SHENMUE_EVENT_OVERLAY)
        else if (FTBL.EV_GetPlayerFlag(11, 12))
#else
        else if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 12))
#endif
            crtiEntry = 92;
#if defined(SHENMUE_EVENT_OVERLAY)
        else if (FTBL.EV_GetPlayerFlag(11, 15))
#else
        else if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 15))
#endif
            crtiEntry = 93;
#if defined(SHENMUE_EVENT_OVERLAY)
        else if (FTBL.EV_GetPlayerFlag(11, 22))
#else
        else if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 22))
#endif
            crtiEntry = 94;
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_SetPlayerFlag(16, 9, 0);
        FTBL.HLib_EnqueueTaskWithoutParameter(CRTIRetryCallback, 3, 11, SHEN_NAME4('C', 'R', 'E', 'T'));
#else
        EV_SetPlayerFlag(PlayerFlagWriteMode::Stat, 9, 0);
#endif
        break;
    case 1:
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DebugLogToFileRemoved("レンチェイス１(安軒漢方に行く) スタート\n");
#else
    case 3:
#endif
        crtiCharacter = CRTI_REN;
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.HLib_EnqueueTaskWithoutParameter(CRTIResumeChaseCallback, 3, 11, SHEN_NAME4('C', 'R', 'E', 'T'));
#else
        callback = CRTIResumeChaseCallback;
#endif
        break;
    case 2:
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DebugLogToFileRemoved("チェイスリトライ発生\n");
#else
    case 4:
#endif
        crtiCharacter = CRTI_REN;
        crtiDialogue = FTBL.EV_PlayDialogue("0011A011");
        crtiAct = 3;
        crtiScene = CRTI_KOWLOON;
#if defined(SHENMUE_EVENT_OVERLAY)
        crtiEntry = 97;
        FTBL.HLib_EnqueueTaskWithoutParameter(CRTIRetryCallback, 3, 11, SHEN_NAME4('C', 'R', 'E', 'T'));
        break;
    case 3:
        FTBL.DebugLogToFileRemoved("レンチェイス２(安軒漢方に行く) スタート\n");
        crtiCharacter = CRTI_REN;
        FTBL.HLib_EnqueueTaskWithoutParameter(CRTIResumeChaseCallback, 3, 11, SHEN_NAME4('C', 'R', 'E', 'T'));
        break;
    case 4:
        FTBL.DebugLogToFileRemoved("チェイスリトライ発生\n");
        crtiCharacter = CRTI_REN;
        crtiDialogue = FTBL.EV_PlayDialogue("0011A011");
        crtiAct = 3;
        crtiScene = CRTI_KOWLOON;
        crtiEntry = 96;
        FTBL.HLib_EnqueueTaskWithoutParameter(CRTIRetryCallback, 3, 11, SHEN_NAME4('C', 'R', 'E', 'T'));
#else
        crtiEntry = mode == 2 ? 97 : 96;
#endif
        break;
    case 5:
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DebugLogToFileRemoved("第八倉庫チェイススタート\n");
#endif
        crtiCharacter = CRTI_TIGER;
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.HLib_EnqueueTaskWithoutParameter(CRTIResumeChaseCallback, 3, 11, SHEN_NAME4('C', 'R', 'E', 'T'));
#else
        callback = CRTIResumeChaseCallback;
#endif
        break;
    case 6:
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DebugLogToFileRemoved("チェイスリトライ発生\n");
#endif
        crtiCharacter = CRTI_TIGER;
        crtiDialogue = FTBL.EV_PlayDialogue("0011A011");
        crtiStoryStep = 884;
        crtiAct = 2;
        crtiScene = CRTI_WANCHAI;
        crtiEntry = 89;
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.HLib_EnqueueTaskWithoutParameter(CRTIRetryCallback, 3, 11, SHEN_NAME4('C', 'R', 'E', 'T'));
#endif
        break;
    case 7:
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DebugLogToFileRemoved("ラリーチェイススタート\n");
#endif
        crtiCharacter = CRTI_LARRY;
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.HLib_EnqueueTaskWithoutParameter(CRTIResumeChaseCallback, 3, 11, SHEN_NAME4('C', 'R', 'E', 'T'));
#else
        callback = CRTIResumeChaseCallback;
#endif
        break;
    case 8:
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DebugLogToFileRemoved("ラリーチェイスリトライ発生\n");
#endif
        crtiCharacter = CRTI_LARRY;
        crtiDialogue = FTBL.EV_PlayDialogue("0011A011");
        crtiAct = 2;
        crtiScene = CRTI_ABERDEEN;
        crtiEntry = 95;
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.HLib_EnqueueTaskWithoutParameter(CRTIRetryCallback, 3, 11, SHEN_NAME4('C', 'R', 'E', 'T'));
#endif
        break;
    case 9:
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DebugLogToFileRemoved("サムチェイススタート\n");
#endif
        crtiCharacter = CRTI_SAM;
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.HLib_EnqueueTaskWithoutParameter(CRTIResumeChaseCallback, 3, 11, SHEN_NAME4('C', 'R', 'E', 'T'));
#else
        callback = CRTIResumeChaseCallback;
#endif
        break;
    case 10:
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DebugLogToFileRemoved("サムチェイスリトライ発生\n");
#endif
        crtiCharacter = CRTI_SAM;
        crtiDialogue = FTBL.EV_PlayDialogue("0011A011");
        crtiAct = 2;
        crtiScene = CRTI_ABERDEEN;
        crtiEntry = 0;
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.HLib_EnqueueTaskWithoutParameter(CRTIRetryCallback, 3, 11, SHEN_NAME4('C', 'R', 'E', 'T'));
#endif
        break;
    default:
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DebugLogToFileRemoved("チェイスリトライ\n");
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_ControlPackageResources(0, 6, "CRTI", 0, 0);
#endif
#else
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("CRTI"), 0);
#endif
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.SetPlayerControlEnabled(1);
        return;
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    HLib::EnqueueTaskWithoutParameter(callback, 3, 0x0b, static_cast<std::int32_t>(CRTI_TASK.name));
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)

const ScriptAreaDefinition areaCRTIScriptDefinition{.areaId = AREA_CRTI, .field04 = 0, .init = AreaCRTIInit, .main = AreaCRTIMain};

} // namespace shenmue::s2::areas

#endif
