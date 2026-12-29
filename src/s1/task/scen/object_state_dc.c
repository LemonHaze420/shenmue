#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include <stdlib.h>
#include <string.h>

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
ScenDialogueTables g_scenDialogueTables;
#else
ScenDialogueTables g_scenDialogueTables = SHEN_ZERO;
#endif
uint32_t g_scenRuntimeObjectCursor = 0;
SHEN_ARRAY(ScenRuntimeObject *, 19, g_scenRuntimeObjectBuckets) = SHEN_ZERO;

SHEN_ARRAY(uint32_t, 17, g_scenRuntimeObjectTextScratch) = SHEN_ZERO;

int32_t HasScenRuntimeObjectValue(const ScenRuntimeObject *object, int32_t key) {
    int32_t index;
    for (index = 0; index < object->kvPairCount; ++index)
        if (((const ScenRuntimeKVPair *)(object->kvPairs))[index].key == key)
            return 1;
    return 0;
}

int32_t HasScenRuntimeObjectValueByName(uint32_t name, int32_t key) {
    return HasScenRuntimeObjectValue(FindScenRuntimeObject(name), key);
}

int32_t GetScenRuntimeObjectValue(const ScenRuntimeObject *object, int32_t key) {
    int32_t index;
    for (index = 0; index < object->kvPairCount; ++index)
        if (((const ScenRuntimeKVPair *)(object->kvPairs))[index].key == key)
            return ((const ScenRuntimeKVPair *)(object->kvPairs))[index].value;
    return -1;
}

int32_t GetScenRuntimeObjectValueByName(uint32_t name, int32_t key) {
    return GetScenRuntimeObjectValue(FindScenRuntimeObject(name), key);
}

uint32_t GetScenRuntimeObjectCharacterIds(uint32_t name) {
    uint32_t ids;
    ids = QueryScenRuntimeObject(name, 8, 0);
    return ids;
}

uint32_t GetActiveScenRuntimeObjectCharacterIds() {
    if (g_scenarioFunctionWork->activeObject && g_scenarioFunctionWork->activeObject->u.bits.bit25)
        return ((uint32_t)(g_scenDialogueTables.referencedCharacterIds));
    return 0;
}

uint32_t StoreScenRuntimeObjectText(uint32_t name) {
    const ScenRuntimeObject *const object = FindScenRuntimeObject(name);
    uint32_t *text = &g_scenRuntimeObjectTextScratch[0];
    if (!object) {
        *text = 0;
        return (uint32_t)text;
    }
    memcpy(text, object->participants, (int8_t)object->participantCount * 4);
    g_scenRuntimeObjectTextScratch[(int8_t)object->participantCount] = 0;
    return (uint32_t)&g_scenRuntimeObjectTextScratch[0];
}

