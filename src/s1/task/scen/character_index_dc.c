#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"

Character *CHID_Find(Task *scenarioTask, uint32_t id) {
    TaskData *pHVar1;
    HLibBinaryTreeNode *pHVar2;
    pHVar1 = HLib_GetTaskDataForTask((Task *)scenarioTask);
    pHVar2 = HLib_FindTreeNode((HLibBinaryTreeNode *)pHVar1->alignment,id);
    if (pHVar2 == (HLibBinaryTreeNode *)0x0) {
        return (Character *)0x0;
    }
    return (Character *)pHVar2[1].lessChild;
}

void CHID_Init(Task *task, uint32_t id, Character *character) {
    uint32_t bucket;
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(task)));
    CharacterIdLookupNode *const node = ((CharacterIdLookupNode *)(HLib_AllocHeapMemBlock(sizeof(CharacterIdLookupNode), SHEN_NAME_VALUE(CHARACTER_ID_NODE))));
    node->id = id;
    node->character = character;
    HLib_InsertTreeNode(((HLibBinaryTreeNode **)(&work->characterIdRoot)), ((HLibBinaryTreeNode *)(node)));
    bucket = ((uintptr_t)(character)) % 13U;
    node->bucketNext = work->characterBuckets[bucket];
    work->characterBuckets[bucket] = node;
}

void SCEN_UnlinkCharacterIndexNode(Task *scenarioTask, Character *character) {
    CharacterIdLookupNode *node;
    size_t bucket;
    CharacterIdLookupNode **link;
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenarioTask)));
    bucket = ((uintptr_t)(character)) % 13U;
    link = &work->characterBuckets[bucket];
    while (*link && (*link)->character != character)
        link = &(*link)->bucketNext;
    if (!*link)
        return;
    node = *link;
    *link = node->bucketNext;
    HLib_RemoveTreeNode(((HLibBinaryTreeNode **)(&work->characterIdRoot)), ((HLibBinaryTreeNode *)(node)));
    HLib_FreeTaskDataDefault(((TaskData *)(node)));
}

#if SHENMUE_IS_S1

int32_t SCEN_PromoteCharacterIndexNode(Task *scenarioTask, Character *character) {
    CharacterIdLookupNode *node;
    size_t bucket;
    CharacterIdLookupNode **link;
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenarioTask)));
    bucket = ((uintptr_t)(character)) % 13U;
    link = &work->characterBuckets[bucket];
    while (*link) {
        if ((*link)->character == character) {
            node = *link;
            *link = node->bucketNext;
            node->bucketNext = work->characterBuckets[bucket];
            work->characterBuckets[bucket] = node;
            return ((int32_t)(node->id));
        }
        link = &(*link)->bucketNext;
    }
    return 0;
}

#endif

#endif
