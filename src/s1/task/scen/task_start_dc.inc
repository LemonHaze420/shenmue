ScenarioSequence *ASEQ_SCNC_Init(Task *task);
CVWK *CVWK_Initialize();
void SRCH_InitEx(SHEN_CONST SearchEntry *data);
void SEQ_ParseFrame(ScenarioSequence *sequence);
void SEQ_Cleanup();
void CVWK_Update(CVWK *work);

#define SCEN_SETUP_SUBTITLE_WINDOW(p) \
    do { \
        (p)->flags = 0; \
        (p)->columns = (p)->rows = 0; \
        (p)->left = (p)->top = 0; \
        (p)->offsetX = (p)->offsetY = 0; \
        (p)->columnSpacing = (p)->rowSpacing = -1; \
        (p)->drawWidth = (p)->drawHeight = -1; \
        (p)->sourceWidth = (p)->sourceHeight = -1; \
        (p)->columns = 46; \
        (p)->rows = 2; \
        (p)->left = 0; \
        (p)->top = 384; \
        (p)->drawWidth = 640; \
        (p)->drawHeight = 96; \
        (p)->offsetX = 21; \
        (p)->offsetY = 1; \
        (p)->sourceWidth = -1; \
        (p)->sourceHeight = 30; \
    } while (0)

Task *SCEN_Init(int16_t queue) {
    WindWindowParameters params;
    const MapControlData *map;
    size_t bucketIndex;
    CharacterIdLookupNode * *bucket;
    Task *const task = HLib_EnqueueTaskWithParameter(SCEN_Callback, queue, 2, sizeof(ScenarioTaskData));
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(task)));
    work->name = SHEN_NAME_VALUE(TASK_SCEN);
    work->characterIdRoot = nullptr;
    for (bucketIndex = 0; bucketIndex < sizeof(work->characterBuckets) / sizeof((work->characterBuckets)[0]); ++bucketIndex) {
        bucket = &(work->characterBuckets)[bucketIndex];
        (*bucket) = nullptr;
    }
    SCEN_InitializeRelationQueues(work->relationQueues);
    work->scenarioWindow = ASEQ_SCNW_Init(task);
    work->scenarioFunctions = ASEQ_SCNF_Init(task);
    work->scenarioConstants = ASEQ_SCNC_Init(task);
    work->voiceWork = CVWK_Initialize(task);
    SRCH_InitEx(nullptr);
    SCEN_SETUP_SUBTITLE_WINDOW(&params);
    map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    work->dialogueWindow = WIND_CreateWindow(map->windTask, &params);
    work->dialogue.surfaceAllocationDelay = 0;
    work->dialogue.surfaceAllocated = 1;
#if SHENMUE_IS_S1
    work->dialogue.active = 1;
    work->dialogue.mode = 0;
#endif
    work->dialogue.reader.columns = 46;
    work->dialogue.reader.rows = 2;
    work->dialogue.reader.flags = 2;
#if SHENMUE_IS_S1
    work->dialogueSource[0] = 0;
#endif
    WIND_SetCallback(work->dialogueWindow, ProcessDialogueRelated, &work->dialogue);
    return task;
}

#undef SCEN_SETUP_SUBTITLE_WINDOW

void SCEN_Callback(TaskData *data) {
    ScenarioTaskData *const work = ((ScenarioTaskData *)(data));
    scenParseStackRecursively(work->scenarioWindow);
    SCNF_Update(work->scenarioFunctions);
    SEQ_ParseFrame(work->scenarioConstants);
#if SHENMUE_IS_S1
    CVWK_Update(work->voiceWork);
#else
    SEQ_Cleanup(work->voiceWork);
#endif
}

void SCEN_BeginMapScript(Task *scenario, void *chunk, uint32_t argument) {
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    Startup_EventBase_uint32_t(work->scenarioWindow, ((ScenarioHeader *)(chunk)), argument);
}
