#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/ctrl_dc.h"
#include "s1/ui_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/char_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/cycle_man_dc.h"

#include <stdlib.h>
#include <string.h>

int32_t g_scenCycleHoldActive = 0;

int32_t SCEN_CycleHoldRequested() {
    return ((int8_t)(g_scenInteractionInput.vehicleConversationPending));
}

void SCEN_SetCycleHold(int32_t state) {
    if (state)
        g_bGlobalFlag = 1;
    g_scenCycleHoldActive = state;
}

uint32_t SCEN_CycleHoldAllowed() {
    const ScenRuntimeObject *const object = g_scenarioFunctionWork->activeObject;
    return object && !(object->u.runtimeFlagBytes[0] & 8U) ? 1U : 0U;
}

const uint32_t *SCEN_GetCharacterReferenceList(uint32_t character) {
    return ((const uint32_t *)(QueryScenRuntimeObject(character, 8, 0)));
}

void InitEffectTablesNative();
void EFFE_EnqueueUpdateTask();
void EFFE_ResetGeometryPools();

void UpdateScenTaskData() {
    SHEN_ARRAY(ScenRuntimeObject, 32, previous);
    int32_t previousCount;
    uint32_t identifier;
    void *rawRecord;
    int32_t previousIndex;
    int32_t state;
    const ScenRuntimeObject *const active = g_scenarioFunctionWork->activeObject;
    if (!active || !(active->u.runtimeFlagBytes[1] & 4U)) {
    memcpy((&previous[0]), g_scenarioFunctionWork->objects, sizeof(previous));
    previousCount = g_scenarioFunctionWork->objectCount;
    g_scenRuntimeObjectCursor = 0;
    memset((&g_scenRuntimeObjectBuckets[0]), 0, sizeof(g_scenRuntimeObjectBuckets));
    memset(g_scenarioFunctionWork->objects, 0, sizeof(g_scenarioFunctionWork->objects));
    state = GetFirstScenarioRecord(&identifier, &rawRecord);
    g_scenarioFunctionWork->objectCount = 0;
    while (state == 1) {
        const SHEN_BYTE *const base = ((const SHEN_BYTE *)(rawRecord)) + 0x10;
        ScenRuntimeObject *const object = AllocateScenRuntimeObject(identifier);
        if (object) {
            object->fileHeader = ((SHEN_BYTE *)(base));
            object->name = ((const ScenDefinitionRecord *)(base - 0x10))->name;
            object->voicePath = ((const char *)(base + ((const ScenDefinitionRecord *)(base - 0x10))->voicePathOffset));
            object->scriptStart = ((SHEN_BYTE *)(base + ((const ScenDefinitionRecord *)(base - 0x10))->scriptOffset));
            object->lineTable = ((SHEN_BYTE *)(base + ((const ScenDefinitionRecord *)(base - 0x10))->lineTableOffset));
            object->participantCount = ((const ScenDefinitionRecord *)(base - 0x10))->participantCount;
            object->locationCount = ((const ScenDefinitionRecord *)(base - 0x10))->locationCount;
            object->pointCount = ((const ScenDefinitionRecord *)(base - 0x10))->pointCount;
            object->kvPairCount = ((const ScenDefinitionRecord *)(base - 0x10))->kvPairCount;
            object->participants = ((void *)(base + ((const ScenDefinitionRecord *)(base - 0x10))->participantsOffset));
            object->locations = ((Vector3 *)(base + ((const ScenDefinitionRecord *)(base - 0x10))->locationsOffset));
            object->talkPoints = ((Vector3 *)(base + ((const ScenDefinitionRecord *)(base - 0x10))->talkPointsOffset));
            object->kvPairs = ((void *)(base + ((const ScenDefinitionRecord *)(base - 0x10))->kvPairsOffset));
            object->conversationCameraMode = -1;
            object->u.runtimeFlagBytes[1] |= 0x20U;
            object->scriptSlot = ((uint16_t)(ResolveScenScriptSlot(object)));
            object->runtimeState = 1;
        }
        g_scenarioFunctionWork->objectCount = ((int32_t)(((uint32_t)(g_scenarioFunctionWork->objectCount)) + 1U));
        state = GetNextScenarioRecord(&identifier, &rawRecord);
    }
    for (previousIndex = 0; previousIndex < previousCount; ++previousIndex) {
        int16_t index;
        const ScenRuntimeObject *const old = ((const ScenRuntimeObject *)(((const SHEN_BYTE *)((&previous[0]))) + ((int16_t)(previousIndex * 0x17c))));
        for (index = 0; index < g_scenarioFunctionWork->objectCount; ++index) {
            uintptr_t delta;
            if (g_scenarioFunctionWork->objects[index].name != old->name)
                continue;
            g_scenarioFunctionWork->objects[index].cachedState = old->cachedState;
            g_scenarioFunctionWork->objects[index].u.runtimeFlags = old->u.runtimeFlags;
            g_scenarioFunctionWork->objects[index].runtimeState = old->runtimeState;
            delta = ((uintptr_t)(g_scenarioFunctionWork->objects[index].fileHeader)) - ((uintptr_t)(old->fileHeader));
            if (old->instructionPtr)
                g_scenarioFunctionWork->objects[index].instructionPtr = ((SHEN_BYTE *)(((uintptr_t)(old->instructionPtr)) + delta));
            if (old->walkAwayReply)
                g_scenarioFunctionWork->objects[index].walkAwayReply = ((SHEN_BYTE *)(((uintptr_t)(old->walkAwayReply)) + delta));
            if (old->savedInstructionPtr)
                g_scenarioFunctionWork->objects[index].savedInstructionPtr = ((void *)(((uintptr_t)(old->savedInstructionPtr)) + delta));
            if (old->nearestPoint)
                g_scenarioFunctionWork->objects[index].nearestPoint = ((Vector3 *)(((uintptr_t)(old->nearestPoint)) + delta));
            break;
        }
    }
    } else {
        if (g_scenarioFunctionWork->activeObject && (g_scenarioFunctionWork->activeObject->u.runtimeFlagBytes[1] & 4U) &&
            !(g_scenarioFunctionWork->u.flagBytes[2] & 0x40U)) {
            uint32_t identifier;
            void *record;
            int32_t state = GetFirstScenarioRecord(&identifier, &record);
            while (state == 1 && identifier != g_scenarioFunctionWork->activeObject->name)
                state = GetNextScenarioRecord(&identifier, &record);
            if (!state) {
                int32_t index;
                for (index = 0; index < g_scenarioFunctionWork->objectCount; ++index) {
                    const int16_t offset = ((int16_t)(index * 0x17c));
                    ScenRuntimeObject *const object = ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->objects)) + offset));
                    if (object->name == g_scenarioFunctionWork->activeObject->name) {
                        memset(object, 0, sizeof(*object));
                        break;
                    }
                }
                g_scenarioFunctionWork->activeObject->u.runtimeFlagBytes[1] &= 0xfbU;
                ResetScenScriptRuntimeState();
            }
        }
    }
}

