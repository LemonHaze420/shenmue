#include "shenmue_dc.h"
#include "s1/task/hplg_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#include "s1/task/disp_retail_dc.h"
#include "s1/task/save_retail_dc.h"
#include <string.h>

Task *g_hotPlugTask = nullptr;
uint32_t g_currentSaveProgress = 0;

BookkeepingListenerNode *HPLG_RegisterBookkeepingListener(BookkeepingRefreshListener listener) {
    BookkeepingListenerNode *node;
    Task *const task = g_hotPlugTask;
    HotPlugTaskData *data;
    if (!listener || !task)
        return nullptr;
    data = ((HotPlugTaskData *)(HLib_GetTaskDataForTask(task)));
    if (!data)
        return nullptr;
    node = data->listeners;
    while (node->callback)
        ++node;
    node->previous = data->listenerHead;
    node->next = nullptr;
    node->callback = listener;
    if (data->listenerHead)
        data->listenerHead->next = node;
    data->listenerHead = node;
    listener(((const SHEN_BYTE *)(&data->cache)));
    return node;
}

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
char HPLG_GetStoredVideoMode(void) {
    char mode = 'E';
    if (g_hotPlugTask) {
        const HotPlugTaskData *data = (const HotPlugTaskData *)HLib_GetTaskDataForTask(g_hotPlugTask);
        if (data) {

            switch (data->storedStats.retained09[0]) {
            case 'N':
            case 'P':
            case 'V':
            case 'X':
                mode = data->storedStats.retained09[0];
                break;
            default:
                return mode;
            }
        }
    }
    return mode;
}
#endif

void HPLG_UnregisterBookkeepingListener(BookkeepingListenerNode *node) {
    Task *task;
    HotPlugTaskData *data;
    if (!node || !(task = g_hotPlugTask))
        return;
    data = ((HotPlugTaskData *)(HLib_GetTaskDataForTask(task)));
    if (!data)
        return;
    if (node->previous)
        node->previous->next = node->next;
    if (node->next)
        node->next->previous = node->previous;
    else
        data->listenerHead = node->previous;
    node->callback = nullptr;
}

void HPLG_NotifyBookkeepingListeners(HotPlugTaskData *data) {
    BookkeepingListenerNode *node;
    for (node = data->listenerHead; node; node = node->previous)
        node->callback(((const SHEN_BYTE *)(&data->cache)));
}

void HPLG_RefreshBookkeepingCache(HotPlugTaskData *data) {
    memset(&data->cache, 0, offsetof(BookkeepingDisplayPrefix, storageConnected));
    data->cache.progress = 0;
    g_currentSaveProgress = 0;
    while (g_backupStorageStatus == -2) {
    }
    if (g_backupStorageStatus == 0 && !SAVE_ReadBookkeeping(data, 3, 1)) {
        while (g_backupStorageStatus == -2) {
        }
        if (g_backupStorageStatus == 0 && SAVE_IsBookkeepingValid(&data->storedStats)) {
            g_currentSaveProgress = data->storedStats.progress;
            data->cache.progress = g_currentSaveProgress;
            if (!DISP_AreSettingsCaptured())
                g_playerStats.settingsFlags = data->storedStats.settingsFlags;
        }
    }
    HPLG_NotifyBookkeepingListeners(data);
}

void HPLG_UpdateStorageConnection(TaskData *taskData) {
    HotPlugTaskData *const data = ((HotPlugTaskData *)(taskData));
    if (!data->cache.storageConnected && SAVE_GetStorageStatus() != -1) {
        data->cache.storageConnected = 1;
        HPLG_RefreshBookkeepingCache(data);
        return;
    }
    if (data->cache.storageConnected && SAVE_GetStorageStatus() == -1) {
        data->cache.storageConnected = 0;
        HPLG_RefreshBookkeepingCache(data);
    }
}

void bupHotPlugTaskStart() {
    g_hotPlugTask = HLib_EnqueueTaskWithParameter(HPLG_UpdateStorageConnection, 2, 2, sizeof(HotPlugTaskData));
    if (g_hotPlugTask) {
        HotPlugTaskData *const data = ((HotPlugTaskData *)(HLib_GetTaskDataForTask(g_hotPlugTask)));
        if (!data) {
            HLib_DestroyTask(g_hotPlugTask);
            g_hotPlugTask = nullptr;
            return;
        }
        memset(data, 0, sizeof(*data));
        data->cache.storageConnected = g_backupStorageStatus != -1;
        HPLG_RefreshBookkeepingCache(data);
    }
}

#if SHENMUE_IS_S1
void BUP_NoOp_0() {
}
#endif

#endif
