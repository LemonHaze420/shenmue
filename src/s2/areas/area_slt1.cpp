#include "s2/areas/area_slt1.hpp"
#if !defined(SHENMUE_EVENT_NATIVE_SLT1)
#include "s2/areas/area_slot.hpp"
#include "s2/areas/slt1_tables.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/face.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/game_runtime.hpp"
#include "s2/input.hpp"
#include "s2/inventory.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/model_component.hpp"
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
#include "s2/flag.hpp"
#include "s2/area_names.hpp"
namespace shenmue::s2 {
namespace {
constexpr shen_name slot{SHEN_NAME(SLOT)}, ryo{SHEN_NAME(RYO_)}, hand{SHEN_NAME(TE_R)}, prizeHand{SHEN_NAME(TE_r)}, drum{SHEN_NAME(DRUM)}, invalid{0xffffffffU},
    eventToken{SHEN_NAME(EVNT)};
constexpr shen_name lamps[]{SHEN_NAME(LMP1), SHEN_NAME(LMP2), SHEN_NAME(LMP3)};
constexpr shen_name coinDisplays[]{SHEN_NAME(C011), SHEN_NAME(C020), SHEN_NAME(C100)};
constexpr shen_name payoutDisplays[]{SHEN_NAME(PC01), SHEN_NAME(PC10), SHEN_NAME(PC30), SHEN_NAME(PC50)};
constexpr shen_name eventButton{SHEN_NAME(BTEV)}, cancelButton{SHEN_NAME(BTCC)}, informationButton{SHEN_NAME(BTIF)};
std::int32_t cashToInsert, prizeDenomination, lightAngles[3];
std::uint32_t scoreFrame;
std::int8_t coinInsertFrame, moneyInsertFrame, leverFrame;
std::uint8_t buttonLampFrames[3];
void Main(void *);
void Score(void *);
void AuthorStart(void *);
void Betting(void *);
void Spin(void *);
void Prize(void *);
void AuthorExit(void *);
void Exit(void *);
void PayOut(void *);
void Bet(void *);
void StartButton(void *);
void SelectCoin(void *);
void SelectMoney(void *);
void PullLever(void *);
void InsertCoin(void *);
void InsertMoney(void *);
void ButtonLampPayOut(void *);
void ButtonLampBet(void *);
void ButtonLampStart(void *);
void SetupLights();
void AdvanceReels(Slt1Work *work);
std::int32_t Evaluate(Slt1Work *work);
int Symbol(int reel, int stop, int delta);
std::uint32_t Payline(std::int16_t line, int first, int second, int third, Slt1Work *work);
int Choose(Slt1Work *work);
int Explain(Slt1Work *work);
void SetupHand(Slt1Work *work);
void CoinDisplay(Slt1Work *work);
void Lamp(std::int8_t index, std::int32_t enabled);
void GrantPrize(void *);
void DebugNullsub() {
}
Slt1Work *Root(Slt1ScoreWork *work) {
    return static_cast<Slt1Work *>(HLib::GetTaskParameter(work->root));
}
void Change(HLib::TaskCallback callback) {
    HLib::SetCurrentTaskTo(callback);
}
void Camera(std::int32_t id) {
    EventSetCamera request{0, id, slot, slot, 0, {}, 0, 0};
    EVT_AT_SetCam_Callback(&request);
    camCtrlDisableFilmBars();
}
void Place(shen_name name, shen_name parent, const Vector3 &position, std::int32_t delay = 0) {
    EVT_AT_SetPos(name, parent, position, delay);
}
void Turn(shen_name name, shen_name parent, float degrees, std::int32_t delay = 0) {
    EVT_AT_SetAngY(name, parent, degrees, delay);
}
void Motion(shen_name name, std::uint32_t id, float frame = 0, float speed = 1, std::uint32_t flags = 0x40000000U, std::int32_t delay = 0) {
    EVT_AT_SetMot(name, id, frame, speed, flags, delay);
}
void Gravity(shen_name name, bool enabled) {
    const auto state = enabled ? NpcCharacterControllerState::Enabled : NpcCharacterControllerState::Disabled;
    EV_SetCharaControllerFlags(name, 2, state);
    EV_SetCharaControllerFlags(name, 3, state);
}
void Pose(shen_name name, std::int32_t *command, std::int16_t frames = 0) {
    ApplyCharacterHandPoseCommand(ctrlGetCharaByName(name), 0, reinterpret_cast<std::byte *>(command), frames);
}
void HandRotation(shen_name name, const Vector3i &angles) {
    ApplyCharacterHandRotation(ctrlGetCharaByName(name), 0, 21, &angles);
}
void TrackEye(bool enabled) {
    Vector3 position;
    if (enabled) {
        EV_GetCharaPosition(CHAR_SLOT_EYE, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        mtwkUpdateWithPosition(scenFindMotionwork(ryo), &position, 1);
    } else
        mtwkUpdateWithPosition(scenFindMotionwork(ryo), nullptr, 0);
}

void ClearWinningLamps(Slt1Work *work) {
    for (int i = 1; i <= 5; ++i)
        Lamp(i, 0);
    work->winningLines = 0;
    work->previousWager = 0;
}

void RestoreLights() {
    for (int i = 0; i < 256; ++i)
        EV_SetIndexForLightEntry(i, 1);
    switch (g_currentMap.name) {
    case SHEN_NAME(WEG0):
        EV_SetObjectFlagByIndex(7, 0);
        EV_AssignLightParams(1, 1);
        EV_lightLoad(SHEN_NAME(0000));
        for (int i = 2; i <= 6; ++i)
            AssignLightProgram(i);
        break;
    case SHEN_NAME(WES1):
        EV_SetObjectFlagByIndex(2, 0);
        EV_AssignLightParams(1, 1);
        EV_lightLoad(SHEN_NAME(0000));
        PushGlobalLightingProgram();
        break;
    case SHEN_NAME(QA22):
        EV_SetObjectFlagByIndex(1, 0);
        EV_lightLoad(SHEN_NAME(0001));
        PushGlobalLightingProgram();
        break;
    default:
        break;
    }
    SetupLightConfig();
    CheckIsArgEquZero(1);
}

int OddsEntry(const Slt1Work *work) {
    return work->entry > 38 ? work->entry - 39 : work->entry > 22 ? work->entry - 23 : work->entry - 1;
}
void InitializeMachine(Slt1Work *work) {
    cashToInsert = 0;
    coinInsertFrame = 0;
    moneyInsertFrame = 0;
    EV_DisableCharacterDisplay(work->machine);
    EV_EnableCharacterDisplay(slot);
    Vector3 position;
    Vector3i rotation;
    EV_GetCharaPosition(work->machine, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(work->machine, &rotation, EventTransformFlags::World);
    EV_AT_SetPos(slot, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(slot, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
    Place(ryo, slot, Vector3{0.31999999f, 0, 0.81999999f});
    Turn(ryo, slot, 0);
    Motion(ryo, 0xf002);
    EV_EnsureCharacterDraw(drum);
    EV_EnableCharacterDisplay(drum);
    AT_SetLocalBaseChara(drum, slot);
    EV_AT_SetPos(drum, EventTransformFlags::AllAxes, Vector3{});
    EV_AT_SetAngY(drum, EventTransformFlags::AllAxes, Vector3i{});
    for (int i = 1; i <= 5; ++i)
        Lamp(i, 0);
    for (int i = 10; i <= 12; ++i)
        Lamp(i, 0);
    for (auto name : lamps)
        EV_EnsureCharacterDraw(name);
    for (auto name : lamps)
        AT_SetLocalBaseChara(name, slot);
    constexpr float heights[]{1.72f, 1.64f, 1.5599999f};
    constexpr int angles[]{43690, 21845, 0};
    for (int i = 0; i < 3; ++i) {
        EV_AT_SetPos(lamps[i], EventTransformFlags::AllAxes, Vector3{0.30000001f, heights[i], 0.138f});
        EV_AT_SetAngY(lamps[i], EventTransformFlags::AllAxes, Vector3i{0, angles[i], 0});
    }
    for (auto name : lamps)
        EV_EnableCharacterDisplay(name);
    for (auto name : payoutDisplays)
        EV_EnsureCharacterDraw(name);
    for (auto name : payoutDisplays)
        AT_SetLocalBaseChara(name, slot);
    for (auto name : payoutDisplays)
        EV_AT_SetPos(name, EventTransformFlags::AllAxes, Vector3{});
    for (auto name : payoutDisplays)
        EV_AT_SetAngY(name, EventTransformFlags::AllAxes, Vector3i{});
    for (auto name : payoutDisplays)
        EV_DisableCharacterDisplay(name);
    for (auto name : coinDisplays)
        EV_EnsureCharacterDraw(name);
    for (auto name : coinDisplays)
        AT_SetLocalBaseChara(name, slot);
    for (auto name : coinDisplays)
        EV_AT_SetPos(name, EventTransformFlags::AllAxes, Vector3{0.28099999f, 0.597f, 0.26899999f});
    for (auto name : coinDisplays)
        EV_AT_SetAngY(name, EventTransformFlags::AllAxes, Vector3i{});
    for (auto name : coinDisplays)
        EV_DisableCharacterDisplay(name);
    SetLowQualityHands(ctrlGetCharaByName(ryo));
    SetLowQualityHands(ctrlGetCharaByName(hand));
    SetLowQualityHands(ctrlGetCharaByName(prizeHand));
    SetHighModelXYZ(ctrlGetCharaByName(ryo), 1, 0, 0);
    SetHighModelXYZ(ctrlGetCharaByName(ryo), 1, 1, 0);
    SetHighModelXYZ(ctrlGetCharaByName(hand), 1, 0, 0);
    SetHighModelXYZ(ctrlGetCharaByName(prizeHand), 1, 0, 0);
    AT_SetLocalBaseChara(hand, slot);
    AT_SetLocalBaseChara(prizeHand, slot);
    EV_DisableCharacterDisplay(prizeHand);
    EV_AT_SetPos(CHAR_SLOT_EYE, EventTransformFlags::AllAxes, Vector3{0.30000001f, 1.25f, 0.25f});
    TrackEye(true);
    DateTime time;
    shenGetCurrentDateTime(time);
    if (static_cast<std::uint32_t>(time.hour - 5) <= 4 && !EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 2061) &&
        sltOdds[22 * EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 35) + 48 + OddsEntry(work)] == 99) {
        constexpr int angles[]{41692, 59560, 29780};
        for (int i = 0; i < 3; ++i) {
            Vector3i rotation{angles[i], 0, 0};
            EV_scenApplyPosOrRotToPartOf(drum, 153 + i, nullptr, &rotation, EventCharacterPartTransformMode::Absolute);
        }
        work->forceJackpot = 1;
    }
    work->authorState = 1;
}

void ButtonLamp(int index) {
    auto &frame = buttonLampFrames[index];
    if (!frame)
        Lamp(10 + index, 1);
    if (++frame > 4) {
        Lamp(10 + index, 0);
        HLib::DestroyCurrentTask();
        frame = 0;
    }
}

void BeginInsert(bool money) {
    Pose(hand, handInsert, 4);
    Queue_EVT_AT_CtrlHandUp_1(hand, 0, reinterpret_cast<std::byte *>(handRelax), 4, 4);
    if (money)
        moneyInsertFrame = 1;
    else
        coinInsertFrame = 1;
    Change(money ? InsertMoney : InsertCoin);
}
void ShiftLeft(Slt1Work *work) {
    if (work->selection) {
        work->slideLeft = 1;
        --work->selection;
    }
    if (work->selection == 2)
        Pose(hand, handButton, 8);
    work->handDelay = 8;
}
void ShiftRight(Slt1Work *work) {
    if (work->selection == 4) {
        if (work->wager) {
            work->selection = 5;
            work->state = 1;
            Change(Main);
        }
    } else {
        work->slideRight = 1;
        ++work->selection;
    }
    if (work->selection == 3)
        Pose(hand, handRelax, 8);
    work->handDelay = 8;
}

void InsertHand(std::int8_t frame) {
    Vector3i rotation;
    GetCharacterHandRotation(ctrlGetCharaByName(hand), 0, &rotation);
    rotation.y += static_cast<int>((insertTurn[frame - 1] * 8192.0f) / 45.0f);
    HandRotation(hand, rotation);
}

void Point(shen_name name, shen_name target, int delay, std::uint32_t flags) {
    EVT_AT_SetPoint(name, target, 5, 1, 0, delay, 0, flags);
}

#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1) && defined(SHENMUE_SLT1_MAIN)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static int slt1LightAngle1, slt1LightAngle2, slt1LightAngle3;
#endif
unsigned int slt1ScoreFrame = 0;
#endif

#if !defined(SHENMUE_EVENT_NATIVE_SLT1) || defined(SHENMUE_SLT1_MAIN)

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void __attribute__((section(".text.entry"))) Slt1Queue(const Slt1EnqueueParams *parameters) {
    HLibTask *task;
    Slt1Work *work;
    FTBL.DebugLogToFileRemoved("_-_-_-_-_-_-_-_-_ SLOT START _-_-_-_-_-_-_-_\n");
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    task = FTBL.HLib_EnqueueTaskWithParameter(Slt1Main, 5, 11, 100, SHEN_NAME4('S', 'L', 'T', '1'));
#else
    task = FTBL.HLib_EnqueueTaskWithParameter(Slt1Main, 5, 11, 112, SHEN_NAME4('S', 'L', 'T', '1'));
#endif
    work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->machine = parameters->machine;
    work->entry = parameters->entry;
    work->state = 0;
    work->credits = 0;
    work->wager = 0;
    work->previousWager = 0;
    work->payout = 0;
    work->denomination = slt1Bet[work->entry - 1];
    work->stoppedReels = 0;
    work->celebration = 0;
    work->coins = 0;
    work->bounce[0] = 0;
    work->bounce[1] = 0;
    work->bounce[2] = 0;
    work->winningLines = 0;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->insertCoins = 0;
    work->handActive = 0;
    work->forceJackpot = 0;
    work->statusTimer = 0;
    work->handDelay = 0;
    work->credits = FTBL.GetPlayerStat(8);
    FTBL.SetMGOTOSIDAMA(6, 1);
#endif
    FTBL.SetPlayerControlEnabled(0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('S', 'E', 'Y', 'E'));
    FTBL.AT_SetLocalBaseChara(SHEN_NAME4('S', 'E', 'Y', 'E'), SLT1_SLOT);
#endif
    FTBL.EV_SetNewSceneIndex();
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_MenCtrl(8, 0, 0, 0, 0, 255, 0, 0, 0, 0);
    EVT_AT_MenCtrl(16, 255, 0, 0, 0, 0, 0, 0, 0, 8);
#else
    EVT_AT_MenCtrl(16, 255, 0, 0, 0, 0, 0, 0, 0, 10);
#endif
    FTBL.HLib_SetupTaskDelay(-1);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 3, 0);
    } while (0);
    FTBL.EV_SetCharacterAlphaEnabled(SHEN_NAME4('R', 'Y', 'O', '_'), 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "SLT1", 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_FreeAuthorPak(1, "0112");
#endif
    FTBL.EV_LoadCutsceneFromCurrentScene("01120000");
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.EV_GetPlayerFlag(11, 1014))
        FTBL.EV_EventSetUpHelpIcon_0(148, 0);
    else
        FTBL.EV_EventSetUpHelpIcon_0(28, 0);
#endif
    EventDebugRegister(3, Slt1Exit, work, 2000000000);
    EventDebugCheck(3, 4);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1Main(void *data) {
    Slt1Work *work = data;
    int delay = 0;
    switch (work->state) {
    case 0: {
        HLibTask *task;
        Slt1ScoreWork *score;
        FTBL.HLib_SetCurrentTaskTo(Slt1AuthorStart);
        task = FTBL.HLib_EnqueueTaskWithParameter(Slt1Score, 5, 11, 12, SHEN_NAME4('S', 'L', 'T', '2'));
        score = FTBL.HLib_GetTaskParameter(task);
        score->task = task;
        work->score = task;
        score->root = work->task;
        score->credits = 0;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->selection = 1;
#endif
        work->authorState = 0;
        delay = 8;
        break;
    }
    case 1:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.HLib_SetCurrentTaskTo(Slt1SetupHand);
        work->state = 2;
        break;
    case 2:
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('T', 'E', '_', 'R'));
#else
        Slt1SetupHand(work);
#endif
        FTBL.HLib_SetCurrentTaskTo(Slt1Betting);
        break;
    case 3:
        FTBL.HLib_SetCurrentTaskTo(Slt1Spin);
        break;
    case 4:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.HLib_SetCurrentTaskTo(Slt1AuthorExit);
        break;
    case 5:
#endif
        FTBL.HLib_SetCurrentTaskTo(Slt1Exit);
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_SLT1.c", 161);
#else
        FTBL.EventAssertNullsub("./src/et_SLT1.c", 182);
#endif
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
#else
// @verified - p
void Main(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    switch (work->state) {
    case 0: {
        Change(AuthorStart);
        auto *task = HLib::EnqueueTaskWithParameter(Score, 5, 0x0b, sizeof(Slt1ScoreWork), SHEN_NAME(SLT2));
        auto *score = static_cast<Slt1ScoreWork *>(HLib::GetTaskParameter(task));
        score->task = task;
        score->root = work->task;
        score->credits = 0;
        work->score = task;
        work->selection = 1;
        work->authorState = 0;
        HLib::SetupTaskDelay(8);
        break;
    }
    case 1:
        SetupHand(work);
        Change(Betting);
        break;
    case 3:
        Change(Spin);
        break;
    case 4:
        Change(AuthorExit);
        break;
    case 5:
        Change(Exit);
        break;
    default:
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1Score(void *data) {
    Slt1ScoreWork *score = data;
    Vector3 step = {-0.02f, 0.0f, 0.0f};
    Vector3 creditPosition = {0.276f, 1.001f, 0.281f};
    Vector3 payoutPosition = {0.466f, 1.001f, 0.281f};
    Vector3 wagerPosition = {0.366f, 1.001f, 0.281f};
    Vector3i rotation;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Slt1Work *work = FTBL.HLib_GetTaskParameter(score->root);
#else
    register HLibTask *root __asm__("r4") = score->root;
    Slt1Work *work = FTBL.HLib_GetTaskParameter(root);
#endif
    int i;
    ++slt1ScoreFrame;
    if (work->celebration)
        ++work->celebration;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (work->handActive) {
        FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'E', 'V'));
        FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'C', 'C'));
        if (!FTBL.EV_GetPlayerFlag(11, 1014))
            FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'I', 'F'));
    }
#endif
    if (work->celebration) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if ((unsigned char)work->celebration < 150) {
#else
        if (work->celebration == 2) {
            Slt1SetupLights();
            slt1LightAngle1 = 0;
            slt1LightAngle2 = 21845;
            slt1LightAngle3 = 43690;
            switch (g_currentMap) {
            case WES1:
                FTBL.SetObjectFlagByIndex(2, 1);
                FTBL.SetDefaultVSByIndex(0);
                FTBL.SetDefaultVSByIndex(2);
                break;
            case WEG0:
                FTBL.SetObjectFlagByIndex(7, 1);
                FTBL.SetDefaultVSByIndex(4);
                FTBL.SetDefaultVSByIndex(5);
                break;
            case QA22:
                FTBL.SetObjectFlagByIndex(1, 1);
                FTBL.SetDefaultVSByIndex(0);
                FTBL.SetDefaultVSByIndex(1);
                break;
            }
        }
        if ((unsigned int)work->celebration < 150) {
            Vector3 direction, position;
            do {
                int *angle = &slt1LightAngle1;
                int value = *angle;
                value -= 1820;
                *angle = value;
                angle = &slt1LightAngle2;
                value = *angle;
                value -= 1820;
                *angle = value;
                angle = &slt1LightAngle3;
                value = *angle;
                value -= 1820;
                *angle = value;
            } while (0);
            FTBL.GetCharaPosition(SHEN_NAME4('L', 'M', 'P', '1'), -1, &position, 0x40000000);
            FTBL.SetLightRuntimePosition(1, &position);
            FTBL.SetLightRuntimePosition(2, &position);
            FTBL.SetLightRuntimePosition(3, &position);
            FTBL.SetLightRuntimePosition(4, &position);
            FTBL.SetLightRuntimePosition(5, &position);
            FTBL.SetLightRuntimePosition(6, &position);
            direction.y = 0.0f;
            direction.x = FTBL.CalculateFixedCosine(slt1LightAngle1);
            direction.z = FTBL.CalculateFixedSine(slt1LightAngle1);
            ((void (*)(unsigned int, const Vector3 *))FTBL.SetLightSunDirection)(1, &direction);
            ((void (*)(unsigned int, const Vector3 *))FTBL.SetLightSunDirection)(4, &direction);
            direction.x = FTBL.CalculateFixedCosine(slt1LightAngle2);
            direction.z = FTBL.CalculateFixedSine(slt1LightAngle2);
            ((void (*)(unsigned int, const Vector3 *))FTBL.SetLightSunDirection)(2, &direction);
            ((void (*)(unsigned int, const Vector3 *))FTBL.SetLightSunDirection)(5, &direction);
            direction.x = FTBL.CalculateFixedCosine(slt1LightAngle3);
            direction.z = FTBL.CalculateFixedSine(slt1LightAngle3);
            ((void (*)(unsigned int, const Vector3 *))FTBL.SetLightSunDirection)(3, &direction);
            ((void (*)(unsigned int, const Vector3 *))FTBL.SetLightSunDirection)(6, &direction);
#endif
            FTBL.GetScenarioCharacterEulerAngles(SHEN_NAME4('L', 'M', 'P', '1'), &rotation, 0);
            rotation.y += 5461;
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'M', 'P', '1'), 0x38000000, &rotation, 0);
            FTBL.GetScenarioCharacterEulerAngles(SHEN_NAME4('L', 'M', 'P', '2'), &rotation, 0);
            rotation.y += 5461;
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'M', 'P', '2'), 0x38000000, &rotation, 0);
            FTBL.GetScenarioCharacterEulerAngles(SHEN_NAME4('L', 'M', 'P', '3'), &rotation, 0);
            rotation.y += 5461;
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'M', 'P', '3'), 0x38000000, &rotation, 0);
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (work->celebration == 150)
            work->celebration = 200;
