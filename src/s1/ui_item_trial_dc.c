#include "s1/ui_item_menu_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/player_stats_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/scen_dc.h"

CVWKRuntimeSlot *g_itemLookDialogue = nullptr;
CVWKRuntimeSlot *g_itemLookJingle = nullptr;

void UI_UpdateTrialItemLook() {
    const int32_t paused = g_pauseActiveState & 2;
    const int32_t alreadyFound = !GetFlag(40) || GetFlag(217);
    int32_t complete = 0;
    const int32_t pitch = g_itemLookWork.model->rotation.x;
    const int32_t yaw = g_itemLookWork.model->rotation.y;
    switch (g_iconItemLookScriptOpened) {
    case 0:
        return;
    case 1:
        UI_UpdateItemLookInput();
        if (g_itemLookWork.state != 1 || alreadyFound || g_itemLookWork.scale < 0.39999998f)
            return;
        if (!(yaw <= 0xa38e && yaw >= 0x5c71 && ((pitch + 0x8000) & 0xffff) >= 0x6000 && ((pitch + 0x8000) & 0xffff) <= 0x98e3) &&
            !(((yaw + 0x8000) & 0xffff) >= 0x5c71 && ((yaw + 0x8000) & 0xffff) <= 0xa38e && pitch >= 0x6000 && pitch <= 0x98e3))
            return;
        SetStatOrNotebookFlag(50, 1);
        SetStatOrNotebookFlag(370, 1);
        SetStatOrNotebookFlag(217, 1);
        PAUS_SetFreeState();
        g_iconItemLookScriptOpened = 2;
        g_itemLookJingle = CVWK_OpenVoice("JINGURU01", 0, 1);
        return;
    case 2: {
        int32_t *rotation;
        int32_t value;
        if (paused)
            return;
        rotation = &g_itemLookWork.model->rotation.x;
        *rotation += *rotation >= 0x8000 ? 0x222 : -0x222;
        g_itemLookWork.model->rotation.x &= 0xffff;
        value = g_itemLookWork.model->rotation.x;
        if ((value >= 0 ? value : -value) <= 0x2d8 || (value - 0xff49 >= 0 ? value - 0xff49 : 0xff49 - value) <= 0x2d8) {
            ++complete;
            g_itemLookWork.model->rotation.x = 0;
        }
        rotation = &g_itemLookWork.model->rotation.y;
        *rotation += *rotation >= 0x8000 ? -0x222 : 0x222;
        g_itemLookWork.model->rotation.y &= 0xffff;
        value = g_itemLookWork.model->rotation.y;
        if ((value - 0x8000 >= 0 ? value - 0x8000 : 0x8000 - value) <= 0x2d8) {
            ++complete;
            g_itemLookWork.model->rotation.y = 0x8000;
        }
        g_itemLookWork.scale += 0.03f;
        if (g_itemLookWork.scale >= (*(const float *)&(kTrialItemCatalog[g_playerStats.trialInventory[g_inventorySelectedItem].itemId].retained08[3]))) {
            ++complete;
            g_itemLookWork.scale = (*(const float *)&(kTrialItemCatalog[g_playerStats.trialInventory[g_inventorySelectedItem].itemId].retained08[3]));
        }
        if (complete >= 3 && ++g_iconItemLookLightYaw >= 30 && !CVWK_IsSlotActive(g_itemLookJingle)) {
            g_iconItemLookScriptOpened = 3;
            g_itemLookDialogue = CVWK_OpenSequenceVoice("TS1002A001");
            g_iconItemLookLightYaw = 0;
        }
        return;
    }
    case 3:
        if (++g_iconItemLookLightYaw >= 60 && !CVWK_IsSlotActive(g_itemLookDialogue)) {
            g_iconItemLookScriptOpened = 4;
            g_itemLookDialogue = CVWK_OpenSequenceVoice("TS1002A002");
        }
        return;
    case 4:
        if (!CVWK_IsSlotActive(g_itemLookDialogue))
            g_iconItemLookScriptOpened = 5;
        return;
    case 5:
        if (paused)
            return;
        g_itemLookWork.scale -= 0.03f;
        if (g_itemLookWork.scale <= (*(const float *)&(kTrialItemCatalog[g_playerStats.trialInventory[g_inventorySelectedItem].itemId].retained08[1]))) {
            g_itemLookWork.scale = (*(const float *)&(kTrialItemCatalog[g_playerStats.trialInventory[g_inventorySelectedItem].itemId].retained08[1]));
            g_iconItemLookScriptOpened = 1;
            PAUS_ClearFreeState();
        }
        return;
    }
}

#endif
