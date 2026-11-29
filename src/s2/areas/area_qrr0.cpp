#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_sleep_dc.h"
#include "s2/event_queued_dc.h"
#define ryo SHEN_NAME4('R', 'Y', 'O', '_')
extern unsigned int areaFlags;
extern int waking;
extern SleepTriggerBox sleepBox;
void AreaCleanup(int night);
void QRR0LoadAudio(int night);
void MainCallback(void *data);
void RunQrr0Main(void *data);
void PlaceReceptionActor(int selection);
void SetupQrr0Sleep(void);
void CheckQrr0Sleep(void);
void StartQrr0Sleep(unsigned int flags);
void SleepRunCallback(void *data);
void SleepBeginCallback(void);
void SleepAuthorCallback(void);
void SleepAfterAuthorCallback(void);
void WakeAuthorCallback(void);
void WakeAfterAuthorCallback(void);
void SleepCompleteCallback(void);
void SleepCancelCallback(void);
typedef struct Qrr0TaskData {
    unsigned short state, phase, flags, reserved06;
    HLibTaskCallback callback;
    int parameters[6];
} Qrr0TaskData;

#if defined(SHENMUE_AREA_QRR0_SLEEP)
int waking = 0;
SleepTriggerBox sleepBox = {{103.44999694824219f, 89.0f, 150.8699951171875f},
                            {110.62999725341797f, 89.0f, 150.8699951171875f, 103.44999694824219f, 90.0f, 155.52999877929688f},
                            {110.62999725341797f, 90.0f, 155.52999877929688f},
                            {107.12000274658203f, 90.41000366210938f, 155.36000061035156f},
                            0};
int sleepYaw = 49152;
shen_name actors[] = {SHEN_NAME4('C', 'L', 'J', '_'), SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('J', 'O', 'P', '_'), SHEN_NAME4('a', '3', '5', '8'), 0};
#endif
#else
#include "s2/areas/area_qrr0.hpp"
#include "s2/load_title.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/help.hpp"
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
#include "s2/save.hpp"
#include "s2/screen_film.hpp"
#include "s2/sleep_event.hpp"
#include "s2/snapshot.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"

#include <bit>
#endif
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
constexpr shen_name ryo{SHEN_NAME(RYO_)};
constexpr shen_name sleepTask{SHEN_NAME(inn_)};
constexpr shen_name actors[]{SHEN_NAME(CLJ_), SHEN_NAME(REN_), SHEN_NAME(JOP_), SHEN_NAME(a358), shen_name{}};
std::int32_t waking;
std::int32_t sleepYaw;
SleepTriggerBox sleepBox;
constexpr SleepTriggerBox authoredSleepBox{{103.44999694824219f, 89.0f, 150.8699951171875f},
                                           110.62999725341797f,
                                           {89.0f, 150.8699951171875f, 103.44999694824219f, 90.0f},
                                           155.52999877929688f,
                                           {110.62999725341797f, 90.0f, 155.52999877929688f},
                                           {107.12000274658203f, 90.41000366210938f, 155.36000061035156f},
                                           0};
struct MainWork {
    std::uint64_t state;
    HLib::TaskCallback callback;
    std::uint64_t reserved[3];
};
static_assert(sizeof(MainWork) == 0x28);
void SleepBeginCallback(void *);
void SleepAuthorCallback(void *);
void SleepAfterAuthorCallback(void *);
void WakeAuthorCallback(void *);
void WakeAfterAuthorCallback(void *);
void SleepCompleteCallback(void *);

void MainCallback(void *data);
void PlaceReceptionActor(std::int32_t selection);
void SleepRunCallback(void *data);
} // namespace