#else
        if (work->celebration == 150) {
            work->celebration = 1000;
            if (FTBL.EV_GetPlayerFlag(11, 1014)) {
                for (i = 0; i < 256; ++i)
                    FTBL.SetLightEntryIndex(i, 1);
                FTBL.SetObjectFlagByIndex(7, 0);
                FTBL.AssignLightParams(1, 1);
                FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
                FTBL.AssignLightProgram(2);
                FTBL.AssignLightProgram(3);
                FTBL.AssignLightProgram(4);
                FTBL.AssignLightProgram(5);
                FTBL.AssignLightProgram(6);
                FTBL.SetupLightConfig();
                FTBL.CheckIsArgEquZero(1, 1);
            }
        }
#endif
    }
    if ((work->winningLines & 1)) {
        if (slt1ScoreFrame % 10 == 0)
            Slt1Lamp(1, 0);
        if (slt1ScoreFrame % 10 == 4)
            Slt1Lamp(1, 1);
    }
    if ((work->winningLines & 2) && work->previousWager / work->denomination > 1) {
        if (slt1ScoreFrame % 10 == 0)
            Slt1Lamp(2, 0);
        if (slt1ScoreFrame % 10 == 4)
            Slt1Lamp(2, 1);
    }
    if ((work->winningLines & 4) && work->previousWager / work->denomination > 2) {
        if (slt1ScoreFrame % 10 == 0)
            Slt1Lamp(3, 0);
        if (slt1ScoreFrame % 10 == 4)
            Slt1Lamp(3, 1);
    }
    if ((work->winningLines & 8) && work->previousWager / work->denomination > 3) {
        if (slt1ScoreFrame % 10 == 0)
            Slt1Lamp(4, 0);
        if (slt1ScoreFrame % 10 == 4)
            Slt1Lamp(4, 1);
    }
    if ((work->winningLines & 16) && work->previousWager / work->denomination > 4) {
        if (slt1ScoreFrame % 10 == 0)
            Slt1Lamp(5, 0);
        if (slt1ScoreFrame % 10 == 4)
            Slt1Lamp(5, 1);
    }
    {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        float bounce[11] = {0, 10, -8, -7, 4, 1, 0, 0, 0, 0, 0};
#else
        float bounceA[11] = {0, 16, 20, 12, 6, 0, -4, -5, -3, -1, 0};
        float bounceB[11] = {0, 16, 20, 16, 12, 8, 4, 2, 1, 1, 0};
        float bounceC[11] = {0, 20, 16, 8, 2, 0, 0, 0, 0, 0, 0};
        float *bounce[3] = {bounceA, bounceB, bounceC};
#endif
        rotation.y = 0;
        rotation.z = 0;
        if (work->bounce[0]) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            rotation.x = work->angles[0] - (unsigned short)((bounce[10 - work->bounce[0]] * 8192.0f) / 45.0f);
#else
            rotation.x = work->angles[0] + (unsigned short)((bounce[FTBL.shenGetRandomInt32(3)][10 - work->bounce[0]] * 8192.0f) / 45.0f);
#endif
            FTBL.scenApplyPosOrRotToChildId(DRUM, 153, 0, &rotation, 0);
            --work->bounce[0];
        }
        if (work->bounce[1]) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            rotation.x = work->angles[1] - (unsigned short)((bounce[10 - work->bounce[1]] * 8192.0f) / 45.0f);
#else
            rotation.x = work->angles[1] + (unsigned short)((bounce[FTBL.shenGetRandomInt32(3)][10 - work->bounce[1]] * 8192.0f) / 45.0f);
#endif
            FTBL.scenApplyPosOrRotToChildId(DRUM, 154, 0, &rotation, 0);
            --work->bounce[1];
        }
        if (work->bounce[2]) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            rotation.x = work->angles[2] - (unsigned short)((bounce[10 - work->bounce[2]] * 8192.0f) / 45.0f);
#else
            rotation.x = work->angles[2] + (unsigned short)((bounce[FTBL.shenGetRandomInt32(3)][10 - work->bounce[2]] * 8192.0f) / 45.0f);
