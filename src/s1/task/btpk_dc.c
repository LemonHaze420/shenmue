#include "shenmue_dc.h"
#include "s1/task/btpk_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/model_loader_dc.h"
#include "s1/task/pack_retail_dc.h"
#else
#include "s1/render_array.h"
#endif
#include "s1/task/char_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/vfma_base_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/vf_setup_dc.h"
#endif

#include <stdio.h>
#include <string.h>

TaskData *g_battle70Index = nullptr;
PackOwner *g_battle70Afs = nullptr;

static Character *g_btpkCharacters[16] = SHEN_ZERO;
static void *g_btpkModels[16] = SHEN_ZERO;
static BTPKTaskData *g_btpkRetainedData = nullptr;
static Task *g_btpkRetainedTask = nullptr;

#if SHENMUE_IS_DC && SHENMUE_IS_S1
Task *EnqueueBTPK(VFMAData *game) {
    int16_t index;
    int32_t nameIndex;
    Task *task;
    BTPKTaskData *data;
    PKMLSlot *slot;
    if (!g_battle70Index)
        return nullptr;
    if (game->battleType != 1 && game->battleType != 5)
        return nullptr;
    task = HLib_EnqueueTaskWithParameter(BTPK_Callback, 9, 2, sizeof(BTPKTaskData));
    data = ((BTPKTaskData *)(HLib_GetTaskDataForTask(task)));
    data->game = game;
    data->flags = 0;
    data->humans = nullptr;
    data->battle70Index = 0;
    data->modelIndex = 0;
    data->slotIndex = 0;
    data->state = BTPKS_Inactive;
    game->packData = data;
    for (index = 0; index < 16; ++index)
        g_btpkCharacters[index] = nullptr;
    g_btpkRetainedTask = nullptr;
    g_btpkRetainedData = nullptr;
    data->battle70Count = ((uint8_t)(*((uint32_t *)(g_battle70Index))));
    data->packModels = ((PKMLData *)(HLib_AllocHeapMemBlock(sizeof(PKMLData), ((int32_t)(SHEN_NAME4('P', 'K', 'M', 'L'))))));
    for (index = 0; index < 12; ++index) {
        slot = &data->packModels->slots[index];
        slot->characterModel = nullptr;
        slot->model = nullptr;
        slot->humans = nullptr;
        slot->state = PKMLS_Empty;
        slot->battle70Index = -1;
        for (nameIndex = 0; nameIndex < 8; ++nameIndex)
            slot->objectName[nameIndex] = 0;
    }
    return task;
}
#else
Task *EnqueueBTPK(VFMAData *game) {
    size_t slotIndex;
    PKMLSlot *slot;
    uint32_t count;
    TaskData *const index = g_battle70Index;
    if (!index || ((game->battleType - 1U) & 0xfbU) != 0)
        return nullptr;
    Task *task = HLib_EnqueueTaskWithoutParameter(BTPK_Callback, 9, 2);
    BTPKTaskData *data = nullptr;
    if (task) {
        if (!task->task_data_ptr) {
            data = ((BTPKTaskData *)(HLib_AllocHeapMemBlock(sizeof(BTPKTaskData), ((int32_t)(SHEN_NAME4('T', 'A', 'S', 'K'))))));
            if (data)
                HLib_EnableTokenCheck(data);
            task->task_data_ptr = ((TaskData *)(data));
        }
        if (!data) {
            task->initCallbackFnPtr = nullptr;
            task->mainTaskCallbackFnPtr = std::bit_cast<TaskCallback>(&HLib_DestroyCurrentTask);
            task->autoInitTaskCallbackFnPtr = nullptr;
            task = nullptr;
        }
    }
    data->game = game;
    data->flags = 0;
    data->humans = nullptr;
    data->battle70Index = 0;
    data->modelIndex = 0;
    data->slotIndex = 0;
    data->state = BTPKS_Inactive;
    game->packData = data;
    memset(g_btpkCharacters, 0, sizeof(g_btpkCharacters));
    g_btpkRetainedTask = nullptr;
    g_btpkRetainedData = nullptr;
    count = 0;
    memcpy(&count, index, sizeof(count));
    data->battle70Count = ((uint8_t)(count));
    data->packModels = ((PKMLData *)(HLib_AllocHeapMemBlock(sizeof(PKMLData), ((int32_t)(SHEN_NAME4('P', 'K', 'M', 'L'))))));
    for (slotIndex = 0; slotIndex < sizeof(data->packModels->slots) / sizeof((data->packModels->slots)[0]); ++slotIndex) {
        slot = &(data->packModels->slots)[slotIndex];
        slot->characterModel = nullptr;
        slot->model = nullptr;
        slot->humans = nullptr;
        slot->state = PKMLS_Empty;
        slot->battle70Index = 0xffU;
        slot->objectName[0] = 0;
    }
    return task;
}

