#include "s2/areas/area_lock.hpp"
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_debug_dc.h"
#include "s2/event_library_tail_dc.h"
typedef struct ExitPlacement {
    Vector3 start, finish;
    unsigned int yaw;
    float distance;
} ExitPlacement;
static const shen_name playerCharacters[] = {LOCK_PLAYER, LOCK_INVALID};
static const shen_name sf8Characters[] = {LOCK_PLAYER, LOCK_SF8, LOCK_INVALID};
static const shen_name hgnCharacters[] = {LOCK_PLAYER, LOCK_HGN, LOCK_INVALID};
static const shen_name wtbCharacters[] = {LOCK_PLAYER, LOCK_WTB, LOCK_INVALID};
#else
#include "s2/pak.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/face.hpp"
#include "s2/flag.hpp"
#include "s2/hlib.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_package.hpp"
#include "s2/motion.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include <cmath>
#include "s2/screen_film.hpp"
#include "s2/sk_event.hpp"

namespace shenmue::s2::areas {
namespace {
constexpr shen_name hgnCharacters[3]{LOCK_PLAYER, LOCK_HGN, LOCK_INVALID};
constexpr shen_name wtbCharacters[3]{LOCK_PLAYER, LOCK_WTB, LOCK_INVALID};
constexpr shen_name sf8Characters[3]{LOCK_PLAYER, LOCK_SF8, LOCK_INVALID};
constexpr shen_name playerCharacters[2]{LOCK_PLAYER, LOCK_INVALID};
constexpr Vector3 basePositions[3]{{225.94000244140625f, 139.27000427246094f, 84.6500015258789f}, {288.79998779296875f, 99.66000366210938f, 119.9000015258789f},
    {258.0199890136719f, 100.0f, 215.60000610351562f}};
constexpr Vector3 relativePlayerPositions[3]{{-0.5f, 0, 1}, {3.0f, -0.2f, 1}, {1, 0, 1.5f}};
constexpr float relativePlayerAngles[3]{50, 70, 165};
constexpr float opponentAngles[3]{240, 250, 220};
std::int32_t baseAngles[3];
Vector3 hgnRelativePosition, sf8RelativePosition;
constexpr Vector3 wtbRelativePosition{0, 0.2f, 0};
struct ExitPlacement {
    Vector3 start, finish;
    std::uint32_t yaw;
    float distance;
};
static_assert(sizeof(ExitPlacement) == 32);
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
static ExitPlacement
#else
constexpr ExitPlacement
#endif
exitPlacements[7] = {
    {{223.8000030517578f, 139.60000610351562f, 85.5999984741211f}, {230.60000610351562f, 139.60000610351562f, 85}, 49152, 2.5f},
    {{294, 100, 120.5f}, {284.29998779296875f, 100, 120.5f}, 16384, 2},
    {{258.70001220703125f, 99.9800033569336f, 218.1999969482422f}, {258.6000061035156f, 99.9800033569336f, 212.39999389648438f}, 0, 2.5f},
    {{0, 0, 0}, {0, 0, 0}, 0, 0}, {{313.6000061035156f, 100, 101.4000015258789f}, {310.70001220703125f, 100, 104}, 25486, 2},
    {{265.4700012207031f, 95.5f, 53.79999923706055f}, {265.3999938964844f, 95.5f, 59.41999816894531f}, 32768, 2},
    {{159.89999389648438f, 103.5999984741211f, 120.5999984741211f}, {164.10000610351562f, 103.5999984741211f, 120.5f}, 49152, 2}};

#if defined(SHENMUE_EVENT_OVERLAY)
static Vector3 wtbBase = {288.8f, 99.66f, 119.9f};
static int wtbBaseAngle = 0;
static Vector3 sf8Base = {258.02f, 100, 215.6f};
static int sf8BaseAngle = 0;
static Vector3 hgnBase = {225.94f, 139.27f, 84.65f};
static int hgnBaseAngle = 0;
static Vector3 wtbPlayer = {3, -0.2f, 1};
static int wtbPlayerAngle = 70;
static Vector3 sf8Player = {1, 0, 1.5f};
static int sf8PlayerAngle = 165;
static Vector3 hgnPlayer = {-.5f, 0, 1};
static int hgnPlayerAngle = 50;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static Vector3 wtbPosition = {0, 0, 0};
#else
static Vector3 wtbPosition = {0, .2f, 0};
#endif
static int wtbPositionAngle = 250;
static Vector3 sf8Position = {0, 0, 0};
static int sf8PositionAngle = 220;
static Vector3 hgnPosition = {0, 0, 0};
static int hgnPositionAngle = 240;
static __inline__ void LOCKQueueLine(const char *line, int delay) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    QueueEventMessage(line, delay, 60);
#else
    EVT_AT_SetVoice(line, delay);
#endif
}

void *memset(void *destination, int value, unsigned int size);
#else
} // namespace

