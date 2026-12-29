#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/startup_assets_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/initialization_dc.h"
#include "s1/player_control_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/debug_print_dc.h"

#include <string.h>

static int16_t GetDebugTalkStatus(void) {
    return g_debug_talk_status;
}

void SCNF_Update(ScenarioFunctionWork *work) {
    if (work) {
        g_scenarioFunctionWork = work;
        if (g_scenarioFunctionWork->active)
            RunScenRuntimeFrame();
        if (GetDebugTalkStatus() >= 0) {
            set_debug_text_position(8, 3);
            DrawText_Debug("DEBUG TALK STATUS : %d", GetDebugTalkStatus());
        }
    }
}

int32_t SCNF_HasFocusedInteraction() {
    if (SRCH_ExecuteCommand(6))
        return 1;
    if (!g_scenarioFunctionWork || !g_scenarioFunctionWork->activeObject || !(g_scenarioFunctionWork->u.flagBytes[2] & 0x20U) ||
        g_scenarioFunctionWork->nearestInteractionAngle > 0x2aaa)
        return 0;
    return 1;
}

const uint32_t *SCEN_GetSearchCharacters(void) {
    return g_scenSearchCharacters;
}

void RequestScenRuntimeObject(uint32_t name, int16_t selector) {
    ScenRuntimeObject *object;
    if (g_scenarioFunctionWork->u.bits.bit14 | CVWK_HasActiveClip())
        return;
    if (!g_scenSequenceCharactersReady) {
        SCNT_ResetRuntime();
        CreateScenSequenceCharacters_s1();
        HLib_EnqueueTaskWithoutParameter(Freetalk_Motion_Main, 8, 0);
    }
    if (!g_scenarioFunctionWork->active)
        UpdateScenTaskTimer_s1();
    if (g_scenarioFunctionWork->activeObject)
        FinalizeScenRuntimeObject_s1(g_scenarioFunctionWork->activeObject);
    g_scenarioFunctionWork->u.flagBytes[3] |= 0x80U;
    g_scenarioFunctionWork->activeObjectName = name;
    object = FindScenRuntimeObject(name);
    if (object) {
        g_scenarioFunctionWork->activeObject = object;
        g_scenarioFunctionWork->u.flagBytes[1] |= 0x40U;
        g_scenarioFunctionWork->u.flagBytes[2] |= 0x40U;
        object->runtimeState = 0;
        ((int16_t *)object->u.runtimeFlagHalves)[1] &= ~1;
        object->selectorValues[2] = selector;
        ((int16_t *)object->u.runtimeFlagHalves)[0] |= 0x800;
        ((int16_t *)object->u.runtimeFlagHalves)[0] &= 0xffff7fff;
        ((int16_t *)object->u.runtimeFlagHalves)[0] &= ~0x4000;
    }
}

void BindScenSequenceDefinition(const ScenSequenceDefinitionRecord *record, ScenRuntimeObject *object) {
    int16_t offset;
    SHEN_BYTE *const base = ((SHEN_BYTE *)(((ScenSequenceDefinitionRecord *)(record))));
    object->fileHeader = base;
    object->name = record->name;
    object->voicePath = ((const char *)(base + record->voicePathOffset));
    object->scriptStart = base + record->scriptOffset;
    object->lineTable = base + record->lineTableOffset;
    object->participantCount = ((uint8_t)(record->participantCount));
    object->locationCount = record->locationCount;
    object->pointCount = record->pointCount;
    object->kvPairCount = record->kvPairCount;
    object->participants = base + record->participantsOffset;
    object->locations = ((Vector3 *)(base + record->locationsOffset));
    object->talkPoints = ((Vector3 *)(base + record->talkPointsOffset));
    object->kvPairs = base + record->kvPairsOffset;
    object->runtimeState = 0;
    object->u.runtimeFlagBytes[2] |= 1U;
    object->scriptSlot = ((uint16_t)(ResolveScenScriptSlot(object)));
    offset = ((int16_t)(object->scriptSlot * sizeof(ScntScriptSlot)));
    ((ScntScriptSlot *)(((SHEN_BYTE *)(&g_scntScriptSlots[0])) + offset))->range = 9.0f;
}

