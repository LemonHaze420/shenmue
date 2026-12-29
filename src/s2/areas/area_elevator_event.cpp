#include "s2/areas/area_elevator_event.hpp"
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_library_tail_dc.h"
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define REN SHEN_NAME4('R', 'E', 'N', '_')
#define CABIN SHEN_NAME4('e', 'l', 'v', 'd')
#define PANEL SHEN_NAME4('e', 'l', 'v', 'p')
#define CURSOR SHEN_NAME4('e', 'l', 'v', 'y')
#define EVENT_TASK SHEN_NAME4('e', 'l', 'v', 'M')
#define BTEV SHEN_NAME4('B', 'T', 'E', 'V')
#define BTCC SHEN_NAME4('B', 'T', 'C', 'C')
#if defined(SHENMUE_ELEVATOR_ALTERNATE)
#define AREA "ELV2"
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define TABLE_MAP_LINE 719
#else
#define TABLE_MAP_LINE 748
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define TABLE_ACTOR_LINE 724
#else
#define TABLE_ACTOR_LINE 753
#endif
#define SOURCE "./src/et_elv_auto.c"
#else
#define AREA "ELVT"
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define TABLE_MAP_LINE 712
#else
#define TABLE_MAP_LINE 741
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define TABLE_ACTOR_LINE 717
#else
#define TABLE_ACTOR_LINE 746
#endif
#define SOURCE "./src/et_elv_auto.c"
#endif

#if defined(SHENMUE_ELEVATOR_DATA)
#include "s2/areas/area_elevator_event_data.hpp"
#else
ElevatorEventState elevatorState;
void Main(shen_name name) __attribute__((section(".text.entry")));
#endif
#else
#include "s2/areas/area_elevator_event_data.hpp"
#include "s2/area_event.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/elevator.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/hlib.hpp"
#include "s2/input.hpp"
#include "s2/inventory.hpp"
#include "s2/map_control.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include <bit>
#include <cstring>
#include "s2/area_names.hpp"