void AreaLOCKInit() {
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) AreaLOCKMain(int entry)
#else
void AreaLOCKMain(std::uintptr_t parameter)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    LockEventWork *work;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(LOCK_PLAYER), 0xf002, 0);
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    task = FTBL.HLib_EnqueueTaskWithParameter(LOCKMainCallback, 4, 11, sizeof(LockEventWork), LOCK_TASK);
    work = (LockEventWork *)FTBL.HLib_GetTaskParameter(task);
    memset(work, 0, sizeof(*work));
    work->task = task;
    work->state = 0;
    work->entry = entry;
    switch (work->entry) {
    case 0:
        work->admission = Queue_EVT_AT_ReadChr(work->task, hgnCharacters);
        work->opponent = hgnCharacters[1];
        break;
    case 1:
        work->admission = Queue_EVT_AT_ReadChr(work->task, wtbCharacters);
        work->opponent = wtbCharacters[1];
        break;
    case 2:
        work->admission = Queue_EVT_AT_ReadChr(work->task, sf8Characters);
        work->opponent = sf8Characters[1];
        break;
    default:
        work->admission = Queue_EVT_AT_ReadChr(work->task, playerCharacters);
        work->opponent = 0;
        break;
    }
    LOCKPrepareEvent(work);
    EventDebugRegister(3, LOCKAbortCallback, work, 36000);
#else
    const std::int32_t entry = static_cast<std::int32_t>(parameter);
    SetPlayerControlEnabled(0);
    mtwkRequestMotion(scenFindMotionwork(LOCK_PLAYER), 0xf002, MotionRegion::LowerBody);
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(LOCKMainCallback, 4, 0x0b, sizeof(LockEventWork), LOCK_TASK);
    LockEventWork *const work = static_cast<LockEventWork *>(HLib::GetTaskParameter(task));
    work->state = 0;
    work->entry = 0;
    work->admission = nullptr;
    work->task = task;
    work->opponent = {};
    work->entry = entry;
    if (entry == 0) {
        work->admission = Queue_EVT_AT_ReadChr(task, hgnCharacters);
        work->opponent = LOCK_HGN;
    } else if (entry == 1) {
        work->admission = Queue_EVT_AT_ReadChr(task, wtbCharacters);
        work->opponent = LOCK_WTB;
    } else if (entry == 2) {
        work->admission = Queue_EVT_AT_ReadChr(task, sf8Characters);
        work->opponent = LOCK_SF8;
    } else {
        work->admission = Queue_EVT_AT_ReadChr(task, playerCharacters);
        work->opponent = {};
    }
    LOCKPrepareEvent();
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void LOCKPrepareEvent(LockEventWork *work)
#else
void LOCKPrepareEvent()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "LOCK", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "LOCK", 0, 0);
    FTBL.CreateEventCharacter(3, 0, LOCK_BASE);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_FreeAuthorPak(1, "0363");
#endif
    FTBL.FinishLoading();
    FTBL.SetRenderClockAndCompassTo(1);
#else
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("LOCK"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("LOCK"), 0);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, LOCK_BASE);
    EV_FreeAuthorPak(1, "0363");
    FinishLoading();
    shenSetClockAndCompassRenderTo(1);
#endif
}

