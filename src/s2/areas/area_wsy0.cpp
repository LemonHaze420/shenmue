#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_sleep_dc.h"
#include "s2/event_queued_dc.h"
typedef struct Colour {
    float x, y, z, w;
} Colour;
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define BIKE SHEN_NAME4('b', 'i', 'k', 'e')
#define TNZ SHEN_NAME4('T', 'N', 'Z', '_')
#define WSY0 SHEN_NAME4('W', 'S', 'Y', '0')
#define WSYS SHEN_NAME4('w', 's', 'y', 's')
extern unsigned int areaFlags;

extern SleepTriggerBox sleepBox;
typedef struct MainWork {
    unsigned short state, phase, flags, reserved06;
    HLibTaskCallback callback;
    int reserved[6];
} MainWork;
typedef void (*AreaBaseCallback)(unsigned int *);
void AreaBaseSetCallback(int, AreaBaseCallback);
void MainCallback(void *);
void AreaCleanup(int);
void ApplyCurrentStreetLighting(void);
void ApplyStreetLighting(int);
void StreetLightCallback(void *);
void LoadStreetAudio(int);
void UpdateFans(void);
void QueueMoveRyo(void);
void MoveRyoCallback(void *);
void MoveCompleteCallback(void *);
void RunSleepCheck(void *);
void CheckBedroom(void);
void UpdateBike(void);
int IsBedroomSearchTarget(shen_name);
void SetBedroomSearchTargets(int);
void PlaceCharacter(shen_name, const Vector3 *, int);
void RequestCharacterMotion(shen_name, unsigned int);
void SwitchCallback(unsigned int *);
void BeginSwitch(void);
void SwitchBeginCallback(void *);
void SwitchToggleCallback(void *);
void SwitchRestoreCallback(void *);
void SetRoomLighting(int);
void ApplyCurrentRoomLighting(void);
void SetupSleep(void);
void CheckSleep(void);
void StartSleep(unsigned int);
void SleepRunCallback(void *);
void SleepPackageCallback(void);
void SleepAuthorCallback(void);
void SleepAfterAuthorCallback(void);
void WakeAuthorCallback(void);
void WakeAfterAuthorCallback(void);
void SleepCompleteCallback(void);
void SleepCancelCallback(void);

#else
#include "s2/areas/area_wsy0.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/field_collision.hpp"
#include "s2/flag.hpp"
#include "s2/hlib.hpp"
#include "s2/inventory.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/memo.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/screen_film.hpp"
#include "s2/search.hpp"
#include "s2/sleep_event.hpp"
#include "s2/snapshot.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include "s2/weather.hpp"

namespace shenmue::s2::areas {
namespace {
constexpr shen_name ryo{SHEN_NAME(RYO_)};
constexpr shen_name bike{SHEN_NAME(bike)};
constexpr shen_name sleepTask{SHEN_NAME(inn_)};
constexpr Vector4 nightLighting{.2f, .1f, .1f, .14f};
constexpr Vector4 storyWakeLighting{.2f, .6f, .6f, .6f};
constexpr Vector4 wakeLighting{.2f, .1f, .1f, .1f};
constexpr shen_name sleepActors[]{SHEN_NAME(JOP_), shen_name{}};
struct SearchTargetMask {
    std::uint32_t name, mask;
};
constexpr SearchTargetMask excludedSearchTargets[]{{0x00425645, 0x00ffffff}, {}};
constexpr std::uint32_t searchTargets[]{0x00425645, 0x3730414d, 0x3830414d, 0x3930414d, 0x3031414d, 0x3131414d, 0x3330344d, 0x3231394d, 0x3230394d, 0x3130384d,
    0x3530314d, 0x3630324d, 0x3531364d, 0x3430344d, 0};
constexpr SleepTriggerBox authoredSleepBox{{60.76530075073242f, 101.0f, 118.20600128173828f}, 63.95090103149414f,
    {101.0f, 118.20600128173828f, 60.76530075073242f, 103.25830078125f}, 123.14399719238281f, {63.95090103149414f, 103.25830078125f, 123.14399719238281f},
    {63.099998474121094f, 101.80999755859375f, 118.63999938964844f}, 0};
SleepTriggerBox sleepBox;
std::int32_t insideBedroom;
std::int32_t initializing;
std::int32_t lightFrames;
std::int32_t sleepYaw;
Vector3 switchPreviousPosition;
struct MainWork {
    std::uint64_t state;
    HLib::TaskCallback callback;
    std::uint64_t reserved[3];
};
static_assert(sizeof(MainWork) == 0x28);
void SleepPackageCallback(void *);
void SleepAuthorCallback(void *);
void SleepAfterAuthorCallback(void *);
void WakeAuthorCallback(void *);
void WakeAfterAuthorCallback(void *);
void SleepCompleteCallback(void *);
void SwitchBeginCallback(void *);
void SwitchToggleCallback(void *);
void SwitchRestoreCallback(void *);

void UpdateBike();
void ApplyStreetLighting(std::int32_t night);
void ApplyCurrentStreetLighting(std::uint32_t *);
void SetBedroomSearchTargets(std::int32_t enabled);
void CheckBedroom();
void StreetLightCallback(void *);
void SleepCancelCallback(void *);
void SleepRunCallback(void *);
void SleepPackageCallback(void *);
void SleepAuthorCallback(void *);
void SleepAfterAuthorCallback(void *);
void WakeAuthorCallback(void *);
void WakeAfterAuthorCallback(void *);
void SleepCompleteCallback(void *);
void MoveCompleteCallback(void *);
void MoveRyoCallback(void *);
void QueueMoveRyo();
void SwitchBeginCallback(void *);
void SwitchToggleCallback(void *);
void SwitchRestoreCallback(void *);
void SwitchCallback(std::uint32_t *);
void MainCallback(void *);
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH))
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
static char insideBedroom = -1;
#else
static char insideBedroom;
static int initializing;
static int lightFrames;
shen_name searchTargets[] = {0x00425645, 0x3730414d, 0x3830414d, 0x3930414d, 0x3031414d, 0x3131414d, 0x3330344d, 0x3231394d, 0x3230394d, 0x3130384d, 0x3530314d,
    0x3630324d, 0x3531364d, 0x3430344d, 0};