int32_t SCEN_IsActiveRuntimeObjectReady() {
    const ScenRuntimeObject *const active = g_scenarioFunctionWork->activeObject;
    if (active && active->runtimeState != 2 && active->runtimeState != 3)
        return 0;
    return 1;
}

void RequestScenRuntimeObject(uint32_t name, int16_t selector) {
    g_scenarioFunctionWork->u.flagBytes[3] |= 0x80U;
    g_scenarioFunctionWork->activeObjectName = name;
    {
ScenRuntimeObject *const object = FindScenRuntimeObject(name);
    if (object) {
        g_scenarioFunctionWork->activeObject = object;
        object->runtimeState = 0;
        object->u.runtimeFlagBytes[1] &= 0xdfU;
        object->selectorValues[2] = selector;
        object->u.runtimeFlagBytes[1] |= 4U;
        object->u.runtimeFlagBytes[1] &= 0xefU;
        object->u.runtimeFlagBytes[1] &= 0xf7U;
        g_scenarioFunctionWork->u.flagBytes[2] |= 0x40U;
    }

}
}

int32_t SetScenRuntimeObjectExecutionLock(uint32_t name, int32_t enabled) {
    int32_t previous;
    ScenRuntimeObject *const object = FindScenRuntimeObject(name);
    if (!object)
        return 2;
    previous = object->u.runtimeFlagBytes[1] & 0x80U ? 1 : 0;
    object->u.runtimeFlags = (object->u.runtimeFlags & ~0x8000U) | (enabled ? 0x8000U : 0U);
    return previous;
}

void ResetScenScriptRuntimeState() {
    g_scenarioFunctionWork->u.flagBytes[3] &= 0x7fU;
    g_scenarioFunctionWork->u.flagBytes[2] &= 0xbfU;
    g_scenarioFunctionWork->activeObjectName = 0;
    {
ScenRuntimeObject *const object = g_scenarioFunctionWork->activeObject;
    if (object) {
        g_scenarioFunctionWork->activeObject = nullptr;
        if (!ShouldRun()) {
            navRequestSpecialControl(0);
            ryoReleaseControlBlock();
        }
        if (g_scenarioFunctionWork->u.flagBytes[3] & 0x40U) {
            g_scenarioFunctionWork->u.flagBytes[3] &= 0xbfU;
            shenUpdateInputsInto(((PadCaptureEntry *)(g_scenarioFunctionWork->restorePadEntry)));
        }
        FinalizeScenRuntimeObject(object);
    }

}
}