void LOCKPlaceCharacters(LockEventWork *work) {
#if defined(SHENMUE_EVENT_OVERLAY)
    shen_name opponent = work->opponent;
    if (opponent) {
        const Vector3 *position = &wtbBase;
        const int *angle = &wtbBaseAngle;
        switch (work->entry) {
        case 0:
            position = &hgnBase;
            angle = &hgnBaseAngle;
            break;
        case 2:
            position = &sf8Base;
            angle = &sf8BaseAngle;
            break;
        case 1:
            break;
        }
        EVT_AT_SetPos(LOCK_BASE, LOCK_INVALID, position->x, position->y, position->z, 0);
        EVT_AT_SetAngY(LOCK_BASE, LOCK_INVALID, (float)*angle, 0);
        FTBL.AT_SetLocalBaseChara(LOCK_PLAYER, LOCK_BASE);
        FTBL.AT_SetLocalBaseChara(opponent, LOCK_BASE);
        switch (work->entry) {
        case 1:
            EVT_AT_SetPos(opponent, LOCK_BASE, wtbPosition.x, wtbPosition.y, wtbPosition.z, 0);
            EVT_AT_SetAngY(opponent, LOCK_BASE, (float)wtbPositionAngle, 0);
            break;
        case 0:
            EVT_AT_SetPos(opponent, LOCK_BASE, hgnPosition.x, hgnPosition.y, hgnPosition.z, 0);
            EVT_AT_SetAngY(opponent, LOCK_BASE, (float)hgnPositionAngle, 0);
            break;
        case 2:
            EVT_AT_SetPos(opponent, LOCK_BASE, sf8Position.x, sf8Position.y, sf8Position.z, 0);
            EVT_AT_SetAngY(opponent, LOCK_BASE, (float)sf8PositionAngle, 0);
            break;
        }
    }
    EVT_AT_SetMot(LOCK_PLAYER, 0xf002, 0, 1, 0x40000000, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "LOCK", 0, 0);
#else
    if (work->opponent.name) {
        const std::int32_t index = work->entry == 0 ? 0 : work->entry == 2 ? 2 : 1;
        EVT_AT_SetPos(LOCK_BASE, LOCK_INVALID, basePositions[index], 0);
        EVT_AT_SetAngY(LOCK_BASE, LOCK_INVALID, static_cast<float>(baseAngles[index]), 0);
        AT_SetLocalBaseChara(LOCK_PLAYER, LOCK_BASE);
        AT_SetLocalBaseChara(work->opponent, LOCK_BASE);
        if (work->entry == 0)
            EVT_AT_SetPos(work->opponent, LOCK_BASE, hgnRelativePosition, 0);
        else if (work->entry == 1)
            EVT_AT_SetPos(work->opponent, LOCK_BASE, wtbRelativePosition, 0);
        else if (work->entry == 2)
            EVT_AT_SetPos(work->opponent, LOCK_BASE, sf8RelativePosition, 0);
        if (work->entry >= 0 && work->entry < 3)
            EVT_AT_SetAngY(work->opponent, LOCK_BASE, opponentAngles[work->entry], 0);
    }
    EVT_AT_SetMot(LOCK_PLAYER, 0xf002, 0, 1, 0x40000000U, 0);
    GetMotionFrameCount(0xf002);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("LOCK"), 0);
#endif
}

void LOCKPlacePlayer(LockEventWork *work) {
#if defined(SHENMUE_EVENT_OVERLAY)
    switch (work->entry) {
    case 1:
        EVT_AT_SetPos(LOCK_PLAYER, LOCK_BASE, wtbPlayer.x, wtbPlayer.y, wtbPlayer.z, 0);
        EVT_AT_SetAngY(LOCK_PLAYER, LOCK_BASE, (float)wtbPlayerAngle, 0);
        break;
    case 0:
        EVT_AT_SetPos(LOCK_PLAYER, LOCK_BASE, hgnPlayer.x, hgnPlayer.y, hgnPlayer.z, 0);
        EVT_AT_SetAngY(LOCK_PLAYER, LOCK_BASE, (float)hgnPlayerAngle, 0);
        break;
    case 2:
        EVT_AT_SetPos(LOCK_PLAYER, LOCK_BASE, sf8Player.x, sf8Player.y, sf8Player.z, 0);
        EVT_AT_SetAngY(LOCK_PLAYER, LOCK_BASE, (float)sf8PlayerAngle, 0);
        break;
    }
#else
    if (work->entry != 0 && work->entry != 1 && work->entry != 2)
        return;
    EVT_AT_SetPos(LOCK_PLAYER, LOCK_BASE, relativePlayerPositions[work->entry], 0);
    EVT_AT_SetAngY(LOCK_PLAYER, LOCK_BASE, relativePlayerAngles[work->entry], 0);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void LOCKAbortCallback(void *work) {
    LOCKReleaseEvent((LockEventWork *)work);
}
#endif

void LOCKReleaseEvent(LockEventWork *work) {
#if defined(SHENMUE_EVENT_OVERLAY)
    EventDebugUnregister(3);
    ET_AT_KillWork(work->admission);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScenarioCharacterKillMode(LOCK_BASE, 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(LOCK_PLAYER), 71, 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_FreeAuthorPak(0, "0363");
#endif
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.camCtrlSetState(0);
    FTBL.camCtrlSetFovTransitionTo(1);
#else
    using enum CameraState;
    ET_AT_KillWork(work->admission);
    SetPlayerControlEnabled(0);
    SetCharaKill(LOCK_BASE, 1);
    mtwkSetRegionFlag(scenFindMotionwork(LOCK_PLAYER), 71, 0, MotionRegion::LowerBody);
    EV_FreeAuthorPak(0, "0363");
    EV_NPC_NewLoadSw(1);
    shenSetClockAndCompassRenderTo(0);
    CleanupMapControlCharacters();
    HLib::EV_HLKillOtherHierarchyTask(work->task);
    SetPlayerControlEnabled(1);
    camCtrlSetState(Init);
    camCtrlSetFovTransitionTo(true);
#endif
}

void LOCKMainCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    LockEventWork *work = (LockEventWork *)data;
    int entry = work->entry;
    int delay = 1;
    switch (work->state) {
    case 0:
        EventDebugCheck(3, 4);
        LOCKPlaceCharacters(work);
        FTBL.SetScreenFilmFade(15, 255, 0, 0, 0, 0, 0, 0, 0);
        work->state++;
        break;
    case 1:
        switch (entry) {
        case 0:
            delay = LOCKHgnConversation(work);
            break;
        case 1:
            delay = LOCKWtbConversation(work);
            break;
        case 2:
            delay = LOCKSf8Conversation(work);
            break;
        case 4:
        case 5:
        case 6:
            QueueEventMessage("勝手に入るな", 0, 60);
            delay = 60;
            break;
        case 3:
        default:
            break;
        }
        work->state++;
        FTBL.HLib_SetupTaskDelay(delay);
        break;
    case 2: {
        Vector3 target, current;
        if (work->opponent) {
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(LOCK_PLAYER), 0, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(work->opponent), 0, 0);
            FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(LOCK_PLAYER), 0, 16, 0);
            FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(work->opponent), 0, 16, 0);
            FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "LOCK", 0, 0);
            switch (entry) {
            case 1:
                EVT_AT_SetCam(2061, work->opponent, work->opponent, 0, 0, 0);
                break;
            case 2:
                EVT_AT_SetCam(2065, LOCK_BASE, LOCK_BASE, 0, 0, 0);
                break;
            case 0:
                EVT_AT_SetCam(2069, LOCK_BASE, LOCK_BASE, 0, 0, 0);
                break;
            }
        }
        FTBL.EV_SetCharaControllerFlags(LOCK_PLAYER, 2, 1);
        FTBL.EV_SetCharaControllerFlags(LOCK_PLAYER, 1, 1);
        FTBL.GetCharaPosition(LOCK_PLAYER, LOCK_INVALID, &current, 0x40000000);
        LOCKStepVector(&target, &exitPlacements[entry].start, &exitPlacements[entry].finish, exitPlacements[entry].distance);
        target.x += current.x;
        target.z += current.z;
        target.y = current.y;
        FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(LOCK_PLAYER), &target, exitPlacements[entry].yaw, 0, 0);
        work->state++;
    }
    case 3:
        if (!FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(LOCK_PLAYER), 58, 1)) {
            LOCKReleaseEvent(work);
            work->state++;
        }
        break;
    default:
        break;
    }