void CreateScenSequenceCharacters_s1() {
    enum { branchCapacity = sizeof(g_scenarioFunctionWork->randomBranchValues) / sizeof(g_scenarioFunctionWork->randomBranchValues[0]) };
    int32_t count;
    int32_t rangeIndex;
    if (!g_scenarioFunctionWork)
        return;
    memset(g_scenarioFunctionWork->sequenceObjects, 0, sizeof(g_scenarioFunctionWork->sequenceObjects));
    count = 0;
    if (g_pSCST) {
        const ScenSequenceDefinitionRecord *record = ((const ScenSequenceDefinitionRecord *)(((const SHEN_BYTE *)(g_pSCST)) + 0x10));
        while ((uint32_t)count < kScenSequenceObjectCapacity && record->name) {
            BindScenSequenceDefinition(record, &g_scenarioFunctionWork->sequenceObjects[(int16_t)count]);
            ++count;
            record = ((const ScenSequenceDefinitionRecord *)(((const SHEN_BYTE *)(record)) + record->size));
        }
    }
    if (g_scenarioFunctionWork->scenarioChunk) {
        const ScenSequenceDefinitionRecord *record;
        const SHEN_BYTE *const base = ((const SHEN_BYTE *)(g_scenarioFunctionWork->scenarioChunk));
        const SHEN_BYTE *const end = base + ((const uint32_t *)(base))[1];
        record = ((const ScenSequenceDefinitionRecord *)(base + 0x10));
        while ((uint32_t)count < kScenSequenceObjectCapacity && ((const SHEN_BYTE *)(record)) < end) {
            BindScenSequenceDefinition(record, &g_scenarioFunctionWork->sequenceObjects[(int16_t)count]);
            ++count;
            record = ((const ScenSequenceDefinitionRecord *)(((const SHEN_BYTE *)(record)) + record->size));
        }
    }
    g_scenarioFunctionWork->sequenceObjectCount = count;
    if (!g_scenarioFunctionWork->characterHandler) {
#if defined(SHENMUE_S1_SHC)
        g_scenarioFunctionWork->characterHandler = CHAR_AddMapCharacter(3);
        if (g_scenarioFunctionWork->characterHandler) {
            CHID_Init(g_scenarioFunctionWork->scenarioTask, SHEN_NAME_VALUE(SCEN_FREE_CHARACTER), (Character *)g_scenarioFunctionWork->characterHandler);
            CHAR_SetVisibilityEnabled((Character *)g_scenarioFunctionWork->characterHandler, 0);
            HLib_DelayTask(CHAR_GetOwnerTask((Character *)g_scenarioFunctionWork->characterHandler), 0);
        }
#else
        Character *const character = CHAR_AddMapCharacter(3);
        g_scenarioFunctionWork->characterHandler = character;
        if (character) {
            CHID_Init(g_scenarioFunctionWork->scenarioTask, SHEN_NAME_VALUE(SCEN_FREE_CHARACTER), character);
            CHAR_SetVisibilityEnabled(character, 0);
            HLib_DelayTask(CHAR_GetOwnerTask(character), 0);
        }
#endif
    }
    g_scenarioFunctionWork->randomBranchCount = 0;
    for (rangeIndex = 0; rangeIndex < branchCapacity; ++rangeIndex)
        g_scenarioFunctionWork->randomBranchValues[rangeIndex] = 0;
    g_scenarioFunctionWork->currentPadEntry = AllocateClearedPADCEntry();
    g_scenarioFunctionWork->active = 1;
    g_scenInteractionMode = 0;
    g_scenSequenceCharactersReady = 1;
}

void SCNT_InitWrapper_s1() {
    g_scenarioFunctionWork->active = 0;
    g_scenarioFunctionWork->activeObjectName = 0;
    g_scenarioFunctionWork->u.flagBytes[1] &= 0xbfU;
    if (g_scenarioFunctionWork->activeObject && (g_scenarioFunctionWork->activeObject->u.bits.bit25)) {
        SCNT_DisableSubtitles(g_scenarioFunctionWork->scenarioTask);
        g_scnfSuspendedCueTicks = *((volatile uint32_t *)(kTimerCounterRegister)) - g_scnfCueStartTicks;
        g_scenarioFunctionWork->pendingDeltaReset = 1;
    }
    if (g_scenarioFunctionWork->activeObject) {
        SCNT_ResetRuntime();
        if (g_scenarioFunctionWork->activeObject) {
            g_scenarioFunctionWork->activeObject->name = 0;
            g_scenarioFunctionWork->activeObject = nullptr;
        }
    }
    if (g_notebookJingleSubtitle) {
        CVWKRuntimeSlot *const slot = g_notebookJingleSubtitle;
        if (CVWK_IsSlotActive(slot))
            shenForceClearCurrentSubtitles(slot);
        g_notebookJingleSubtitle = nullptr;
    }
    SCNF_EndPlayerConversation();
    SCNF_RestorePadContext();
    SCNF_HideConversationNotification();
}

