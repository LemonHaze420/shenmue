#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"

static const int16_t kCharacterTaskQueues[4] = {5, 6, 7, 8};

Character *CHAR_AddMapCharacter(int32_t priority) {
    CharacterBucketNode *node;
    Task *task;
    uint32_t bucket;
#if SHENMUE_IS_S1
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
#endif

#if SHENMUE_IS_S1
    Character *const character = HLTaskFunc_CharacterHandler_Enqueue(kCharacterTaskQueues[priority], &task);
#else
    Character *const character = CHAR_EnqueueCharacterTask(kCharacterTaskQueues[priority], &task);
#endif
    if (!character)
        return nullptr;
    bucket = ((uintptr_t)(character)) % 13U;
    node = ((CharacterBucketNode *)(HLib_AllocHeapMemBlock(sizeof(CharacterBucketNode), SHEN_NAME_VALUE(CHARACTER_BUCKET_NODE))));
#if SHENMUE_IS_DEMO
    {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
#endif
    node->next = ((CharacterBucketNode *)(control->characterBuckets[bucket]));
#if SHENMUE_IS_S1
    control->characterBuckets[bucket] = node;
#else
    {
MapControlData *const owner = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    owner->characterBuckets[bucket] = node;
#endif
    node->task = task;
    node->character = character;
    return character;

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_DEMO
}
#endif
}

#endif
