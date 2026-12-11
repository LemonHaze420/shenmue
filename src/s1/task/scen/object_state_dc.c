#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include <stdlib.h>
#include <string.h>

ScenDialogueTables g_scenDialogueTables = SHEN_ZERO;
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
        if (((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->sequenceObjects)) + ((int16_t)(index * sizeof(ScenRuntimeObject)))))->name == name)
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

uint32_t ResolveScenCharacterIndex(uint32_t value, int32_t reverse) {
    uint32_t index;
#if SHENMUE_IS_S1
    struct ScenCharacterNameTable {
        uint32_t names[301];
    } table;
    table = *((const struct ScenCharacterNameTable *)(&kValidScenCharacterNames[0]));
    if (reverse) {
        if (value >= 301)
            return 0;
        return table.names[value];
    }
    for (index = 0; index < 301; ++index) {
        if (table.names[index] == value)
            return index;
    }
    return 0;
#else
    uint32_t names[301];
    memcpy(names, (&kValidScenCharacterNames[0]), sizeof(names));
    if (!reverse)
        return names[value];
    for (index = 0; index < 301; ++index) {
        if (names[index] == value)
            return index;
    }
    return 0;
#endif
}

#endif