void RunScenRuntimeFrame() {
    g_scenarioFunctionWork->u.flagBytes[2] &= 0x7fU;
    UpdateScenTaskData_s1();
    if (g_scenarioFunctionWork->u.bits.bit31) {
        if (g_scenarioFunctionWork->activeObject) {
            SCNT_Core(g_scenarioFunctionWork->activeObject);
            if (SCEN_IsActiveRuntimeObjectReady()) {
                g_scenarioFunctionWork->u.flagBytes[2] &= 0xbfU;
                g_scenarioFunctionWork->u.flagBytes[3] &= 0x7fU;
                g_scenarioFunctionWork->activeObjectName = 0;
                g_scenarioFunctionWork->activeObject = nullptr;
                g_scenarioFunctionWork->u.flagBytes[1] &= 0xbfU;
            }
        }
    } else {
        if (!(g_scenarioFunctionWork->u.bits.bit14 | CVWK_HasActiveClip()) && SRCH_ExecuteCommand(3) < 0) {
            const ScenRuntimeObject *const active = g_scenarioFunctionWork->activeObject;
            if (!active || (!active->u.bits.bit13 && !active->u.bits.bit14 && !active->u.bits.bit12)) {
                float distances[24];
                int32_t states[24];
#if defined(SHENMUE_S1_SHC)
                int32_t selected;
#else
                int16_t selected;
#endif
                int32_t index;
                g_scenarioFunctionWork->u.flagBytes[3] &= 0xfbU;

                selected = SCEN_InteractiveObjects_float_int32_t(distances, states);
                for (index = 0; index < g_scenarioFunctionWork->objectCount; ++index) {
                    if (index == selected)
                        continue;
                    if (states[index] == 1)
                        states[index] = 2;
                    SCNF_UpdateObjectActivation(&g_scenarioFunctionWork->objects[index], states[index], distances[index]);
                }
                if (selected >= 0)
                    SCNF_UpdateObjectActivation(&g_scenarioFunctionWork->objects[selected], states[selected], distances[selected]);
            }
        }
        if (g_scenarioFunctionWork->activeObjectName == g_scenarioFunctionWork->previousObjectName && g_scenarioFunctionWork->previousObjectName) {
            SCNT_Core(g_scenarioFunctionWork->activeObject);
        } else {
            g_scenarioFunctionWork->previousObjectName = g_scenarioFunctionWork->activeObjectName;
            g_scntScriptSlots[0].waitOffset = 0;
        }
    }
}

int32_t ScenCalcCharacterInRange(ScenRuntimeObject *object, float *distance, uint16_t *angle);