#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_AREA_QRR0_SLEEP)
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameters)
#else
void AreaQRR0Main(std::uint32_t startParameters)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(MainCallback, 4, 11, sizeof(Qrr0TaskData), TASK_EVNT);
    Qrr0TaskData *work = (Qrr0TaskData *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *task = HLib::EnqueueTaskWithParameter(MainCallback, 4, 0xb, sizeof(MainWork), SHEN_NAME(EVNT));
    auto *work = static_cast<MainWork *>(HLib::GetTaskParameter(task));
#endif
    work->state = 0;
#if defined(SHENMUE_EVENT_OVERLAY)
    work->phase = 0;
    work->flags = 0;
    work->reserved06 = 0;
#endif
    work->callback = MainCallback;
#if defined(SHENMUE_EVENT_OVERLAY)
    work->parameters[0] = 0;
    work->parameters[1] = 0;
    work->parameters[2] = 0;
    work->parameters[3] = 0;
    work->parameters[4] = 0;
    work->parameters[5] = 0;
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    SetupQrr0Sleep();
#else
    work->reserved[0] = work->reserved[1] = work->reserved[2] = 0;
    EV_GetShenmueFlag(0xff);
    AreaQRR0Cleanup(0, 0);
    sleepBox = authoredSleepBox;
    sleepYaw = 49152;
#endif
    FTBL.BeginPrimarySampleExecution(0);
    FTBL.BeginSecondarySampleExecution(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    if (!parameters && (g_entryPoint == 70 || g_entryPoint == 80)) {
        areaFlags |= 1;
        StartQrr0Sleep(8);
#else
    if (!startParameters && (g_entryPoint == 70 || g_entryPoint == 80)) {
        areaFlags |= 1U;
        if (g_entryPoint == 70) {
            waking = 1;
            SetLoadingPhaseFlags(GetLoadingPhaseFlags() | 1U);
        } else
            waking = 0;
        FTBL.SetPlayerControlEnabled(0);
        EV_setHoldStatesFlags(0);
        mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(ryo)), 0xf002, MotionRegion::LowerBody);
        HLib::Task *sleep = HLib::EnqueueTaskWithoutParameter(SleepRunCallback, 4, 0xb, static_cast<std::int32_t>(sleepTask.name));
        HLib::SetupTimedTask(sleep, 5);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    PlaceReceptionActor(FTBL.EV_GetShenmueFlag(397));
#else
    PlaceReceptionActor(EV_GetShenmueFlag(0x18d));
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int night)
#else
void AreaQRR0Cleanup(std::int32_t, std::uint32_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetMapModelDataDefaultVertexShader();
#else
    SetMapModelDataDefaultVertexShader();
#endif
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.PushGlobalLightingProgram();
    FTBL.CheckIsArgEquZero(1, 1);
#if defined(SHENMUE_EVENT_OVERLAY)
    QRR0LoadAudio(night);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void QRR0LoadAudio(int night) {}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_AREA_QRR0_SLEEP)
#if defined(SHENMUE_EVENT_OVERLAY)
void MainCallback(void *data)
#else
void MainCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.ryoNotBusy())
        RunQrr0Main(data);