#endif
            FTBL.scenApplyPosOrRotToChildId(DRUM, 155, 0, &rotation, 0);
            --work->bounce[2];
        }
    }
    if (work->credits >= score->credits + 10000)
        score->credits += 4000;
    if (work->credits <= score->credits - 10000)
        score->credits -= 4000;
    if (work->credits >= score->credits + 1000)
        score->credits += 400;
    if (work->credits <= score->credits - 1000)
        score->credits -= 400;
    if (work->credits >= score->credits + 200)
        score->credits += 40;
    if (work->credits <= score->credits - 200)
        score->credits -= 40;
    if (work->credits >= score->credits + 4)
        score->credits += 3;
    if (work->credits > score->credits)
        ++score->credits;
    if (work->credits <= score->credits - 4)
        score->credits -= 3;
    if (work->credits < score->credits)
        --score->credits;
    FTBL.scenCopyCharaToGame(SLOT);
    FTBL.SetPosRotForGame(SLOT, 256, &step, 999999999, 0);
    FTBL.UpdateGameNodeFlags(SLOT, score->credits, &creditPosition, 1.0f, 0);
    FTBL.SetPosRotForGame(SLOT, 256, &step, 99999, 0);
    FTBL.UpdateGameNodeFlags(SLOT, work->payout, &payoutPosition, 1.0f, 0);
    FTBL.SetPosRotForGame(SLOT, 292, &step, 999, 0);
    FTBL.UpdateGameNodeFlags(SLOT, work->wager, &wagerPosition, 1.0f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EventDebugPrintf(2, 25, "Credit_sub   [%d]", work->coins);
#endif
}
#else
// @verified - p
void Score(void *data) {
    auto *score = static_cast<Slt1ScoreWork *>(data);
    auto *work = Root(score);
    ++scoreFrame;
    if (work->celebration)
        ++work->celebration;
    if (work->handActive) {
        GetBattleDataConfig(0, eventButton);
        GetBattleDataConfig(0, cancelButton);
        if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014))
            GetBattleDataConfig(0, informationButton);
    }
    if (work->celebration) {
        if (work->celebration == 2) {
            SetupLights();
            lightAngles[0] = 0;
            lightAngles[1] = 21845;
            lightAngles[2] = 43690;
            switch (g_currentMap.name) {
            case SHEN_NAME(WEG0):
                EV_SetObjectFlagByIndex(7, 1);
                SetDefaultVSByIndex(4);
                SetDefaultVSByIndex(5);
                break;
            case SHEN_NAME(WES1):
                EV_SetObjectFlagByIndex(2, 1);
                SetDefaultVSByIndex(0);
                SetDefaultVSByIndex(2);
                break;
            case SHEN_NAME(QA22):
                EV_SetObjectFlagByIndex(1, 1);
                SetDefaultVSByIndex(0);
                SetDefaultVSByIndex(1);
                break;
            default:
                break;
            }
        }
        if (static_cast<std::uint32_t>(work->celebration) < 150) {
            for (auto &angle : lightAngles)
                angle -= 1820;
            Vector3 position;
            EV_GetCharaPosition(lamps[0], CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
            for (int i = 1; i <= 6; ++i)
                SetLightRuntimePosition(i, position);
            for (int i = 0; i < 3; ++i) {
                const Vector3 direction{cos_fixed16(static_cast<std::uint16_t>(lightAngles[i])), 0, sin_fixed16(static_cast<std::int16_t>(lightAngles[i]))};
                SetLightSunDirection(i + 1, direction);
                SetLightSunDirection(i + 4, direction);
            }
            for (auto name : lamps) {
                Vector3i rotation;
                GetScenarioCharacterEulerAngles(name, &rotation, EventTransformFlags::Local);
                rotation.y += 5461;
                EV_AT_SetAngY(name, EventTransformFlags::AllAxes, rotation);
            }
        }
        if (work->celebration == 150) {
            work->celebration = 1000;
            if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014)) {
                for (int i = 0; i < 256; ++i)
                    EV_SetIndexForLightEntry(i, 1);
                EV_SetObjectFlagByIndex(7, 0);
                EV_AssignLightParams(1, 1);
                EV_lightLoad(SHEN_NAME(0000));
                for (int i = 2; i <= 6; ++i)
                    AssignLightProgram(i);
                SetupLightConfig();
                CheckIsArgEquZero(1);
            }
        }
    }
    for (int i = 0; i < 5; ++i)
        if ((work->winningLines & (1U << i)) && (i == 0 || work->previousWager / work->denomination >= i + 1)) {
            if (scoreFrame % 10 == 0)
                Lamp(i + 1, 0);
            if (scoreFrame % 10 == 4)
                Lamp(i + 1, 1);
        }
    const float *bounce[]{reelBounceA, reelBounceB, reelBounceC};
    for (int i = 0; i < 3; ++i)
        if (work->bounce[i]) {
            const std::int32_t recoil = static_cast<std::int32_t>((bounce[shenGetRandomInt32(3)][10 - work->bounce[i]] * 8192.0f) / 45.0f);
            Vector3i rotation{work->angles[i] + static_cast<std::uint16_t>(recoil), 0, 0};
            EV_scenApplyPosOrRotToPartOf(drum, 153 + i, nullptr, &rotation, EventCharacterPartTransformMode::Absolute);
            --work->bounce[i];
        }
    constexpr int thresholds[]{10000, 1000, 200, 4};
    constexpr int increments[]{4000, 400, 40, 3};
    for (int i = 0; i < 3; ++i) {
        if (work->credits >= score->credits + thresholds[i])
            score->credits += increments[i];
        if (work->credits <= score->credits - thresholds[i])
            score->credits -= increments[i];
    }
    if (work->credits >= score->credits + 4)
        score->credits += 3;
    if (work->credits > score->credits)
        ++score->credits;
    if (work->credits <= score->credits - 4)
        score->credits -= 3;
    if (work->credits < score->credits)
        --score->credits;
    const Vector3 step{-0.02f, 0, 0}, creditPosition{0.27599999f, 1.001f, 0.28099999f}, payoutPosition{0.46599999f, 1.001f, 0.28099999f},
        wagerPosition{0.366f, 1.001f, 0.28099999f};
    scenCopyCharaToGame(slot);
    SetPosRotForGame(slot, 256, &step, 999999999, 0);
    UpdateGameNodeFlags(slot, score->credits, &creditPosition, 1, nullptr);
    SetPosRotForGame(slot, 256, &step, 99999, 0);
    UpdateGameNodeFlags(slot, work->payout, &payoutPosition, 1, nullptr);
    SetPosRotForGame(slot, 292, &step, 999, 0);
    UpdateGameNodeFlags(slot, work->wager, &wagerPosition, 1, nullptr);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Slt1SetupLights(void) {
    float blue[4] = {1, 1, 0, 0};
    float red[4] = {1, 0, 1, 0};
    float green[4] = {1, 0, 0, 1};
    float falloff[4] = {1, 1, 1, 1};
    short index = 0;
    do {
        FTBL.SetLightEntryIndex(index, 0);
        ++index;
    } while (index < 256);

    FTBL.ResetLightEntry(1);
    FTBL.ResetLightEntry(2);
    FTBL.ResetLightEntry(3);
    FTBL.ResetLightEntry(4);
    FTBL.ResetLightEntry(5);
    FTBL.ResetLightEntry(6);
    FTBL.SetLightFlagForIndex(1, 4);
    FTBL.SetLightFlagForIndex(2, 4);
    FTBL.SetLightFlagForIndex(3, 4);
    FTBL.SetLightFlagForIndex(4, 4);
    FTBL.SetLightFlagForIndex(5, 4);
    FTBL.SetLightFlagForIndex(6, 4);
    FTBL.SetLightRuntimeColour(1, red);
    FTBL.SetLightRuntimeColour(2, green);
    FTBL.SetLightRuntimeColour(3, blue);
    FTBL.SetLightRuntimeColour(4, red);
    FTBL.SetLightRuntimeColour(5, green);
    FTBL.SetLightRuntimeColour(6, blue);
    FTBL.SetLightSceneIntensity(1, 8.0f);
    FTBL.SetLightSceneIntensity(2, 8.0f);
    FTBL.SetLightSceneIntensity(3, 8.0f);
    FTBL.SetLightSceneIntensity(4, 8.0f);
    FTBL.SetLightSceneIntensity(5, 8.0f);
    FTBL.SetLightSceneIntensity(6, 8.0f);
    FTBL.SetLightRange(1, 8.0f);
    FTBL.SetLightRange(2, 8.0f);
    FTBL.SetLightRange(3, 0.8f);
    FTBL.SetLightRange(4, 0.8f);
    FTBL.SetLightRange(5, 0.8f);
    FTBL.SetLightRange(6, 8.0f);
    FTBL.SetLightConeAngle(4, 10922);
    FTBL.SetLightConeAngle(5, 10922);
    FTBL.SetLightConeAngle(6, 10922);
    FTBL.SetLightFalloff(1, falloff);
    FTBL.SetLightFalloff(2, falloff);
    FTBL.SetLightFalloff(3, falloff);
    FTBL.SetLightFalloff(4, falloff + 2);
    FTBL.SetLightFalloff(5, falloff + 2);
    FTBL.SetLightFalloff(6, falloff + 2);
    FTBL.SetLightEntryIndex(1, 1);
    FTBL.SetLightEntryIndex(2, 1);
    FTBL.SetLightEntryIndex(3, 1);
    FTBL.SetLightEntryIndex(4, 1);
    FTBL.SetLightEntryIndex(5, 1);
    FTBL.SetLightEntryIndex(6, 1);
}
#endif
#else
void SetupLights() {
    for (int i = 0; i < 256; ++i)
        EV_SetIndexForLightEntry(i, 0);
    for (int i = 1; i <= 6; ++i)
        ResetLightRuntimeEntry(i);
    for (int i = 1; i <= 6; ++i)
        EV_SetLightFlagForIndex(i, 4);
    const Vector4 *colours[]{&redLight, &greenLight, &blueLight};
    for (int i = 1; i <= 6; ++i)
        SetLightRuntimeColour(i, *colours[(i - 1) % 3]);
    for (int i = 1; i <= 6; ++i)
        SetLightSceneIntensity(i, 8);
    constexpr float ranges[]{8, 8, 0.8f, 0.8f, 0.8f, 8};
    for (int i = 1; i <= 6; ++i)
        SetLightRange(i, ranges[i - 1]);
    for (int i = 4; i <= 6; ++i)
        SetLightConeAngle(i, 10922);
    const float falloff[]{1, 1};
    for (int i = 1; i <= 6; ++i)
        SetLightFalloff(i, falloff);
    for (int i = 1; i <= 6; ++i)
        EV_SetIndexForLightEntry(i, 1);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1Spin(void *data) {
    Slt1Work *work = data;
    Vector3i rotation;
    int outcome = 0, delay = 0;
    float random;
    short first, second, third, odds, flag;
    int entry, index;
    switch (work->drumState) {
    case 0:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_SetPlayerFlag(12, 2061, 1);
        FTBL.SetLoadingBusy();
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('T', 'E', '_', 'R'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('R', 'Y', 'O', '_'));
#endif
        FTBL.EVS_LoopCamera(3020, SLT1_SLOT, SLT1_SLOT);
        EVT_AT_SetSound(0x13e, 0);
        random = FTBL.GetRandomNumberInRange(100.0f);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        odds = slt1Odds[work->entry - 1];
#else
        if (work->entry < 23)
            entry = work->entry - 1;
        else if (work->entry < 39)
            entry = work->entry - 23;
        else
            entry = work->entry - 39;
        flag = FTBL.EV_GetPlayerFlag(15, 35);
        odds = slt1Odds[flag][entry];
        if (odds == 99)
            odds = 3;
#endif
        for (;;) {
            random -= slt1Weights[odds][outcome];
            if (!(random > 0.0f))
                break;
            ++outcome;
        }
        random = FTBL.GetRandomNumberInRange(66.0f);
        first = random;
        random = FTBL.GetRandomNumberInRange(66.0f);
        second = random;
        random = FTBL.GetRandomNumberInRange(66.0f);
        third = random;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->stops[0] = slt1Stops[outcome][0][first];
        work->stops[1] = slt1Stops[outcome][1][second];
        work->stops[2] = slt1Stops[outcome][2][third];
#else
        if (!work->forceJackpot) {
            work->stops[0] = slt1Stops[outcome][0][first];
            work->stops[1] = slt1Stops[outcome][1][second];
            work->stops[2] = slt1Stops[outcome][2][third];
        } else {
            work->stops[0] = 0;
            work->stops[1] = 0;
            work->stops[2] = 0;
            FTBL.DebugLogToFileRemoved("MorningService777!!");
            work->forceJackpot = 0;
        }
#endif
        for (index = 0; index < 3; ++index) {
            work->reelTimers[index] = (index + 2) * 30;
            work->speeds[index] = 2978;
        }
        work->drumState = 1;
        break;
    case 1:
        Slt1AdvanceReels(work);
        rotation.y = 0;
        rotation.z = 0;
        rotation.x = work->angles[0];
        FTBL.scenApplyPosOrRotToChildId(SHEN_NAME4('D', 'R', 'U', 'M'), 153, 0, &rotation, 0);
        rotation.x = work->angles[1];
        FTBL.scenApplyPosOrRotToChildId(SHEN_NAME4('D', 'R', 'U', 'M'), 154, 0, &rotation, 0);
        rotation.x = work->angles[2];
        FTBL.scenApplyPosOrRotToChildId(SHEN_NAME4('D', 'R', 'U', 'M'), 155, 0, &rotation, 0);
        if (!work->speeds[2]) {
            work->drumState = 2;
            FTBL.HLib_SetupTaskDelay(10);
        }
        break;
    case 2:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.FinishLoading();
#endif
        delay = Slt1Evaluate(work);
        work->drumState = 3;
        break;
    case 3:
        work->wager = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if ((unsigned char)work->celebration >= 200) {
#else
        if ((unsigned int)work->celebration >= 1000 && !FTBL.EV_GetPlayerFlag(11, 1014)) {
#endif
            FTBL.DebugLogToFileRemoved("Jump To KHIN PA/n");
            FTBL.HLib_SetCurrentTaskTo(Slt1Prize);
            work->prizeState = 0;
            work->celebration = 0;
        } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_AT_SetCam(3010, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
            if (work->credits < work->denomination) {
#else
            if (work->credits + work->coins < work->denomination) {
#endif
                FTBL.HLib_SetCurrentTaskTo(Slt1AuthorStart);
                work->authorState = 2;
            } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                work->state = 2;
#else
                work->state = 1;
                work->selection = 1;
#endif
                FTBL.HLib_SetCurrentTaskTo(Slt1Main);
            }
        }
        break;
    case 4:
        FTBL.HLib_SetCurrentTaskTo(Slt1Main);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->state = 2;
#else
        work->state = 1;
        work->selection = 1;
#endif
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
#else
// @verified - p
void Spin(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    switch (work->drumState) {
    case 0: {
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 2061, 1);
        SlotInitializationNullsub();
        EV_DisableCharacterDisplay(hand);
        EV_DisableCharacterDisplay(ryo);
        EVS_LoopCamera(3020, slot, slot);
        camCtrlDisableFilmBars();
        Loop3DSoundEffect(0x13e);
        float random = GetRandomNumberInRange(100);
        auto oddsIndex = sltOdds[22 * EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 35) + 48 + OddsEntry(work)];
        if (oddsIndex == 99)
            oddsIndex = 3;
        const auto *odds = &sltOdds[6 * oddsIndex];
        int outcome = 0;
        random -= odds[0];
        while (random > 0)
            random -= odds[++outcome];
        const int indices[]{
            static_cast<int>(GetRandomNumberInRange(66)), static_cast<int>(GetRandomNumberInRange(66)), static_cast<int>(GetRandomNumberInRange(66))};
        if (work->forceJackpot) {
            work->stops[0] = 0;
            work->stops[1] = 0;
            work->stops[2] = 0;
            work->forceJackpot = 0;
        } else
            for (int i = 0; i < 3; ++i)
                work->stops[i] = sltStops[198 * outcome + 66 * i + indices[i]];
        for (int i = 0; i < 3; ++i) {
            work->reelTimers[i] = 60 + 30 * i;
            work->speeds[i] = 2978;
        }
        work->drumState = 1;
        break;
    }
    case 1:
        AdvanceReels(work);
        for (int i = 0; i < 3; ++i) {
            Vector3i rotation{work->angles[i], 0, 0};
            EV_scenApplyPosOrRotToPartOf(drum, 153 + i, nullptr, &rotation, EventCharacterPartTransformMode::Absolute);
        }
        if (!work->speeds[2]) {
            work->drumState = 2;
            HLib::SetupTaskDelay(10);
        }
        break;
    case 2: {
        FinishLoading();
        const int delay = Evaluate(work);
        work->drumState = 3;
        if (delay)
            HLib::SetupTaskDelay(delay);
        break;
    }
    case 3:
        work->wager = 0;
        if (static_cast<std::uint32_t>(work->celebration) < 1000 || EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014)) {
            if (work->credits + work->coins >= work->denomination) {
                work->state = 1;
                work->selection = 1;
                Change(Main);
            } else {
                Change(AuthorStart);
                work->authorState = 2;
            }
        } else {
            Change(Prize);
            work->prizeState = 0;
            work->celebration = 0;
        }
        break;
    case 4:
        Change(Main);
        work->state = 1;
        work->selection = 1;
        break;
    default:
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1AdvanceReels(Slt1Work *work) {
    int index;
    for (index = (signed char)work->stoppedReels; index < 3; ++index) {
        --work->reelTimers[index];
        work->angles[index] += work->speeds[index];
        if (work->angles[index] >= 65516)
            work->angles[index] = 0;
        if (work->reelTimers[index] < 0) {
            int target = work->stops[index] ? (22 - work->stops[index]) * 2978 : 0;
            if (work->angles[index] == target) {
                work->bounce[index] = 10;
                if (index == 2) {
                    EVT_AT_SetSound(0x13f, 0);
                    work->stoppedReels = 0;
                } else {
                    ++work->stoppedReels;
                }
                EVT_AT_SetSound(0x140, 0);
                work->speeds[index] = 0;
            }
        }
    }
}
#else
// @verified - p
void AdvanceReels(Slt1Work *work) {
    for (int i = static_cast<std::int8_t>(work->stoppedReels); i < 3; ++i) {
        work->reelTimers[i] = static_cast<std::int8_t>(work->reelTimers[i] - 1);
        const int angle = work->angles[i] + work->speeds[i];
        work->angles[i] = angle < 65516 ? angle : 0;
        if (work->reelTimers[i] < 0 && work->angles[i] == (work->stops[i] ? 2978 * (22 - work->stops[i]) : 0)) {
            work->bounce[i] = 10;
            if (i == 2) {
                Loop3DSoundEffect(0x13f);
                work->stoppedReels = 0;
            } else
                ++work->stoppedReels;
            Loop3DSoundEffect(0x140);
            work->speeds[i] = 0;
        }
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
int Slt1Evaluate(Slt1Work *work) {
    int delay = 0;
    short line;
    int first, second, third;
    for (line = 0; line < work->wager / work->denomination + 1; ++line) {
        switch (line) {
        case 0:
            work->payout = 0;
            work->celebration = 0;
            break;
        case 1:
            first = Slt1Symbol(1, 0, work->stops[0]);
            second = Slt1Symbol(1, 1, work->stops[1]);
            third = Slt1Symbol(1, 2, work->stops[2]);
            work->payout += Slt1Payline(line, first, second, third, work);
            break;
        case 2:
            first = Slt1Symbol(0, 0, work->stops[0]);
            second = Slt1Symbol(0, 1, work->stops[1]);
            third = Slt1Symbol(0, 2, work->stops[2]);
            work->payout += Slt1Payline(line, first, second, third, work);
            break;
        case 3:
            first = Slt1Symbol(2, 0, work->stops[0]);
            second = Slt1Symbol(2, 1, work->stops[1]);
            third = Slt1Symbol(2, 2, work->stops[2]);
            work->payout += Slt1Payline(line, first, second, third, work);
            break;
        case 4:
            first = Slt1Symbol(0, 0, work->stops[0]);
            second = Slt1Symbol(1, 1, work->stops[1]);
            third = Slt1Symbol(2, 2, work->stops[2]);
            work->payout += Slt1Payline(line, first, second, third, work);
            break;
        case 5:
            first = Slt1Symbol(2, 0, work->stops[0]);
            second = Slt1Symbol(1, 1, work->stops[1]);
            third = Slt1Symbol(0, 2, work->stops[2]);
            work->payout += Slt1Payline(line, first, second, third, work);
            break;
        }
    }
    work->credits += work->payout;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (work->credits > 99999999)
        work->credits = 99999999;
#endif
    if (work->payout) {
        EVT_AT_SetSound(0x13c, 0);
        delay = 30;
    }
    if (work->celebration) {
        EVT_AT_SetSound(0x13d, 0);
        EVT_AT_SetCam(3050, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetCam(3010, SLT1_SLOT, SLT1_SLOT, 0, 0, 150);
#endif
        delay = 150;
    }
    return delay;
}
#else
// @verified - p
std::int32_t Evaluate(Slt1Work *work) {
    work->payout = 0;
    work->celebration = 0;
    constexpr int offsets[5][3]{{0, 0, 0}, {-1, -1, -1}, {1, 1, 1}, {-1, 0, 1}, {1, 0, -1}};
    for (std::int16_t line = 1; line < work->wager / work->denomination + 1; ++line)
        if (line <= 5)
            work->payout += Payline(line, Symbol(0, work->stops[0], offsets[line - 1][0]), Symbol(1, work->stops[1], offsets[line - 1][1]),
                Symbol(2, work->stops[2], offsets[line - 1][2]), work);
    work->credits += work->payout;
    if (work->credits >= 100000000)
        work->credits = 99999999;
    int delay = 0;
    if (work->payout) {
        Loop3DSoundEffect(0x13c);
        delay = 30;
    }
    if (work->celebration) {
        Loop3DSoundEffect(0x13d);
        Camera(3050);
        delay = 150;
    }
    return delay;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
int Slt1Symbol(short row, int reel, int stop) {
    int result = 0;
    switch (row) {
    case 0:
        if (stop - 1 >= 0)
            result = slt1Strip[reel][stop - 1];
        else
            result = slt1Strip[reel][21];
        break;
    case 1:
        result = slt1Strip[reel][stop];
        break;
    case 2:
        if (stop + 1 < 22)
            result = slt1Strip[reel][stop + 1];
        else
            result = slt1Strip[reel][0];
        break;
    }
    return result;
}
#else
int Symbol(int reel, int stop, int delta) {
    if (delta < 0 && stop <= 0)
        return 0;
    if (delta > 0 && stop + 1 >= 22)
        return 5;
    return sltStrip[22 * reel + stop + delta];
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
int Slt1Payline(line, first, second, third, work)
short line;
signed char first, second, third;
Slt1Work *work;
{
    int payout = 0;
    short index = 0;
    do {
        if (first == slt1Patterns[index][0]) {
            if (first == 1)
                payout = 2 * slt1Bet[work->entry - 1];
            if (second == slt1Patterns[index][1]) {
                if (second == 1)
                    payout = 5 * slt1Bet[work->entry - 1];
                if (third == slt1Patterns[index][2]) {
                    if (!first && !second && !third) {
                        payout = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                    } else if (first == 4 && second == 4 && third == 4) {
                        work->celebration = 1;
#endif
                    } else if (first == 5 && second == 5 && third == 5) {
                        work->celebration = 1;
                        switch (line) {
                        case 1:
                            payout = 300 * slt1Bet[work->entry - 1];
                            break;
                        case 2:
                            payout = 500 * slt1Bet[work->entry - 1];
                            break;
                        case 3:
                            payout = 1000 * slt1Bet[work->entry - 1];
                            break;
                        case 4:
                            payout = 1500 * slt1Bet[work->entry - 1];
                            break;
                        case 5:
                            payout = 3000 * slt1Bet[work->entry - 1];
                            break;
                        }
                    } else {
                        payout = slt1Pay[index] * slt1Bet[work->entry - 1];
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                        if (first == 4 && second == 4 && third == 4)
                            work->celebration = 1;
#endif
                    }
                }
            }
        }
        ++index;
    } while (index < 17);
    if (payout) {
        switch (line) {
        case 1:
            work->winningLines |= 1;
            break;
        case 2:
            work->winningLines |= 2;
            break;
        case 3:
            work->winningLines |= 4;
            break;
        case 4:
            work->winningLines |= 8;
            break;
        case 5:
            work->winningLines |= 16;
            break;
        }
    }
    return payout;
}
#else
// @verified - p
std::uint32_t Payline(std::int16_t line, int first, int second, int third, Slt1Work *work) {
    std::uint32_t payout = 0;
    const int bet = sltBet[work->entry - 1];
    for (int i = 0; i < 17; ++i) {
        if (first != sltPatterns[3 * i])
            continue;
        if (first == 1)
            payout = 2 * bet;
        if (second != sltPatterns[3 * i + 1])
            continue;
        if (second == 1)
            payout = 5 * bet;
        if (third != sltPatterns[3 * i + 2])
            continue;
        if (!first && !second && !third)
            payout = 0;
        else if (first == 5 && second == 5 && third == 5) {
            work->celebration = 1;
            constexpr int jackpots[]{300, 500, 1000, 1500, 3000};
            if (line >= 1 && line <= 5)
                payout = jackpots[line - 1] * bet;
        } else {
            payout = sltPay[i] * bet;
            if (first == 4 && second == 4 && third == 4)
                work->celebration = 1;
        }
    }
    if (payout && line >= 1 && line <= 5)
        work->winningLines |= 1U << (line - 1);
    return payout;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1Exit(void *data) {
    Slt1Work *work = data;
    FTBL.AT_SetLocalBaseChara(SHEN_NAME4('L', 'M', 'P', '1'), 0xffffffffU);
    FTBL.AT_SetLocalBaseChara(SHEN_NAME4('L', 'M', 'P', '2'), 0xffffffffU);
    FTBL.AT_SetLocalBaseChara(SHEN_NAME4('L', 'M', 'P', '3'), 0xffffffffU);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.DebugLogToFileRemoved("bet    = [%d]\n", work->wager);
    FTBL.DebugLogToFileRemoved("sub    = [%d]\n", work->coins);
    FTBL.DebugLogToFileRemoved("credit = [%d]\n", work->credits);
    if (work->coins == -1)
        work->coins = 0;
#endif
    work->credits = work->credits + work->wager + work->coins;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (work->credits)
#else
    if (work->credits > 99999999)
        work->credits = 99999999;
    if (work->credits) {
        FTBL.EV_setHoldStatesFlags(0);
#endif
        FTBL.EV_SetPlayerFlag(12, 1809, 1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    else
#else
    } else {
#endif
        FTBL.EV_SetPlayerFlag(12, 1809, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    }
    FTBL.DebugLogToFileRemoved(">>> SaveMedals = [%d]\n", work->credits);
#endif
    FTBL.SetPlayerStat(8, work->credits);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.AT_SetLocalBaseChara(HAND, 0xffffffffU);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(RYO));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(HAND));
#else
    FTBL.AT_SetLocalBaseChara(SLT1_HAND, 0xffffffffU);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SLT1_RYO));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SLT1_HAND));
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SLT1_RYO), 0, 0);
    FTBL.AT_SetLocalBaseChara(SLT1_EYE, 0xffffffffU);
    FTBL.SetScenarioCharacterKillMode(SLT1_EYE, 1);
#endif
    EventDebugUnregister(3);
    FTBL.EV_EnableCharacterDisplay(SLT1_RYO);
    FTBL.EV_EnableCharacterDisplay(work->machine);
    FTBL.EV_DisableCharacterDisplay(SLT1_SLOT);
    FTBL.LoadCutsceneAndSoundProgramForArea();
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_FreeAuthorPak(0, "0112");
#endif
    do {
        FTBL.EV_SetCharaControllerFlags(SLT1_RYO, 2, 1);
        FTBL.EV_SetCharaControllerFlags(SLT1_RYO, 3, 1);
    } while (0);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.EVS_LoopCamera(0, 0, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "SLT1", 0, 0);
    FTBL.HLib_ResolveDeferredCallback(FTBL.HLib_GetCurrentParentTask());
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
}
#else
// @verified - p
void Exit(void *data) {
    using enum CameraState;
    auto *work = static_cast<Slt1Work *>(data);
    for (auto name : lamps)
        AT_SetLocalBaseChara(name, invalid);
    if (work->coins == -1)
        work->coins = 0;
    work->credits += work->coins + work->wager;
    if (work->credits >= 100000000)
        work->credits = 99999999;
    int ownsCoins = 0;
    if (work->credits) {
        EV_setHoldStatesFlags(0);
        ownsCoins = 1;
    }
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1809, ownsCoins);
    SetPlayerStat(PlayerStatsId::SegaCoins, work->credits);
    AT_SetLocalBaseChara(hand, invalid);
    hndlSetFlags(ctrlGetCharaByName(ryo));
    hndlSetFlags(ctrlGetCharaByName(hand));
    mtwkUpdateWithPosition(scenFindMotionwork(ryo), nullptr, 0);
    AT_SetLocalBaseChara(CHAR_SLOT_EYE, invalid);
    SetScenarioCharacterKillMode(CHAR_SLOT_EYE, 1);
    EV_EnableCharacterDisplay(ryo);
    EV_EnableCharacterDisplay(work->machine);
    EV_DisableCharacterDisplay(slot);
    sbtLoadProgram();
    EV_FreeAuthorPak(0, "0112");
    Gravity(ryo, true);
    EV_NPC_NewLoadSw(1);
    EVS_LoopCamera(0, shen_name{}, shen_name{});
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    SetPlayerControlEnabled(1);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("SLT1"), 0);
    HLib::ResolveDeferredCallback(HLib::GetCurrentParentTask());
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work->task);
}
#endif
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1) && defined(SHENMUE_SLT1_AUTHOR)
static signed char slt1CoinInsertFrame, slt1MoneyInsertFrame;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static int slt1CashToInsert = 0;
#else
static int slt1CashToInsert;
#endif
int slt1PrizeDenomination;
#endif

#if !defined(SHENMUE_EVENT_NATIVE_SLT1) || defined(SHENMUE_SLT1_AUTHOR)

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1AuthorStart(void *data) {
    Slt1Work *work = data;
    Vector3 position;
    Vector3i rotation;
    short choices[4];
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Vector3i handRotation;
    Slt1ScoreWork *score;
    int delay;
    do {
        score = FTBL.HLib_GetTaskParameter(work->score);
    } while (0);
    delay = 0;
#else
    DateTime time;
    Slt1ScoreWork *score = FTBL.HLib_GetTaskParameter(work->score);
    int delay = 0, entry, random;
#endif
    switch (work->authorState) {
    case 0:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        slt1CoinInsertFrame = 0;
        slt1MoneyInsertFrame = 0;
        slt1CashToInsert = 0;
#endif
        FTBL.EV_DisableCharacterDisplay(work->machine);
        FTBL.EV_EnableCharacterDisplay(SLT1_SLOT);
        FTBL.GetCharaPosition(work->machine, -1, &position, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(work->machine, &rotation, 0x40000000);
        FTBL.EV_AT_SetPos(SLT1_SLOT, 0x78000000, &position);
        FTBL.EV_AT_SetAngY_0(SLT1_SLOT, 0x78000000, &rotation, 0);
        EVT_AT_SetPos(RYO, SLT1_SLOT, 0.32f, 0.0f, 0.82f, 0);
        EVT_AT_SetAngY(RYO, SLT1_SLOT, 0.0f, 0);
        EVT_AT_SetMot(RYO, 0xf002, 0.0f, 1.0f, 0x40000000, 0);
        FTBL.EV_EnsureCharacterDraw(DRUM);
        FTBL.EV_EnableCharacterDisplay(DRUM);
        FTBL.AT_SetLocalBaseChara(DRUM, SLT1_SLOT);
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        FTBL.EV_AT_SetPos(DRUM, 0x38000000, &position);
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.EV_AT_SetAngY_0(DRUM, 0x38000000, &rotation, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, 182, &position, 0, 3);
        FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, 183, &position, 0, 3);
        FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, 184, &position, 0, 3);
        FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, 185, &position, 0, 3);
        FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, 186, &position, 0, 3);