#if SHENMUE_IS_S1
void Script_scenUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    ScenarioFunctionWork *work = g_scenarioFunctionWork;
    const uint32_t *p3 = (const uint32_t *)rawParams + 3;
    const uint32_t *p2 = (const uint32_t *)rawParams + 2;
    const uint32_t *p1 = (const uint32_t *)rawParams + 1;
    uint32_t event[2];
    switch (*(const uint32_t *)rawParams) {
    case 0:
        SCNT_InitWrapper_s1();
        break;
    case 1:
        CreateScenSequenceCharacters_s1();
        break;
    case 2:
        UpdateScenTaskTimer_s1();
        break;
    case 6:
        if (*p1 == 1)
            work->u.flagBytes[3] |= 1U;
        if (!*p1)
            g_scenarioFunctionWork->u.flagBytes[3] &= 0xfeU;
        break;
    case 7:
        RequestScenRuntimeObject(*p1, *p2);
        break;
    case 8:
        ResetScenScriptRuntimeState_s1();
        break;
    case 9:
        SetScenRuntimeObjectRange(*p1, *p2, *p3, ((const uint32_t *)rawParams)[4]);
        break;
    case 10:
        SetScenRuntimeObjectRadius(*p1, *(const float *)p2);
        break;
    case 11:
    case 13:
    case 15:
        SCEN_WriteAccumulatorWord(context, GetScenarioFlagOrStat(*(const uint32_t *)rawParams, *p1));
        break;
    case 12:
    case 14:
    case 16:
        SetScenarioFlagOrStat(*(const uint32_t *)rawParams, *p1, *p2);
        break;
    case 17:
        SCEN_WriteAccumulatorWord(context, QueryScenRuntimeObject(0, *p1, 0));
        break;
    case 18:
        SCEN_WriteAccumulatorWord(context, QueryScenRuntimeObject(*p1, *p2, 0));
        break;
    case 19:
        SCEN_WriteAccumulatorWord(context, QueryScenRuntimeObject(*p1, *p2, *p3));
        break;
    case 20:
        SCEN_WriteAccumulatorWord(context, SetScenRuntimeObjectUtilityState(*p1, *p2));
        break;
    case 21:
        SCEN_WriteAccumulatorWord(context, (work->u.flags & 0x00800000U) != 0);
        break;
    case 22:
        ResetScenRuntimeState_s1();
        break;
    case 23:
        while (SCNF_DequeueRelationEvent(event)) {
        }
        break;
    case 24:
        SCEN_WriteAccumulatorWord(context, StoreScenRuntimeObjectText(*p1));
        break;
    case 25:
        SCEN_WriteAccumulatorBoolean(context, 0);
        break;
    case 26:
        SCEN_WriteAccumulatorBoolean(context, SCNF_GetConversationCueFlag());
        break;
    case 27:
        SCEN_SetConversationRequestsEnabled(*p1);
        break;
    case 28:
        SCEN_WriteAccumulatorBoolean(context, SCNF_HasFocusedInteraction());
        break;
    case 29:
        g_scenFocusState = 0;
        break;
    case 30:
        g_scenInteractionMode = *p1;
        break;
    }
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    SCRIPT_ARGS_DECLARE(arguments, context, rawParams);
    uint32_t command;
    SCRIPT_ARGS_INIT(arguments, context, rawParams);
    command = SCRIPT_ARGS_WORD(arguments, 0);
    switch (command) {
    case 0:
        g_scenarioFunctionWork->active = 0;
        if (g_scenarioFunctionWork->activeObject && (g_scenarioFunctionWork->activeObject->u.runtimeFlagBytes[3] & 2U)) {
            SCNT_DisableSubtitles(g_scenarioFunctionWork->scenarioTask);
            g_scnfPausedCueTicks = *((volatile uint32_t *)(kTimerCounterRegister)) - g_scnfCueStartTicks;
            g_scenarioFunctionWork->pendingDeltaReset = 1;
        }
        return;
    case 1:
        CreateScenSequenceCharacters();
        return;
    case 2:
        g_scenarioFunctionWork->active = 1;
        if (g_scenarioFunctionWork->pendingDeltaReset) {
            g_scnfCueStartTicks = *((volatile uint32_t *)(kTimerCounterRegister)) - g_scnfPausedCueTicks;
            g_scenarioFunctionWork->pendingDeltaReset = 0;
        }
        return;
    case 6:
        if (SCRIPT_ARGS_WORD(arguments, 1) == 1)
            g_scenarioFunctionWork->u.flagBytes[3] |= 1U;
        if (!SCRIPT_ARGS_WORD(arguments, 1))
            g_scenarioFunctionWork->u.flagBytes[3] &= 0xfeU;
        return;
    case 7:
        RequestScenRuntimeObject(SCRIPT_ARGS_WORD(arguments, 1), ((int16_t)(SCRIPT_ARGS_WORD(arguments, 2))));
        return;
    case 8:
        ResetScenScriptRuntimeState();
        return;
    case 9:
        SetScenRuntimeObjectRange(SCRIPT_ARGS_WORD(arguments, 1), SCRIPT_ARGS_SIGNED(arguments, 2),
            SCRIPT_ARGS_SIGNED(arguments, 3), ((uint16_t)(SCRIPT_ARGS_WORD(arguments, 4))));
        return;
    case 10:
        SetScenRuntimeObjectRadius(SCRIPT_ARGS_WORD(arguments, 1), SCRIPT_ARGS_SCALAR(arguments, 2));
        return;
    case 11:
    case 13:
    case 15: {
        ScenExprValue expression = {0};
    expression.type = ((int8_t)((command - 11) / 2 + 2));
    expression.retained01 = 0;
    expression.value = ((int16_t)(SCRIPT_ARGS_WORD(arguments, 1)));
        SCEN_WriteAccumulatorWord(context, ResolveScenExprValue(&expression));
        return;
    }
    case 12:
    case 14:
    case 16: {
        ScenExprValue expression = {0};
    expression.type = ((int8_t)((command - 12) / 2 + 2));
    expression.retained01 = 0;
    expression.value = ((int16_t)(SCRIPT_ARGS_WORD(arguments, 1)));
        CommitScenExprValue(&expression, SCRIPT_ARGS_SIGNED(arguments, 2));
        return;
    }
    case 17:
        SCEN_WriteAccumulatorWord(context, QueryScenRuntimeObject(0, SCRIPT_ARGS_WORD(arguments, 1), 0));
        return;
    case 18:
        SCEN_WriteAccumulatorWord(context, QueryScenRuntimeObject(SCRIPT_ARGS_WORD(arguments, 1), SCRIPT_ARGS_WORD(arguments, 2), 0));
        return;
    case 19:
        SCEN_WriteAccumulatorWord(context, QueryScenRuntimeObject(SCRIPT_ARGS_WORD(arguments, 1), SCRIPT_ARGS_WORD(arguments, 2), SCRIPT_ARGS_SIGNED(arguments, 3)));
        return;
    case 20:
        SCEN_WriteAccumulatorWord(context, SetScenRuntimeObjectUtilityState(SCRIPT_ARGS_WORD(arguments, 1), SCRIPT_ARGS_SIGNED(arguments, 2)));
        return;
    case 21:
        SCEN_WriteAccumulatorWord(context, (g_scenarioFunctionWork->u.flagBytes[2] >> 7U) & 1U);
        return;
    case 22:
        ResetScenRuntimeState();
        return;
    case 23: {
        uint32_t event[2];
        while (SCNF_DequeueRelationEvent(event)) {
        }
        return;
    }
    case 24:
        SCEN_WriteAccumulatorWord(context, StoreScenRuntimeObjectText(SCRIPT_ARGS_WORD(arguments, 1)));
        return;
    case 25:
        SCEN_WriteAccumulatorBoolean(context, ((int8_t)(g_scenInteractionInput.playerInputMode)));
        return;
    case 26:
        SCEN_WriteAccumulatorBoolean(context, SCNF_GetConversationCueFlag());
        return;
    case 27:
        SCEN_SetConversationRequestsEnabled(SCRIPT_ARGS_SIGNED(arguments, 1));
        return;
    }