struct SearchTargetMask {
    unsigned int name, mask;
} excludedSearchTargets[] = {{0x00425645, 0x00ffffff}, {0, 0}};
#endif
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH))
void AreaMain(unsigned int parameters) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(MainCallback, 4, 11, sizeof(MainWork), TASK_EVNT);
    MainWork *work = (MainWork *)FTBL.HLib_GetTaskParameter(task);
#else
    HLibTask *task;
    MainWork *work;
    initializing = 1;
    task = FTBL.HLib_EnqueueTaskWithParameter(MainCallback, 4, 11, sizeof(MainWork), TASK_EVNT);
    work = (MainWork *)FTBL.HLib_GetTaskParameter(task);
#endif
    work->state = 0;
    work->phase = 0;
    work->flags = 0;
    work->reserved06 = 0;
    work->callback = MainCallback;
    work->reserved[0] = 0;
    work->reserved[1] = 0;
    work->reserved[2] = 0;
    work->reserved[3] = 0;
    work->reserved[4] = 0;
    work->reserved[5] = 0;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    insideBedroom = -1;
#endif
    AreaBaseSetCallback(1, SwitchCallback);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    FTBL.EV_SetWeatherInstruction(0x780, 0);
#else
    AreaBaseSetCallback(2, (AreaBaseCallback)ApplyCurrentStreetLighting);
    ApplyCurrentStreetLighting();
    FTBL.EV_SetWeatherInstruction(0x780, 1);
#endif
    FTBL.EV_SetWeatherInstruction(12, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.AssignLightParams(1, 1);
#endif
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.AssignLightProgram(0);
    FTBL.AssignLightProgram(2);
    FTBL.SetupLightConfig();
    FTBL.SetScenarioCharacterDrawControl(RYO, 2, 0, 0.0f);
    ApplyCurrentRoomLighting();
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.AddInventoryItem(0x45, 1, 0);
#endif
    SetupSleep();
    CheckBedroom();
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (g_entryPoint == 79) {
#else
    if (!parameters && g_entryPoint == 79) {
#endif
        areaFlags |= 1;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.SetSceneInfos(g_actNumber, g_currentMap, 1);
#endif
        StartSleep(8);
    }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    initializing = 0;
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH))
void AreaCleanup(int night) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    LoadStreetAudio(night);
#else
    if (!night)
        ApplyStreetLighting(0);
    else {
        FTBL.HLib_EnqueueTaskWithoutParameter(StreetLightCallback, 4, 13, WSYS);
        lightFrames = 0;
    }
    if (!initializing)
        LoadStreetAudio(night);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) ||                                                                                                                         \
    (defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH)) && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(SHENMUE_EVENT_OVERLAY)
void ApplyCurrentStreetLighting(void)
#else
void ApplyCurrentStreetLighting(std::uint32_t *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(255))
        ApplyStreetLighting(1);
    else
        ApplyStreetLighting(0);
#else
    ApplyStreetLighting(EV_GetShenmueFlag(0xff) != 0);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) ||                                                                                                                         \
    (defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH)) && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(SHENMUE_EVENT_OVERLAY)
void ApplyStreetLighting(int night)
#else
void ApplyStreetLighting(std::int32_t night)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (night) {
        Colour colour = {.2f, .1f, .1f, .14f};
        FTBL.SetDefaultVSByIndex(1);
        FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '1'));
        FTBL.UpdateGlobalLighting((float *)&colour);
        FTBL.AssignLightProgram(1);
        FTBL.SetObjectFlagByIndex(3, 1);
    } else {
        FTBL.SetDefaultVSByIndex(1);
        FTBL.AssignLightParams(1, 1);
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.SetObjectFlagByIndex(3, 0);
    }
    UpdateBike();
#else
    SetDefaultVSByIndex(1);
    if (night) {
        EV_lightLoad(SHEN_NAME(0001));
        UpdateGlobalLighting(nightLighting);
        AssignLightProgram(1);
    } else {
        EV_AssignLightParams(1, 1);
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    }
    EV_SetObjectFlagByIndex(3, night ? 1 : 0);
    UpdateBike();
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) ||                                                                                                                         \
    (defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH)) && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(SHENMUE_EVENT_OVERLAY)
void StreetLightCallback(void *data)
#else
void StreetLightCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Colour colour = {.2f, .1f, .1f, .14f};
    if (lightFrames < 100 && (lightFrames & 3) == 0) {
        float fraction = (float)lightFrames / 100.0f;
        float remaining = 1.0f - fraction;
        colour.y = fraction * colour.y + remaining * .16f * 2;
        colour.z = fraction * colour.z + remaining * .14f * 2;
        colour.w = fraction * colour.w + remaining * .16f * 2;
        FTBL.SetDefaultVSByIndex(1);
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.SetLightEntryIndex(12, 1 - FTBL.EV_GetPlayerFlag(11, 1120));
        FTBL.UpdateGlobalLighting((float *)&colour);
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.AssignLightProgram(1);
    }
    if (lightFrames == 100) {
        FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '1'));
        FTBL.UpdateGlobalLighting((float *)&colour);
        FTBL.AssignLightProgram(1);
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetLightEntryIndex(12, 1 - FTBL.EV_GetPlayerFlag(11, 1120));
        FTBL.HLib_DestroyCurrentTask();
    }
    lightFrames++;
