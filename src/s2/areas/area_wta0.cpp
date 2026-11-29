#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_sleep_dc.h"
#include "s2/event_queued_dc.h"
#define ryo SHEN_NAME4('R', 'Y', 'O', '_')
#define room SHEN_NAME4('0', '0', '0', '1')
extern unsigned int areaFlags;
extern SleepTriggerBox sleepBox;
void AreaCleanup(int night);
void MainCallback(void *data);
void UpdateWta0Room(void);
void SetupWta0Sleep(void);
void CheckWta0Sleep(void);
void StartWta0Sleep(unsigned int flags);
void SleepAdmissionCallback(void *data);
void SleepRunCallback(void *data);
void SleepBeginCallback(void);
void SleepAuthorCallback(void);
void SleepAfterAuthorCallback(void);
void WakeAuthorCallback(void);
void WakeAfterAuthorCallback(void);
void SleepCompleteCallback(void);
void SleepCancelCallback(void);
void WTA0WakeScene(void);
void WTA0LoadWake(void *data);
void WTA0CheckWake(void);
void WTA0WakeSceneAuthor(void);
void WTA0FinishWakeScene(void);

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
typedef struct WTA0TaskData {
    unsigned short state, phase, flags, reserved06;
    HLibTaskCallback callback;
    int parameters[6];
} WTA0TaskData;
void WTA0LoadAudio(int night);
void RunWta0Main(void *data);
#endif

#if !defined(SHENMUE_AREA_WTA0_SLEEP) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static int initializing;
#endif
#if defined(SHENMUE_AREA_WTA0_SLEEP)
SleepTriggerBox sleepBox = {{229.47000122070312f, 111.0f, 225.99000549316406f},
                            {233.5f, 111.0f, 225.99000549316406f, 229.47000122070312f, 112.0f, 230.97999572753906f},
                            {233.5f, 112.0f, 230.97999572753906f},
                            {229.2100067138672f, 112.0f, 227.5500030517578f},
                            2
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                            ,
                            49152,
                            0
#endif
};
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
int sleepYaw = 49152;
#endif
char sleepPackage[] = "SLEP";
shen_name sleepActors[] = {SHEN_NAME4('K', 'U', 'N', '_'), SHEN_NAME4('S', 'Y', 'P', '_'), SHEN_NAME4('S', 'Y', 'X', '_'), SHEN_NAME4('S', 'Y', 'E', '_'), 0};
char wakePackage[] = "WTAS";
shen_name wakeActors[] = {SHEN_NAME4('K', 'U', 'N', '_'), 0};
#endif
#else
#include "s2/areas/area_wta0.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/map_assets.hpp"
#include "s2/memo.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sleep_event.hpp"
#include "s2/snapshot.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#endif
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
constexpr shen_name ryo{SHEN_NAME(RYO_)};
constexpr shen_name room{SHEN_NAME(0001)};
constexpr shen_name sleepTask{SHEN_NAME(inn_)};
std::int32_t initializing;
std::int32_t sleepYaw;
SleepTriggerBox sleepBox;
constexpr SleepTriggerBox authoredSleepBox{{229.47000122070312f, 111.0f, 225.99000549316406f},
                                           233.5f,
                                           {111.0f, 225.99000549316406f, 229.47000122070312f, 112.0f},
                                           230.97999572753906f,
                                           {233.5f, 112.0f, 230.97999572753906f},
                                           {229.2100067138672f, 112.0f, 227.5500030517578f},
                                           2};
constexpr shen_name sleepActors[]{SHEN_NAME(KUN_), SHEN_NAME(SYP_), SHEN_NAME(SYX_), SHEN_NAME(SYE_), shen_name{}};
void SleepBeginCallback(void *);
void SleepAuthorCallback(void *);
void SleepAfterAuthorCallback(void *);
void WakeAuthorCallback(void *);
void WakeAfterAuthorCallback(void *);
void SleepCompleteCallback(void *);

