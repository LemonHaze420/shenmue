#include "shenmue_dc.h"
#include "s1/task/char_map_events_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/ctrl_dc.h"
#include "s1/input_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/player_control_dc.h"

ScenarioStack *scenParseMapEvent(ScenarioWindow *window, int32_t event, uint32_t actor) {
    if (event >= window->entryCount)
        return nullptr;
    {
uint32_t arguments[2] = {0};
    arguments[0] = actor;
    arguments[1] = ((uint32_t)(event));
    {
const SHEN_BYTE *const entry = ((const SHEN_BYTE *)(window->activeInfo)) + window->entryOffsets[event];
    ScenarioStack *const stack = scenAllocateScntForScript(window, nullptr, entry, arguments, 2);
    scenParseByPtr2Frames(window, stack);
    return stack->status & 1U ? nullptr : stack;


}
}
}

void SCEN_InvokeMapEvent(Task *scenarioTask, int32_t event, uint32_t actor) {
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenarioTask)));
    scenParseMapEvent(work->scenarioWindow, event, actor);
}

int32_t MEVE_IsActionPressed() {
    if (navIsNavigationControlBlocked()) {
        const InputSlot *const input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
        if (input->pressedPriority & 0x400U)
            return 1;
    }
    return 0;
}

void MapEventScenario_Parse(Character *character, Task *scenarioTask) {
    if (!CHAR_IsComponentActive(character, COMPONENT_MEVW))
        return;
    {
CharacterMapEventWork *const event = ((CharacterMapEventWork *)(GetHeapMemoryForMODL(character, COMPONENT_MEVW)));
    if ((event->flags & 0x80000000U) && event->kind != MEK_WhileInside)
        return;
    if (event->event == 255) {
        CHAR_SetGroup(character, event->kind);
    } else {
        const uint8_t mask = ((uint8_t)(1U << (event->event & 7U)));
        if (!(event->mask[event->event >> 3] & mask))
            return;
        switch (event->kind) {
        case MEK_OnEnter:
        case MEK_WhileInside:
            break;
        case MEK_OnAction:
            if (MEVE_IsActionPressed()) {
                const uint32_t actor = shenGetNextCharaFromTable(scenarioTask, character);
                SCEN_InvokeMapEvent(scenarioTask, ((int32_t)(event->event)), actor);
            }
            return;
        case MEK_OnEnterOnce:
            MEVW_SetMaskBit(event, event->event, 0);
            break;
        case MEK_OnActionOnce:
            if (!MEVE_IsActionPressed())
                return;
            MEVW_SetMaskBit(event, event->event, 0);
            break;
        default:
            return;
        }
        {
const uint32_t actor = shenGetNextCharaFromTable(scenarioTask, character);
        SCEN_InvokeMapEvent(scenarioTask, ((int32_t)(event->event)), actor);
    
}
}
    event->flags |= 0x80000000U;

}
}

void MEVE_Callback(TaskData * unused) {
    CharacterIterator iterator;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Task *const scenario = control->scenarioTask;

    CHAR_BeginIterator(&iterator, 0);
    while (iterator.current) {
        MapEventScenario_Parse(iterator.current, scenario);
        CHAR_NextIterator(&iterator);
    }
}

Task *MEVE_Init(int16_t queue) {
    return HLib_EnqueueTaskWithoutParameter(MEVE_Callback, queue, 2);
}

#endif
