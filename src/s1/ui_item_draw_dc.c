#include "shenmue_dc.h"
#include "s1/ui_item_menu_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_collection_dc.h"
#include "s1/ui_cash_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"
#include "s1/item_catalog_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/paus_dc.h"
#include <string.h>

void CollectionGrid_DrawOwnedIcons(SHEN_CONST uint8_t *counts, int32_t columns, SHEN_CONST OwnedItemCatalogEntry *catalog, int32_t count, float x, float y,
    float depth, int32_t maximumEntries) {
    int32_t column;
    int32_t drawn;
    ScreenSpaceParams *icon = &(g_iconUtilitySprite);
    icon->halfScreenX = x;
    icon->halfScreenY = y;
    icon->depthOrScale = depth;
    column = 0;
    drawn = 0;
    if (count) {
        do {
            if (*counts) {
                icon->pvrSurfaceIndex = catalog->iconIndex;
                AdjustDefaultScreenSpace(icon);
                icon->halfScreenX += 40.0f;
                ++column;
                ++drawn;
                if (column >= columns) {
                    column = 0;
                    icon->halfScreenX = x;
                    icon->halfScreenY += 40.0f;
                }
                if (drawn >= maximumEntries)
                    return;
            }
            ++counts;
            ++catalog;
        } while (--count);
    }
}