#else
    LockEventWork *const work = static_cast<LockEventWork *>(data);
    switch (work->state) {
    case 0:
        LOCKPlaceCharacters(work);
        SetScreenFilmFade(15, 255, 0, 0, 0, 0, 0, 0, 0);
        ++work->state;
        return;
    case 1:
        if (work->entry == 0) {
            const std::int32_t delay = LOCKHgnConversation(work);
            ++work->state;
            HLib::SetupTaskDelay(delay);
        } else if (work->entry == 1) {
            const std::int32_t delay = LOCKWtbConversation(work);
            ++work->state;
            HLib::SetupTaskDelay(delay);
        } else if (work->entry == 2) {
            const std::int32_t delay = LOCKSf8Conversation(work);
            ++work->state;
            HLib::SetupTaskDelay(delay);
        } else {
            std::int32_t delay = 1;
            if (work->entry == 4 || work->entry == 5 || work->entry == 6) {
                HLib::Task *const task = HLib::EnqueueTaskWithParameter(SkEventMessageBeginCallback, 6, 0x0b, 16, EVENT_CHARACTER_TASK);
                SkEventMessageWork *const message = static_cast<SkEventMessageWork *>(HLib::GetTaskParameter(task));
                message->message = "勝手に入るな";
                message->frames = 60;
                delay = 60;
            }
            ++work->state;
            HLib::SetupTaskDelay(delay);
        }
        return;
    case 2: {
        if (work->opponent.name) {
            mtwkUpdateWithPosition(scenFindMotionwork(LOCK_PLAYER), nullptr, 0);
            mtwkUpdateWithPosition(scenFindMotionwork(work->opponent), nullptr, 0);
            SetEyeToChara(ctrlGetScenarioChara(LOCK_PLAYER), nullptr, 16, 0);
            SetEyeToChara(ctrlGetScenarioChara(work->opponent), nullptr, 16, 0);
            EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("LOCK"), 0);
            if (work->entry == 0)
                EVT_AT_SetCam(2069, LOCK_BASE, LOCK_BASE, 0, 0, 0);
            else if (work->entry == 1)
                EVT_AT_SetCam(2061, work->opponent, work->opponent, 0, 0, 0);
            else if (work->entry == 2)
                EVT_AT_SetCam(2065, LOCK_BASE, LOCK_BASE, 0, 0, 0);
            if (work->entry >= 0 && work->entry < 3)
                camCtrlDisableFilmBars();
        }
        EV_SetCharaControllerFlags(LOCK_PLAYER, ApplyGravity, NpcCharacterControllerState::Enabled);
        EV_SetCharaControllerFlags(LOCK_PLAYER, UpdateHeight, NpcCharacterControllerState::Enabled);
        Vector3 position;
        EV_GetCharaPosition(LOCK_PLAYER, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        const ExitPlacement &placement = exitPlacements[work->entry];
        const float deltaX = placement.finish.x - placement.start.x;
        const float deltaZ = placement.finish.z - placement.start.z;
        const float length = std::sqrt(deltaZ * deltaZ + deltaX * deltaX);
        const Vector3 target{(placement.distance * deltaX) / length + position.x, position.y, (deltaZ * placement.distance) / length + position.z};
        mtwkCopyTransition(scenFindMotionwork(LOCK_PLAYER), &target, static_cast<std::uint16_t>(placement.yaw), 0, 0);
        ++work->state;
        [[fallthrough]];
    }
    case 3:
        if (!mtwkSetExtraFlag(scenFindMotionwork(LOCK_PLAYER), 58, 1)) {
            LOCKReleaseEvent(work);
            ++work->state;
        }
        return;
    default:
        return;
    }
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
float LOCKRandomNumber(float range) {
    return FTBL.GetRandomNumberInRange(range);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void LOCKStepVector(Vector3 *out, const Vector3 *start, const Vector3 *end, float distance) {
    Vector3 delta, target;
    float length;
    delta.x = end->x - start->x;
    delta.z = end->z - start->z;
    length = delta.x * delta.x + delta.z * delta.z;
    length = __builtin_sqrtf(length);
    target.x = (delta.x * distance) / length;
    target.z = (distance * delta.z) / length;
    out->x = target.x;
    out->z = target.z;
    out->y = 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int LOCKSf8Conversation(LockEventWork *work)
#else
std::int32_t LOCKSf8Conversation(LockEventWork *work)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    shen_name opponent = work->opponent;
    Vector3 position;
    int choice;
    LOCKPlacePlayer(work);
    EVT_AT_SetMot(opponent, 11009, 0, 1, 0x40000000, 0);
    FTBL.GetCharaPosition(LOCK_PLAYER, 5, &position, 0x40000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(opponent), &position, 0);
    FTBL.GetCharaPosition(opponent, 5, &position, 0x40000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(LOCK_PLAYER), &position, 0);
    FTBL.GetCharaPosition(LOCK_PLAYER, 7, &position, 0x40000000);
    FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(opponent), &position, 15, 2);
    FTBL.GetCharaPosition(opponent, 7, &position, 0x40000000);
    FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(LOCK_PLAYER), &position, 15, 2);
    if (FTBL.EV_GetShenmueFlag(701)) {
        switch ((int)LOCKRandomNumber(3.0f)) {
        case 0:
            LOCKQueueLine(LOCK_LINE_C001, 0);
            break;
        case 1:
            LOCKQueueLine(LOCK_LINE_C002, 0);
            break;
        default:
            LOCKQueueLine(LOCK_LINE_C003, 0);
            break;
        }
        switch ((int)LOCKRandomNumber(3.0f)) {
        case 0:
            LOCKQueueLine(LOCK_LINE_C004, 60);
            break;
        case 1:
            LOCKQueueLine(LOCK_LINE_C005, 60);
            break;
        default:
            LOCKQueueLine(LOCK_LINE_C006, 60);
            break;
        }
    } else {
        switch ((int)LOCKRandomNumber(3.0f)) {
        case 0:
            LOCKQueueLine(LOCK_LINE_C007, 0);
            break;
        case 1:
            LOCKQueueLine(LOCK_LINE_C008, 0);
            break;
        default:
            LOCKQueueLine(LOCK_LINE_C009, 0);
            break;
        }
        switch ((int)LOCKRandomNumber(3.0f)) {
        case 0:
            LOCKQueueLine(LOCK_LINE_C010, 60);
            break;
        case 1:
            LOCKQueueLine(LOCK_LINE_C011, 60);
            break;
        default:
            LOCKQueueLine(LOCK_LINE_C012, 60);
            break;
        }
    }
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "LOCK", 0, 0);
    EVT_AT_SetCam(2064, LOCK_BASE, LOCK_BASE, 0, 0, 0);
    return LOCK_SF8_DELAY;