void FinalizeScenRuntimeObject(ScenRuntimeObject *object) {
    uint32_t event[2];
    if (object->u.runtimeFlagBytes[1] & 0x40U) {
        object->u.runtimeFlagBytes[1] &= 0xbfU;
        g_scenarioFunctionWork->activeObjectName = 0;
        g_scenarioFunctionWork->previousObjectName = 0;
        object->u.runtimeFlagBytes[1] &= 0xfeU;
    }
    if (CAME_GetAuthorGameState() && ((uint8_t)(UI_GetInputMode())) == 7)
        SetNewAuthorGameState(0);
    UI_ICONRequestNotification(0x100, 0, 0, 2);
    g_scenarioFunctionWork->u.flagBytes[2] &= 0xdfU;
    g_scenConversationPending = 0;
    g_scenVehicleConversationPending = 0;
    g_scnfInteractionBlocked = 0;
    object->u.runtimeFlagBytes[0] &= 0xefU;
    object->u.runtimeFlagBytes[0] |= 8U;
    if (object->runtimeState == 7) {
        object->runtimeState = 1;
        object->u.runtimeFlagBytes[1] &= 0xefU;
        object->u.runtimeFlagBytes[2] &= 0x7fU;
        object->savedInstructionPtr = nullptr;
    }
    if (object->u.runtimeFlagBytes[1] & 8U)
        object->u.runtimeFlagBytes[1] &= 0xf7U;
    object->pendingCommandCount = 0;
    object->u.runtimeFlagBytes[0] &= 0x7fU;

    while (SCNF_DequeueRelationEvent(event)) {
    }
}

void CreateScenSequenceCharacters() {
    uint32_t count;
    memset(g_scenarioFunctionWork->sequenceObjects, 0, sizeof(g_scenarioFunctionWork->sequenceObjects));
    memset(g_scenarioFunctionWork->objects, 0, sizeof(g_scenarioFunctionWork->objects));
    {
const SHEN_BYTE *const chunk = ((const SHEN_BYTE *)(g_scenarioFunctionWork->scenarioChunk));
    const SHEN_BYTE *cursor = chunk ? chunk + 0x10 : nullptr;
    const SHEN_BYTE *const end = chunk ? chunk + ((const uint32_t *)(chunk))[1] : nullptr;
    if (!g_scenarioFunctionWork->characterHandler) {
        Character *const character = CHAR_AddMapCharacter(3);
        g_scenarioFunctionWork->characterHandler = character;
        if (character) {
            CHID_Init(g_scenarioFunctionWork->scenarioTask, SCEN_FREE_CHARACTER, character);
            SetCharacterVisibility(character, 0);
            HLib_DelayTask(CHAR_GetOwnerTask(character), 0);
        }
    }
    count = 0;
    while (((uintptr_t)(cursor)) < ((uintptr_t)(end)) && count < 16) {
        int16_t offset;
        int16_t slotOffset;
        const ScenSequenceDefinitionRecord *const definition = ((const ScenSequenceDefinitionRecord *)(cursor));
        offset = ((int16_t)(count * sizeof(ScenRuntimeObject)));
        {
ScenRuntimeObject *const object = ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->sequenceObjects)) + offset));
        object->fileHeader = ((SHEN_BYTE *)(cursor));
        object->name = definition->name;
        object->voicePath = ((const char *)(cursor + definition->voicePathOffset));
        object->scriptStart = ((SHEN_BYTE *)(cursor + definition->scriptOffset));
        object->lineTable = ((SHEN_BYTE *)(cursor + definition->lineTableOffset));
        object->participantCount = ((uint8_t)(definition->participantCount));
        object->locationCount = definition->locationCount;
        object->pointCount = definition->pointCount;
        object->kvPairCount = definition->kvPairCount;
        object->participants = ((SHEN_BYTE *)(cursor + definition->participantsOffset));
        object->locations = ((Vector3 *)(((SHEN_BYTE *)(cursor + definition->locationsOffset))));
        object->talkPoints = ((Vector3 *)(((SHEN_BYTE *)(cursor + definition->talkPointsOffset))));
        object->kvPairs = ((SHEN_BYTE *)(cursor + definition->kvPairsOffset));
        object->runtimeState = 0;
        object->u.runtimeFlagBytes[1] |= 0x20U;
        object->scriptSlot = ((uint16_t)(ResolveScenScriptSlot(object)));
        slotOffset = ((int16_t)(object->scriptSlot * sizeof(ScntScriptSlot)));
        ((ScntScriptSlot *)(((SHEN_BYTE *)(g_scntScriptSlots)) + slotOffset))->range = 9.0f;
        ++count;
        cursor += definition->size;
    
}
}
    g_scenarioFunctionWork->sequenceObjectCount = ((int32_t)(count));
    {
    int32_t *rangeValuesarrayIndex0 = g_scenarioFunctionWork->randomBranchValues;
    int32_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < (int32_t)(sizeof(g_scenarioFunctionWork->randomBranchValues) / sizeof(g_scenarioFunctionWork->randomBranchValues[0])); ++arrayIndex0) {
        int32_t *value = &rangeValuesarrayIndex0[arrayIndex0];
(*value) = 0;
    }
}
    g_scenarioFunctionWork->currentPadEntry = AllocateClearedPADCEntry();
    g_scenarioFunctionWork->active = 1;

}
}

