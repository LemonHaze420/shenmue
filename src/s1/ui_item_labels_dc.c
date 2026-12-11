#include "s1/ui_item_menu_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/player_stats_dc.h"
#include "s1/ui_cash_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/texture_loader_dc.h"
void UI_DrawItemMenuLabels() {
    AdjustDefaultScreenSpace(&g_iconItemMenuCaption);
    UI_ICMoDrawAmount(g_iconItemMenuCaption.halfScreenX + 95.0f, g_iconItemMenuCaption.halfScreenY + 10.0f, 3.0f, g_playerStats.cash);
    if (g_inventorySlotsPerPage >= 11) {
        int8_t index;
        for (index = 0; index < 2; ++index) {
            ScreenSpaceParams sprite;
    sprite = g_iconItemMenuSprites[8];
            {
const int32_t side = index & 1;
            sprite.halfScreenX = g_iconItemMenuCaption.halfScreenX + 150.0f;
            sprite.halfScreenY = g_iconItemMenuCaption.halfScreenY - ((float)(side * 16)) + 8.0f;
            sprite.depthOrScale = 5.0f;
            sprite.scaledWidth = 32;
            sprite.scaledHeight = 16;
            sprite.angle = ((uint32_t)(((int32_t)(((float)((270 - side * 180) * 8192)) / 45.0f)))) & 0xffffU;
            AdjustDefaultScreenSpace(&sprite);
        
}
}
    }
}

void UI_DrawItemMenuCaption() {
    const int16_t item = g_playerStats.trialInventory[g_inventorySelectedItem].itemId;
    if (item != -1 && g_inventoryDirty) {
        TrialItemCatalogEntry *entry;
        if (g_itemPopupName.pvrSurfaceIndex >= 0) {
            ReleaseSpriteTexture(g_itemPopupName.pvrSurfaceIndex);
            g_itemPopupName.pvrSurfaceIndex = -1;
        }
        entry = &(kTrialItemCatalog[item]);
        {
const char *const text = GetAreaJumpEnabled() && entry->alternateName ? entry->alternateName : entry->name;
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        g_itemPopupName.pvrSurfaceIndex = ((int16_t)(WIND_CreateCenteredTextSurface(control->windTask, text, 256, 0xcccc, ((int16_t)(0xf000U)), 1)));
        g_inventoryDirty = 0;
    
}
}
    if (g_iconItemMenuPhase == 4 && g_itemPopupName.pvrSurfaceIndex != -1)
        AdjustScreenSpaceWithParams_0(&g_itemPopupName, 0);
}

void UI_DrawEmptyItemCaption() {
    if (g_inventoryDirty == 1) {
        if (g_itemPopupName.pvrSurfaceIndex >= 0) {
            ReleaseSpriteTexture(g_itemPopupName.pvrSurfaceIndex);
            g_itemPopupName.pvrSurfaceIndex = -1;
        }
        {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        g_itemPopupName.pvrSurfaceIndex = ((int16_t)(WIND_CreateCenteredTextSurface(
            control->windTask, "\xa5\xa2\xa5\xa4\xa5\xc6\xa5\xe0\xa4\xca\xa4\xb7", 256, 0xcccc, ((int16_t)(0xf000U)), 1)));
        g_inventoryDirty = 0;
    
}
}
    g_itemPopupName.halfScreenX = g_iconMenuPosition.x + 177.0f;
    g_itemPopupName.halfScreenY = g_iconItemMenuCaption.halfScreenY + 47.0f;
    if (g_itemPopupName.pvrSurfaceIndex != -1)
        AdjustScreenSpaceWithParams_0(&g_itemPopupName, 0);
}

void UI_DrawItemMenuCursor() {
    const uint32_t pulse = g_iconMenuPulse;
    AdjustScreenSpaceWithParams(&g_iconItemCursor, 0xff000000U | pulse << 16 | pulse << 8 | pulse, 0);
    if (!(g_pauseActiveState & 2)) {
        if (!g_iconMenuPulseRising) {
            g_iconMenuPulse = ((uint8_t)(g_iconMenuPulse - 5));
            if (g_iconMenuPulse < 6) {
                g_iconMenuPulse = 0;
                g_iconMenuPulseRising = 1;
            }
        } else {
            g_iconMenuPulse = ((uint8_t)(g_iconMenuPulse + 5));
            if (g_iconMenuPulse > 78) {
                g_iconMenuPulseRising = 0;
                g_iconMenuPulse = 79;
            }
        }
    }
}

#endif