#else
        Slt1Lamp(1, 0);
        Slt1Lamp(2, 0);
        Slt1Lamp(3, 0);
        Slt1Lamp(4, 0);
        Slt1Lamp(5, 0);
        Slt1Lamp(10, 0);
        Slt1Lamp(11, 0);
        Slt1Lamp(12, 0);
#endif
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('L', 'M', 'P', '1'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('L', 'M', 'P', '2'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('L', 'M', 'P', '3'));
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('L', 'M', 'P', '1'), SLT1_SLOT);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('L', 'M', 'P', '2'), SLT1_SLOT);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('L', 'M', 'P', '3'), SLT1_SLOT);
        position.x = 0.3f;
        position.y = 1.72f;
        position.z = 0.138f;
        FTBL.EV_AT_SetPos(SHEN_NAME4('L', 'M', 'P', '1'), 0x38000000, &position);
        position.x = 0.3f;
        position.y = 1.64f;
        position.z = 0.138f;
        FTBL.EV_AT_SetPos(SHEN_NAME4('L', 'M', 'P', '2'), 0x38000000, &position);
        position.x = 0.3f;
        position.y = 1.56f;
        position.z = 0.138f;
        FTBL.EV_AT_SetPos(SHEN_NAME4('L', 'M', 'P', '3'), 0x38000000, &position);
        rotation.z = 0;
        rotation.x = 0;
        rotation.y = 43690;
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'M', 'P', '1'), 0x38000000, &rotation, 0);
        rotation.y = 21845;
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'M', 'P', '2'), 0x38000000, &rotation, 0);
        rotation.y = 0;
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'M', 'P', '3'), 0x38000000, &rotation, 0);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '1'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '2'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '3'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('P', 'C', '0', '1'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('P', 'C', '1', '0'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('P', 'C', '3', '0'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('P', 'C', '5', '0'));
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('P', 'C', '0', '1'), SLT1_SLOT);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('P', 'C', '1', '0'), SLT1_SLOT);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('P', 'C', '3', '0'), SLT1_SLOT);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('P', 'C', '5', '0'), SLT1_SLOT);
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        FTBL.EV_AT_SetPos(SHEN_NAME4('P', 'C', '0', '1'), 0x38000000, &position);
        FTBL.EV_AT_SetPos(SHEN_NAME4('P', 'C', '1', '0'), 0x38000000, &position);
        FTBL.EV_AT_SetPos(SHEN_NAME4('P', 'C', '3', '0'), 0x38000000, &position);
        FTBL.EV_AT_SetPos(SHEN_NAME4('P', 'C', '5', '0'), 0x38000000, &position);
        rotation.z = 0;
        rotation.y = 0;
        rotation.x = 0;
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('P', 'C', '0', '1'), 0x38000000, &rotation, 0);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('P', 'C', '1', '0'), 0x38000000, &rotation, 0);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('P', 'C', '3', '0'), 0x38000000, &rotation, 0);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('P', 'C', '5', '0'), 0x38000000, &rotation, 0);
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('P', 'C', '0', '1'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('P', 'C', '1', '0'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('P', 'C', '3', '0'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('P', 'C', '5', '0'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('C', '0', '1', '1'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('C', '0', '2', '0'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('C', '1', '0', '0'));
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('C', '0', '1', '1'), SLT1_SLOT);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('C', '0', '2', '0'), SLT1_SLOT);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('C', '1', '0', '0'), SLT1_SLOT);
        position.x = 0.281f;
        position.y = 0.597f;
        position.z = 0.269f;
        FTBL.EV_AT_SetPos(SHEN_NAME4('C', '0', '1', '1'), 0x38000000, &position);
        FTBL.EV_AT_SetPos(SHEN_NAME4('C', '0', '2', '0'), 0x38000000, &position);
        FTBL.EV_AT_SetPos(SHEN_NAME4('C', '1', '0', '0'), 0x38000000, &position);
        rotation.z = 0;
        rotation.y = 0;
        rotation.x = 0;
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('C', '0', '1', '1'), 0x38000000, &rotation, 0);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('C', '0', '2', '0'), 0x38000000, &rotation, 0);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('C', '1', '0', '0'), 0x38000000, &rotation, 0);
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '0', '1', '1'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '0', '2', '0'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '1', '0', '0'));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(RYO));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(HAND));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(PRIZE_HAND));
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(RYO), 1, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(RYO), 1, 1, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(HAND), 1, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(PRIZE_HAND), 1, 0, 0);
        FTBL.AT_SetLocalBaseChara(HAND, SLT1_SLOT);
        FTBL.AT_SetLocalBaseChara(PRIZE_HAND, SLT1_SLOT);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_DisableCharacterDisplay(HAND);
#endif
        FTBL.EV_DisableCharacterDisplay(PRIZE_HAND);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        position.x = 0.3f;
        position.y = 1.25f;
        position.z = 0.25f;
        FTBL.EV_AT_SetPos(EYE, 0x38000000, &position);
        FTBL.GetCharaPosition(EYE, -1, &position, 0x40000000);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(RYO), &position, 1);
        if (work->entry < 23)
            entry = work->entry - 1;
        else if (work->entry < 39)
            entry = work->entry - 23;
        else
            entry = work->entry - 39;
        FTBL.GetCurrentDateTime(&time);
        if ((unsigned char)(time.hour - 5) < 5 && !FTBL.EV_GetPlayerFlag(11, 2061) && slt1Odds[FTBL.EV_GetPlayerFlag(15, 35)][entry] == 99) {
            FTBL.DebugLogToFileRemoved("MorningService777!!\n");
            rotation.y = 0;
            rotation.z = 0;
            rotation.x = 41692;
            FTBL.scenApplyPosOrRotToChildId(DRUM, 153, 0, &rotation, 0);
            rotation.x = 59560;
            FTBL.scenApplyPosOrRotToChildId(DRUM, 154, 0, &rotation, 0);
            rotation.x = 29780;
            FTBL.scenApplyPosOrRotToChildId(DRUM, 155, 0, &rotation, 0);
            work->forceJackpot = 1;
        }
        FTBL.DebugLogToFileRemoved("slot_num_buf[%d]\n", entry);
        FTBL.DebugLogToFileRemoved("LuckyNum    [%d]\n", FTBL.EV_GetPlayerFlag(15, 35));
        FTBL.DebugLogToFileRemoved("Payout      [%d]\n", slt1Odds[FTBL.EV_GetPlayerFlag(15, 35)][entry]);
#endif
        work->authorState = 1;
        break;
    case 1:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_DisableCharacterDisplay(HAND);
#endif
        FTBL.EV_EnableCharacterDisplay(RYO);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetMot(RYO, 0xf002, 0.0f, 1.0f, 0x40000000, 0);
#endif
        EVT_AT_SetCam(3000, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
        delay = Slt1Explain(work);
        work->authorState = 2;
        break;
    case 2:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetMot(RYO, 0xf002, 0.0f, 1.0f, 0x40000000, 0);
#endif
        choices[0] = -1;
        choices[3] = -1;
        choices[1] = 36;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        choices[2] = 34;
#else
        choices[2] = SLT1_DECLINE_ICON;
#endif
        FTBL.SetupControlSpeakAndUI(choices, 200, 0, 2);
        work->authorState = 3;
        break;
    case 3:
        delay = Slt1Choose(work);
        break;
    case 4:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (!work->coins)
            work->credits = FTBL.GetPlayerStat(8);
#endif
        FTBL.SetPlayerStat(8, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (!work->credits) {
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('P', 'C', '0', '1'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('P', 'C', '1', '0'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('P', 'C', '3', '0'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('P', 'C', '5', '0'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '0', '1', '1'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '0', '2', '0'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '1', '0', '0'));
        }
#endif
        score->credits = work->credits;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if ((work->availableCoins < work->denomination || !work->credits) && !work->coins) {
#else
        if (work->availableCoins < work->denomination && FTBL.GetPlayerStat(2) > 4) {
            FTBL.DebugLogToFileRemoved("comecome!!\n");
#endif
            EVT_AT_MoneyUI(100, 0, 5, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            work->handActive = 0;
#endif
            work->authorState = 6;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_AT_SetCam(3030, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
            FTBL.EV_EnableCharacterDisplay(RYO);
#else
            do {
                EVT_AT_SetCam(3030, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
                FTBL.EV_EnableCharacterDisplay(RYO);
                __asm__ __volatile__("" : :);
            } while (0);
#endif
        } else
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            work->authorState = 10;
#else
            work->authorState = 8;
#endif
        break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 6:
#else
    case 6: {
#endif
        if (FTBL.GetShouldRenderIcons(4))
            break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_DisableCharacterDisplay(HAND);
#endif
        slt1CashToInsert = FTBL.GetNumBet();
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.DebugLogToFileRemoved("bet = [%d]\n", slt1CashToInsert);
#endif
        if (!work->wager && slt1CashToInsert < 1) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            unsigned char choice = (unsigned char)FTBL.GetRandomNumberInRange(3.0f);
            switch (choice) {
            case 0:
                Slt1QueueMessage("●青やめとくか。");
                break;
            case 1:
                Slt1QueueMessage("●青いや、やめとこう。");
                break;
            default:
                Slt1QueueMessage("●青今はやめとくか。");
                break;
#else
            if (work->credits + work->coins < work->denomination) {
                unsigned char choice = (unsigned char)FTBL.GetRandomNumberInRange(2.0f);
                if (!choice)
                    FTBL.EV_PlayDialogue("0112A011");
                else
                    FTBL.EV_PlayDialogue("0112A012");
            } else {
                unsigned char choice = (unsigned char)FTBL.GetRandomNumberInRange(3.0f);
                switch (choice) {
                case 0:
                    FTBL.EV_PlayDialogue("0112A025");
                    break;
                case 1:
                    FTBL.EV_PlayDialogue("0112A026");
                    break;
                default:
                    FTBL.EV_PlayDialogue("0112A027");
                    break;
                }
#endif
            }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            work->authorState = 11;
#else
            work->authorState = 9;
#endif
            delay = 35;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        } else if (slt1CashToInsert <= 0)
            work->authorState = 10;
        else {
#else
        } else if (slt1CashToInsert <= 0) {
            work->authorState = 8;
        } else {
#endif
            int cash = FTBL.GetPlayerStat(2);
            cash -= slt1CashToInsert;
            FTBL.SetPlayerStat(2, cash);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            work->handActive = 0;
#endif
            work->authorState = 7;
        }
        break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    }
#endif
    case 7:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (work->selection != 1) {
            random = FTBL.shenGetRandomInt32(3);
            switch (random) {
            case 0:
                FTBL.EV_PlayDialogue("0112A007");
                break;
            case 1:
                FTBL.EV_PlayDialogue("0112A008");
                break;
            default:
                FTBL.EV_PlayDialogue("0112A009");
                break;
            }
        }
        FTBL.EV_DisableCharacterDisplay(HAND);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(RYO), 0, 0);
#endif
        FTBL.EV_EnableCharacterDisplay(RYO);
        EVT_AT_SetCam(3040, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
        EVT_AT_SetMot(RYO, 0x2a04, 0.0f, 1.0f, 0x40000000, 0);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(RYO), 0, slt1HandRelax, 50);
        delay = 95;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->authorState = 8;
#else
        work->handDelay = -1;
        work->state = 1;
        work->selection = 4;
        work->handActive = 0;
        FTBL.HLib_SetCurrentTaskTo(Slt1Main);
#endif
        break;
    case 8:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetCam(3010, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
        FTBL.EV_EnsureCharacterDraw(HAND);
        FTBL.EV_EnableCharacterDisplay(HAND);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandRelax, 0);
        handRotation.x = 49152;
        handRotation.y = 1456;
        handRotation.z = 5461;
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(HAND), 0, 21, &handRotation);
        FTBL.EV_DisableCharacterDisplay(RYO);
        position.x = 0.371f;
        position.y = 1.185f;
        position.z = 0.83f;
        FTBL.EV_AT_SetPos(HAND, 0x38000000, &position);
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.EV_AT_SetAngY_0(HAND, 0x38000000, &rotation, 0);
        slt1CoinInsertFrame = 0;
        slt1MoneyInsertFrame = 0;
        work->authorState = 9;
        break;
    case 9: {
        float turn[2][8] = {{1, 4, 3, -1, -2, -2, -2, -1}, {-2, -8, -6, 2, 4, 4, 4, 2}};
        ((void (*)(void *, int, Vector3i *))FTBL.imgmGetPosXYZ)(FTBL.ctrlGetCharaByName(HAND), 0, &rotation);
        rotation.y += ((int)((turn[0][slt1CoinInsertFrame] * 8192.0f) / 45.0f) & 0xffff);
        rotation.z += ((int)((turn[1][slt1CoinInsertFrame] * 8192.0f) / 45.0f) & 0xffff);
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(HAND), 0, 21, &rotation);
        ++slt1CoinInsertFrame;
        if (slt1CoinInsertFrame > 7) {
            ++slt1MoneyInsertFrame;
            slt1CoinInsertFrame = 0;
        }
        if (slt1CoinInsertFrame == 4) {
            work->credits += 20;
            EVT_AT_SetSound(0x13a, 0);
        }
        if (slt1MoneyInsertFrame >= slt1CashToInsert / 5)
            work->authorState = 10;
        break;
    }
    case 10:
        FTBL.EV_DisableCharacterDisplay(HAND);
#else
        FTBL.GetCharaPosition(EYE, -1, &position, 0x40000000);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(RYO), &position, 1);
#endif
        work->state = 1;
        FTBL.HLib_SetCurrentTaskTo(Slt1Main);
        break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 11:
#else
    case 9:
#endif
        work->state = 4;
        FTBL.HLib_SetCurrentTaskTo(Slt1Main);
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_SLT1_pa.c", 342);
#else
        FTBL.EventAssertNullsub("./src/et_SLT1_pa.c", 402 + SLT1_AUTHORED_LINE_OFFSET);
#endif
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
#else
void AuthorStart(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    auto *score = static_cast<Slt1ScoreWork *>(HLib::GetTaskParameter(work->score));
    int delay = 0;
    switch (work->authorState) {
    case 0:
        InitializeMachine(work);
        break;
    case 1:
        EV_DisableCharacterDisplay(hand);
        EV_EnableCharacterDisplay(ryo);
        Motion(ryo, 0xf002);
        Camera(3000);
        delay = Explain(work);
        work->authorState = 2;
        break;
    case 2: {
        Motion(ryo, 0xf002);
        std::int16_t choices[]{-1, 36, 23, -1};
        SetupControlSpeakAndUI(choices, 200, 0, 2);
        work->authorState = 3;
        break;
    }
    case 3:
        delay = Choose(work);
        break;
    case 4:
        SetPlayerStat(PlayerStatsId::SegaCoins, 0);
        if (!work->credits) {
            for (auto name : payoutDisplays)
                EV_DisableCharacterDisplay(name);
            for (auto name : coinDisplays)
                EV_DisableCharacterDisplay(name);
        }
        score->credits = work->credits;
        if (work->availableCoins >= work->denomination || static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)) < 5)
            work->authorState = 8;
        else {
            SetMoneyRelatedUIElement(100, 0, 5);
            work->authorState = 6;
            work->handActive = 0;
            Camera(3030);
            EV_EnableCharacterDisplay(ryo);
        }
        break;
    case 6:
        if (GetShouldRenderIcons(RenderIconSlot::MoneyMessage))
            break;
        cashToInsert = static_cast<std::int32_t>(GetNumBet());
        if (work->wager && cashToInsert <= 0) {
            work->authorState = 8;
            break;
        }
        if (!work->wager && cashToInsert <= 0) {
            if (work->credits + work->coins < work->denomination)
                EV_PlayDialogue(static_cast<std::uint8_t>(GetRandomNumberInRange(2)) ? "0112A012" : "0112A011");
            else {
                const char *voices[]{"0112A025", "0112A026", "0112A027"};
                EV_PlayDialogue(voices[static_cast<std::uint8_t>(GetRandomNumberInRange(3))]);
            }
            work->authorState = 9;
            delay = 35;
            break;
        }
        SetPlayerStat(PlayerStatsId::Cash, static_cast<std::uint32_t>(GetPlayerStat(PlayerStatsId::Cash)) - cashToInsert);
        work->authorState = 7;
        work->handActive = 0;
        break;
    case 7:
        if (work->selection != 1) {
            const char *voices[]{"0112A007", "0112A008", "0112A009"};
            EV_PlayDialogue(voices[shenGetRandomInt32(3)]);
        }
        EV_DisableCharacterDisplay(hand);
        TrackEye(false);
        EV_EnableCharacterDisplay(ryo);
        Camera(3040);
        Motion(ryo, 0x2a04);
        Pose(ryo, handRelax, 50);
        work->handDelay = -1;
        work->state = 1;
        work->selection = 4;
        work->handActive = 0;
        Change(Main);
        delay = 95;
        break;
    case 8:
        TrackEye(true);
        work->state = 1;
        Change(Main);
        break;
    case 9:
        work->state = 4;
        Change(Main);
        break;
    default:
        break;
    }
    if (delay)
        HLib::SetupTaskDelay(delay);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
int Slt1Choose(Slt1Work *work) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    unsigned char choice;
#endif
    if (!FTBL.GetShouldRenderIcons(2)) {
        if (FTBL.shenGetCtrlSpeakIconFlag() == 36) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (FTBL.GetPlayerStat(2) < 20)
                Slt1QueueMessage("●青金が無いか。");
            else {
                if (work->coins)
                    Slt1QueueMessage("●青続けるか…");
                else {
                    choice = (unsigned char)FTBL.GetRandomNumberInRange(3.0f);
                    switch (choice) {
#else
            FTBL.DebugLogToFileRemoved(">>> coin[%d]\n", work->availableCoins);
            FTBL.DebugLogToFileRemoved(">>> credit_sub[%d]\n", work->coins);
            FTBL.DebugLogToFileRemoved(">>> slot_bet[%d]\n", work->denomination);
            if (FTBL.GetPlayerStat(2) < 5 && work->credits + work->wager + work->coins < work->denomination) {
                FTBL.EV_PlayDialogue("0112A014");
            } else {
                if (work->credits + work->coins + work->wager < work->denomination) {
                    FTBL.DebugLogToFileRemoved("[%d][%d][%d]\n", work->availableCoins, work->coins, work->denomination);
                    FTBL.EV_PlayDialogue("0112A006");
                } else if (work->credits + work->coins + work->wager && !FTBL.GetPlayerStat(8)) {
                    switch (FTBL.shenGetRandomInt32(3)) {
#endif
                    case 0:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                        Slt1QueueMessage("●青やってみるか。");
#else
                        FTBL.EV_PlayDialogue("0112A016");
#endif
                        break;
                    case 1:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                        Slt1QueueMessage("●青遊んでみるか。");
#else
                        FTBL.EV_PlayDialogue("0112A017");
#endif
                        break;
                    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                        Slt1QueueMessage("●青少し遊ぶか。");
#else
                        FTBL.EV_PlayDialogue("0112A018");
                        break;
                    }
                } else {
                    switch (FTBL.shenGetRandomInt32(3)) {
                    case 0:
                        FTBL.EV_PlayDialogue("0112A007");
                        break;
                    case 1:
                        FTBL.EV_PlayDialogue("0112A008");
                        break;
                    default:
                        FTBL.EV_PlayDialogue("0112A009");
#endif
                        break;
                    }
                }
                work->authorState = 4;
                return 20;
            }
        } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            choice = (unsigned char)FTBL.GetRandomNumberInRange(3.0f);
            switch (choice) {
            case 0:
                Slt1QueueMessage("●青やめとくか。");
                break;
            case 1:
                Slt1QueueMessage("●青いや、やめとこう。");
                break;
            default:
                Slt1QueueMessage("●青今はやめとくか。");
                break;
#else
            if (!(work->credits + work->coins + work->wager) || FTBL.GetPlayerStat(8)) {
                if (!FTBL.shenGetRandomInt32(2))
                    FTBL.EV_PlayDialogue("0112A011");
                else
                    FTBL.EV_PlayDialogue("0112A012");
            } else {
                goto finishedWithoutSpeech;
#endif
            }
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->authorState = 11;
#else
        work->authorState = 9;
#endif
        return 35;
    }
    return 0;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
finishedWithoutSpeech:
    work->authorState = 9;
    return 0;
#endif
}
#else
// @verified - p
int Choose(Slt1Work *work) {
    if (GetShouldRenderIcons(RenderIconSlot::ActionSelector))
        return 0;
    if (shenGetCtrlSpeakIconFlag() == 36) {
        const int total = work->credits + work->coins + work->wager;
        if (static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)) < 5 && total < work->denomination) {
            EV_PlayDialogue("0112A014");
            work->authorState = 9;
            return 35;
        }
        if (total < work->denomination)
            EV_PlayDialogue("0112A006");
        else {
            const char *voices[]{"0112A007", "0112A008", "0112A009"};
            const char *continuing[]{"0112A016", "0112A017", "0112A018"};
            EV_PlayDialogue(total && !GetPlayerStat(PlayerStatsId::SegaCoins) ? continuing[shenGetRandomInt32(3)] : voices[shenGetRandomInt32(3)]);
        }
        work->authorState = 4;
        return 20;
    }
    if (work->credits + work->coins + work->wager && !GetPlayerStat(PlayerStatsId::SegaCoins)) {
        work->authorState = 9;
        return 0;
    }
    EV_PlayDialogue(shenGetRandomInt32(2) ? "0112A012" : "0112A011");
    work->authorState = 9;
    return 35;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
int Slt1Explain(Slt1Work *work) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->availableCoins = FTBL.GetPlayerStat(8);
    if (work->coins)
        Slt1QueueMessage("●青このくらいでやめておくか…");
    else {
        if (work->availableCoins < work->denomination)
            Slt1QueueMessage("●青５ドルで２０枚か");
        else {
            switch (work->denomination) {
            case 1:
                Slt1QueueMessage("●青この台は１ベットか。");
                break;
            case 5:
                Slt1QueueMessage("●青この台は５ベットか。");
                break;
            case 10:
                Slt1QueueMessage("●青この台は１０ベットか。");
                break;
            case 20:
                Slt1QueueMessage("●青この台は２０ベットか。");
                break;
            default:
                FTBL.EventAssertNullsub("./src/et_SLT1_pa.c", 424);
                break;
            }
#else
    work->availableCoins = work->credits + work->wager + work->coins;
    if (work->coins) {
        switch (FTBL.shenGetRandomInt32(4)) {
        case 0:
            FTBL.EV_PlayDialogue("0112A010");
            break;
        case 1:
            FTBL.EV_PlayDialogue("0112A020");
            break;
        case 2:
            FTBL.EV_PlayDialogue("0112A026");
            break;
        default:
            FTBL.EV_PlayDialogue("0112A027");
            break;
        }
    } else {
        switch (work->denomination) {
        case 1:
            FTBL.EV_PlayDialogue("0112A002");
            break;
        case 5:
            FTBL.EV_PlayDialogue("0112A003");
            break;
        case 10:
            FTBL.EV_PlayDialogue("0112A004");
            break;
        case 20:
            FTBL.EV_PlayDialogue("0112A005");
            break;
        default:
            FTBL.EventAssertNullsub("./src/et_SLT1_pa.c", 549 + SLT1_AUTHORED_LINE_OFFSET);
            break;
#endif
        }
    }
    FTBL.DebugLogToFileRemoved("Coin    >>>> %d\n", work->availableCoins);
    FTBL.DebugLogToFileRemoved("SlotNum >>>> %d\n", work->entry);
    FTBL.DebugLogToFileRemoved("Bet     >>>> %d\n", work->denomination);
    return 10;
}
#else
int Explain(Slt1Work *work) {
    work->availableCoins = work->coins + work->credits + work->wager;
    if (work->coins) {
        const char *voices[]{"0112A010", "0112A020", "0112A026", "0112A027"};
        EV_PlayDialogue(voices[shenGetRandomInt32(4)]);
    } else
        switch (work->denomination) {
        case 1:
            EV_PlayDialogue("0112A002");
            break;
        case 5:
            EV_PlayDialogue("0112A003");
            break;
        case 10:
            EV_PlayDialogue("0112A004");
            break;
        case 20:
            EV_PlayDialogue("0112A005");
            break;
        default:
            break;
        }
    DebugNullsub();
    return 10;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Slt1SetupHand(void *data) {
    Slt1Work *work = data;
#else
void Slt1SetupHand(Slt1Work *work) {
#endif
    Vector3 position;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Vector3i rotation, handRotation;
#else
    Vector3i rotation;
    Vector3i zero = {0, 0, 0};
#endif
    work->slideLeft = 0;
    work->slideRight = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_DisableCharacterDisplay(RYO);
#else
    work->availableCoins = work->credits + work->wager + work->coins;
    FTBL.GetCharaPosition(SHEN_NAME4('S', 'E', 'Y', 'E'), -1, &position, 0x40000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SLT1_RYO), &position, 1);
    EVT_AT_SetPos(SLT1_RYO, SLT1_SLOT, 0.32f, 0.0f, 0.82f, 0);
    EVT_AT_SetAngY(SLT1_RYO, SLT1_SLOT, 0.0f, 0);
#endif
    EVT_AT_SetCam(3010, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EnsureCharacterDraw(HAND);
    FTBL.EV_EnableCharacterDisplay(HAND);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandButton, 0);
    handRotation.x = 0;
    handRotation.y = 0;
    handRotation.z = 0;
    FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(HAND), 0, 21, &handRotation);
    FTBL.EV_DisableCharacterDisplay(RYO);
    position.x = 0.185f;
    position.y = 0.933f;
    position.z = 0.917f;
    FTBL.EV_AT_SetPos(HAND, 0x38000000, &position);
#else
    FTBL.EV_EnsureCharacterDraw(SLT1_HAND);
    FTBL.EV_EnableCharacterDisplay(SLT1_HAND);
    FTBL.EV_DisableCharacterDisplay(SLT1_RYO);
    switch (work->selection) {
    case 0:
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, 21, &zero);
        position.x = 0.095f;
        position.y = 0.933f;
        position.z = 0.917f;
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, slt1HandButton, 0);
        break;
    case 1:
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, 21, &zero);
        position.x = 0.185f;
        position.y = 0.933f;
        position.z = 0.917f;
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, slt1HandButton, 0);
        break;
    case 2:
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, 21, &zero);
        position.x = 0.275f;
        position.y = 0.933f;
        position.z = 0.917f;
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, slt1HandButton, 0);
        break;
    case 3:
        position.x = 0.365f;
        position.y = 0.933f;
        position.z = 0.8945f;
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, slt1HandRelax, 0);
        rotation.x = 64455;
        rotation.y = 60407;
        rotation.z = 0;
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, 21, &rotation);
        break;
    case 4:
        FTBL.EV_EnableCharacterDisplay(SLT1_HAND);
        position.x = 0.455f;
        position.y = 0.933f;
        position.z = 0.8945f;
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, slt1HandRelax, 0);
        rotation.x = 64455;
        rotation.y = 60407;
        rotation.z = 0;
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, 21, &rotation);
        break;
    case 5:
        EVT_AT_SetCam(3080, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
        FTBL.EV_DisableCharacterDisplay(SLT1_HAND);
        FTBL.EV_EnableCharacterDisplay(SLT1_RYO);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SLT1_RYO), 0, slt1HandLever, 20);
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(SLT1_RYO), 0, 21, &slt1LeverHandRotation);
        EVT_AT_SetMot(SLT1_RYO, 0x2a03, 10.0f, 1.6f, 0x40000000, 0);
        EVT_AT_SetMot(SLT1_RYO, 0x2a03, 40.0f, 0.0f, 0x80000000, 20);
        work->handDelay = 20;
        break;
    }
