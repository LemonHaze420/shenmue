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
        if (!g_scenarioRelationQueues[index].tag) {
            g_scenarioRelationQueues[index].tag = tag;
            g_scenarioRelationQueues[index].count = 0;
            g_scenarioRelationQueues[index].write = &g_scenarioRelationQueues[index].buffer[0];
            g_scenarioRelationQueues[index].read = &g_scenarioRelationQueues[index].buffer[0];
            *((uint32_t *)(g_scenarioRelationQueues[index].read)) = 0;
            return index;
        }
    }
    return -1;
}