#endif
}
#endif

uint32_t QueryScenRuntimeObject(uint32_t name, uint32_t query, int32_t auxiliary) {
    const ScenRuntimeObject *object;
    if (name)
        object = FindScenRuntimeObject(name);
    else
        object = g_scenarioFunctionWork->activeObject;
    if (!object)
        return 0;
    switch (query) {
    case 0:
        return object->u.bits.bit25 ? ((const uint32_t *)(object->activeLineOrMarker))[2] : 0;
    case 1:
        if (object->u.bits.bit25)
            return 0;
        break;
    case 2:
        if (object->u.bits.bit25)
            return 0;
        break;
    case 3:
        return object->runtimeState == 5 ? ((int32_t)(((int8_t)(object->cachedState)))) : 0;
    case 4:
        return ((int32_t)(object->selectorValues[2]));
    case 5:
        return ((int32_t)(((int8_t)(object->cachedState))));
    case 6:
        return ((uintptr_t)(object->locations)) + ((uint32_t)(auxiliary)) * sizeof(Vector3);
    case 7:
        return GetScenRuntimeObjectValue(object, auxiliary);
    case 8:
        return object->u.bits.bit25 ? ((uint32_t)(g_scenDialogueTables.referencedCharacterIds)) : 0;
    case 9:
        return HasScenRuntimeObjectValue(object, auxiliary);
    }
    return 0;
}