#endif

void vfFreeBattlePack(VFMAData *game) {
    VFFightStage *stage;
    int8_t index;
    Task *const task = game->packTask;
    BTPKTaskData *const battlePack = game->packData;
    if (!task || !battlePack)
        return;
    stage = g_pFightStage;
    for (index = 0; index < ((int8_t)(stage->maxEnemies)); ++index) {
        VFEnemySlot *const slot = &stage->enemySlots[index];
        if (slot->character && slot->model) {
            g_btpkCharacters[index] = slot->character;
            g_btpkModels[index] = slot->model;
        }
    }
    g_btpkRetainedData = battlePack;
    g_btpkRetainedTask = task;
    game->packTask = nullptr;
    game->packData = nullptr;
    if (g_battle70Index) {
        HLib_FreeTaskDataDefault(g_battle70Index);
        g_battle70Index = nullptr;
    }
}

void FREE_70MB() {
    int16_t slotIndex;
    int32_t index;
    PKMLSlot *slot;
    if (!g_btpkRetainedData)
        return;
    if (!g_btpkRetainedTask)
        return;
    for (slotIndex = 0; slotIndex < 12; ++slotIndex) {
        slot = &g_btpkRetainedData->packModels->slots[slotIndex];
        if (slot->humans)
            PACK_LoadFile(slot->humans);
#if SHENMUE_IS_DC && SHENMUE_IS_S1
        PAKF_ReleaseModelInstance(slot->model);
#else
        hmdlFreeAssignedModel(slot->model);
#endif
        slot->model = nullptr;
        slot->battle70Index = -1;
    }
    PACK_FreeOwnerADFSData(g_battle70Afs);
    g_battle70Afs = nullptr;
    HLib_FreeTaskDataDefault(((TaskData *)(g_btpkRetainedData->packModels)));
    g_btpkRetainedData->packModels = nullptr;
    HLib_DestroyTask(g_btpkRetainedTask);
    for (index = 0; index < 16; ++index) {
        if (g_btpkCharacters[index] && g_btpkModels[index])
            g_btpkCharacters[index]->model = g_btpkModels[index];
    }
    g_btpkRetainedTask = nullptr;
    g_btpkRetainedData = nullptr;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1

void vfRequestBattlePackActivation(VFMAData *game) {
    BTPKTaskData *const pack = game->packData;
    if (pack)
        pack->flags |= BTPKF_ActivateRequested;
}

void BTPK_Callback(TaskData *taskData) {
    BTPKTaskData *battlePack = ((BTPKTaskData *)(taskData));
    char objectName[8];
    volatile int32_t value = 1;
    if (battlePack->state != BTPKS_Inactive) {
        int32_t slotIndex;
        PKMLSlot *cursor;
        for (slotIndex = 0, cursor = battlePack->packModels->slots; slotIndex < 12; ++slotIndex, ++cursor) {
            PKMLSlot *slot = cursor;
            if (slot->state == PKMLS_PendingFree) {
                int32_t nameIndex;
                PACK_LoadFile(slot->humans);
                slot->humans = nullptr;
                slot->characterModel = nullptr;
                PAKF_ReleaseModelInstance(slot->model);
                slot->model = nullptr;
                for (nameIndex = 0; nameIndex < 8; ++nameIndex)
                    slot->objectName[nameIndex] = 0;
                slot->state = PKMLS_Empty;
                slot->battle70Index = -1;
            }
        }
    }
    switch (battlePack->state) {
    case BTPKS_WaitForFreeSlot: {
        int32_t index;
        for (index = 0; index < 12; ++index) {
            if (((PKMLSlot *)(battlePack->packModels))[index].state == PKMLS_Empty) {
                battlePack->state = BTPKS_WaitForPackLoad;
                battlePack->slotIndex = index;
                break;
            }
            battlePack->slotIndex = 0;
        }
        break;
    }
    case BTPKS_WaitForPackLoad:
        if (battlePack->flags & BTPKF_CancelRequested) {
            battlePack->state = BTPKS_CancelLoad;
            value = PACK_CancelLoadingRead();
            goto cancel;
        }
        if (!(battlePack->flags & BTPKF_LoadIssued)) {
            uint8_t index = battlePack->battle70Index;
            int32_t first = index * 2;
            value = first;
            battlePack->humans = PACK_LoadHumanByIndex(g_battle70Afs, value, first + 1);
            battlePack->flags |= BTPKF_LoadIssued;
            return;
        }
        if (!PACK_IsValidSlot(battlePack->humans))
            return;
        battlePack->flags &= ~BTPKF_LoadIssued;
        battlePack->state = BTPKS_CommitLoadedPack;
    case BTPKS_CommitLoadedPack: {
        const char *names = ((const char *)(g_battle70Index)) + battlePack->battle70Index * 4 + 4;
        PackModel *characterModel;
        sprintf(objectName, "%c%c%c_%c", names[0], names[1], names[2], names[3]);
        characterModel = PACK_FindCharacterModel(battlePack->humans, objectName);
        ((PKMLSlot *)(battlePack->packModels))[battlePack->slotIndex].characterModel = characterModel;
        ((PKMLSlot *)(battlePack->packModels))[battlePack->slotIndex].model = PAKF_CloneModel(characterModel);
        ((PKMLSlot *)(battlePack->packModels))[battlePack->slotIndex].humans = battlePack->humans;
        ((PKMLSlot *)(battlePack->packModels))[battlePack->slotIndex].state = PKMLS_Loaded;
        ((PKMLSlot *)(battlePack->packModels))[battlePack->slotIndex].battle70Index = battlePack->battle70Index;
        sprintf(((PKMLSlot *)(battlePack->packModels))[battlePack->slotIndex].objectName, "%s", objectName);
        battlePack->flags = 0;
        if (++battlePack->battle70Index >= battlePack->battle70Count) {
            battlePack->battle70Index = battlePack->battle70Count;
            battlePack->state = BTPKS_Inactive;
        } else {
            battlePack->state = BTPKS_WaitForFreeSlot;
        }
        return;
    }
    case BTPKS_CancelLoad:
    cancel:
        if (!value) {
            if (PACK_IsValidSlot(battlePack->humans)) {
                PACK_LoadFile(battlePack->humans);
                battlePack->flags &= ~(BTPKF_LoadIssued | BTPKF_CancelRequested);
                battlePack->state = BTPKS_WaitForFreeSlot;
            }
        } else {
            battlePack->flags &= ~(BTPKF_LoadIssued | BTPKF_CancelRequested);
            battlePack->state = BTPKS_WaitForFreeSlot;
        }
        return;
    default:
        if (battlePack->flags & BTPKF_ActivateRequested) {
            battlePack->flags &= ~BTPKF_ActivateRequested;
            battlePack->state = BTPKS_WaitForFreeSlot;
        }
        break;
    }
    battlePack->flags = 0;
}
#else
void BTPK_Callback(TaskData *taskData) {
    BTPKTaskData *const battlePack = ((BTPKTaskData *)(taskData));
    if (battlePack->state != BTPKS_Inactive) {
        size_t slotIndex;
        PKMLSlot *slot;
        for (slotIndex = 0; slotIndex < sizeof(battlePack->packModels->slots) / sizeof((battlePack->packModels->slots)[0]); ++slotIndex) {
            slot = &(battlePack->packModels->slots)[slotIndex];
            if (slot->state != PKMLS_PendingFree)
                continue;
            PACK_LoadFile(slot->humans);
            slot->humans = nullptr;
            slot->characterModel = nullptr;
            hmdlFreeAssignedModel(slot->model);
            slot->model = nullptr;
            slot->objectName[0] = 0;
            slot->state = PKMLS_Empty;
            slot->battle70Index = -1;
        }
    }
    switch (battlePack->state) {
    case BTPKS_WaitForFreeSlot: {
        uint8_t index = 0;
        while (battlePack->packModels->slots[index].state != PKMLS_Empty) {
            ++index;
            battlePack->slotIndex = 0;
            if (index >= 12) {
                battlePack->flags = 0;
                return;
            }
        }
        battlePack->state = BTPKS_WaitForPackLoad;
        battlePack->slotIndex = index;
        battlePack->flags = 0;
        return;
    }
    case BTPKS_WaitForPackLoad: {
        const uint8_t flags = battlePack->flags;
        if ((flags & BTPKF_CancelRequested) != 0) {
            battlePack->state = BTPKS_CancelLoad;
            if (!
                PACK_MarkFree()
            ) {
                if (!PACK_IsValidSlot(battlePack->humans))
                    return;
                PACK_LoadFile(battlePack->humans);
            }
            battlePack->flags &= ~(BTPKF_LoadIssued | BTPKF_CancelRequested);
            battlePack->state = BTPKS_WaitForFreeSlot;
            return;
        }
        if ((flags & BTPKF_LoadIssued) == 0) {
            PackSlot *const humans = PACK_LoadHumanByIndex(g_battle70Afs, 2U * battlePack->battle70Index, 2U * battlePack->battle70Index + 1U);
            battlePack->flags |= BTPKF_LoadIssued;
            battlePack->humans = humans;
            return;
        }
        if (!PACK_IsValidSlot(battlePack->humans))
            return;
        battlePack->state = BTPKS_CommitLoadedPack;
        battlePack->flags = flags & ~BTPKF_LoadIssued;
        SHEN_ATTR(fallthrough);
    }
    case BTPKS_CommitLoadedPack: {
        PackModel *characterModel;
        PKMLSlot *slot;
        int32_t count;
        const char *const names = ((const char *)(g_battle70Index)) + 4 + 4 * battlePack->battle70Index;
        char objectName[8] = SHEN_ZERO;
        snprintf(objectName, sizeof(objectName), "%c%c%c_%c", names[0], names[1], names[2], names[3]);
        slot = &(battlePack->packModels->slots[battlePack->slotIndex]);
        characterModel = PACK_FindCharacterModel(battlePack->humans, objectName);
        slot->characterModel = characterModel;
        slot->model = InitChara(characterModel->model, characterModel->model);
        slot->humans = battlePack->humans;
        slot->state = PKMLS_Loaded;
        slot->battle70Index = battlePack->battle70Index;
        snprintf(slot->objectName, sizeof(slot->objectName), "%s", objectName);
        count = battlePack->battle70Count;
        ++battlePack->battle70Index;
        battlePack->flags = 0;
        if (battlePack->battle70Index >= count) {
            battlePack->battle70Index = count;
            battlePack->state = BTPKS_Inactive;
            return;
        }
        battlePack->state = BTPKS_WaitForFreeSlot;
        return;
    }
    case BTPKS_CancelLoad:
        battlePack->flags &= ~(BTPKF_LoadIssued | BTPKF_CancelRequested);
        battlePack->state = BTPKS_WaitForFreeSlot;
        return;
    default: {
        const uint8_t flags = battlePack->flags;
        if ((flags & BTPKF_ActivateRequested) != 0)
            battlePack->state = BTPKS_WaitForFreeSlot;
        battlePack->flags = 0;
        return;
    }
    }
}
#endif
