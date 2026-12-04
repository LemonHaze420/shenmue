#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
#else
#include "s2/area_event.hpp"
#include "common/math.hpp"
#include "common/types.hpp"
#include <array>
#include <cstddef>
#include <cstdint>

namespace shenmue::s2 {
#endif

typedef struct ElevatorEventDestination {
    short floor;
#if defined(SHENMUE_EVENT_OVERLAY)
    short flags;
#else
    std::uint16_t flags;
#endif
    shen_name area;
    int entry;
} ElevatorEventDestination;
typedef struct ElevatorEventFloorTable {
    shen_name elevator;
    ElevatorEventDestination destinations[10];
} ElevatorEventFloorTable;
typedef struct ElevatorEventButton {
    unsigned int flags;
    shen_name character;
    int floor;
    shen_name area;
    int entry;
} ElevatorEventButton;
typedef struct ElevatorEventState {
    unsigned int flags;
    int phase;
    shen_name elevator;
    Vector3 position;
    Vector3i rotation;
    int upperFloor;
    int lowerFloor;
    int sourceFloor;
    int direction;
    int destination;
    int ticks;
    int selection;
    int timeout;
#if !defined(SHENMUE_EVENT_OVERLAY)
    int reserved44;
#endif
    const ElevatorEventFloorTable *floorTable;
#if defined(SHENMUE_EVENT_OVERLAY)
    ElevatorEventButton buttons[10];
#else
    std::array<ElevatorEventButton, 10> buttons;
#endif
} ElevatorEventState;
#if !defined(SHENMUE_EVENT_OVERLAY)
inline constexpr shen_name ELEVATOR_EVENT_TASK = SHEN_NAME(elvM);
static_assert(sizeof(ElevatorEventDestination) == 12);
static_assert(sizeof(ElevatorEventFloorTable) == 124);
static_assert(sizeof(ElevatorEventButton) == 20);
static_assert(sizeof(ElevatorEventState) == 280);
static_assert(offsetof(ElevatorEventState, position) == 12);
static_assert(offsetof(ElevatorEventState, rotation) == 24);
static_assert(offsetof(ElevatorEventState, ticks) == 0x38);
static_assert(offsetof(ElevatorEventState, selection) == 0x3c);
static_assert(offsetof(ElevatorEventState, timeout) == 64);
static_assert(offsetof(ElevatorEventState, floorTable) == 72);
static_assert(offsetof(ElevatorEventState, buttons) == 80);
void ELV2_init_func();
void ELV2_main_func(std::uintptr_t elevator);
void ELVT_init_func();
void ELVT_main_func(std::uintptr_t elevator);
extern const ScriptAreaDefinition areaELV2ScriptDefinition;
extern const ScriptAreaDefinition areaELVTScriptDefinition;
} // namespace shenmue::s2
#else
extern ElevatorEventState elevatorState;
extern const ElevatorEventFloorTable elvtQA[], elvtQJ[], elvtQC[], elvtQD[], elvtQE[], elvtQF[];
extern const ElevatorEventFloorTable elv2QA[], elv2QJ[], elv2QC[], elv2QD[], elv2QE[], elv2QF[];
extern int restHand[], pressedHand[];
extern Vector3i upRotation, floorRotation;
void Main(shen_name name);
void SceneChangeFirst(void *data);
void SceneChangeSecond(void *data);
void Cleanup(void);
void InitCallback(void *data);
void ReleaseActors(void);
void EventCallback(void *data);
int ReadDirection(ElevatorEventState *state);
void BlendDirectionCursor(ElevatorEventState *state);
void SetupDirectionCursor(ElevatorEventState *state);
int ReadFloor(ElevatorEventState *state);
void BlendFloorCursor(ElevatorEventState *state);
void SetupFloorCursor(ElevatorEventState *state);
void UpdateCurrentDigits(ElevatorEventState *state);
void UpdateButtonDigits(ElevatorEventState *state);
void SetPart(shen_name character, int part, int shown);
void PlayVoiceCallback(void *data);
void QueueVoice(const char *voice, int delay);
#endif