uint32_t SetScenRuntimeObjectUtilityState(uint32_t name, int32_t mode) {
    ScenRuntimeObject *object;
    if (name)
        object = FindScenRuntimeObject(name);
    else
        object = g_scenarioFunctionWork->activeObject;
    if (object && !mode) {
        if (object->runtimeState == 5)
            object->runtimeState = 8;
        return 1;
    }
    return 0;
}

void SetScenRuntimeObjectRange(uint32_t name, int32_t mode, int32_t angle, uint16_t width) {
    ScenRuntimeObject *pSVar1;
    pSVar1 = (ScenRuntimeObject *)0x0;
    if (name != 0) {
        pSVar1 = FindScenRuntimeObject(name);
    }
    if ((pSVar1 != (ScenRuntimeObject *)0x0) &&
          (((pSVar1->interactionAngleMode = (int8_t)mode, mode == 1 || (mode == 2)) && (width < 0x8000))))
    {
        pSVar1->interactionAngleMinimum = ((int16_t)(angle)) - width;
        pSVar1->interactionAngleMaximum = ((int16_t)(angle)) + width;
    }
}

void SetScenRuntimeObjectRadius(uint32_t name, float radius) {
    const uint32_t index = ResolveScenCharacterIndex(name, SHENMUE_IS_S1 ? 0 : 1);
    const int16_t offset = ((int16_t)(index * sizeof(ScntScriptSlot)));
    ((ScntScriptSlot *)(((SHEN_BYTE *)((&(g_scntScriptSlots)[0]))) + offset))->range = radius * radius;
}

ScenRuntimeObject *AllocateScenRuntimeObject(uint32_t name) {
    ScenRuntimeObject *object;
    int16_t offset;
#if SHENMUE_IS_S1
    int32_t bucket;
#endif
#if SHENMUE_IS_S1
    object = nullptr;
    if (g_scenRuntimeObjectCursor < kScenObjectCapacity) {
        object = ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->objects)) + ((int16_t)(g_scenRuntimeObjectCursor++ * sizeof(ScenRuntimeObject)))));
        bucket = ((int32_t)(name)) % 19;
        object->hashNext = g_scenRuntimeObjectBuckets[bucket];
        g_scenRuntimeObjectBuckets[bucket] = object;
    }
    return object;
#else
    if (g_scenRuntimeObjectCursor >= kScenObjectCapacity)
        return nullptr;
    offset = ((int16_t)(g_scenRuntimeObjectCursor * sizeof(ScenRuntimeObject)));
    ++g_scenRuntimeObjectCursor;
    object = ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->objects)) + offset));
    {
        const uint32_t bucket = name % 19U;
        object->hashNext = g_scenRuntimeObjectBuckets[bucket];
        g_scenRuntimeObjectBuckets[bucket] = object;
        return object;
    }
#endif
}

ScenRuntimeObject *FindScenRuntimeObject(uint32_t name) {
#if SHENMUE_IS_S1
    ScenRuntimeObject *object;
    int32_t index;
    for (index = 0; index < g_scenarioFunctionWork->sequenceObjectCount; ++index) {
        if (name == ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->sequenceObjects)) + ((int16_t)(index * sizeof(ScenRuntimeObject)))))->name)
            return ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->sequenceObjects)) + ((int16_t)(index * sizeof(ScenRuntimeObject)))));
    }
    object = g_scenRuntimeObjectBuckets[((int32_t)(name)) % 19];
    if (object) {
        do {
            if (object->name == name)
                break;
            object = object->hashNext;
        } while (object);
    }
    return object;
}
#else
    ScenRuntimeObject *object;
    int32_t index;
#if SHENMUE_IS_S1
    int32_t bucket;