#else
    Vector4 colour = nightLighting;
    if (lightFrames < 100 && (lightFrames & 3) == 0) {
        const float fraction = static_cast<float>(lightFrames) / 100.0f;
        const float green = (1.0f - fraction) * .16f + (1.0f - fraction) * .16f;
        colour.z = ((1.0f - fraction) * .14f + (1.0f - fraction) * .14f) + fraction * .1f;
        colour.y = fraction * .1f + green;
        colour.w = fraction * .14f + green;
        SetDefaultVSByIndex(1);
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        EV_SetIndexForLightEntry(12, 1 - static_cast<std::int32_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1120)));
        UpdateGlobalLighting(colour);
        CheckIsArgEquZero(1);
        AssignLightProgram(1);
    }
    if (lightFrames == 100) {
        EV_lightLoad(SHEN_NAME(0001));
        UpdateGlobalLighting(colour);
        AssignLightProgram(1);
        CheckIsArgEquZero(1);
        EV_SetIndexForLightEntry(12, 1 - static_cast<std::int32_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1120)));
        HLib::DestroyCurrentTask();
    }
    ++lightFrames;
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH))
void LoadStreetAudio(int night) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_LoadAudio("WSY0_000", 0);
#else
    FTBL.EV_LoadCutsceneFromCurrentScene("WSY0");
    FTBL.EV_LoadAudio("WSY0_000", 0);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH)))
#if defined(SHENMUE_EVENT_OVERLAY)
void MainCallback(void *data)
#else
void MainCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.ryoNotBusy())
        RunSleepCheck(data);
    UpdateFans();
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    QueueMoveRyo();
#endif
#else
    if (ryoNotBusy()) {
        if (shenTrySleepTrigger(&sleepBox)) {
            SetPlayerControlEnabled(0);
            EV_setHoldStatesFlags(0);
            mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(ryo)), 0xf002, MotionRegion::LowerBody);
            HLib::EnqueueTaskWithoutParameter(SleepRunCallback, 4, 0xb, static_cast<std::int32_t>(sleepTask.name));
        }
        CheckBedroom();
    }
    const Vector3i rotation{57344, 1092, 0};
    EV_AT_SetAngY(SHEN_NAME(fun0), EventTransformFlags::Relative | EventTransformFlags::Y, rotation);
    EV_AT_SetAngY(SHEN_NAME(fun2), EventTransformFlags::Relative | EventTransformFlags::X, rotation);
    QueueMoveRyo();
    SetScenarioCharacterDrawControl(SHEN_NAME(RCKO), 2, 0);
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH))
void UpdateFans(void) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    Vector3i rotation = {8192, 1092, 0};
#else
    Vector3i rotation = {57344, 1092, 0};
#endif
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('f', 'u', 'n', '0'), 0x90000000, &rotation, 0);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('f', 'u', 'n', '2'), 0xa0000000, &rotation, 0);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) ||                                                                                                                         \
    (defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH)) && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueMoveRyo(void)
#else
void QueueMoveRyo()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.ryoNotBusy()) {
        int move = 0;
        Vector3 position;
        FTBL.GetCharaPosition(RYO, -1, &position, 0);
        if (FTBL.EV_GetShenmueFlag(0x48b) && position.x > 63.5f && position.x < 66.3f && position.z > 121.5f && position.z < 123.1f && position.y > 98.1f &&
            position.y < 98.3f) {
            FTBL.EV_stepSetFlags(0x48b, 0);
            move = 1;
        }
        if (FTBL.EV_GetShenmueFlag(0x48c)) {
            FTBL.EV_stepSetFlags(0x48c, 0);
            move = 1;
        }
        if (move == 1) {
            HLibTask *task;
            FTBL.SetPlayerControlEnabled(0);
            FTBL.SetPlayerGameFlags(31, 0);
            FTBL.SetScreenFilmFade(20, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(MoveRyoCallback, 6, 13, SHEN_NAME4('t', 'n', 'r', 'm')), 20);
        }
        if (FTBL.EV_GetShenmueFlag(0x48a)) {
            FTBL.EV_stepSetFlags(0x48a, 0);
            FTBL.InitiateCleanupForSceneChara(TNZ);
            FTBL.DebugLogToFileRemoved("EV_FREETALK_RESET\n");
        }
    }
#else
    if (!ryoNotBusy())
        return;
    std::int32_t move = 0;
    Vector3 position;
    EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    if (EV_GetShenmueFlag(0x48b) && position.x > 63.5f && position.x < 66.3f && position.z > 121.5f && static_cast<double>(position.z) < 123.1 &&
        static_cast<double>(position.y) > 98.1 && static_cast<double>(position.y) < 98.3) {
        EV_stepSetFlags(0, 0x48b);
        move = 1;
    }
    if (EV_GetShenmueFlag(0x48c))
        EV_stepSetFlags(0, 0x48c);
    else if (move != 1) {
        if (EV_GetShenmueFlag(0x48a)) {
            EV_stepSetFlags(0, 0x48a);
            InitiateCleanupForSceneChara(SHEN_NAME(TNZ_));
        }
        return;
    }
    SetPlayerControlEnabled(0);
    SetPlayerGameFlags(PlayerGameFlagMode::EnableAreaControl, nullptr);
    SetScreenFilmFade(20, 0, 0, 0, 0, 255, 0, 0, 0);
    HLib::Task *task = HLib::EnqueueTaskWithoutParameter(MoveRyoCallback, 6, 0xd, static_cast<std::int32_t>(SHEN_NAME(tnrm)));
    HLib::SetupTimedTask(task, 20);
    if (EV_GetShenmueFlag(0x48a)) {
        EV_stepSetFlags(0, 0x48a);
        InitiateCleanupForSceneChara(SHEN_NAME(TNZ_));
    }
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) ||                                                                                                                         \
    (defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH)) && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(SHENMUE_EVENT_OVERLAY)
