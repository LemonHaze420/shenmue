#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_HPLG_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_HPLG_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include "s1/task/save_retail_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct BookkeepingDisplaySlot {
    SaveSlotDateTime systemTime;
    SaveSlotDateTime gameTime;
    uint16_t savePresent;
    uint16_t actNumber;
    uint16_t scenarioStep;
    uint16_t scene;
    uint32_t area;
    uint32_t entry;
    uint32_t checksum;
    uint8_t saveState;
    SHEN_BYTE retained25[0x1b];
};

struct BookkeepingDisplayPrefix {
    BookkeepingDisplaySlot slots[4];
    SHEN_BYTE retained100[0x40];
    int32_t storageConnected;
    uint32_t progress;
};

typedef void (*BookkeepingRefreshListener)(const SHEN_BYTE *cache);
struct BookkeepingListenerNode {
    BookkeepingListenerNode *previous;
    BookkeepingListenerNode *next;
    BookkeepingRefreshListener callback;
};

struct HotPlugTaskData {
    SHEN_BYTE retained000[0x80];
    BookkeepingStoredStats storedStats;
    BookkeepingDisplayPrefix cache;
    BookkeepingListenerNode listeners[16];
    BookkeepingListenerNode *listenerHead;
};














extern Task *g_hotPlugTask;
extern uint32_t g_currentSaveProgress;
BookkeepingListenerNode *HPLG_RegisterBookkeepingListener(BookkeepingRefreshListener listener);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
char HPLG_GetStoredVideoMode(void);
#endif
void HPLG_UnregisterBookkeepingListener(BookkeepingListenerNode *node);
void HPLG_NotifyBookkeepingListeners(HotPlugTaskData *data);
void HPLG_RefreshBookkeepingCache(HotPlugTaskData *data);
void HPLG_UpdateStorageConnection(TaskData *data);
void bupHotPlugTaskStart();

#endif

#endif