namespace shenmue::s2 {
namespace elevator_event {
constexpr shen_name ryo{SHEN_NAME(RYO_)};
constexpr shen_name ren{SHEN_NAME(REN_)};
constexpr shen_name cabin{0x64766c65U};
constexpr shen_name panel{0x70766c65U};
constexpr shen_name cursor{0x79766c65U};
constexpr std::uint32_t localXYZ = 0x38000000U;
constexpr std::uint32_t recursiveXYZ = 0x78000000U;
// Each overlay has its own 0x118-byte owner and constant tables.
ElevatorEventState elvtState{};
ElevatorEventState elv2State{};

template <bool Alternate> ElevatorEventState &State() {
    if constexpr (Alternate)
        return elv2State;
    else
        return elvtState;
}
template <bool Alternate> const char *Area() {
    return Alternate ? "ELV2" : "ELVT";
}
template <bool Alternate> std::array<std::int32_t, 58> &PressedHand() {
    if constexpr (Alternate)
        return elv2pressedHand;
    else
        return elvtpressedHand;
}
template <bool Alternate> std::array<std::int32_t, 58> &RestHand() {
    if constexpr (Alternate)
        return elv2restHand;
    else
        return elvtrestHand;
}
template <bool Alternate> const Vector3i &UpRotation() {
    if constexpr (Alternate)
        return elv2upRotation;
    else
        return elvtupRotation;
}
template <bool Alternate> const Vector3i &FloorRotation() {
    if constexpr (Alternate)
        return elv2floorRotation;
    else
        return elvtfloorRotation;
}

template <bool Alternate> void Main(shen_name elevator);
template <bool Alternate> void SceneChangeFirst(void *);
template <bool Alternate> void SceneChangeSecond(void *);
template <bool Alternate> void Cleanup();
template <bool Alternate> void InitCallback(void *);
template <bool Alternate> void ReleaseActors();
template <bool Alternate> void EventCallback(void *);
template <bool Alternate> std::int32_t ReadDirection();
template <bool Alternate> void BlendDirectionCursor();
template <bool Alternate> void SetupDirectionCursor();
template <bool Alternate> bool ReadFloor();
template <bool Alternate> void BlendFloorCursor();
template <bool Alternate> void SetupFloorCursor();
template <bool Alternate> void UpdateCurrentDigits();
template <bool Alternate> void UpdateButtonDigits();
void SetPart(shen_name character, std::uint16_t part, bool shown);
void PlayVoiceCallback(void *data);
void QueueVoice(const char *voice, std::int32_t delay);
void SetLocalPose(shen_name character, const Vector3 &position, const Vector3i &rotation) {
    EV_AT_SetPos(character, localXYZ, position);
    EV_AT_SetAngY(character, localXYZ, rotation);
}
void SetGravity(shen_name character, NpcCharacterControllerState enabled) {
    EV_SetCharaControllerFlags(character, 2, enabled);
    EV_SetCharaControllerFlags(character, 3, enabled);
}
template <bool Alternate> void PoseHand(bool pressed, std::int16_t ticks) {
    auto &command = pressed ? PressedHand<Alternate>() : RestHand<Alternate>();
    ApplyCharacterHandPoseCommand(ctrlGetCharaByName(cursor), 0, reinterpret_cast<std::byte *>(command.data()), ticks);
}
template <bool Alternate> bool RenPresent() {
    return (State<Alternate>().flags & 1) && DoesScenarioCharacterExist(ren);
}
Vector3 DirectionPosition(std::int32_t direction) {
    if (direction == 1)
        return {std::bit_cast<float>(0x3f847ae1U), std::bit_cast<float>(0x3f90e560U), 0.70999998f};
    return {std::bit_cast<float>(0x3f845a1dU), std::bit_cast<float>(0x3f910625U), 0.71899998f};
}
Vector3i DirectionRotation(std::int32_t direction) {
    return {direction == 1 ? 4551 : 2002, 3640, 0};
}
template <bool Alternate> void MoveCursor(float dz) {
    Vector3 position{};
    EV_GetCharaPosition(cursor, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    position.z += dz;
    EV_AT_SetPos(cursor, localXYZ, position);
}
template <bool Alternate> void SetRanges(float ryoStart, float ryoEnd, float renStart, float renEnd) {
    mtwkSetRegionFlag(scenFindMotionwork(ryo), 71, 0, MotionRegion::LowerBody);
    mtwkSetLayerFrameRange(scenFindMotionwork(ryo), ryoStart, ryoStart, ryoEnd, MotionRegion::LowerBody);
    if (RenPresent<Alternate>()) {
        mtwkSetRegionFlag(scenFindMotionwork(ren), 71, 0, MotionRegion::LowerBody);
        mtwkSetLayerFrameRange(scenFindMotionwork(ren), renStart, renStart, renEnd, MotionRegion::LowerBody);
    }
}
template <bool Alternate> const ElevatorEventFloorTable *SelectTable() {
    switch (g_currentMap.name) {
    case SHEN_NAME(QA00):
    case SHEN_NAME(QA11):
    case SHEN_NAME(QAE1):
    case SHEN_NAME(QAE6):
    case SHEN_NAME(QAW1):
    case SHEN_NAME(QAW6):
        if constexpr (Alternate)
            return elv2QA;
        else
            return elvtQA;
    case SHEN_NAME(QC00):
    case SHEN_NAME(QC01):
    case SHEN_NAME(QC06):
        if constexpr (Alternate)
            return elv2QC;
        else
            return elvtQC;
    case SHEN_NAME(QD00):
    case SHEN_NAME(QD01):
        if constexpr (Alternate)
            return elv2QD;
        else
            return elvtQD;
    case SHEN_NAME(QE00):
    case SHEN_NAME(QE01):
    case SHEN_NAME(QE06):
        if constexpr (Alternate)
            return elv2QE;
        else
            return elvtQE;
    case SHEN_NAME(QF00):
    case SHEN_NAME(QF01):
    case SHEN_NAME(QF02):
    case SHEN_NAME(QF06):
    case SHEN_NAME(QF39):
    case SHEN_NAME(QUG0):
    case SHEN_NAME(QKBT):
        if constexpr (Alternate)
            return elv2QF;
        else
            return elvtQF;
    case SHEN_NAME(QJBT):
        if constexpr (Alternate)
            return elv2QJ;
        else
            return elvtQJ;
    default:
        return nullptr;
    }
}
#endif

#if !defined(SHENMUE_ELEVATOR_DATA)
#if defined(SHENMUE_EVENT_OVERLAY)
void Main(shen_name name) {
    ElevatorEventState *state = &elevatorState;
    const ElevatorEventFloorTable *table = 0;
    unsigned int flags = 0;
    Vector3 position;
    unsigned int yaw;
    int status, i;
    FTBL.SetPlayerControlEnabled(0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetLoadingBusy();
#endif
    FTBL.EV_EventSetUpHelpIcon_0(85, 0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, AREA, 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, AREA, 0, 0);
    FTBL.EV_LoadCutsceneFromCurrentScene("0298E000");
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_FreeAuthorPak(1, "0354");
    FTBL.EV_FreeAuthorPak(1, "0355");
    FTBL.EV_FreeAuthorPak(1, "0304");
    FTBL.EV_FreeAuthorPak(1, "0298");
#endif
    switch (FTBL.GetElevatorTransform(name, &position, &yaw)) {
    case 0:
        break;
    case 1:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
#endif
        Cleanup();
        return;
    case 2:
        flags |= 32;
        break;
    }
    FTBL.HLib_EnqueueTaskWithoutParameter(InitCallback, 4, 11, EVENT_TASK);
    memset(state, 0, sizeof(*state));
    state->elevator = name;
    state->position = position;
    state->rotation.y = yaw;
    state->sourceFloor = FTBL.GetQronNextStream();
    state->flags |= flags;
    if (FTBL.EV_GetShenmueFlag(400))
        state->flags |= 1;
    state->floorTable = 0;
    switch (g_currentMap) {
    case SHEN_NAME4('Q', 'A', '0', '0'):
    case SHEN_NAME4('Q', 'A', '1', '1'):
    case SHEN_NAME4('Q', 'A', 'E', '1'):
    case SHEN_NAME4('Q', 'A', 'E', '6'):
    case SHEN_NAME4('Q', 'A', 'W', '1'):
    case SHEN_NAME4('Q', 'A', 'W', '6'):
#if defined(SHENMUE_ELEVATOR_ALTERNATE)
        table = elv2QA;
#else
        table = elvtQA;
#endif
        break;
    case SHEN_NAME4('Q', 'J', 'B', 'T'):
#if defined(SHENMUE_ELEVATOR_ALTERNATE)
        table = elv2QJ;
#else
        table = elvtQJ;
#endif
        break;
    case SHEN_NAME4('Q', 'C', '0', '0'):
    case SHEN_NAME4('Q', 'C', '0', '1'):
    case SHEN_NAME4('Q', 'C', '0', '6'):
#if defined(SHENMUE_ELEVATOR_ALTERNATE)
        table = elv2QC;
#else
        table = elvtQC;
#endif
        break;
    case SHEN_NAME4('Q', 'D', '0', '0'):
    case SHEN_NAME4('Q', 'D', '0', '1'):
#if defined(SHENMUE_ELEVATOR_ALTERNATE)
        table = elv2QD;
#else
        table = elvtQD;
#endif
        break;
    case SHEN_NAME4('Q', 'E', '0', '0'):
    case SHEN_NAME4('Q', 'E', '0', '1'):
    case SHEN_NAME4('Q', 'E', '0', '6'):
#if defined(SHENMUE_ELEVATOR_ALTERNATE)
        table = elv2QE;
#else
        table = elvtQE;
#endif
        break;
    case SHEN_NAME4('Q', 'F', '0', '0'):
    case SHEN_NAME4('Q', 'F', '0', '1'):
    case SHEN_NAME4('Q', 'F', '0', '2'):
    case SHEN_NAME4('Q', 'F', '0', '6'):
    case SHEN_NAME4('Q', 'F', '3', '9'):
    case SHEN_NAME4('Q', 'U', 'G', '0'):
    case SHEN_NAME4('Q', 'K', 'B', 'T'):
#if defined(SHENMUE_ELEVATOR_ALTERNATE)
        table = elv2QF;
#else
        table = elvtQF;
#endif
        break;
    default:
        FTBL.EventAssertNullsub(SOURCE, TABLE_MAP_LINE);
        break;
    }
    while (table->elevator) {
        if (name == table->elevator)
            state->floorTable = table;
        table++;
    }
    if (!state->floorTable)
        FTBL.EventAssertNullsub(SOURCE, TABLE_ACTOR_LINE);
    for (i = 0; i < 10; i++) {
        state->buttons[i].floor = state->floorTable->destinations[i].floor;
        state->buttons[i].area = state->floorTable->destinations[i].area;
        state->buttons[i].entry = state->floorTable->destinations[i].entry;
        state->buttons[i].flags = state->floorTable->destinations[i].flags;
    }
    for (i = 0; i < 10; i++) {
        if (((int (*)(shen_name, int))FTBL.GetAnimatedObjectState)(state->elevator, state->buttons[i].floor) && !(state->buttons[i].flags & 1) &&
            state->buttons[i].floor != -100 && state->buttons[i].floor != -101) {
            state->buttons[i].flags |= 8;
            if (state->buttons[i].floor != state->sourceFloor)
                state->buttons[i].flags |= 2;
        }
    }
    state->upperFloor = -15;
    state->lowerFloor = 48;
    for (i = 0; i < 10; i++)
        if (state->buttons[i].flags & 8) {
            state->upperFloor = state->upperFloor > state->buttons[i].floor ? state->upperFloor : state->buttons[i].floor;
            state->lowerFloor = state->lowerFloor < state->buttons[i].floor ? state->lowerFloor : state->buttons[i].floor;
        }
    if (((int (*)(shen_name, int))FTBL.GetAnimatedObjectState)(state->elevator, state->sourceFloor)) {
        if (state->sourceFloor != state->upperFloor)
            state->flags |= 2;
        if (state->sourceFloor != state->lowerFloor)
            state->flags |= 4;
    }
    if (((int (*)(shen_name))FTBL.GetCurrentElevatorFloor)(state->elevator) != state->sourceFloor)
        state->flags |= 16;
    FTBL.EV_AT_SetPos(CABIN, 0x78000000, &state->position);
    FTBL.EV_AT_SetAngY_0(CABIN, 0x78000000, &state->rotation, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {
        Vector3 playerPosition = {1, 0, 1};
        Vector3i playerRotation = {0, 0, 0};
        do {
            FTBL.EV_SetCharaControllerFlags(RYO, 2, 0);
            FTBL.EV_SetCharaControllerFlags(RYO, 3, 0);
        } while (0);
        FTBL.AT_SetLocalBaseChara(RYO, CABIN);
        FTBL.EV_AT_SetPos(RYO, 0x38000000, &playerPosition);
        FTBL.EV_AT_SetAngY_0(RYO, 0x38000000, &playerRotation, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0x2684, 0);
    }
#endif
    if (state->flags & 1)
        FTBL.CheckWarmStartNpcRoute(REN);
}
#else
template <bool Alternate> void Main(shen_name elevator) {
    using enum CameraState;
    SetPlayerControlEnabled(0);
    nullsub();
    EV_EventSetUpHelpIcon_0(85, 0);
    EV_SetNewSceneIndex();
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>(Area<Alternate>()), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>(Area<Alternate>()), 0);
    EV_LoadCutsceneFromCurrentScene("0298E000");
    for (const char *bank : {"0354", "0355", "0304", "0298"})
        EV_FreeAuthorPak(1, bank);
    Vector3 position{};
    std::uint32_t yaw{};
    const auto status = GetElevatorTransform(elevator, position, yaw) - 1;
    if (!status) {
        camCtrlSetFovTransitionTo(true);
        camCtrlSetState(Init);
        Cleanup<Alternate>();
        return;
    }
    HLib::EnqueueTaskWithoutParameter(InitCallback<Alternate>, 4, 0x0b, ELEVATOR_EVENT_TASK.name);
    auto &state = State<Alternate>();
    state = {};
    state.position = position;
    state.rotation.y = std::bit_cast<std::int32_t>(yaw);
    state.elevator = elevator;
    state.sourceFloor = GetQronNextStream();
    if (status == 1)
        state.flags |= 0x20;
    if (EV_GetShenmueFlag(0x190))
        state.flags |= 1;
    for (auto *table = SelectTable<Alternate>(); table->elevator.name; ++table)
        if (table->elevator.name == elevator.name)
            state.floorTable = table;
    for (std::size_t index = 0; index < 10; ++index) {
        const auto &source = state.floorTable->destinations[index];
        auto &row = state.buttons[index];
        row.floor = source.floor;
        row.flags = source.flags;
        row.area = source.area;
        row.entry = source.entry;
        if (IsElevatorFloorValid(elevator, static_cast<std::int16_t>(row.floor)) && !(row.flags & 1) && row.floor != -100 && row.floor != -101) {
            row.flags |= 8;
            if (row.floor != state.sourceFloor)
                row.flags |= 2;
        }
    }
    state.upperFloor = -15;
    state.lowerFloor = 48;
    for (const auto &row : state.buttons)
        if (row.flags & 8) {
            if (row.floor > state.upperFloor)
                state.upperFloor = row.floor;
            if (row.floor < state.lowerFloor)
                state.lowerFloor = row.floor;
        }
    if (IsElevatorFloorValid(elevator, static_cast<std::int16_t>(state.sourceFloor))) {
        if (state.sourceFloor != state.upperFloor)
            state.flags |= 2;
        if (state.sourceFloor != state.lowerFloor)
            state.flags |= 4;
    }
    if (GetCurrentElevatorFloor(elevator) != state.sourceFloor)
        state.flags |= 0x10;
    EV_AT_SetPos(cabin, recursiveXYZ, state.position);
    EV_AT_SetAngY(cabin, recursiveXYZ, state.rotation);
    if (state.flags & 1)
        EV_CheckWarmStartNpcRoute(ren);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void SceneChangeFirst(void *data) {
    ElevatorEventState *state = &elevatorState;
    if (((int (*)(shen_name))FTBL.GetCurrentElevatorFloor)(state->elevator) == state->destination) {
        FTBL.HLib_SetCurrentTaskTo(SceneChangeSecond);
        FTBL.EVS_LoopCamera(1042, CABIN, CABIN);
        FTBL.HLib_SetupTaskDelay(60);
    }
}
#else
template <bool Alternate> void SceneChangeFirst(void *) {
    const auto &state = State<Alternate>();
    if (GetCurrentElevatorFloor(state.elevator) != state.destination)
        return;
    HLib::SetCurrentTaskTo(SceneChangeSecond<Alternate>);
    EVS_LoopCamera(1042, cabin, cabin);
    HLib::SetupTaskDelay(60);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void SceneChangeSecond(void *data) {
    ElevatorEventState *state = &elevatorState;
    Vector3 position = {0, 0, 1};
    int yaw;
    FTBL.ApplyScenarioTranslationAndRotation(&state->position, &state->rotation, &position);
    yaw = state->rotation.y + 32768;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {
        register unsigned int byteOffset __asm__("r6");
        char *areaRows;
        register char *areaBase __asm__("r1");
        register shen_name selectedArea __asm__("r4");
        char *entryRows;
        register unsigned int entryByteOffset __asm__("r2");
        FTBL.Queue_task_scnchg_1(({
            byteOffset = state->selection * sizeof(state->buttons[0]);
            areaBase = (char *)state;
            areaBase += (unsigned int)&((ElevatorEventState *)0)->buttons[0].area;
            areaRows = areaBase;
            selectedArea = *(shen_name *)(areaRows + byteOffset);
            __asm__("" : "+r"(selectedArea) : "r"(areaBase));
            selectedArea;
        }),
            ({
                entryByteOffset = state->selection * sizeof(state->buttons[0]);
                entryRows = (char *)&state->buttons[0].area;
                entryRows += (unsigned int)&((ElevatorEventButton *)0)->entry - (unsigned int)&((ElevatorEventButton *)0)->area;
                *(int *)(entryRows + entryByteOffset);
            }),
            state->destination, &position, yaw);
    }
#else
    FTBL.Queue_task_scnchg_1(state->buttons[state->selection].area, state->buttons[state->selection].entry, state->destination, &position, yaw);
#endif
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (state->buttons[state->selection].area == SHEN_NAME4('Q', 'K', 'B', 'T')) {
        do {
            if (FTBL.GetItemState(34))
                FTBL.RemoveInventoryItem(34, 1);
        } while (0);
        do {
            if (FTBL.GetItemState(29))
                FTBL.RemoveInventoryItem(29, 1);
        } while (0);
        do {
            if (FTBL.GetItemState(33))
                FTBL.RemoveInventoryItem(33, 1);
        } while (0);
        do {
            if (FTBL.GetItemState(32))
                FTBL.RemoveInventoryItem(32, 1);
        } while (0);
        do {
            if (FTBL.GetItemState(30))
                FTBL.RemoveInventoryItem(30, 1);
        } while (0);
        if (FTBL.GetItemState(31))
            FTBL.RemoveInventoryItem(31, 1);
    }
#endif
    FTBL.HLib_DestroyCurrentTask();
}
#else
template <bool Alternate> void SceneChangeSecond(void *) {
    const ElevatorEventState &state = State<Alternate>();
    const ElevatorEventButton &destination = state.buttons[state.selection];
    Vector3 position{0, 0, 1};
    scenApplyTransRot(&state.position, &state.rotation, &position);
    QueueQronElevatorSceneChange(destination.area, destination.entry, static_cast<std::int16_t>(state.destination), position, state.rotation.y + 32768);
    if (destination.area.name == SHEN_NAME(QKBT))
        for (const std::int32_t item : {34, 29, 33, 32, 30, 31})
            if (GetItemState(item))
                RemoveInventoryItem(item, 1);
    HLib::DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void Cleanup(void) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_FreeAuthorPak(0, "0354");
    FTBL.EV_FreeAuthorPak(0, "0355");
    FTBL.EV_FreeAuthorPak(0, "0304");
    FTBL.EV_FreeAuthorPak(0, "0298");
#endif
    FTBL.scenFreeEvent(AREA);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, AREA, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.camCtrlSetState(0);
#endif
    FTBL.SetPlayerControlEnabled(1);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.FinishLoading();
#endif
}
#else
template <bool Alternate> void Cleanup() {
    for (const char *bank : {"0354", "0355", "0304", "0298"})
        EV_FreeAuthorPak(0, bank);
    scenFreeEvent(Area<Alternate>());
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(Area<Alternate>()), 0);
    SetPlayerControlEnabled(1);
    sbtLoadProgram();
    EV_NPC_NewLoadSw(1);
    EV_EventSetUpHelpIcon_0(0, 0);
    FinishLoading();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void InitCallback(void *data) {
    ElevatorEventState *state = &elevatorState;
    int i;
    if (!(state->flags & 1) || FTBL.ForceLoadNpc(REN)) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        Vector3 position = {1, 0, 1};
        Vector3i rotation = {0, 0, 0};
        do {
            FTBL.EV_SetCharaControllerFlags(RYO, 2, 0);
            FTBL.EV_SetCharaControllerFlags(RYO, 3, 0);
        } while (0);
        FTBL.AT_SetLocalBaseChara(RYO, CABIN);
        FTBL.EV_AT_SetPos(RYO, 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(RYO, 0x38000000, &rotation, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0x2684, 0);
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(RYO), 1, 0);
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(RYO), 16, 1);
#endif
        if ((state->flags & 1) && FTBL.DoesScenarioCharacterExist(REN)) {
            Vector3 renPosition = {-.1f, 0, 1.3f};
            Vector3i renRotation = {0, 0, 0};
            FTBL.EV_SetCharacterAlphaEnabled(REN, 0);
            FTBL.AT_SetLocalBaseChara(REN, CABIN);
            do {
                FTBL.EV_SetCharaControllerFlags(REN, 2, 0);
                FTBL.EV_SetCharaControllerFlags(REN, 3, 0);
            } while (0);
            FTBL.EV_AT_SetPos(REN, 0x38000000, &renPosition);
            FTBL.EV_AT_SetAngY_0(REN, 0x38000000, &renRotation, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(REN), 71, 0, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(REN), 0x2682, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(REN), 1, 0);
            FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(REN), 16, 1);
#endif
        }
        {
            float cursorLight[] = {1, .3f, .3f, .3f};
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(CURSOR));
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(CURSOR), 1, 0, 0);
            FTBL.SetScenarioReflectorBoardValues(CURSOR, cursorLight);
        }
        {
            Vector3 panelPosition = {1.1f, .9f, -.12f};
            Vector3i panelRotation = {0, 32768, 0};
            float panelLight[] = {.1f, .1f, .1f, .1f};
            FTBL.AT_SetLocalBaseChara(PANEL, CABIN);
            FTBL.EV_AT_SetPos(PANEL, 0x38000000, &panelPosition);
            FTBL.EV_AT_SetAngY_0(PANEL, 0x38000000, &panelRotation, 0);
            FTBL.EV_EnableCharacterDisplay(PANEL);
            FTBL.SetScenarioReflectorBoardValues(PANEL, panelLight);
        }
        for (i = 0; i < 10; i++) {
            Vector3 buttonPosition = {1.14f, 1.23f, -.13f};
            Vector3i buttonRotation = {0, 32768, 0};
            state->buttons[i].character = FTBL.CreateEventCharacter(3, "ELVTTBBG", 0);
            FTBL.AT_SetLocalBaseChara(state->buttons[i].character, CABIN);
            buttonPosition.x -= (i / 5) * .090000004f;
            buttonPosition.y += (i % 5) * .090000004f;
            FTBL.EV_AT_SetPos(state->buttons[i].character, 0x38000000, &buttonPosition);
            FTBL.EV_AT_SetAngY_0(state->buttons[i].character, 0x38000000, &buttonRotation, 0);
            FTBL.EV_EnableCharacterDisplay(state->buttons[i].character);
        }
        FTBL.EVS_LoopCamera(1000, CABIN, CABIN);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.camCtrlSetFovTransitionTo(1);
#endif
        UpdateCurrentDigits(state);
        UpdateButtonDigits(state);
        SetupDirectionCursor(state);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        state->phase = 0;
        if (!(state->flags & 6)) {
            FTBL.EV_DisableCharacterDisplay(CURSOR);
            state->phase = 20;
        } else {
            state->phase = 0;
            FTBL.FinishLoading();
            switch (g_currentMap) {
            case SHEN_NAME4('Q', 'K', 'B', 'T'):
                if (state->elevator == SHEN_NAME4('R', '5', '9', '7')) {
                    FTBL.EV_DisableCharacterDisplay(CURSOR);
                    state->phase = 18;
                }
                break;
            case SHEN_NAME4('Q', 'F', '3', '9'):
                if (state->elevator == SHEN_NAME4('R', '5', '9', '8')) {
                    FTBL.EV_DisableCharacterDisplay(CURSOR);
                    state->phase = 19;
                }
                break;
            }
        }
#endif
        FTBL.HLib_SetCurrentTaskTo(EventCallback);
    }
}
#else
template <bool Alternate> void InitCallback(void *) {
    auto &state = State<Alternate>();
    if ((state.flags & 1) && !EV_ForceLoadNpc(ren))
        return;
    SetGravity(ryo, NpcCharacterControllerState::Disabled);
    AT_SetLocalBaseChara(ryo, cabin);
    SetLocalPose(ryo, {1, 0, 1}, {});
    mtwkSetRegionFlag(scenFindMotionwork(ryo), 71, 0, MotionRegion::LowerBody);
    mtwkRequestMotion(scenFindMotionwork(ryo), 0x2684, MotionRegion::LowerBody);
    mtwkSetSpeed(scenFindMotionwork(ryo), 1, MotionRegion::LowerBody);
    SetClothFlag(ctrlGetCharaByName(ryo), 16, 1);
    if (RenPresent<Alternate>()) {
        EV_SetCharacterAlphaEnabled(ren, false);
        AT_SetLocalBaseChara(ren, cabin);
        SetGravity(ren, NpcCharacterControllerState::Disabled);
        SetLocalPose(ren, {-0.1f, 0, 1.3f}, {});
        mtwkSetRegionFlag(scenFindMotionwork(ren), 71, 0, MotionRegion::LowerBody);
        mtwkRequestMotion(scenFindMotionwork(ren), 0x2682, MotionRegion::LowerBody);
        mtwkSetSpeed(scenFindMotionwork(ren), 1, MotionRegion::LowerBody);
        SetClothFlag(ctrlGetCharaByName(ren), 16, 1);
    }
    SetLowQualityHands(ctrlGetCharaByName(cursor));
    SetHighModelXYZ(ctrlGetCharaByName(cursor), 1, 0, 0);
    Vector4 cursorLight{1, 0.3f, 0.3f, 0.3f};
    SetScenarioReflectorBoardValues(cursor, &cursorLight);
    AT_SetLocalBaseChara(panel, cabin);
    SetLocalPose(panel, {1.1f, 0.9f, -0.12f}, {0, 32768, 0});
    EnableScenarioCharacterDisplay(panel);
    Vector4 panelLight{0.1f, 0.1f, 0.1f, 0.1f};
    SetScenarioReflectorBoardValues(panel, &panelLight);
    for (std::int32_t index = 0; index < 10; ++index) {
        auto &row = state.buttons[index];
        row.character = CreateEventCharacter(CharacterCreationHighModel, reinterpret_cast<const std::byte *>("ELVTTBBG"), {});
        AT_SetLocalBaseChara(row.character, cabin);
        SetLocalPose(row.character, {1.14f - (index / 5) * 0.090000004f, 1.23f + (index % 5) * 0.090000004f, -0.13f}, {0, 32768, 0});
        EnableScenarioCharacterDisplay(row.character);
    }
    EVS_LoopCamera(1000, cabin, cabin);
    UpdateCurrentDigits<Alternate>();
    UpdateButtonDigits<Alternate>();
    SetupDirectionCursor<Alternate>();
    state.phase = 0;
    if (state.flags & 6) {
        FinishLoading();
        if (g_currentMap == AREA_QF39 && state.elevator.name == SHEN_NAME(R598)) {
            DisableScenarioCharacterDisplay(cursor);
            state.phase = 19;
        } else if (g_currentMap.name == SHEN_NAME(QKBT) && state.elevator.name == SHEN_NAME(R597)) {
            DisableScenarioCharacterDisplay(cursor);
            state.phase = 18;
        }
    } else {
        DisableScenarioCharacterDisplay(cursor);
        state.phase = 20;
    }
    HLib::SetCurrentTaskTo(EventCallback<Alternate>);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ReleaseActors(void) {
    ElevatorEventState *state = &elevatorState;
    int i;
    do {
        FTBL.EV_SetCharaControllerFlags(RYO, 2, 1);
        FTBL.EV_SetCharaControllerFlags(RYO, 3, 1);
    } while (0);
    FTBL.AT_SetLocalBaseChara(RYO, -1);
    if ((state->flags & 1) && FTBL.DoesScenarioCharacterExist(REN)) {
        FTBL.AT_SetLocalBaseChara(REN, -1);
        do {
            FTBL.EV_SetCharaControllerFlags(REN, 2, 1);
            FTBL.EV_SetCharaControllerFlags(REN, 3, 1);
        } while (0);
        FTBL.EV_SetCharacterAlphaEnabled(REN, 1);
        FTBL.npcLockUnlock(REN);
        FTBL.npcFree(REN);
    }
    for (i = 0; i < 10; i++) {
        FTBL.AT_SetLocalBaseChara(state->buttons[i].character, -1);
        FTBL.SetScenarioCharacterKillMode(state->buttons[i].character, 1);
    }
    FTBL.AT_SetLocalBaseChara(PANEL, -1);
    FTBL.AT_SetLocalBaseChara(CURSOR, -1);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(CURSOR), 0, 0, 0);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(CURSOR));
}
#else
template <bool Alternate> void ReleaseActors() {
    auto &state = State<Alternate>();
    SetGravity(ryo, NpcCharacterControllerState::Enabled);
    AT_SetLocalBaseChara(ryo, EVENT_CHARACTER_INVALID);
    if (RenPresent<Alternate>()) {
        AT_SetLocalBaseChara(ren, EVENT_CHARACTER_INVALID);
        SetGravity(ren, NpcCharacterControllerState::Enabled);
        EV_SetCharacterAlphaEnabled(ren, true);
        EV_npcLockUnlock(ren);
        EV_npcFree(ren);
    }
    for (auto &button : state.buttons) {
        AT_SetLocalBaseChara(button.character, EVENT_CHARACTER_INVALID);
        SetScenarioCharacterKillMode(button.character, 1);
    }
    AT_SetLocalBaseChara(panel, EVENT_CHARACTER_INVALID);
    AT_SetLocalBaseChara(cursor, EVENT_CHARACTER_INVALID);
    SetHighModelXYZ(ctrlGetCharaByName(cursor), 0, 0, 0);
    hndlSetFlags(ctrlGetCharaByName(cursor));
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void EventCallback(void *data) {
    ElevatorEventState *state = &elevatorState;
    switch (state->phase) {
    case 0: {
        int result = ReadDirection(state);
        if (result == 1 || result == 2) {
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(CURSOR), 0, pressedHand, 10);
            state->ticks = 10;
            state->phase = 1;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.SetLoadingBusy();
#endif
        } else if (result == 3) {
            Vector3 position = {.5f, 0, 1};
            Vector3i rotation = {0, 0, 0};
            FTBL.EV_AT_SetPos(RYO, 0x38000000, &position);
            FTBL.EV_AT_SetAngY_0(RYO, 0x38000000, &rotation, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            do {
                FTBL.camCtrlSetFovTransitionTo(1);
            } while (0);
#else
            do {
                FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(RYO), 16, 1);
            } while (0);
            state->flags |= 64;
#endif
            state->phase = 16;
        }
        break;
    }
    case 1: {
        Vector3 position;
        FTBL.GetCharaPosition(CURSOR, -1, &position, 0);
        position.z -= .0020000001f;
        FTBL.EV_AT_SetPos(CURSOR, 0x38000000, &position);
        if (--state->ticks < 1) {
            FTBL.Loop3DSoundEffect(0x4b5);
            if (!(state->flags & 32)) {
                if (state->direction == 2)
                    FTBL.SetAnimatedObjectFlags(state->elevator, 1, 1);
                else
                    FTBL.SetAnimatedObjectFlags(state->elevator, 0, 1);
            }
            state->ticks = 10;
            state->phase = 2;
        }
        break;
    }
    case 2:
        if (--state->ticks < 1) {
            if (!(state->flags & 32)) {
#if defined(SHENMUE_ELEVATOR_ALTERNATE)
                {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                    FTBL.spmFadeOut(0);
#endif
                    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                    FTBL.HLib_SetupTaskDelay(30);
                    state->phase = 3;
                }
#else
                {
                    FTBL.EV_DisableCharacterDisplay(CURSOR);
                    FTBL.EVS_LoopCamera(1010, CABIN, CABIN);
                    if (state->flags & 16)
                        FTBL.Loop3DSoundEffect(0xb40);
                    state->phase = 3;
                }
#endif
            } else {
                FTBL.EV_DisableCharacterDisplay(CURSOR);
                state->phase = 17;
            }
        }
        break;
    case 3:
        FTBL.SetAnimatedObjectFlags(state->elevator, 1, 0);
        FTBL.SetAnimatedObjectFlags(state->elevator, 0, 0);
#if defined(SHENMUE_ELEVATOR_ALTERNATE)
        FTBL.EV_DisableCharacterDisplay(CURSOR);
        if (FTBL.EV_GetShenmueFlag(0x164)) {
            FTBL.LoadCutsceneAndSoundProgramForArea();
            FTBL.LoadAreaFunc_Wrapper_0("BTEL.EV3", 0);
            FTBL.ExecuteCurrAreaMainFunc("BTEL.EV3", 0);
            FTBL.EV_stepSetFlags(0x164, 0);
            ReleaseActors();
            FTBL.scenFreeEvent(AREA);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, AREA, 0, 0);
            FTBL.camCtrlSetState(0);
            FTBL.EV_EventSetUpHelpIcon_0(0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.FinishLoading();
#endif
            FTBL.HLib_DestroyCurrentTask();
        }
#else
        if (!((int (*)(shen_name, int, int))FTBL.SetAnimatedObjectDestination)(state->elevator, state->sourceFloor, state->direction))
            return;
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0x2683, 0);
        FTBL.SetMotionLayerFrameRange(FTBL.scenFindMotionwork(RYO), 0, 0, 160, 0);
        if ((state->flags & 1) && FTBL.DoesScenarioCharacterExist(REN)) {
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(REN), 0x2681, 0);
            FTBL.SetMotionLayerFrameRange(FTBL.scenFindMotionwork(REN), 45, 45, 200, 0);
        }
        UpdateCurrentDigits(state);
        state->phase = 4;
        break;