void MoveRyoCallback(void *data)
#else
void MoveRyoCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position = {64.9f, 98.2f, 120.2f};
    Vector3i rotation = {0, 14563, 0};
    FTBL.EV_AT_SetPos(RYO, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(RYO, 0x38000000, &rotation, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf002, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 0, 0);
    FTBL.SetScreenFilmFade(20, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.InitiateCleanupForSceneChara(TNZ);
    FTBL.SetPlayerGameFlags(30, 0);
    FTBL.HLib_SetCurrentTaskTo(MoveCompleteCallback);
    FTBL.HLib_SetupTaskDelay(20);
#else
    using enum CameraState;
    EV_AT_SetPos(ryo, EventTransformFlags::AllAxes, {64.900002f, 98.199997f, 120.2f});
    EV_AT_SetAngY(ryo, EventTransformFlags::AllAxes, {0, 14563, 0});
    mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(ryo)), 0xf002, MotionRegion::LowerBody);
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    mtwkSetExtraFlag(FindMotionWork(ctrlGetScenarioChara(ryo)), 17, 0);
    mtwkSetRegionFlag(FindMotionWork(ctrlGetScenarioChara(ryo)), 71, 0, MotionRegion::LowerBody);
    SetScreenFilmFade(20, 255, 0, 0, 0, 0, 0, 0, 0);
    InitiateCleanupForSceneChara(SHEN_NAME(TNZ_));
    SetPlayerGameFlags(PlayerGameFlagMode::DisableAreaControl, nullptr);
    HLib::SetCurrentTaskTo(MoveCompleteCallback);
    HLib::SetupTaskDelay(20);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) ||                                                                                                                         \
    (defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH)) && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(SHENMUE_EVENT_OVERLAY)
void MoveCompleteCallback(void *data)
#else
void MoveCompleteCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetPlayerControlEnabled(1);
    FTBL.HLib_DestroyCurrentTask();
#else
    SetPlayerControlEnabled(1);
    HLib::DestroyCurrentTask();
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH))
void RunSleepCheck(void *data) {
    CheckSleep();
    CheckBedroom();
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH)))
#if defined(SHENMUE_EVENT_OVERLAY)
void CheckBedroom(void)
#else
void CheckBedroom()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 first = {64.377602f, 101.0f, 118.2098f}, second = {60.815498f, 102.0f, 123.1519f}, position;
    FTBL.GetCharaPosition(RYO, -1, &position, 0);
    if (FTBL.TestCharaPositionWithinRange(RYO, &first, &second, 0) && first.y < position.y && position.y < second.y) {
        int parameters[2];
        if (insideBedroom == 1)
            return;
        parameters[0] = 1;
        parameters[1] = 0;
        FTBL.camCtrlUtil(17, (int)parameters);
        SHENMUE_EVENT_BOUNDARY();
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        SetBedroomSearchTargets(1);
        SHENMUE_EVENT_BOUNDARY();
#endif
        insideBedroom = 1;
        return;
    }
    if (insideBedroom) {
        int parameters[2];
        parameters[0] = 0;
        parameters[1] = 0;
        FTBL.camCtrlUtil(17, (int)parameters);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        SetBedroomSearchTargets(0);
#endif
        FTBL.EV_EnableCharacterDisplay(RYO);
        SHENMUE_EVENT_BOUNDARY();
        insideBedroom = 0;
    }
#else
    const Vector3 first{64.377602f, 101.0f, 118.2098f};
    const Vector3 second{60.815498f, 102.0f, 123.1519f};
    Vector3 position;
    EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    if (TestCharaPositionWithinRange(ryo, &first, &second, shen_name{}) && position.y > first.y && second.y > position.y) {
        if (insideBedroom != 1) {
            CameraUtilityParameters parameters{1, 0};
            camCtrlUtil(CameraUtilityMode::ForceSearchCam, reinterpret_cast<std::intptr_t>(&parameters));
            SetBedroomSearchTargets(1);
            insideBedroom = 1;
        }
    } else if (insideBedroom) {
        CameraUtilityParameters parameters{0, 0};
        camCtrlUtil(CameraUtilityMode::ForceSearchCam, reinterpret_cast<std::intptr_t>(&parameters));
        SetBedroomSearchTargets(0);
        EnableScenarioCharacterDisplay(ryo);
        insideBedroom = 0;
    }
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) ||                                                                                                                         \
    (defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH)) && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateBike(void)
#else
void UpdateBike()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(17) && !FTBL.EV_GetShenmueFlag(0x430)) {
        if (FTBL.DoesScenarioCharacterExist(BIKE)) {
            FTBL.EV_EnsureCharacterDraw(BIKE);
            FTBL.EV_EnableCharacterDisplay(BIKE);
            FTBL.ToggleFlagOnFieldEntity(BIKE, 1);
        }
    } else if (FTBL.DoesScenarioCharacterExist(BIKE)) {
        FTBL.EV_DisableCharacterDisplay(BIKE);
        FTBL.EV_ToggleCharacterFlag(BIKE);
        FTBL.ToggleFlagOnFieldEntity(BIKE, 0);
    }
#else
    if (!EV_GetShenmueFlag(0x11) || EV_GetShenmueFlag(0x430)) {
        if (DoesScenarioCharacterExist(bike)) {
            DisableScenarioCharacterDisplay(bike);
            ToggleScenarioCharacterFlag(bike);
            ToggleFlagOnFieldEntity(bike, 0);
        }
    } else if (DoesScenarioCharacterExist(bike)) {
        EnsureScenarioCharacterDraw(bike);
        EnableScenarioCharacterDisplay(bike);
        ToggleFlagOnFieldEntity(bike, 1);
    }
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH)) && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
int IsBedroomSearchTarget(shen_name name) {
    struct SearchTargetMask *excluded = excludedSearchTargets;
    for (; excluded->name; excluded++) {
        if (excluded->name == (name & excluded->mask))
            return 0;
    }
    return 1;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) ||                                                                                                                         \
    (defined(SHENMUE_EVENT_OVERLAY) && (!defined(SHENMUE_AREA_WSY0_SLEEP) && !defined(SHENMUE_AREA_WSY0_SWITCH)) && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(SHENMUE_EVENT_OVERLAY)
void SetBedroomSearchTargets(int enabled)
#else
void SetBedroomSearchTargets(std::int32_t enabled)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    shen_name *target = searchTargets;
    for (; *target; target++) {
        if (IsBedroomSearchTarget(*target))
            FTBL.srchSetTargetEnabled(*target, enabled);
    }
#else
    for (const std::uint32_t *target = searchTargets; *target; ++target) {
        const SearchTargetMask *excluded = excludedSearchTargets;
        while (excluded->name && excluded->name != (*target & excluded->mask))
            ++excluded;
        if (!excluded->name)
            srchSetTargetEnabled(shen_name{*target}, enabled);
    }
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SWITCH))
static Vector3 switchPreviousPosition;
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SWITCH))
void PlaceCharacter(shen_name character, const Vector3 *position, int yaw) {
    Vector3i rotation;
    rotation.x = 0;
    rotation.y = yaw;
    rotation.z = 0;
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(character), 71, 0, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(character), 0);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(character), 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 17, 0);
    FTBL.EV_AT_SetPos(character, 0x38000000, position);
    FTBL.EV_AT_SetAngY_0(character, 0x38000000, &rotation, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SWITCH))