#endif
    rotation.x = 2184;
    rotation.y = 2912;
    rotation.z = 14199;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_AT_SetAngY_0(HAND, 0x38000000, &rotation, 0);
    work->selection = 1;
    FTBL.HLib_SetCurrentTaskTo(Slt1Main);
#else
    FTBL.EV_AT_SetPos(SLT1_HAND, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(SLT1_HAND, 0x38000000, &rotation, 0);
    work->handActive = 1;
#endif
}
#else
void SetupHand(Slt1Work *work) {
    work->availableCoins = work->credits + work->coins + work->wager;
    work->slideLeft = 0;
    work->slideRight = 0;
    TrackEye(true);
    Place(ryo, slot, Vector3{0.31999999f, 0, 0.81999999f});
    Turn(ryo, slot, 0);
    Camera(3010);
    EV_EnsureCharacterDraw(hand);
    EV_EnableCharacterDisplay(hand);
    EV_DisableCharacterDisplay(ryo);
    Vector3 position;
    const Vector3i zero{};
    switch (work->selection) {
    case 0:
    case 1:
    case 2:
        HandRotation(hand, zero);
        position = {work->selection == 0 ? 0.094999999f : work->selection == 1 ? 0.185f : 0.27500001f, 0.93300003f, 0.917f};
        Pose(hand, handButton);
        break;
    case 3:
    case 4:
        position = {work->selection == 3 ? 0.36500001f : 0.45500001f, 0.93300003f, 0.89450002f};
        if (work->selection == 4)
            EV_EnableCharacterDisplay(hand);
        Pose(hand, handRelax);
        HandRotation(hand, Vector3i{64455, 60407, 0});
        break;
    case 5:
        Camera(3080);
        EV_DisableCharacterDisplay(hand);
        EV_EnableCharacterDisplay(ryo);
        Pose(ryo, handLever, 20);
        HandRotation(ryo, leverHandRotation);
        Motion(ryo, 0x2a03, 10, 1.6f);
        Motion(ryo, 0x2a03, 40, 0, 0x80000000U, 20);
        work->handDelay = 20;
        break;
    default:
        break;
    }
    EV_AT_SetPos(hand, EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(hand, EventTransformFlags::AllAxes, Vector3i{2184, 2912, 14199});
    work->handActive = 1;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1Betting(void *data) {
    Slt1Work *work = data;
    Vector3 position;
    Vector3i rotation;
    float slide[8] = {0.006f, 0.012f, 0.016f, 0.02f, 0.016f, 0.01f, 0.006f, 0.004f};
    float turn[8] = {0.8f, 1.2f, 1.4f, 1.6f, 1.6f, 1.2f, 1.0f, 0.6f};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.GetCurrentControlInput(7) == 0x4000 && !(*(unsigned int *)&work->selection & 0xffff00U)) {
        if (work->selection) {
#else
    if (FTBL.GetCurrentControlInput(7) == 0x4000 && !(*(unsigned int *)&work->winningLines & 0xffff0000U) && !work->handDelay) {
        work->insertCoins = 0;
        if (work->selection == 5) {
            EVT_AT_SetMot(RYO, 0x2a03, 85.0f, 1.8f, 0x80000000, 0);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandRelax, 4);
            work->selection = 4;
            work->state = 1;
            work->handDelay = 24;
            FTBL.HLib_SetCurrentTaskTo(Slt1Main);
            FTBL.HLib_SetupTaskDelay(24);
        } else if (work->selection) {
#endif
            work->slideLeft = 1;
            --work->selection;
        }
        if (work->selection == 2)
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandButton, 8);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->handDelay = 8;
#endif
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.GetCurrentControlInput(7) == 0x8000 && !(*(unsigned int *)&work->selection & 0xffff00U)) {
        if (work->selection != 4) {
#else
    if (FTBL.GetCurrentControlInput(7) == 0x8000 && !(*(unsigned int *)&work->winningLines & 0xffff0000U) && !work->handDelay) {
        work->insertCoins = 0;
        if (work->selection == 4 && work->wager) {
            work->selection = 5;
            work->state = 1;
            FTBL.HLib_SetCurrentTaskTo(Slt1Main);
        }
        if (work->selection < 4) {
#endif
            work->slideRight = 1;
            ++work->selection;
        }
        if (work->selection == 3)
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandRelax, 8);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->handDelay = 8;
#endif
    }
    if (work->slideLeft) {
        FTBL.GetCharaPosition(HAND, -1, &position, 0);
        position.x -= slide[work->slideLeft - 1];
        if (work->selection == 2)
            position.z += slide[work->slideLeft - 1] * 0.25f;
        FTBL.EV_AT_SetPos(HAND, 0x38000000, &position);
        if (work->selection == 2) {
            ((void (*)(void *, int, Vector3i *))FTBL.imgmGetPosXYZ)(FTBL.ctrlGetCharaByName(HAND), 0, &rotation);
            rotation.x += ((int)((turn[work->slideLeft - 1] * 8192.0f) / 45.0f) & 0xffff);
            rotation.y += ((int)(((turn[work->slideLeft - 1] * 3.0f) * 8192.0f) / 45.0f) & 0xffff);
            FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(HAND), 0, 21, &rotation);
        }
        if (++work->slideLeft > 8) {
            work->slideLeft = 0;
            if (FTBL.GetCurrentControlInput(0) == 0x4000) {
                if (work->selection) {
                    --work->selection;
                    work->slideLeft = 1;
                }
                if (work->selection == 2)
                    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandButton, 8);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                work->handDelay = 8;
#endif
            }
        }
    }
    if (work->slideRight) {
        FTBL.GetCharaPosition(HAND, -1, &position, 0);
        position.x += slide[work->slideRight - 1];
        if (work->selection == 3)
            position.z -= slide[work->slideRight - 1] * 0.25f;
        FTBL.EV_AT_SetPos(HAND, 0x38000000, &position);
        if (work->selection == 3) {
            ((void (*)(void *, int, Vector3i *))FTBL.imgmGetPosXYZ)(FTBL.ctrlGetCharaByName(HAND), 0, &rotation);
            rotation.x -= ((int)((turn[work->slideRight - 1] * 8192.0f) / 45.0f) & 0xffff);
            rotation.y -= ((int)(((turn[work->slideRight - 1] * 3.0f) * 8192.0f) / 45.0f) & 0xffff);
            FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(HAND), 0, 21, &rotation);
        }
        if (++work->slideRight > 8) {
            work->slideRight = 0;
            if (FTBL.GetCurrentControlInput(0) == 0x8000) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                if (work->selection != 4) {
#else
                if (work->selection == 4 && work->wager) {
                    work->selection = 5;
                    work->state = 1;
                    FTBL.HLib_SetCurrentTaskTo(Slt1Main);
                } else if (work->selection != 4) {
#endif
                    ++work->selection;
                    work->slideRight = 1;
                }
                if (work->selection == 3)
                    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandRelax, 8);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                work->handDelay = 8;
#endif
            }
        }
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'E', 'V'));
    if (FTBL.GetBattleDataConfig(1, SHEN_NAME4('B', 'T', 'E', 'V')) && FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'E', 'V'))) {
#else
    if (!work->statusTimer && FTBL.GetBattleDataConfig(1, SHEN_NAME4('B', 'T', 'E', 'V')) && FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'E', 'V')) &&
        !work->handDelay) {
#endif
        switch (work->selection) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        case 0:
#else
        case 0: {
            HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(Slt1ButtonLampPayOut, 4, 11, TASK_EVNT);
            FTBL.HLib_SetupTimedTask(task, 3);
#endif
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandPress, 4);
            FTBL.HLib_SetCurrentTaskTo(Slt1PayOut);
            FTBL.HLib_SetupTaskDelay(5);
            break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        case 1:
#else
        }
        case 1: {
            HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(Slt1ButtonLampBet, 4, 11, TASK_EVNT);
            FTBL.HLib_SetupTimedTask(task, 3);
#endif
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandPress, 4);
            FTBL.HLib_SetCurrentTaskTo(Slt1Bet);
            FTBL.HLib_SetupTaskDelay(4);
            break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        case 2:
#else
        }
        case 2: {
            HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(Slt1ButtonLampStart, 4, 11, TASK_EVNT);
            FTBL.HLib_SetupTimedTask(task, 3);
#endif
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandPress, 4);
            FTBL.HLib_SetCurrentTaskTo(Slt1StartButton);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.HLib_SetupTaskDelay(5);
#else
            FTBL.HLib_SetupTaskDelay(4);
#endif
            break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        }
#endif
        case 3:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.HLib_SetCurrentTaskTo(Slt1SelectCoin);
#else
            if (!work->wager) {
                Slt1Lamp(1, 0);
                Slt1Lamp(2, 0);
                Slt1Lamp(3, 0);
                Slt1Lamp(4, 0);
                Slt1Lamp(5, 0);
                work->winningLines = 0;
                work->previousWager = 0;
            }
            if (work->insertCoins > 0) {
                work->insertCoins -= work->denomination;
                FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandInsert, 4);
                Queue_EVT_AT_CtrlHandUp_1(HAND, 0, slt1HandRelax, 4, 4);
                slt1CoinInsertFrame = 1;
                FTBL.HLib_SetCurrentTaskTo(Slt1InsertCoin);
            } else if (work->coins > 0) {
                FTBL.HLib_SetCurrentTaskTo(Slt1SelectCoin);
            }
#endif
            break;
        case 4:
            FTBL.HLib_SetCurrentTaskTo(Slt1SelectMoney);
            break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        case 5:
            FTBL.HLib_SetCurrentTaskTo(Slt1PullLever);
            break;