#else
    LOCKPlacePlayer(work);
    EVT_AT_SetMot(work->opponent, 11009, 0, 1, 0x40000000U, 0);
    GetMotionFrameCount(11009);
    Vector3 position;
    EV_GetCharaPosition(LOCK_PLAYER, 5, &position, EventTransformFlags::World);
    mtwkUpdateWithPosition(scenFindMotionwork(work->opponent), &position, 0);
    EV_GetCharaPosition(work->opponent, 5, &position, EventTransformFlags::World);
    mtwkUpdateWithPosition(scenFindMotionwork(LOCK_PLAYER), &position, 0);
    EV_GetCharaPosition(LOCK_PLAYER, 7, &position, EventTransformFlags::World);
    SetEyeToChara(ctrlGetScenarioChara(work->opponent), &position, 15, 2);
    EV_GetCharaPosition(work->opponent, 7, &position, EventTransformFlags::World);
    SetEyeToChara(ctrlGetScenarioChara(LOCK_PLAYER), &position, 15, 2);
    const bool storyFlag = EV_GetShenmueFlag(0x2bd) != 0;
    const std::int32_t first = static_cast<std::int32_t>(GetRandomNumberInRange(3.0f));
    if (storyFlag)
        EVT_AT_SetVoice(first == 0 ? "0363C001" : first == 1 ? "0363C002" : "0363C003", 1, 0); // @text 0363C001 EN: "Wait!" | JA: "おい、待て！" ; 0363C002 EN: "Stop!" | JA: "おい、止まれ！" ; 0363C003 EN: "Wait up fella!" | JA: "待ちな、兄ちゃん！"
    else
        EVT_AT_SetVoice(first == 0 ? "0363C007" : first == 1 ? "0363C008" : "0363C009", 1, 0); // @text 0363C007 EN: "Wait up fella!" | JA: "待ちな、兄ちゃん！" ; 0363C008 EN: "Hold it!" | JA: "ちょっと待った！" ; 0363C009 EN: "Hey, where do you think you're going?" | JA: "おいおい、どこ行くんだ。"
    const std::int32_t second = static_cast<std::int32_t>(GetRandomNumberInRange(3.0f));
    if (storyFlag)
        EVT_AT_SetVoice(second == 0 ? "0363C004" : second == 1 ? "0363C005" : "0363C006", 1, 60); // @text 0363C004 EN: "You can't just walk in." | JA: "勝手に入るなよ。" ; 0363C005 EN: "You can't go any further." | JA: "そこから先に行くな。" ; 0363C006 EN: "This place is off limits." | JA: "ここは立ち入り禁止だ。"
    else
        EVT_AT_SetVoice(second == 0 ? "0363C010" : second == 1 ? "0363C011" : "0363C012", 1, 60); // @text 0363C010 EN: "You're asking for trouble." | JA: "勝手に入られると困るんだよ。" ; 0363C011 EN: "Pay, if you wanna go in." | JA: "入るんなら金を払いな。" ; 0363C012 EN: "You can't go in\nif you don't pay." | JA: "金を払わねえうちは\n通せねえぜ。"
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("LOCK"), 0);
    EVT_AT_SetCam(2064, LOCK_BASE, LOCK_BASE, 0, 0, 0);
    camCtrlDisableFilmBars();
    return 155;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int LOCKHgnConversation(LockEventWork *work)