void RequestCharacterMotion(shen_name character, unsigned int motion) {
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(character), 71, 0, 0);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(character), 0, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(character), 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(character), motion, 0);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SWITCH)))
#if defined(SHENMUE_EVENT_OVERLAY)
void SwitchCallback(unsigned int *parameters)
#else
void SwitchCallback(std::uint32_t *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetPlayerControlEnabled(0);
    BeginSwitch();
#else
    SetPlayerControlEnabled(0);
    Vector3 location;
    location.z = .68924999f;
    Vector3 offset{-.35218000411987305f, -1.2051199674606323f, .68924999f};
    Vector3i rotation{0, 50973, 0};
    EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &switchPreviousPosition, EventTransformFlags::Local);
    RetrieveSearchFlagFromPtr(location);
    mtwkUpdateWithPosition(FindMotionWork(ctrlGetScenarioChara(ryo)), &location, 1);
    EV_SetCharaControllerFlags(ryo, CCMF_UpdateHeight, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(ryo, CCMF_ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(ryo, CCMF_UpdateHeight | CCMF_ApplyGravity, NpcCharacterControllerState::Disabled);
    scenApplyTransRot(&location, &rotation, &offset);
    mtwkSetRegionFlag(FindMotionWork(ctrlGetScenarioChara(ryo)), 71, 0, MotionRegion::LowerBody);
    mtwkSetFrameTime(FindMotionWork(ctrlGetScenarioChara(ryo)), 0, MotionRegion::LowerBody);
    mtwkSetRequestedRootMode(FindMotionWork(ctrlGetScenarioChara(ryo)), 0);
    mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(ryo)), 0x2d03, MotionRegion::LowerBody);
    mtwkSetRegionEvalTime(FindMotionWork(ctrlGetScenarioChara(ryo)), 60, MotionRegion::LowerBody);
    mtwkSetRegionFlag(FindMotionWork(ctrlGetScenarioChara(ryo)), 71, 0, MotionRegion::LowerBody);
    mtwkSetRequestedRootMode(FindMotionWork(ctrlGetScenarioChara(ryo)), 0);
    mtwkSetFrameTime(FindMotionWork(ctrlGetScenarioChara(ryo)), 0, MotionRegion::LowerBody);
    mtwkSetExtraFlag(FindMotionWork(ctrlGetScenarioChara(ryo)), 17, 0);
    EV_AT_SetPos(ryo, EventTransformFlags::AllAxes, offset);
    EV_AT_SetAngY(ryo, EventTransformFlags::AllAxes, rotation);
    DisableScenarioCharacterDisplay(ryo);
    HLib::EnqueueTaskWithoutParameter(SwitchBeginCallback, 4, 0xd, static_cast<std::int32_t>(SHEN_NAME(wsys)));
    HLib::SetupTaskDelay(1);
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SWITCH))
void BeginSwitch(void) {
    Vector3 location, offset = {-.35218f, -1.20512f, .68925f};
    Vector3i rotation = {0, 50973, 0};
    Vector3 position = offset;
    SHENMUE_EVENT_BOUNDARY();
    FTBL.DebugLogToFileRemoved("PUSH LIGHT\n");
    FTBL.GetCharaPosition(RYO, -1, &switchPreviousPosition, 0);
    {
        register shen_name player __asm__("r9") = RYO;
        FTBL.RetrieveSearchFlagFromPtr(&location);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(player), &location, 1);
        FTBL.EV_SetCharaControllerFlags(player, 1, 0);
        FTBL.EV_SetCharaControllerFlags(player, 2, 0);
        FTBL.EV_SetCharaControllerFlags(player, 3, 0);
        SHENMUE_EVENT_BOUNDARY();
    }
    FTBL.ApplyScenarioTranslationAndRotation(&location, &rotation, &position);
    RequestCharacterMotion(RYO, 0x2d03);
    FTBL.SetMotionRegionEvalTime(FTBL.scenFindMotionwork(RYO), 60, 0);
    PlaceCharacter(RYO, &position, rotation.y);
    FTBL.EV_DisableCharacterDisplay(RYO);
    FTBL.HLib_EnqueueTaskWithoutParameter(SwitchBeginCallback, 4, 13, WSYS);
    FTBL.HLib_SetupTaskDelay(1);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SWITCH)))
#if defined(SHENMUE_EVENT_OVERLAY)
void SwitchBeginCallback(void *data)
#else
void SwitchBeginCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EVS_LoopCamera(1300, RYO, RYO);
    FTBL.EV_EnableCharacterDisplay(RYO);
    FTBL.HLib_SetCurrentTaskTo(SwitchToggleCallback);
    FTBL.HLib_SetupTaskDelay(30);
#else
    EVS_LoopCamera(1300, ryo, ryo);
    EnableScenarioCharacterDisplay(ryo);
    HLib::SetCurrentTaskTo(SwitchToggleCallback);
    HLib::SetupTaskDelay(30);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SWITCH)))
#if defined(SHENMUE_EVENT_OVERLAY)
void SwitchToggleCallback(void *data)
#else
void SwitchToggleCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    unsigned int light = FTBL.EV_GetPlayerFlag(11, 1120);
    SetRoomLighting(light ^ 1);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.Loop3DSoundEffect(0xa45);
