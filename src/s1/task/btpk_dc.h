#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_BTPK_HPP)
#define SHENMUE_S1_TASK_BTPK_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

enum PKMLSlotState SHEN_ENUM_BASE(uint8_t) { PKMLS_Empty = 0, PKMLS_Loaded = 1, PKMLS_Used = 2, PKMLS_PendingFree = 3 };

enum BTPKState SHEN_ENUM_BASE(uint8_t) {
    BTPKS_WaitForFreeSlot = 0,
    BTPKS_WaitForPackLoad = 1,
    BTPKS_CommitLoadedPack = 2,
    BTPKS_CancelLoad = 3,
    BTPKS_Inactive = 4
};

enum BTPKFlags SHEN_ENUM_BASE(uint8_t) { BTPKF_LoadIssued = 1, BTPKF_CancelRequested = 2, BTPKF_ActivateRequested = 4 };

#pragma pack(push, 1)
struct PKMLSlot {
    void *characterModel;
    void *model;
    PackSlot *humans;
    char objectName[8];
    uint8_t state;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    int8_t battle70Index;
    SHEN_BYTE reserved16[2];
#else
    uint8_t battle70Index;
    SHEN_BYTE reserved22[6];
#endif
};

struct PKMLData {
    PKMLSlot slots[12];
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
    SHEN_BYTE reserved1e0[0x40];
#endif
};

struct BTPKTaskData {
    VFMAData *game;
    uint8_t flags;
    uint8_t battle70Count;
    uint8_t battle70Index;
    uint8_t modelIndex;
    uint8_t slotIndex;
    uint8_t state;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SHEN_BYTE reserved0a[6];
#else
    SHEN_BYTE reserved0e[10];
#endif
    PackSlot *humans;
    PKMLData *packModels;
};
#pragma pack(pop)

extern TaskData *g_battle70Index;
extern PackOwner *g_battle70Afs;

Task *EnqueueBTPK(VFMAData *game);
void BTPK_Callback(TaskData *taskData);
void vfFreeBattlePack(VFMAData *game);
void FREE_70MB();

#endif
