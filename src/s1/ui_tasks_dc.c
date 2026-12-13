#include "shenmue_dc.h"
#include "s1/ui_inventory_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/player_stats_dc.h"
#if SHENMUE_IS_S1
#include "s1/inventory_retail_dc.h"
#include "s1/ui_qte_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/task/atck_retail_dc.h"
#include "s1/task/metk_dc.h"
#include "s1/task/tmex_dc.h"
#endif

Task *g_iconRootTask = nullptr;
uint8_t g_iconRootActive = 0;
#if SHENMUE_IS_DEMO
int32_t g_iconMenuEnabled = 0;
#else
extern uint32_t g_iconMenuEnabled;
void UI_ICONCallback(TaskData *data);
void UI_ICISCallback(TaskData *data);
void UI_ICMoCallback(TaskData *data);
void UI_ICSpCallback(TaskData *data);
void UI_ICNQCallback(TaskData *data);
void UI_ICMCCallback(TaskData *data);
void UI_ICSVCallback(TaskData *data);
void InitGUIStates();
void Queue_HP_SetUpHelpIcon();
#endif

static constexpr shen_name TASK_ICON = SHEN_NAME4('I', 'C', 'O', 'N');
static constexpr shen_name TASK_ICIS = SHEN_NAME4('I', 'C', 'I', 'S');
static constexpr shen_name TASK_ICSP = SHEN_NAME4('I', 'C', 'S', 'p');
static constexpr shen_name TASK_ICMO = SHEN_NAME4('I', 'C', 'M', 'o');
static constexpr shen_name TASK_ICQU = SHEN_NAME4('I', 'C', 'Q', 'u');
static constexpr shen_name TASK_ICMC = SHEN_NAME4('I', 'C', 'M', 'C');
static constexpr shen_name TASK_ICNQ = SHEN_NAME4('I', 'C', 'N', 'Q');
static constexpr shen_name TASK_ICSV = SHEN_NAME4('I', 'C', 'S', 'V');

static Task *EnqueueIconChild(TaskCallback callback, int16_t queue, shen_name token) {
    Task *previous;
    Task *child;
    if (!g_iconRootTask)
        return nullptr;
    previous = CurrentTask;
    CurrentTask = g_iconRootTask;
    child = HLib_EnqueueTaskWithoutParameter(callback, queue, 0);
    CurrentTask = previous;
    return child;
}

void UI_GUITasksEnqueue() {
int16_t item;
#if SHENMUE_IS_S1
    if (!g_commonIconSpriteCount)
        return;
#else
    if (!EnqueueICON())
        return;
#endif
    g_iconRootTask = HLib_EnqueueTaskWithoutParameter(UI_ICONCallback, 14, 0);
    g_iconRootActive = 1;
    g_iconMenuEnabled = 1;
#if SHENMUE_IS_S1
    UI_ICONSetSystemMenuInputEnabled(1);
#endif
    EnqueueIconChild(UI_ICISCallback, 15, TASK_ICIS);
#if SHENMUE_IS_S1
    g_batteryDecrementMask = 0;
#else
    EnqueueIconChild(UI_ICSpCallback, 8, TASK_ICSP);
#endif
    InitGUIStates();
    EnqueueIconChild(UI_ICMoCallback, 8, TASK_ICMO);
#if SHENMUE_IS_S1
    EnqueueIconChild(UI_ICSpCallback, 8, TASK_ICSP);
    EnqueueIconChild(UI_ICQuCallback, 8, TASK_ICQU);
    EnqueueIconChild(UI_ICNQCallback, 8, TASK_ICNQ);
    EnqueueIconChild(UI_ICMCCallback, 8, TASK_ICMC);
#else
    EnqueueIconChild(UI_ICQuCallback, 8, TASK_ICQU);
    EnqueueIconChild(UI_ICMCCallback, 8, TASK_ICMC);
    EnqueueIconChild(UI_ICNQCallback, 8, TASK_ICNQ);
#endif
    HLib_EnqueueTaskWithoutParameter(UI_ICSVCallback, 8, 0);
    Queue_HP_SetUpHelpIcon();
    TMEX_Reset();
#if SHENMUE_IS_S1
    EnqueueMETK();
    ATCK_Reset();
    for (item = 0; item < 256; item = ((int16_t)(item + 2))) {
        SetOwnedItemMenuAttribute(item, 0);
        SetOwnedItemMenuAttribute(((int16_t)(item + 1)), 0);
    }
    if (!GetInventoryItemCount(3))
        AddInventoryItemCount(3, 1);
#else
    MEMO_Reset();
    if (!((int8_t)(GetTrialInventoryItemCount(0))))
        AddTrialInventoryItem(0, 1, 6);
    if (g_sceneId == 80) {
        if (!((int8_t)(GetTrialInventoryItemCount(14))))
            AddTrialInventoryItem(14, 1, 6);
        if (!((int8_t)(GetTrialInventoryItemCount(39))))
            AddTrialInventoryItem(39, 1, 6);
    } else if (!((int8_t)(GetTrialInventoryItemCount(5)))) {
        AddTrialInventoryItem(5, 1, 6);
    }
#endif
}

void UI_NoOp_2() {
}

#endif