#endif
    FTBL.EV_SetPlayerFlag(12, 1120, light ^ 1);
    FTBL.HLib_SetCurrentTaskTo(SwitchRestoreCallback);
    FTBL.HLib_SetupTaskDelay(60);
#else
    const std::int32_t light = static_cast<std::int32_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1120));
    SetDefaultVSByIndex(2);
    SetDefaultVS();
    EV_SetIndexForLightEntry(12, light == 1 ? 1 : 0);
    AssignLightProgram(2);
    SetupLightConfig();
    Loop3DSoundEffect(0xa45);
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1120, light ^ 1);
    HLib::SetCurrentTaskTo(SwitchRestoreCallback);
    HLib::SetupTaskDelay(60);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SWITCH)))
#if defined(SHENMUE_EVENT_OVERLAY)
void SwitchRestoreCallback(void *data)
#else
void SwitchRestoreCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position;
    FTBL.GetCharaPosition(RYO, -1, &position, 0);
    position.y = switchPreviousPosition.y;
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 0, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(RYO), 0);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(RYO), 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 17, 0);
    FTBL.EV_AT_SetPos(RYO, 0x38000000, &position);
    FTBL.EV_SetCharaControllerFlags(RYO, 2, 1);
    FTBL.EV_SetCharaControllerFlags(RYO, 3, 1);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(RYO), 0, 0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.HLib_DestroyCurrentTask();
#else
    using enum CameraState;
    Vector3 position;
    EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    position.y = switchPreviousPosition.y;
    mtwkSetRegionFlag(FindMotionWork(ctrlGetScenarioChara(ryo)), 71, 0, MotionRegion::LowerBody);
    mtwkSetRequestedRootMode(FindMotionWork(ctrlGetScenarioChara(ryo)), 0);
    mtwkSetFrameTime(FindMotionWork(ctrlGetScenarioChara(ryo)), 0, MotionRegion::LowerBody);
    mtwkSetExtraFlag(FindMotionWork(ctrlGetScenarioChara(ryo)), 17, 0);
    EV_AT_SetPos(ryo, EventTransformFlags::AllAxes, position);
    EV_SetCharaControllerFlags(ryo, CCMF_ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(ryo, CCMF_UpdateHeight | CCMF_ApplyGravity, NpcCharacterControllerState::Enabled);
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    mtwkUpdateWithPosition(FindMotionWork(ctrlGetScenarioChara(ryo)), nullptr, 0);
    SetPlayerControlEnabled(1);
    HLib::DestroyCurrentTask();
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SWITCH))
void SetRoomLighting(int light) {
    if (!light) {
        FTBL.SetDefaultVSByIndex(2);
        FTBL.SetDefaultVS();
        FTBL.SetLightEntryIndex(12, 1);
        FTBL.AssignLightProgram(2);
        FTBL.SetupLightConfig();
    } else {
        FTBL.SetDefaultVSByIndex(2);
        FTBL.SetDefaultVS();
        FTBL.SetLightEntryIndex(12, 0);
        FTBL.AssignLightProgram(2);
        FTBL.SetupLightConfig();
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SWITCH))
void ApplyCurrentRoomLighting(void) {
    SetRoomLighting(FTBL.EV_GetPlayerFlag(11, 1120));
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SLEEP))
SleepTriggerBox sleepBox = {
    {60.76530075073242f, 101.0f, 118.20600128173828f},
    {63.95090103149414f, 101.0f, 118.20600128173828f, 60.76530075073242f, 103.25830078125f, 123.14399719238281f},
    {63.95090103149414f, 103.25830078125f, 123.14399719238281f},
    {63.099998474121094f, 101.80999755859375f, 118.63999938964844f},
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    0,
    49152,
#endif
    0
};
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
int sleepYaw = 49152;
#endif
shen_name actors[] = {SHEN_NAME4('J', 'O', 'P', '_'), 0};
shen_name wakeAuthors[] = {SHEN_NAME4('W', 'U', 'P', '0'), SHEN_NAME4('W', 'U', 'P', '1'), SHEN_NAME4('W', 'U', 'P', '2')};
shen_name firstAuthor[] = {SHEN_NAME4('1', 'S', 'T', '_')};
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
float storyWakeLighting[] = {.2f, .6f, .6f, .6f}, wakeLighting[] = {.2f, .1f, .1f, .1f};
#endif
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SLEEP))
void SetupSleep(void) {
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SLEEP))
void CheckSleep(void) {
    if (shenTrySleepTrigger(&sleepBox))
        StartSleep(0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SLEEP))
void StartSleep(unsigned int flags) {
    DisableSleepControl();
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf002, 0);
    if (flags & 8)
        FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(SleepRunCallback, 4, 11, SLEEP_EVENT_TASK), 10);
    else
        FTBL.HLib_EnqueueTaskWithoutParameter(SleepRunCallback, 4, 11, SLEEP_EVENT_TASK);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SLEEP)))
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepRunCallback(void *data)
#else
void SleepRunCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int parameters[2];
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.PrepareNpcAllFromArray();
    parameters[0] = 1;
    parameters[1] = 0;
    FTBL.camCtrlUtil(17, (int)parameters);
    QueueSleepCallback(SleepPackageCallback, SleepCancelCallback, 502, 2);
#else
    EV_NPC_NewLoadSw(0);
    PrepareNpcAllFromArray();
    CameraUtilityParameters parameters{1, 0};
    camCtrlUtil(CameraUtilityMode::ForceSearchCam, reinterpret_cast<std::intptr_t>(&parameters));
    QueueSleepCallback(SleepPackageCallback, SleepCancelCallback, 502);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SLEEP)))
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepPackageCallback(void)
#else
void SleepPackageCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    QueueSleepPackageActors("SLEP", actors, SleepAuthorCallback);
#else
    QueueSleepPackageActors("SLEP", sleepActors, SleepAuthorCallback);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SLEEP)))
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepAuthorCallback(void)
#else
void SleepAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    shen_name authors[] = {SHEN_NAME4('S', 'L', 'P', '0'), SHEN_NAME4('S', 'L', 'P', '1'), SHEN_NAME4('S', 'L', 'P', '2')};
    FTBL.EV_LoadCutsceneFromCurrentScene("0016A000");
    FTBL.EV_spmBeginSampleExecute(0);
    QueueRandomSleepAuthor(authors, 3, SleepAfterAuthorCallback, 0);