void CollectionGrid_DrawStackCount(float x, float y, uint16_t count) {
    float left;
#if defined(SHENMUE_S1_SHC)
    extern const int32_t cashDenominations[8];
#else
    constexpr int32_t denominations[8] = {10000000, 1000000, 100000, 10000, 1000, 100, 10, 1};
#endif
    left = x + -144.0f;
    {
        const int32_t *denomination;
#if defined(SHENMUE_S1_SHC)
        for (denomination = cashDenominations; denomination != &cashDenominations[8]; ++denomination) {
#else
        for (denomination = &denominations[0]; denomination != &denominations[0] + sizeof(denominations) / sizeof(denominations[0]); ++denomination) {
#endif
            if (count >= (*denomination))
                break;
            left += 16.0f;
        }
    }
    g_cashSelectorArrows[0].halfScreenX = x;
    g_cashSelectorArrows[1].halfScreenX = left;
    g_cashSelectorArrows[0].halfScreenY = y;
    g_cashSelectorArrows[1].halfScreenY = y;
    DrawCashValue(x - 16.0f, y, 1.0f, 5.0f, count, 0xff303030U);
    {
        const ScreenSpaceParams *arrow;
        for (arrow = &g_cashSelectorArrows[0]; arrow != &g_cashSelectorArrows[0] + sizeof(g_cashSelectorArrows) / sizeof(g_cashSelectorArrows[0]); ++arrow)
            DrawIconSprite(&(*arrow), 0xff303030U);
    }
}

static void DrawSystemCursor(float x, float y, float depth, InventoryGridState *grid) {
    ScreenSpaceParams *cursor = &(g_collectionCursorSprite);
    cursor->halfScreenX = x;
    cursor->halfScreenY = y;
    cursor->depthOrScale = depth;
    AdjustScreenSpaceWithParams(&(*cursor), grid->cursorPulse & 0xffffffU, 0);
    if (g_pauseActiveState)
        return;
    if (grid->retained18[1] == ((SHEN_BYTE)(0))) {
        grid->cursorPulse += 0xfafafafbU;
        if (grid->cursorPulse < 0x05050506U) {
            grid->retained18[1] = ((SHEN_BYTE)(1));
            grid->cursorPulse = 0;
        }
    } else {
        grid->cursorPulse += 0x05050505U;
        if (grid->cursorPulse > 0x4f4f4f4eU) {
            grid->retained18[1] = ((SHEN_BYTE)(0));
            grid->cursorPulse = 0x4f4f4f4fU;
        }
    }
}

static const int16_t kItemMenuUtilityIcons[8] = {245, 246, 15, 2, 247, 248, 249, 250};
void CollectionGrid_DrawLabelSurface(const int16_t *surface, uint32_t color, float x, float y, float depth);

void UI_DrawItemMenu(void *data) {
    InventoryGridState *grid;
    int32_t columns;
    int32_t rows;
    float borderX;
    float borderY;
    float innerX;
    register float iconsX;
    float iconsY;
    float utilityY;
    int16_t selection;
    float cursorX;
    float cursorY;
    int32_t index;
    float captionY;
    float captionX;
    float leftX;
    float countY;
    register ScreenSpaceParams *cash;
    if (!g_framePresentationPermission) {
        return;
    }
    grid = ((InventoryGridState *)(data));
    columns = grid->slotsPerPage;
    rows = grid->pages;
    borderX = g_iconMenuPosition.x + 64.0f;
    borderY = g_iconMenuPosition.y + -20.0f;
    innerX = borderX + 11.0f;
    iconsX = innerX + 24.0f;
    iconsY = borderY + 24.0f;
    utilityY = (((float)(rows * 40)) + borderY) + 32.0f;
    selection = grid->menuSelection;
    CollectionGrid_DrawOwnedIcons((&(g_playerStats.inventoryItemCounts0To66)[0]), columns, (&g_ownedItemCatalog[0]), 256, iconsX, iconsY, 5.0f, 256);

    if (selection == 8 && grid->ownedEntries > 0) {
        cursorX = (innerX + ((float)(grid->selectionSlot * 40))) + 24.0f;
        cursorY = (borderY + ((float)(grid->selectionPage * 40))) + 24.0f;
    } else {
        cursorX = (((float)(selection * 40)) + innerX) + 24.0f;
        cursorY = utilityY;
    }
    DrawSystemCursor(cursorX, cursorY, 8.0f, &((*grid)));
    g_iconUtilitySprite.halfScreenY = utilityY;
    g_iconUtilitySprite.depthOrScale = 5.0f;
    g_iconUtilitySprite.halfScreenX = iconsX;
    {
        const int16_t *icon = kItemMenuUtilityIcons;
        int32_t remaining = 8;
        do {
            g_iconUtilitySprite.pvrSurfaceIndex = *icon++;
            AdjustDefaultScreenSpace(&g_iconUtilitySprite);
            g_iconUtilitySprite.halfScreenX += 40.0f;
        } while (--remaining);
    }
    CollectionGrid_DrawTiles(iconsX, utilityY, 2.0f, columns, 1);
    CollectionGrid_DrawFrameFade(innerX + 4.0f, borderY + 4.0f, ((float)(columns * 40)), ((float)(rows * 40 + 144)), 3.0f);
    CollectionGrid_DrawEdges(innerX, borderY + 27.0f, 5.0f, rows + 3, columns);
    CollectionGrid_DrawTiles(iconsX, iconsY, 2.0f, columns, rows);
    CollectionGrid_DrawBorderRow(borderX, borderY, 5.0f, columns, 1, 0);
    borderY += ((float)(rows * 40 + 8));
    CollectionGrid_DrawBorderRow(borderX, borderY, 5.0f, columns, 0, 0);
    for (index = 0; index < 2; ++index) {
        borderY += 48.0f;
        CollectionGrid_DrawBorderRow(borderX, borderY, 5.0f, columns, 0, 0);
    }
    borderY += 48.0f;
    CollectionGrid_DrawBorderRow(borderX, borderY, 5.0f, columns, 1, 1);
    captionY = borderY + -24.0f;
    captionX = ((float)(columns * 20)) + innerX;
    leftX = ((float)((columns - 8) * 20)) + innerX;
    countY = captionY + 4.0f;
    if (selection == 8) {
        const int32_t item = ((int16_t)(UI_GetSelectedInventoryIndex()));
        float width = 0.0f;
        if (item >= 0 && g_playerStats.inventoryItemCounts0To66[item] > 1) {
            width = ((float)(strlen(g_ownedItemCatalog[item].itemNameId)));
            CollectionGrid_DrawStackCount((((float)(columns * 40)) + innerX) - 4.0f, countY, g_playerStats.inventoryItemCounts0To66[item]);
        }
        captionX -= width + 10.0f;
    } else if (selection == 6) {
        captionX -= 72.0f;
        DrawCashValue(leftX + 260.0f, countY, 1.0f, 5.0f, ((int32_t)(g_playerStats.segaCoins)), 0xff303030U);
    }
    if (g_itemInfoPopupPhase)
        CollectionGrid_DrawLabelSurface(&g_itemInfoPopupSurface, 0xff000000U, captionX, captionY, 5.0f);
    CollectionGrid_DrawTiles(iconsX, captionY, 2.0f, columns, 1);
    CollectionGrid_DrawTiles(iconsX, captionY - 48.0f, 2.0f, columns, 1);
    cash = &(g_iconCashSprite);
    cash->halfScreenY = borderY + -72.0f;
    cash->halfScreenX = leftX + 80.0f;
    cash->depthOrScale = 5.0f;
    AdjustDefaultScreenSpace(cash);
    DrawCashAmount(cash->halfScreenX + 164.0f, cash->halfScreenY + ((float)(cash->scaledHeight >> 2)), 5.0f, g_playerStats.cash, 0);
}


static int32_t CollectionGrid_GetOuterBorderIndex(int32_t side, int32_t columns) {
    if (side == 0)
        return 0;
    if (side == columns)
        return 2;
    return 1;
}

static int32_t CollectionGrid_GetInnerBorderIndex(int32_t side, int32_t columns) {
    if (side == 0 || side == columns)
        return 3;
    return 1;
}

void CollectionGrid_DrawBorderRow(float x, float y, float depth, int32_t columns, int32_t outer, int32_t bottom) {
    int32_t (*getIndex)(int32_t, int32_t);
    int32_t column;
    float offsetY;
    float edgeDepth;
    float inset;
    float outset;
    float nextX;
    inset = 3.0f;
    nextX = x + inset;
    if (outer)
        getIndex = CollectionGrid_GetOuterBorderIndex;
    else
        getIndex = CollectionGrid_GetInnerBorderIndex;
    column = 0;
    if (bottom)
        offsetY = -11.0f;
    else
        offsetY = 11.0f;
    edgeDepth = depth + 1.0f;
    outset = -3.0f;
    for (; column <= columns; ++column) {
        const int32_t index = getIndex(outer && bottom ? columns - column : column, columns);
        ScreenSpaceParams *sprite = &(g_collectionBorderSprites[((uint8_t)(index))]);
        sprite->depthOrScale = depth;
        sprite->halfScreenY = y;
        nextX += ((float)(sprite->scaledWidth >> 1));
        sprite->halfScreenX = nextX;
        sprite->flags14 = 0;
        if (outer) {
            if (bottom)
                sprite->flags14 = 0x300;
            if (index == 0 || index == 2)
                sprite->halfScreenY += offsetY;
        } else if (!column) {
            sprite->flags14 = 0x300;
        }
        if (!column || column == columns) {
            sprite->depthOrScale = edgeDepth;
            sprite->halfScreenX = !column ? nextX + inset : nextX + outset;
        } else {
            sprite->halfScreenX = nextX;
        }
        AdjustDefaultScreenSpace(sprite);
        nextX += ((float)(sprite->scaledWidth >> 1));
    }
}

void CollectionGrid_DrawEdges(float x, float y, float depth, int32_t rows, int32_t columns) {
    int32_t right;
    int32_t texture;
    int32_t row;
    float offset;
    float width;
    if (!g_framePresentationPermission)
        return;
    width = ((float)(columns * 40 + 8));
    offset = 20.0f;
    texture = ((uint16_t)(GetCommonIconTexture(kIconSpriteFrames[254].bank)));
    row = rows;
    right = ((int32_t)(x + width));
    while (row) {
        (&g_collectionEdgeStrip)->flags |= 0x400U;
        UILayout_BuildQuad(&g_collectionEdgeStrip, 5, ((int32_t)(x)), ((int32_t)(y + offset)), 40, 16, 1.0f, 1.0f, 0x4000);
        SetRenderFlags_UnmapAndDraw_0(&g_collectionEdgeStrip, texture, depth);
        (&g_collectionEdgeStrip)->flags |= 0x700U;
        UILayout_BuildQuad(&g_collectionEdgeStrip, 5, right, ((int32_t)(y + offset)), 40, 16, 1.0f, 1.0f, 0x4000);
        SetRenderFlags_UnmapAndDraw_0(&g_collectionEdgeStrip, texture, depth);
        offset += 40.0f;
        --row;
    }
}

void CollectionGrid_DrawTiles(float x, float y, float depth, int32_t columns, int32_t rows) {
    int32_t texture;
    int32_t column;
    float nextX;
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    nextX = x;
    texture = ((uint16_t)(GetCommonIconTexture(kIconSpriteFrames[257].bank)));
    column = columns;
    while (column) {
        int32_t row = rows;
        register float nextY = y;
        while (row) {
            PlaceScreenQuad(&g_collectionTileStrip, 5, ((int32_t)(nextX)), ((int32_t)(nextY)), 40, 40);
            SetRenderFlags_UnmapAndDraw_0(&g_collectionTileStrip, texture, depth);
            nextY += 40.0f;
            --row;
        }
        nextX += 40.0f;
        --column;
    }
}

void CollectionGrid_DrawFrameFade(float x, float y, float width, float height, float depth) {
    if (g_framePresentationPermission) {
        OriginalStrip strip;
        (&strip)->flags = 0;
        (&strip)->corner0 = 0xffffffffU;
        (&strip)->vertexCount = 0;
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY1 = 0.0f;
        (&strip)->normalizedX3 = 1.0f;
        (&strip)->normalizedY2 = 1.0f;
        (&strip)->normalizedY3 = 0.0f;
        (&strip)->flags |= 8;
        (&strip)->corner0 = 0x05000020;
        (&strip)->corner1 = 0x05000020;
        (&strip)->corner2 = 0xbf000000;
        (&strip)->corner3 = 0xbf000000;
        PlaceScreenQuad(&strip, 0, ((int32_t)(x)), ((int32_t)(y)), ((int32_t)(width)), ((int32_t)(height)));
        (&strip)->flags |= 0x400;
        DrawOriginalStrip(&strip, depth);
    }
}

void UI_DrawIconFrame(float x, float y, float depth, int32_t segments) {
    CollectionGrid_DrawBorderRow(x, y, depth, segments, 1, 0);
    CollectionGrid_DrawBorderRow(x, y + 48.0f, depth, segments, 1, 1);
    CollectionGrid_DrawTiles(x + 35.0f, y + 24.0f, depth - 2.0f, segments, 1);
    CollectionGrid_DrawFrameFade(x + 15.0f, y + 4.0f, ((float)(segments * 40)), 40.0f, depth - 1.0f);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/player_stats_dc.h"
#include <mathf.h>

void UI_DrawItemMenu(void *unused) {
    int8_t flattened;
    int8_t column;
    int8_t row;
    int8_t index;
    ScreenSpaceParams icon;
    icon.scaledWidth = 32;
    icon.scaledHeight = 32;
    icon.positionScaleY = 1.0f;
    icon.positionScaleX = 1.0f;
    icon.depthOrScale = 3.0f;
    icon.angle = 0;
    icon.flags14 = 0;
    icon.alignmentType = 5;
    flattened = 0;
    column = 0;
    row = 0;
    for (index = 0; index < g_inventoryOwnedEntryCount; ++index) {
        int8_t copy;
        const TrialInventoryEntry *entry = &(g_playerStats.trialInventory[index]);
        icon.pvrSurfaceIndex = ((int16_t)(kTrialItemCatalog[entry->itemId].icon));
        for (copy = 0; copy < entry->count; ++copy) {
            if ((row + 1) * g_inventorySlotsPerPage == flattened)
                ++row;
            icon.halfScreenX = SHEN_FMA(40.0f, ((float)(column)), g_iconMenuPosition.x) + 112.0f;
            icon.halfScreenY = SHEN_FMA(40.0f, ((float)(row)), g_iconMenuPosition.y);
            if (flattened == g_inventorySelectionPage * g_inventorySlotsPerPage + g_inventorySelectionSlot) {
                g_iconItemCursor.halfScreenX = icon.halfScreenX;
                g_iconItemCursor.halfScreenY = icon.halfScreenY;
            }
            if (++column >= g_inventorySlotsPerPage)
                column = 0;
            if ((g_playerStats.trialInventoryMetadata[index].values[1] & 2) || entry->itemId == 0 || entry->itemId == 14 || entry->itemId == 5 ||
                entry->itemId == 34 || entry->itemId == 39)
                AdjustDefaultScreenSpace(&icon);
            else
                AdjustScreenSpaceWithParams(&icon, 0x50505050U, 0);
            ++flattened;
        }
    }
    g_inventoryPageCount = row;
    if (g_inventorySlotsPerPage >= 11) {
        g_iconItemMenuCaption.halfScreenX = g_iconMenuPosition.x + 152.0f;
        g_iconItemMenuCaption.halfScreenY = SHEN_FMA(40.0f, ((float)(g_inventoryPageCount + 1)), g_iconMenuPosition.y) + 8.5f;
        g_itemPopupName.halfScreenY = g_iconItemMenuCaption.halfScreenY;
        g_itemPopupName.halfScreenX = SHEN_FMA(24.0f, ((float)(g_inventorySlotsPerPage)), g_iconMenuPosition.x) + 152.0f;
    } else {
        g_iconItemMenuCaption.halfScreenX = g_iconMenuPosition.x + ((float)((g_inventorySlotsPerPage - 5) * g_inventorySlotsPerPage)) + 152.0f;
        g_iconItemMenuCaption.halfScreenY = SHEN_FMA(40.0f, ((float)(g_inventoryPageCount + 1)), g_iconMenuPosition.y) + 9.0f;
        g_itemPopupName.halfScreenY = g_iconItemMenuCaption.halfScreenY + 47.0f;
        g_itemPopupName.halfScreenX = g_iconMenuPosition.x + ((float)(g_inventorySlotsPerPage * g_inventorySlotsPerPage)) + 162.0f;
    }
    if (g_inventoryOwnedEntryCount > 0)
        UI_DrawItemMenuCursor();
    UI_DrawItemMenuBorder();
    UI_DrawInventoryGrid();
    UI_DrawItemMenuBackground();
    UI_DrawItemMenuLabels();
}

#endif
