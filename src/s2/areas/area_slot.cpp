#include "s2/areas/area_slot.hpp"
#if !defined(SHENMUE_EVENT_NATIVE_SLOT)
#include "s2/areas/slot_tables.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_gameplay_queued.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/input.hpp"
#include "s2/load_title.hpp"
#include "s2/map_control.hpp"
#include "s2/model_component.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include <cstring>
namespace shenmue::s2 {

// @verified - p
void SlotInitializationNullsub() {
}
// @verified - p
void DebugFileLogNullsub(const char *, int, const char *, ...) {
}
// @verified - p
void DebugScreenLogNullsub(int, int, const char *, ...) {
}
namespace {
constexpr shen_name slot{SHEN_NAME(SLOT)}, ryo{SHEN_NAME(RYO_)}, drum{SHEN_NAME(DRUM)}, playerModel{SHEN_NAME(SLTT)}, invalid{0xffffffffU};
constexpr shen_name lampNames[]{SHEN_NAME(LMP0), SHEN_NAME(LMP1), SHEN_NAME(LMP2), SHEN_NAME(LMP3)};
constexpr shen_name eventToken{SHEN_NAME(EVNT)};
void Main(void *);
void Player(void *);
void Machine(void *);
void Drum(void *);
void Cylinder(void *);
void ReelLeft(void *);
void ReelMiddle(void *);
void ReelRight(void *);
void LampTop(void *);
void LampMiddle(void *);
void LampBottom(void *);
void AuthorStart(void *);
template <class T> T *Work(HLib::Task *task) {
    return static_cast<T *>(HLib::GetTaskParameter(task));
}
template <class T> T *Child(HLib::TaskCallback callback, HLib::Task *&task) {
    task = HLib::EnqueueTaskWithParameter(callback, 4, 0x0b, sizeof(T), eventToken);
    return Work<T>(task);
}
void ClearSubstate(std::int8_t &state, std::int8_t &phase, std::int8_t value) {
    state = value;
    phase = 0;
}
void Tick(std::int16_t &timer) {
    if (timer > 0)
        --timer;
}
void Gravity(bool enabled) {
    EV_SetCharaControllerFlags(ryo, 2, enabled ? NpcCharacterControllerState::Enabled : NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(ryo, 3, enabled ? NpcCharacterControllerState::Enabled : NpcCharacterControllerState::Disabled);
}


void Start(SlotRootWork *work);
void Reset(SlotRootWork *work);
void Exit(SlotRootWork *work);
void Main(void *data);
void InitializeSlotPlayer(SlotPlayerWork *work);
void Player(void *data);
void InitializeSlotMachine(SlotMachineWork *work);
void LowerSlotLamps(SlotMachineWork *work);
void AssignSlotWagerLamp(SlotMachineWork *work);
void ReadSlotWagerInput(SlotMachineWork *work);
void Machine(void *data);
int Symbol(const std::int8_t *strip, int reel, int stop, int delta);
std::uint16_t Payline(std::int16_t line, int first, int second, int third, SlotDrumWork *work);
void Spin(SlotDrumWork *work);
void Evaluate(SlotDrumWork *work);
void InitializeSlotReels(SlotDrumWork *work);
void Drum(void *data);
void AdvanceSlotReel(SlotReelWork *work);
void Reel(SlotReelWork *work, std::uint16_t part);
void ReelLeft(void *data);
void ReelMiddle(void *data);
void ReelRight(void *data);
void InitializeSlotCylinder(SlotCylinderWork *work);
void CelebrateSlotPayout(SlotCylinderWork *work);
void Cylinder(void *data);
void Lamp(SlotLampWork *work, shen_name name);
void LampTop(void *data);
void LampMiddle(void *data);
void LampBottom(void *data);
void SerifEnd(void *);
void Serif(const char *text);
int Explain(SlotPlayerWork *work);
int Choose(SlotPlayerWork *work);
void AuthorStart(void *data);
#endif

#if !defined(SHENMUE_EVENT_NATIVE_SLOT) || defined(SHENMUE_SLOT_MAIN)
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void __attribute__((section(".text.entry"))) QueueSlot(int *argument) {
    HLibTask *task;
    SlotRootWork *work;
    Vector3 position;
    Vector3i rotation;
    FTBL.DebugLogToFileRemoved("######## START SLOT MACHINE ########\n");
    task = FTBL.HLib_EnqueueTaskWithParameter(SlotMain, 4, 11, sizeof(SlotRootWork), SLOT_EVENT);
    work = FTBL.HLib_GetTaskParameter(task);
    work->self = work;
    work->task = task;
    work->player = 0;
    work->machine = 0;
    work->drum = 0;
    work->cylinder = 0;
    work->timer = 0;
    work->debug = 0;
    work->state = 1;
    work->choice = 0;
    work->machineIndex = *argument;
    FTBL.GetCharaPosition(SLOT_RYO, -1, &work->playerPosition, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(SLOT_RYO, &work->playerRotation, 0x40000000);
    FTBL.EV_DisableCharacterDisplay(slotAuthors[work->machineIndex]);
    FTBL.EV_EnableCharacterDisplay(SLOT_NAME);
    FTBL.GetCharaPosition(slotAuthors[work->machineIndex], -1, &position, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(slotAuthors[work->machineIndex], &rotation, 0x40000000);
    FTBL.EV_AT_SetPos(SLOT_NAME, 0x78000000, &position);
    FTBL.EV_AT_SetAngY_0(SLOT_NAME, 0x78000000, &rotation, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "SLOT", 0, 0);
    FTBL.CreateEventCharacter(3, 0, SLOT_PLAYER);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotMain(void *data) {
    SlotRootWork *work = data;
    if (work->debug && work->player) {
        SlotPlayerWork *player = FTBL.HLib_GetTaskParameter(work->player);
        SlotMachineWork *machine = FTBL.HLib_GetTaskParameter(work->machine);
        SlotDrumWork *drum = FTBL.HLib_GetTaskParameter(work->drum);
        SlotCylinderWork *cylinder = FTBL.HLib_GetTaskParameter(work->cylinder);
        SlotReelWork *left = drum->reels[0], *middle = drum->reels[1], *right = drum->reels[2];
        SlotLampWork *top = cylinder->lamps[0], *center = cylinder->lamps[1], *bottom = cylinder->lamps[2];
        EventDebugPrintf(2, 4, "task_id    task md sb timer");
        EventDebugPrintf(2, 5, "(%08x) MAIN %2d %2d %4d", work->task, work->state, work->choice, work->timer);
        EventDebugPrintf(2, 6, "(%08x) PLAY %2d %2d %4d", player->task, player->state, player->phase, player->timer);
        EventDebugPrintf(2, 7, "(%08x) SLOT %2d %2d %4d", machine->task, machine->state, machine->phase, machine->timer);
        EventDebugPrintf(2, 8, "(%08x) DRUM %2d %2d %4d", drum->task, drum->state, drum->phase, drum->timer);
        EventDebugPrintf(2, 9, "(%08x) REE1 %2d %2d %4d", left->task, left->state, left->phase, left->timer);
        EventDebugPrintf(2, 10, "(%08x) REE2 %2d %2d %4d", middle->task, middle->state, middle->phase, middle->timer);
        EventDebugPrintf(2, 11, "(%08x) REE3 %2d %2d %4d", right->task, right->state, right->phase, right->timer);
        EventDebugPrintf(2, 12, "(%08x) CYLN %2d %2d %4d", cylinder->task, cylinder->state, cylinder->phase, cylinder->timer);
        EventDebugPrintf(2, 13, "(%08x) LMP1 %2d %2d %4d", top->task, top->state, top->phase, top->timer);
        EventDebugPrintf(2, 14, "(%08x) LMP2 %2d %2d %4d", center->task, center->state, center->phase, center->timer);
        EventDebugPrintf(2, 15, "(%08x) LMP3 %2d %2d %4d", bottom->task, bottom->state, bottom->phase, bottom->timer);
        EventDebugPrintf(2, 22, "REQ %d %d %d\n", left->stop, middle->stop, right->stop);
    }
    if (FTBL.EVT_GetControllerInput(0, 1) & 0x40)
        work->debug = ~work->debug;
    if (work->timer > 0)
        --work->timer;
    switch (work->state) {
    case 1:
        SlotStart(work);
        break;
    case 2:
        SlotWait(work);
        break;
    case 3:
        SlotPlay(work);
        break;
    case 4:
        SlotReset(work);
        break;
    case 5:
        SlotExitCallback(work);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 421);
        break;
    }
}
#else
// @verified - p
void Main(void *data) {
    auto *work = static_cast<SlotRootWork *>(data);
    if (work->debug && work->player) {
        SlotPlayerWork *player = Work<SlotPlayerWork>(work->player);
        SlotMachineWork *machine = Work<SlotMachineWork>(work->machine);
        SlotDrumWork *reels = Work<SlotDrumWork>(work->drum);
        SlotCylinderWork *cylinder = Work<SlotCylinderWork>(work->cylinder);
        std::uintptr_t reelTasks[3], lampTasks[3];
        for (int i = 0; i < 3; ++i) {
            std::memcpy(&reelTasks[i], reels->reels[i]->reserved08, sizeof(reelTasks[i]));
            std::memcpy(&lampTasks[i], cylinder->lamps[i]->reserved08, sizeof(lampTasks[i]));
        }
        DebugScreenLogNullsub(2, 5, "(%08x) MAIN %2d %2d %4d", work->task, work->state, work->choice, work->timer);
        DebugScreenLogNullsub(2, 6, "(%08x) PLAY %2d %2d %4d", player->task, player->state, player->phase, player->timer);
        DebugScreenLogNullsub(2, 7, "(%08x) SLOT %2d %2d %4d", machine->task, machine->state, machine->phase, machine->timer);
        DebugScreenLogNullsub(2, 8, "(%08x) DRUM %2d %2d %4d", reels->task, reels->state, reels->phase, reels->timer);
        DebugScreenLogNullsub(2, 9, "(%08x) REE1 %2d %2d %4d", reelTasks[0], reels->reels[0]->state, reels->reels[0]->phase, reels->reels[0]->timer);
        DebugScreenLogNullsub(2, 10, "(%08x) REE2 %2d %2d %4d", reelTasks[1], reels->reels[1]->state, reels->reels[1]->phase, reels->reels[1]->timer);
        DebugScreenLogNullsub(2, 11, "(%08x) REE3 %2d %2d %4d", reelTasks[2], reels->reels[2]->state, reels->reels[2]->phase, reels->reels[2]->timer);
        DebugScreenLogNullsub(2, 12, "(%08x) CYLN %2d %2d %4d", cylinder->task, cylinder->state, cylinder->phase, cylinder->timer);
        DebugScreenLogNullsub(2, 13, "(%08x) LMP1 %2d %2d %4d", lampTasks[0], cylinder->lamps[0]->state, cylinder->lamps[0]->phase, cylinder->lamps[0]->timer);
        DebugScreenLogNullsub(2, 14, "(%08x) LMP2 %2d %2d %4d", lampTasks[1], cylinder->lamps[1]->state, cylinder->lamps[1]->phase, cylinder->lamps[1]->timer);
        DebugScreenLogNullsub(2, 15, "(%08x) LMP3 %2d %2d %4d", lampTasks[2], cylinder->lamps[2]->state, cylinder->lamps[2]->phase, cylinder->lamps[2]->timer);
    }
    if (EVT_GetControllerInput(0, INPUT_PRESSED) & 0x40U)
        work->debug = static_cast<std::int8_t>(~work->debug);
    Tick(work->timer);
    switch (work->state) {
    case 1:
        Start(work);
        break;
    case 2:
        if (!work->choice) {
            work->state = 3;
            work->choice = 0;
        }
        break;
    case 3: {
        Work<SlotPlayerWork>(work->player);
        auto *machine = Work<SlotMachineWork>(work->machine);
        if (work->choice == 1) {
            ClearSubstate(machine->state, machine->phase, 3);
            work->choice = 0;
        } else if (!work->choice && machine->state == 2)
            work->choice = 1;
        break;
    }
    case 4:
        Reset(work);
        break;
    case 5:
        Exit(work);
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotStart(SlotRootWork *work) {
    HLibTask *task;
    SlotPlayerWork *player;
    SlotMachineWork *machine;
    SlotDrumWork *drum;
    SlotCylinderWork *cylinder;
    task = FTBL.HLib_EnqueueTaskWithParameter(SlotPlayer, 4, 11, sizeof(SlotPlayerWork), SLOT_EVENT);
    player = FTBL.HLib_GetTaskParameter(task);
    work->player = task;
    player->self = player;
    player->task = task;
    player->root = work->task;
    player->timer = 0;
    player->state = 1;
    player->phase = 0;
    player->authorState = 0;
    player->rootWork = work;
    task = FTBL.HLib_EnqueueTaskWithParameter(SlotMachine, 4, 11, sizeof(SlotMachineWork), SLOT_EVENT);
    machine = FTBL.HLib_GetTaskParameter(task);
    work->machine = task;
    machine->self = machine;
    machine->task = task;
    machine->root = work->task;
    machine->timer = 0;
    machine->state = 1;
    machine->phase = 0;
    task = FTBL.HLib_EnqueueTaskWithParameter(SlotDrum, 4, 11, sizeof(SlotDrumWork), SLOT_EVENT);
    drum = FTBL.HLib_GetTaskParameter(task);
    work->drum = task;
    drum->self = drum;
    drum->task = task;
    drum->root = work->task;
    drum->timer = 0;
    drum->state = 1;
    drum->phase = 0;
    drum->machineIndex = work->machineIndex;
    task = FTBL.HLib_EnqueueTaskWithParameter(SlotCylinder, 4, 11, sizeof(SlotCylinderWork), SLOT_EVENT);
    cylinder = FTBL.HLib_GetTaskParameter(task);
    work->cylinder = task;
    cylinder->self = cylinder;
    cylinder->task = task;
    cylinder->root = work->task;
    cylinder->timer = 0;
    cylinder->state = 1;
    cylinder->phase = 0;
    FTBL.EV_LoadCutsceneFromCurrentScene("01120000");
    work->state = 2;
    work->choice = 0;
}
#else
// @verified - p
void Start(SlotRootWork *work) {
    auto *player = Child<SlotPlayerWork>(Player, work->player);
    player->self = player;
    player->task = work->player;
    player->root = work->task;
    player->timer = 0;
    ClearSubstate(player->state, player->phase, 1);
    player->authorState = 0;
    player->rootWork = work;
    auto *machine = Child<SlotMachineWork>(Machine, work->machine);
    machine->self = machine;
    machine->task = work->machine;
    machine->root = work->task;
    machine->timer = 0;
    ClearSubstate(machine->state, machine->phase, 1);
    auto *reels = Child<SlotDrumWork>(Drum, work->drum);
    reels->self = reels;
    reels->task = work->drum;
    reels->root = work->task;
    reels->timer = 0;
    ClearSubstate(reels->state, reels->phase, 1);
    reels->machineIndex = work->machineIndex;
    auto *cylinder = Child<SlotCylinderWork>(Cylinder, work->cylinder);
    cylinder->self = cylinder;
    cylinder->task = work->cylinder;
    cylinder->root = work->task;
    cylinder->timer = 0;
    ClearSubstate(cylinder->state, cylinder->phase, 1);
    EV_LoadCutsceneFromCurrentScene("01120000");
    work->state = 2;
    work->choice = 0;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotWait(SlotRootWork *work) {
    if (work->choice == 0) {
        work->state = 3;
        work->choice = 0;
    } else
        FTBL.EventAssertNullsub("./src/et_slot.c", 502);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotPlay(SlotRootWork *work) {
    SlotMachineWork *machine;
    FTBL.HLib_GetTaskParameter(work->player);
    machine = FTBL.HLib_GetTaskParameter(work->machine);
    switch (work->choice) {
    case 0:
        if (machine->state == 2)
            work->choice++;
        break;
    case 1:
        machine->state = 3;
        machine->phase = 0;
        work->choice = 0;
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 529);
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotReset(SlotRootWork *work) {
    SlotPlayerWork *player = FTBL.HLib_GetTaskParameter(work->player);
    SlotMachineWork *machine = FTBL.HLib_GetTaskParameter(work->machine);
    SlotDrumWork *drum = FTBL.HLib_GetTaskParameter(work->drum);
    SlotCylinderWork *cylinder = FTBL.HLib_GetTaskParameter(work->cylinder);
    player->state = 4;
    player->phase = 0;
    machine->state = 2;
    machine->phase = 0;
    drum->state = 2;
    drum->phase = 0;
    cylinder->state = 2;
    cylinder->phase = 0;
    work->state = 2;
    work->choice = 0;
}
#else
// @verified - p
void Reset(SlotRootWork *work) {
    auto *player = Work<SlotPlayerWork>(work->player);
    auto *machine = Work<SlotMachineWork>(work->machine);
    auto *reels = Work<SlotDrumWork>(work->drum);
    auto *cylinder = Work<SlotCylinderWork>(work->cylinder);
    ClearSubstate(player->state, player->phase, 4);
    ClearSubstate(machine->state, machine->phase, 2);
    ClearSubstate(reels->state, reels->phase, 2);
    ClearSubstate(cylinder->state, cylinder->phase, 2);
    work->state = 2;
    work->choice = 0;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotExitCallback(void *data) {
    SlotCleanup(data);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotPlayer(void *data) {
    SlotPlayerWork *work = data;
    if (work->timer > 0)
        --work->timer;
    switch (work->state) {
    case 1:
        SlotInitializePlayer(work);
        break;
    case 3:
        FTBL.HLib_SetCurrentTaskTo(SlotAuthor);
        break;
    case 4:
        SlotIdlePlayer(work);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 581);
        break;
    }
}
#else
// @verified - p
void Player(void *data) {
    auto *work = static_cast<SlotPlayerWork *>(data);
    Tick(work->timer);
    switch (work->state) {
    case 1:
        InitializeSlotPlayer(work);
        break;
    case 3:
        HLib::SetCurrentTaskTo(AuthorStart);
        break;
    case 4:
        work->state = 4;
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotInitializePlayer(SlotPlayerWork *work) {
    if (work->phase == 0) {
        EVT_AT_SetMot(SLOT_RYO, 0xf003, 0, 1, 0, 0);
        FTBL.EV_DisableCharacterDisplay(SLOT_RYO);
        FTBL.SetPlayerGameFlags(4, 0);
        FTBL.SetPlayerControlEnabled(0);
        work->state = 4;
        work->phase = 0;
        work->timer = 0;
    } else
        FTBL.EventAssertNullsub("./src/et_slot.c", 621);
}
#else
// @verified - p
void InitializeSlotPlayer(SlotPlayerWork *work) {
    if (!work->phase) {
        EVT_AT_SetMot(ryo, 0xf003, 0, 1, 0, 0);
        GetMotionFrameCount(0xf003);
        EV_DisableCharacterDisplay(ryo);
        SetPlayerGameFlags(PlayerGameFlagMode::Bit5, nullptr);
        SetPlayerControlEnabled(0);
        work->timer = 0;
        ClearSubstate(work->state, work->phase, 4);
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotIdlePlayer(SlotPlayerWork *work) {
    work->state = 4;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotMachine(void *data) {
    SlotMachineWork *work = data;
    if (work->timer > 0)
        --work->timer;
    switch (work->state) {
    case 1:
        SlotInitializeMachine(work);
        break;
    case 2:
        SlotIdleMachine(work);
        break;
    case 3:
        SlotReadWager(work);
        break;
    case 4:
        SlotBeginDrums(work);
        break;
    case 5:
        SlotFinishDrums(work);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 647);
        break;
    }
}
#else
// @verified - p
void Machine(void *data) {
    auto *work = static_cast<SlotMachineWork *>(data);
    Tick(work->timer);
    switch (work->state) {
    case 1:
        InitializeSlotMachine(work);
        break;
    case 2:
        work->state = 2;
        break;
    case 3:
        ReadSlotWagerInput(work);
        break;
    case 4: {
        SlotRootWork *root = Work<SlotRootWork>(work->root);
        SlotDrumWork *reels = Work<SlotDrumWork>(root->drum);
        if (!work->phase) {
            ClearSubstate(reels->state, reels->phase, 3);
            ++work->phase;
        } else if (work->phase == 1 && reels->state == 2)
            ClearSubstate(work->state, work->phase, 5);
        break;
    }
    case 5:
        if (!work->phase)
            ClearSubstate(work->state, work->phase, 3);
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotInitializeMachine(SlotMachineWork *work) {
    switch (work->phase) {
    case 0:
        work->timer = 0;
        work->phase++;
        break;
    case 1:
        work->phase++;
        break;
    case 2:
        FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 182, &work->lamps[0], 0, 2);
        FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 183, &work->lamps[1], 0, 2);
        FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 184, &work->lamps[2], 0, 2);
        FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 185, &work->lamps[3], 0, 2);
        FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 186, &work->lamps[4], 0, 2);
        FTBL.EV_EnableCharacterDisplay(SLOT_NAME);
        work->phase = 0;
        work->state = 2;
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 690);
        break;
    }
}
#else
// @verified - p
void InitializeSlotMachine(SlotMachineWork *work) {
    if (!work->phase) {
        work->timer = 0;
        ++work->phase;
    } else if (work->phase == 1)
        ++work->phase;
    else if (work->phase == 2) {
        for (int i = 0; i < 5; ++i)
            EV_scenApplyPosOrRotToPartOf(slot, 182 + i, &work->lamps[i], nullptr, EventCharacterPartTransformMode::Get);
        EV_EnableCharacterDisplay(slot);
        ClearSubstate(work->state, work->phase, 2);
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotIdleMachine(SlotMachineWork *work) {
    work->state = 2;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotReadWager(SlotMachineWork *work) {
    SlotRootWork *root = FTBL.HLib_GetTaskParameter(work->root);
    SlotDrumWork *drum = FTBL.HLib_GetTaskParameter(root->drum);
    SlotPlayerWork *player = FTBL.HLib_GetTaskParameter(root->player);
    switch (work->phase) {
    case 0:
        FTBL.EVS_LoopCamera(7109, SLOT_NAME, SLOT_NAME);
        SlotLowerLamps(work);
        drum->wager = 0;
        work->phase++;
        break;
    case 1: {
        unsigned int input = FTBL.EVT_GetControllerInput(0, 1);
        if ((input & 0x400) && drum->wager != 0) {
            player->coins = drum->credits;
            EVT_AT_SetSound(322, 0);
            EVT_AT_SetSound(321, 10);
            drum->payout = 0;
            work->state = 4;
            work->phase = 0;
        } else if (input & 0x8000) {
            if (drum->credits >= slotBet[drum->machineIndex - 1] && drum->wager < slotBet[drum->machineIndex - 1] * 5) {
                EVT_AT_SetSound(315, 0);
                EVT_AT_SetSound(322, 10);
                SlotAssignWagerLamp(work);
                drum->credits -= slotBet[drum->machineIndex - 1];
                drum->wager += slotBet[drum->machineIndex - 1];
            }
        } else if ((input & 0x4000) && drum->credits < 200) {
            drum->credits += 20;
        } else if (input & 0x200) {
            root->state = 5;
            root->choice = 0;
        }
        break;
    }
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 761);
        break;
    }
}
#else
// @verified - p
void ReadSlotWagerInput(SlotMachineWork *work) {
    SlotRootWork *root = Work<SlotRootWork>(work->root);
    SlotDrumWork *reels = Work<SlotDrumWork>(root->drum);
    SlotPlayerWork *player = Work<SlotPlayerWork>(root->player);
    if (!work->phase) {
        EVS_LoopCamera(7109, slot, slot);
        LowerSlotLamps(work);
        reels->wager = 0;
        ++work->phase;
    } else if (work->phase == 1) {
        const std::uint32_t input = EVT_GetControllerInput(0, INPUT_PRESSED);
        if ((input & 0x400U) && reels->wager) {
            player->coins = reels->credits;
            Loop3DSoundEffect(0x142);
            EVT_AT_SetSound(0x141, 10);
            reels->payout = 0;
            ClearSubstate(work->state, work->phase, 4);
        } else if (input & 0x8000U) {
            const int bet = slotBet[reels->machineIndex - 1];
            if (reels->credits >= bet && reels->wager < 5 * bet) {
                Loop3DSoundEffect(0x13b);
                EVT_AT_SetSound(0x142, 10);
                AssignSlotWagerLamp(work);
                reels->credits -= bet;
                reels->wager += bet;
            }
        } else if ((input & 0x4000U) && reels->credits < 200)
            reels->credits += 20;
        else if (input & 0x200U) {
            root->state = 5;
            root->choice = 0;
        }
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotLowerLamps(SlotMachineWork *work) {
    Vector3 position;
    position = work->lamps[0];
    position.x += 0;
    position.y += 0;
    position.z += -0.01f;
    FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 182, &position, 0, 0);
    position = work->lamps[1];
    position.x += 0;
    position.y += 0;
    position.z += -0.01f;
    FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 183, &position, 0, 0);
    position = work->lamps[2];
    position.x += 0;
    position.y += 0;
    position.z += -0.01f;
    FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 184, &position, 0, 0);
    position = work->lamps[3];
    position.x += 0;
    position.y += 0;
    position.z += -0.01f;
    FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 185, &position, 0, 0);
    position = work->lamps[4];
    position.x += 0;
    position.y += 0;
    position.z += -0.01f;
    FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 186, &position, 0, 0);
}
#else
// @verified - p
void LowerSlotLamps(SlotMachineWork *work) {
    for (int i = 0; i < 5; ++i) {
        Vector3 position = work->lamps[i];
        position.x += 0.0f;
        position.y += 0.0f;
        position.z += -0.0099999998f;
        EV_scenApplyPosOrRotToPartOf(slot, 182 + i, &position, nullptr, EventCharacterPartTransformMode::Absolute);
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotAssignWagerLamp(SlotMachineWork *work) {
    SlotRootWork *root = FTBL.HLib_GetTaskParameter(work->root);
    SlotDrumWork *drum = FTBL.HLib_GetTaskParameter(root->drum);
    switch (drum->wager / slotBet[drum->machineIndex - 1]) {
    case 0:
        FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 182, &work->lamps[0], 0, 0);
        break;
    case 1:
        FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 183, &work->lamps[1], 0, 0);
        break;
    case 2:
        FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 184, &work->lamps[2], 0, 0);
        break;
    case 3:
        FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 185, &work->lamps[3], 0, 0);
        break;
    case 4:
        FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 186, &work->lamps[4], 0, 0);
        break;
    }
}
#else
// @verified - p
void AssignSlotWagerLamp(SlotMachineWork *work) {
    SlotRootWork *root = Work<SlotRootWork>(work->root);
    SlotDrumWork *reels = Work<SlotDrumWork>(root->drum);
    const int lamp = reels->wager / slotBet[reels->machineIndex - 1];
    if (lamp >= 0 && lamp < 5)
        EV_scenApplyPosOrRotToPartOf(slot, 182 + lamp, &work->lamps[lamp], nullptr, EventCharacterPartTransformMode::Absolute);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotBeginDrums(SlotMachineWork *work) {
    SlotRootWork *root = FTBL.HLib_GetTaskParameter(work->root);
    SlotDrumWork *drum = FTBL.HLib_GetTaskParameter(root->drum);
    switch (work->phase) {
    case 0:
        drum->state = 3;
        drum->phase = 0;
        work->phase++;
        break;
    case 1:
        if (drum->state == 2) {
            work->state = 5;
            work->phase = 0;
        }
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 851);
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotFinishDrums(SlotMachineWork *work) {
    if (work->phase == 0) {
        work->phase = 0;
        work->state = 3;
    } else
        FTBL.EventAssertNullsub("./src/et_slot.c", 868);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotDrum(void *data) {
    SlotDrumWork *work = data;
    Vector3 step = {-0.02f, 0, 0};
    Vector3 credit = {0.276f, 1.001f, 0.281f};
    Vector3 payout = {0.466f, 1.001f, 0.281f};
    Vector3 wager = {0.366f, 1.001f, 0.281f};
    if (work->timer > 0)
        --work->timer;
    switch (work->state) {
    case 1:
        SlotInitializeDrums(work);
        break;
    case 2:
        SlotIdleDrums(work);
        break;
    case 3:
        SlotSpin(work);
        break;
    case 4:
        SlotEvaluate(work);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 890);
        break;
    }
    FTBL.scenCopyCharaToGame(SLOT_NAME);
    FTBL.SetPosRotForGame(SLOT_NAME, 256, &step, 999999999, 0);
    FTBL.UpdateGameNodeFlags(SLOT_NAME, work->credits, &credit, 1, 0);
    FTBL.SetPosRotForGame(SLOT_NAME, 256, &step, 99999, 0);
    FTBL.UpdateGameNodeFlags(SLOT_NAME, work->payout, &payout, 1, 0);
    FTBL.SetPosRotForGame(SLOT_NAME, 292, &step, 999, 0);
    FTBL.UpdateGameNodeFlags(SLOT_NAME, work->wager, &wager, 1, 0);
}
#else
// @verified - p
void Drum(void *data) {
    auto *work = static_cast<SlotDrumWork *>(data);
    Tick(work->timer);
    switch (work->state) {
    case 1:
        InitializeSlotReels(work);
        break;
    case 2:
        work->state = 2;
        for (auto *reel : work->reels)
            reel->state = 2;
        break;
    case 3:
        Spin(work);
        break;
    case 4:
        Evaluate(work);
        break;
    default:
        break;
    }
    const Vector3 step{-0.02f, 0, 0}, creditPosition{0.27599999f, 1.001f, 0.28099999f}, payoutPosition{0.46599999f, 1.001f, 0.28099999f},
        wagerPosition{0.366f, 1.001f, 0.28099999f};
    scenCopyCharaToGame(slot);
    SetPosRotForGame(slot, 256, &step, 999999999, 0);
    UpdateGameNodeFlags(slot, work->credits, &creditPosition, 1, nullptr);
    SetPosRotForGame(slot, 256, &step, 99999, 0);
    UpdateGameNodeFlags(slot, work->payout, &payoutPosition, 1, nullptr);
    SetPosRotForGame(slot, 292, &step, 999, 0);
    UpdateGameNodeFlags(slot, work->wager, &wagerPosition, 1, nullptr);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotInitializeDrums(SlotDrumWork *work) {
    Vector3 position;
    Vector3i rotation;
    HLibTask *task;
    SlotReelWork *reel;
    switch (work->phase) {
    case 0:
        work->timer = 0;
        FTBL.EV_EnsureCharacterDraw(SLOT_DRUM);
        FTBL.EV_EnableCharacterDisplay(SLOT_DRUM);
        work->phase++;
        break;
    case 1:
        FTBL.AT_SetLocalBaseChara(SLOT_DRUM, SLOT_NAME);
        position.x = 0;
        position.y = 0;
        position.z = 0;
        FTBL.EV_AT_SetPos(SLOT_DRUM, 0x38000000, &position);
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.EV_AT_SetAngY_0(SLOT_DRUM, 0x38000000, &rotation, 0);
        FTBL.EV_EnableCharacterDisplay(SLOT_DRUM);
        task = FTBL.HLib_EnqueueTaskWithParameter(SlotReelLeft, 4, 11, sizeof(SlotReelWork), SLOT_EVENT);
        reel = FTBL.HLib_GetTaskParameter(task);
        work->reels[0] = reel;
        reel->self = reel;
        reel->timer = 0;
        reel->state = 1;
        reel->phase = 0;
        task = FTBL.HLib_EnqueueTaskWithParameter(SlotReelMiddle, 4, 11, sizeof(SlotReelWork), SLOT_EVENT);
        reel = FTBL.HLib_GetTaskParameter(task);
        work->reels[1] = reel;
        reel->self = reel;
        reel->timer = 0;
        reel->state = 1;
        reel->phase = 0;
        task = FTBL.HLib_EnqueueTaskWithParameter(SlotReelRight, 4, 11, sizeof(SlotReelWork), SLOT_EVENT);
        reel = FTBL.HLib_GetTaskParameter(task);
        work->reels[2] = reel;
        reel->self = reel;
        reel->timer = 0;
        reel->state = 1;
        reel->phase = 0;
        work->repeatOutcome = 0;
        work->payout = 0;
        work->wager = 0;
        work->credits = 0;
        work->state = 2;
        work->phase = 0;
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 971);
        break;
    }
}
#else
// @verified - p
void InitializeSlotReels(SlotDrumWork *work) {
    if (!work->phase) {
        work->timer = 0;
        EV_EnsureCharacterDraw(drum);
        EV_EnableCharacterDisplay(drum);
        ++work->phase;
    } else if (work->phase == 1) {
        AT_SetLocalBaseChara(drum, slot);
        EV_AT_SetPos(drum, EventTransformFlags::AllAxes, Vector3{});
        EV_AT_SetAngY(drum, EventTransformFlags::AllAxes, Vector3i{});
        EV_EnableCharacterDisplay(drum);
        constexpr HLib::TaskCallback callbacks[]{ReelLeft, ReelMiddle, ReelRight};
        for (int i = 0; i < 3; ++i) {
            HLib::Task *task;
            SlotReelWork *const reel = Child<SlotReelWork>(callbacks[i], task);
            work->reels[i] = reel;
            reel->self = reel;
            reel->timer = 0;
            ClearSubstate(reel->state, reel->phase, 1);
        }
        work->repeatOutcome = 0;
        work->payout = 0;
        work->credits = 0;
        work->wager = 0;
        ClearSubstate(work->state, work->phase, 2);
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotIdleDrums(SlotDrumWork *work) {
    work->state = 2;
    work->reels[0]->state = 2;
    work->reels[1]->state = 2;
    work->reels[2]->state = 2;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotSpin(SlotDrumWork *work) {
    short first, second, third, machine;
    float random;
    switch (work->phase) {
    case 0: {
        FTBL.EVS_LoopCamera(7112, SLOT_NAME, SLOT_NAME);
        EVT_AT_SetSound(318, 0);
        if (!work->repeatOutcome) {
            work->outcome = 0;
            random = FTBL.GetRandomNumberInRange(100);
            machine = slotMachines[work->machineIndex - 1];
            {
                int index;
                int outcome;
                for (; (random -= slotOdds[machine][(index = work->outcome, outcome = index, index)]) > 0;) {
                    index = outcome + 1;
                    outcome = work->outcome = index;
                }
            }
            FTBL.DebugLogToFileRemoved("slot num.....:%d\n", work->machineIndex);
            FTBL.DebugLogToFileRemoved("payout  .....:%d\n", machine);
            FTBL.DebugLogToFileRemoved("random  .....:%f\n", random);
            FTBL.DebugLogToFileRemoved("tablenum.....:%d\n", work->outcome);
            FTBL.DebugLogToFileRemoved("slot num.....:%d\n", slotOdds[machine][work->outcome]);
        }
        random = FTBL.GetRandomNumberInRange(66);
        first = (short)random;
        random = FTBL.GetRandomNumberInRange(66);
        second = (short)random;
        random = FTBL.GetRandomNumberInRange(66);
        third = (short)random;
        FTBL.DebugLogToFileRemoved("flag:%d\n", work->repeatOutcome);
        FTBL.DebugLogToFileRemoved("table:%d,pos1:%d,pos2:%d,pos3:%d\n", work->outcome, first, second, third);
        work->reels[0]->state = 3;
        work->reels[0]->phase = 0;
        work->reels[0]->stop = slotStops[work->outcome][0][first];
        work->reels[0]->timer = 60;
        work->reels[1]->state = 3;
        work->reels[1]->phase = 0;
        work->reels[1]->stop = slotStops[work->outcome][1][second];
        work->reels[1]->timer = 90;
        work->reels[2]->state = 3;
        work->reels[2]->phase = 0;
        work->reels[2]->stop = slotStops[work->outcome][2][third];
        work->reels[2]->timer = 120;
        work->phase++;
        break;
    }
    case 1:
        if (work->reels[0]->state == 4 && work->reels[1]->state == 4 && work->reels[2]->state == 4) {
            work->state = 4;
            work->phase = 0;
            random = FTBL.GetRandomNumberInRange(2);
            work->repeatOutcome = (signed char)random;
        }
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 1052);
        break;
    }
}
#else
// @verified - p
void Spin(SlotDrumWork *work) {
    if (!work->phase) {
        EVS_LoopCamera(7112, slot, slot);
        Loop3DSoundEffect(0x13e);
        if (!work->repeatOutcome) {
            work->outcome = 0;
            float random = GetRandomNumberInRange(100);
            const auto *odds = &slotOdds[6 * slotMachines[work->machineIndex - 1]];
            random -= odds[0];
            while (random > 0)
                random -= odds[++work->outcome];
        }
        const int random[3]{static_cast<std::int32_t>(GetRandomNumberInRange(66)), static_cast<std::int32_t>(GetRandomNumberInRange(66)),
            static_cast<std::int32_t>(GetRandomNumberInRange(66))};
        for (int i = 0; i < 3; ++i) {
            auto *reel = work->reels[i];
            ClearSubstate(reel->state, reel->phase, 3);
            reel->stop = slotStops[198 * work->outcome + 66 * i + static_cast<std::int16_t>(random[i])];
            reel->timer = 60 + 30 * i;
        }
        ++work->phase;
    } else if (work->phase == 1 && work->reels[0]->state == 4 && work->reels[1]->state == 4 && work->reels[2]->state == 4) {
        ClearSubstate(work->state, work->phase, 4);
        work->repeatOutcome = static_cast<std::int8_t>(GetRandomNumberInRange(2));
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotEvaluate(SlotDrumWork *work) {
    short total = 0, line;
    SlotRootWork *root = FTBL.HLib_GetTaskParameter(work->root);
    SlotCylinderWork *cylinder = FTBL.HLib_GetTaskParameter(root->cylinder);
    SlotPlayerWork *player = FTBL.HLib_GetTaskParameter(root->player);
    switch (work->phase) {
    case 0:
        EVT_AT_SetSound(319, 0);
        for (line = 0; line < work->wager + 1; line++) {
            signed char first, second, third;
            switch (line) {
            case 1:
                first = SlotSymbol(2, 0, work->reels[0]->stop);
                second = SlotSymbol(2, 1, work->reels[1]->stop);
                third = SlotSymbol(2, 2, work->reels[2]->stop);
                total += SlotPayline(line, first, second, third, work);
                break;
            case 2:
                first = SlotSymbol(1, 0, work->reels[0]->stop);
                second = SlotSymbol(1, 1, work->reels[1]->stop);
                third = SlotSymbol(1, 2, work->reels[2]->stop);
                total += SlotPayline(line, first, second, third, work);
                break;
            case 3:
                first = SlotSymbol(3, 0, work->reels[0]->stop);
                second = SlotSymbol(3, 1, work->reels[1]->stop);
                third = SlotSymbol(3, 2, work->reels[2]->stop);
                total += SlotPayline(line, first, second, third, work);
                break;
            case 4:
                first = SlotSymbol(1, 0, work->reels[0]->stop);
                second = SlotSymbol(2, 1, work->reels[1]->stop);
                third = SlotSymbol(3, 2, work->reels[2]->stop);
                total += SlotPayline(line, first, second, third, work);
                break;
            case 5:
                first = SlotSymbol(3, 0, work->reels[0]->stop);
                second = SlotSymbol(2, 1, work->reels[1]->stop);
                third = SlotSymbol(1, 2, work->reels[2]->stop);
                total += SlotPayline(line, first, second, third, work);
                break;
            }
        }
        FTBL.DebugLogToFileRemoved("coin:%d\n", total);
        if (total > 0) {
            work->credits += total;
            player->coins = work->credits;
            work->payout = total;
            if (total >= 200)
                cylinder->state = 3;
            else
                EVT_AT_SetSound(316, 0);
        }
        work->phase++;
        break;
    case 1:
        if (cylinder->state == 2) {
            work->state = 2;
            work->phase = 0;
        }
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 1132);
        break;
    }
}
#else
// @verified - p
void Evaluate(SlotDrumWork *work) {
    auto *root = Work<SlotRootWork>(work->root);
    auto *cylinder = Work<SlotCylinderWork>(root->cylinder);
    auto *player = Work<SlotPlayerWork>(root->player);
    if (work->phase) {
        if (work->phase == 1 && cylinder->state == 2)
            ClearSubstate(work->state, work->phase, 2);
        return;
    }
    Loop3DSoundEffect(0x13f);
    std::int16_t total = 0;
    constexpr int offsets[5][3]{{0, 0, 0}, {-1, -1, -1}, {1, 1, 1}, {-1, 0, 1}, {1, 0, -1}};

    for (std::int16_t line = 0; line < work->wager + 1; ++line)
        if (line >= 1 && line <= 5)
            total = static_cast<std::int16_t>(total +
                Payline(line, Symbol(slotStrip, 0, work->reels[0]->stop, offsets[line - 1][0]),
                    Symbol(slotStrip, 1, work->reels[1]->stop, offsets[line - 1][1]), Symbol(slotStrip, 2, work->reels[2]->stop, offsets[line - 1][2]), work));
    if (total > 0) {
        work->credits += total;
        player->coins = work->credits;
        work->payout = total;
        if (total < 200)
            Loop3DSoundEffect(0x13c);
        else
            cylinder->state = 3;
    }
    ++work->phase;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
int SlotPayline(short line, signed char first, signed char second, signed char third, SlotDrumWork *work) {
    int payout = 0;
    short i;
    for (i = 0; i < 17; i++) {
        if (first == slotPatterns[i].first) {
            if (first == 1)
                payout = (short)(slotBet[work->machineIndex - 1] * 2);
            if (second == slotPatterns[i].second) {
                if (second == 1)
                    payout = (short)(slotBet[work->machineIndex - 1] * 5);
                if (third == slotPatterns[i].third) {
                    if (first == 0 && second == 0 && third == 0)
                        payout = 0;
                    else if (first == 5 && second == 5 && third == 5) {
                        switch (line) {
                        case 1:
                            payout = (short)(slotBet[work->machineIndex - 1] * 300);
                            break;
                        case 2:
                            payout = (short)(slotBet[work->machineIndex - 1] * 500);
                            break;
                        case 3:
                            payout = (short)(slotBet[work->machineIndex - 1] * 1000);
                            break;
                        case 4:
                            payout = (short)(slotBet[work->machineIndex - 1] * 1500);
                            break;
                        case 5:
                            payout = (short)(slotBet[work->machineIndex - 1] * 3000);
                            break;
                        }
                    } else
                        payout = (short)(slotPay[i] * slotBet[work->machineIndex - 1]);
                }
            }
        }
    }
    FTBL.DebugLogToFileRemoved("check:pat1:%d,pat2:%d,pat3:%d\n", first, second, third);
    return payout;
}
#else
// @verified - p
std::uint16_t Payline(std::int16_t line, int first, int second, int third, SlotDrumWork *work) {
    std::uint16_t payout = 0;
    const int bet = slotBet[work->machineIndex - 1];
    for (int i = 0; i < 17; ++i) {
        if (first != slotPatterns[3 * i])
            continue;
        if (first == 1)
            payout = static_cast<std::uint16_t>(2 * bet);
        if (second != slotPatterns[3 * i + 1])
            continue;
        if (second == 1)
            payout = static_cast<std::uint16_t>(5 * bet);
        if (third != slotPatterns[3 * i + 2])
            continue;
        if (!first && !second && !third)
            payout = 0;
        else if (first == 5 && second == 5 && third == 5) {
            constexpr int jackpots[]{300, 500, 1000, 1500, 3000};
            if (line >= 1 && line <= 5)
                payout = static_cast<std::uint16_t>(jackpots[line - 1] * bet);
        } else
            payout = static_cast<std::uint16_t>(slotPay[i] * bet);
    }
    return payout;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
signed char SlotSymbol(short line, int reel, int stop) {
    signed char result = 0;
    switch (line) {
    case 1:
        if (stop - 1 >= 0)
            result = slotStrip[reel][stop - 1];
        else
            result = slotStrip[reel][21];
        break;
    case 2:
        result = slotStrip[reel][stop];
        break;
    case 3:
        if (stop + 1 < 22)
            result = slotStrip[reel][stop + 1];
        else
            result = slotStrip[reel][0];
        break;
    }
    return result;
}
#else
int Symbol(const std::int8_t *strip, int reel, int stop, int delta) {
    if (delta < 0 && stop <= 0)
        return 0;
    if (delta > 0 && stop + 1 >= 22)
        return 5;
    return strip[22 * reel + stop + delta];
}
#endif
#if !defined(SHENMUE_EVENT_NATIVE_SLOT)
void Reel(SlotReelWork *work, std::uint16_t part) {
    Tick(work->timer);
    if (work->state == 1 && !work->phase) {
        work->speed = 2978;
        work->timer = 0;
        work->stop = 0;
        work->angle = 0;
        ClearSubstate(work->state, work->phase, 2);
    } else if (work->state == 2)
        work->state = 2;
    else if (work->state == 3)
        AdvanceSlotReel(work);
    Vector3i angle{work->angle, 0, 0};
    EV_scenApplyPosOrRotToPartOf(drum, part, nullptr, &angle, EventCharacterPartTransformMode::Absolute);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotReelLeft(void *data) {
    SlotReelWork *work = data;
    Vector3i rotation;
    if (work->timer > 0)
        --work->timer;
    switch (work->state) {
    case 1:
        SlotInitializeReel(work);
        break;
    case 2:
        SlotIdleReel(work);
        break;
    case 3:
        SlotAdvanceReel(work);
        break;
    case 4:
        SlotStopReel(work);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 1203);
        break;
    }
    rotation.x = work->angle;
    rotation.y = 0;
    rotation.z = 0;
    FTBL.scenApplyPosOrRotToChildId(SLOT_DRUM, 153, 0, &rotation, 0);
}
#else
// @verified - p
void ReelLeft(void *data) {
    Reel(static_cast<SlotReelWork *>(data), 153);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotReelMiddle(void *data) {
    SlotReelWork *work = data;
    Vector3i rotation;
    if (work->timer > 0)
        --work->timer;
    switch (work->state) {
    case 1:
        SlotInitializeReel(work);
        break;
    case 2:
        SlotIdleReel(work);
        break;
    case 3:
        SlotAdvanceReel(work);
        break;
    case 4:
        SlotStopReel(work);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 1225);
        break;
    }
    rotation.x = work->angle;
    rotation.y = 0;
    rotation.z = 0;
    FTBL.scenApplyPosOrRotToChildId(SLOT_DRUM, 154, 0, &rotation, 0);
}
#else
// @verified - p
void ReelMiddle(void *data) {
    Reel(static_cast<SlotReelWork *>(data), 154);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotReelRight(void *data) {
    SlotReelWork *work = data;
    Vector3i rotation;
    if (work->timer > 0)
        --work->timer;
    switch (work->state) {
    case 1:
        SlotInitializeReel(work);
        break;
    case 2:
        SlotIdleReel(work);
        break;
    case 3:
        SlotAdvanceReel(work);
        break;
    case 4:
        SlotStopReel(work);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 1247);
        break;
    }
    rotation.x = work->angle;
    rotation.y = 0;
    rotation.z = 0;
    FTBL.scenApplyPosOrRotToChildId(SLOT_DRUM, 155, 0, &rotation, 0);
}
#else
// @verified - p
void ReelRight(void *data) {
    Reel(static_cast<SlotReelWork *>(data), 155);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotInitializeReel(SlotReelWork *work) {
    if (work->phase == 0) {
        work->timer = 0;
        work->angle = 0;
        work->speed = 2978;
        work->stop = 0;
        work->state = 2;
        work->phase = 0;
    } else
        FTBL.EventAssertNullsub("./src/et_slot.c", 1271);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotIdleReel(SlotReelWork *work) {
    work->state = 2;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotAdvanceReel(SlotReelWork *work) {
    int next = work->angle;
    next += work->speed;
    if (next > 65515)
        next = 0;
    work->angle = next;
    switch (work->phase) {
    case 0:
        if (work->timer <= 0)
            work->phase++;
        break;
    case 1: {
        int target;
        if (work->stop)
            target = (22 - work->stop) * 2978;
        else
            target = 0;
        if (work->angle == target) {
            EVT_AT_SetSound(320, 0);
            work->state = 4;
            work->phase = 0;
        }
        break;
    }
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 1313);
        break;
    }
}
#else
// @verified - p
void AdvanceSlotReel(SlotReelWork *work) {
    const int next = work->angle + work->speed;
    work->angle = next < 65516 ? next : 0;
    if (!work->phase) {
        if (work->timer <= 0)
            work->phase = 1;
    } else if (work->phase == 1 && work->angle == (work->stop ? 2978 * (22 - work->stop) : 0)) {
        Loop3DSoundEffect(0x140);
        ClearSubstate(work->state, work->phase, 4);
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotStopReel(SlotReelWork *work) {
    if (work->phase != 0)
        FTBL.EventAssertNullsub("./src/et_slot.c", 1327);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotCylinder(void *data) {
    SlotCylinderWork *work = data;
    if (work->timer > 0)
        --work->timer;
    switch (work->state) {
    case 1:
        SlotInitializeCylinder(work);
        break;
    case 2:
        SlotIdleCylinder(work);
        break;
    case 3:
        SlotCelebrate(work);
        break;
    case 4:
        SlotFinishCylinder(work);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 1344);
        break;
    }
}
#else
// @verified - p
void Cylinder(void *data) {
    auto *work = static_cast<SlotCylinderWork *>(data);
    Tick(work->timer);
    switch (work->state) {
    case 1:
        InitializeSlotCylinder(work);
        break;
    case 2:
        work->state = 2;
        for (SlotLampWork *lamp : work->lamps)
            lamp->state = 2;
        break;
    case 3:
        CelebrateSlotPayout(work);
        break;
    case 4:
        if (!work->phase)
            ClearSubstate(work->state, work->phase, 2);
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotInitializeCylinder(SlotCylinderWork *work) {
    Vector3 position;
    Vector3i rotation;
    HLibTask *task;
    SlotLampWork *lamp;
    switch (work->phase) {
    case 0:
        work->timer = 0;
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('L', 'M', 'P', '0'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('L', 'M', 'P', '1'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('L', 'M', 'P', '2'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('L', 'M', 'P', '3'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '0'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '1'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '2'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '3'));
        work->phase++;
        break;
    case 1:
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('L', 'M', 'P', '1'), SLOT_NAME);
        position.x = 0.3f;
        position.y = 1.72f;
        position.z = 0.138f;
        FTBL.EV_AT_SetPos(SHEN_NAME4('L', 'M', 'P', '1'), 0x38000000, &position);
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'M', 'P', '1'), 0x38000000, &rotation, 0);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '1'));
        task = FTBL.HLib_EnqueueTaskWithParameter(SlotLampTop, 4, 11, sizeof(SlotLampWork), SLOT_EVENT);
        lamp = FTBL.HLib_GetTaskParameter(task);
        work->lamps[0] = lamp;
        lamp->self = lamp;
        lamp->speed = 8934;
        lamp->timer = 0;
        lamp->state = 1;
        lamp->phase = 0;
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('L', 'M', 'P', '2'), SLOT_NAME);
        position.x = 0.3f;
        position.y = 1.64f;
        position.z = 0.138f;
        FTBL.EV_AT_SetPos(SHEN_NAME4('L', 'M', 'P', '2'), 0x38000000, &position);
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'M', 'P', '2'), 0x38000000, &rotation, 0);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '2'));
        task = FTBL.HLib_EnqueueTaskWithParameter(SlotLampMiddle, 4, 11, sizeof(SlotLampWork), SLOT_EVENT);
        lamp = FTBL.HLib_GetTaskParameter(task);
        work->lamps[1] = lamp;
        lamp->self = lamp;
        lamp->speed = 2978;
        lamp->timer = 0;
        lamp->state = 1;
        lamp->phase = 0;
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('L', 'M', 'P', '3'), SLOT_NAME);
        position.x = 0.3f;
        position.y = 1.55999994f;
        position.z = 0.138f;
        FTBL.EV_AT_SetPos(SHEN_NAME4('L', 'M', 'P', '3'), 0x38000000, &position);
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'M', 'P', '3'), 0x38000000, &rotation, 0);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '3'));
        task = FTBL.HLib_EnqueueTaskWithParameter(SlotLampBottom, 4, 11, sizeof(SlotLampWork), SLOT_EVENT);
        lamp = FTBL.HLib_GetTaskParameter(task);
        work->lamps[2] = lamp;
        lamp->self = lamp;
        lamp->speed = 5956;
        lamp->timer = 0;
        lamp->state = 1;
        lamp->phase = 0;
        work->state = 2;
        work->phase = 0;
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 1448);
        break;
    }
}
#else
// @verified - p
void InitializeSlotCylinder(SlotCylinderWork *work) {
    if (!work->phase) {
        work->timer = 0;
        for (shen_name name : lampNames)
            EV_EnsureCharacterDraw(name);
        for (shen_name name : lampNames)
            EV_EnableCharacterDisplay(name);
        ++work->phase;
    } else if (work->phase == 1) {
        constexpr HLib::TaskCallback callbacks[]{LampTop, LampMiddle, LampBottom};
        constexpr int speeds[]{8934, 2978, 5956};
        constexpr float heights[]{1.72f, 1.64f, 1.5599999f};
        for (int i = 0; i < 3; ++i) {
            const shen_name name = lampNames[i + 1];
            AT_SetLocalBaseChara(name, slot);
            EV_AT_SetPos(name, EventTransformFlags::AllAxes, Vector3{0.30000001f, heights[i], 0.138f});
            EV_AT_SetAngY(name, EventTransformFlags::AllAxes, Vector3i{});
            EV_EnableCharacterDisplay(name);
            HLib::Task *task;
            SlotLampWork *const lamp = Child<SlotLampWork>(callbacks[i], task);
            work->lamps[i] = lamp;
            lamp->self = lamp;
            lamp->speed = speeds[i];
            lamp->timer = 0;
            ClearSubstate(lamp->state, lamp->phase, 1);
        }
        ClearSubstate(work->state, work->phase, 2);
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotIdleCylinder(SlotCylinderWork *work) {
    work->state = 2;
    work->lamps[0]->state = 2;
    work->lamps[1]->state = 2;
    work->lamps[2]->state = 2;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotCelebrate(SlotCylinderWork *work) {
    switch (work->phase) {
    case 0:
        EVT_AT_SetSound(317, 0);
        FTBL.EVS_LoopCamera(7113, SLOT_NAME, SLOT_NAME);
        work->lamps[0]->state = 3;
        work->lamps[0]->phase = 0;
        work->lamps[0]->timer = 180;
        work->lamps[1]->state = 3;
        work->lamps[1]->phase = 0;
        work->lamps[1]->timer = 180;
        work->lamps[2]->state = 3;
        work->lamps[2]->phase = 0;
        work->lamps[2]->timer = 180;
        work->phase++;
        break;
    case 1:
        if (work->lamps[0]->state == 4 && work->lamps[1]->state == 4 && work->lamps[2]->state == 4) {
            work->state = 4;
            work->phase = 0;
        }
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 1505);
        break;
    }
}
#else
// @verified - p
void CelebrateSlotPayout(SlotCylinderWork *work) {
    if (!work->phase) {
        Loop3DSoundEffect(0x13d);
        EVS_LoopCamera(7113, slot, slot);
        for (SlotLampWork *lamp : work->lamps) {
            ClearSubstate(lamp->state, lamp->phase, 3);
            lamp->timer = 180;
        }
        ++work->phase;
    } else if (work->phase == 1 && work->lamps[0]->state == 4 && work->lamps[1]->state == 4 && work->lamps[2]->state == 4)
        ClearSubstate(work->state, work->phase, 4);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotFinishCylinder(SlotCylinderWork *work) {
    if (work->phase == 0) {
        work->state = 2;
        work->phase = 0;
    } else
        FTBL.EventAssertNullsub("./src/et_slot.c", 1522);
}
#endif
#if !defined(SHENMUE_EVENT_NATIVE_SLOT)
void Lamp(SlotLampWork *work, shen_name name) {
    Tick(work->timer);
    if (work->state == 1 && !work->phase) {
        work->timer = 0;
        ClearSubstate(work->state, work->phase, 2);
        work->angle = 0;
    } else if (work->state == 2)
        work->state = 2;
    else if (work->state == 3) {
        const int next = work->angle + work->speed;
        work->angle = next < 65516 ? next : 0;
        if (!work->phase && work->timer <= 0)
            ClearSubstate(work->state, work->phase, 4);
    }
    EV_AT_SetAngY(name, EventTransformFlags::AllAxes, Vector3i{0, work->angle, 0});
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotLampTop(void *data) {
    SlotLampWork *work = data;
    Vector3i rotation;
    if (work->timer > 0)
        --work->timer;
    switch (work->state) {
    case 1:
        SlotInitializeLamp(work);
        break;
    case 2:
        SlotIdleLamp(work);
        break;
    case 3:
        SlotAdvanceLamp(work);
        break;
    case 4:
        SlotStopLamp(work);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 1541);
        break;
    }
    rotation.x = 0;
    rotation.y = work->angle;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'M', 'P', '1'), 0x38000000, &rotation, 0);
}
#else
// @verified - p
void LampTop(void *data) {
    Lamp(static_cast<SlotLampWork *>(data), lampNames[1]);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotLampMiddle(void *data) {
    SlotLampWork *work = data;
    Vector3i rotation;
    if (work->timer > 0)
        --work->timer;
    switch (work->state) {
    case 1:
        SlotInitializeLamp(work);
        break;
    case 2:
        SlotIdleLamp(work);
        break;
    case 3:
        SlotAdvanceLamp(work);
        break;
    case 4:
        SlotStopLamp(work);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 1562);
        break;
    }
    rotation.x = 0;
    rotation.y = work->angle;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'M', 'P', '2'), 0x38000000, &rotation, 0);
}
#else
// @verified - p
void LampMiddle(void *data) {
    Lamp(static_cast<SlotLampWork *>(data), lampNames[2]);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotLampBottom(void *data) {
    SlotLampWork *work = data;
    Vector3i rotation;
    if (work->timer > 0)
        --work->timer;
    switch (work->state) {
    case 1:
        SlotInitializeLamp(work);
        break;
    case 2:
        SlotIdleLamp(work);
        break;
    case 3:
        SlotAdvanceLamp(work);
        break;
    case 4:
        SlotStopLamp(work);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot.c", 1582);
        break;
    }
    rotation.x = 0;
    rotation.y = work->angle;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'M', 'P', '3'), 0x38000000, &rotation, 0);
}
#else
// @verified - p
void LampBottom(void *data) {
    Lamp(static_cast<SlotLampWork *>(data), lampNames[3]);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotInitializeLamp(SlotLampWork *work) {
    if (work->phase == 0) {
        work->timer = 0;
        work->angle = 0;
        work->state = 2;
        work->phase = 0;
    } else
        FTBL.EventAssertNullsub("./src/et_slot.c", 1604);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotIdleLamp(SlotLampWork *work) {
    work->state = 2;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotAdvanceLamp(SlotLampWork *work) {
    int next = work->angle;
    next += work->speed;
    if (next > 65515)
        next = 0;
    work->angle = next;
    if (work->phase == 0) {
        if (work->timer <= 0) {
            work->state = 4;
            work->phase = 0;
        }
    } else
        FTBL.EventAssertNullsub("./src/et_slot.c", 1639);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotStopLamp(SlotLampWork *work) {
    if (work->phase != 0)
        FTBL.EventAssertNullsub("./src/et_slot.c", 1654);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotCleanup(SlotRootWork *work) {
    SlotMachineWork *machine;
    Vector3 position;
    Vector3i rotation;
    FTBL.SetScenarioCharacterKillMode(SLOT_PLAYER, 1);
    machine = FTBL.HLib_GetTaskParameter(work->machine);
    FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 182, &machine->lamps[0], 0, 0);
    FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 183, &machine->lamps[1], 0, 0);
    FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 184, &machine->lamps[2], 0, 0);
    FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 185, &machine->lamps[3], 0, 0);
    FTBL.scenApplyPosOrRotToChildId(SLOT_NAME, 186, &machine->lamps[4], 0, 0);
    FTBL.EV_ToggleCharacterFlag(SLOT_DRUM);
    FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('L', 'M', 'P', '0'));
    FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('L', 'M', 'P', '1'));
    FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('L', 'M', 'P', '2'));
    FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('L', 'M', 'P', '3'));
    FTBL.EV_DisableCharacterDisplay(SLOT_DRUM);
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '0'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '1'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '2'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('L', 'M', 'P', '3'));
    FTBL.EV_DisableCharacterDisplay(SLOT_NAME);
    FTBL.EV_EnableCharacterDisplay(slotAuthors[work->machineIndex]);
    position.x = work->playerPosition.x;
    position.y = work->playerPosition.y;
    position.z = work->playerPosition.z;
    rotation.x = work->playerRotation.x;
    rotation.y = work->playerRotation.y;
    rotation.z = work->playerRotation.z;
    FTBL.AT_SetLocalBaseChara(SLOT_RYO, 0xffffffff);
    FTBL.EV_AT_SetPos(SLOT_RYO, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(SLOT_RYO, 0x38000000, &rotation, 0);
    FTBL.HLib_MarkCurrentTaskForCleanup();
    FTBL.EVS_LoopCamera(0, 0, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.EV_EnableCharacterDisplay(SLOT_RYO);
    FTBL.SetPlayerControlEnabled(1);
    if (g_currentMap == SLOT_NAME) {
        FTBL.scenSetTaskFlags(6);
        FTBL.HLib_DestroyTask(work->task);
    }
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "SLOT", 0, 0);
}
#else
// @verified - p
void Exit(SlotRootWork *work) {
    using enum CameraState;
    SetScenarioCharacterKillMode(playerModel, 1);
    auto *machine = Work<SlotMachineWork>(work->machine);
    for (int i = 0; i < 5; ++i)
        EV_scenApplyPosOrRotToPartOf(slot, 182 + i, &machine->lamps[i], nullptr, EventCharacterPartTransformMode::Absolute);
    EV_ToggleCharacterFlag(drum);
    for (shen_name name : lampNames)
        EV_ToggleCharacterFlag(name);
    EV_DisableCharacterDisplay(drum);
    for (shen_name name : lampNames)
        EV_DisableCharacterDisplay(name);
    EV_DisableCharacterDisplay(slot);
    EV_EnableCharacterDisplay(slotAuthors[work->machineIndex]);
    AT_SetLocalBaseChara(ryo, invalid);
    EV_AT_SetPos(ryo, EventTransformFlags::AllAxes, work->playerPosition);
    EV_AT_SetAngY(ryo, EventTransformFlags::AllAxes, work->playerRotation);
    EV_CleanupMapControlTask();
    HLib::MarkCurrentTaskForCleanup();
    EVS_LoopCamera(0, shen_name{}, shen_name{});
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    EV_EnableCharacterDisplay(ryo);
    SetPlayerControlEnabled(1);
    if (g_currentMap.name == slot.name) {
        scenSetTaskFlags(6);
        HLib::DestroyTask(work->task);
    }
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("SLOT"), 0);
}
#endif
#endif

