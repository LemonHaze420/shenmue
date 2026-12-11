#include "shenmue_dc.h"
#include "s1/task/char_map_events_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/player_control_dc.h"
#include "s1/input_dc.h"

ScenarioStack *scenParseMapEvent(ScenarioWindow *window, int32_t event, uint32_t actor) {
    const SHEN_BYTE *entry;
    ScenarioStack *stack;
    uint32_t arguments[2];
    if (event >= window->entryCount)
        return nullptr;
    arguments[0] = actor;
    arguments[1] = ((uint32_t)(event));
    entry = ((const SHEN_BYTE *)(window->activeInfo)) + window->entryOffsets[event];
    stack = scenAllocateScntForScript(window, nullptr, entry, arguments, 2);
    scenParseByPtr2Frames(window, stack);
    return stack->status & 1U ? nullptr : stack;
}

void SCEN_InvokeMapEvent(Task *scenario, int32_t event, uint32_t actor) {
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    scenParseMapEvent(work->scenarioWindow, event, actor);
}

uint32_t shenGetNextCharaFromTable(Task *scenario, Character *character) {
    uint32_t bucket;
    CharacterIdLookupNode **link;
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    bucket = ((uintptr_t)(character)) % 13U;
    link = &work->characterBuckets[bucket];
    while (*link) {
        CharacterIdLookupNode *const node = *link;
        if (node->character == character) {
            *link = node->bucketNext;
            node->bucketNext = work->characterBuckets[bucket];
            work->characterBuckets[bucket] = node;
            return node->id;
        }
        link = &node->bucketNext;
    }
    return 0;
}

#endif
