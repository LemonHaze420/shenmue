#include "s2/areas/area_game.hpp"
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/game_dc.h"
#include "s2/event_queued_dc.h"
#include "s2/areas/common/et_abort.h"
#include "s2/event_cloth.hpp"

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static ClothControlParamEntry clothParameters[] = {{0, GAME_RYO, 4, 1}, {24, GAME_RYO, 4, 0}, {24, GAME_RYO, 16, 1}, {-1, GAME_INVALID, 0, 0}};
#endif
static int moneyPhase = 0;
static int pendingAchievement, pendingPrize;
#else
#include "s2/areas/game/arcade.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/event_characters.hpp"
#include "s2/character.hpp"
#include "s2/event_gameplay_queued.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/fight.hpp"
#include "s2/flag.hpp"
#include "s2/game_runtime.hpp"
#include "s2/help.hpp"
#include "s2/inventory.hpp"
#include "s2/load_title.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/sound_program.hpp"
#include "s2/step_event.hpp"
#include "s2/ui.hpp"
#include <cstring>
namespace shenmue::s2 {
namespace {
constexpr shen_name taskToken{SHEN_NAME(EVNT)}, ryo{SHEN_NAME(RYO_)}, machine{SHEN_NAME(DGAM)}, arena{SHEN_NAME(QJBT)};
std::int32_t pendingAchievement, pendingPrize, moneyPhase;
constexpr Vector3 entrancePositions[]{{1.4660500288009644f, 0, -.7832599878311157f}, {1.2237999439239502f, 0, -.3384000062942505f},
    {.43540000915527344f, 0, 1.5322999954223633f}, {1.1699999570846558f, 0, 0}};
constexpr float entranceAngles[]{135, 105, 35, 90};
constexpr Vector3 playPositions[]{
    entrancePositions[0], {1.0985699892044067f, 0, .148389995098114f}, {.6909999847412109f, 0, 1.0199999809265137f}, {.8500000238418579f, 0, 0}};
constexpr float playAngles[]{180, 90, 0, 90};
constexpr Vector3 resumePositions[]{Vector3{}, {207.2449951171875f, 100.80000305175781f, 93.00499725341797f},
    {210.718994140625f, 100.80000305175781f, 94.73100280761719f}, {228.93499755859375f, 107.19999694824219f, 120.56999969482422f}};
constexpr float resumeAngles[]{0, 214.21099853515625f, 180, 325};
constexpr std::uint32_t enterMotions[]{0x2801, 0x2881, 0x2901, 0x2c81}, loopMotions[]{0x2803, 0x2883, 0x2901, 0x2c81},
    exitMotions[]{0x2802, 0x2882, 0x2904, 0x2c82};
constexpr std::uint8_t helpTopics[]{0x17, 0x16, 0x34, 0x35};
constexpr std::int16_t achievements[]{1739, 1738, 1740, 1741}, prizes[]{1743, 1742, 1744, 1745};
void Camera(std::int32_t id) {
    EventSetCamera request{0, id, machine, machine, 0, {}, 0, 0};
    EVT_AT_SetCam_Callback(&request);
    camCtrlDisableFilmBars();
}
void Place(shen_name parent, const Vector3 &position) {
    EventSetPosition request{0, ryo, parent, position, 0};
    EVT_AT_SetPosRot(&request);
}
void Turn(shen_name parent, float degrees) {
    EventSetAngle request{0, ryo, parent, degrees, 0};
    EVT_AT_SetAngY_Callback(&request);
}
void Voice(const char *token, int delay = 0) {
    EVT_AT_SetVoice(token, delay);
}
void RandomVoice(const char *first, const char *second, int delay = 0) {
    const std::uint8_t value = static_cast<std::uint8_t>(static_cast<std::int64_t>(GetRandomNumberInRange(2)));
    Voice(value == 0 ? first : second, delay);
}
void RandomVoice(const char *first, const char *second, const char *third, int delay = 0) {
    const std::uint8_t value = static_cast<std::uint8_t>(static_cast<std::int64_t>(GetRandomNumberInRange(3)));
    Voice(value == 0 ? first : value == 1 ? second : third, delay);
}
void Help(std::uint32_t kind) {
    if (kind <= 3)
        EV_EventSetUpHelpIcon_0(helpTopics[kind], 0);
    else if (kind >= 10 && kind <= 13)
        EV_EventSetUpHelpIcon_0(helpTopics[kind - 10], 0);
}
void Gravity(bool enabled) {
    EV_SetCharaControllerFlags(ryo, 2, enabled ? NpcCharacterControllerState::Enabled : NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(ryo, 3, enabled ? NpcCharacterControllerState::Enabled : NpcCharacterControllerState::Disabled);
}
void Film(int frames, int from, int to, float delay, bool queued) {
    EventFilmControl request{queued ? 1 : 0, frames, from, 0, 0, 0, to, 0, 0, 0, delay};
    if (!queued)
        EVT_AT_MenCtrl_Callback(&request);
    else {
        auto *task = HLib::EnqueueTaskWithParameter(EVT_AT_MenCtrl_Callback, 6, 0x0b, sizeof(request), taskToken);
        RegisterEventTask(task);
        *static_cast<EventFilmControl *>(HLib::GetTaskParameter(task)) = request;
    }
}
void Reject(GameWork *work, bool cameraAfterBurner) {
    if (!work->hasPlayed) {
        RandomVoice("0147A008", "0147A009");
        if (work->kind == 1 || work->kind == 2)
            Camera(3050 + work->kind);
        HLib::SetupTaskDelay(60);
    } else if (cameraAfterBurner && !work->kind)
        Camera(3050);
    work->state = 10;
}
} // namespace

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void GameLocalDebugNullsub() {
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void InitGame() {
    pendingAchievement = 0;
    pendingPrize = 0;
    moneyPhase = 0;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueGame(void *data) {
    GameRequest *request = data;
    FTBL.SetPlayerControlEnabled(0);
    if (request->kind != 10)
        QueueClearNpcs(GameEnqueueCallback, request);
    else {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(GameWaitStreetFightCallback, 4, 11, sizeof(GameRequest), TASK_EVNT);
        GameRequest *copy = FTBL.HLib_GetTaskParameter(task);
        copy->kind = request->kind;
        copy->position.x = request->position.x;
        copy->position.y = request->position.y;
        copy->position.z = request->position.z;
        copy->yaw = request->yaw;
        FTBL.SetFightModeFlags((unsigned short)(FTBL.GetFightModeFlags() | 7));
        FTBL.EV_SetPlayerFlag(12, 1234, 1);
    }
}
#else
void QueueGame(std::uintptr_t argument) {
    auto *request = reinterpret_cast<GameRequest *>(argument);
    SetPlayerControlEnabled(0);
    if (request->kind == 10) {
        auto *task = HLib::EnqueueTaskWithParameter(GameWaitStreetFightCallback, 4, 0x0b, sizeof(GameRequest), taskToken);
        std::memcpy(HLib::GetTaskParameter(task), request, sizeof(GameRequest));
        SetFightModeFlags(GetFightModeFlags() | 7U);
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1234, 1);
    } else {
        SetPlayerControlEnabled(0);
        auto *task = HLib::EnqueueTaskWithParameter(EVT_AT_NPCClear_Callback, 6, 0x0b, sizeof(StepNpcClearWork), taskToken);
        RegisterEventTask(task);
        auto *clear = static_cast<StepNpcClearWork *>(HLib::GetTaskParameter(task));
        clear->callback = GameEnqueueCallback;
        clear->callbackData = request;
        clear->reserved10 = 0;
        clear->state = 0;
        clear->delay = 3;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GameWaitStreetFightCallback(void *data) {
    FTBL.DebugLogToFileRemoved(".");
    if (!FTBL.EV_GetPlayerFlag(11, 1233)) {
        FTBL.DebugLogToFileRemoved("\n");
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        QueueClearNpcs(GameEnqueueCallback, data);
#else
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.EV_ResetFreeTalkFlags();
        GameEnqueueCallback(data);
#endif
        FTBL.HLib_DestroyCurrentTask();
    }
}
#else
void GameWaitStreetFightCallback(void *data) {
    GameLocalDebugNullsub();
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1233))
        return;
    GameLocalDebugNullsub();
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    GameEnqueueCallback(data);
    HLib::DestroyCurrentTask();
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GameEnqueueCallback(void *data) {
    GameRequest *request = data;
    HLibTask *task;
    GameWork *work;
    float board[4] = {1, 1, 1, 1};
    Vector3 position;
    Vector3i rotation;
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.DebugLogToFileRemoved("chk->posx >> %f\n", request->position.x);
#endif
    task = FTBL.HLib_EnqueueTaskWithParameter(GameMainCallback, 5, 11, sizeof(GameWork), TASK_EVNT);
    work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->kind = request->kind;
    work->cost = 5;
    work->hasPlayed = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->parent = FTBL.HLib_GetCurrentTask();
#endif
    pendingAchievement = 0;
    pendingPrize = 0;
    FTBL.CreateEventCharacter(3, 0, GAME_MACHINE);
    position.x = request->position.x;
    position.y = request->position.y;
    position.z = request->position.z;
    rotation.x = 0;
    rotation.y = ((int)(request->yaw * 8192 / 45)) & 0xffff;
    rotation.z = 0;
    FTBL.EV_AT_SetPos(GAME_MACHINE, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(GAME_MACHINE, 0x38000000, &rotation, 0);
    FTBL.SetScenarioReflectorBoardValues(GAME_RYO, board);
    FTBL.SetRefBoardParamsForCharaById(GAME_RYO, 1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_SetNewSceneIndex();
    if (work->kind < 10)
        EVT_AT_MenCtrl(8, 0, 0, 0, 0, 255, 0, 0, 0, 0);
    FTBL.HLib_SetupTaskDelay(-1);
#else
    if (1)
        FTBL.EV_SetNewSceneIndex();
#endif
    FTBL.EV_SetCharaControllerFlags(GAME_RYO, 2, 0);
    FTBL.EV_SetCharaControllerFlags(GAME_RYO, 3, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    SHENMUE_EVENT_BOUNDARY();
#endif
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "GAME", 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_LoadCutsceneFromCurrentScene("0118E000.smp");
    FTBL.EV_FreeAuthorPak(1, "0147");
#endif
    QueueEventAbort(3, GameExitCallback, work, 2000000000);
    SetEventAbortFlags(3, 4);
}
#else
void GameEnqueueCallback(void *data) {
    const auto *request = static_cast<const GameRequest *>(data);
    const Vector4 board{1, 1, 1, 1};
    SetPlayerControlEnabled(0);
    auto *task = HLib::EnqueueTaskWithParameter(GameMainCallback, 5, 0x0b, sizeof(GameWork), taskToken);
    auto *work = static_cast<GameWork *>(HLib::GetTaskParameter(task));
    work->task = task;
    work->kind = request->kind;
    work->cost = 5;
    work->hasPlayed = 0;
    // state and purchase are left uninitialized.
    pendingAchievement = 0;
    pendingPrize = 0;
    CreateEventCharacter(CharacterCreationHighModel, nullptr, machine);
    const Vector3i rotation{0, static_cast<std::uint16_t>(static_cast<std::int32_t>((request->yaw * 8192) / 45)), 0};
    EV_AT_SetPos(machine, EventTransformFlags::AllAxes, request->position);
    EV_AT_SetAngY(machine, EventTransformFlags::AllAxes, rotation);
    SetScenarioReflectorBoardValues(ryo, &board);
    EV_SetRefBoardParamsFor(ryo, 1);
    EV_SetNewSceneIndex();
    Gravity(false);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("GAME"), 0);
    EV_LoadCutsceneFromCurrentScene("0118E000.smp");
    EV_FreeAuthorPak(1, "0147");
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GameMainCallback(void *data) {
    GameWork *work = data;
    FTBL.DebugLogToFileRemoved("wk->mode >> %d\n", work->kind);
    switch (work->kind) {
    case 0:
    case 1:
    case 2:
    case 3:
        work->state = 0;
        FTBL.HLib_SetCurrentTaskTo(GameAuthorCallback);
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        work->hasPlayed = 1;
        work->state = 8;
        FTBL.HLib_SetCurrentTaskTo(GameAuthorCallback);
        break;
    case 99:
        FTBL.HLib_SetCurrentTaskTo(GameExitCallback);
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_GAME.c", 232);
#else
        FTBL.EventAssertNullsub("./src/et_GAME.c", 246);
#endif
        break;
    }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    switch (work->kind) {
    case 0:
    case 10:
        FTBL.EV_EventSetUpHelpIcon_0(23, 0);
        break;
    case 1:
    case 11:
        FTBL.EV_EventSetUpHelpIcon_0(22, 0);
        break;
    case 2:
    case 12:
        FTBL.EV_EventSetUpHelpIcon_0(52, 0);
        break;
    case 3:
    case 13:
        FTBL.EV_EventSetUpHelpIcon_0(53, 0);
        break;
    }
    FTBL.FinishLoading();
#endif
}
#else
void GameMainCallback(void *data) {
    auto *work = static_cast<GameWork *>(data);
    if (work->kind <= 3) {
        work->state = 0;
        HLib::SetCurrentTaskTo(GameAuthorCallback);
    } else if (work->kind >= 10 && work->kind <= 13) {
        work->hasPlayed = 1;
        work->state = 8;
        HLib::SetCurrentTaskTo(GameAuthorCallback);
    } else if (work->kind == 99)
        HLib::SetCurrentTaskTo(GameExitCallback);
    Help(work->kind);
    FinishLoading();
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GameAuthorCallback(void *data) {
    GameWork *work = data;
    int delay = 0, credits;
    short choices[4];
    Vector3 target;
    switch (work->state) {
    case 0:
        delay = 8;
        work->state = 1;
        break;
    case 1: {
        EVT_AT_MenCtrl(30, 255, 0, 0, 0, 0, 0, 0, 0, 0);
        FTBL.GetCharaPosition(GAME_MACHINE, GAME_INVALID, &target, 0x40000000);
        target.y += 1.2f;
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(GAME_RYO), &target, 1);
        EVT_AT_SetMot(GAME_RYO, 0xf002, 0, 1, 0x40000000, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetVoice("0147A001", 10);
#endif
        switch (work->kind) {
        case 0:
            EVT_AT_SetPos(GAME_RYO, GAME_MACHINE, 1.4660500288009644f, 0.0f, -0.7832599878311157f, 0);
            EVT_AT_SetAngY(GAME_RYO, GAME_MACHINE, 135.0f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_RepeatCall(GameMessage, "●青アフターバーナー…＆１回５ドルか", 10, 1);
#endif
            EVT_AT_SetCam(3000, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
            delay = 40;
            break;
        case 1:
            EVT_AT_SetPos(GAME_RYO, GAME_MACHINE, 1.2237999439239502f, 0.0f, -0.3384000062942505f, 0);
            EVT_AT_SetAngY(GAME_RYO, GAME_MACHINE, 105.0f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_RepeatCall(GameMessage, "●青アウトラン…＆１回５ドルか", 10, 1);
#endif
            EVT_AT_SetCam(3001, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.EV_LoadCutsceneFromCurrentScene("0118E000.smp");
#endif
            delay = 40;
            break;
        case 2:
            EVT_AT_SetPos(GAME_RYO, GAME_MACHINE, 0.43540000915527344f, 0.0f, 1.5322999954223633f, 0);
            EVT_AT_SetAngY(GAME_RYO, GAME_MACHINE, 35.0f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_RepeatCall(GameMessage, "●青スペースハリアー…＆１回５ドルか", 10, 1);
#endif
            EVT_AT_SetCam(3002, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
            delay = 40;
            break;
        case 3:
            EVT_AT_SetPos(GAME_RYO, GAME_MACHINE, 1.1699999570846558f, 0.0f, 0.0f, 0);
            EVT_AT_SetAngY(GAME_RYO, GAME_MACHINE, 90.0f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_RepeatCall(GameMessage, "●青ハングオン…＆１回５ドルか", 10, 1);
#endif
            EVT_AT_SetCam(3003, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
            delay = 40;
            break;
        }
        work->state = 2;
        break;
    }
    case 2: {
        choices[0] = -1;
        choices[3] = -1;
        choices[1] = GAME_PLAY_CHOICE;
        choices[2] = GAME_QUIT_CHOICE;
        FTBL.SetupControlSpeakAndUI(choices, 600, 65535, 2);
        work->state = 3;
        break;
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 3:
        if (FTBL.GetShouldRenderIcons(2))
            goto done;
        if (FTBL.shenGetCtrlSpeakIconFlag() == GAME_PLAY_CHOICE) {
            if (FTBL.GetPlayerStat(2) < work->cost) {
                EVT_AT_StartMoneyCount(0, 0);
                EVT_RepeatCall(GameMessage, "●青金が足りないか", 0, 1);
                if (!work->hasPlayed) {
                    switch (work->kind) {
                    case 0:
                        EVT_AT_SetCam(3050, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                        break;
                    case 1:
                        EVT_AT_SetCam(3051, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                        break;
                    case 2:
                        EVT_AT_SetCam(3052, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                        break;
                    case 3:
                        break;
                    }
                }
            } else {
                work->state = 4;
                delay = 20;
                break;
            }
        } else {
            EVT_RepeatCall(GameMessage, "●青やめとこう", 0, 1);
            if (!work->hasPlayed) {
                switch (work->kind) {
                case 0:
                    break;
                case 1:
                    EVT_AT_SetCam(3051, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                    break;
                case 2:
                    EVT_AT_SetCam(3052, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                    break;
                case 3:
                    break;
                }
            } else if (!work->kind) {
                EVT_AT_SetCam(3050, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
            }
        }
        goto rejectedWithWait;
#else
    case 3:
        if (FTBL.GetShouldRenderIcons(2))
            goto done;
        if (FTBL.shenGetCtrlSpeakIconFlag() == GAME_PLAY_CHOICE) {
            if (FTBL.GetPlayerStat(2) < work->cost) {
                EVT_AT_StartMoneyCount(0, 0);
                switch ((unsigned char)(int)FTBL.GetRandomNumberInRange(3.0f)) {
                case 0:
                    EVT_AT_SetVoice("0147A005", 0);
                    break;
                case 1:
                    EVT_AT_SetVoice("0147A006", 0);
                    break;
                default:
                    EVT_AT_SetVoice("0147A007", 0);
                    break;
                }
                if (!work->hasPlayed) {
                    switch (work->kind) {
                    case 0:
                        EVT_AT_SetCam(3050, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                        break;
                    case 1:
                        EVT_AT_SetCam(3051, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                        break;
                    case 2:
                        EVT_AT_SetCam(3052, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                        break;
                    case 3:
                        break;
                    }
                }
                goto rejectedWithWait;
            } else {
                work->state = 4;
                delay = 20;
                break;
            }
        } else {
            if (!work->hasPlayed) {
                if ((unsigned char)(int)FTBL.GetRandomNumberInRange(2.0f) == 0)
                    EVT_AT_SetVoice("0147A008", 0);
                else
                    EVT_AT_SetVoice("0147A009", 0);
                switch (work->kind) {
                case 0:
                case 3:
                    break;
                case 1:
                    EVT_AT_SetCam(3051, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                    break;
                case 2:
                    EVT_AT_SetCam(3052, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                    break;
                }
                delay = 60;
            } else {
                if (!work->kind)
                    EVT_AT_SetCam(3050, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                delay = 0;
            }
            goto rejected;
        }
#endif
    case 4:
        if (!work->hasPlayed) {
            switch (work->kind) {
            case 0:
                EVT_AT_SetCam(3010, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                break;
            case 1:
                EVT_AT_SetCam(3011, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                break;
            case 2:
            case 3:
                break;
            }
        }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        switch (work->kind) {
        case 0:
        case 10:
            FTBL.EV_EventSetUpHelpIcon_0(23, 0);
            break;
        case 1:
        case 11:
            FTBL.EV_EventSetUpHelpIcon_0(22, 0);
            break;
        case 2:
        case 12:
            FTBL.EV_EventSetUpHelpIcon_0(52, 0);
            break;
        case 3:
        case 13:
            FTBL.EV_EventSetUpHelpIcon_0(53, 0);
            break;
        }
        FTBL.FinishLoading();
#endif
        EVT_AT_MoneyUI(45, 0, 5, 0);
        work->state = 5;
        break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 5:
        if (!GameMoneyPoll())
            goto done;
        work->purchase = FTBL.GetNumBet();
        FTBL.DebugLogToFileRemoved("ReturnCredit = [%d]\n", work->purchase);
        if (work->purchase >= 1) {
            EVT_AT_StartMoneyCount(-work->purchase, 0);
            work->state = 6;
        } else {
            EVT_RepeatCall(GameMessage, "●青やめとこう", 0, 1);
            goto rejectedWithWait;
        }
        break;
#else
    case 5:
        if (!GameMoneyPoll())
            goto done;
        work->purchase = FTBL.GetNumBet();
        FTBL.DebugLogToFileRemoved("ReturnCredit = [%d]\n", work->purchase);
        if (work->purchase >= 1) {
            EVT_AT_StartMoneyCount(-work->purchase, 0);
            work->state = 6;
            if (!work->hasPlayed) {
                switch ((unsigned char)(int)FTBL.GetRandomNumberInRange(3.0f)) {
                case 0:
                    EVT_AT_SetVoice("0147A002", 20);
                    break;
                case 1:
                    EVT_AT_SetVoice("0147A003", 20);
                    break;
                default:
                    EVT_AT_SetVoice("0147A004", 20);
                    break;
                }
            }
        } else {
            if (!work->hasPlayed) {
                if ((unsigned char)(int)FTBL.GetRandomNumberInRange(2.0f) == 0) {
                    EVT_AT_SetVoice("0147A008", 0);
                } else {
                    EVT_AT_SetVoice("0147A009", 0);
                }
                delay = 60;
            }
        rejected:
            work->state = 10;
        }
        break;
#endif
    case 6:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetLoadingBusy();
#endif
        EVT_AT_SetSample(50, 1, 0);
        if (!work->hasPlayed) {
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(GAME_RYO), 0, 0);
            switch (work->kind) {
            case 0:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.SetMGOTOSIDAMA(3, 1);
#endif
                EVT_AT_SetCam(3020, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                EVT_AT_SetMot(GAME_RYO, 0x2801, 0, 1, 0x40000000, 0);
                EVT_AT_SetPos(GAME_RYO, GAME_MACHINE, 1.4660500288009644f, 0.0f, -0.7832599878311157f, 0);
                EVT_AT_SetAngY(GAME_RYO, GAME_MACHINE, 180.0f, 0);
                EVT_AT_MenCtrl(20, 0, 0, 0, 0, 255, 0, 0, 0, 240);
                delay = 260;
                break;
            case 1:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.SetMGOTOSIDAMA(2, 1);
#endif
                EVT_AT_SetCam(3021, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                EVT_AT_SetMot(GAME_RYO, 0x2881, 0, 1, 0x40000000, 0);
                EVT_AT_SetPos(GAME_RYO, GAME_MACHINE, 1.0985699892044067f, 0.0f, 0.148389995098114f, 0);
                EVT_AT_SetAngY(GAME_RYO, GAME_MACHINE, 90.0f, 0);
                EVT_AT_MenCtrl(20, 0, 0, 0, 0, 255, 0, 0, 0, 240);
                delay = 260;
                break;
            case 2:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.SetMGOTOSIDAMA(1, 1);
#endif
                EVT_AT_SetCam(3022, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                EVT_AT_SetMot(GAME_RYO, 0x2901, 0, 1, 0x40000000, 0);
                EVT_AT_SetPos(GAME_RYO, GAME_MACHINE, 0.6909999847412109f, 0.0f, 1.0199999809265137f, 0);
                EVT_AT_SetAngY(GAME_RYO, GAME_MACHINE, 0.0f, 0);
                EVT_AT_MenCtrl(20, 0, 0, 0, 0, 255, 0, 0, 0, 240);
                delay = 260;
                break;
            case 3:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.SetMGOTOSIDAMA(0, 1);
#endif
                EVT_AT_SetCam(3023, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                EVT_AT_SetMot(GAME_RYO, 0x2c81, 0, 1, 0x40000000, 0);
                EVT_AT_SetPos(GAME_RYO, GAME_MACHINE, 0.8500000238418579f, 0.0f, 0.0f, 0);
                EVT_AT_SetAngY(GAME_RYO, GAME_MACHINE, 90.0f, 0);
                EVT_AT_MenCtrl(20, 0, 0, 0, 0, 255, 0, 0, 0, 220);
                delay = 240;
                break;
            }
            work->hasPlayed = 1;
        } else {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if ((unsigned char)(int)FTBL.GetRandomNumberInRange(2.0f) == 0) {
                EVT_AT_SetVoice("0147A014", 0);
            } else {
                EVT_AT_SetVoice("0147A015", 0);
            }
#endif
            EVT_AT_MenCtrl(20, 0, 0, 0, 0, 255, 0, 0, 0, 60);
            delay = 80;
        }
        work->state = 7;
        break;
    case 7:
        FTBL.emuSetNextState(10, work->purchase / 5);
        switch (work->kind) {
        case 0:
            FTBL.emuSetNextState(1, 50);
            break;
        case 1:
            FTBL.emuSetNextState(0, 50);
            break;
        case 2:
            FTBL.emuSetNextState(3, 51);
            break;
        case 3:
            FTBL.emuSetNextState(2, 50);
            break;
        default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.EventAssertNullsub("./src/et_GAME.c", 414);
#else
            FTBL.EventAssertNullsub("./src/et_GAME.c", 492);
#endif
            break;
        }
        break;
    case 8:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.DebugLogToFileRemoved("----- GAME_PA -----\n");
#endif
        FTBL.ST_LoadTitleFade();
        EVT_AT_MenCtrl(20, 255, 0, 0, 0, 0, 0, 0, 0, 3);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetSample(30, 0, 0);
#endif
        credits = FTBL.emuSetNextState(11, 0);
        if (credits) {
            EVT_AT_StartMoneyCount(credits * 5, 20);
            delay = 90;
        }
        if (work->kind >= 10)
            work->kind -= 10;
        switch (work->kind) {
        case 0:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_AT_CharaDisp(GAME_RYO, 0, 1);
#endif
            FTBL.SetSceneInfos(g_actNumber, g_currentMap, 0);
            EVT_AT_SetMot(GAME_RYO, 0x2803, 0, 1, 0x40000000, 0);
            EVT_AT_SetCam(3030, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
            if (FTBL.emuSetNextState(20, 0))
                pendingAchievement = 1739;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (FTBL.emuSetNextState(21, 0) == 1)
#else
            if (FTBL.emuSetNextState(21, 0) == 1 && !FTBL.GetItemState(4244))
#endif
                pendingPrize = 1743;
            break;
        case 1:
            FTBL.SetSceneInfos(g_actNumber, g_currentMap, 1);
            EVT_AT_SetMot(GAME_RYO, 0x2883, 0, 1, 0x40000000, 0);
            EVT_AT_SetPos(GAME_RYO, GAME_RYO, 207.2449951171875f, 100.80000305175781f, 93.00499725341797f, 0);
            EVT_AT_SetAngY(GAME_RYO, GAME_RYO, 214.21099853515625f, 0);
            EVT_AT_SetCam(3031, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.EV_LoadCutsceneFromCurrentScene("0118E000.smp");
#endif
            if (FTBL.emuSetNextState(20, 0))
                pendingAchievement = 1738;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (FTBL.emuSetNextState(21, 0) == 1)
#else
            if (FTBL.emuSetNextState(21, 0) == 1 && !FTBL.GetItemState(4245))
#endif
                pendingPrize = 1742;
            break;
        case 2:
            FTBL.SetSceneInfos(g_actNumber, g_currentMap, 1);
            EVT_AT_SetMot(GAME_RYO, 0x2901, 194, 0, 0x40000000, 0);
            EVT_AT_SetPos(GAME_RYO, GAME_RYO, 210.718994140625f, 100.80000305175781f, 94.73100280761719f, 0);
            EVT_AT_SetAngY(GAME_RYO, GAME_RYO, 180.0f, 0);
            EVT_AT_SetCam(3032, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
            if (FTBL.emuSetNextState(20, 0))
                pendingAchievement = 1740;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (FTBL.emuSetNextState(21, 0) == 1)
#else
            if (FTBL.emuSetNextState(21, 0) == 1 && !FTBL.GetItemState(4246))
#endif
                pendingPrize = 1744;
            break;
        case 3:
            FTBL.SetSceneInfos(g_actNumber, g_currentMap, 1);
            EVT_AT_SetMot(GAME_RYO, 0x2c81, 194, 0, 0x40000000, 0);
            EVT_AT_SetPos(GAME_RYO, GAME_RYO, 228.93499755859375f, 107.19999694824219f, 120.56999969482422f, 0);
            EVT_AT_SetAngY(GAME_RYO, GAME_RYO, 325.0f, 0);
            EVT_AT_SetCam(3033, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
            if (FTBL.emuSetNextState(20, 0))
                pendingAchievement = 1741;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (FTBL.emuSetNextState(21, 0) == 1)
#else
            if (FTBL.emuSetNextState(21, 0) == 1 && !FTBL.GetItemState(4247))
#endif
                pendingPrize = 1745;
            break;
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (!FTBL.shenGetMinutesUntilNextFrameMinute()) {
            EVT_RepeatCall(GameMessage, "●青やめとこう", 0, 1);
            if (!work->hasPlayed) {
                switch (work->kind) {
                case 0:
                    EVT_AT_SetCam(3050, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                    break;
                case 1:
                    EVT_AT_SetCam(3051, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                    break;
                case 2:
                    EVT_AT_SetCam(3052, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                    break;
                case 3:
                    break;
                }
            } else if (!work->kind) {
                EVT_AT_SetCam(3040, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
            }
        rejectedWithWait:
            work->state = 10;
            delay = 60;
        } else {
            EVT_RepeatCall(GameMessage, "●青続けてみるか…", 20, 1);
            work->state = 2;
            delay += 40;
        }
        break;
#else
        if (!FTBL.shenGetMinutesUntilNextFrameMinute()) {
            if (!work->hasPlayed) {
                if ((unsigned char)(int)FTBL.GetRandomNumberInRange(2.0f) == 0) {
                    EVT_AT_SetVoice("0147A008", 0);
                } else {
                    EVT_AT_SetVoice("0147A009", 0);
                }
                switch (work->kind) {
                case 0:
                    EVT_AT_SetCam(3050, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                    break;
                case 1:
                    EVT_AT_SetCam(3051, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                    break;
                case 2:
                    EVT_AT_SetCam(3052, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                    break;
                case 3:
                    break;
                }
            } else if (!work->kind) {
                EVT_AT_SetCam(3040, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
            }
        rejectedWithWait:
            work->state = 10;
            delay = 60;
        } else {
            if (pendingAchievement || pendingPrize) {
                if ((unsigned char)(int)FTBL.GetRandomNumberInRange(2.0f) == 0) {
                    EVT_AT_SetVoice("0147A011", 10);
                } else {
                    EVT_AT_SetVoice("0147A012", 10);
                }
                work->state = 10;
            } else {
                if ((unsigned char)(int)FTBL.GetRandomNumberInRange(2.0f) == 0) {
                    EVT_AT_SetVoice("0147A011", 10);
                } else {
                    EVT_AT_SetVoice("0147A013", 10);
                }
                work->state = 2;
            }
            delay += 40;
        }
        break;
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 10:
        switch (work->kind) {
        case 0:
            if (work->hasPlayed) {
                EVT_AT_SetCam(3045, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                EVT_AT_SetMot(GAME_RYO, 0x2802, 0, 1, 0x40000000, 0);
                delay = 200;
            }
            break;
        case 1:
            if (work->hasPlayed) {
                EVT_AT_SetMot(GAME_RYO, 0x2882, 0, 1, 0x40000000, 0);
                delay = 230;
            }
            break;
        case 2:
            if (work->hasPlayed) {
                EVT_AT_SetCam(3042, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                EVT_AT_SetMot(GAME_RYO, 0x2904, 0, 1, 0x40000000, 0);
                delay = 129;
            }
            break;
        case 3:
            if (work->hasPlayed) {
                EVT_AT_SetCam(3043, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                EVT_AT_SetMot(GAME_RYO, 0x2c82, 0, 1, 0x40000000, 0);
                delay = 129;
            }
            break;
        }
        work->state = 11;
        break;
#else
    case 10:
        FTBL.SetLoadingBusy();
        if (work->hasPlayed) {
            if ((unsigned char)(int)FTBL.GetRandomNumberInRange(2.0f) == 0) {
                EVT_AT_SetVoice("0147A008", 0);
            } else {
                EVT_AT_SetVoice("0147A017", 0);
            }
            switch (work->kind) {
            case 0: {
                EVT_AT_CharaDisp(GAME_RYO, 0, 0);
                EVT_AT_SetCam(3045, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                EVT_AT_SetMot(GAME_RYO, 0x2802, 0, 1, 0x40000000, 0);
                delay = 200;
            } break;
            case 1: {
                EVT_AT_SetCam(3041, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                EVT_AT_SetMot(GAME_RYO, 0x2882, 0, 1, 0x40000000, 0);
                delay = 230;
            } break;
            case 2: {
                EVT_AT_SetCam(3042, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                EVT_AT_SetMot(GAME_RYO, 0x2904, 0, 1, 0x40000000, 0);
                delay = 129;
            } break;
            case 3: {
                EVT_AT_SetCam(3043, GAME_MACHINE, GAME_MACHINE, 0, 0, 0);
                EVT_AT_SetMot(GAME_RYO, 0x2c82, 0, 1, 0x40000000, 0);
                CreateClothControlTask(clothParameters);
                delay = 129;
            } break;
            }
        }
        work->state = 11;
        break;
#endif
    case 11:
        EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 0);
        if (!(pendingAchievement | pendingPrize) && g_currentMap != GAME_ARENA) {
            EVT_AT_MenCtrl(16, 255, 0, 0, 0, 0, 0, 0, 0, 30);
            FTBL.DebugLogToFileRemoved("FADEIN\n");
        } else {
            if (!work->hasPlayed) {
                EVT_AT_MenCtrl(16, 255, 0, 0, 0, 0, 0, 0, 0, 30);
                FTBL.DebugLogToFileRemoved("FADEIN\n");
            } else
                FTBL.DebugLogToFileRemoved("NO_FADEIN\n");
        }
        EVT_AT_SetMot(GAME_RYO, 0xf002, 0, 1, 0x40000000, 30);
        switch (work->kind) {
        case 0:
            EVT_AT_SetPos(GAME_RYO, 0, 268.89999f, 101.575f, 233.38f, 30);
            EVT_AT_SetAngY(GAME_RYO, 0, 150.0f, 30);
            break;
        case 1:
            EVT_AT_SetPos(GAME_RYO, GAME_MACHINE, 1.0985699892044067f, 0.0f, 0.148389995098114f, 30);
            EVT_AT_SetAngY(GAME_RYO, GAME_MACHINE, 90.0f, 30);
            break;
        case 2:
            EVT_AT_SetPos(GAME_RYO, GAME_MACHINE, 0.6909999847412109f, 0.0f, 1.0199999809265137f, 30);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_AT_SetAngY(GAME_RYO, GAME_MACHINE, 90.0f, 30);
#else
            EVT_AT_SetAngY(GAME_RYO, GAME_MACHINE, 60.0f, 30);
#endif
            break;
        case 3:
            EVT_AT_SetPos(GAME_RYO, GAME_MACHINE, 1.1699999570846558f, 0.0f, 0.0f, 30);
            EVT_AT_SetAngY(GAME_RYO, GAME_MACHINE, 90.0f, 30);
            break;
        }
        delay = 30;
        FTBL.HLib_SetCurrentTaskTo(GameMainCallback);
        work->kind = 99;
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_GAME.c", 573);
#else
        FTBL.EventAssertNullsub("./src/et_GAME.c", 677);
#endif
        break;
    }
done:
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
#else
void GameAuthorCallback(void *data) {
    auto *work = static_cast<GameWork *>(data);
    int delay = 0;
    switch (work->state) {
    case 0:
        work->state = 1;
        delay = 8;
        break;
    case 1: {
        Film(30, 255, 0, 0, false);
        Vector3 target;
        EV_GetCharaPosition(machine, CHARACTER_TRANSLATION_ROOT, &target, EventTransformFlags::World);
        target.y += 1.2f;
        mtwkUpdateWithPosition(scenFindMotionwork(ryo), &target, 1);
        EVT_AT_SetMot(ryo, 0xf002, 0, 1, 0x40000000, 0);
        Voice("0147A001", 10); // @text EN: "Five dollars a game=@" | JA: "１回５ドルか…"
        if (work->kind <= 3) {
            Place(machine, entrancePositions[work->kind]);
            Turn(machine, entranceAngles[work->kind]);
            Camera(3000 + work->kind);
            delay = 40;
        }
        work->state = 2;
        break;
    }
    case 2: {
        std::int16_t choices[]{-1, 36, 23, -1};
        SetupControlSpeakAndUI(choices, 600, 65535, 2);
        work->state = 3;
        break;
    }
    case 3:
        if (GetShouldRenderIcons(RenderIconSlot::ActionSelector))
            return;
        if (shenGetCtrlSpeakIconFlag() != 36) {
            Reject(work, true);
            return;
        }
        if (GetPlayerStat(PlayerStatsId::Cash) >= work->cost) {
            work->state = 4;
            delay = 20;
            break;
        }
        AddThisToCashOrSegaCoins(0, ECashOrCoins::Cash2);
        RandomVoice("0147A005", "0147A006", "0147A007");
        if (!work->hasPlayed && work->kind <= 2)
            Camera(3050 + work->kind);
        work->state = 10;
        delay = 60;
        break;
    case 4:
        if (!work->hasPlayed && work->kind <= 1)
            Camera(3010 + work->kind);
        Help(work->kind);
        FinishLoading();
        SetMoneyRelatedUIElement(45, 0, 5);
        work->state = 5;
        break;
    case 5:
        if (!moneyPhase) {
            if (GetShouldRenderIcons(RenderIconSlot::MoneyMessage))
                ++moneyPhase;
            return;
        }
        if (moneyPhase == 1) {
            if (!GetShouldRenderIcons(RenderIconSlot::MoneyMessage))
                ++moneyPhase;
            return;
        }
        if (moneyPhase != 2)
            return;
        moneyPhase = 0;
        work->purchase = static_cast<std::int32_t>(GetNumBet());
        if (work->purchase >= 1) {
            AddThisToCashOrSegaCoins(-work->purchase, ECashOrCoins::Cash2);
            work->state = 6;
            if (!work->hasPlayed)
                RandomVoice("0147A002", "0147A003", "0147A004", 20);
        } else {
            if (!work->hasPlayed) {
                RandomVoice("0147A008", "0147A009");
                delay = 60;
            }
            work->state = 10;
        }
        break;
    case 6:
        GameLocalDebugNullsub();
        spmFadeOut();
        if (work->hasPlayed) {
            RandomVoice("0147A014", "0147A015");
            Film(20, 0, 255, 60, true);
            delay = 80;
            work->state = 7;
            break;
        }
        mtwkUpdateWithPosition(scenFindMotionwork(ryo), nullptr, 0);
        if (work->kind <= 3) {
            SetCurrentGameFlag(static_cast<std::uint8_t>(3 - work->kind), 1);
            Camera(3020 + work->kind);
            EVT_AT_SetMot(ryo, enterMotions[work->kind], 0, 1, 0x40000000, 0);
            Place(machine, playPositions[work->kind]);
            Turn(machine, playAngles[work->kind]);
            Film(20, 0, 255, work->kind == 3 ? 220 : 240, true);
            delay = work->kind == 3 ? 240 : 260;
        }
        work->hasPlayed = 1;
        work->state = 7;
        break;
    case 7:
        SetArcadeEmulatorState(EmulatorState::SetEntryID, work->purchase / 5);
        switch (work->kind) {
        case 0:
            SetArcadeEmulatorState(EmulatorState::StartAfterBurner, 50);
            break;
        case 1:
            SetArcadeEmulatorState(EmulatorState::StartOutRun, 50);
            break;
        case 2:
            SetArcadeEmulatorState(EmulatorState::StartHarrier, 51);
            break;
        case 3:
            SetArcadeEmulatorState(EmulatorState::StartHangOn, 50);
            break;
        default:
            break;
        }
        return;
    case 8: {
        ST_LoadTitleFade();
        Film(20, 255, 0, 3, true);
        EV_spmBeginSampleExecute();
        const int credits = SetArcadeEmulatorState(EmulatorState::GetEntryID, 0);
        if (credits) {
            PATI_StartMoneyCount(5 * credits, 20);
            delay = 90;
        }
        if (work->kind >= 10)
            work->kind -= 10;
        if (work->kind <= 3) {
            if (!work->kind)
                EV_DisableCharacterDisplay(ryo);
            SetSceneInfos(g_actNumber, g_currentMap, work->kind ? 1 : 0);
            EVT_AT_SetMot(ryo, loopMotions[work->kind], work->kind >= 2 ? 194 : 0, work->kind >= 2 ? 0 : 1, 0x40000000, 0);
            if (work->kind) {
                Place(ryo, resumePositions[work->kind]);
                Turn(ryo, resumeAngles[work->kind]);
            }
            Camera(3030 + work->kind);
            if (SetArcadeEmulatorState(EmulatorState::GetScoreThresholdReached, 0))
                pendingAchievement = achievements[work->kind];
            if (SetArcadeEmulatorState(EmulatorState::GetCompletionFlag, 0) == 1 && !GetItemState(4244 + work->kind))
                pendingPrize = prizes[work->kind];
        }
        if (shenGetMinutesUntilNextFrameMinute()) {
            if (pendingAchievement || pendingPrize) {
                RandomVoice("0147A011", "0147A012", 10);
                work->state = 10;
            } else {
                RandomVoice("0147A011", "0147A013", 10);
                work->state = 2;
            }
            delay += 40;
        } else {
            if (work->hasPlayed) {
                if (!work->kind)
                    Camera(3040);
            } else {
                RandomVoice("0147A008", "0147A009");
                if (work->kind <= 2)
                    Camera(3050 + work->kind);
            }
            work->state = 10;
            delay = 60;
        }
        break;
    }
    case 10:
        GameLocalDebugNullsub();
        if (work->hasPlayed) {
            RandomVoice("0147A008", "0147A017");
            if (work->kind <= 3) {
                if (!work->kind)
                    EV_EnableCharacterDisplay(ryo);
                Camera(!work->kind ? 3045 : 3040 + work->kind);
                EVT_AT_SetMot(ryo, exitMotions[work->kind], 0, 1, 0x40000000, 0);
                if (work->kind == 3)
                    CreateClothControlTask();
                delay = !work->kind ? 200 : work->kind == 1 ? 230 : 129;
            }
        }
        work->state = 11;
        break;
    case 11:
        Film(30, 0, 255, 0, false);
        if (((pendingAchievement | pendingPrize) == 0 && g_currentMap.name != arena.name) || !work->hasPlayed)
            Film(16, 255, 0, 30, true);
        EVT_AT_SetMot(ryo, 0xf002, 0, 1, 0x40000000, 30);
        switch (work->kind) {
        case 0:
            EVT_AT_SetPos(ryo, shen_name{0}, {268.89999f, 101.575f, 233.38f}, 30);
            EVT_AT_SetAngY(ryo, shen_name{0}, 150, 30);
            break;
        case 1:
            EVT_AT_SetPos(ryo, machine, playPositions[1], 30);
            EVT_AT_SetAngY(ryo, machine, 90, 30);
            break;
        case 2:
            EVT_AT_SetPos(ryo, machine, playPositions[2], 30);
            EVT_AT_SetAngY(ryo, machine, 60, 30);
            break;
        case 3:
            EVT_AT_SetPos(ryo, machine, entrancePositions[3], 30);
            EVT_AT_SetAngY(ryo, machine, 90, 30);
            break;
        default:
            break;
        }
        HLib::SetCurrentTaskTo(GameMainCallback);
        work->kind = 99;
        delay = 30;
        break;
    default:
        return;
    }
    if (delay)
        HLib::SetupTaskDelay(delay);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int GameMoneyControl(int mode) {
    int result = 0;
    if (!mode) {
        moneyPhase = 0;
        return 0;
    }
    switch (moneyPhase) {
    case 0:
        if (FTBL.GetShouldRenderIcons(4)) {
            moneyPhase++;
            SHENMUE_EVENT_BOUNDARY();
        }
        break;
    case 1:
        if (!FTBL.GetShouldRenderIcons(4))
            moneyPhase++;
        break;
    case 2:
        result = 1;
        moneyPhase = 0;
        break;
    }
    return result;
}

int GameMoneyPoll(void) {
    return GameMoneyControl(1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void GameExitCallback(void *data) {
    GameWork *work = data;
    FTBL.SetScenarioCharacterKillMode(GAME_MACHINE, 1);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    CancelEventAbort(3);
    EVT_AT_CharaDisp(GAME_RYO, 0, 0);
    FTBL.SetRefBoardParamsForCharaById(GAME_RYO, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(GAME_RYO), 0, 0);
    FTBL.EV_SetCharaControllerFlags(GAME_RYO, 2, 1);
    FTBL.EV_SetCharaControllerFlags(GAME_RYO, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EVS_LoopCamera(0, 0, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.HLib_ResolveDeferredCallback(work->parent);
#endif
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "GAME", 0, 0);
    if (!(pendingAchievement | pendingPrize)) {
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.SetPlayerControlEnabled(1);
    }
    if (pendingAchievement)
        FTBL.EV_SetPlayerFlag(12, pendingAchievement, 1);
    if (pendingPrize)
        FTBL.EV_SetPlayerFlag(12, pendingPrize, 1);
    if (!pendingAchievement && !pendingPrize && g_currentMap == GAME_ARENA)
        FTBL.EV_SetPlayerFlag(12, 1233, 1);
}
#else
void GameExitCallback(void *data) {
    using enum CameraState;
    auto *work = static_cast<GameWork *>(data);
    SetScenarioCharacterKillMode(machine, 1);
    sbtLoadProgram();
    EV_EnableCharacterDisplay(ryo);
    EV_SetRefBoardParamsFor(ryo, 0);
    mtwkUpdateWithPosition(scenFindMotionwork(ryo), nullptr, 0);
    Gravity(true);
    EVS_LoopCamera(0, shen_name{}, shen_name{});
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work->task);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("GAME"), 0);
    if (!(pendingAchievement | pendingPrize)) {
        EV_NPC_NewLoadSw(1);
        SetPlayerControlEnabled(1);
    }
    if (pendingAchievement)
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, static_cast<std::int16_t>(pendingAchievement), 1);
    if (pendingPrize)
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, static_cast<std::int16_t>(pendingPrize), 1);
    if (!pendingAchievement && !pendingPrize && g_currentMap.name == arena.name)
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1233, 1);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void GameMessage(void *data) {
    const char *text = data;
    HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(GameStopMessage, 4, 11, TASK_EVNT);
    FTBL.dbgPrintEventMessage(text);
    FTBL.HLib_SetupTimedTask(task, 40);
}

void GameStopMessage(void *data) {
    FTBL.ctrlStopSubtitles();
    FTBL.HLib_DestroyCurrentTask();
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
const ScriptAreaDefinition gameScriptDefinition{.areaId = SHEN_NAME(GAME), .field04 = 0, .init = InitGame, .main = QueueGame};
} // namespace shenmue::s2
#endif