#else
    constexpr shen_name authors[]{SHEN_NAME(SLP0), SHEN_NAME(SLP1), SHEN_NAME(SLP2)};
    EV_LoadCutsceneFromCurrentScene("0016A000");
    EV_spmBeginSampleExecute();
    sleepEventData.flags = 0;
    sleepEventData.continuation = SleepAfterAuthorCallback;
    sleepCurrentAuthor = authors[shenGetRandomInt32(3)];
    if ((sleepEventData.flags & 1U) != 0)
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    if ((sleepEventData.flags & 0x40U) == 0) {
        sleepEventData.savedFilmBars = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFilmBarsActive));
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    }
    EV_authSceneCtrl((sleepEventData.flags & 0x20U) ? AuthSceneCtrl::DisallowSkipAuthor :
            (sleepEventData.flags & 0x80U)          ? AuthSceneCtrl::AllowSkipAuthor :
                                                      static_cast<AuthSceneCtrl>(-16));
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(static_cast<std::int32_t>(sleepCurrentAuthor.name)));
    HLib::SetCurrentTaskTo(SleepAuthorWaitCallback);
    if (sleepCurrentAuthor.name == SHEN_NAME(SLP2))
        snapAssignFrmCntFlags(136, 120);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SLEEP)))
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepAfterAuthorCallback(void)
#else
void SleepAfterAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    ApplyStreetLighting(0);
#endif
    ((void (*)(SleepContinuation, unsigned int))SelectBadEndingState)(WakeAuthorCallback, 4);
#else
    SetDefaultVSByIndex(1);
    EV_AssignLightParams(1, 1);
    EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    EV_SetObjectFlagByIndex(3, 0);
    UpdateBike();
    SelectBadEndingState(WakeAuthorCallback);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SLEEP)))
#if defined(SHENMUE_EVENT_OVERLAY)
void WakeAuthorCallback(void)
#else
void WakeAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(0x430)) {
        FTBL.EV_FreeAuthorPak(1, "0016");
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.SetDisplayFlagForProp(SHEN_NAME4('M', '9', '0', '2'), 0);
        QueueRandomSleepAuthor(firstAuthor, 1, WakeAfterAuthorCallback, 0);
#else
        FTBL.SetDisplayFlagForProp(SHEN_NAME4('M', '9', '1', '2'), 0);
        FTBL.EventFunction857(0);
        FTBL.UpdateGlobalLighting(storyWakeLighting);
        QueueRandomSleepAuthor(firstAuthor, 1, WakeAfterAuthorCallback, 128);
#endif
    } else
        QueueRandomSleepAuthor(wakeAuthors, 3, WakeAfterAuthorCallback, 0);
#else
    constexpr shen_name authors[]{SHEN_NAME(WUP0), SHEN_NAME(WUP1), SHEN_NAME(WUP2)};
    if (EV_GetShenmueFlag(0x430)) {
        EV_FreeAuthorPak(1, "0016");
        SetDisplayFlagForProp(SHEN_NAME(M912), 0);
        SetNpcColdResetMode(0);
        UpdateGlobalLighting(storyWakeLighting);
        sleepEventData.flags = 0x80;
        sleepEventData.continuation = WakeAfterAuthorCallback;
        constexpr shen_name special[]{SHEN_NAME(1ST_)};
        sleepCurrentAuthor = special[shenGetRandomInt32(1)];
    } else {
        sleepEventData.flags = 0;
        sleepEventData.continuation = WakeAfterAuthorCallback;
        sleepCurrentAuthor = authors[shenGetRandomInt32(3)];
    }
    if ((sleepEventData.flags & 1U) != 0)
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    if ((sleepEventData.flags & 0x40U) == 0) {
        sleepEventData.savedFilmBars = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFilmBarsActive));
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    }
    EV_authSceneCtrl((sleepEventData.flags & 0x20U) ? AuthSceneCtrl::DisallowSkipAuthor :
            (sleepEventData.flags & 0x80U)          ? AuthSceneCtrl::AllowSkipAuthor :
                                                      static_cast<AuthSceneCtrl>(-16));
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(static_cast<std::int32_t>(sleepCurrentAuthor.name)));
    HLib::SetCurrentTaskTo(SleepAuthorWaitCallback);
    if (sleepCurrentAuthor.name == SHEN_NAME(SLP2))
        snapAssignFrmCntFlags(136, 120);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SLEEP)))