int32_t SCEN_InteractiveObjects_float_int32_t(float *distances, int32_t *states) {
    int32_t selected;
    float bestDistance;
    uint16_t bestAngle;
    int32_t count;
    int32_t index;
#if defined(SHENMUE_S1_SHC)
    float distance;
    uint16_t angle;
#endif
    if (g_scenarioFunctionWork->activeObject) {
        const uint32_t focused = SRCH_ExecuteCommand(6);
        if (focused) {
            int32_t index;
            if (focused != g_scenarioFunctionWork->activeObject->name) {
                int32_t index;
                g_scenarioFunctionWork->activeObject->walkAwayReply = nullptr;
                for (index = 0; index < g_scenarioFunctionWork->objectCount; ++index) {
                    if (g_scenarioFunctionWork->objects[((int16_t)(index))].name == focused) {
                        g_scenarioFunctionWork->activeObject = &(g_scenarioFunctionWork->objects[((int16_t)(index))]);
                        g_scenarioFunctionWork->activeObjectName = focused;
                        break;
                    }
                }
            }
            for (index = 0; index < g_scenarioFunctionWork->objectCount; ++index) {
                ScenRuntimeObject *object = &(g_scenarioFunctionWork->objects[((int16_t)(index))]);
                if (&(*object) == g_scenarioFunctionWork->activeObject) {
#if !defined(SHENMUE_S1_SHC)
                    float distance;
                    uint16_t angle;
#endif
                    const int32_t state = ScenCalcCharacterInRange(object, &distance, &angle);
                    distances[index] = distance;
                    states[index] = state;
                    if (state > 0)
                        return index;
                }
            }
        }
    }
    selected = -1;
    bestDistance = 1000.0f;

    count = 0;
    for (index = 0; index < g_scenarioFunctionWork->objectCount; ++index) {
        ScenRuntimeObject *object = &(g_scenarioFunctionWork->objects[((int16_t)(index))]);
#if !defined(SHENMUE_S1_SHC)
        float distance;
        uint16_t angle;
#endif
        const int32_t state = ScenCalcCharacterInRange(object, &distance, &angle);
        distances[index] = distance;
        states[index] = state;
        if (state > 0) {
            if (count < 8)
                g_scenSearchCharacters[count++] = object->name;
            if (distance < bestDistance) {
                selected = index;
                bestDistance = distance;
                bestAngle = angle;
            }
        }
    }
    g_scenSearchCharacters[count] = 0;
    g_scenarioFunctionWork->nearestInteractionDistance = bestDistance;
    g_scenarioFunctionWork->nearestInteractionAngle = bestAngle;
    return selected;
}

void SCNF_UpdateObjectActivation(ScenRuntimeObject *object, int32_t requested, float unused0) {
    int32_t state;
    const ScenRuntimeObject *const active = g_scenarioFunctionWork->activeObject;
    if (active && active != object) {
        object->u.runtimeFlagHalves[1] &= (int16_t)~0x20;
        return;
    }
    if (requested == 2)
        state = 0;
    else
        state = requested;
    if (state < 0)
        return;
    if (object->u.bits.bit18)
        state = 1;
#if defined(SHENMUE_S1_SHC)
    if (object->u.bits.bit30)
#else
    if (object->u.runtimeFlagBytes[3] & 0x40U)
#endif
        state = 1;
    if (!state) {
        if (object->walkAwayReply) {
            if (SCEN_PlayerAllowsInteraction() && (navGetMovementAnimationFrames() > 0 || navGetActiveAnimationFrames() > 0)) {
                state = 1;
                g_scenarioFunctionWork->u.flagBytes[1] |= 0x40U;
                object->savedInstructionPtr = object->instructionPtr;
                object->instructionPtr = object->walkAwayReply;
                object->u.runtimeFlagHalves[1] |= 0x4000U;
            }
            object->walkAwayReply = nullptr;
        } else {
            if (object->u.bits.bit10) {
                if (g_scenarioFunctionWork->activeObjectName == object->name) {
                    g_scenarioFunctionWork->activeObjectName = 0;
                    g_scenarioFunctionWork->activeObject = nullptr;
                    g_scenarioFunctionWork->u.flagBytes[1] &= 0xbfU;
                }
                object->u.runtimeFlagHalves[0] &= 0xfbffU;
                SCNF_LogStateChange(object, -7);
                FinalizeScenRuntimeObject_s1(object);
            }
            object->u.runtimeFlagHalves[0] &= 0xf7ffU;
        }
    }
    if (state) {
        if (g_scenarioFunctionWork->activeObject && g_scenarioFunctionWork->activeObjectName != object->name &&
            g_scenarioFunctionWork->activeObject->u.bits.bit11)
            state = 0;
        if (state) {
            if (!(object->u.bits.bit10)) {
                SCNF_LogStateChange(object, -6);
                object->u.runtimeFlagHalves[0] |= 0x400U;
            }
            object->u.runtimeFlagHalves[0] |= 0x800U;
            g_scenarioFunctionWork->u.flagBytes[3] |= 4U;
            g_scenarioFunctionWork->activeObjectName = object->name;
            g_scenarioFunctionWork->activeObject = object;
        }
    }
}

