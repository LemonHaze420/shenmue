#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include <string.h>

ScenarioRelationQueue *g_scenarioRelationQueues = nullptr;

void SCEN_InitializeRelationQueues(ScenarioRelationQueue *queues) {
    int32_t index;
    g_scenarioRelationQueues = queues;
    for (index = 0; index < 2; ++index)
        queues[index].tag = 0;
}

int32_t AcquireScenarioRelationQueue(uint32_t tag) {
    int32_t index;
    for (index = 0; index < 2; ++index) {
        if (g_scenarioRelationQueues[index].tag == tag)
            return index;
    }
    for (index = 0; index < 2; ++index) {
        ScenarioRelationQueue *queue = &(g_scenarioRelationQueues[index]);
        if (!queue->tag) {
            queue->tag = tag;
            queue->count = 0;
            queue->write = &queue->buffer[0];
            queue->read = &queue->buffer[0];
            *((uint32_t *)(queue->read)) = 0;
            return index;
        }
    }
    return -1;
}

#endif
