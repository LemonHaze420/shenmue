#include "s1/ui_item_menu_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_collection_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/tmex_dc.h"
#include "s1/task/esop_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/sond_dc.h"

int32_t HandleMovesScreenUi();

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/lighting_dc.h"
#include "s1/notebook_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/compass_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/tmex_dc.h"
#include "s1/task/wzog_dc.h"

void UI_ICSSCallback(TaskData * unused) {
    g_iconSystemMenuSelection = 8;
    g_iconOverlayMode = 1;
    HLib_SetCurrentTaskMainCallback(UI_ICSSMainCallback);
}

void UI_ICSSMainCallback(TaskData * unused) {
    switch (g_iconSystemMenuSelection) {
    case 9:
        if (g_iconOverlayMode == 1)
            UI_ICONSetModalFlag(5, 1);
        UpdateEffectLightsForCamera();
        g_iconSystemMenuSelection = 8;
        g_inventoryDirty = 1;
        break;
    case 1:
        if (WZOG_Update()) {
            g_iconSystemMenuSelection = 9;
            UpdateEffectLightsForCamera();
        }
        break;
    case 2:
        if (Compass_IsEnabled())
            Compass_Disable();
        else
            Compass_Enable();
        g_iconSystemMenuSelection = 9;
        break;
    case 3:
        g_playerStats.settingsFlags ^= 4U;
        g_iconSystemMenuSelection = 9;
        break;
    case 0:
        if (MEMO_Update()) {
            UpdateEffectLightsForCamera();
            g_iconSystemMenuSelection = 9;
            shenExecuteAICACommand(0x100abU, 0, 0);
        }
        break;
    case 4:
        if (TMEX_Update()) {
            UpdateEffectLightsForCamera();
            g_iconSystemMenuSelection = 9;
            shenExecuteAICACommand(0x100abU, 0, 0);
        }
        break;
    case 8:
        break;
    default:
        g_iconSystemMenuSelection = 9;
        break;
    }
}

#endif