#if !defined(SHENMUE_EVENT_NATIVE_SLOT) || defined(SHENMUE_SLOT_AUTHOR)
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotAuthor(void *data) {
    SlotPlayerWork *work = data;
    int delay = 0;
    SlotDrumWork *drum = FTBL.HLib_GetTaskParameter(work->rootWork->drum);
    short choices[4];
    Vector3 position;
    Vector3i rotation;
    switch (work->authorState) {
    case 0:
        do {
            FTBL.EV_SetCharaControllerFlags(SLOT_RYO, 2, 0);
            FTBL.EV_SetCharaControllerFlags(SLOT_RYO, 3, 0);
        } while (0);
        SlotSetChildrenRunning(work, 0);
        FTBL.AT_SetLocalBaseChara(SLOT_PLAYER, SLOT_NAME);
        position.x = 0.3f;
        position.y = 0;
        position.z = 0.8f;
        FTBL.EV_AT_SetPos(SLOT_PLAYER, 0x38000000, &position);
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.EV_AT_SetAngY_0(SLOT_PLAYER, 0x38000000, &rotation, 0);
        FTBL.GetCharaPosition(SLOT_PLAYER, -1, &position, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(SLOT_PLAYER, &rotation, 0x40000000);
        FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(SLOT_RYO), &position, rotation.y, 0, 0);
        work->authorState = 1;
        break;
    case 1:
        if (!FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SLOT_RYO), 58, 1))
            work->authorState = 2;
        break;
    case 2:
        delay = SlotExplain(work);
        work->authorState = 3;
        break;
    case 3:
        choices[0] = -1;
        choices[3] = -1;
        choices[1] = 36;
