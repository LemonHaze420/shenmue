#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/mmtk_dc.h"
#include <string.h>
#if SHENMUE_IS_DEMO
#include "s1/player_control_dc.h"
#include "s1/ui_dc.h"
#endif

void SCEN_BeginMapScript(Task *scenario, void *chunk, uint32_t argument) {
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    Startup_EventBase_uint32_t(work->scenarioWindow, ((ScenarioHeader *)(chunk)), argument);
}

ScenarioFunctionWork *g_scenarioFunctionWork = nullptr;
int32_t g_scnfDynamicSlotCursor = 0;
SHEN_ARRAY(int32_t, SHENMUE_IS_DEMO ? 32 : 24, g_scnfDynamicSlotNames) = SHEN_ZERO;
uint32_t g_scnfInteractionBlocked = 0;
uint32_t g_scnfCueStartTicks = 0;
uint32_t g_scnfPausedCueTicks = 0;

float g_animatedSequencePlayDistance = 0.0f;

void CONV_SetPaused(int32_t paused);

ScenarioSequence *ASEQ_SCNC_Init(Task *task);
CVWK *CVWK_Initialize();
void SRCH_InitEx(SHEN_CONST SearchEntry *data);
void SEQ_ParseFrame(ScenarioSequence *sequence);
void SEQ_Cleanup();
void CVWK_Update(CVWK *work);

Task *SCEN_Init(queue)
int16_t queue;
{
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
    map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    SCNT_InitializeScenarioDialogue(work, map->windTask);
    return task;
}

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

ScenarioFunctionWork *ASEQ_SCNF_Init(Task *scenarioTask) {
#if SHENMUE_IS_S1
    int32_t searchIndex;
    int32_t timelineIndex;
#endif
    ScenTimelineEntry *entry;
    size_t slotIndex;
    ScntScriptSlot *slot;
    int32_t *name;
    size_t nameIndex;
    ScenarioFunctionWork *const work = ((ScenarioFunctionWork *)(HLib_AllocHeapMemBlock(sizeof(ScenarioFunctionWork), SHEN_NAME_VALUE(TASK_SCNF))));
    g_scenarioFunctionWork = work;
    memset(work, 0, sizeof(*work));
    work->scenarioTask = scenarioTask;
    work->active = 0;
    work->scnaRelationHandle = AcquireScenarioRelationQueue(SHEN_NAME_VALUE(SCNA_RELATION));
    work->scnfRelationHandle = AcquireScenarioRelationQueue(SHEN_NAME_VALUE(TASK_SCNF));
#if SHENMUE_IS_DEMO
    work->flagBits = g_scenarioStepLut.bitFlags64;
    work->globalFlagBits = (&g_shenmueFlags[0]);
    work->counters = g_scenarioStepLut.steps;
#endif
    work->characterHandler = nullptr;
    g_scnfInteractionBlocked = 0;
#if SHENMUE_IS_S1
    g_scnfConversationRunning = 0;
#endif
    g_animatedSequencePlayDistance = 2.0f;
#if SHENMUE_IS_S1
    g_scnfRequestedObjectName = 0;
    g_notebookJingleSubtitle = nullptr;
    g_scenSequenceCharactersReady = 0;
    for (searchIndex = 0; searchIndex < (int32_t)(sizeof(g_scenSearchCharacters) / sizeof((g_scenSearchCharacters)[0])); ++searchIndex)
        g_scenSearchCharacters[searchIndex] = 0;
#endif
    g_scnfDynamicSlotCursor = ((int32_t)((sizeof(g_scnfDynamicSlotNames) / sizeof((g_scnfDynamicSlotNames)[0])))) - 1;
    for (nameIndex = 0; nameIndex < sizeof(g_scnfDynamicSlotNames) / sizeof((g_scnfDynamicSlotNames)[0]); ++nameIndex) {
        name = &(g_scnfDynamicSlotNames)[nameIndex];
        (*name) = -1;
    }
    for (slotIndex = 0; slotIndex < sizeof(g_scntScriptSlots) / sizeof((g_scntScriptSlots)[0]); ++slotIndex) {
        slot = &(g_scntScriptSlots)[slotIndex];
#if SHENMUE_IS_S1
        slot->selectedStateOffset = 0;
        slot->waitOffset = 0;
        slot->resumeOffset = 0;
        slot->reentryOffset = 0;
#endif
        slot->range = 9.0f;
    }
#if SHENMUE_IS_S1
    for (timelineIndex = 0; timelineIndex < (int32_t)(sizeof(g_scenTimelineEntries) / sizeof((g_scenTimelineEntries)[0])); ++timelineIndex) {
        entry = &(g_scenTimelineEntries)[timelineIndex];
        entry->time = ((float)(g_scnfCueStartTicks - *((volatile uint32_t *)(kTimerCounterRegister)))) / 12500000.0f;
        entry->payload = nullptr;
        entry->command = 0;
        entry->retained0c = 0;
    }
    g_debug_talk_status = -1;
#endif
    return work;
}

void SCNF_SetChunk(void *chunk) {
    g_scenarioFunctionWork->active = 0;
    g_scenarioFunctionWork->scenarioChunk = ((ScenarioHeader *)(chunk));
}

void SCNF_SetPaused(int32_t paused) {
    uint32_t now;
    CONV_SetPaused(paused);
    now = *((volatile uint32_t *)(kTimerCounterRegister));
    if (paused)
        g_scnfPausedCueTicks = now - g_scnfCueStartTicks;
    else
        g_scnfCueStartTicks = now - g_scnfPausedCueTicks;
#if SHENMUE_IS_DEMO
    if (!cpctIsTatehizaStateActive() && (g_scenarioFunctionWork->u.flagBytes[2] & 0x20U))
        UI_ICONRequestNotification(0x100, 0, 0, paused ? 2 : 1);
#endif
}

void SCEN_SetAnimatedSequencePlayDistance(float value) {
    g_animatedSequencePlayDistance = value;
}

void SCEN_ResetAnimatedSequencePlayDistance() {
    g_animatedSequencePlayDistance = 99999.0f;
}

#endif
