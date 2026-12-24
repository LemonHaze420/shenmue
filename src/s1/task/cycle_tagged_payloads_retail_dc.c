#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include "s1/task/mobj_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"

#if !MATCHING
uint32_t SCEN_PromoteCharacterIndexNode(Task *scenarioTask, Character *character);
#endif

int32_t GetTaggedPayloadBoneId(uint32_t mode) {
    switch (mode) {
    case 0:
        mode = 12;
        break;
    case 1:
        mode = 18;
        break;
    case 2:
        mode = 12;
        break;
    case 3:
        mode = 18;
        break;
    case 4:
        mode = 5;
        break;
    case 5:
        mode = 9;
        break;
    case 6:
        mode = 15;
        break;
    case 7:
        mode = 7;
        break;
    case 8:
        mode = 13;
        break;
    case 9:
        mode = 2;
        break;
    case 10:
        break;
    case 11:
        break;
    default:
        mode = 0;
        break;
    }
    return ((int32_t)(mode));
}

bool MOBJ_AllocateTaskMemory() {
    g_pMOBJ_HeapHead = ((TaggedPayload *)(HLib_AllocHeapMemBlock(0x1180, SHEN_NAME_VALUE(TASK_MOBJ))));
    if (g_pMOBJ_HeapHead) {
        HLib_KeepMemBlockOnReset(g_pMOBJ_HeapHead);
        return true;
    }
    return false;
}

void MOBJ_FreeTaskMemory() {
    HLib_FreeTaskDataDefault(((TaskData *)(g_pMOBJ_HeapHead)));
}

void MOBJ_TaskMemoryNullsub() {
}

int32_t GetTaggedPayloadHandFlagsForChara(uint32_t identifier) {
    int32_t flags = 0;
    TaggedPayload *payload = g_CM_obj_list;
    if (!payload)
        return -1;
    for (; payload; payload = payload->drawNext) {
        const uint32_t id = SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask,
                                                            payload->owner->obj);
        const int32_t bone = GetTaggedPayloadBoneId(payload->mode);
        if (id == identifier) {
            switch (bone) {
            case 12:
                flags |= 1;
                break;
            case 18:
                flags |= 2;
                break;
            }
        }
    }
    if (GetCycleFlagForSpecificChara(identifier))
        flags |= 1;
    return flags;
}

void ReleaseTaggedPayloads(MobjCycle *cycle) {
    TaggedPayload *payload = cycle->taggedPayloadList;
    while (payload) {
        TaggedPayload *const next = payload->next;
        if (payload) {
            payload->next = g_CycleManager_Current;
            g_CycleManager_Current = payload;
        }
        payload = next;
    }
    cycle->taggedPayloadList = nullptr;
}

void SetTaggedPayloadsSuspended(uint32_t identifier, int32_t suspended) {
    TaggedPayload *payload;
    MobjCycle *const cycle = FindConfiguredCycle(identifier);
    if (!cycle)
        return;
    for (payload = cycle->taggedPayloadList; payload; payload = payload->next) {
        if (payload->mode == 0 || payload->mode == 1 || payload->mode == 2 || payload->mode == 3) {
            if (suspended && !payload->retainAfterFade) {
                payload->retainAfterFade = 1;
                payload->fadeState = 3;
                payload->fadeFrame = 30;
            } else if (!suspended && payload->retainAfterFade) {
                payload->retainAfterFade = 0;
                payload->fadeState = 2;
                payload->fadeFrame = 0;
            }
        }
    }
}

#endif