void FinalizeScenRuntimeObject_s1(ScenRuntimeObject *object) {
    uint32_t event[2];
    if (!object)
        return;
    if (object->u.bits.bit17) {
        ((int16_t *)object->u.runtimeFlagHalves)[1] &= ~2;
        g_scenarioFunctionWork->activeObjectName = 0;
        g_scenarioFunctionWork->previousObjectName = 0;
        ((int16_t *)object->u.runtimeFlagHalves)[0] &= ~0x200;
        SCNF_RestorePlayerControl();
        SCNF_EndPlayerConversation();
    }
    SCNF_HideConversationNotification();
    g_scnfConversationRunning = 0;
    ((int16_t *)object->u.runtimeFlagHalves)[0] &= ~0x2000;
    ((int16_t *)object->u.runtimeFlagHalves)[0] |= 0x20;
    if (object->runtimeState == 7) {
        object->runtimeState = 1;
        ((int16_t *)object->u.runtimeFlagHalves)[0] &= 0xffff7fff;
        ((int16_t *)object->u.runtimeFlagHalves)[1] &= ~0x80;
        object->savedInstructionPtr = nullptr;
    }
    if (object->u.bits.bit14)
        ((int16_t *)object->u.runtimeFlagHalves)[0] &= ~0x4000;

    while (SCNF_DequeueRelationEvent(event)) {
    }
}

int32_t SCEN_IsActiveRuntimeObjectReady() {
    if (g_scenarioFunctionWork->activeObject) {
        switch (g_scenarioFunctionWork->activeObject->runtimeState) {
        case 1:
        case 2:
        case 3:
            break;
        default:
            return 0;
        }
        if (g_scenarioFunctionWork->activeObject->u.bits.bit14 || g_scenarioFunctionWork->activeObject->u.bits.bit13 ||
            g_scenarioFunctionWork->activeObject->u.bits.bit12)
            return 0;
    }
    return 1;
}

#include "s1/task/came_dc.h"
#include "s1/task/tmex_dc.h"

void SCNF_LogStateChange(const ScenRuntimeObject *object, int32_t eventCode) {
    uint32_t event[2];
    event[0] = object->name;
    event[1] = ((uint32_t)(eventCode));
    EnqueueScenarioRelationData(g_scenarioFunctionWork->scnaRelationHandle, event, sizeof(event));
}

void SCNF_LogStateChangeWithPoint(const ScenRuntimeObject *object, int32_t eventCode, const Vector3 *point) {
    uint32_t event[3];
    event[0] = object->name;
    event[1] = (uint32_t)eventCode;
    event[2] = (uintptr_t)point;
    EnqueueScenarioRelationData(g_scenarioFunctionWork->scnaRelationHandle, event, sizeof(event));
}

#if defined(SHENMUE_S1_SHC)
#define ScenPresentationState() ((int8_t)TMEX_GetPresentationState())
#else
#define ScenPresentationState() ((int8_t)g_tmexValHigh)
#endif

int32_t SCEN_PlayerAllowsInteraction() {
    return ShouldRun() && ((uint8_t)(UI_GetInputMode())) == 7 && !((uint8_t)(GetNotebookHelpOverrideActive())) && !ScenPresentationState() &&
        (!CAME_IsAnalogPressureActive() || CAME_GetAuthorGameState() || SRCH_ExecuteCommand(6)) && SRCH_ExecuteCommand(3) < 0;
}

#undef ScenPresentationState