#else
    if (ryoNotBusy() && shenTrySleepTrigger(&sleepBox)) {
        waking = 0;
        FTBL.SetPlayerControlEnabled(0);
        EV_setHoldStatesFlags(0);
        mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(ryo)), 0xf002, MotionRegion::LowerBody);
        HLib::EnqueueTaskWithoutParameter(SleepRunCallback, 4, 0xb, static_cast<std::int32_t>(sleepTask.name));
    }
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void RunQrr0Main(void *data) {
    CheckQrr0Sleep();
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void PlaceReceptionActor(int selection)
#else
void PlaceReceptionActor(std::int32_t selection)
#endif
{
#if !defined(SHENMUE_EVENT_OVERLAY)
    const shen_name marker{selection ? SHEN_NAME(rece) : SHEN_NAME(recw)};
#endif
    Vector3 position;
    Vector3i rotation;
#if defined(SHENMUE_EVENT_OVERLAY)
    shen_name markers[] = {SHEN_NAME4('r', 'e', 'c', 'w'), SHEN_NAME4('r', 'e', 'c', 'e')};
    FTBL.GetCharaPosition(markers[selection != 0], 0xffffffff, &position, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(markers[selection != 0], &rotation, 0x40000000);
    FTBL.EV_AT_SetPos(SHEN_NAME4('r', 'e', 'c', '_'), 0x78000000, &position);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('r', 'e', 'c', '_'), 0x78000000, &rotation, 0);
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('r', 'e', 'c', '_'));
#else
    EV_GetCharaPosition(marker, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(marker, &rotation, EventTransformFlags::World);
    EV_AT_SetPos(SHEN_NAME(rec_), EventTransformFlags::World | EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(SHEN_NAME(rec_), EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
    EnableScenarioCharacterDisplay(SHEN_NAME(rec_));
#endif
    if (selection)
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('t', 'a', 'p', '0'));
#else
        EnableScenarioCharacterDisplay(SHEN_NAME(tap0));
#endif
    else
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('t', 'a', 'p', '0'));
#else
        DisableScenarioCharacterDisplay(SHEN_NAME(tap0));
#endif
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_AREA_QRR0_SLEEP)
#if !defined(SHENMUE_EVENT_OVERLAY)
void SleepCancelCallback(void *) {
    FTBL.SetPlayerControlEnabled(1);
    EV_setHoldStatesFlags(1);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.HLib_DestroyCurrentTask();
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupQrr0Sleep(void) {}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void CheckQrr0Sleep(void) {
    if (shenTrySleepTrigger(&sleepBox)) {
        waking = 0;
        StartQrr0Sleep(0);
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void StartQrr0Sleep(unsigned int flags) {
    if (g_entryPoint == 70 && flags) {
        waking = 1;
        FTBL.SetLoadingPhaseFlagsTo(FTBL.GetLoadingPhaseFlags() | 1);
    } else
        waking = 0;
    DisableSleepControl();
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(ryo), 0xf002, 0);
    if (flags & 8)
        FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(SleepRunCallback, 4, 11, SLEEP_EVENT_TASK), 5);
    else
        FTBL.HLib_EnqueueTaskWithoutParameter(SleepRunCallback, 4, 11, SLEEP_EVENT_TASK);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepRunCallback(void *data)
#else
void SleepRunCallback(void *)
#endif
{
    if (waking) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.ST_LoadTitleFade();
#else
        ST_LoadTitleFade();
#endif
        FTBL.HLib_SetCurrentTaskTo(SleepBeginCallback);
    } else
#if defined(SHENMUE_EVENT_OVERLAY)
        QueueSleepCallback(SleepBeginCallback, SleepCancelCallback, 505, 2);
#else
        QueueSleepCallback(SleepBeginCallback, SleepCancelCallback, 505);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepBeginCallback(void)
#else
void SleepBeginCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    FTBL.spmFadeOut(0);
#else
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    spmFadeOut();
#endif
    FTBL.EV_FreeAuthorPak(1, "0204");
#if defined(SHENMUE_EVENT_OVERLAY)
    if (waking) {
#else
    if (waking)
#endif
        FTBL.EV_LoadCutsceneFromCurrentScene("0204A000");
#if defined(SHENMUE_EVENT_OVERLAY)
        QueueSleepPackageActors("SLEP", actors, WakeAuthorCallback);
    } else
        QueueSleepPackageActors("SLEP", actors, SleepAuthorCallback);
#else
    QueueSleepPackageActors("SLEP", actors, waking ? WakeAuthorCallback : SleepAuthorCallback);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepAuthorCallback(void)
#else
void SleepAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    shen_name authors[] = {SHEN_NAME4('S', 'L', 'P', '0'), SHEN_NAME4('S', 'L', 'P', '1')};
    shen_name selected = authors[FTBL.shenGetRandomInt32(2)];
    if (FTBL.EV_GetShenmueFlag(1115))
        selected = SHEN_NAME4('S', 'L', 'P', 'J');
    else if (FTBL.EV_GetShenmueFlag(1116))
        selected = SHEN_NAME4('S', 'L', 'P', 'R');
#else
    shen_name authors[]{SHEN_NAME(SLP0), SHEN_NAME(SLP1)};
    shen_name selected = authors[shenGetRandomInt32(2)];
    if (EV_GetShenmueFlag(0x45b))
        authors[0] = SHEN_NAME(SLPJ);
    else {
        if (EV_GetShenmueFlag(0x45c))
            selected = SHEN_NAME(SLPR);
        authors[0] = selected;
    }
#endif
    FTBL.EV_LoadCutsceneFromCurrentScene("0204A000");
#if defined(SHENMUE_EVENT_OVERLAY)
    QueueRandomSleepAuthor(&selected, 1, SleepAfterAuthorCallback, 0);
#else
    sleepEventData.flags = 0;
    sleepEventData.continuation = SleepAfterAuthorCallback;
    sleepCurrentAuthor = authors[shenGetRandomInt32(1)];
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
    Vector3 position = {-1000, -1000, -1000};
    FTBL.EV_AT_SetPos(SHEN_NAME4('a', '3', '5', '8'), 0x38000000, &position);
    ((void (*)(SleepContinuation, unsigned int))SelectBadEndingState)(WakeAuthorCallback, 4);
#else
    EV_AT_SetPos(SHEN_NAME(a358), EventTransformFlags::AllAxes, {-1000, -1000, -1000});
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
    shen_name authors[] = {SHEN_NAME4('W', 'U', 'P', '0'), SHEN_NAME4('W', 'U', 'P', '1')};
    shen_name selected = authors[FTBL.shenGetRandomInt32(2)];
    if (FTBL.EV_GetShenmueFlag(1117))
        selected = SHEN_NAME4('W', 'U', 'J', '0');
    else if (FTBL.EV_GetShenmueFlag(1118))
        selected = SHEN_NAME4('W', 'U', 'J', '2');
    else if (FTBL.EV_GetShenmueFlag(1119))
        selected = SHEN_NAME4('W', 'U', 'P', 'R');
    if (FTBL.EV_GetShenmueFlag(1086)) {
        int nights = FTBL.EV_GetPlayerFlag(15, 9), money;
        FTBL.DebugLogToFileRemoved("Day Count       : %d\n", nights);
        FTBL.EV_stepSetFlags(1086, 0);
        FTBL.EV_EventSetUpHelpIcon_0(33, 0);
        money = FTBL.GetPlayerStat(2);
        FTBL.DebugLogToFileRemoved("Yesterday Money : %d\n", money);
        money -= 38 * nights;
        if (money < 0)
            money = 0;
        FTBL.DebugLogToFileRemoved("Now       Money : %d\n", money);
        FTBL.SetPlayerStat(2, money);
        FTBL.EV_SetPlayerFlag(16, 9, 0);
        FTBL.SetHelpIconState();
#else
    shen_name authors[]{SHEN_NAME(WUP0), SHEN_NAME(WUP1)};
    shen_name selected = authors[shenGetRandomInt32(2)];
    if (EV_GetShenmueFlag(0x45d))
        authors[0] = SHEN_NAME(WUJ0);
    else if (EV_GetShenmueFlag(0x45e))
        authors[0] = SHEN_NAME(WUJ2);
    else {
        if (EV_GetShenmueFlag(0x45f))
            selected = SHEN_NAME(WUPR);
        authors[0] = selected;
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    QueueRandomSleepAuthor(&selected, 1, WakeAfterAuthorCallback, 0x101);
#else
    if (EV_GetShenmueFlag(0x43e)) {
        const std::uint32_t nights = static_cast<std::uint32_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 9));
        EV_stepSetFlags(0, 0x43e);
        EV_EventSetUpHelpIcon_0(0x21, 0);
        const std::int32_t remaining = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(GetPlayerStat(PlayerStatsId::Cash)) - 38U * nights);
        SetPlayerStat(PlayerStatsId::Cash, remaining >= 0 ? static_cast<std::uint32_t>(remaining) : 0U);
        EV_SetPlayerFlag(PlayerFlagWriteMode::Stat, 9, 0);
        SetHelpIconState();
    }
    sleepEventData.flags = 0x101;
    sleepEventData.continuation = WakeAfterAuthorCallback;
    sleepCurrentAuthor = authors[shenGetRandomInt32(1)];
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
    Vector3 position = {108.0199966430664f, 89.27999877929688f, 153.3f};
    Vector3i rotation = {0, 5880, 0};
#else
    using enum CameraState;
#endif
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_SetCharaControllerFlags(ryo, 1, 1);
    FTBL.EV_SetCharaControllerFlags(ryo, 2, 1);
    FTBL.EV_SetCharaControllerFlags(ryo, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(ryo), 71, 0, 0);
    FTBL.npcFree(SHEN_NAME4('C', 'L', 'J', '_'));
    FTBL.npcFree(SHEN_NAME4('R', 'E', 'N', '_'));
    FTBL.npcFree(SHEN_NAME4('J', 'O', 'P', '_'));
    FTBL.EV_AT_SetPos(ryo, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(ryo, 0x38000000, &rotation, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(ryo), 0xf002, 0);
    QueueSleepMemo(SleepCompleteCallback, 1);
#else
    EV_SetCharaControllerFlags(ryo, CCMF_UpdateHeight, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(ryo, CCMF_ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(ryo, CCMF_UpdateHeight | CCMF_ApplyGravity, NpcCharacterControllerState::Enabled);
    mtwkSetRegionFlag(FindMotionWork(ctrlGetScenarioChara(ryo)), 71, 0, MotionRegion::LowerBody);
    EV_npcFree(actors[0]);
    EV_npcFree(actors[1]);
    EV_npcFree(actors[2]);
    EV_AT_SetPos(ryo, EventTransformFlags::AllAxes, {108.0199966430664f, 89.27999877929688f, 153.3f});
    EV_AT_SetAngY(ryo, EventTransformFlags::AllAxes, {0, 5880, 0});
    mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(ryo)), 0xf002, MotionRegion::LowerBody);
    sleepEventData.flags = 1;
    sleepEventData.continuation = SleepCompleteCallback;
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    RefreshPadTask(2, 1);
    FTBL.HLib_SetCurrentTaskTo(SleepMemoWaitCallback);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepCompleteCallback(void)
#else
void SleepCompleteCallback(void *)
#endif
{
    FreeSleepPackageActors();
    FTBL.EV_LoadCutsceneFromCurrentScene("QRR0");
    FTBL.BeginPrimarySampleExecution(0);
    FTBL.BeginSecondarySampleExecution(0);
    FTBL.EV_LoadAudio("QRR0_000", 0);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_spmBeginSampleExecute(0);
#else
    EV_spmBeginSampleExecute();
#endif
    FTBL.EV_FreeAuthorPak(0, "0204");
#if defined(SHENMUE_EVENT_OVERLAY)
    EnableSleepControl();
#else
    FTBL.SetPlayerControlEnabled(1);
    EV_setHoldStatesFlags(1);
#endif
    FTBL.EV_NPC_NewLoadSw_0(1);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.DebugLogToFileRemoved("SleepEvent_Exit2\n");
#endif
    FTBL.HLib_DestroyCurrentTask();
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepCancelCallback(void) {
    EnableSleepControl();
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.DebugLogToFileRemoved("SleepEvent_Exit\n");
    FTBL.HLib_DestroyCurrentTask();
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void AreaQRR0Init() {
    waking = 0;
}

const GameplayAreaDefinition areaQRR0GameplayDefinition{SHEN_NAME(QRR0), 0, AreaQRR0Init, AreaQRR0Main, AreaQRR0Cleanup};
} // namespace shenmue::s2::areas

#endif