#if defined(SHENMUE_EVENT_OVERLAY)
void WakeAfterAuthorCallback(void)
#else
void WakeAfterAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position = {62.6f, 101.35f, 121.5f};
    Vector3i rotation = {0, 57344, 0};
    SHENMUE_EVENT_BOUNDARY();
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.UpdateGlobalLighting(wakeLighting);
#endif
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.EV_SetCharaControllerFlags(RYO, 1, 1);
    FTBL.EV_SetCharaControllerFlags(RYO, 2, 1);
    FTBL.EV_SetCharaControllerFlags(RYO, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 0, 0);
    FTBL.EV_AT_SetPos(RYO, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(RYO, 0x38000000, &rotation, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf002, 0);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FreeSleepPackageActors();
#endif
    if (FTBL.EV_GetShenmueFlag(17)) {
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(SleepCompleteCallback);
        FTBL.HLib_SetupTaskDelay(32);
    } else
        QueueSleepMemo(SleepCompleteCallback, 1);
#else
    using enum CameraState;
    UpdateGlobalLighting(wakeLighting);
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    EV_SetCharaControllerFlags(ryo, CCMF_UpdateHeight, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(ryo, CCMF_ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(ryo, CCMF_UpdateHeight | CCMF_ApplyGravity, NpcCharacterControllerState::Enabled);
    mtwkSetRegionFlag(FindMotionWork(ctrlGetScenarioChara(ryo)), 71, 0, MotionRegion::LowerBody);
    EV_AT_SetPos(ryo, EventTransformFlags::AllAxes, {62.599998f, 101.35f, 121.5f});
    EV_AT_SetAngY(ryo, EventTransformFlags::AllAxes, {0, 57344, 0});
    mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(ryo)), 0xf002, MotionRegion::LowerBody);
    FreeSleepPackageActors();
    if (EV_GetShenmueFlag(0x11)) {
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        HLib::SetCurrentTaskTo(SleepCompleteCallback);
        HLib::SetupTaskDelay(32);
    } else {
        sleepEventData.flags = 1;
        sleepEventData.continuation = SleepCompleteCallback;
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        RefreshPadTask(2, 1);
        HLib::SetCurrentTaskTo(SleepMemoWaitCallback);
    }
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SLEEP)))
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepCompleteCallback(void)
#else
void SleepCompleteCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FreeSleepPackageActors();
#endif
    FTBL.EV_LoadCutsceneFromCurrentScene("WSY0");
    FTBL.EV_spmBeginSampleExecute(0);
    if (FTBL.EV_GetShenmueFlag(0x430)) {
        FTBL.EV_stepSetFlags(0x430, 0);
        FTBL.EV_FreeAuthorPak(0, "0016");
    }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.SetDisplayFlagForProp(SHEN_NAME4('M', '9', '0', '2'), 1);
#else
    FTBL.SetDisplayFlagForProp(SHEN_NAME4('M', '9', '1', '2'), 1);
#endif
    FTBL.EV_SetPlayerFlag(16, 9, FTBL.EV_GetPlayerFlag(15, 9) + 1);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.DebugLogToFileRemoved("SleepEvent_Exit2\n");
    EnableSleepControl();
    FTBL.HLib_DestroyCurrentTask();
#else
    EV_LoadCutsceneFromCurrentScene("WSY0");
    EV_spmBeginSampleExecute();
    if (EV_GetShenmueFlag(0x430)) {
        EV_stepSetFlags(0, 0x430);
        EV_FreeAuthorPak(0, "0016");
    }
    SetDisplayFlagForProp(SHEN_NAME(M912), 1);
    const std::int32_t nights = static_cast<std::int32_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 9));
    EV_SetPlayerFlag(PlayerFlagWriteMode::Stat, 9, nights + 1);
    EV_NPC_NewLoadSw(1);
    SetPlayerControlEnabled(1);
    EV_setHoldStatesFlags(1);
    HLib::DestroyCurrentTask();
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_AREA_WSY0_SLEEP)))
#if defined(SHENMUE_EVENT_OVERLAY)
void SleepCancelCallback(void)
#else
void SleepCancelCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EnableSleepControl();
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.DebugLogToFileRemoved("SleepEvent_Exit\n");
    FTBL.HLib_DestroyCurrentTask();
#else
    SetPlayerControlEnabled(1);
    EV_setHoldStatesFlags(1);
    EV_NPC_NewLoadSw(1);
    HLib::DestroyCurrentTask();
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace

void AreaWSY0Init() {
    insideBedroom = 0;
    initializing = 0;
    lightFrames = 0;
    switchPreviousPosition = {};
}
void AreaWSY0Cleanup(std::int32_t afternoon, std::uint32_t) {
    if (afternoon) {
        HLib::EnqueueTaskWithoutParameter(StreetLightCallback, 4, 0xd, static_cast<std::int32_t>(SHEN_NAME(wsys)));
        lightFrames = 0;
    } else
        ApplyStreetLighting(0);
    if (!initializing) {
        EV_LoadCutsceneFromCurrentScene("WSY0");
        EV_LoadAudio("WSY0_000", 0);
    }
}
void AreaWSY0Main(std::uint32_t startParameters) {
    initializing = 1;
    HLib::Task *task = HLib::EnqueueTaskWithParameter(MainCallback, 4, 0xb, sizeof(MainWork), SHEN_NAME(EVNT));
    auto *work = static_cast<MainWork *>(HLib::GetTaskParameter(task));
    insideBedroom = -1;
    work->state = 0;
    work->callback = MainCallback;
    work->reserved[0] = work->reserved[1] = work->reserved[2] = 0;
    areaBaseCallbacks[0] = SwitchCallback;
    areaBaseCallbacks[1] = ApplyCurrentStreetLighting;
    ApplyCurrentStreetLighting(nullptr);
    EV_SetWeatherInstruction(0x780, 1);
    EV_SetWeatherInstruction(0x0c, 0);
    EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    AssignLightProgram(0);
    AssignLightProgram(2);
    SetupLightConfig();
    SetScenarioCharacterDrawControl(ryo, 2, 0);
    const bool light = EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1120) != 0;
    SetDefaultVSByIndex(2);
    SetDefaultVS();
    EV_SetIndexForLightEntry(12, light ? 0 : 1);
    AssignLightProgram(2);
    SetupLightConfig();
    AddInventoryItem(0x45, 1, 0);
    sleepBox = authoredSleepBox;
    sleepYaw = 49152;
    CheckBedroom();
    if (!startParameters && g_entryPoint == 79) {
        areaFlags |= 1U;
        SetSceneInfos(g_actNumber, g_currentMap, 1);
        SetPlayerControlEnabled(0);
        EV_setHoldStatesFlags(0);
        mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(ryo)), 0xf002, MotionRegion::LowerBody);
        HLib::Task *sleep = HLib::EnqueueTaskWithoutParameter(SleepRunCallback, 4, 0xb, static_cast<std::int32_t>(sleepTask.name));
        HLib::SetupTimedTask(sleep, 10);
    }
    initializing = 0;
}
const GameplayAreaDefinition areaWSY0GameplayDefinition{SHEN_NAME(WSY0), 0, AreaWSY0Init, AreaWSY0Main, AreaWSY0Cleanup};
} // namespace shenmue::s2::areas

#endif
