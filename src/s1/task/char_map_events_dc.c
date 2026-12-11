#include "shenmue_dc.h"
#include "s1/task/char_map_events_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/collision_dc.h"
#include <string.h>

#if SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/player_control_dc.h"
#include "s1/input_dc.h"

Task *MEVE_Init(uint16_t queue) {
    return HLib_EnqueueTaskWithoutParameter(MEVE_Callback, queue, 2);
}

void MEVE_Callback(TaskData *taskData) {
    CharacterIterator iterator;
    Task *const scenario = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask;

    CHAR_BeginIterator(&iterator, 0);
    for (;;) {
        Character *const character = (&iterator)->current;
        if (!character)
            break;
        MapEventScenario_Parse(character, scenario);
        CHAR_NextIterator(&iterator);
    }
}

void MapEventScenario_Parse(Character *character, Task *scenario) {
    CharacterMapEventWork *event;
    uint32_t actor;
    if (!CHAR_IsComponentActive(character, SHEN_NAME_VALUE(COMPONENT_MEVW)))
        return;
    event = ((CharacterMapEventWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MEVW))));
    if (event->handled && event->kind != MEK_WhileInside)
        return;
    if (event->event == 255) {
        CHAR_SetEventGroup(character, event->kind);
        event->handled = 1;
        return;
    }
    if (!MEVW_GetMaskBit(event, event->event))
        return;
    switch (event->kind) {
    case MEK_OnAction:
        if (MEVE_IsActionPressed()) {
            actor = SCEN_PromoteCharacterIndexNode(scenario, character);
            SCEN_InvokeMapEvent(scenario, ((int32_t)(event->event)), actor);
        }
        return;
    case MEK_OnEnterOnce:
        MEVW_SetMaskBit(event, event->event, 0);
    case MEK_OnEnter:
    case MEK_WhileInside:
        actor = SCEN_PromoteCharacterIndexNode(scenario, character);
        SCEN_InvokeMapEvent(scenario, ((int32_t)(event->event)), actor);
        event->handled = 1;
        return;
    case MEK_OnActionOnce:
        if (!MEVE_IsActionPressed())
            return;
        MEVW_SetMaskBit(event, event->event, 0);
        actor = SCEN_PromoteCharacterIndexNode(scenario, character);
        SCEN_InvokeMapEvent(scenario, ((int32_t)(event->event)), actor);
        event->handled = 1;
        break;
    }
}

int32_t MEVE_IsActionPressed() {
    if (ShouldRun()) {
        const InputSlot *const input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
        if (input->pressedPriority & 0x400U)
            return 1;
    }
    return 0;
}

#endif

void MEVW_SetMaskBit(CharacterMapEventWork *work, uint32_t bit, int32_t enabled) {
    const int32_t mask = 1 << (bit & 7U);
    bit >>= 3;
    if (enabled)
        work->mask[bit] |= mask;
    else
        work->mask[bit] &= ~mask;
}

int32_t MEVW_GetMaskBit(const CharacterMapEventWork *work, uint32_t bit) {
    const uint8_t mask = ((uint8_t)(1 << (bit & 7U)));
    if (work->mask[bit >> 3] & mask)
        return 1;
    return 0;
}

void MEVW_Allocate(Character *character) {
    CharacterMapEventWork *const work =
        ((CharacterMapEventWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_MEVW), sizeof(CharacterMapEventWork), MEVW_Callback)));
#if SHENMUE_IS_S1
    work->handled = 1;
    work->enabled = 1;
#else
    work->flags |= 0xc0000000U;
#endif
    work->event = 0;
    work->kind = 0;
    memset(work->mask, 255, sizeof(work->mask));
    MEVW_SetMaskBit(work, 0, 0);
}

void MEVW_Callback(Character *character, void *data) {
    Vector3 position;
    uint32_t packed;
    uint32_t event;
    uint32_t kind;
    int32_t stage;
    CharacterMapEventWork *const work = ((CharacterMapEventWork *)(data));
    if (MOTM_HasComponent(character)) {
        stage = MOTM_GetPoseEvaluationStage(character);
        if (stage == 2 || stage == 3) {
            if (!CHAR_HasMotionFlags(character, 5))
                return;
        }
    }

    CHAR_GetLocalPosition(character, &position);
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
#if SHENMUE_IS_S1
    if (COLS_HasMapQueryData(3) != 1)
        return;
#endif
    packed = mevwCheckEventArea(position.x, position.z);
    kind = packed >> 16;
    event = packed & 0xffffU;
    if (event != work->event) {
#if SHENMUE_IS_S1
        if (work->enabled || event == 255U)
            work->handled = 0;
        else
            work->handled = 1;
#else
        if ((work->flags & 0x40000000U) || event == 255U)
            work->flags &= ~0x80000000U;
        else
            work->flags |= 0x80000000U;
#endif
        work->event = event;
        work->kind = kind;
    }
}

void MEVW_SetMapEventsEnabled(Character *character, int32_t enabled) {
    CharacterMapEventWork *const work = ((CharacterMapEventWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MEVW))));
#if SHENMUE_IS_S1
    if (enabled) {
        work->enabled = 1;
    } else {
        work->enabled = 0;
        work->handled = 1;
    }
#else
    if (enabled)
        work->flags |= 0x40000000U;
    else
        work->flags = (work->flags & ~0x40000000U) | 0x80000000U;
#endif
}

int32_t MEVW_GetMapEventsEnabled(Character *character) {
#if SHENMUE_IS_S1
    return ((const CharacterMapEventWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MEVW))))->enabled;
#else
    return (((const int8_t *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MEVW))))[3] & 0x40) != 0;
#endif
}

void MEVW_SetCharacterEventMask(Character *character, uint32_t bit, int32_t enabled) {
    CharacterMapEventWork *const work = ((CharacterMapEventWork *)(GetHeapMemoryForMODL(character, COMPONENT_MEVW)));
    MEVW_SetMaskBit(work, bit, enabled);
}

#if SHENMUE_IS_S1
int32_t MEVW_GetCharacterEventMask(Character *character, uint32_t bit) {
    CharacterMapEventWork *const work = ((CharacterMapEventWork *)(GetHeapMemoryForMODL(character, COMPONENT_MEVW)));
    return MEVW_GetMaskBit(work, bit);
}
#else
int32_t MEVW_GetCharacterEventMask(Character *character, uint32_t bit) {
    const CharacterMapEventWork *const work = ((const CharacterMapEventWork *)(GetHeapMemoryForMODL(character, COMPONENT_MEVW)));
    return MEVW_GetMaskBit(work, bit);
}
#endif

uint32_t MEVW_GetCurrentEvent(Character *character) {
    const CharacterMapEventWork *const work = ((const CharacterMapEventWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MEVW))));
    return work->event;
}

#endif
