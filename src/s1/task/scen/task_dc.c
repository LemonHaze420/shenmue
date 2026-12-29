#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scnt_dialogue_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/mmtk_dc.h"
#include <string.h>
#if SHENMUE_IS_DEMO
#include "s1/player_control_dc.h"
#include "s1/ui_dc.h"
#endif

ScenarioFunctionWork *g_scenarioFunctionWork;
int32_t g_scnfDynamicSlotCursor;
SHEN_ARRAY(int32_t, SHENMUE_IS_DEMO ? 32 : 24, g_scnfDynamicSlotNames) = SHEN_ZERO;
uint32_t g_scnfInteractionBlocked;
uint32_t g_scnfCueStartTicks;
uint32_t g_scnfPausedCueTicks;

float g_animatedSequencePlayDistance;

void CONV_SetPaused(int32_t paused);

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/task/scen/task_start_dc.inc"
#endif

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
    name = g_scnfDynamicSlotNames;
    for (nameIndex = 0; nameIndex < sizeof(g_scnfDynamicSlotNames) / sizeof(g_scnfDynamicSlotNames[0]); ++nameIndex)
        *name++ = -1;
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
#if defined(SHENMUE_S1_SHC)
    entry = g_scenTimelineEntries;
    for (timelineIndex = 0; timelineIndex < kScenTimelineCapacity; ++timelineIndex, ++entry) {
#else
    for (timelineIndex = 0; timelineIndex < kScenTimelineCapacity; ++timelineIndex) {
        entry = &g_scenTimelineEntries[timelineIndex];
#endif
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
