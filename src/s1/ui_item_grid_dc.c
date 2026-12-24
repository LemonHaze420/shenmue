#include "shenmue_dc.h"
#include "s1/ui_item_menu_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/player_stats_dc.h"
#include <mathf.h>

void UI_DrawInventoryGrid() {
    ScreenSpaceParams bottom;
    float height;
    int8_t column;
    int16_t rows = g_inventoryPageCount;
    if (g_inventorySlotsPerPage < 11)
        ++rows;
    bottom = g_iconItemMenuMarker;
    bottom.scaledHeight = ((int16_t)(g_iconItemMenuMarker.scaledHeight / 2));
    height = ((float)(rows + 1)) * 40.0f;
    for (column = 0; column < g_inventorySlotsPerPage; ++column) {
        int8_t row;
        const float x = ((float)(column)) * 40.0f;
        for (row = 0; row <= rows + 1; ++row) {
            g_iconItemMenuMarker.halfScreenX = g_iconMenuPosition.x + x + 112.0f;
            g_iconItemMenuMarker.halfScreenY = SHEN_FMA(40.0f, ((float)(row)), g_iconMenuPosition.y);
            AdjustDefaultScreenSpace(&g_iconItemMenuMarker);
        }
        bottom.halfScreenX = SHEN_FMA(40.0f, ((float)(column)), g_iconMenuPosition.x) + 112.0f;
        bottom.halfScreenY = g_iconMenuPosition.y + height + 30.0f;
        AdjustDefaultScreenSpace(&bottom);
    }
}

void UI_DrawItemMenuBackground() {
    OriginalStrip strip;
    int32_t height;
    int32_t width;
    int32_t top;
    int32_t left;
    int16_t rows = g_inventoryPageCount;
    if (g_inventorySlotsPerPage < 11)
        ++rows;

    strip.flags = 8;
    strip.corner0 = 0x05000020U;
    strip.corner1 = 0x05000020U;
    strip.corner2 = 0xbf000000U;
    strip.corner3 = 0xbf000000U;
    strip.vertexCount = 0;
    strip.normalizedX2 = 0.0f;
    strip.normalizedY1 = 0.0f;
    strip.normalizedX3 = 1.0f;
    strip.normalizedY2 = 1.0f;
    strip.normalizedY3 = 0.0f;
    height = ((int32_t)(SHEN_FMA(40.0f, ((float)(rows)), 104.0f)));
    width = ((int32_t)(SHEN_FMA(40.0f, ((float)(g_inventorySlotsPerPage - 1)), 53.0f)));
    top = ((int32_t)(g_iconMenuPosition.y - 26.0f));
    left = ((int32_t)(g_iconMenuPosition.x + 86.0f));
    AdjustAspectRatioMatrix(&strip, 0, left, top, width, height, 0);
    strip.flags |= 0x400;
    DrawOriginalStrip(&strip, 2.0f);
}