#endif
    for (index = 0; index < g_scenarioFunctionWork->sequenceObjectCount; ++index) {
        const int16_t offset = ((int16_t)(index * sizeof(ScenRuntimeObject)));
        ScenRuntimeObject *const object = ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->sequenceObjects)) + offset));
        if (object->name == name)
            return object;
    }
#if SHENMUE_IS_S1
    bucket = ((int32_t)(name)) % 19;
#else
    {
const uint32_t bucket = name % 19U;
#endif
    object = g_scenRuntimeObjectBuckets[bucket];
    while (object && object->name != name)
        object = object->hashNext;
    return object;

#if SHENMUE_IS_S1
#else
}
#endif
}
#endif

int32_t SCNF_DequeueRelationEvent(void *event) {
    return DequeueScenarioRelationData_int32_t(g_scenarioFunctionWork->scnfRelationHandle, event, 8);
}

uint32_t ResolveScenScriptSlot(const ScenRuntimeObject *object) {
#if SHENMUE_IS_S1
    uint32_t slot = 47;
    if (!(g_scenarioFunctionWork->u.flagBytes[2] & 0x40U)) {
        const char *cursor = strrchr(object->voicePath, '/');
        if (cursor) {
            ++cursor;
            if (*cursor == 'F') {
                do {
                    ++cursor;
                } while (*cursor && (*cursor < '0' || *cursor > '9'));
                slot = ((uint32_t)(atoi(cursor) % 1000));
            } else {
                slot = ResolveScenCharacterIndex(object->name, 0) & 0xffffU;
                if (slot == 0)
                    slot = 301;
            }
        }
    } else {
        slot = ResolveScenCharacterIndex(object->name, 0) & 0xffffU;
        if (slot == 0)
            slot = 301;
    }
    if ((slot & 0xffffU) > 300) {
        uint32_t index;
        for (index = 0; index < 24; ++index) {
            if (((uint32_t)(g_scnfDynamicSlotNames[index])) == object->name)
                return 301U + index;
        }
        g_scnfDynamicSlotCursor = ((int32_t)(((uint32_t)(g_scnfDynamicSlotCursor)) + 1U));
        if (g_scnfDynamicSlotCursor > 23)
            g_scnfDynamicSlotCursor = 0;
        g_scnfDynamicSlotNames[g_scnfDynamicSlotCursor] = ((int32_t)(object->name));
        slot = 301U + ((uint32_t)(g_scnfDynamicSlotCursor));
    }
#else
    uint32_t slot;
    if (!(g_scenarioFunctionWork->u.flagBytes[2] & 0x40U)) {
        const char *cursor = strchr(object->voicePath, '/');
        while (cursor) {
            ++cursor;
            if (!*cursor || (*cursor >= '0' && *cursor <= '9'))
                break;
        }
        slot = ((uint16_t)(atoi(cursor))) % 1000U;
    } else {
        slot = 0x180;
    }
    if (slot >= 0x180U) {
        uint32_t index;
        uint32_t next;
        for (index = 0; index < 32; ++index) {
            if (((uint32_t)(g_scnfDynamicSlotNames[index])) == slot)
                return 0x180U + index;
        }
        next = ((uint32_t)(g_scnfDynamicSlotCursor)) + 1U;
        g_scnfDynamicSlotCursor = next >= 32 ? 0 : ((int32_t)(next));
        g_scnfDynamicSlotNames[g_scnfDynamicSlotCursor] = ((int32_t)(slot));
        slot = 0x180U + ((uint32_t)(g_scnfDynamicSlotCursor));
    }
#endif
    return slot;
}

int32_t SCNF_GetConversationCueFlag() {
    const ScenRuntimeObject *const object = g_scenarioFunctionWork->activeObject;
    return object && (SHENMUE_IS_S1 ? object->u.bits.bit9 : object->u.bits.bit8) ? 1 : 0;
}

#if SHENMUE_IS_S1
int16_t SCNF_GetDebugTalkStatus() {
    return g_debug_talk_status;
}
#endif

#if SHENMUE_IS_S1
void SCNF_SetDebugTalkStatus(int16_t value) {
    g_debug_talk_status = value;
}
#endif

#endif