void MainCallback(void *data);
void SleepRunCallback(void *data);
void SleepAdmissionCallback(void *data);
} // namespace

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_AREA_WTA0_SLEEP)
#if !defined(SHENMUE_EVENT_OVERLAY)
void SleepCancelCallback(void *) {
    FTBL.SetPlayerControlEnabled(1);
    FTBL.EV_setHoldStatesFlags(1);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.HLib_DestroyCurrentTask();
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupWta0Sleep(void) {}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void CheckWta0Sleep(void) {
    if (shenTrySleepTrigger(&sleepBox))
        StartWta0Sleep(0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void StartWta0Sleep(unsigned int flags) {
    DisableSleepControl();
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(ryo), 0xf002, 0);
    if (flags & 8) {
        FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(SleepAdmissionCallback, 4, 11, SLEEP_EVENT_TASK), 10);
    } else
        FTBL.HLib_EnqueueTaskWithoutParameter(SleepRunCallback, 4, 11, SLEEP_EVENT_TASK);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepAdmissionCallback(void *data)
#else
void SleepAdmissionCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.DebugLogToFileRemoved("-NPCWait-\n");
#endif
    if (FTBL.GetNpcNewLoadState())
        FTBL.HLib_SetCurrentTaskTo(SleepRunCallback);
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepRunCallback(void *data)
#else
void SleepRunCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
#endif
    QueueSleepCallback(SleepBeginCallback, SleepCancelCallback, 503, 2);
#else
    QueueSleepCallback(SleepBeginCallback, SleepCancelCallback, 503);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepBeginCallback(void)
#else
void SleepBeginCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
#endif
    QueueSleepPackageActors(sleepPackage, sleepActors, SleepAuthorCallback);
#else
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    QueueSleepPackageActors("SLEP", sleepActors, SleepAuthorCallback);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepAuthorCallback(void)
#else
void SleepAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    shen_name authors[] = {SHEN_NAME4('S', 'L', 'P', '0'), SHEN_NAME4('S', 'L', 'P', '1'), SHEN_NAME4('S', 'L', 'P', '2')};
#else
    constexpr shen_name authors[]{SHEN_NAME(SLP0), SHEN_NAME(SLP1), SHEN_NAME(SLP2)};
#endif
    FTBL.EV_LoadCutsceneFromCurrentScene("0033A010");
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_FreeAuthorPak(1, "0033");
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('H', 'O', 'U', 'K'));
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('H', 'O', 'U', 'K'));
    QueueRandomSleepAuthor(authors, 3, SleepAfterAuthorCallback, 0);
#else
    EnsureScenarioCharacterDraw(SHEN_NAME(HOUK));
    EnableScenarioCharacterDisplay(SHEN_NAME(HOUK));
    sleepEventData.flags = 0;
    sleepEventData.continuation = SleepAfterAuthorCallback;
    sleepCurrentAuthor = authors[shenGetRandomInt32(3)];
    if ((sleepEventData.flags & 1U) != 0)
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    if ((sleepEventData.flags & 0x40U) == 0) {
        sleepEventData.savedFilmBars = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFilmBarsActive));
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    }
    EV_authSceneCtrl((sleepEventData.flags & 0x20U)   ? AuthSceneCtrl::DisallowSkipAuthor
                     : (sleepEventData.flags & 0x80U) ? AuthSceneCtrl::AllowSkipAuthor
                                                      : static_cast<AuthSceneCtrl>(-16));
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(static_cast<std::int32_t>(sleepCurrentAuthor.name)));
    FTBL.HLib_SetCurrentTaskTo(SleepAuthorWaitCallback);
    if (sleepCurrentAuthor.name == SHEN_NAME(SLP2))
        snapAssignFrmCntFlags(136, 120);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepAfterAuthorCallback(void)
#else
void SleepAfterAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    ((void (*)(SleepContinuation, unsigned int))SelectBadEndingState)(WakeAuthorCallback, 4);
#else
    SelectBadEndingState(WakeAuthorCallback);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void WakeAuthorCallback(void)
#else
void WakeAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    shen_name authors[] = {SHEN_NAME4('W', 'U', 'P', '0'), SHEN_NAME4('W', 'U', 'P', '1'), SHEN_NAME4('W', 'U', 'P', '2')};
    AreaCleanup(0);
    QueueRandomSleepAuthor(authors, 3, WakeAfterAuthorCallback, 0);
#else
    constexpr shen_name authors[]{SHEN_NAME(WUP0), SHEN_NAME(WUP1), SHEN_NAME(WUP2)};
    AreaWTA0Cleanup(0, 0);
    sleepEventData.flags = 0;
    sleepEventData.continuation = WakeAfterAuthorCallback;
    sleepCurrentAuthor = authors[shenGetRandomInt32(3)];
    if ((sleepEventData.flags & 1U) != 0)
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    if ((sleepEventData.flags & 0x40U) == 0) {
        sleepEventData.savedFilmBars = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFilmBarsActive));
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    }
    EV_authSceneCtrl((sleepEventData.flags & 0x20U)   ? AuthSceneCtrl::DisallowSkipAuthor
                     : (sleepEventData.flags & 0x80U) ? AuthSceneCtrl::AllowSkipAuthor
                                                      : static_cast<AuthSceneCtrl>(-16));
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(static_cast<std::int32_t>(sleepCurrentAuthor.name)));
    FTBL.HLib_SetCurrentTaskTo(SleepAuthorWaitCallback);
    if (sleepCurrentAuthor.name == SHEN_NAME(SLP2))
        snapAssignFrmCntFlags(136, 120);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void WakeAfterAuthorCallback(void)