void UI_DrawItemMenuBorder() {
    int16_t column;
    float y;
    int16_t row;
    float x = 0.0f;
    for (column = 0; column <= g_inventorySlotsPerPage; ++column) {
        ScreenSpaceParams sprite;
        int16_t type;
        if (!column)
            type = 0;
        else if (column == 1)
            type = 1;
        else if (column == g_inventorySlotsPerPage - 1)
            type = 3;
        else if (column == g_inventorySlotsPerPage)
            type = 4;
        else
            type = 2;
        sprite = g_iconItemMenuSprites[type];
        x += kItemMenuBorderOffsets[type];
        sprite.halfScreenX = g_iconMenuPosition.x + x + 83.0f;
        sprite.halfScreenY = g_iconMenuPosition.y - 23.5f;
        if (type == 0 || type == 4)
            sprite.halfScreenY += 11.0f;
        AdjustDefaultScreenSpace(&sprite);
        if (type == 0 || type == 4) {
            sprite.pvrSurfaceIndex = g_iconItemMenuSprites[9].pvrSurfaceIndex;
            if (!type)
                sprite.flags14 = 0x300;
        } else {
            sprite.pvrSurfaceIndex = g_iconItemMenuSprites[2].pvrSurfaceIndex;
        }
        sprite.halfScreenY = SHEN_FMA(40.0f, ((float)(g_inventoryPageCount)), g_iconMenuPosition.y + 22.5f);
        sprite.depthOrScale += 1.0f;
        AdjustDefaultScreenSpace(&sprite);
        sprite.depthOrScale -= 1.0f;
        x += kItemMenuBorderOffsets[type];
    }
    x -= 10.0f;
    y = 0.0f;
    for (row = 0; row <= g_inventoryPageCount; ++row) {
        ScreenSpaceParams sprite;
        int16_t opposite;
        const int16_t type = !row ? 5 : row == g_inventoryPageCount ? 6 : 7;
        y += kItemMenuBorderOffsets[type];
        sprite = g_iconItemMenuSprites[type];
        sprite.halfScreenX = g_iconMenuPosition.x + 88.0f;
        sprite.halfScreenY = g_iconMenuPosition.y + y - 7.5f;
        AdjustDefaultScreenSpace(&sprite);
        opposite = !row ? 6 : row == g_inventoryPageCount ? 5 : 7;
        sprite.pvrSurfaceIndex = g_iconItemMenuSprites[opposite].pvrSurfaceIndex;
        sprite.halfScreenX = g_iconMenuPosition.x + x + 94.0f;
        sprite.flags14 = 0x300;
        AdjustDefaultScreenSpace(&sprite);
        y += kItemMenuBorderOffsets[opposite];
    }
    {
ScreenSpaceParams sprite;
    sprite = g_iconItemMenuSprites[7];
    sprite.halfScreenX = g_iconMenuPosition.x + 88.0f;
    sprite.halfScreenY = g_iconItemMenuCaption.halfScreenY;
    AdjustDefaultScreenSpace(&sprite);
    sprite.halfScreenX = g_iconMenuPosition.x + x + 94.0f;
    AdjustDefaultScreenSpace(&sprite);
    if (g_inventorySlotsPerPage < 11) {
        sprite = g_iconItemMenuSprites[7];
        sprite.halfScreenX = g_iconMenuPosition.x + 88.0f;
        sprite.halfScreenY = g_itemPopupName.halfScreenY;
        AdjustDefaultScreenSpace(&sprite);
        sprite.halfScreenX = g_iconMenuPosition.x + x + 94.0f;
        sprite.flags14 = 0x300;
        AdjustDefaultScreenSpace(&sprite);
    }
    x = 0.0f;
    { int16_t column = 0;
for (; column <= g_inventorySlotsPerPage; ++column) {
        int16_t type;
        if (g_inventorySlotsPerPage < 11) {
            if (!column || column == g_inventorySlotsPerPage) {
                type = 9;
                sprite = g_iconItemMenuSprites[9];
                if (column)
                    x -= 6.0f;
                else
                    sprite.flags14 = 0x300;
            } else {
                type = 2;
                sprite = g_iconItemMenuSprites[2];
            }
        } else {
            if (!column)
                type = 0;
            else if (column == 1)
                type = 1;
            else if (column == g_inventorySlotsPerPage - 1)
                type = 3;
            else if (column == g_inventorySlotsPerPage)
                type = 4;
            else
                type = 2;
            sprite = g_iconItemMenuSprites[kItemMenuBottomBorder[type]];
            sprite.flags14 = 0x300;
        }
        x += kItemMenuBorderOffsets[type];
        sprite.halfScreenX = g_iconMenuPosition.x + x + 83.0f;
        sprite.halfScreenY = SHEN_FMA(40.0f, ((float)(g_inventoryPageCount)), g_iconMenuPosition.y + 72.5f);
        if (type == 4 || type == 0)
            sprite.halfScreenY -= 11.0f;
        AdjustDefaultScreenSpace(&sprite);
        x += kItemMenuBorderOffsets[type];
    }
}
    if (g_inventorySlotsPerPage < 11) {
        x = 0.0f;
        { int16_t column = 0;
for (; column <= g_inventorySlotsPerPage; ++column) {
            const int16_t type = !column ? 0 : column == 1 ? 1 : column == g_inventorySlotsPerPage - 1 ? 3 : column == g_inventorySlotsPerPage ? 4 : 2;
            sprite = g_iconItemMenuSprites[kItemMenuBottomBorder[type]];
            sprite.flags14 = 0x300;
            x += kItemMenuBorderOffsets[type];
            sprite.halfScreenX = g_iconMenuPosition.x + x + 83.0f;
            sprite.halfScreenY = SHEN_FMA(40.0f, ((float)(g_inventoryPageCount)), g_iconMenuPosition.y + 122.5f);
            if (type == 0 || type == 4)
                sprite.halfScreenY -= 11.0f;
            AdjustDefaultScreenSpace(&sprite);
            x += kItemMenuBorderOffsets[type];
        }
}
    }

}
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kItemMenuBorderOffsets[10] = {16, 20, 20, 20, 10, 20, 20, 20, 16, 16};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint8_t kItemMenuBottomBorder[5] = {4, 3, 2, 1, 0};
#endif