void ResetScenRuntimeState_s1() {
    uint32_t event[2];
    int32_t rangeIndex;
    ScenTimelineEntry *entry;
    if (g_scenarioFunctionWork->activeObject)
        FinalizeScenRuntimeObject_s1(g_scenarioFunctionWork->activeObject);
    if (cpctIsCurrentOperand(g_scenarioFunctionWork->activeObjectName))
        CPCT_SetLastOperand(0);
    entry = g_scenTimelineEntries;
    for (rangeIndex = 0; rangeIndex < kScenTimelineCapacity; ++rangeIndex) {
        entry->time = ((float)(((uint32_t)(g_scnfCueStartTicks - *((volatile uint32_t *)(kTimerCounterRegister)))))) / 12500000.0f;
        entry->payload = nullptr;
        entry->command = 0;
        entry->retained0c = 0;
        ++entry;
    }

    while (SCNF_DequeueRelationEvent(event)) {
    }
    SCNF_RestorePadContext();
    SCNF_EndPlayerConversation();
    SCNF_RestorePlayerControl();
    if (g_scenarioFunctionWork->u.bits.bit29)
        convEndConversationCamera();
    g_scenarioFunctionWork->u.flagBytes[3] &= 0xefU;
    g_scenarioFunctionWork->u.flagBytes[3] &= 0xf7U;
    g_scenarioFunctionWork->activeObjectName = 0;
    g_scenarioFunctionWork->activeObject = nullptr;
    g_scenarioFunctionWork->u.flagBytes[3] &= 0x7fU;
    g_scenarioFunctionWork->u.flagBytes[2] &= 0xbfU;
    g_scenarioFunctionWork->u.flagBytes[2] &= 0xf7U;
    g_scenarioFunctionWork->u.flagBytes[1] &= 0xbfU;
    g_scnfCueStartTicks = *((volatile uint32_t *)(kTimerCounterRegister));
}

void UpdateScenTaskData_s1() {
    ScenRuntimeObject previous[24];
    uint32_t name;
    void *rawRecord;
    int32_t previousCount;
    int32_t oldIndex;
    int32_t index;
    int32_t found;
    uintptr_t delta;
    if (!g_scenarioFunctionWork->activeObject || !(g_scenarioFunctionWork->activeObject->u.bits.bit11)) {
        memcpy(previous, g_scenarioFunctionWork->objects, ((uint32_t)(g_scenarioFunctionWork->objectCount)) * sizeof(ScenRuntimeObject));
        g_scenRuntimeObjectCursor = 0;
        memset((&g_scenRuntimeObjectBuckets[0]), 0, sizeof(g_scenRuntimeObjectBuckets));
        previousCount = g_scenarioFunctionWork->objectCount;
        g_scenarioFunctionWork->objectCount = 0;
        memset(g_scenarioFunctionWork->objects, 0, ((uint32_t)(previousCount)) * sizeof(ScenRuntimeObject));
        found = GetFirstScenarioRecord(&name, &rawRecord);
        while (found) {
            SHEN_BYTE *header = ((SHEN_BYTE *)(rawRecord));
            SHEN_BYTE *base;
            ScenRuntimeObject *object;
            if (*((uint32_t *)(header)) != TASK_SCNF)
                header = ((SHEN_BYTE *)(rawRecord)) + 0x10;
            base = ((SHEN_BYTE *)(rawRecord)) + 0x10;
            object = AllocateScenRuntimeObject(name);
            if (object) {
                const ScenSequenceDefinitionRecord *const record = ((const ScenSequenceDefinitionRecord *)(base));
                ++g_scenarioFunctionWork->objectCount;
                object->fileHeader = base;
                object->name = record->name;
                object->voicePath = ((const char *)(base + record->voicePathOffset));
                object->scriptStart = base + record->scriptOffset;
                object->lineTable = base + record->lineTableOffset;
                object->participantCount = record->participantCount;
                object->locationCount = record->locationCount;
                object->pointCount = record->pointCount;
                object->kvPairCount = record->kvPairCount;
                object->participants = base + record->participantsOffset;
                object->locations = ((Vector3 *)(base + record->locationsOffset));
                object->talkPoints = ((Vector3 *)(base + record->talkPointsOffset));
                object->kvPairs = base + record->kvPairsOffset;
                object->conversationCameraMode = -1;
                object->u.runtimeFlagHalves[1] |= 1U;
                object->scriptSlot = ((uint16_t)(ResolveScenScriptSlot(object)));
                object->runtimeState = 1;
            }
            found = GetNextScenarioRecord(&name, &rawRecord);
        }
        for (oldIndex = 0; oldIndex < previousCount; ++oldIndex) {
            ScenRuntimeObject *const old = &(previous[((int16_t)(oldIndex))]);
            for (index = 0; index < g_scenarioFunctionWork->objectCount; ++index) {
                if (g_scenarioFunctionWork->objects[((int16_t)(index))].name != old->name)
                    continue;
                {
                    const int16_t offset = ((int16_t)(((int16_t)(index)) * ((int32_t)(sizeof(ScenRuntimeObject)))));
                    delta = ((uintptr_t)(((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->objects)) + offset))->fileHeader)) - ((uintptr_t)(old->fileHeader));
                    old->hashNext = ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->objects)) + offset))->hashNext;
                    memcpy(((SHEN_BYTE *)(g_scenarioFunctionWork->objects)) + offset, old, sizeof(ScenRuntimeObject));
                    if (old->instructionPtr)
                        ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->objects)) + offset))->instructionPtr = ((SHEN_BYTE *)(((uintptr_t)(old->instructionPtr)) + delta));
                    if (old->walkAwayReply)
                        ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->objects)) + offset))->walkAwayReply = ((SHEN_BYTE *)(((uintptr_t)(old->walkAwayReply)) + delta));
                    if (old->savedInstructionPtr)
                        ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->objects)) + offset))->savedInstructionPtr = ((void *)(((uintptr_t)(old->savedInstructionPtr)) + delta));
                    if (old->nearestPoint)
                        ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->objects)) + offset))->nearestPoint = ((Vector3 *)(((uintptr_t)(old->nearestPoint)) + delta));
                }
                break;
            }
        }
    } else if (g_scenarioFunctionWork->activeObject && (g_scenarioFunctionWork->activeObject->u.runtimeFlagBytes[1] & 8U) &&
               !(g_scenarioFunctionWork->u.flagBytes[2] & 0x40U)) {
        if (SCEN_IsExplicitlyRequested(g_scenarioFunctionWork->activeObject->name))
            found = 1;
        else {
            found = GetFirstScenarioRecord(&name, &rawRecord);
            while (found) {
                if (g_scenarioFunctionWork->activeObject->name == name)
                    break;
                found = GetNextScenarioRecord(&name, &rawRecord);
            }
        }
        if (!found) {
            for (index = 0; index < g_scenarioFunctionWork->objectCount; ++index) {
                if (g_scenarioFunctionWork->objects[((int16_t)(index))].name == g_scenarioFunctionWork->activeObject->name) {
                    memset(&(g_scenarioFunctionWork->objects[((int16_t)(index))]), 0, sizeof(ScenRuntimeObject));
                    break;
                }
            }
            ResetScenRuntimeState_s1();
        }
    }
}