#endif
        }
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'C', 'C'));
    if (FTBL.GetBattleDataConfig(1, SHEN_NAME4('B', 'T', 'C', 'C')) && FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'C', 'C'))) {
        FTBL.HLib_SetCurrentTaskTo(Slt1Main);
        work->state = 4;
#else
    if (FTBL.GetBattleDataConfig(1, SHEN_NAME4('B', 'T', 'C', 'C')) && FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'C', 'C')) && !work->handDelay) {
        FTBL.EV_DisableCharacterDisplay(RYO);
        EVT_AT_SetCam(3010, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
        FTBL.EV_PlayDialogue("0112A027");
        work->authorState = 2;
        FTBL.HLib_SetCurrentTaskTo(Slt1AuthorStart);
        FTBL.HLib_SetupTaskDelay(40);
#endif
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'M', 'T'));
    if (FTBL.GetBattleDataConfig(1, SHEN_NAME4('B', 'T', 'M', 'T')) && FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'M', 'T'))) {
#else
    if (!work->statusTimer && FTBL.GetBattleDataConfig(1, SHEN_NAME4('B', 'T', 'I', 'F')) && FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'I', 'F'))) {
#endif
        int total = work->credits + work->wager + work->coins;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->statusTimer = 120;
#endif
        FTBL.AnimateMoneyAmount(total, total, 1);
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.GetCurrentControlInput(7) == 0x2000 && !(*(unsigned int *)&work->selection & 0xffff00U)) {
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandPress, 4);
        FTBL.HLib_SetCurrentTaskTo(Slt1PayOut);
        FTBL.HLib_SetupTaskDelay(5);
#else
    if (work->statusTimer)
        --work->statusTimer;
    if (work->handDelay > 0)
        --work->handDelay;
    if (work->insertCoins == 5 * work->denomination) {
        work->insertCoins -= work->denomination;
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandInsert, 4);
        Queue_EVT_AT_CtrlHandUp_1(HAND, 0, slt1HandRelax, 4, 4);
        slt1CoinInsertFrame = 1;
        FTBL.HLib_SetCurrentTaskTo(Slt1InsertCoin);
#endif
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!FTBL.shenGetMinutesUntilNextFrameMinute()) {
#else
    if (slt1CashToInsert > 0) {
        slt1CashToInsert -= 5;
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandInsert, 4);
        Queue_EVT_AT_CtrlHandUp_1(HAND, 0, slt1HandRelax, 4, 4);
        slt1MoneyInsertFrame = 1;
        FTBL.HLib_SetCurrentTaskTo(Slt1InsertMoney);
    }
    if (!(*(unsigned int *)&work->winningLines & 0xffff0000U) && !(*(unsigned int *)&work->statusTimer & 0xffffU) &&
        !FTBL.shenGetMinutesUntilNextFrameMinute()) {
#endif
        FTBL.HLib_SetCurrentTaskTo(Slt1AuthorStart);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->authorState = 11;
#else
        work->authorState = 9;
#endif
    }
}
#else
void Betting(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    if (GetCurrentControlInput(INPUT_NEW_PRESSES) == 0x4000 && !work->slideLeft && !work->slideRight && !work->handDelay) {
        work->insertCoins = 0;
        if (work->selection == 5) {
            Motion(ryo, 0x2a03, 85, 1.8f, 0x80000000);
            Pose(hand, handRelax, 4);
            work->selection = 4;
            work->handDelay = 24;
            work->state = 1;
            Change(Main);
            HLib::SetupTaskDelay(24);
        } else if (work->selection) {
            work->slideLeft = 1;
            --work->selection;
        }
        if (work->selection == 2)
            Pose(hand, handButton, 8);
        work->handDelay = 8;
    }
    if (GetCurrentControlInput(INPUT_NEW_PRESSES) == 0x8000 && !work->slideLeft && !work->slideRight && !work->handDelay) {
        work->insertCoins = 0;
        if (work->selection == 4 && work->wager) {
            work->selection = 5;
            work->state = 1;
            Change(Main);
        }
        if (work->selection < 4) {
            work->slideRight = 1;
            ++work->selection;
        }
        if (work->selection == 3)
            Pose(hand, handRelax, 8);
        work->handDelay = 8;
    }
    if (work->slideLeft) {
        Vector3 position;
        EV_GetCharaPosition(hand, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
        const float step = handSlide[work->slideLeft - 1];
        position.x -= step;
        if (work->selection == 2)
            position.z += step * 0.25f;
        EV_AT_SetPos(hand, EventTransformFlags::AllAxes, position);
        if (work->selection == 2) {
            Vector3i angles;
            GetCharacterHandRotation(ctrlGetCharaByName(hand), 0, &angles);
            angles.x += static_cast<int>((handTurn[work->slideLeft - 1] * 8192.0f) / 45.0f);
            angles.y += static_cast<int>(((handTurn[work->slideLeft - 1] * 3.0f) * 8192.0f) / 45.0f);
            HandRotation(hand, angles);
        }
        if (++work->slideLeft > 8) {
            work->slideLeft = 0;
            if (GetCurrentControlInput(INPUT_HELD) == 0x4000)
                ShiftLeft(work);
        }
    }
    if (work->slideRight) {
        Vector3 position;
        EV_GetCharaPosition(hand, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
        const float step = handSlide[work->slideRight - 1];
        position.x += step;
        if (work->selection == 3)
            position.z -= step * 0.25f;
        EV_AT_SetPos(hand, EventTransformFlags::AllAxes, position);
        if (work->selection == 3) {
            Vector3i angles;
            GetCharacterHandRotation(ctrlGetCharaByName(hand), 0, &angles);
            angles.x -= static_cast<int>((handTurn[work->slideRight - 1] * 8192.0f) / 45.0f);
            angles.y -= static_cast<int>(((handTurn[work->slideRight - 1] * 3.0f) * 8192.0f) / 45.0f);
            HandRotation(hand, angles);
        }
        if (++work->slideRight > 8) {
            work->slideRight = 0;
            if (GetCurrentControlInput(INPUT_HELD) == 0x8000)
                ShiftRight(work);
        }
    }
    if (!work->statusTimer && GetBattleDataConfig(1, eventButton) && GetBattleDataConfig(2, eventButton) && !work->handDelay) {
        switch (work->selection) {
        case 0:
        case 1:
        case 2: {
            constexpr HLib::TaskCallback lights[]{ButtonLampPayOut, ButtonLampBet, ButtonLampStart};
            constexpr HLib::TaskCallback actions[]{PayOut, Bet, StartButton};
            auto *task = HLib::EnqueueTaskWithoutParameter(lights[work->selection], 4, 0x0b, eventToken.name);
            HLib::SetupTimedTask(task, 3);
            Pose(hand, handPress, 4);
            Change(actions[work->selection]);
            HLib::SetupTaskDelay(work->selection ? 4 : 5);
            break;
        }
        case 3:
            if (!work->wager)
                ClearWinningLamps(work);
            if (work->insertCoins > 0) {
                work->insertCoins -= work->denomination;
                BeginInsert(false);
            } else if (work->coins > 0)
                Change(SelectCoin);
            break;
        case 4:
            Change(SelectMoney);
            break;
        case 5:
            Change(PullLever);
            break;
        default:
            break;
        }
    }
    if (GetBattleDataConfig(1, cancelButton) && GetBattleDataConfig(2, cancelButton) && !work->handDelay) {
        EV_DisableCharacterDisplay(ryo);
        Camera(3010);
        EV_PlayDialogue("0112A027");
        work->authorState = 2;
        Change(AuthorStart);
        HLib::SetupTaskDelay(40);
    }
    if (!work->statusTimer && GetBattleDataConfig(1, informationButton) && GetBattleDataConfig(2, informationButton)) {
        const int total = work->credits + work->coins + work->wager;
        work->statusTimer = 120;
        AnimateMoneyAmount(total, total, 1);
    }
    if (work->statusTimer)
        --work->statusTimer;
    if (work->handDelay > 0)
        --work->handDelay;
    if (work->insertCoins == 5 * work->denomination) {
        work->insertCoins -= work->denomination;
        BeginInsert(false);
    }
    if (cashToInsert > 0) {
        cashToInsert -= 5;
        BeginInsert(true);
    }
    if (!work->slideLeft && !work->slideRight && !work->handDelay && !work->statusTimer && !shenGetMinutesUntilNextFrameMinute()) {
        Change(AuthorStart);
        work->authorState = 9;
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1PayOut(void *data) {
    Slt1Work *work = data;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetSound(0x143, 0);
    if (work->credits) {
        FTBL.EV_DisableCharacterDisplay(HAND);
#else
    if (work->credits || work->wager) {
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('T', 'E', '_', 'R'));
#endif
        Slt1Lamp(1, 0);
        Slt1Lamp(2, 0);
        Slt1Lamp(3, 0);
        Slt1Lamp(4, 0);
        Slt1Lamp(5, 0);
        work->winningLines = 0;
        work->credits += work->wager;
        work->wager = 0;
        work->previousWager = 0;
        EVT_AT_SetSound(0x143, 0);
        EVT_AT_SetSound(0x147, 10);
        EVT_AT_SetCam(3060, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(Slt1AuthorStart);
        Slt1CoinDisplay(work);
        if (work->credits < 5) {
            EVT_AT_SetSound(0x148, 25);
            Queue_EVT_AT_PlayDynamix(SHEN_NAME4('P', 'C', '0', '1'), "ST01", 2.0f, 32.0f, 1, slt1CashParts, 2.0f, 0);
            FTBL.HLib_SetupTimedTask(work->task, 40);
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('P', 'C', '0', '1'));
        } else if (work->credits < 15) {
            EVT_AT_SetSound(0x148, 40);
            Queue_EVT_AT_PlayDynamix(SHEN_NAME4('P', 'C', '1', '0'), "ST10", 2.0f, 68.0f, 10, slt1CashParts, 2.0f, 0);
            FTBL.HLib_SetupTimedTask(work->task, 70);
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('P', 'C', '1', '0'));
        } else if (work->credits < 40) {
            EVT_AT_SetSound(0x148, 50);
            Queue_EVT_AT_PlayDynamix(SHEN_NAME4('P', 'C', '3', '0'), "ST30", 2.0f, 82.0f, 30, slt1CashParts, 2.0f, 0);
            FTBL.HLib_SetupTimedTask(work->task, 90);
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('P', 'C', '3', '0'));
        } else {
            EVT_AT_SetSound(0x148, 100);
            Queue_EVT_AT_PlayDynamix(SHEN_NAME4('P', 'C', '5', '0'), "ST50", 2.0f, 160.0f, 50, slt1CashParts, 2.0f, 0);
            FTBL.HLib_SetupTimedTask(work->task, 160);
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('P', 'C', '5', '0'));
        }
        work->coins += work->credits;
        work->credits = 0;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->handActive = 0;
#endif
        work->authorState = 1;
    } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandButton, 4);
        work->state = 2;
#else
        EVT_AT_SetSound(0x143, 0);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'E', '_', 'R')), 0, slt1HandButton, 4);
        work->state = 1;
#endif
        FTBL.HLib_SetCurrentTaskTo(Slt1Main);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.HLib_SetupTaskDelay(4);
#endif
    }
}
#else
void PayOut(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    if (!work->credits && !work->wager) {
        Loop3DSoundEffect(0x143);
        Pose(hand, handButton, 4);
        work->state = 1;
        Change(Main);
        HLib::SetupTaskDelay(4);
        return;
    }
    EV_DisableCharacterDisplay(hand);
    for (int i = 1; i <= 5; ++i)
        Lamp(i, 0);
    work->credits += work->wager;
    work->wager = 0;
    work->previousWager = 0;
    work->winningLines = 0;
    Loop3DSoundEffect(0x143);
    EVT_AT_SetSound(0x147, 10);
    Camera(3060);
    Change(AuthorStart);
    CoinDisplay(work);
    int index, count, delay;
    float soundDelay, end;
    if (work->credits < 5) {
        index = 0;
        count = 1;
        delay = 40;
        soundDelay = 25;
        end = 32;
    } else if (work->credits < 15) {
        index = 1;
        count = 10;
        delay = 70;
        soundDelay = 40;
        end = 68;
    } else if (work->credits < 40) {
        index = 2;
        count = 30;
        delay = 90;
        soundDelay = 50;
        end = 82;
    } else {
        index = 3;
        count = 50;
        delay = 160;
        soundDelay = 100;
        end = 160;
    }
    EVT_AT_SetSound(0x148, static_cast<int>(soundDelay));
    const char *resources[]{"ST01", "ST10", "ST30", "ST50"};
    auto *task = HLib::EnqueueTaskWithParameter(EVT_AT_PlayDynamix_Callback, 6, 0x0b, sizeof(EventPlayDynamics), eventToken);
    RegisterEventTask(task);
    auto *request = static_cast<EventPlayDynamics *>(HLib::GetTaskParameter(task));
    request->character = payoutDisplays[index];
    request->resource = resources[index];
    request->parts = cashParts;
    request->trackCount = count;
    request->reserved14 = 0x40000000U;
    request->endFrame = end;
    request->frameStep = 2;
    request->currentFrame = 2;
    request->delay = 0;
    HLib::SetupTimedTask(work->task, delay);
    EV_EnableCharacterDisplay(payoutDisplays[index]);
    work->coins += work->credits;
    work->credits = 0;
    work->handActive = 0;
    work->authorState = 1;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1Bet(void *data) {
    Slt1Work *work = data;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'E', 'V'));
    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'C', 'C'));
    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'M', 'T'));
#endif
    if (work->credits >= work->denomination && work->wager < 5 * work->denomination) {
        if (!work->wager) {
            Slt1Lamp(1, 0);
            Slt1Lamp(2, 0);
            Slt1Lamp(3, 0);
            Slt1Lamp(4, 0);
            Slt1Lamp(5, 0);
            work->winningLines = 0;
            work->previousWager = 0;
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetSound(0x13b, 0);
        EVT_AT_SetSound(0x142, 10);
#else
        EVT_AT_SetSound(0xd75, 0);
#endif
        work->credits -= work->denomination;
        work->wager += work->denomination;
        work->previousWager = work->wager;
        Slt1Lamp(work->wager / work->denomination, 1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    } else
        EVT_AT_SetSound(0x143, 0);
    if (work->credits < work->denomination && work->wager / work->denomination < 5) {
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandButton, 4);
        FTBL.HLib_SetCurrentTaskTo(Slt1AuthorStart);
        EVT_AT_MoneyUI(100, 0, 5, 0);
        work->authorState = 6;
#endif
    } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandButton, 4);
        work->state = 2;
#else
        EVT_AT_SetSound(0x143, 0);
    }
    if (work->credits < work->denomination && work->wager / work->denomination < 5) {
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, slt1HandButton, 4);
        if (work->coins < work->denomination) {
            if (FTBL.GetPlayerStat(2) > 4) {
                EVT_AT_MoneyUI(100, 0, 5, 0);
                work->handActive = 0;
                work->authorState = 6;
                FTBL.HLib_SetCurrentTaskTo(Slt1AuthorStart);
            } else {
                FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, slt1HandButton, 4);
                work->state = 1;
                FTBL.HLib_SetCurrentTaskTo(Slt1Main);
            }
        } else {
            EVT_AT_SetSound(0x143, 0);
            work->state = 1;
            FTBL.HLib_SetCurrentTaskTo(Slt1Main);
        }
    } else {
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, slt1HandButton, 4);
        work->state = 1;
#endif
        FTBL.HLib_SetCurrentTaskTo(Slt1Main);
    }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.HLib_SetupTaskDelay(4);
#endif
}
#else
// @verified - p
void Bet(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    if (work->credits < work->denomination || work->wager >= 5 * work->denomination)
        Loop3DSoundEffect(0x143);
    else {
        if (!work->wager)
            ClearWinningLamps(work);
        Loop3DSoundEffect(0xd75);
        work->wager += work->denomination;
        work->credits -= work->denomination;
        work->previousWager = work->wager;
        Lamp(work->wager / work->denomination, 1);
    }
    if (work->credits >= work->denomination || work->wager / work->denomination >= 5) {
        Pose(hand, handButton, 4);
        work->state = 1;
        Change(Main);
    } else {
        Pose(hand, handButton, 4);
        if (work->coins >= work->denomination) {
            Loop3DSoundEffect(0x143);
            work->state = 1;
            Change(Main);
        } else if (static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)) < 5) {
            Pose(hand, handButton, 4);
            work->state = 1;
            Change(Main);
        } else {
            SetMoneyRelatedUIElement(100, 0, 5);
            work->handActive = 0;
            work->authorState = 6;
            Change(AuthorStart);
        }
    }
    HLib::SetupTaskDelay(4);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1StartButton(void *data) {
    Slt1Work *work = data;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetSound(0x143, 10);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandButton, 4);
#else
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, slt1HandButton, 4);
#endif
    if (work->wager) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetSound(0x142, 0);
        FTBL.EV_DisableCharacterDisplay(HAND);
#else
        EVT_AT_SetSound(0x141, 0);
#endif
        work->drumState = 0;
        work->payout = 0;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->handActive = 0;
#endif
        FTBL.HLib_SetCurrentTaskTo(Slt1Main);
        work->state = 3;
    } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->state = 2;
#else
        EVT_AT_SetSound(0x143, 0);
        work->state = 1;
#endif
        FTBL.HLib_SetCurrentTaskTo(Slt1Main);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.HLib_SetupTaskDelay(4);