#if defined(SHENMUE_TARGET_S2_DC_EU)
        choices[2] = 23;
#else
        choices[2] = 34;
#endif
        FTBL.SetupControlSpeakAndUI(choices, 200, 0, 1);
        work->authorState = 4;
        break;
    case 4:
        delay = SlotChoose(work);
        break;
    case 6:
        delay = SlotCheckCredit(work);
        break;
    case 7:
        if (!FTBL.GetShouldRenderIcons(4)) {
            int cash = FTBL.GetNumBet();
            if (cash) {
                drum->credits = 5 * cash;
                work->coins = 5 * cash;
                FTBL.AddThisToCashOrSegaCoins(5 * cash, MONEY_SEGA_COINS);
                EVT_AT_StartMoneyCount(-cash, 130);
                work->authorState = 8;
            } else
                work->authorState = 9;
        }
        break;
    case 8:
        SlotSetChildrenRunning(work, 1);
        FTBL.EV_DisableCharacterDisplay(SLOT_RYO);
        work->state = 4;
        goto player;
    case 9:
        work->rootWork->state = 5;
        FTBL.EV_SetCharaControllerFlags(SLOT_RYO, 2, 1);
        FTBL.EV_SetCharaControllerFlags(SLOT_RYO, 3, 1);
        SlotSetChildrenRunning(work, 1);
    player:
        FTBL.HLib_SetCurrentTaskTo(SlotPlayer);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot_sa.c", 145);
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
    FTBL.DebugLogToFileRemoved("Mode  >>>> %d\n", work->authorState);
}
#else
// @verified - p
void AuthorStart(void *data) {
    auto *work = static_cast<SlotPlayerWork *>(data);
    auto *root = work->rootWork;
    auto *reels = Work<SlotDrumWork>(root->drum);
    int delay = 0;
    switch (work->authorState) {
    case 0: {
        Gravity(false);
        HLib::SetupTimedTask(root->machine, 0);
        HLib::SetupTimedTask(root->drum, 0);
        HLib::SetupTimedTask(root->cylinder, 0);
        AT_SetLocalBaseChara(playerModel, slot);
        EV_AT_SetPos(playerModel, EventTransformFlags::AllAxes, Vector3{0.30000001f, 0, 0.80000001f});
        EV_AT_SetAngY(playerModel, EventTransformFlags::AllAxes, Vector3i{});
        Vector3 position;
        Vector3i rotation;
        EV_GetCharaPosition(playerModel, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        GetScenarioCharacterEulerAngles(playerModel, &rotation, EventTransformFlags::World);
        mtwkCopyTransition(scenFindMotionwork(ryo), &position, rotation.y, 0, 0);
        work->authorState = 1;
        break;
    }
    case 1:
        if (!mtwkSetExtraFlag(scenFindMotionwork(ryo), 58, 1))
            work->authorState = 2;
        break;
    case 2:
        delay = Explain(work);
        work->authorState = 3;
        break;
    case 3: {
        std::int16_t choices[]{-1, 36, 23, -1};
        SetupControlSpeakAndUI(choices, 200, 0, 1);
        work->authorState = 4;
        break;
    }
    case 4:
        delay = Choose(work);
        break;
    case 6:
        reels = Work<SlotDrumWork>(root->drum);
        if (work->coins >= slotBet[root->machineIndex - 1]) {
            reels->credits = work->coins;
            work->authorState = 8;
        } else {
            SetMoneyRelatedUIElement(100, 0, 4);
            work->authorState = 7;
        }
        break;
    case 7:
        if (!GetShouldRenderIcons(RenderIconSlot::MoneyMessage)) {
            const int cash = static_cast<std::int32_t>(GetNumBet());
            if (cash) {
                reels->credits = 5 * cash;
                work->coins = 5 * cash;
                AddThisToCashOrSegaCoins(5 * cash, ECashOrCoins::Coins);
                PATI_StartMoneyCount(-cash, 130);
                work->authorState = 8;
            } else
                work->authorState = 9;
        }
        break;
    case 8:
        HLib::ResolveDeferredCallback(root->machine);
        HLib::ResolveDeferredCallback(root->drum);
        HLib::ResolveDeferredCallback(root->cylinder);
        EV_DisableCharacterDisplay(ryo);
        work->state = 4;
        HLib::SetCurrentTaskTo(Player);
        break;
    case 9:
        root->state = 5;
        Gravity(true);
        HLib::ResolveDeferredCallback(root->machine);
        HLib::ResolveDeferredCallback(root->drum);
        HLib::ResolveDeferredCallback(root->cylinder);
        HLib::SetCurrentTaskTo(Player);
        break;
    default:
        break;
    }
    if (delay)
        HLib::SetupTaskDelay(delay);
    DebugFileLogNullsub("SLOT\\eSLOT_et_slot_sa.c", 151, "Mode  >>>> %d\n", work->authorState);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
int SlotExplain(SlotPlayerWork *work) {
    SlotRootWork *root;
    work->coins = FTBL.GetPlayerStat(8);
    root = FTBL.HLib_GetTaskParameter(work->root);
    if (work->coins < slotBet[root->machineIndex - 1])
        SlotSerif("４ドルで２０枚か");
    else {
        switch (slotBet[root->machineIndex - 1]) {
        case 1:
            SlotSerif("この台は１ベットか。");
            break;
        case 5:
            SlotSerif("この台は５ベットか。");
            break;
        case 10:
            SlotSerif("この台は１０ベットか。");
            break;
        case 20:
            SlotSerif("この台は２０ベットか。");
            break;
        default:
            FTBL.EventAssertNullsub("./src/et_slot_sa.c", 180);
            break;
        }
    }
    FTBL.DebugLogToFileRemoved("Medal   >>>> %d\n", work->coins);
    FTBL.DebugLogToFileRemoved("SlotNum >>>> %d\n", root->machineIndex);
    FTBL.DebugLogToFileRemoved("Bet     >>>> %d\n", slotBet[root->machineIndex - 1]);
    return 45;
}
#else
// @verified - p
int Explain(SlotPlayerWork *work) {
    work->coins = static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::SegaCoins));
    SlotRootWork *root = Work<SlotRootWork>(work->root);
    const int bet = slotBet[root->machineIndex - 1];
    if (work->coins < bet)
        Serif("４ドルで２０枚か");
    else
        switch (bet) {
        case 1:
            Serif("この台は１ベットか。");
            break;
        case 5:
            Serif("この台は５ベットか。");
            break;
        case 10:
            Serif("この台は１０ベットか。");
            break;
        case 20:
            Serif("この台は２０ベットか。");
            break;
        default:
            break;
        }
    DebugFileLogNullsub("SLOT\\eSLOT_et_slot_sa.c", 186, "Medal   >>>> %d\n", work->coins);
    DebugFileLogNullsub("SLOT\\eSLOT_et_slot_sa.c", 187, "SlotNum >>>> %d\n", root->machineIndex);
    DebugFileLogNullsub("SLOT\\eSLOT_et_slot_sa.c", 188, "Bet     >>>> %d\n", bet);
    return 45;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
int SlotChoose(SlotPlayerWork *work) {
    if (!FTBL.GetShouldRenderIcons(2)) {
        if (FTBL.shenGetCtrlSpeakIconFlag() == 36) {
            unsigned char choice = (unsigned char)FTBL.GetRandomNumberInRange(3);
            switch (choice) {
            case 0:
                SlotSerif("やってみるか。");
                break;
            case 1:
                SlotSerif("遊んでみるか。");
                break;
            default:
                SlotSerif("少し遊ぶか。");
                break;
            }
            work->authorState = 6;
            return 20;
        } else {
            unsigned char choice = (unsigned char)FTBL.GetRandomNumberInRange(3);
            switch (choice) {
            case 0:
                SlotSerif("やめとくか。");
                break;
            case 1:
                SlotSerif("いや、やめとこう。");
                break;
            default:
                SlotSerif("今はやめとくか。");
                break;
            }
            work->authorState = 9;
            return 45;
        }
    }
    return 0;
}
#else
// @verified - p
int Choose(SlotPlayerWork *work) {
    if (GetShouldRenderIcons(RenderIconSlot::ActionSelector))
        return 0;
    const bool play = shenGetCtrlSpeakIconFlag() == 36;
    const std::uint8_t random = static_cast<std::uint8_t>(static_cast<std::int64_t>(GetRandomNumberInRange(3)));
    if (play) {
        Serif(random == 0 ? "やってみるか。" : random == 1 ? "遊んでみるか。" : "少し遊ぶか。");
        work->authorState = 6;
        return 20;
    }
    Serif(random == 0 ? "やめとくか。" : random == 1 ? "いや、やめとこう。" : "今はやめとくか。");
    work->authorState = 9;
    return 45;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
int SlotCheckCredit(SlotPlayerWork *work) {
    SlotDrumWork *drum = FTBL.HLib_GetTaskParameter(work->rootWork->drum);
    if (work->coins < slotBet[work->rootWork->machineIndex - 1]) {
        EVT_AT_MoneyUI(100, 0, 4, 0);
        work->authorState = 7;
    } else {
        drum->credits = work->coins;
        work->authorState = 8;
    }
    return 0;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotSetChildrenRunning(SlotPlayerWork *work, int running) {
    switch (running) {
    case 0:
        FTBL.HLib_SetupTimedTask(work->rootWork->machine, 0);
        FTBL.HLib_SetupTimedTask(work->rootWork->drum, 0);
        FTBL.HLib_SetupTimedTask(work->rootWork->cylinder, 0);
        break;
    case 1:
        FTBL.HLib_ResolveDeferredCallback(work->rootWork->machine);
        FTBL.HLib_ResolveDeferredCallback(work->rootWork->drum);
        FTBL.HLib_ResolveDeferredCallback(work->rootWork->cylinder);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot_sa.c", 267);
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotRetry(void *data) {
    SlotPlayerWork *work = data;
    int delay = 0;
    SlotDrumWork *drum = FTBL.HLib_GetTaskParameter(work->rootWork->drum);
    short choices[4];
    switch (work->authorState) {
    case 0: {
        unsigned char choice = (unsigned char)FTBL.GetRandomNumberInRange(3);
        switch (choice) {
        case 0:
            SlotSerif("コインが足りないな…");
            break;
        case 1:
            SlotSerif("これじゃ足りないか…");
            break;
        default:
            SlotSerif("コインが足りなくなったか…");
            break;
        }
        work->authorState = 1;
        break;
    }
    case 1:
        choices[0] = -1;
        choices[3] = -1;
        choices[1] = 37;
        choices[2] = 34;
        FTBL.SetupControlSpeakAndUI(choices, 200, 0, 1);
        work->authorState = 2;
        break;
    case 2:
        delay = SlotAskBuy(work);
        break;
    case 3:
        if (!FTBL.GetShouldRenderIcons(4)) {
            int cash = FTBL.GetNumBet();
            drum->credits = 5 * cash;
            work->coins = 5 * cash;
            FTBL.AddThisToCashOrSegaCoins(5 * cash, MONEY_SEGA_COINS);
            EVT_AT_StartMoneyCount(-cash, 130);
            work->authorState = 4;
        }
        break;
    case 4:
        FTBL.EV_DisableCharacterDisplay(SLOT_RYO);
        work->state = 4;
        FTBL.HLib_SetCurrentTaskTo(SlotPlayer);
        break;
    case 5:
        work->rootWork->state = 5;
        FTBL.EV_SetCharaControllerFlags(SLOT_RYO, 2, 1);
        FTBL.EV_SetCharaControllerFlags(SLOT_RYO, 3, 1);
        FTBL.HLib_SetCurrentTaskTo(SlotPlayer);
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_slot_sa.c", 339);
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
int SlotAskBuy(SlotPlayerWork *work) {
    if (!FTBL.GetShouldRenderIcons(2)) {
        if (FTBL.shenGetCtrlSpeakIconFlag() == 37) {
            unsigned char choice = (unsigned char)FTBL.GetRandomNumberInRange(3);
            switch (choice) {
            case 0:
                SlotSerif("続けてみるか。");
                break;
            case 1:
                SlotSerif("もう少し続けるか。");
                break;
            default:
                SlotSerif("もう少しやっていくか。");
                break;
            }
            work->authorState = 3;
            EVT_AT_MoneyUI(100, 0, 4, 20);
            return 20;
        } else {
            unsigned char choice = (unsigned char)FTBL.GetRandomNumberInRange(3);
            switch (choice) {
            case 0:
                SlotSerif("やめとくか。");
                break;
            case 1:
                SlotSerif("そろそろ終わるか。");
                break;
            default:
                SlotSerif("ここまでにしとこう。");
                break;
            }
            work->rootWork->state = 5;
            work->authorState = 5;
            return 45;
        }
    }
    return 0;
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotSerif(const char *text) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(SlotSerifEnd, 4, 11, SLOT_EVENT);
    FTBL.dbgPrintEventMessage(text);
    FTBL.HLib_SetupTimedTask(task, 40);
}
#else
// @verified - p
void Serif(const char *text) {
    auto *task = HLib::EnqueueTaskWithoutParameter(SerifEnd, 4, 0x0b, eventToken.name);
    dbgPrintEventMessage(text);
    HLib::SetupTimedTask(task, 40);
}
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
void SlotSerifEnd(void *data) {
    FTBL.ctrlStopSubtitles();
    FTBL.HLib_DestroyCurrentTask();
}
#else
// @verified - p
void SerifEnd(void *) {
    ctrlStopSubtitles();
    HLib::DestroyCurrentTask();
}
#endif
#endif

#if !defined(SHENMUE_EVENT_NATIVE_SLOT)
} // namespace
// @verified - p
void QueueSlot(std::uintptr_t argument) {
    auto *task = HLib::EnqueueTaskWithParameter(Main, 4, 0x0b, sizeof(SlotRootWork), eventToken);
    auto *work = Work<SlotRootWork>(task);
    work->self = work;
    work->task = task;
    work->player = nullptr;
    work->machine = nullptr;
    work->drum = nullptr;
    work->cylinder = nullptr;
    work->timer = 0;
    work->choice = 0;
    work->debug = 0;
    work->state = 1;
    work->machineIndex = *reinterpret_cast<const std::int32_t *>(argument);
    EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &work->playerPosition, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(ryo, &work->playerRotation, EventTransformFlags::World);
    EV_DisableCharacterDisplay(slotAuthors[work->machineIndex]);
    EV_EnableCharacterDisplay(slot);
    Vector3 position;
    Vector3i rotation;
    EV_GetCharaPosition(slotAuthors[work->machineIndex], CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(slotAuthors[work->machineIndex], &rotation, EventTransformFlags::World);
    EV_AT_SetPos(slot, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(slot, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("SLOT"), 0);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, playerModel);
}
const ScriptAreaDefinition slotScriptDefinition{.areaId = SHEN_NAME(SLOT), .field04 = 0, .init = SlotInitializationNullsub, .main = QueueSlot};
} // namespace shenmue::s2

#endif