int32_t SCEN_IsExplicitlyRequested(uint32_t name) {
    return cpctIsCurrentOperand(name) || cpctIsPreviousOperand(name) || name == g_scnfRequestedObjectName ? 1 : 0;
}

void SCNF_HideConversationNotification() {
    if (g_scenarioFunctionWork->u.bits.bit21) {
        g_scenarioFunctionWork->u.flagBytes[2] &= 0xdfU;
        UI_ICONRequestNotification(0x100, 0, 0, 2);
    }
}

void SCNF_RestorePadContext() {
    if (g_scenarioFunctionWork->u.bits.bit30) {
        g_scenarioFunctionWork->u.flagBytes[3] &= 0xbfU;
        shenUpdateInputsInto(((PadCaptureEntry *)(g_scenarioFunctionWork->restorePadEntry)));
    }
}

void SCNF_RestorePlayerControl() {
    if (g_scenarioFunctionWork->u.bits.bit16) {
        g_scenarioFunctionWork->u.flagBytes[2] &= 0xfeU;
        ryoReleaseControlBlock();
    }
}

uint32_t SCEN_GetInteractionCharacterId() {
    ScenarioFunctionWork *const work = g_scenarioFunctionWork;
    return !work || !work->activeObject || !(work->u.bits.bit14 | CVWK_HasActiveClip())
        ? 0
        : g_scenarioFunctionWork->activeObject->name;
}

uint32_t SCNF_GetConversationBusyFlags() {
    return g_scenarioFunctionWork->u.bits.bit14 | CVWK_HasActiveClip();
}

const uint32_t *SCEN_GetCharacterReferenceList(uint32_t character) {
    if (g_scenarioFunctionWork->activeObject && (g_scenarioFunctionWork->u.flagBytes[1] & 0x40U)) {
        uint32_t index;
        const uint32_t *list = g_scenDialogueTables.referencedCharacterIds;
        for (index = 0; index < 24; ++index) {
            if (!list[index])
                return nullptr;
            if (list[index] == character)
                return list;
        }
    }
    return nullptr;
}

#endif