#endif
    }
}
#else
void StartButton(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    Pose(hand, handButton, 4);
    if (work->wager) {
        Loop3DSoundEffect(0x141);
        work->drumState = 0;
        work->payout = 0;
        work->handActive = 0;
        Change(Main);
        work->state = 3;
    } else {
        Loop3DSoundEffect(0x143);
        work->state = 1;
        Change(Main);
        HLib::SetupTaskDelay(4);
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1SelectCoin(void *data) {
    Slt1Work *work = data;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (work->coins) {
        FTBL.EV_EnableCharacterDisplay(RYO);
        FTBL.EV_DisableCharacterDisplay(HAND);
        EVT_AT_SetCam(3070, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
        EVT_AT_SetPos(RYO, SLT1_SLOT, 0.32f, -0.05f, 0.9f, 0);
        EVT_AT_SetAngY(RYO, SLT1_SLOT, 0.0f, 0);
        EVT_AT_SetMot(RYO, 0x2a0a, 0.0f, 1.6f, 0x40000000, 0);
        FTBL.HLib_SetCurrentTaskTo(Slt1PullLever);
        FTBL.HLib_SetupTimedTask(work->task, 60);
    } else {
        work->state = 2;
        FTBL.HLib_SetCurrentTaskTo(Slt1Main);
    }
#else
    FTBL.EV_EnableCharacterDisplay(SLT1_RYO);
    FTBL.EV_DisableCharacterDisplay(SLT1_HAND);
    EVT_AT_SetCam(3070, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
    EVT_AT_SetPos(SLT1_RYO, SLT1_SLOT, 0.32f, -0.05f, 0.9f, 0);
    EVT_AT_SetAngY(SLT1_RYO, SLT1_SLOT, 0.0f, 0);
    EVT_AT_SetMot(SLT1_RYO, 0x2a0a, 0.0f, 1.6f, 0x40000000, 0);
    EVT_AT_SetSound(0x149, 40);
    work->state = 1;
    work->selection = 3;
    if (work->coins >= 5 * work->denomination)
        work->insertCoins = 5 * work->denomination;
    else
        work->insertCoins = work->coins;
    work->handActive = 0;
    FTBL.HLib_SetCurrentTaskTo(Slt1Main);
    FTBL.HLib_SetupTimedTask(work->task, 60);
#endif
}
#else
void SelectCoin(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    EV_EnableCharacterDisplay(ryo);
    EV_DisableCharacterDisplay(hand);
    Camera(3070);
    Place(ryo, slot, coinPosition);
    Turn(ryo, slot, 0);
    Motion(ryo, 0x2a0a, 0, 1.6f);
    EVT_AT_SetSound(0x149, 40);
    work->state = 1;
    work->selection = 3;
    work->handActive = 0;
    work->insertCoins = work->coins < 5 * work->denomination ? work->coins : 5 * work->denomination;
    Change(Main);
    HLib::SetupTimedTask(work->task, 60);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1SelectMoney(void *data) {
    Slt1Work *work = data;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EnableCharacterDisplay(RYO);
    EVT_AT_SetCam(3030, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
    EVT_AT_MoneyUI(100, 0, 5, 0);
    work->authorState = 6;
#else
    if (FTBL.GetPlayerStat(2) > 4) {
        FTBL.DebugLogToFileRemoved("comecome2!!\n");
        EVT_AT_MoneyUI(100, 0, 5, 0);
        work->authorState = 6;
        work->handActive = 0;
        EVT_AT_SetCam(3030, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('R', 'Y', 'O', '_'));
    } else {
        work->authorState = 8;
    }
#endif
    FTBL.HLib_SetCurrentTaskTo(Slt1AuthorStart);
}
#else
// @verified - p
void SelectMoney(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    if (static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)) < 5)
        work->authorState = 8;
    else {
        SetMoneyRelatedUIElement(100, 0, 5);
        work->authorState = 6;
        work->handActive = 0;
        Camera(3030);
        EV_EnableCharacterDisplay(ryo);
    }
    Change(AuthorStart);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1PullLever(void *data) {
    Slt1Work *work = data;
    Vector3 position;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Vector3i rotation, handRotation;
    EVT_AT_SetPos(RYO, SLT1_SLOT, 0.32f, 0.0f, 0.82f, 0);
    EVT_AT_SetAngY(RYO, SLT1_SLOT, 0.0f, 0);
    EVT_AT_SetCam(3010, SLT1_SLOT, SLT1_SLOT, 0, 0, 0);
    FTBL.EV_EnsureCharacterDraw(HAND);
    FTBL.EV_EnableCharacterDisplay(HAND);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(HAND), 0, slt1HandRelax, 0);
    handRotation.x = 49152;
    handRotation.y = 1456;
    handRotation.z = 5461;
    FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(HAND), 0, 21, &handRotation);
    FTBL.EV_DisableCharacterDisplay(RYO);
    position.x = 0.289f;
    position.y = 1.185f;
    position.z = 0.83f;
    FTBL.EV_AT_SetPos(HAND, 0x38000000, &position);
#else
    Vector3i rotation;
    if (!slt1LeverFrame) {
        EVT_AT_SetMot(SLT1_RYO, 0x2a03, 40.0f, 1.8f, 0x40000000, 0);
        EVT_AT_SetSound(0x146, 0);
        work->drumState = 0;
        work->payout = 0;
        work->handActive = 0;
    }
#endif
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_AT_SetAngY_0(HAND, 0x38000000, &rotation, 0);
    work->insertCoins = 0;
    slt1CoinInsertFrame = 1;
    FTBL.HLib_SetCurrentTaskTo(Slt1InsertCoin);
#else
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    if ((unsigned char)slt1LeverFrame < 2) {
        rotation.x -= 218.400009f;
        position.y = 0.0f;
    }
    if ((unsigned char)(slt1LeverFrame - 2) < 2) {
        rotation.x += 109.200005f;
        position.y = 0.0f;
    }
    if ((unsigned char)(slt1LeverFrame - 4) < 2) {
        rotation.x += 436.800018f;
        position.y = 0.0f;
    }
    if ((unsigned char)(slt1LeverFrame - 6) < 2) {
        rotation.x += 1310.40002f;
        position.y = -0.00780000025f;
    }
    if ((unsigned char)(slt1LeverFrame - 8) < 2) {
        rotation.x += 982.800049f;
        position.y = -0.0102000013f;
    }
    if ((unsigned char)(slt1LeverFrame - 10) < 2) {
        rotation.x += 218.400009f;
        position.y = -0.00600000005f;
    }
    if ((unsigned char)(slt1LeverFrame - 12) < 2) {
        rotation.x -= 218.400009f;
        position.y = 0.00540000014f;
    }
    if ((unsigned char)(slt1LeverFrame - 14) < 2) {
        rotation.x -= 436.800018f;
        position.y = 0.00900000054f;
    }
    if ((unsigned char)(slt1LeverFrame - 16) < 2) {
        rotation.x -= 1092.0f;
        position.y = 0.00960000046f;
    }
    if ((unsigned char)(slt1LeverFrame - 18) < 2) {
        rotation.x -= 1092.0f;
        position.y = 0.0f;
    }
    FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, -66, &position, &rotation, 1);
    if (++slt1LeverFrame == 30) {
        work->state = 3;
        work->selection = 1;
        FTBL.HLib_SetCurrentTaskTo(Slt1Main);
        slt1LeverFrame = 0;
    }
#endif
}
#else
void PullLever(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    if (!leverFrame) {
        Motion(ryo, 0x2a03, 40, 1.8f);
        Loop3DSoundEffect(0x146);
        work->drumState = 0;
        work->payout = 0;
        work->handActive = 0;
    }
    constexpr int turns[]{-218, 109, 436, 1310, 982, 218, -218, -436, -1092, -1092};
    Vector3 position{};
    Vector3i rotation{leverFrame >= 0 && leverFrame < 20 ? turns[leverFrame / 2] : 0, 0, 0};
    EV_scenApplyPosOrRotToPartOf(slot, 0xffbe, &position, &rotation, EventCharacterPartTransformMode::Relative);
    if (++leverFrame == 30) {
        work->state = 3;
        work->selection = 1;
        Change(Main);
        leverFrame = 0;
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1InsertCoin(void *data) {
    Slt1Work *work = data;
    Vector3i rotation;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    float turn[2][8] = {{1, 4, 3, -1, -2, -2, -2, -1}, {-2, -8, -6, 2, 4, 4, 4, 2}};
    int count;
    signed char *frame;
    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'E', 'V'));
    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'C', 'C'));
    if (FTBL.GetBattleDataConfig(1, SHEN_NAME4('B', 'T', 'E', 'V')) && FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'E', 'V')) && !slt1CoinInsertFrame) {
        ++work->insertCoins;
        slt1CoinInsertFrame = 1;
#else
    float turns[16] = {1, 4, 3, -1, -2, -2, -2, -1, -2, -8, -6, 2, 4, 4, 4, 2};
    if (!slt1CoinInsertFrame)
        return;
    ((void (*)(void *, int, Vector3i *))FTBL.imgmGetPosXYZ)(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, &rotation);
    rotation.y += (unsigned short)((turns[slt1CoinInsertFrame - 1] * 8192.0f) / 45.0f);
    FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, 21, &rotation);
    ++slt1CoinInsertFrame;
    if (slt1CoinInsertFrame > 8) {
        slt1CoinInsertFrame = 0;
        work->state = 1;
        FTBL.HLib_SetCurrentTaskTo(Slt1Main);
#endif
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!(frame = &slt1CoinInsertFrame, *frame)) {
        count = work->insertCoins;
    } else {
        ((void (*)(void *, int, Vector3i *))FTBL.imgmGetPosXYZ)(FTBL.ctrlGetCharaByName(HAND), 0, &rotation);
        rotation.y += ((int)((turn[0][*frame - 1] * 8192.0f) / 45.0f) & 0xffff);
        rotation.z += ((int)((turn[1][*frame - 1] * 8192.0f) / 45.0f) & 0xffff);
        if (rotation.y > 1456)
            rotation.y = 1456;
        if (rotation.z < 2548)
            rotation.y = 2548;
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(HAND), 0, 21, &rotation);
        ++slt1CoinInsertFrame;
        if (slt1CoinInsertFrame > 8)
            slt1CoinInsertFrame = 0;
        if (slt1CoinInsertFrame == 5) {
            int remaining;
            if (work->coins >= work->denomination) {
                if (work->wager < 5 * work->denomination) {
                    work->wager += work->denomination;
                    remaining = work->coins - work->denomination;
                } else {
                    work->credits += work->denomination;
                    remaining = work->coins - work->denomination;
                }
#else
    if (slt1CoinInsertFrame == 5) {
        if (work->coins >= work->denomination) {
            if (work->wager < 5 * work->denomination) {
                work->wager += work->denomination;
                work->coins -= work->denomination;
                Slt1Lamp(work->wager / work->denomination, 1);
#endif
            } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                work->credits += work->coins;
                remaining = 0;
#else
                work->credits += work->denomination;
                work->coins -= work->denomination;
#endif
            }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            work->coins = remaining;
            EVT_AT_SetSound(0x13a, 0);
#else
        } else {
            work->credits += work->coins;
            work->coins = 0;
#endif
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        count = work->insertCoins;
    }
    if (count > 4 || !work->coins ||
        (FTBL.GetBattleDataConfig(1, SHEN_NAME4('B', 'T', 'C', 'C')) && FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'C', 'C')))) {
        work->authorState = 10;
        FTBL.HLib_SetCurrentTaskTo(Slt1AuthorStart);
#else
        EVT_AT_SetSound(0x151, 0);
#endif
    }
}
#else
void InsertCoin(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    if (!coinInsertFrame)
        return;
    InsertHand(coinInsertFrame);
    if (++coinInsertFrame >= 9) {
        coinInsertFrame = 0;
        work->state = 1;
        Change(Main);
    }
    if (coinInsertFrame == 5) {
        if (work->coins < work->denomination) {
            work->credits += work->coins;
            work->coins = 0;
        } else if (work->wager >= 5 * work->denomination) {
            work->credits += work->denomination;
            work->coins -= work->denomination;
        } else {
            work->wager += work->denomination;
            work->coins -= work->denomination;
            Lamp(work->wager / work->denomination, 1);
        }
        Loop3DSoundEffect(0x151);
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Slt1InsertMoney(void *data) {
    Slt1Work *work = data;
    Vector3i rotation;
    float turns[16] = {1, 4, 3, -1, -2, -2, -2, -1, -2, -8, -6, 2, 4, 4, 4, 2};
    if (slt1MoneyInsertFrame) {
        ((void (*)(void *, int, Vector3i *))FTBL.imgmGetPosXYZ)(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, &rotation);
        rotation.y += (unsigned short)((turns[slt1MoneyInsertFrame - 1] * 8192.0f) / 45.0f);
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(SLT1_HAND), 0, 21, &rotation);
        ++slt1MoneyInsertFrame;
        if (slt1MoneyInsertFrame > 8) {
            slt1MoneyInsertFrame = 0;
            work->state = 1;
            FTBL.HLib_SetCurrentTaskTo(Slt1Main);
            if (!slt1CashToInsert)
                work->handDelay = 0;
        }
        if (slt1MoneyInsertFrame == 5) {
            work->credits += 20;
            EVT_AT_SetSound(0x151, 0);
        }
    }
    if (work->credits > 99999999)
        work->credits = 99999999;
}
#endif
#else
void InsertMoney(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    if (moneyInsertFrame) {
        InsertHand(moneyInsertFrame);
        if (++moneyInsertFrame >= 9) {
            moneyInsertFrame = 0;
            work->state = 1;
            Change(Main);
            if (!cashToInsert)
                work->handDelay = 0;
        }
        if (moneyInsertFrame == 5) {
            work->credits += 20;
            Loop3DSoundEffect(0x151);
        }
    }
    if (work->credits >= 100000000)
        work->credits = 99999999;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1CoinDisplay(Slt1Work *work) {
    if (!work->coins) {
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '0', '1', '1'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '0', '2', '0'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '1', '0', '0'));
    } else if (work->coins < 15) {
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('C', '0', '1', '1'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '0', '2', '0'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '1', '0', '0'));
    } else if (work->coins < 50) {
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '0', '1', '1'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('C', '0', '2', '0'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '1', '0', '0'));
    } else {
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '0', '1', '1'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', '0', '2', '0'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('C', '1', '0', '0'));
    }
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('P', 'C', '0', '1'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('P', 'C', '1', '0'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('P', 'C', '3', '0'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('P', 'C', '5', '0'));
}
#else
void CoinDisplay(Slt1Work *work) {
    if (!work->coins) {
        EV_DisableCharacterDisplay(coinDisplays[0]);
        EV_DisableCharacterDisplay(coinDisplays[1]);
        EV_DisableCharacterDisplay(coinDisplays[2]);
    } else if (work->coins < 15) {
        EV_EnableCharacterDisplay(coinDisplays[0]);
        EV_DisableCharacterDisplay(coinDisplays[1]);
        EV_DisableCharacterDisplay(coinDisplays[2]);
    } else if (work->coins < 50) {
        EV_DisableCharacterDisplay(coinDisplays[0]);
        EV_EnableCharacterDisplay(coinDisplays[1]);
        EV_DisableCharacterDisplay(coinDisplays[2]);
    } else {
        EV_DisableCharacterDisplay(coinDisplays[0]);
        EV_DisableCharacterDisplay(coinDisplays[1]);
        EV_EnableCharacterDisplay(coinDisplays[2]);
    }
    for (auto name : payoutDisplays)
        EV_DisableCharacterDisplay(name);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1Lamp(signed char part, int enabled) {
    Vector3 scale;
    if (enabled) {
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
    } else {
        scale.x = 0.0f;
        scale.y = 0.0f;
        scale.z = 0.0f;
    }
    switch (part - 1) {
    case 0:
        FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, 182, &scale, 0, 3);
        break;
    case 1:
        FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, 183, &scale, 0, 3);
        break;
    case 2:
        FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, 184, &scale, 0, 3);
        break;
    case 3:
        FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, 185, &scale, 0, 3);
        break;
    case 4:
        FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, 186, &scale, 0, 3);
        break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 9:
        FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, 192, &scale, 0, 3);
        break;
    case 10:
        FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, 193, &scale, 0, 3);
        break;
    case 11:
        FTBL.scenApplyPosOrRotToChildId(SLT1_SLOT, 194, &scale, 0, 3);
        break;
    default:
        if (enabled)
            FTBL.DebugLogToFileRemoved("RequestLampActionON[%d]\n", part - 1);
        else
            FTBL.DebugLogToFileRemoved("RequestLampActionOFF[%d]\n", part - 1);
        FTBL.EventAssertNullsub("./src/et_SLT1_pa.c", 1215 + SLT1_AUTHORED_LINE_OFFSET);
        break;
#endif
    }
}
#else
void Lamp(std::int8_t index, std::int32_t enabled) {
    std::uint16_t part;
    switch (index) {
    case 1:
        part = 182;
        break;
    case 2:
        part = 183;
        break;
    case 3:
        part = 184;
        break;
    case 4:
        part = 185;
        break;
    case 5:
        part = 186;
        break;
    case 10:
        part = 192;
        break;
    case 11:
        part = 193;
        break;
    case 12:
        part = 194;
        break;
    default:
        return;
    }
    const float value = enabled ? 1.0f : 0.0f;
    Vector3 scale{value, value, value};
    EV_scenApplyPosOrRotToPartOf(slot, part, &scale, nullptr, EventCharacterPartTransformMode::Set);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1Prize(void *data) {
    Slt1Work *work = data;
    float reflector[4] = {1.0f, 0.3f, 0.3f, 0.3f};
    Vector3 scale = {0.5f, 0.5f, 0.5f};
    int index;
    switch (work->prizeState) {
    case 0:
        switch (g_currentMap) {
        case WES1:
            work->dealer = SHEN_NAME4('X', 'H', 'G', '_');
            break;
        case WEG0:
            work->dealer = SHEN_NAME4('G', 'S', 'T', '_');
            break;
        case QA22:
            work->dealer = SHEN_NAME4('A', 'G', 'N', '_');
            break;
        }
        switch (work->denomination) {
        case 1:
            work->prize = SHEN_NAME4('K', 'H', '0', '1');
            break;
        case 5:
            work->prize = SHEN_NAME4('K', 'H', '0', '5');
            break;
        case 10:
            work->prize = SHEN_NAME4('K', 'H', '1', '0');
            break;
        case 20:
            work->prize = SHEN_NAME4('K', 'H', '2', '0');
            break;
        }
        slt1PrizeDenomination = work->denomination;
        FTBL.CheckWarmStartNpcRoute(work->dealer);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf003, 0);
        work->prizeState = 1;
        break;
    case 1:
        if (FTBL.ForceLoadNpc(work->dealer)) {
            float zero;
            FTBL.SetScenarioReflectorBoardValues(work->dealer, reflector);
            FTBL.SetRefBoardParamsForCharaById(work->dealer, 1);
            FTBL.SetRefBoardParamsForCharaById(work->dealer, 1);
            FTBL.EV_SetCharacterAlphaEnabled(work->dealer, 0);
            do {
                FTBL.EV_SetCharaControllerFlags(work->dealer, 2, 0);
                FTBL.EV_SetCharaControllerFlags(work->dealer, 3, 0);
            } while (0);
            EVT_AT_SetPos(work->dealer, RYO, -0.77f, zero = 0.0f, 0.5f, 0);
            EVT_AT_SetAngY(work->dealer, RYO, 300.0f, 0);
            EVT_AT_SetPoint(work->dealer, RYO, 5, 1, 0, 0, 0, 0x80000000);
            FTBL.EV_EnsureCharacterDraw(PRIZE_HAND);
            EVT_AT_SetPos(PRIZE_HAND, RYO, zero, 1.4f, zero, 0);
            EVT_AT_SetAngY(PRIZE_HAND, RYO, 145.0f, 0);
            EVT_AT_CharaDisp(PRIZE_HAND, 0, 1);
            FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(PRIZE_HAND), 0, 21, &slt1PrizeHandRotation);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(PRIZE_HAND), 0, slt1HandPrize, 0);
            FTBL.mtwkSetMotionworkScale3(work->prize, &scale);
            EVT_AT_SetPos(work->prize, PRIZE_HAND, 0.15f, -0.12f, -0.425f, 0);
            EVT_AT_SetAngY(work->prize, PRIZE_HAND, zero, 0);
            EVT_AT_CharaDisp(work->prize, 0, 1);
            FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(work->dealer));
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_AT_SetFaceLooks(RYO, 13, 10, 1.0f, 0);
#endif
            EVT_AT_SetFaceLooks(work->dealer, 13, 10, 1.0f, 0);
            work->prizeState = 2;
        }
        break;
    case 2: {
        HLibTask *grant;
        int delay;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        for (index = 0; index < 256; ++index)
            FTBL.SetLightEntryIndex(index, 1);
        switch (g_currentMap) {
        case WES1:
            FTBL.SetObjectFlagByIndex(2, 0);
            FTBL.AssignLightParams(1, 1);
            FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
            FTBL.PushGlobalLightingProgram();
            break;
        case WEG0:
            FTBL.SetObjectFlagByIndex(7, 0);
            FTBL.AssignLightParams(1, 1);
            FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
            FTBL.AssignLightProgram(2);
            FTBL.AssignLightProgram(3);
            FTBL.AssignLightProgram(4);
            FTBL.AssignLightProgram(5);
            FTBL.AssignLightProgram(6);
            break;
        case QA22:
            FTBL.DebugLogToFileRemoved("SetLight\n");
            FTBL.SetObjectFlagByIndex(1, 0);
            FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '1'));
            FTBL.PushGlobalLightingProgram();
            break;
        }
        FTBL.SetupLightConfig();
        FTBL.CheckIsArgEquZero(1, 1);
        EVT_AT_CharaDisp(RYO, 0, 0);
#endif
        delay = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_CharaDisp(RYO, delay, 0);
        if (g_currentMap == WEG0)