#else
std::int32_t LOCKHgnConversation(LockEventWork *work)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    shen_name opponent = work->opponent;
    Vector3 position;
    int choice;
    LOCKPlacePlayer(work);
    EVT_AT_SetMot(opponent, 11009, 0, 1, 0x40000000, 0);
    FTBL.GetCharaPosition(LOCK_PLAYER, 5, &position, 0x40000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(opponent), &position, 0);
    FTBL.GetCharaPosition(opponent, 5, &position, 0x40000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(LOCK_PLAYER), &position, 0);
    FTBL.GetCharaPosition(LOCK_PLAYER, 7, &position, 0x40000000);
    FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(opponent), &position, 15, 2);
    FTBL.GetCharaPosition(opponent, 7, &position, 0x40000000);
    FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(LOCK_PLAYER), &position, 15, 2);
    if (FTBL.EV_GetShenmueFlag(648)) {
        switch ((int)LOCKRandomNumber(3.0f)) {
        case 0:
            LOCKQueueLine(LOCK_LINE_B001, 0);
            break;
        case 1:
            LOCKQueueLine(LOCK_LINE_B002, 0);
            break;
        default:
            LOCKQueueLine(LOCK_LINE_B003, 0);
            break;
        }
        switch ((int)LOCKRandomNumber(3.0f)) {
        case 0:
            LOCKQueueLine(LOCK_LINE_B004, 60);
            break;
        case 1:
            LOCKQueueLine(LOCK_LINE_B005, 60);
            break;
        default:
            LOCKQueueLine(LOCK_LINE_B006, 60);
            break;
        }
    } else {
        switch ((int)LOCKRandomNumber(3.0f)) {
        case 0:
            LOCKQueueLine(LOCK_LINE_B007, 0);
            break;
        case 1:
            LOCKQueueLine(LOCK_LINE_B008, 0);
            break;
        default:
            LOCKQueueLine(LOCK_LINE_B009, 0);
            break;
        }
        switch ((int)LOCKRandomNumber(3.0f)) {
        case 0:
            LOCKQueueLine(LOCK_LINE_B010, 60);
            break;
        case 1:
            LOCKQueueLine(LOCK_LINE_B011, 60);
            break;
        default:
            LOCKQueueLine(LOCK_LINE_B012, 60);
            break;
        }
    }
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "LOCK", 0, 0);
    EVT_AT_SetCam(2068, opponent, opponent, 0, 0, 0);
    return 150;
