#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"

int32_t CHAR_BeginIterator(CharacterIterator *iterator, uint32_t flags) {
    int32_t bucket;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    for (bucket = 0; bucket < 13; ++bucket) {
        CharacterBucketNode *node;
        for (node = ((CharacterBucketNode *)(control->characterBuckets[bucket])); node; node = node->next) {
            if ((flags & 1U) || CHAR_IsActive(node->character)) {
                iterator->flags = flags;
                iterator->bucketIndex = bucket;
                iterator->node = node;
                iterator->current = node->character;
                return 1;
            }
        }
    }
    iterator->node = nullptr;
    iterator->current = nullptr;
    return 0;
}

int32_t CHAR_NextIterator(CharacterIterator *iterator) {
    CharacterBucketNode *node;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (!iterator->node)
        return 0;
    node = iterator->node->next;
    for (;;) {
        while (!node) {
            ++iterator->bucketIndex;
            if (iterator->bucketIndex > 12) {
                iterator->node = nullptr;
                iterator->current = nullptr;
                return 0;
            }
            node = ((CharacterBucketNode *)(control->characterBuckets[iterator->bucketIndex]));
        }
        if ((iterator->flags & 1U) || CHAR_IsActive(node->character)) {
            iterator->node = node;
            iterator->current = node->character;
            return 1;
        }
        node = node->next;
    }
}

int32_t ForEachCewpEntityApplyCallback(int32_t parameter, int32_t (*callback)(Character *, int32_t), uint32_t flags) {
    int32_t bucket;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    for (bucket = 0; bucket < 13; ++bucket) {
        CharacterBucketNode *node;
        for (node = ((CharacterBucketNode *)(control->characterBuckets[bucket])); node; node = node->next) {
            if (((flags & 1U) || CHAR_IsActive(node->character)) && !callback(node->character, parameter))
                return 0;
        }
    }
    return 1;
}

void CHAR_SetEventGroup(Character *character, uint32_t group) {
    if (character)
        character->eventGroup = group;
}

#endif