#else
void WakeAfterAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position = {230.75999450683594f, 111.69999694824219f, 226.75f};
    Vector3i rotation = {0, 63192, 0};
    SHENMUE_EVENT_USE(&rotation);
    {
        FTBL.EV_SetCharaControllerFlags(ryo, 1, 1);
        FTBL.EV_SetCharaControllerFlags(ryo, 2, 1);
        FTBL.EV_SetCharaControllerFlags(ryo, 3, 1);
    }
    SHENMUE_EVENT_BOUNDARY();
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(ryo), 71, 0, 0);
    FTBL.EV_AT_SetPos(ryo, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(ryo, 0x38000000, &rotation, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(ryo), 0xf002, 0);
#else
    using enum CameraState;
    EV_SetCharaControllerFlags(ryo, CCMF_UpdateHeight, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(ryo, CCMF_ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(ryo, CCMF_UpdateHeight | CCMF_ApplyGravity, NpcCharacterControllerState::Enabled);
    mtwkSetRegionFlag(FindMotionWork(ctrlGetScenarioChara(ryo)), 71, 0, MotionRegion::LowerBody);
    EV_AT_SetPos(ryo, EventTransformFlags::AllAxes, {230.75999450683594f, 111.69999694824219f, 226.75f});
    EV_AT_SetAngY(ryo, EventTransformFlags::AllAxes, {0, 63192, 0});
    mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(ryo)), 0xf002, MotionRegion::LowerBody);
#endif
    FTBL.EV_FreeAuthorPak(0, "0033");
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(42)) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.EV_stepSetFlags(42, 0);
        QueueSleepSceneChange(SHEN_NAME4('0', '0', '3', '4'), 2, 0);
        FTBL.HLib_DestroyCurrentTask();
#else
        EventDateTime date;
        FTBL.GetCurrentDateTime((DateTime *)&date);
        date.hour = 8;
        date.minute = 45;
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&date);
        FTBL.EV_stepSetFlags(42, 0);
        FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('W', 'B', '0', '0'));
        QueueSleepSceneChange(SHEN_NAME4('0', '0', '3', '4'), 1, 0);
        FTBL.HLib_DestroyCurrentTask();