void ResetScenRuntimeState() {
    uint32_t event[2];
    {
    ScntScriptSlot *rangeValuesarrayIndex1 = g_scntScriptSlots;
    int32_t arrayIndex1;
    for (arrayIndex1 = 0; arrayIndex1 < (int32_t)(sizeof(g_scntScriptSlots) / sizeof(g_scntScriptSlots[0])); ++arrayIndex1) {
        ScntScriptSlot *slot = &rangeValuesarrayIndex1[arrayIndex1];

        (*slot).selectedStateOffset = 0;
        (*slot).waitOffset = 0;
        (*slot).resumeOffset = 0;
        (*slot).reentryOffset = 0;
        (*slot).range = 9.0f;
    
    }
}
    memset(g_scenarioFunctionWork->objects, 0, sizeof(g_scenarioFunctionWork->objects));
    ClearScenarioFlags();
    g_scenInteractionInput.playerInputMode = 0;
    g_scenInteractionInput.focusedObjectActive = 0;
    g_scenInteractionInput.playerInputCode = 0;
    g_scenInteractionInput.vehicleConversationPending = 0;
    g_scenInteractionInput.focusedObjectName = 0;
    g_scenInteractionInput.reserved07 = 0;
    g_scenarioFunctionWork->activeObjectName = 0;
    g_scenarioFunctionWork->activeObject = nullptr;
    g_scenarioFunctionWork->u.flagBytes[3] &= 0x7fU;
    g_scenarioFunctionWork->u.flagBytes[2] &= 0xbfU;
    g_scenarioFunctionWork->u.flagBytes[2] &= 0xf7U;
    g_scenarioFunctionWork->u.flagBytes[2] &= 0xfbU;
    if (g_scenarioFunctionWork->activeObject) {
        ScenRuntimeObject *const active = g_scenarioFunctionWork->activeObject;
        g_scenarioFunctionWork->activeObject = nullptr;
        FinalizeScenRuntimeObject(active);
    }
    if (cpctIsCurrentOperand(g_scenarioFunctionWork->activeObjectName))
        cpctSetLastOperand(0);
    {
    ScenTimelineEntry *rangeValuesarrayIndex2 = g_scenDialogueTables.entries;
    int32_t arrayIndex2;
    for (arrayIndex2 = 0; arrayIndex2 < (int32_t)(sizeof(g_scenDialogueTables.entries) / sizeof(g_scenDialogueTables.entries[0])); ++arrayIndex2) {
        ScenTimelineEntry *entry = &rangeValuesarrayIndex2[arrayIndex2];

        const uint32_t ticks = g_scnfCueStartTicks - *((volatile uint32_t *)(kTimerCounterRegister));
        float time = ((float)(((int32_t)(ticks))));
        if (((int32_t)(ticks)) < 0)
            time += 4.2949673e+09f;
        (*entry).time = time / 12500000.0f;
        (*entry).payload = nullptr;
        (*entry).command = 0;
        (*entry).retained0c = 0;
    
    }
}

    while (SCNF_DequeueRelationEvent(event)) {
    }
    if (PADC_IsEntryCaptured(((const PadCaptureEntry *)(g_scenarioFunctionWork->currentPadEntry)))) {
        g_scenarioFunctionWork->u.flagBytes[3] &= 0xbfU;
        shenUpdateInputsInto(((PadCaptureEntry *)(g_scenarioFunctionWork->restorePadEntry)));
    }
    if (g_scenarioFunctionWork->u.flagBytes[3] & 0x20U)
        convEndConversationCamera();
    g_scenarioFunctionWork->u.flagBytes[3] &= 0xefU;
    g_scenarioFunctionWork->u.flagBytes[3] &= 0xf7U;
    g_scnfCueStartTicks = *((volatile uint32_t *)(kTimerCounterRegister));
}

void SCEN_SetConversationRequestsEnabled(int32_t enabled) {
    if (enabled)
        g_scenarioFunctionWork->u.flagBytes[2] &= 0xefU;
    else
        g_scenarioFunctionWork->u.flagBytes[2] |= 0x10U;
}

#endif