#else
    LOCKPlacePlayer(work);
    EVT_AT_SetMot(work->opponent, 11009, 0, 1, 0x40000000U, 0);
    GetMotionFrameCount(11009);
    Vector3 position;
    EV_GetCharaPosition(LOCK_PLAYER, 5, &position, EventTransformFlags::World);
    mtwkUpdateWithPosition(scenFindMotionwork(work->opponent), &position, 0);
    EV_GetCharaPosition(work->opponent, 5, &position, EventTransformFlags::World);
    mtwkUpdateWithPosition(scenFindMotionwork(LOCK_PLAYER), &position, 0);
    EV_GetCharaPosition(LOCK_PLAYER, 7, &position, EventTransformFlags::World);
    SetEyeToChara(ctrlGetScenarioChara(work->opponent), &position, 15, 2);
    EV_GetCharaPosition(work->opponent, 7, &position, EventTransformFlags::World);
    SetEyeToChara(ctrlGetScenarioChara(LOCK_PLAYER), &position, 15, 2);
    const bool storyFlag = EV_GetShenmueFlag(0x288) != 0;
    const std::int32_t first = static_cast<std::int32_t>(GetRandomNumberInRange(3.0f));
    if (storyFlag)
        EVT_AT_SetVoice(first == 0 ? "0363B001" : first == 1 ? "0363B002" : "0363B003", 1, 0); // @text 0363B001 EN: "Hey, wait!" | JA: "おい、待て！" ; 0363B002 EN: "Hey, stop!" | JA: "おい、止まれ！" ; 0363B003 EN: "You, wait!" | JA: "待て、おまえ！"
    else
        EVT_AT_SetVoice(first == 0 ? "0363B007" : first == 1 ? "0363B008" : "0363B009", 1, 0); // @text 0363B007 EN: "Wait up!" | JA: "待ちな、兄ちゃん！" ; 0363B008 EN: "Hold it!" | JA: "ちょっと待ちな！" ; 0363B009 EN: "Stop!" | JA: "そこで止まれ！"
    const std::int32_t second = static_cast<std::int32_t>(GetRandomNumberInRange(3.0f));
    if (storyFlag)
        EVT_AT_SetVoice(second == 0 ? "0363B004" : second == 1 ? "0363B005" : "0363B006", 1, 60); // @text 0363B004 EN: "Can't go in." | JA: "勝手に入るな。" ; 0363B005 EN: "This place is off limits." | JA: "ここは立ち入り禁止だ。" ; 0363B006 EN: "You can't go further." | JA: "その先に行くんじゃない。"
    else
        EVT_AT_SetVoice(second == 0 ? "0363B010" : second == 1 ? "0363B011" : "0363B012", 1, 60); // @text 0363B010 EN: "You're asking for trouble." | JA: "勝手に入られると困るんだよ。" ; 0363B011 EN: "You gotta pay to go through." | JA: "入るんなら金を払ってくれ。" ; 0363B012 EN: "Gotta pay to go in!" | JA: "金を払わねえうちは\n通せねえぜ。"
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("LOCK"), 0);
    EVT_AT_SetCam(2068, work->opponent, work->opponent, 0, 0, 0);
    camCtrlDisableFilmBars();
    return 150;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int LOCKWtbConversation(LockEventWork *work)