#endif
    case 4:
        if (FTBL.GetMotionFrame(FTBL.scenFindMotionwork(RYO), 0) > 80) {
            FTBL.EVS_LoopCamera(1020, CABIN, CABIN);
            state->phase = 5;
        }
        break;
    case 5: {
        float frame = FTBL.GetMotionFrame(FTBL.scenFindMotionwork(RYO), 0);
#if defined(SHENMUE_ELEVATOR_ALTERNATE) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (!(frame <= 155)) {
#else
        if (frame > 155) {
#endif
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 0, 0);
            FTBL.SetMotionLayerFrameRange(FTBL.scenFindMotionwork(RYO), 300, 300, 301, 0);
            if ((state->flags & 1) && FTBL.DoesScenarioCharacterExist(REN)) {
                FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(REN), 71, 0, 0);
                FTBL.SetMotionLayerFrameRange(FTBL.scenFindMotionwork(REN), 200, 200, 200, 0);
            }
            SetupFloorCursor(state);
            FTBL.EVS_LoopCamera(1031, CURSOR, CURSOR);
            state->phase = 6;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.FinishLoading();
#endif
        }
        break;
    }
    case 6:
        if (ReadFloor(state)) {
            if (state->destination == -1000) {
                FTBL.SetAnimatedObjectDestination(state->elevator, state->sourceFloor, 0);
                FTBL.EV_DisableCharacterDisplay(CURSOR);
                state->phase = 12;
            } else {
                FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(CURSOR), 0, pressedHand, 10);
                state->ticks = 10;
                state->phase = 7;
            }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.SetLoadingBusy();