#else
        if (g_currentMap == WEG0) {
            EVT_AT_SetVoice("0112C010", delay);
#endif
            EVT_AT_SetMot(work->dealer, 0xf079, 0.0f, 1.0f, 0x40000000, delay);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        else
#else
        }
        if (g_currentMap == WES1) {
            EVT_AT_SetVoice("0112B011", delay);
#endif
            EVT_AT_SetMot(work->dealer, 0xf087, 0.0f, 1.0f, 0x40000000, delay);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        }
        if (g_currentMap == QA22) {
            EVT_AT_SetVoice("0112D003", delay);
            EVT_AT_SetMot(work->dealer, 0xf087, 0.0f, 1.0f, 0x40000000, delay);
        }
#endif
        EVT_AT_SetCam(5000, SLT1_SLOT, SLT1_SLOT, 0, 0, delay);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_RepeatCall(Slt1QueueMessage, (void *)"おめでとうございます。", delay, 1);
#endif
        delay = 40;
        EVT_AT_SetMot(RYO, 0xf022, 0.0f, 1.0f, 0x80000000, delay);
        EVT_AT_SetPoint(RYO, work->dealer, 5, 1, 0, delay, 0, 0x20000000);
        EVT_AT_SetPoint(work->dealer, RYO, 5, 1, 0, delay, 0, 0x20000000);
        delay = 80;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (g_currentMap == WEG0)
#else
        if (g_currentMap == WEG0) {
            EVT_AT_SetVoice("0112C003", delay);
#endif
            EVT_AT_SetMot(work->dealer, 0x2a11, 0.0f, 0.8f, 0x80000000, delay);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        else
#else
        }
        if (g_currentMap == WES1) {
            EVT_AT_SetVoice("0112B003", delay);
#endif
            EVT_AT_SetMot(work->dealer, 0x2a12, 0.0f, 0.8f, 0x80000000, delay);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        }
        if (g_currentMap == QA22) {
            EVT_AT_SetVoice("0112D004", delay);
            EVT_AT_SetMot(work->dealer, 0x2a12, 0.0f, 0.8f, 0x80000000, delay);
        }
#endif
        EVT_AT_SetCam(5005, SLT1_SLOT, SLT1_SLOT, 0, 0, delay);
        EVT_AT_SetPos(RYO, RYO, 0.0f, 0.0f, 0.0f, delay);
        EVT_AT_SetAngY(RYO, RYO, 90.0f, delay);
        EVT_AT_SetMot(RYO, 0x2a0f, 110.0f, 1.0f, 0x80000000, delay);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_RepeatCall(Slt1QueueMessage, (void *)"景品を差し上げます。＆どうぞお受け取りください。", delay, 1);
#endif
        EVT_AT_SetPoint(RYO, work->dealer, 5, 1, 0, delay, 0, 0x20000000);
        EVT_AT_SetPoint(work->dealer, RYO, 5, 1, 0, delay, 0, 0x10000000);
        EVT_AT_SetPoint(work->dealer, RYO, 5, 1, 0, delay + 40, 0, 0x20000000);
        delay = 160;
        EVT_AT_SetPos(RYO, RYO, 0.0f, 0.0f, 0.0f, delay);
        EVT_AT_SetAngY(RYO, RYO, -90.0f, delay);
        EVT_AT_CharaDisp(PRIZE_HAND, delay, 0);
        EVT_AT_CharaDisp(RYO, delay, 1);
        if (g_currentMap == WEG0)
            EVT_AT_SetMot(work->dealer, 0xf079, 0.0f, 1.0f, 0x40000000, delay);
        else
            EVT_AT_SetMot(work->dealer, 0xf087, 0.0f, 1.0f, 0x40000000, delay);
        EVT_AT_SetCam(5010, SLT1_SLOT, SLT1_SLOT, 0, 0, delay);
        EVT_AT_CharaDisp(work->prize, delay, 0);
        grant = FTBL.HLib_EnqueueTaskWithoutParameter(Slt1GrantPrize, 4, 11, TASK_EVNT);
        FTBL.HLib_SetupTimedTask(grant, delay);
        delay = 270;
        EVT_AT_SetPos(RYO, RYO, 0.0f, 0.0f, 0.0f, delay);
        EVT_AT_SetAngY(RYO, RYO, 90.0f, delay);
        EVT_AT_SetMot(RYO, 0x2a10, 0.0f, 1.0f, 0x40000000, delay);
        if (g_currentMap == WEG0)
            EVT_AT_SetMot(work->dealer, 0xf079, 0.0f, 1.0f, 0x40000000, delay);
        else
            EVT_AT_SetMot(work->dealer, 0xf087, 0.0f, 1.0f, 0x40000000, delay);
        EVT_AT_SetCam(5020, SLT1_SLOT, SLT1_SLOT, 0, 0, delay);
        EVT_AT_CharaDisp(PRIZE_HAND, delay, 1);
        EVT_AT_CharaDisp(work->prize, delay, 1);
        EVT_AT_CharaDisp(RYO, delay, 0);
        EVT_AT_CharaDisp(work->dealer, delay, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetVoice("0112A001", delay);
#endif
        EVT_AT_MenCtrl(10, 0, 0, 0, 0, 255, 0, 0, 0, delay + 70);
        EVT_AT_MenCtrl(10, 255, 0, 0, 0, 0, 0, 0, 0, delay + 80);
        EVT_AT_SetPos(RYO, RYO, 0.0f, 0.0f, 0.0f, delay + 80);
        EVT_AT_SetAngY(RYO, RYO, -90.0f, delay + 80);
        FTBL.HLib_SetupTaskDelay(delay + 80);
        work->prizeState = 3;
        break;
    }
    case 3:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetPoint(RYO, RYO, 5, 1, 0, 0, 0, 0x10000000);
#endif
        do {
            FTBL.EV_SetCharaControllerFlags(work->dealer, 2, 1);
            FTBL.EV_SetCharaControllerFlags(work->dealer, 3, 1);
        } while (0);
        FTBL.npcFree(work->dealer);
        FTBL.npcLockUnlock(work->dealer);
        FTBL.HLib_SetCurrentTaskTo(Slt1Main);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->selection = 1;
#endif
        work->state = 1;
        break;
    }
}
#else
void Prize(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    switch (work->prizeState) {
    case 0:
        switch (g_currentMap.name) {
        case SHEN_NAME(WEG0):
            work->dealer = SHEN_NAME(GST_);
            break;
        case SHEN_NAME(WES1):
            work->dealer = SHEN_NAME(XHG_);
            break;
        case SHEN_NAME(QA22):
            work->dealer = SHEN_NAME(AGN_);
            break;
        default:
            break;
        }
        switch (work->denomination) {
        case 1:
            work->prize = SHEN_NAME(KH01);
            break;
        case 5:
            work->prize = SHEN_NAME(KH05);
            break;
        case 10:
            work->prize = SHEN_NAME(KH10);
            break;
        case 20:
            work->prize = SHEN_NAME(KH20);
            break;
        default:
            break;
        }
        prizeDenomination = work->denomination;
        EV_CheckWarmStartNpcRoute(work->dealer);
        mtwkRequestMotion(scenFindMotionwork(ryo), 0xf003, MotionRegion::LowerBody);
        work->prizeState = 1;
        break;
    case 1:
        if (EV_ForceLoadNpc(work->dealer)) {
            SetScenarioReflectorBoardValues(work->dealer, &prizeReflector);
            EV_SetRefBoardParamsFor(work->dealer, 1);
            EV_SetRefBoardParamsFor(work->dealer, 1);
            EV_SetCharacterAlphaEnabled(work->dealer, false);
            Gravity(work->dealer, false);
            Place(work->dealer, ryo, dealerPosition);
            Turn(work->dealer, ryo, 300);
            Point(work->dealer, ryo, 0, 0x80000000U);
            EV_EnsureCharacterDraw(prizeHand);
            Place(prizeHand, ryo, Vector3{0, 1.4f, 0});
            Turn(prizeHand, ryo, 145);
            EV_DisableCharacterDisplay(prizeHand);
            HandRotation(prizeHand, prizeHandRotation);
            Pose(prizeHand, handPrize);
            const Vector3 scale{0.5f, 0.5f, 0.5f};
            mtwkSetMotionworkScale3(work->prize, &scale);
            Place(work->prize, prizeHand, prizePosition);
            Turn(work->prize, prizeHand, 0);
            EV_DisableCharacterDisplay(work->prize);
            FindMotionWork(ctrlGetCharaByName(work->dealer));
            SetHighModelAndFaceFlagsForChara(ctrlGetCharaByName(work->dealer), FacialExpressionId::Scheme, 10, 1);
            work->prizeState = 2;
        }
        break;
    case 2: {
        RestoreLights();
        EV_EnableCharacterDisplay(ryo);
        const bool flower = g_currentMap.name == SHEN_NAME(WEG0);
        if (flower) {
            EVT_AT_SetVoice("0112C010", 0); // @text EN: "Great." | JA: "おめでとさん。"
            Motion(work->dealer, 0xf079);
        }
        if (g_currentMap == AREA_WES1) {
            EVT_AT_SetVoice("0112B011", 0); // @text EN: "You're amazing." | JA: "すげえな、あんた。"
            Motion(work->dealer, 0xf087);
        }
        if (g_currentMap == AREA_QA22) {
            EVT_AT_SetVoice("0112D003", 0); // @text EN: "Great!" | JA: "おめでとうございます。"
            Motion(work->dealer, 0xf087);
        }
        EVT_AT_SetCam(5000, slot, slot, 0, 0, 0);
        Motion(ryo, 0xf022, 0, 1, 0x80000000U, 40);
        Point(ryo, work->dealer, 40, 0x20000000U);
        Point(work->dealer, ryo, 40, 0x20000000U);
        if (flower) {
            EVT_AT_SetVoice(
                "0112C003", 80); // @text EN: "Congratulations. Here's your prize.\nTake it." | JA: "兄ちゃんやるなぁ。\nほれ、景品だ。まあとっときなよ。"
            Motion(work->dealer, 0x2a11, 0, 0.8f, 0x80000000U, 80);
        }
        if (g_currentMap == AREA_WES1) {
            EVT_AT_SetVoice("0112B003", 80); // @text EN: "You're great. Here's the prize.\nKeep it." | JA: "あんた、すげえな。\n景品だ、とっときな。"
            Motion(work->dealer, 0x2a12, 0, 0.8f, 0x80000000U, 80);
        }
        if (g_currentMap == AREA_QA22) {
            EVT_AT_SetVoice("0112D004", 80); // @text EN: "I'll give you a prize.\nTake it." | JA: "景品を差し上げます。\nどうぞお受け取りください。"
            Motion(work->dealer, 0x2a12, 0, 0.8f, 0x80000000U, 80);
        }
        EVT_AT_SetCam(5005, slot, slot, 0, 0, 80);
        Place(ryo, ryo, Vector3{}, 80);
        Turn(ryo, ryo, 90, 80);
        Motion(ryo, 0x2a0f, 110, 1, 0x80000000U, 80);
        Point(ryo, work->dealer, 80, 0x20000000U);
        Point(work->dealer, ryo, 80, 0x10000000U);
        Point(work->dealer, ryo, 120, 0x20000000U);
        Place(ryo, ryo, Vector3{}, 160);
        Turn(ryo, ryo, -90, 160);
        EVT_AT_ObjectDisp_1(prizeHand, 160, 0);
        EVT_AT_ObjectDisp_1(ryo, 160, 1);
        Motion(work->dealer, flower ? 0xf079 : 0xf087, 0, 1, 0x40000000U, 160);
        EVT_AT_SetCam(5010, slot, slot, 0, 0, 160);
        EVT_AT_ObjectDisp_1(work->prize, 160, 0);
        auto *grant = HLib::EnqueueTaskWithoutParameter(GrantPrize, 4, 0x0b, eventToken.name);
        HLib::SetupTimedTask(grant, 160);
        Place(ryo, ryo, Vector3{}, 270);
        Turn(ryo, ryo, 90, 270);
        Motion(ryo, 0x2a10, 0, 1, 0x40000000U, 270);
        Motion(work->dealer, flower ? 0xf079 : 0xf087, 0, 1, 0x40000000U, 270);
        EVT_AT_SetCam(5020, slot, slot, 0, 0, 270);
        EVT_AT_ObjectDisp_1(prizeHand, 270, 1);
        EVT_AT_ObjectDisp_1(work->prize, 270, 1);
        EVT_AT_ObjectDisp_1(ryo, 270, 0);
        EVT_AT_ObjectDisp_1(work->dealer, 270, 0);
        EVT_AT_SetVoice("0112A001", 270); // @text EN: "Thanks." | JA: "ありがとう。"
        EVT_AT_MenCtrl(EventFilmControl{0, 10, 0, 0, 0, 0, 255, 0, 0, 0, 340});
        EVT_AT_MenCtrl(EventFilmControl{0, 10, 255, 0, 0, 0, 0, 0, 0, 0, 350});
        Place(ryo, ryo, Vector3{}, 350);
        Turn(ryo, ryo, -90, 350);
        HLib::SetupTaskDelay(350);
        work->prizeState = 3;
        break;
    }
    case 3:
        Point(ryo, ryo, 0, 0x10000000U);
        Gravity(work->dealer, true);
        EV_npcFree(work->dealer);
        EV_npcLockUnlock(work->dealer);
        Change(Main);
        work->selection = 1;
        work->state = 1;
        break;
    default:
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
void Slt1GrantPrize(void *data) {
    switch (slt1PrizeDenomination) {
    case 1:
        FTBL.AddInventoryItem(4144, 1, 1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        break;
    default:
#endif
        break;
    case 5:
        FTBL.AddInventoryItem(4153, 1, 1);
        break;
    case 10:
        FTBL.AddInventoryItem(4146, 1, 1);
        break;
    case 20:
        FTBL.AddInventoryItem(4145, 1, 1);
        break;
    }
    FTBL.HLib_DestroyCurrentTask();
}
#else
void GrantPrize(void *) {
    switch (prizeDenomination) {
    case 1:
        AddInventoryItem(4144, 1, 1);
        break;
    case 5:
        AddInventoryItem(4153, 1, 1);
        break;
    case 10:
        AddInventoryItem(4146, 1, 1);
        break;
    case 20:
        AddInventoryItem(4145, 1, 1);
        break;
    default:
        break;
    }
    HLib::DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Slt1ButtonLampPayOut(void *data) {
    if (!slt1PayOutLampFrame)
        Slt1Lamp(10, 1);
    if (++slt1PayOutLampFrame > 4) {
        Slt1Lamp(10, 0);
        FTBL.HLib_DestroyCurrentTask();
        slt1PayOutLampFrame = 0;
    }
}
#endif
#else
void ButtonLampPayOut(void *) {
    ButtonLamp(0);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Slt1ButtonLampBet(void *data) {
    if (!slt1BetLampFrame)
        Slt1Lamp(11, 1);
    if (++slt1BetLampFrame > 4) {
        Slt1Lamp(11, 0);
        FTBL.HLib_DestroyCurrentTask();
        slt1BetLampFrame = 0;
    }
}
#endif
#else
void ButtonLampBet(void *) {
    ButtonLamp(1);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Slt1ButtonLampStart(void *data) {
    if (!slt1StartLampFrame)
        Slt1Lamp(12, 1);
    if (++slt1StartLampFrame > 4) {
        Slt1Lamp(12, 0);
        FTBL.HLib_DestroyCurrentTask();
        slt1StartLampFrame = 0;
    }
}
#endif
#else
void ButtonLampStart(void *) {
    ButtonLamp(2);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Slt1AuthorExit(void *data) {
    Slt1Work *work = data;
    unsigned short delay = 0;
    if (!FTBL.shenGetMinutesUntilNextFrameMinute()) {
        FTBL.EV_PlayDialogue("0112A027");
        delay = 40;
    }
    work->state = 5;
    FTBL.HLib_SetCurrentTaskTo(Slt1Main);
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
#endif
#else
void AuthorExit(void *data) {
    auto *work = static_cast<Slt1Work *>(data);
    std::uint16_t delay = 0;
    if (!shenGetMinutesUntilNextFrameMinute()) {
        EV_PlayDialogue("0112A027");
        delay = 40;
    }
    work->state = 5;
    Change(Main);
    if (delay)
        HLib::SetupTaskDelay(delay);
}
#endif
#endif


#if defined(SHENMUE_EVENT_NATIVE_SLT1) && defined(SHENMUE_SLT1_AUTHOR) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Slt1QueueMessage(void *data) {
    const char *message = data;
    HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(Slt1MessageCallback, 4, 11, SHEN_NAME4('E', 'V', 'N', 'T'));
    FTBL.dbgPrintEventMessage(message);
    FTBL.HLib_SetupTimedTask(task, 80);
}

void Slt1MessageCallback(void *data) {
    FTBL.ctrlStopSubtitles();
    FTBL.HLib_DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_SLT1) && defined(SHENMUE_SLT1_AUTHOR)
#include "s2/areas/slt1_tables.hpp"
#endif

#if !defined(SHENMUE_EVENT_NATIVE_SLT1)
} // namespace
// @verified - p
void QueueSlt1(std::uintptr_t argument) {
    const auto *parameters = reinterpret_cast<const Slt1EnqueueParams *>(argument);
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Main, 5, 0x0b, sizeof(Slt1Work), TASK_SLT1);
    auto *work = static_cast<Slt1Work *>(HLib::GetTaskParameter(task));
    work->task = task;
    work->machine = parameters->machine;
    work->entry = parameters->entry;
    work->state = 0;
    work->credits = 0;
    work->wager = 0;
    work->previousWager = 0;
    work->payout = 0;
    work->stoppedReels = 0;
    work->bounce[0] = 0;
    work->bounce[1] = 0;
    work->bounce[2] = 0;
    work->forceJackpot = 0;
    work->celebration = 0;
    work->coins = 0;
    work->insertCoins = 0;
    work->denomination = sltBet[work->entry - 1];
    work->winningLines = 0;
    work->handActive = 0;
    work->statusTimer = 0;
    work->handDelay = 0;
    work->credits = static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::SegaCoins));
    SetPlayerGameFlags(PlayerGameFlagMode::SearchBlocked, reinterpret_cast<void *>(1));
    SetPlayerControlEnabled(0);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, CHAR_SLOT_EYE);
    AT_SetLocalBaseChara(CHAR_SLOT_EYE, slot);
    EV_SetNewSceneIndex();
    auto *fade = HLib::EnqueueTaskWithParameter(EVT_AT_MenCtrl_Callback, 6, 0x0b, sizeof(EventFilmControl), eventToken);
    RegisterEventTask(fade);
    *static_cast<EventFilmControl *>(HLib::GetTaskParameter(fade)) = {1, 16, 255, 0, 0, 0, 0, 0, 0, 0, 10};
    HLib::SetupTimedTask(fade, -1);
    Gravity(ryo, false);
    EV_SetCharacterAlphaEnabled(ryo, false);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("SLT1"), 0);
    EV_FreeAuthorPak(1, "0112");
    EV_LoadCutsceneFromCurrentScene("01120000");
    EV_EventSetUpHelpIcon_0(EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014) ? 0x94 : 0x1c, 0);
}
const ScriptAreaDefinition slt1ScriptDefinition{.areaId = SHEN_NAME(SLT1), .field04 = 0, .init = SlotInitializationNullsub, .main = QueueSlt1};
} // namespace shenmue::s2

#endif