#endif
    } else if (FTBL.EV_GetShenmueFlag(41)) {
        EventDateTime date;
        FTBL.GetCurrentDateTime((DateTime *)&date);
#else
    if (FTBL.EV_GetShenmueFlag(0x2a)) {
        DateTime date;
        shenGetCurrentDateTime(date);
        date.hour = 8;
        date.minute = 45;
        SetCurrentDateTimeTo(date);
        EV_stepSetFlags(0, 0x2a);
        QueueSleepSceneChange(SHEN_NAME(0034), 1);
        FTBL.HLib_DestroyCurrentTask();
    } else if (FTBL.EV_GetShenmueFlag(0x29)) {
        DateTime date;
        shenGetCurrentDateTime(date);
#endif
        date.hour = 9;
        date.minute = 0;
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&date);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        QueueSleepSceneChange(SHEN_NAME4('W', 'B', '0', '0'), 2, 0);
#else
        QueueSleepSceneChange(SHEN_NAME4('W', 'B', 'B', 'K'), 0, 0);
#endif
#else
        SetCurrentDateTimeTo(date);
        QueueSleepSceneChange(SHEN_NAME(WBBK), 0);
#endif
        FTBL.HLib_DestroyCurrentTask();
    } else {
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
#if defined(SHENMUE_EVENT_OVERLAY)
        QueueSleepMemo(SleepCompleteCallback, 1);
#else
        sleepEventData.flags = 1;
        sleepEventData.continuation = SleepCompleteCallback;
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        RefreshPadTask(2, 1);
        FTBL.HLib_SetCurrentTaskTo(SleepMemoWaitCallback);
#endif
    }
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepCompleteCallback(void)
#else
void SleepCompleteCallback(void *)
#endif
{
    FreeSleepPackageActors();
    FTBL.EV_LoadCutsceneFromCurrentScene("WTA0");
    FTBL.EV_spmBeginSampleExecute(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    EnableSleepControl();
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_NPC_NewLoadSw_0(1);
#endif
    FTBL.DebugLogToFileRemoved("SleepEvent_Exit2\n");
#else
    FTBL.SetPlayerControlEnabled(1);
    FTBL.EV_setHoldStatesFlags(1);
    FTBL.EV_NPC_NewLoadSw_0(1);
#endif
    FTBL.HLib_DestroyCurrentTask();
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepCancelCallback(void) {
    EnableSleepControl();
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_NPC_NewLoadSw_0(1);
#endif
    FTBL.DebugLogToFileRemoved("SleepEvent_Exit\n");
    FTBL.HLib_DestroyCurrentTask();
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void WTA0WakeScene(void) {
    FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
    DisableSleepControl();
    FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(WTA0LoadWake, 4, 11, SLEEP_EVENT_TASK), 10);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void WTA0LoadWake(void *data) {
    FTBL.EV_FreeAuthorPak(1, "0039");
    QueueSleepPackageActorsTask(wakePackage, wakeActors, WTA0CheckWake);
    FTBL.HLib_DestroyCurrentTask();
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void WTA0CheckWake(void) {
    ((void (*)(SleepContinuation, unsigned int))QueueSleepSubtitleTask)(WTA0WakeSceneAuthor, 4);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void WTA0WakeSceneAuthor(void) {
    shen_name authors[] = {SHEN_NAME4('0', '0', '0', '0')};
    FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('K', 'U', 'N', '_'), 1, 0);
    FTBL.EV_SetCharacterAlphaEnabled(SHEN_NAME4('K', 'U', 'N', '_'), 0);
    FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('K', 'U', 'N', '_'), 2, 0);
    FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('K', 'U', 'N', '_'), 3, 0);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(SHEN_NAME4('K', 'U', 'N', '_')), 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('K', 'U', 'N', '_')), 71, 0, 0);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('a', '0', '4', '4'), 1, 0);
    FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('a', '0', '4', '6'), 1, 0);
    FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('a', '0', '4', '7'), 1, 0);
    QueueRandomSleepAuthorTask(authors, 1, WTA0FinishWakeScene, 1);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void WTA0FinishWakeScene(void) {
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FreeSleepPackageActors();
    FTBL.EV_FreeAuthorPak(0, "0039");
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    EnableSleepControl();
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    QueueSleepSceneChange(SHEN_NAME4('W', 'B', '0', '0'), 2, 0);
#else
    QueueSleepSceneChange(SHEN_NAME4('W', 'B', 'B', 'K'), 0, 0);
#endif
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_AREA_WTA0_SLEEP)
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameters)
#else
void AreaWTA0Main(std::uint32_t startParameters)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(MainCallback, 4, 11, sizeof(WTA0TaskData), TASK_EVNT);
    WTA0TaskData *work = (WTA0TaskData *)FTBL.HLib_GetTaskParameter(task);
    work->state = 0;
    work->phase = 0;
    work->flags = 0;
    work->reserved06 = 0;
    work->callback = MainCallback;
    work->parameters[0] = 0;
    work->parameters[1] = 0;
    work->parameters[2] = 0;
    work->parameters[3] = 0;
    work->parameters[4] = 0;
    work->parameters[5] = 0;
#else
    initializing = 1;
    FTBL.HLib_EnqueueTaskWithoutParameter(MainCallback, 4, 11, SHEN_NAME4('m', 'a', 'i', 'n'));
#endif
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "0033A.MOT");
#endif
#else
    initializing = 1;
    HLib::EnqueueTaskWithoutParameter(MainCallback, 4, 0xb, static_cast<std::int32_t>(SHEN_NAME(main)));
    AreaWTA0Cleanup(FTBL.EV_GetShenmueFlag(0xff) != 0, 0);