#endif
        }
        break;
    case 7: {
        Vector3 position;
        FTBL.GetCharaPosition(CURSOR, -1, &position, 0);
        position.z -= .0020000001f;
        FTBL.EV_AT_SetPos(CURSOR, 0x38000000, &position);
        if (--state->ticks < 1) {
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(CURSOR), 0, restHand, 10);
            if (state->buttons[state->selection].flags & 2) {
                FTBL.Loop3DSoundEffect(0x4b5);
                SetPart(state->buttons[state->selection].character, 231, 0);
                SetPart(state->buttons[state->selection].character, 232, 0);
                SetPart(state->buttons[state->selection].character, 233, 1);
            } else
                FTBL.Loop3DSoundEffect(0x9b4);
            state->ticks = 10;
            state->phase = 8;
        }
        break;
    }
    case 8: {
        Vector3 position;
        FTBL.GetCharaPosition(CURSOR, -1, &position, 0);
        position.z += .0020000001f;
        FTBL.EV_AT_SetPos(CURSOR, 0x38000000, &position);
        if (--state->ticks < 1) {
            if (state->buttons[state->selection].flags & 2) {
                FTBL.spmFadeOutBank(2, 60);
                state->phase = 9;
            } else {
                state->phase = 6;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.FinishLoading();
#endif
            }
        }
        break;
    }
    case 9:
        if (((int (*)(shen_name, shen_name, int, int))FTBL.SetAnimatedObjectMotionRange)(RYO, state->elevator, state->sourceFloor, state->destination)) {
            FTBL.EV_DisableCharacterDisplay(CURSOR);
            if (state->buttons[state->selection].area && state->buttons[state->selection].area != g_currentMap) {
                FTBL.HLib_EnqueueTaskWithoutParameter(SceneChangeFirst, 4, 11, EVENT_TASK);
                state->flags |= 8;
            } else {
                Vector3 position;
                FTBL.qronSetFloor(state->destination);
                FTBL.GetCharaPosition(CABIN, -1, &position, 0x40000000);
                position.y = FTBL.GetQronTemporaryFloorHeight();
                FTBL.EV_AT_SetPos(CABIN, 0x78000000, &position);
                FTBL.spmFadeInBank(2, 60);
            }
            FTBL.EVS_LoopCamera(1041, CABIN, CABIN);
            state->phase = 10;
        }
        break;
    case 10:
        UpdateCurrentDigits(state);
        if (((int (*)(shen_name, shen_name))FTBL.FinishAnimatedObjectTransition)(RYO, state->elevator)) {
            if (state->flags & 8)
                state->phase = 11;
            else
                state->phase = 12;
        }
        break;
    case 11:
        break;
    case 12:
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 0, 0);
        FTBL.SetMotionLayerFrameRange(FTBL.scenFindMotionwork(RYO), 520, 520, 620, 0);
        if ((state->flags & 1) && FTBL.DoesScenarioCharacterExist(REN)) {
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(REN), 71, 0, 0);
            FTBL.SetMotionLayerFrameRange(FTBL.scenFindMotionwork(REN), 540, 540, 630, 0);
        }
        FTBL.EVS_LoopCamera(1055, CABIN, CABIN);
        state->phase = 13;
        break;
    case 13:
        if (FTBL.GetMotionFrame(FTBL.scenFindMotionwork(RYO), 0) > 560) {
            FTBL.CancelAnimatedObjectTransition(state->elevator);
            state->phase = 14;
        }
        break;
    case 14:
        if (FTBL.GetMotionFrame(FTBL.scenFindMotionwork(RYO), 0) > 600)
            state->phase = 15;
        break;
    case 15:
        if (!((int (*)(shen_name))FTBL.CancelAnimatedObjectTransition)(state->elevator))
            return;
        {
            Vector3i rotation;
            FTBL.GetScenarioCharacterEulerAngles(RYO, &rotation, 0x02000000);
            FTBL.EV_AT_SetAngY_0(RYO, 0x38000000, &rotation, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf003, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            do {
                FTBL.camCtrlSetFovTransitionTo(0);
            } while (0);
#else
            state->flags &= ~64;
#endif
            state->phase = 16;
        }
        break;
    case 16:
        ReleaseActors();
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (state->flags & 64)
            FTBL.camCtrlSetFovTransitionTo(1);
        else
            FTBL.camCtrlSetFovTransitionTo(0);
        FTBL.camCtrlSetState(0);
#endif
        Cleanup();
        FTBL.HLib_DestroyCurrentTask();
        break;
    case 17: {
        int exitDelay = 0;
        FTBL.EVS_LoopCamera(2000, CABIN, CABIN);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (FTBL.EV_GetShenmueFlag(0x30a)) {
            FTBL.EV_stepSetFlags(0x30a, 0);
            QueueEventMessage("●青動かないな…", exitDelay, 30);
            exitDelay += 30;
            QueueEventMessage("●青電源を入れればうごくのか…", exitDelay, 30);
            exitDelay += 30;
        } else {
            QueueEventMessage("●青やっぱり動かないな…", exitDelay, 30);
            exitDelay += 30;
            QueueEventMessage("●青エレベーターの鍵を使えば…", exitDelay, 30);
            exitDelay += 30;
        }
#else
        if (FTBL.EV_GetShenmueFlag(0x30a)) {
            FTBL.EV_stepSetFlags(0x30a, 0);
            QueueVoice("0304A001", exitDelay);
            exitDelay += 85;
            QueueVoice("0304A039", exitDelay);
            exitDelay += 90;
        } else if (FTBL.EV_GetShenmueFlag(0x3f6)) {
            QueueVoice("0304A040", exitDelay);
            exitDelay += 75;
            QueueVoice("0304A041", exitDelay);
            exitDelay += 90;
        } else if (FTBL.EV_GetShenmueFlag(0x421)) {
            QueueVoice("0304A001", exitDelay);
            exitDelay += 85;
            QueueVoice("0304A028", exitDelay);
            exitDelay += 90;
        } else {
            QueueVoice("0304A044", exitDelay);
            exitDelay += 155;
        }
        state->flags |= 64;
#endif
        if (exitDelay)
            FTBL.HLib_SetupTaskDelay(exitDelay);
        state->phase = 16;
        break;
    }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 18: {
        int exitDelay = 0;
        FTBL.DebugLogToFileRemoved("----- elevator QKBT -----\n");
        QueueVoice("0354A001", exitDelay);
        exitDelay += 75;
        QueueVoice("0354A002", exitDelay);
        exitDelay += 75;
        state->flags |= 64;
        if (exitDelay)
            FTBL.HLib_SetupTaskDelay(exitDelay);
        state->phase = 16;
        break;
    }
    case 19: {
        int exitDelay = 80;
        FTBL.DebugLogToFileRemoved("----- elevator QF39 -----\n");
        QueueVoice("0355A001", 0);
        if (FTBL.shenGetRandomInt32(2) == 1) {
            QueueVoice("0355A002", exitDelay);
            exitDelay += 65;
        } else {
            QueueVoice("0355A003", exitDelay);
            exitDelay += 55;
        }
        state->flags |= 64;
        if (exitDelay)
            FTBL.HLib_SetupTaskDelay(exitDelay);
        state->phase = 16;
        break;
    }
    case 20: {
        int exitDelay = 0;
        FTBL.DebugLogToFileRemoved("----- elevator cross -----\n");
        switch (FTBL.shenGetRandomInt32(3)) {
        case 1:
            QueueVoice("0298A035", exitDelay);
            exitDelay += 70;
            break;
        case 2:
            QueueVoice("0298A036", exitDelay);
            exitDelay += 70;
            break;
        default:
            QueueVoice("0298A037", exitDelay);
            exitDelay += 90;
            break;
        }
        state->flags |= 64;
        if (exitDelay)
            FTBL.HLib_SetupTaskDelay(exitDelay);
        state->phase = 16;
        break;
    }
#endif
    }
}
#else
template <bool Alternate> void EventCallback(void *) {
    using enum CameraState;
    ElevatorEventState &state = State<Alternate>();
    switch (state.phase) {
    case 0: {
        const auto result = ReadDirection<Alternate>();
        if (result == 1 || result == 2) {
            PoseHand<Alternate>(true, 10);
            state.ticks = 10;
            state.phase = 1;
            nullsub();
        } else if (result == 3) {
            SetLocalPose(ryo, {0.5f, 0, 1}, {});
            SetClothFlag(ctrlGetCharaByName(ryo), 16, 1);
            state.flags |= 0x40;
            state.phase = 16;
        }
        return;
    }
    case 1:
        MoveCursor<Alternate>(-0.0020000001f);
        if (--state.ticks < 1) {
            Loop3DSoundEffect(0x4b5);
            if (!(state.flags & 0x20))
                SetElevatorIndicatorFlag(state.elevator, state.direction == 2, 1);
            state.ticks = 10;
            state.phase = 2;
        }
        return;
    case 2:
        if (--state.ticks < 1) {
            if (state.flags & 0x20) {
                DisableScenarioCharacterDisplay(cursor);
                state.phase = 17;
            } else if constexpr (Alternate) {
                spmFadeOut();
                SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                HLib::SetupTaskDelay(30);
                state.phase = 3;
            } else {
                DisableScenarioCharacterDisplay(cursor);
                EVS_LoopCamera(1010, cabin, cabin);
                if (state.flags & 0x10)
                    Loop3DSoundEffect(0xb40);
                state.phase = 3;
            }
        }
        return;
    case 3:
        SetElevatorIndicatorFlag(state.elevator, 1, 0);
        SetElevatorIndicatorFlag(state.elevator, 0, 0);
        if constexpr (Alternate) {
            using enum CameraState;
            DisableScenarioCharacterDisplay(cursor);
            if (EV_GetShenmueFlag(0x164)) {
                sbtLoadProgram();
                LoadAreaFunc_Wrapper_0("BTEL.EV3", 0);
                ExecuteCurrAreaMainFunc("BTEL.EV3", 0);
                EV_stepSetFlags(0, 0x164);
                ReleaseActors<Alternate>();
                scenFreeEvent("ELV2");
                EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("ELV2"), 0);
                camCtrlSetState(Init);
                EV_EventSetUpHelpIcon_0(0, 0);
                FinishLoading();
                HLib::DestroyCurrentTask();
            }
        } else {
            if (!RequestElevatorFloor(state.elevator, static_cast<std::int16_t>(state.sourceFloor), state.direction))
                return;
            mtwkRequestMotion(scenFindMotionwork(ryo), 0x2683, MotionRegion::LowerBody);
            mtwkSetLayerFrameRange(scenFindMotionwork(ryo), 0, 0, 160, MotionRegion::LowerBody);
            if (RenPresent<Alternate>()) {
                mtwkRequestMotion(scenFindMotionwork(ren), 0x2681, MotionRegion::LowerBody);
                mtwkSetLayerFrameRange(scenFindMotionwork(ren), 45, 45, 200, MotionRegion::LowerBody);
            }
            UpdateCurrentDigits<Alternate>();
            state.phase = 4;
            return;
        }
        [[fallthrough]];
    case 4:
        if (mtwkGetFrame(scenFindMotionwork(ryo), MotionRegion::LowerBody) > 80) {
            EVS_LoopCamera(1020, cabin, cabin);
            state.phase = 5;
        }
        return;
    case 5: {
        const float frame = mtwkGetFrame(scenFindMotionwork(ryo), MotionRegion::LowerBody);
        if (Alternate ? !(frame <= 155.0f) : frame > 155.0f) {
            SetRanges<Alternate>(300, 301, 200, 200);
            SetupFloorCursor<Alternate>();
            EVS_LoopCamera(1031, cursor, cursor);
            state.phase = 6;
            FinishLoading();
        }
        return;
    }
    case 6:
        if (ReadFloor<Alternate>()) {
            if (state.destination == -1000) {
                RequestElevatorFloor(state.elevator, static_cast<std::int16_t>(state.sourceFloor), 0);
                if constexpr (Alternate)
                    DisableScenarioCharacterDisplay(cursor);
                state.phase = 12;
            } else {
                PoseHand<Alternate>(true, 10);
                state.ticks = 10;
                state.phase = 7;
            }
            nullsub();
        }
        return;
    case 7:
        MoveCursor<Alternate>(-0.0020000001f);
        if (--state.ticks < 1) {
            PoseHand<Alternate>(false, 10);
            const ElevatorEventButton &button = state.buttons[state.selection];
            if (button.flags & 2) {
                Loop3DSoundEffect(0x4b5);
                SetPart(button.character, 231, false);
                SetPart(button.character, 232, false);
                SetPart(button.character, 233, true);
            } else
                Loop3DSoundEffect(0x9b4);
            state.ticks = 10;
            state.phase = 8;
        }
        return;
    case 8:
        MoveCursor<Alternate>(0.0020000001f);
        if (--state.ticks < 1) {
            if (state.buttons[state.selection].flags & 2) {
                spmFadeOutBank(2, 60);
                state.phase = 9;
            } else {
                state.phase = 6;
                FinishLoading();
            }
        }
        return;
    case 9:
        if (BeginElevatorTravel(0, state.elevator, ryo, state.sourceFloor, state.destination)) {
            DisableScenarioCharacterDisplay(cursor);
            const ElevatorEventButton &button = state.buttons[state.selection];
            if (!button.area.name || button.area.name == g_currentMap.name) {
                SetQronFloor(state.destination);
                Vector3 position{};
                EV_GetCharaPosition(cabin, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
                position.y = GetQronTemporaryFloorHeight();
                EV_AT_SetPos(cabin, recursiveXYZ, position);
                spmFadeInBank(2, 60);
            } else {
                HLib::EnqueueTaskWithoutParameter(SceneChangeFirst<Alternate>, 4, 0x0b, ELEVATOR_EVENT_TASK.name);
                state.flags |= 8;
            }
            EVS_LoopCamera(1041, cabin, cabin);
            state.phase = 10;
        }
        return;
    case 10:
        UpdateCurrentDigits<Alternate>();
        if constexpr (!Alternate)
            if (g_inputBuffer[0].pressedPriority & 0x200)
                SetCurrentElevatorFloor(state.elevator, static_cast<std::int16_t>(state.destination));
        if (ArriveAndOpenElevator(0, state.elevator))
            state.phase = 12 - ((state.flags & 8) != 0);
        return;
    case 12:
        if constexpr (!Alternate)
            if (state.destination == -1000)
                DisableScenarioCharacterDisplay(cursor);
        SetRanges<Alternate>(520, 620, 540, 630);
        EVS_LoopCamera(1055, cabin, cabin);
        state.phase = 13;
        return;
    case 13:
        if (mtwkGetFrame(scenFindMotionwork(ryo), MotionRegion::LowerBody) > 560) {
            CloseAndResumeElevator(state.elevator);
            state.phase = 14;
        }
        return;
    case 14:
        if (mtwkGetFrame(scenFindMotionwork(ryo), MotionRegion::LowerBody) > 600)
            state.phase = 15;
        return;
    case 15:
        if (CloseAndResumeElevator(state.elevator)) {
            Vector3i rotation{};
            GetScenarioCharacterEulerAngles(ryo, &rotation, EventTransformFlags::MotionYaw);
            EV_AT_SetAngY(ryo, localXYZ, rotation);
            mtwkRequestMotion(scenFindMotionwork(ryo), 0xf003, MotionRegion::LowerBody);
            state.flags &= ~0x40U;
            state.phase = 16;
        }
        return;
    case 16:
        ReleaseActors<Alternate>();
        camCtrlSetFovTransitionTo((state.flags & 0x40) != 0);
        camCtrlSetState(Init);
        Cleanup<Alternate>();
        HLib::DestroyCurrentTask();
        return;
    case 17: {
        EVS_LoopCamera(2000, cabin, cabin);
        std::int32_t delay;
        if (EV_GetShenmueFlag(0x30a)) {
            EV_stepSetFlags(0, 0x30a);
            QueueVoice("0304A001", 0);
            QueueVoice("0304A039", 85);
            delay = 175;
        } else if (EV_GetShenmueFlag(0x3f6)) {
            QueueVoice("0304A040", 0);
            QueueVoice("0304A041", 75);
            delay = 165;
        } else if (EV_GetShenmueFlag(0x421)) {
            QueueVoice("0304A001", 0);
            QueueVoice("0304A028", 85);
            delay = 175;
        } else {
            QueueVoice("0304A044", 0);
            delay = 155;
        }
        state.flags |= 0x40;
        HLib::SetupTaskDelay(delay);
        state.phase = 16;
        return;
    }
    case 18:
        QueueVoice("0354A001", 0);
        QueueVoice("0354A002", 75);
        state.flags |= 0x40;
        HLib::SetupTaskDelay(150);
        state.phase = 16;
        return;
    case 19: {
        QueueVoice("0355A001", 0);
        const bool first = shenGetRandomInt32(2) == 1;
        QueueVoice(first ? "0355A002" : "0355A003", 80);
        state.flags |= 0x40;
        HLib::SetupTaskDelay(first ? 145 : 135);
        state.phase = 16;
        return;
    }
    case 20: {
        const auto choice = shenGetRandomInt32(3) - 1;
        QueueVoice(choice == 0 ? "0298A035" : choice == 1 ? "0298A036" : "0298A037", 0);
        state.flags |= 0x40;
        HLib::SetupTaskDelay(choice == 0 || choice == 1 ? 70 : 90);
        state.phase = 16;
        return;
    }
    default:
        return;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int ReadDirection(ElevatorEventState *state) {
    FTBL.CheckHelpIcon(33, 0, 3);
    if (state->timeout-- < 1)
        return 3;
    if (state->ticks < 1) {
        FTBL.GetBattleDataConfig(0, BTEV);
        if (FTBL.GetBattleDataConfig(2, BTEV)) {
            if ((state->flags & 2) && state->direction == 1)
                return 1;
            if ((state->flags & 4) && state->direction == 2)
                return 2;
        }
        FTBL.GetBattleDataConfig(0, BTCC);
        if (FTBL.GetBattleDataConfig(2, BTCC))
            return 3;
        if (FTBL.GetCurrentControlInput(1) & 0x1000) {
            state->direction = 1;
            state->ticks = 10;
        }
        if (FTBL.GetCurrentControlInput(1) & 0x2000) {
            state->direction = 2;
            state->ticks = 10;
        }
    } else {
        FTBL.GetBattleDataConfig(0, BTEV);
        FTBL.GetBattleDataConfig(0, BTCC);
        BlendDirectionCursor(state);
        state->ticks--;
    }
    return 0;
}
#else
template <bool Alternate> std::int32_t ReadDirection() {
    ElevatorEventState &state = State<Alternate>();
    CheckHelpIcon(33, 0, CheckHelpIconOp::FrameOverlay);
    if (state.timeout-- < 1)
        return 3;
    if (state.ticks >= 1) {
        GetBattleDataConfig(0, SHEN_NAME(BTEV));
        GetBattleDataConfig(0, SHEN_NAME(BTCC));
        BlendDirectionCursor<Alternate>();
        --state.ticks;
        return 0;
    }
    GetBattleDataConfig(0, SHEN_NAME(BTEV));
    if (GetBattleDataConfig(2, SHEN_NAME(BTEV)) && (((state.flags & 2) && state.direction == 1) || ((state.flags & 4) && state.direction == 2)))
        return state.direction;
    GetBattleDataConfig(0, SHEN_NAME(BTCC));
    if (GetBattleDataConfig(2, SHEN_NAME(BTCC)))
        return 3;
    if (GetCurrentControlInput(INPUT_PRESSED) & 0x1000) {
        state.direction = 1;
        state.ticks = 10;
    }
    if (GetCurrentControlInput(INPUT_PRESSED) & 0x2000) {
        state.direction = 2;
        state.ticks = 10;
    }
    return 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void BlendDirectionCursor(ElevatorEventState *state) {
    Vector3 target, position;
    Vector3i rotation;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Vector3 first = {1.035f, 1.132f, .703f};
#else
    Vector3 first = {1.035f, 1.132f, .71f};
#endif
    Vector3i firstRotation = {4551, 3640, 0};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Vector3 second = {1.047f, 1.139f, .696f};
#else
    Vector3 second = {1.034f, 1.133f, .719f};
#endif
    Vector3i secondRotation = {2002, 3640, 0};
    Vector3i *targetRotation;
    if (state->direction == 1) {
        target = first;
        targetRotation = &firstRotation;
    } else {
        target = second;
        targetRotation = &secondRotation;
    }
    FTBL.AT_SetLocalBaseChara(CURSOR, CABIN);
    FTBL.GetCharaPosition(CURSOR, -1, &position, 0);
    FTBL.GetScenarioCharacterEulerAngles(CURSOR, &rotation, 0);
    position.x += (target.x - position.x) / state->ticks;
    position.y += (target.y - position.y) / state->ticks;
    position.z += (target.z - position.z) / state->ticks;
    rotation.x += (targetRotation->x - rotation.x) / state->ticks;
    rotation.y += (targetRotation->y - rotation.y) / state->ticks;
    rotation.z += (targetRotation->z - rotation.z) / state->ticks;
    FTBL.EV_AT_SetPos(CURSOR, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(CURSOR, 0x38000000, &rotation, 0);
}
#else
template <bool Alternate> void BlendDirectionCursor() {
    Vector3 position{};
    Vector3i rotation{};
    AT_SetLocalBaseChara(cursor, cabin);
    EV_GetCharaPosition(cursor, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    GetScenarioCharacterEulerAngles(cursor, &rotation, EventTransformFlags::Local);
    const auto target = DirectionPosition(State<Alternate>().direction);
    const auto targetRotation = DirectionRotation(State<Alternate>().direction);
    const std::int32_t ticks = State<Alternate>().ticks;
    position.x += (target.x - position.x) / ticks;
    position.y += (target.y - position.y) / ticks;
    position.z += (target.z - position.z) / ticks;
    rotation.x += (targetRotation.x - rotation.x) / ticks;
    rotation.y += (targetRotation.y - rotation.y) / ticks;
    rotation.z += (targetRotation.z - rotation.z) / ticks;
    SetLocalPose(cursor, position, rotation);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void SetupDirectionCursor(ElevatorEventState *state) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Vector3 position, first = {1.035f, 1.132f, .703f};
#else
    Vector3 position, first = {1.035f, 1.132f, .71f};
#endif
    Vector3i firstRotation = {4551, 3640, 0};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Vector3 second = {1.047f, 1.139f, .696f};
#else
    Vector3 second = {1.034f, 1.133f, .719f};
#endif
    Vector3i secondRotation = {2002, 3640, 0};
    Vector3i *rotation;
    if (state->sourceFloor == state->upperFloor) {
        state->direction = 2;
        position = second;
        rotation = &secondRotation;
    } else {
        state->direction = 1;
        position = first;
        rotation = &firstRotation;
    }
    FTBL.EV_EnableCharacterDisplay(CURSOR);
    FTBL.AT_SetLocalBaseChara(CURSOR, CABIN);
    FTBL.EV_AT_SetPos(CURSOR, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(CURSOR, 0x38000000, rotation, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(CURSOR), 0, restHand, 0);
    FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(CURSOR), 0, 21, &upRotation);
    state->timeout = 1800;
}
#else
template <bool Alternate> void SetupDirectionCursor() {
    auto &state = State<Alternate>();
    state.direction = state.sourceFloor == state.upperFloor ? 2 : 1;
    EnableScenarioCharacterDisplay(cursor);
    AT_SetLocalBaseChara(cursor, cabin);
    SetLocalPose(cursor, DirectionPosition(state.direction), DirectionRotation(state.direction));
    PoseHand<Alternate>(false, 0);
    ApplyCharacterHandRotation(ctrlGetCharaByName(cursor), 0, 21, &UpRotation<Alternate>());
    state.timeout = 1800;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int ReadFloor(ElevatorEventState *state) {
    FTBL.CheckHelpIcon(33, 0, 3);
    if (state->timeout-- < 1) {
        state->destination = -1000;
        return 1;
    }
    if (state->ticks < 1) {
        FTBL.GetBattleDataConfig(0, BTEV);
        if (FTBL.GetBattleDataConfig(2, BTEV)) {
            state->destination = state->buttons[state->selection].floor;
            return 1;
        }
        FTBL.GetBattleDataConfig(0, BTCC);
        if (FTBL.GetBattleDataConfig(2, BTCC)) {
            state->destination = -1000;
            return 1;
        }
        if ((FTBL.GetCurrentControlInput(2) & 0x1000) && (state->selection + 1) % 5) {
            state->selection++;
            state->ticks = 10;
        }
        if ((FTBL.GetCurrentControlInput(2) & 0x2000) && state->selection % 5) {
            state->selection--;
            state->ticks = 10;
        }
        if ((FTBL.GetCurrentControlInput(2) & 0x8000) && state->selection < 5) {
            state->selection += 5;
            state->ticks = 10;
        }
        if ((FTBL.GetCurrentControlInput(2) & 0x4000) && state->selection >= 5) {
            state->selection -= 5;
            state->ticks = 10;
        }
    } else {
        FTBL.GetBattleDataConfig(0, BTEV);
        FTBL.GetBattleDataConfig(0, BTCC);
        BlendFloorCursor(state);
        state->ticks--;
    }
    return 0;
}
#else
template <bool Alternate> bool ReadFloor() {
    ElevatorEventState &state = State<Alternate>();
    CheckHelpIcon(33, 0, CheckHelpIconOp::FrameOverlay);
    if (state.timeout-- < 1) {
        state.destination = -1000;
        return true;
    }
    if (state.ticks >= 1) {
        GetBattleDataConfig(0, SHEN_NAME(BTEV));
        GetBattleDataConfig(0, SHEN_NAME(BTCC));
        BlendFloorCursor<Alternate>();
        --state.ticks;
        return false;
    }
    GetBattleDataConfig(0, SHEN_NAME(BTEV));
    if (GetBattleDataConfig(2, SHEN_NAME(BTEV))) {
        state.destination = state.buttons[state.selection].floor;
        return true;
    }
    GetBattleDataConfig(0, SHEN_NAME(BTCC));
    if (GetBattleDataConfig(2, SHEN_NAME(BTCC))) {
        state.destination = -1000;
        return true;
    }
    if ((GetCurrentControlInput(INPUT_REPEAT) & 0x1000) && (state.selection + 1) % 5) {
        ++state.selection;
        state.ticks = 10;
    }
    if ((GetCurrentControlInput(INPUT_REPEAT) & 0x2000) && state.selection % 5) {
        --state.selection;
        state.ticks = 10;
    }
    if ((GetCurrentControlInput(INPUT_REPEAT) & 0x8000) && state.selection < 5) {
        state.selection += 5;
        state.ticks = 10;
    }
    if ((GetCurrentControlInput(INPUT_REPEAT) & 0x4000) && state.selection >= 5) {
        state.selection -= 5;
        state.ticks = 10;
    }
    return false;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void BlendFloorCursor(ElevatorEventState *state) {
    Vector3 position, target = {.129f, .118f, .565f};
    FTBL.AT_SetLocalBaseChara(CURSOR, state->buttons[state->selection].character);
    FTBL.GetCharaPosition(CURSOR, -1, &position, 0);
    position.x += (target.x - position.x) / state->ticks;
    position.y += (target.y - position.y) / state->ticks;
    position.z += (target.z - position.z) / state->ticks;
    FTBL.EV_AT_SetPos(CURSOR, 0x38000000, &position);
}
#else
template <bool Alternate> void BlendFloorCursor() {
    Vector3 position{};
    ElevatorEventState &state = State<Alternate>();
    AT_SetLocalBaseChara(cursor, state.buttons[state.selection].character);
    EV_GetCharaPosition(cursor, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    position.x += (0.129f - position.x) / state.ticks;
    position.y += (0.118f - position.y) / state.ticks;
    position.z += (0.565f - position.z) / state.ticks;
    EV_AT_SetPos(cursor, localXYZ, position);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void SetupFloorCursor(ElevatorEventState *state) {
    int i;
    for (i = 0; i < 10; i++)
        if (state->buttons[i].floor == state->sourceFloor)
            state->selection = i;
    {
        Vector3 position = {.129f, .118f, .565f};
        Vector3i rotation = {0, 5461, 0};
        FTBL.EV_EnableCharacterDisplay(CURSOR);
        FTBL.AT_SetLocalBaseChara(CURSOR, state->buttons[state->selection].character);
        FTBL.EV_AT_SetPos(CURSOR, 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(CURSOR, 0x38000000, &rotation, 0);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(CURSOR), 0, restHand, 0);
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(CURSOR), 0, 21, &floorRotation);
        state->timeout = 1800;
    }
}
#else
template <bool Alternate> void SetupFloorCursor() {
    ElevatorEventState &state = State<Alternate>();
    for (std::int32_t index = 0; index < 10; ++index)
        if (state.buttons[index].floor == state.sourceFloor)
            state.selection = index;
    EnableScenarioCharacterDisplay(cursor);
    AT_SetLocalBaseChara(cursor, state.buttons[state.selection].character);
    SetLocalPose(cursor, {0.129f, 0.118f, 0.565f}, {0, 5461, 0});
    PoseHand<Alternate>(false, 0);
    ApplyCharacterHandRotation(ctrlGetCharaByName(cursor), 0, 21, &FloorRotation<Alternate>());
    state.timeout = 1800;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateCurrentDigits(ElevatorEventState *state) {
    int special = 0;
    int floor = ((int (*)(shen_name))FTBL.GetCurrentElevatorFloor)(state->elevator), ones, tens, i;
    tens = (floor < 0 ? -floor : floor) / 10;
    ones = floor;
    if (ones < 0)
        ones = -ones;
    ones %= 10;
    {
        register int digit __asm__("r0") = ones;
        if (floor < 1) {
            if (digit != 10)
                ones++;
            else
                ones = 0;
            tens = 5;
        }
    }
    if (!ones)
        ones = 10;
    SetPart(PANEL, 251, 0);
    for (i = 0; i < 10; i++)
        if (state->buttons[i].floor == floor && (state->buttons[i].flags & 4))
            special = 1;
    if (special) {
        SetPart(PANEL, 249, 1);
        SetPart(PANEL, 250, 1);
        for (i = 153; i <= 162; i++)
            SetPart(PANEL, i, 0);
        for (i = 0; i < 6; i++)
            SetPart(PANEL, 152 + i * 11, 0);
    } else {
        SetPart(PANEL, 249, 0);
        SetPart(PANEL, 250, 0);
        for (i = 153; i <= 162; i++) {
            if (i == 152 + ones)
                SetPart(PANEL, i, 1);
            else
                SetPart(PANEL, i, 0);
        }
        for (i = 0; i < 6; i++) {
            if (i == tens)
                SetPart(PANEL, 152 + i * 11, 1);
            else
                SetPart(PANEL, 152 + i * 11, 0);
        }
    }
}
#else
template <bool Alternate> void UpdateCurrentDigits() {
    auto &state = State<Alternate>();
    const auto floor = GetCurrentElevatorFloor(state.elevator);
    const auto magnitude = floor < 0 ? -floor : floor;
    auto tens = magnitude / 10;
    auto ones = magnitude % 10;
    if (floor < 1) {
        tens = 5;
        ones = ones == 10 ? 0 : ones + 1;
    }
    if (!ones)
        ones = 10;
    SetPart(panel, 251, false);
    bool special = false;
    for (const auto &row : state.buttons)
        if (row.floor == floor && (row.flags & 4))
            special = true;
    SetPart(panel, 249, special);
    SetPart(panel, 250, special);
    for (std::uint16_t part = 153; part <= 162; ++part)
        SetPart(panel, part, !special && part == 152 + ones);
    for (std::uint16_t part = 152, index = 0; part <= 207; part += 11, ++index)
        SetPart(panel, part, !special && index == tens);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateButtonDigits(ElevatorEventState *state) {
    int i = 0;
    do {
        shen_name name = state->buttons[i].character;
        int ones, tens, part, index;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(name), 0);
#endif
        if (!(state->buttons[i].flags & 1))
            SetPart(name, 234, 0);
        if (state->buttons[i].flags & 8) {
            SetPart(name, 231, 1);
            SetPart(name, 232, 0);
            SetPart(name, 233, 0);
        } else {
            SetPart(name, 231, 0);
            SetPart(name, 232, 1);
            SetPart(name, 233, 0);
        }
        if (state->buttons[i].floor == -100) {
            ones = 10;
            tens = 0;
        } else if (state->buttons[i].floor == -101) {
            ones = 11;
            tens = 0;
        } else if (state->buttons[i].flags & 4) {
            ones = 0;
            tens = 0;
        } else {
            ones = state->buttons[i].floor;
            if (ones < 0)
                ones = -ones;
            ones %= 10;
            tens = state->buttons[i].floor;
            if (tens < 0)
                tens = -tens;
            tens /= 10;
            if (state->buttons[i].floor < 1) {
                if (ones != 10)
                    ones++;
                else
                    ones = 0;
                tens = 5;
            }
        }
        if (tens == 0) {
            for (part = 152; part <= 162; part++) {
                if (part == 152 + ones)
                    SetPart(name, part, 1);
                else
                    SetPart(name, part, 0);
            }
            for (part = 242; part <= 251; part++)
                SetPart(name, part, 0);
            for (index = 1; index < 6; index++)
                SetPart(name, 152 + index * 11, 0);
        } else {
            for (part = 152; part <= 162; part++)
                SetPart(name, part, 0);
            for (part = 242; part <= 251; part++) {
                if (part == 242 + ones)
                    SetPart(name, part, 1);
                else
                    SetPart(name, part, 0);
            }
            for (index = 1; index < 6; index++) {
                if (index == tens)
                    SetPart(name, 152 + index * 11, 1);
                else
                    SetPart(name, 152 + index * 11, 0);
            }
        }
        i++;
    } while (i < 10);
}
#else
template <bool Alternate> void UpdateButtonDigits() {
    for (const auto &row : State<Alternate>().buttons) {
        SetPluralControlFor(ctrlGetCharaByName(row.character), 0);
        if (!(row.flags & 1))
            SetPart(row.character, 234, false);
        SetPart(row.character, 231, (row.flags & 8) != 0);
        SetPart(row.character, 232, (row.flags & 8) == 0);
        SetPart(row.character, 233, false);
        auto magnitude = row.floor < 0 ? -row.floor : row.floor;
        auto ones = magnitude % 10;
        auto tens = magnitude / 10;
        bool single = false;
        if (row.floor == -100) {
            ones = 10;
            single = true;
        } else if (row.floor == -101) {
            ones = 11;
            single = true;
        } else if (row.flags & 4) {
            ones = 0;
            single = true;
        } else if (row.floor >= 1)
            single = tens == 0;
        else {
            tens = 5;
            ones = ones == 10 ? 0 : ones + 1;
        }
        for (std::uint16_t part = 152; part <= 162; ++part)
            SetPart(row.character, part, single && part == 152 + ones);
        for (std::uint16_t part = 242; part <= 251; ++part)
            SetPart(row.character, part, !single && part == 242 + ones);
        for (std::uint16_t part = 163, index = 1; part <= 207; part += 11, ++index)
            SetPart(row.character, part, !single && index == tens);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void SetPart(shen_name character, int part, int shown) {
    Vector3 hidden = {0, 1000, 0}, visible = {0, 0, 0};
    if (shown)
        FTBL.scenApplyPosOrRotToChildId(character, part, &visible, 0, 0);
    else
        FTBL.scenApplyPosOrRotToChildId(character, part, &hidden, 0, 0);
}
#else
void SetPart(shen_name character, std::uint16_t part, bool shown) {
    Vector3 position = shown ? Vector3{} : Vector3{0.0f, 8000.0f, 8000.0f};
    EV_scenApplyPosOrRotToPartOf(character, part, &position, nullptr, EventCharacterPartTransformMode::Absolute);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void PlayVoiceCallback(void *data) {
    FTBL.EV_PlayDialogue((const char *)data);
    FTBL.HLib_DestroyCurrentTask();
}
#endif

#else
void PlayVoiceCallback(void *data) {
    EV_PlayDialogue(static_cast<const char *>(data));
    HLib::DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void QueueVoice(const char *voice, int delay) {
    if (delay) {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(PlayVoiceCallback, 4, 11, 32, TASK_EVNT);
        strcpy((char *)FTBL.HLib_GetTaskParameter(task), voice);
        FTBL.HLib_SetupTimedTask(task, delay);
    } else
        FTBL.EV_PlayDialogue(voice);
}
#endif

#else
void QueueVoice(const char *voice, std::int32_t delay) {
    if (!delay) {
        EV_PlayDialogue(voice);
        return;
    }
    auto *task = HLib::EnqueueTaskWithParameter(PlayVoiceCallback, 4, 0x0b, 32, AREA_EVENT_TASK);
    std::strcpy(static_cast<char *>(HLib::GetTaskParameter(task)), voice);
    HLib::SetupTimedTask(task, delay);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace elevator_event
void ELV2_init_func() {
    elevator_event::elv2State = {};
}
void ELV2_main_func(std::uintptr_t elevator) {
    elevator_event::Main<true>(shen_name{static_cast<std::uint32_t>(elevator)});
}
void ELVT_init_func() {
    elevator_event::elvtState = {};
}
void ELVT_main_func(std::uintptr_t elevator) {
    elevator_event::Main<false>(shen_name{static_cast<std::uint32_t>(elevator)});
}
const ScriptAreaDefinition areaELV2ScriptDefinition{.areaId = SHEN_NAME(ELV2), .field04 = 0, .init = ELV2_init_func, .main = ELV2_main_func};
const ScriptAreaDefinition areaELVTScriptDefinition{.areaId = SHEN_NAME(ELVT), .field04 = 0, .init = ELVT_init_func, .main = ELVT_main_func};
} // namespace shenmue::s2
#endif
#endif
