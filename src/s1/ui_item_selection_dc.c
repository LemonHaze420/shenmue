#include "s1/ui_item_menu_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_collection_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/esop_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/time_dc.h"
#include "s1/inventory_retail_dc.h"

bool CollectionGrid_Open(int8_t cassette);
#if defined(SHENMUE_S1_SHC)
int32_t UI_SelectWatchItem(int16_t item);
#endif

bool UI_MoveSystemInventorySelection(register InventoryGridState *grid, register uint16_t input) {
    int32_t oldSlot;
    int32_t oldPage;
    int32_t oldSelection;
    int16_t choice;
    constexpr int8_t systemStates[6] = {2, 6, 5, 4, 1, 3};
    oldSlot = grid->selectionSlot;
    oldPage = grid->selectionPage;
    oldSelection = grid->menuSelection;
    if (grid->menuSelection == 8 && grid->ownedEntries < 2)
        input &= 0x3fffU;
    if (input & 0x402U) {
        SetOwnedItemMenuAttribute(52, GetInventoryItemCount(51) && ((int16_t)(GetBatteryLifePercentage(0))) <= 25);
        SetOwnedItemMenuAttribute(53, GetInventoryItemCount(1) && ((int16_t)(GetBatteryLifePercentage(1))) <= 25);
        if ((int16_t)CountOwnedCassetteTapes())
            SetOwnedItemMenuAttribute(1, 1);
        else
            SetOwnedItemMenuAttribute(1, 0);
        choice = grid->menuSelection;
        switch (choice) {
        case 0:
#if defined(SHENMUE_S1_SHC)
            if (!SAVE_GetScreenFlag() && SAVE_GetHomeSnapshotRestoreEnabled()) {
#else
            if (!SAVE_GetDisplayModuleState() && g_saveDataAvailable) {
#endif
                TIME_SetUpdateEnabled(0);
                SAVE_OpenDisplayModule(3);
                g_iconSystemMenuState = 2;
                g_iconDeferredAction = 8;
                UI_ICONSetModalFlag(5, 0);
            } else {
                sondExecuteAICACommand(0x800ab, 0, 0);
                UI_ICONSetModalFlag(5, 1);
            }
            break;
        case 2:
        case 3:
            g_iconSystemMenuState = systemStates[choice];
            g_iconDeferredAction = 8;
            sondExecuteAICACommand(0x500ab, 0, 0);
            break;
        case 6:
        case 7:
            UI_ICONSetModalFlag(5, 1);
            break;
        case 5:
            if (CollectionGrid_Open(1)) {
                g_iconSystemMenuState = 1;
                g_iconDeferredAction = 8;
                sondExecuteAICACommand(0x500ab, 0, 0);
            } else {
                UI_ICONSetModalFlag(5, 1);
                sondExecuteAICACommand(0x800ab, 0, 0);
            }
            break;
        case 1:
            ESOP_RequestOpen(0);
            g_iconSystemMenuState = 6;
            sondExecuteAICACommand(0x500ab, 0, 0);
            g_iconDeferredAction = 8;
            break;
        case 4:
            if (CollectionGrid_Open(0)) {
                g_iconSystemMenuState = 1;
                g_iconDeferredAction = 8;
                sondExecuteAICACommand(0x500ab, 0, 0);
            } else {
                UI_ICONSetModalFlag(5, 1);
                sondExecuteAICACommand(0x800ab, 0, 0);
            }
            break;
        case 8: {
            const int16_t item = ((int16_t)(UI_GetSelectedInventoryIndex()));
            if (item < 0)
                return false;
#if defined(SHENMUE_S1_SHC)
            if (UI_SelectWatchItem(item)) {
#else
            if (item == 3) {
                g_iconSystemMenuState = 0;
#endif
                g_iconDeferredAction = 8;
            } else {
                g_iconDeferredAction = 4;
            }
            break;
        }
        }
    } else if (grid->menuSelection != 8) {
        if (input & 0x1000U) {
            grid->selectionPage = ((int8_t)(grid->pages - 1));
            grid->selectionSlot = ((int8_t)(grid->menuSelection));
            grid->menuSelection = 8;
            if (grid->ownedEntries <= grid->selectionPage * grid->slotsPerPage + grid->selectionSlot) {
                if (grid->selectionPage > 0)
                    grid->selectionPage = ((int8_t)(grid->selectionPage - 1));
                UI_ICONRepairInventorySelection();
            }
        } else if (input & 0x2000U) {
            grid->selectionPage = 0;
            grid->selectionSlot = ((int8_t)(grid->menuSelection));
            grid->menuSelection = 8;
            UI_ICONRepairInventorySelection();
        }
        if (input & 0x8000U) {
            grid->menuSelection = ((int16_t)(grid->menuSelection + 1));
            if (grid->menuSelection >= 8)
                grid->menuSelection = 0;
        } else if (input & 0x4000U) {
            grid->menuSelection = ((int16_t)(grid->menuSelection - 1));
            if (grid->menuSelection < 0)
                grid->menuSelection = 7;
        }
    } else {
        if (input & 0x4000U) {
            grid->selectionSlot = ((int8_t)(grid->selectionSlot - 1));
            if (grid->selectionSlot < 0)
                grid->selectionSlot = ((int8_t)(grid->slotsPerPage - 1));
            UI_ICONRepairInventorySelection();
        } else if (input & 0x8000U) {
            grid->selectionSlot = ((int8_t)(grid->selectionSlot + 1));
            if (grid->ownedEntries <= grid->selectionPage * grid->slotsPerPage + grid->selectionSlot)
                grid->selectionSlot = 0;
            if (grid->slotsPerPage <= grid->selectionSlot)
                grid->selectionSlot = 0;
        }
        if (input & 0x1000U) {
            grid->selectionPage = ((int8_t)(grid->selectionPage - 1));
            if (grid->selectionPage < 0) {
                grid->menuSelection = grid->selectionSlot;
                if (grid->menuSelection >= 8)
                    grid->menuSelection = 7;
            }
        } else if (input & 0x2000U) {
            grid->selectionPage = ((int8_t)(grid->selectionPage + 1));
            if (grid->pages <= grid->selectionPage) {
                grid->menuSelection = grid->selectionSlot;
                if (grid->menuSelection >= 8)
                    grid->menuSelection = 7;
                if (grid->menuSelection < 0)
                    grid->menuSelection = 0;
            }
            if (grid->ownedEntries <= grid->selectionPage * grid->slotsPerPage + grid->selectionSlot) {
                grid->menuSelection = grid->selectionSlot;
                if (grid->menuSelection >= 8)
                    grid->menuSelection = 6;
                if (grid->menuSelection < 0)
                    grid->menuSelection = 0;
            }
        }
    }
    return oldSlot != grid->selectionSlot || oldPage != grid->selectionPage || oldSelection != grid->menuSelection;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/player_stats_dc.h"
#include "s1/ui_cash_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/sond_dc.h"

void UI_InitializeItemMenuPosition() {
    g_iconMenuPosition.x = -176.0f;
    g_iconMenuPosition.y = 55.0f;
    g_iconMenuPosition.speed = 1.0f;
    g_iconMenuPosition.retained0c = 0.0f;
    g_iconMenuPosition.retained16 = 4;
    g_iconMenuPosition.depth = 3.0f;
    g_iconItemCursor.pvrSurfaceIndex = 0;
    g_iconItemCursor.flags14 = 0;
    g_iconItemCursor.halfScreenX = -176.0f;
    g_iconItemCursor.halfScreenY = 100.0f;
    g_iconItemCursor.scaledWidth = 40;
    g_iconItemCursor.scaledHeight = 40;
    g_iconItemCursor.positionScaleX = 1.0f;
    g_iconItemCursor.positionScaleY = 1.0f;
    g_iconItemCursor.angle = 0;
    g_iconItemCursor.depthOrScale = 4.0f;
    g_iconItemCursor.alignmentType = 5;
}

void UI_InitializeItemMenuSprites() {
    int32_t index;
    for (index = 0; index < 10; ++index) {
        ScreenSpaceParams *sprite = &(g_iconItemMenuSprites[index]);
        sprite->pvrSurfaceIndex = ((int16_t)(index + 1));
        sprite->flags14 = 0;
        sprite->halfScreenX = g_iconMenuPosition.x;
        sprite->halfScreenY = 100.0f;
        sprite->positionScaleX = 1.0f;
        sprite->positionScaleY = 1.0f;
        sprite->angle = 0;
        sprite->alignmentType = 5;
        sprite->depthOrScale = 5.0f;
        sprite->scaledWidth = kItemMenuBorderWidths[index];
        sprite->scaledHeight = kItemMenuBorderHeights[index];
    }
    g_iconItemMenuMarker.pvrSurfaceIndex = 11;
    g_iconItemMenuMarker.positionScaleY = 1.0f;
    g_iconItemMenuMarker.flags14 = 0;
    g_iconItemMenuMarker.alignmentType = 5;
    g_iconItemMenuMarker.scaledWidth = 40;
    g_iconItemMenuMarker.scaledHeight = 40;
    g_iconItemMenuMarker.positionScaleX = 1.0f;
    g_iconItemMenuMarker.depthOrScale = 1.0f;
    g_iconItemMenuMarker.angle = 0;
}

void UI_InitializeItemMenuCaption() {
    g_iconItemMenuCaption.pvrSurfaceIndex = 43;
    g_iconItemMenuCaption.depthOrScale = 3.0f;
    g_iconItemMenuCaption.angle = 0;
    g_iconItemMenuCaption.flags14 = 0;
    g_iconItemMenuCaption.scaledWidth = 80;
    g_iconItemMenuCaption.scaledHeight = 40;
    g_iconItemMenuCaption.positionScaleY = 1.0f;
    g_iconItemMenuCaption.positionScaleX = 1.0f;
    g_iconItemMenuCaption.halfScreenX = g_iconMenuPosition.x;
    g_iconItemMenuCaption.halfScreenY = g_iconMenuPosition.y;
    g_iconItemMenuCaption.alignmentType = 5;
}

void UI_ChooseInventoryPageSize() {
    int8_t index;
    int16_t rows;
    int16_t count = 0;
    for (index = 0; index < g_inventoryOwnedEntryCount; ++index) {
        int8_t copy;
        for (copy = 0; copy < g_playerStats.trialInventory[index].count; ++copy)
            count = ((int16_t)(count + 1));
    }

    if (count < 78) {
        rows = 7;
        g_inventorySlotsPerPage = 5;
    } else {
        rows = 8;
        g_inventorySlotsPerPage = 11;
    }
    while (rows * g_inventorySlotsPerPage < count) {
        ++g_inventorySlotsPerPage;
        if (g_inventorySlotsPerPage > 13) {
            g_inventorySlotsPerPage = 14;
            break;
        }
    }
}

int32_t UI_GetSelectedInventoryIndex() {
    int8_t index;
    int16_t count = 0;
    for (index = 0; index < g_inventoryOwnedEntryCount; ++index) {
        count = ((int16_t)(count + g_playerStats.trialInventory[index].count));
        if (((int16_t)(g_inventorySelectionPage * g_inventorySlotsPerPage + g_inventorySelectionSlot + 1)) <= count)
            return index;
    }
    return -1;
}

uint8_t UI_SelectUtilityItem(int16_t slot) {
    int8_t index;
    uint8_t found = 0;
    for (index = 0; index < 7; ++index) {
        if (g_playerStats.trialInventory[slot].itemId == kItemMenuUtilityItems[index]) {
            g_iconSystemMenuSelection = index;
            found = 1;
            break;
        }
    }
    return found;
}

void UI_MoveInventorySelection(uint8_t input) {
    sondExecuteAICACommand(0x200abU, 0, 0);
    if (input == 0) {
        g_inventorySelectionPage = ((int8_t)(g_inventorySelectionPage - 1));
        if (g_inventorySelectionPage < 0)
            g_inventorySelectionPage = g_inventoryPageCount;
    } else if (input == 2) {
        g_inventorySelectionSlot = ((int8_t)(g_inventorySelectionSlot + 1));
        if (g_inventorySlotsPerPage <= g_inventorySelectionSlot || g_inventoryOwnedItemCount <= g_inventorySelectionSlot ||
            g_inventoryOwnedItemCount <= g_inventorySelectionPage * g_inventorySlotsPerPage + g_inventorySelectionSlot)
            g_inventorySelectionSlot = 0;
    } else if (input == 4) {
        g_inventorySelectionPage = ((int8_t)(g_inventorySelectionPage + 1));
        if (g_inventoryPageCount < g_inventorySelectionPage)
            g_inventorySelectionPage = 0;
    } else if (input == 6) {
        g_inventorySelectionSlot = ((int8_t)(g_inventorySelectionSlot - 1));
        if (g_inventorySelectionSlot < 0)
            g_inventorySelectionSlot = ((int8_t)(g_inventorySlotsPerPage - 1));
    }
    if (g_inventoryOwnedItemCount <= g_inventorySelectionPage * g_inventorySlotsPerPage + g_inventorySelectionSlot) {
        if (g_inventorySelectionPage == g_inventoryPageCount) {
            g_inventorySelectionPage = g_inventoryPageCount;
            g_inventorySelectionSlot = ((int8_t)(g_inventoryOwnedItemCount - g_inventorySlotsPerPage * g_inventoryPageCount - 1));
        } else {
            g_inventorySelectionSlot = 0;
            g_inventorySelectionPage = g_inventoryPageCount;
        }
    }
    g_inventorySelectedItem = ((int8_t)(UI_GetSelectedInventoryIndex()));
    g_inventoryDirty = 1;
}

void UI_ICISHandleInput() {
    const int16_t item = g_playerStats.trialInventory[g_inventorySelectedItem].itemId;
    const uint8_t input = UI_DecodeInputCode(g_iconMenuBufferedInput | g_iconInputCache[1], 0x55);
    if (input == 9) {
        sondExecuteAICACommand(0x100abU, 0, 0);
        g_iconItemMenuPhase = 6;
    } else if (g_inventoryOwnedEntryCount > 0) {
        switch (input) {
        case 0:
        case 2:
        case 4:
        case 6:
            UI_MoveInventorySelection(input);
            break;
        case 8:
            if (g_sceneId == 80 && (item == 34 || item == 39)) {
                g_iconDeferredAction = 4;
                sondExecuteAICACommand(0x500abU, 0, 0);
            } else if ((g_playerStats.trialInventoryMetadata[g_inventorySelectedItem].values[1] & 2) || item == 14 || item == 0 || item == 5) {
                sondExecuteAICACommand(0x500abU, 0, 0);
                g_iconDeferredAction = 2;
            } else {
                sondExecuteAICACommand(0x800abU, 0, 0);
            }
            g_iconMenuBufferedInput = 0;
            break;
        case 11:
            g_iconDeferredAction = 4;
            sondExecuteAICACommand(0x500abU, 0, 0);
            g_iconMenuBufferedInput = 0;
            break;
        }
    }
    g_inventorySelectedItem = ((int8_t)(UI_GetSelectedInventoryIndex()));
}

void UI_ApplyDeferredItemAction() {
    g_iconItemMenuRequest = (((uint32_t)(g_playerStats.trialInventory[g_inventorySelectedItem].itemId)) << 16) | ((uint16_t)(g_iconDeferredAction));
    switch (g_iconDeferredAction) {
    case 2:
        if (UI_SelectUtilityItem(g_inventorySelectedItem)) {
            g_iconDeferredAction = 0;
            g_iconOverlayMode = ((int8_t)(kItemMenuUtilityModes[g_iconSystemMenuSelection]));
            switch ((uint8_t)(g_iconOverlayMode)) {
            case 0:
                break;
            case 1:
                UI_ICONSetModalFlag(5, 0);
                break;
            case 2:
                g_iconItemMenuPhase = 6;
                UI_ICMoSetRequest(4);
                g_iconCollectionAction = 2;
                g_iconDeferredAction = 0;
                break;
            }
        } else {
            g_iconItemMenuPhase = 6;
            UI_ICMoSetRequest(4);
            g_iconCollectionAction = 2;
            g_iconDeferredAction = 0;
        }
        break;
    case 4:
        if (g_playerStats.trialInventory[g_inventorySelectedItem].itemId == 0) {
            g_iconSystemMenuSelection = 0;
        } else if (g_playerStats.trialInventory[g_inventorySelectedItem].itemId == 14) {
            g_iconSystemMenuSelection = 4;
        } else if (g_playerStats.trialInventory[g_inventorySelectedItem].itemId == 5) {
            g_iconSystemMenuSelection = 1;
        } else {
            g_itemPreviewState = 2;
            g_iconDeferredAction = 0;
            break;
        }
        g_iconOverlayMode = 1;
        UI_ICONSetModalFlag(5, 0);
        g_iconDeferredAction = 0;
        break;
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int16_t kItemMenuUtilityItems[7] = {0, 5, 8, 9, 14, 12, 13};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint8_t kItemMenuUtilityModes[8] = {1, 1, 0, 2, 1, 2, 2, 0};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int16_t kItemMenuBorderWidths[10] = {32, 40, 40, 40, 32, 16, 16, 16, 40, 32};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int16_t kItemMenuBorderHeights[10] = {32, 16, 16, 16, 32, 40, 40, 40, 16, 32};
#endif