#endif
    FTBL.BeginPrimarySampleExecution(0);
    FTBL.BeginSecondarySampleExecution(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    SetupWta0Sleep();
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (g_entryPoint == 80)
#else
    if (!parameters && g_entryPoint == 80)
#endif
    {
#else
    sleepBox = authoredSleepBox;
    sleepYaw = 49152;
    if (!startParameters && g_entryPoint == 80) {
#endif
        FTBL.EV_setHoldStatesFlags(0);
#if defined(SHENMUE_EVENT_OVERLAY)
        areaFlags |= 1;
        StartWta0Sleep(8);
#else
        areaFlags |= 1U;
        FTBL.SetPlayerControlEnabled(0);
        FTBL.EV_setHoldStatesFlags(0);
        mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(ryo)), 0xf002, MotionRegion::LowerBody);
        HLib::Task *task = HLib::EnqueueTaskWithoutParameter(SleepAdmissionCallback, 4, 0xb, static_cast<std::int32_t>(sleepTask.name));
        HLib::SetupTimedTask(task, 10);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (g_entryPoint == 50) {
        FTBL.EV_setHoldStatesFlags(0);
        areaFlags |= 1;
        WTA0WakeScene();
    }
#else
    initializing = 0;
#endif
#else
    initializing = 0;
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int night)
#else
void AreaWTA0Cleanup(std::int32_t afternoon, std::uint32_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetMapModelDataDefaultVertexShader();
    if (night) {
        FTBL.SetObjectFlagByIndex(1, 0);
        FTBL.SetObjectFlagByIndex(2, 1);
        FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '1'));
        FTBL.AssignLightProgram(0);
        FTBL.AssignLightProgram(1);
        FTBL.AssignLightProgram(2);
        FTBL.AssignLightProgram(3);
        FTBL.AssignLightProgram(5);
        FTBL.CheckIsArgEquZero(1, 1);
    } else {
        FTBL.SetObjectFlagByIndex(1, 1);
        FTBL.SetObjectFlagByIndex(2, 0);
        FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
        FTBL.AssignLightProgram(0);
        FTBL.AssignLightProgram(1);
        FTBL.AssignLightProgram(2);
        FTBL.AssignLightProgram(3);
        FTBL.AssignLightProgram(5);
        FTBL.CheckIsArgEquZero(1, 1);
#else
    SetMapModelDataDefaultVertexShader();
    FTBL.SetObjectFlagByIndex(1, afternoon ? 0 : 1);
    FTBL.SetObjectFlagByIndex(2, afternoon ? 1 : 0);
    FTBL.EV_lightLoad(shen_name{afternoon ? SHEN_NAME(0001) : SHEN_NAME(0000)});
    FTBL.AssignLightProgram(0);
    FTBL.AssignLightProgram(1);
    FTBL.AssignLightProgram(2);
    FTBL.AssignLightProgram(3);
    FTBL.AssignLightProgram(5);
    FTBL.CheckIsArgEquZero(1, 1);
    FTBL.AssignLightParams(1, 4);
    if (!initializing) {
        FTBL.EV_LoadCutsceneFromCurrentScene("WTA0");
        FTBL.EV_LoadAudio("WTA0_000", 0);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.AssignLightParams(1, 4);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    WTA0LoadAudio(night);
#else
    if (!initializing) {
        FTBL.EV_LoadCutsceneFromCurrentScene("WTA0");
        FTBL.EV_LoadAudio("WTA0_000", 0);
    }
#endif
    {
        Vector3 position = {0.0f, 0.0f, 0.0f};
        FTBL.scenApplyPosOrRotToChildId(room, 155, &position, 0, 3);
    }
#else
    Vector3 position{};
    EV_scenApplyPosOrRotToPartOf(room, 155, &position, nullptr, EventCharacterPartTransformMode::Set);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void WTA0LoadAudio(int night) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_LoadCutsceneFromCurrentScene("WTA0");
#endif
    FTBL.EV_LoadAudio("WTA0_000", 0);
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_AREA_WTA0_SLEEP)
#if defined(SHENMUE_EVENT_OVERLAY)
void MainCallback(void *data)
#else
void MainCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.ryoNotBusy()) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        RunWta0Main(data);
#else
        CheckWta0Sleep();
#endif
#else
    if (FTBL.ryoNotBusy() && shenTrySleepTrigger(&sleepBox)) {
        FTBL.SetPlayerControlEnabled(0);
        FTBL.EV_setHoldStatesFlags(0);
        mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(ryo)), 0xf002, MotionRegion::LowerBody);
        HLib::EnqueueTaskWithoutParameter(SleepRunCallback, 4, 0xb, static_cast<std::int32_t>(sleepTask.name));
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    UpdateWta0Room();
#else
    Vector3i rotation{0, 65172, 0};
    EV_scenApplyPosOrRotToPartOf(room, 152, nullptr, &rotation, EventCharacterPartTransformMode::Relative);
    EV_scenApplyPosOrRotToPartOf(room, 153, nullptr, &rotation, EventCharacterPartTransformMode::Relative);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void RunWta0Main(void *data) {
    CheckWta0Sleep();
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateWta0Room(void) {
    Vector3i rotation = {0, 65172, 0};
    FTBL.scenApplyPosOrRotToChildId(room, 152, 0, &rotation, 1);
    FTBL.scenApplyPosOrRotToChildId(room, 153, 0, &rotation, 1);
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void AreaWTA0Init() {
    initializing = 0;
}

const GameplayAreaDefinition areaWTA0GameplayDefinition{SHEN_NAME(WTA0), 0, AreaWTA0Init, AreaWTA0Main, AreaWTA0Cleanup};
} // namespace shenmue::s2::areas

#endif