#else
std::int32_t LOCKWtbConversation(LockEventWork *work)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    shen_name opponent = work->opponent;
    Vector3 position;
    int choice;
    LOCKPlacePlayer(work);
    EVT_AT_SetMot(opponent, 11009, 0, 1, 0x40000000, 0);
    FTBL.GetCharaPosition(LOCK_PLAYER, 5, &position, 0x40000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(opponent), &position, 0);
    FTBL.GetCharaPosition(opponent, 5, &position, 0x40000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(LOCK_PLAYER), &position, 0);
    FTBL.GetCharaPosition(LOCK_PLAYER, 7, &position, 0x40000000);
    FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(opponent), &position, 15, 2);
    FTBL.GetCharaPosition(opponent, 7, &position, 0x40000000);
    FTBL.SetEyeToChara(FTBL.ctrlGetCharaByName(LOCK_PLAYER), &position, 15, 2);
    if (FTBL.EV_GetShenmueFlag(647)) {
        switch ((int)LOCKRandomNumber(3.0f)) {
        case 0:
            LOCKQueueLine(LOCK_LINE_D001, 0);
            break;
        case 1:
            LOCKQueueLine(LOCK_LINE_D002, 0);
            break;
        default:
            LOCKQueueLine(LOCK_LINE_D003, 0);
            break;
        }
        switch ((int)LOCKRandomNumber(3.0f)) {
        case 0:
            LOCKQueueLine(LOCK_LINE_D004, 60);
            break;
        case 1:
            LOCKQueueLine(LOCK_LINE_D005, 60);
            break;
        default:
            LOCKQueueLine(LOCK_LINE_D006, 60);
            break;
        }
    } else {
        switch ((int)LOCKRandomNumber(3.0f)) {
        case 0:
            LOCKQueueLine(LOCK_LINE_D007, 0);
            break;
        case 1:
            LOCKQueueLine(LOCK_LINE_D008, 0);
            break;
        default:
            LOCKQueueLine(LOCK_LINE_D009, 0);
            break;
        }
        switch ((int)LOCKRandomNumber(3.0f)) {
        case 0:
            LOCKQueueLine(LOCK_LINE_D010, 60);
            break;
        case 1:
            LOCKQueueLine(LOCK_LINE_D011, 60);
            break;
        default:
            LOCKQueueLine(LOCK_LINE_D012, 60);
            break;
        }
    }
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "LOCK", 0, 0);
    EVT_AT_SetCam(2060, opponent, opponent, 0, 0, 0);
    return 150;
#else
    LOCKPlacePlayer(work);
    EVT_AT_SetMot(work->opponent, 11009, 0, 1, 0x40000000U, 0);
    GetMotionFrameCount(11009);
    Vector3 position;
    EV_GetCharaPosition(LOCK_PLAYER, 5, &position, EventTransformFlags::World);
    mtwkUpdateWithPosition(scenFindMotionwork(work->opponent), &position, 0);
    EV_GetCharaPosition(work->opponent, 5, &position, EventTransformFlags::World);
    mtwkUpdateWithPosition(scenFindMotionwork(LOCK_PLAYER), &position, 0);
    EV_GetCharaPosition(LOCK_PLAYER, 7, &position, EventTransformFlags::World);
    SetEyeToChara(ctrlGetScenarioChara(work->opponent), &position, 15, 2);
    EV_GetCharaPosition(work->opponent, 7, &position, EventTransformFlags::World);
    SetEyeToChara(ctrlGetScenarioChara(LOCK_PLAYER), &position, 15, 2);
    const bool storyFlag = EV_GetShenmueFlag(0x287) != 0;
    const std::int32_t first = static_cast<std::int32_t>(GetRandomNumberInRange(3.0f));
    if (storyFlag)
        EVT_AT_SetVoice(first == 0 ? "0363D001" : first == 1 ? "0363D002" : "0363D003", 1, 0); // @text 0363D001 EN: "Wait!" | JA: "おい、待て！" ; 0363D002 EN: "Stop!" | JA: "おい、止まれ！" ; 0363D003 EN: "You just wait!" | JA: "待てよ、おまえ！"
    else
        EVT_AT_SetVoice(first == 0 ? "0363D007" : first == 1 ? "0363D008" : "0363D009", 1, 0); // @text 0363D007 EN: "Wait up fella!" | JA: "待ちな、兄ちゃん！" ; 0363D008 EN: "Stop right there!" | JA: "ちょっと待った！" ; 0363D009 EN: "Don't walk in." | JA: "おいおい、ダメだぜ。"
    const std::int32_t second = static_cast<std::int32_t>(GetRandomNumberInRange(3.0f));
    if (storyFlag)
        EVT_AT_SetVoice(second == 0 ? "0363D004" : second == 1 ? "0363D005" : "0363D006", 1, 60); // @text 0363D004 EN: "You can't just walk in." | JA: "勝手に入るな。" ; 0363D005 EN: "Keep out!" | JA: "その先に行くんじゃない。" ; 0363D006 EN: "This place is off limits." | JA: "ここは立ち入り禁止だ。"
    else
        EVT_AT_SetVoice(second == 0 ? "0363D010" : second == 1 ? "0363D011" : "0363D012", 1, 60); // @text 0363D010 EN: "You're asking for trouble." | JA: "勝手に入られると困るんだよ。" ; 0363D011 EN: "Pay, if you wanna go in." | JA: "入るんなら金を払ってくれ。" ; 0363D012 EN: "You can't go in\nif you don't pay." | JA: "金を払わねえうちは\n通せねえな。"
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("LOCK"), 0);
    EVT_AT_SetCam(2060, work->opponent, work->opponent, 0, 0, 0);
    camCtrlDisableFilmBars();
    return 150;
#endif
}

#if !defined(SHENMUE_EVENT_OVERLAY)
const ScriptAreaDefinition areaLOCKScriptDefinition{.areaId = AREA_LOCK, .field04 = 0, .init = AreaLOCKInit, .main = AreaLOCKMain};
} // namespace shenmue::s2::areas
#endif
