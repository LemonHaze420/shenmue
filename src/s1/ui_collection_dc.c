#include "shenmue_dc.h"

#define ENUM_VALUE(type, name) name
#define COLLECTION_PHASE_RENAMED(name) CollectionGridPhase_##name
#include "s1/ui_collection_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/ui_dc.h"
#include "s1/render_callbacks_dc.h"
#include <stdio.h>
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/item_catalog_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/player_control_dc.h"
#include "platform/dc/ninja_dc.h"
#include "s1/ui_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/render_callbacks_dc.h"
#include <stdio.h>
#endif

void CollectionGrid_ReleaseLabelSurface(int16_t *surface);
void CollectionGrid_SetItemLabel(int16_t *surface, int16_t item);

typedef struct CollectionOwnedState {
    const uint8_t *counts;
    SHEN_CONST OwnedItemCatalogEntry *catalog;
    const CollectionGridOperations *operations;
    int16_t baseCatalogId;
    int8_t mode;
    int8_t savedHelpToken;
    uint8_t savedButtonPrompt;
} CollectionOwnedState;

void CollectionGrid_SelectOwnedPage(CollectionOwnedState *state, int32_t page);
void CollectionGrid_ReleaseFrameLabel();
bool CollectionGrid_Open(int8_t cassette);
int32_t CountCollectionItems();

CollectionGridPhase g_collectionGridPhase;
CollectionGridFrame g_collectionGridFrame;
IconMenuPosition g_collectionGridPanel;
CollectionOwnedState g_collectionOwned;
float g_collectionGridTargetX;
int16_t g_collectionPageEntryCount;
int16_t g_collectionOwnedEntryCount;
int8_t g_collectionOwnedPage;
int8_t g_collectionOwnedPageCount;
uint32_t g_collectionGridDirty;
uint32_t g_collectionCursorPulse;
uint8_t g_collectionCursorPulseRising;
ScreenSpaceParams g_collectionCursorSprite = SHEN_ZERO;
ScreenSpaceParams g_collectionLabelSprite;
ScreenSpaceParams g_collectionInfoSprite = SHEN_ZERO;
ScreenSpaceParams g_collectionCassetteSprite;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
extern ScreenSpaceParams g_itemPopupIcon;
#else
float g_itemInfoPopupDepth = SHEN_ZERO;
uint16_t g_itemInfoPopupParameter = SHEN_ZERO;
#endif
SHEN_ARRAY(ScreenSpaceParams, 4, g_collectionBorderSprites) = SHEN_ZERO;
OriginalStrip g_collectionTileStrip;
OriginalStrip g_collectionEdgeStrip;


#if !SHENMUE_IS_DC || SHENMUE_IS_S1

void InitScreenSpaceParams(ScreenSpaceParams *params);

void ICIS_Init() {
    ScreenSpaceParams *sprite;
    int16_t *surface;
    int32_t count;
    int16_t surfaces[4] = {253, 254, 255, 256};
    g_iconMenuPosition.x = -672.0f;
    g_iconMenuPosition.y = 55.0f;
    g_iconMenuPosition.speed = 1.0f;
    g_iconMenuPosition.retained0c = 0.0f;
    g_itemInfoPopupParameter = 4;
    g_itemInfoPopupDepth = 3.0f;
    g_itemInfoPopupSurface = -1;
    InitScreenSpaceParams(&g_collectionCursorSprite);
    g_collectionCursorSprite.pvrSurfaceIndex = 252;
    g_collectionCursorSprite.depthOrScale = 4.0f;
    g_collectionCursorSprite.scaledWidth = 38;
    g_collectionCursorSprite.scaledHeight = 38;
    g_collectionLabelSprite.pvrSurfaceIndex = -1;
    g_collectionLabelSprite.halfScreenX = g_iconMenuPosition.x;
    g_collectionLabelSprite.halfScreenY = g_iconMenuPosition.y;
    g_collectionLabelSprite.positionScaleX = 1.0f;
    g_collectionLabelSprite.positionScaleY = 1.0f;
    g_collectionLabelSprite.scaledWidth = 512;
    g_collectionLabelSprite.scaledHeight = 32;
    g_collectionLabelSprite.flags14 = 0;
    g_collectionLabelSprite.alignmentType = 5;
    g_collectionLabelSprite.angle = 0;
    g_collectionLabelSprite.depthOrScale = 3.0f;
    for (sprite = g_collectionBorderSprites, surface = surfaces, count = 4; count; --count, ++sprite) {
        InitScreenSpaceParams(sprite);
        if (*surface == 254) {
            sprite->scaledWidth = 40;
            sprite->scaledHeight = 16;
        }
        sprite->depthOrScale = 5.0f;
        sprite->pvrSurfaceIndex = *surface++;
    }
    InitScreenSpaceParams(&g_itemPopupIcon);
    g_itemPopupIcon.depthOrScale = 5.0f;
    InitScreenSpaceParams(&g_collectionInfoSprite);
    g_collectionInfoSprite.depthOrScale = 3.0f;
    g_collectionInfoSprite.scaledWidth = 80;
    g_collectionInfoSprite.scaledHeight = 40;
    g_collectionInfoSprite.pvrSurfaceIndex = 275;
    g_collectionTileStrip.flags = 0;
    g_collectionTileStrip.corner0 = 0xffffffffU;
    g_collectionTileStrip.vertexCount = 0;
    g_collectionTileStrip.normalizedX2 = 0.0f;
    g_collectionTileStrip.normalizedY1 = 0.0f;
    g_collectionTileStrip.normalizedX3 = 1.0f;
    g_collectionTileStrip.normalizedY2 = 1.0f;
    g_collectionTileStrip.normalizedY3 = 0.0f;
    g_collectionTileStrip.flags |= 0x400;
    g_collectionTileStrip.normalizedY1 = ((float)(kIconSpriteFrames[257].u0)) * 0.125f;
    g_collectionTileStrip.normalizedX2 = ((float)(kIconSpriteFrames[257].v0)) * 0.125f;
    g_collectionTileStrip.normalizedY2 = ((float)(kIconSpriteFrames[257].u1)) * 0.125f;
    g_collectionTileStrip.normalizedX3 = ((float)(kIconSpriteFrames[257].v1)) * 0.125f;
    g_collectionEdgeStrip.flags = 0;
    g_collectionEdgeStrip.corner0 = 0xffffffffU;
    g_collectionEdgeStrip.vertexCount = 0;
    g_collectionEdgeStrip.normalizedX2 = 0.0f;
    g_collectionEdgeStrip.normalizedY1 = 0.0f;
    g_collectionEdgeStrip.normalizedX3 = 1.0f;
    g_collectionEdgeStrip.normalizedY2 = 1.0f;
    g_collectionEdgeStrip.normalizedY3 = 0.0f;
    g_collectionEdgeStrip.normalizedY1 = ((float)(kIconSpriteFrames[254].u0)) * 0.125f;
    g_collectionEdgeStrip.normalizedX2 = ((float)(kIconSpriteFrames[254].v0)) * 0.125f;
    g_collectionEdgeStrip.normalizedY2 = ((float)(kIconSpriteFrames[254].u1)) * 0.125f;
    g_collectionEdgeStrip.normalizedX3 = ((float)(kIconSpriteFrames[254].v1)) * 0.125f;
}

#endif

void CollectionGrid_Reset() {
    g_collectionGridPhase = COLLECTION_PHASE_RENAMED(Inactive);
    g_collectionGridPanel.x = -672.0f;
    g_collectionGridPanel.y = 214.0f;
    g_collectionGridPanel.speed = 1.0f;
    g_collectionGridPanel.retained0c = 0.0f;
    g_collectionGridPanel.depth = 4.0f;
    g_collectionGridPanel.retained16 = 4;
    g_collectionGridFrame.labelSurface = -1;
    g_collectionGridFrame.depth = 4.0f;
    g_collectionGridFrame.selectedRow = 0;
    g_collectionGridFrame.selectedColumn = 0;
    g_collectionGridFrame.rows = 7;
    g_collectionGridFrame.columns = 12;
    g_collectionGridFrame.selectedStackCount = 0;
    g_collectionGridTargetX = 60.0f;
    g_collectionGridDirty = 0;
    g_collectionOwnedEntryCount = 0;
    g_collectionCursorPulse = 0;
    g_collectionCursorPulseRising = 1;
    g_collectionOwned.counts = nullptr;
    g_collectionOwned.catalog = nullptr;
    g_collectionOwned.operations = nullptr;
    InitScreenSpaceParams(&g_collectionCassetteSprite);
    g_collectionCassetteSprite.depthOrScale = g_collectionGridPanel.depth;
}

bool CollectionGrid_IsActive() {
    if (g_collectionGridPhase)
        return true;
    return false;
}

void CollectionGrid_ResetForConversation() {
    if (CollectionGrid_IsActive()) {
        CollectionGrid_ReleaseFrameLabel();
        CollectionGrid_Reset();
    }
}


#if !SHENMUE_IS_DC || SHENMUE_IS_S1

bool CollectionGrid_Open(int8_t cassette) {
    g_collectionOwned.mode = cassette;
    switch (g_collectionOwned.mode) {
    case 0:
        if (!((int16_t)(CountCollectionItems())))
            return false;
        g_collectionOwned.operations = &g_collectionOwnedOperations;
        break;
    case 1:
        if (!((int16_t)(CountOwnedCassetteTapes())))
            return false;
        g_collectionOwned.operations = &g_collectionCassetteOperations;
        break;
    }
    g_collectionGridPhase = ENUM_VALUE(CollectionGridPhase, OpenInit);
    return true;
}

bool CollectionGrid_Tick() {
    bool closed = false;
    float hidden = -660.0f;
    CollectionGridFrame *frame = &g_collectionGridFrame;
    switch (g_collectionGridPhase) {
    case COLLECTION_PHASE_RENAMED(Inactive):
        break;
    case ENUM_VALUE(CollectionGridPhase, OpenInit):
        g_collectionOwned.operations->initPage();
        g_collectionGridPhase = ENUM_VALUE(CollectionGridPhase, SlidingIn);
        g_collectionGridDirty = 1;
        frame->selectedColumn = 0;
        frame->selectedRow = 0;
        g_collectionGridPanel.x = hidden;
        g_collectionOwned.operations->refreshSelectionLabel();
        g_collectionOwned.savedHelpToken = ((int8_t)(UI_GetDefaultHelp(1)));
        g_collectionOwned.savedButtonPrompt = ((uint8_t)(UI_GetDefaultHelp(0)));
        UI_SetDefaultHelp(kCollectionHelpTokens[g_collectionOwned.mode], 0);
        frame->rows = ((int8_t)(g_collectionPageEntryCount / frame->columns));
        if (g_collectionPageEntryCount % frame->columns)
            frame->rows = ((int8_t)(frame->rows + 1));
        g_collectionGridPanel.y = -((float)(frame->rows * 20)) + 214.0f;
        if (!g_collectionOwned.mode)
            g_collectionGridTargetX = 60.0f;
        else
            g_collectionGridTargetX = 160.0f;
        break;
    case ENUM_VALUE(CollectionGridPhase, SlidingIn):
        if (!(g_pauseActiveState & 2)) {
            if (((uint8_t)(UI_IconSlideIn(&g_collectionGridPanel, g_collectionGridTargetX))))
                g_collectionGridPhase = COLLECTION_PHASE_RENAMED(Active);
        }
        break;
    case COLLECTION_PHASE_RENAMED(Active):
        CollectionGrid_HandleInput();
        break;
    case ENUM_VALUE(CollectionGridPhase, PageSlideOut):
        if (((uint8_t)(UI_IconSlideOut(&g_collectionGridPanel, hidden)))) {
            g_collectionGridPanel.x = hidden;
            g_collectionGridPhase = ENUM_VALUE(CollectionGridPhase, PageSlideIn);
            CollectionGrid_SelectOwnedPage(&g_collectionOwned, g_collectionOwnedPage);
            frame->selectedRow = 0;
            frame->selectedColumn = 0;
            g_collectionOwned.operations->refreshSelectionLabel();
            frame->rows = ((int8_t)(g_collectionPageEntryCount / frame->columns));
            if (g_collectionPageEntryCount % frame->columns)
                frame->rows = ((int8_t)(frame->rows + 1));
            g_collectionGridPanel.y = -((float)(frame->rows * 20)) + 214.0f;
            if (g_collectionOwnedPage)
                SICN_SetUiStateBits(0x127, 1);
            else
                SICN_SetUiStateBits(0x67, 1);
        }
        break;
    case ENUM_VALUE(CollectionGridPhase, PageSlideIn):
        if (((uint8_t)(UI_IconSlideIn(&g_collectionGridPanel, g_collectionGridTargetX)))) {
            g_collectionGridPanel.x = 60.0f;
            g_collectionGridPhase = COLLECTION_PHASE_RENAMED(Active);
        }
        break;
    case ENUM_VALUE(CollectionGridPhase, WaitingPreviewClose):
        if (!(g_sharedItemLookState.state ? 1 : 0)) {
            g_collectionGridPhase = COLLECTION_PHASE_RENAMED(Active);
            g_collectionGridDirty = 1;
        }
        break;
    case COLLECTION_PHASE_RENAMED(Closing):
        if (!(g_pauseActiveState & 2)) {
            if (((uint16_t)(UI_GetCachedInput(1))) & 0x200) {
                CollectionGrid_Close();
                g_iconMenuCloseRequested = 1;
                closed = true;
            } else if (((uint8_t)(UI_IconSlideOut(&g_collectionGridPanel, hidden)))) {
                CollectionGrid_Close();
                closed = true;
            }
        }
        break;
    }
    if (g_collectionGridDirty)
        SubmitRenderCallback(((RenderCallback)(CollectionGrid_Draw)), nullptr);
    return closed;
}

void CollectionGrid_HandleInput() {
    CollectionOwnedState *owned = &g_collectionOwned;
    const uint16_t input = ((uint16_t)(UI_GetCachedInput(1)));
    if (input & 0x200U) {
        g_collectionGridPhase = COLLECTION_PHASE_RENAMED(Closing);
        shenExecuteAICACommand(0x100ab, 0, 0);
    } else if (input & 0x402U) {
        const int16_t item = owned->operations->getPreviewId();
        if (item != -1) {
            g_collectionGridDirty = 0;
            g_collectionGridPhase = ENUM_VALUE(CollectionGridPhase, WaitingPreviewClose);
            Load3DCassetteModelForInventory(item, owned->mode);
            shenExecuteAICACommand(0x500ab, 0, 0);
        }
    } else if ((!owned->operations->handleInput || !owned->operations->handleInput(input)) &&
               CollectionGrid_MoveCursor(&g_collectionGridFrame, input, g_collectionPageEntryCount)) {
        owned->operations->refreshSelectionLabel();
        shenExecuteAICACommand(0x500ab, 0, 0);
    }
}

void CollectionGrid_Draw() {
    CollectionGridFrame *frame;
    ScreenSpaceParams *cursor;
    if (!g_framePresentationPermission || !g_collectionOwned.operations->drawPage)
        return;
    g_collectionOwned.operations->drawPage();
    frame = &(g_collectionGridFrame);
    cursor = &(g_collectionCursorSprite);
    cursor->halfScreenX = (g_collectionGridPanel.x + ((float)(frame->selectedColumn * 40))) + 35.0f;
    cursor->halfScreenY = (g_collectionGridPanel.y + ((float)(frame->selectedRow * 40))) + 24.0f;
    cursor->depthOrScale = g_collectionGridPanel.depth + 2.0f;
    AdjustScreenSpaceWithParams(&(*cursor), g_collectionCursorPulse & 0xffffffU, 0);
    if (!g_pauseActiveState) {
        if (!g_collectionCursorPulseRising) {
            g_collectionCursorPulse += 0xfafafafbU;
            if (g_collectionCursorPulse < 0x05050506U) {
                g_collectionCursorPulseRising = 1;
                g_collectionCursorPulse = 0;
            }
        } else {
            g_collectionCursorPulse += 0x05050505U;
            if (g_collectionCursorPulse > 0x4f4f4f4eU) {
                g_collectionCursorPulseRising = 0;
                g_collectionCursorPulse = 0x4f4f4f4fU;
            }
        }
    }
    frame->x = g_collectionGridPanel.x;
    frame->y = g_collectionGridPanel.y;
    CollectionGrid_DrawFrame();
}

void CollectionGrid_Close() {
    CollectionOwnedState *owned = &g_collectionOwned;
    g_collectionGridPhase = COLLECTION_PHASE_RENAMED(Inactive);
    CollectionGrid_ReleaseFrameLabel();
    g_collectionGridDirty = 0;
    g_collectionGridPanel.x = -660.0f;
    owned->operations = nullptr;
    UI_SetDefaultHelp(owned->savedHelpToken, owned->savedButtonPrompt);
    SICN_SetUiStateBits(0x27, 1);
}

bool CollectionGrid_MoveCursor(CollectionGridFrame *frame, uint16_t input, int16_t count) {
    int8_t previousColumn;
    int8_t previousRow;
    uint16_t directions;
    if (!frame)
        return false;
    directions = input;
    previousRow = frame->selectedRow;
    previousColumn = frame->selectedColumn;
    if (count <= 1)
        directions = 0;
    if (count <= frame->columns)
        directions &= 0xcfff;
    if (frame->selectedRow * frame->columns + frame->selectedColumn == count - 1 && frame->selectedColumn == 0)
        directions &= 0x3fff;
    if (directions & 0xf000) {
        if (directions & 0x4000) {
            frame->selectedColumn--;
            if (frame->selectedColumn < 0)
                frame->selectedColumn = ((int8_t)(frame->columns - 1));
        } else if (directions & 0x8000) {
            frame->selectedColumn++;
            if (frame->selectedRow * frame->columns + frame->selectedColumn >= count)
                frame->selectedColumn = 0;
            if (frame->selectedColumn >= frame->columns)
                frame->selectedColumn = 0;
        }
        if (directions & 0x1000) {
            frame->selectedRow--;
            if (frame->selectedRow < 0) {
                frame->selectedRow = 0;
                if (frame->selectedRow * frame->columns + frame->selectedColumn < count) {
                    do {
                        frame->selectedRow++;
                    } while (frame->selectedRow * frame->columns + frame->selectedColumn < count);
                }
                frame->selectedRow--;
            }
        } else if (directions & 0x2000) {
            if (count - frame->selectedRow * frame->columns - frame->selectedColumn <= frame->columns) {
                frame->selectedRow = 0;
            } else {
                frame->selectedRow++;
                if (frame->selectedRow >= frame->rows)
                    frame->selectedRow = 0;
                if (frame->selectedRow * frame->columns + frame->selectedColumn >= count)
                    frame->selectedRow = 0;
            }
        }
        if (frame->selectedRow * frame->columns + frame->selectedColumn >= count) {
            if (frame->selectedRow * frame->columns > count) {
                do {
                    if (--frame->selectedRow <= 0) {
                        frame->selectedRow = 0;
                        break;
                    }
                } while (frame->selectedRow * frame->columns > count);
            }
            frame->selectedColumn = ((int8_t)(count - frame->selectedRow * frame->columns - 1));
        }
    }
    if (previousColumn != frame->selectedColumn || previousRow != frame->selectedRow)
        return true;
    return false;
}

void CollectionGrid_RefreshOwnedLabel() {
    CollectionGrid_SetItemLabel(&(g_collectionGridFrame.labelSurface), CollectionGrid_GetOwnedPreviewId());
}

void CollectionGrid_RefreshCassetteLabel() {
    const int16_t id = CollectionGrid_GetCassettePreviewId();
    if (id != -1) {
        const CassetteCatalogEntry *volatile entry = &g_cassetteCatalog[id];
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
        CollectionGrid_RefreshLabelSurface(&(g_collectionGridFrame.labelSurface), entry->entry.cassetteNameId, 0);
#else
        CollectionGrid_RefreshLabelSurface(&(g_collectionGridFrame.labelSurface), entry->entry.cassetteNameId);
#endif
    }
}

void CollectionGrid_ReleaseFrameLabel() {
    if (g_collectionGridFrame.labelSurface != -1) {
        ReleaseSpriteTexture(g_collectionGridFrame.labelSurface);
        g_collectionGridFrame.labelSurface = -1;
    }
}

void CollectionGrid_InitOwnedPage() {
    g_collectionOwnedEntryCount = 0;
    g_collectionOwnedEntryCount = CountCollectionItems();
    g_collectionGridFrame.rows = 7;
    g_collectionGridFrame.columns = 12;
    g_collectionOwnedPage = 0;
    g_collectionOwnedPageCount = ((int8_t)(g_collectionOwnedEntryCount / 84));
    if (g_collectionOwnedEntryCount % 84)
        g_collectionOwnedPageCount = ((int8_t)(g_collectionOwnedPageCount + 1));
    CollectionGrid_SelectOwnedPage(&g_collectionOwned, g_collectionOwnedPage);
    SICN_SetUiStateBits(g_collectionOwnedPageCount >= 2 ? 0x67 : 0x27, 1);
}

void CollectionGrid_InitCassettePage() {
    g_collectionGridFrame.rows = 4;
    g_collectionGridFrame.columns = 7;
    g_collectionPageEntryCount = 0;
    g_collectionPageEntryCount = ((int16_t)(CountOwnedCassetteTapes()));
    SICN_SetUiStateBits(0x27, 1);
}

bool CollectionGrid_HandleOwnedPageInput(uint16_t input) {
    const int8_t previous = g_collectionOwnedPage;
    if (input & 0x40) {
        if (--g_collectionOwnedPage < 0)
            g_collectionOwnedPage = 0;
    } else if (input & 0x80) {
        if (++g_collectionOwnedPage >= g_collectionOwnedPageCount)
            g_collectionOwnedPage = ((int8_t)(g_collectionOwnedPageCount - 1));
    }
    if (previous == g_collectionOwnedPage)
        return false;
    g_collectionGridPhase = ENUM_VALUE(CollectionGridPhase, PageSlideOut);
    return true;
}

void CollectionGrid_DrawOwnedPage() {
    const uint8_t *counts = g_collectionOwned.counts;
    SHEN_CONST OwnedItemCatalogEntry *catalog = g_collectionOwned.catalog;
    CollectionGridFrame *frame = &g_collectionGridFrame;
    int32_t id;
    CollectionGrid_DrawOwnedIcons(counts, 12, catalog, 256 - 84 * g_collectionOwnedPage, g_collectionGridPanel.x + 35.0f, g_collectionGridPanel.y + 24.0f,
        g_collectionGridPanel.depth, g_collectionPageEntryCount);
    id = CollectionGrid_GetOwnedPreviewId();
    if (((int16_t)(id)) >= 0)
        frame->selectedStackCount = g_playerStats.inventoryItemCounts67To234[((int16_t)(id)) - 67];
}

void CollectionGrid_DrawCassettePage() {
    int32_t remaining;
    register int16_t id;
    const CassetteCatalogEntry *catalog = g_cassetteCatalog;
    CollectionGridFrame *frame = &g_collectionGridFrame;
    register ScreenSpaceParams *sprite = &g_collectionCassetteSprite;
    const CassetteTapeState *tape = &g_playerStats.cassetteTapes[0];
    int32_t column = 0;
    int32_t row = 0;
    remaining = 32;
    do {
        if (((int8_t)(tape->id)) != -1) {
            sprite->pvrSurfaceIndex = catalog[((int8_t)(tape->id))].entry.iconIndex;
            sprite->halfScreenX = (g_collectionGridPanel.x + ((float)(column * 40))) + 35.0f;
            sprite->halfScreenY = (g_collectionGridPanel.y + ((float)(row * 40))) + 24.0f;
            AdjustDefaultScreenSpace(sprite);
            ++tape;
            if (++column >= 7) {
                ++row;
                column = 0;
            }
        }
    } while (--remaining);
    id = CollectionGrid_GetCassettePreviewId();
    if (id >= 0) {
        const CassetteTapeState *found = nullptr;
        if (id < 32)
            {
                register uint32_t entryIndex;
                for (entryIndex = 0; entryIndex < sizeof(g_playerStats.cassetteTapes) / sizeof((g_playerStats.cassetteTapes)[0]); ++entryIndex) {
                    const CassetteTapeState *entry = &(g_playerStats.cassetteTapes)[entryIndex];
                    if (((int8_t)(entry->id)) == id) {
                    found = entry;
                    break;
                }
                }
            }
        frame->selectedStackCount = found->count;
    }
}

int16_t CollectionGrid_GetOwnedPreviewId() {
    int32_t ordinal = 0;
    CollectionOwnedState *state = &g_collectionOwned;
    CollectionGridFrame *frame = &g_collectionGridFrame;
    const int32_t base = state->baseCatalogId;
    const uint8_t *counts = state->counts;
    int32_t offset = 0;
    const int32_t selected = frame->selectedRow * frame->columns + g_collectionGridFrame.selectedColumn;
    for (; offset < 168; ++offset, ++counts) {
        if (offset + base >= 235)
            break;
        if (*counts > 0) {
            if (ordinal == selected)
                return offset + base;
            ++ordinal;
        }
    }
    return -1;
}

int16_t CollectionGrid_GetCassettePreviewId() {
    const int16_t index = ((int16_t)(g_collectionGridFrame.selectedRow * g_collectionGridFrame.columns + g_collectionGridFrame.selectedColumn));
    if (index >= 0 && index < 32)
        return ((int8_t)(g_playerStats.cassetteTapes[index].id));
    return -1;
}

void CollectionGrid_SelectOwnedPage(CollectionOwnedState *state, int32_t page) {
    const uint8_t *counts = &g_playerStats.inventoryItemCounts67To234[0];
    SHEN_CONST OwnedItemCatalogEntry *catalog = &g_ownedItemCatalog[67];
    int32_t ordinal;
    int32_t offset;
    if (84 * (g_collectionOwnedPage + 1) >= g_collectionOwnedEntryCount)
        g_collectionPageEntryCount = ((int16_t)(g_collectionOwnedEntryCount - g_collectionOwnedPage * 84));
    else
        g_collectionPageEntryCount = 84;
    ordinal = 0;
    for (offset = 0; offset < 256; ++offset, ++counts, ++catalog) {
        if (*counts) {
            if (84 * page == ordinal) {
                state->counts = counts;
                state->catalog = catalog;
                state->baseCatalogId = ((int16_t)(offset + 67));
                break;
            }
            ++ordinal;
        }
    }
}

int32_t CountCollectionItems() {
    const uint8_t *item = g_playerStats.inventoryItemCounts67To234;
    int32_t count = 0;
    int32_t remaining = 256;
    do {
        if (*item++ > 0)
            ++count;
    } while (--remaining);
    return count;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
const CollectionGridOperations g_collectionOwnedOperations = {CollectionGrid_DrawOwnedPage, CollectionGrid_InitOwnedPage, CollectionGrid_HandleOwnedPageInput,
    CollectionGrid_RefreshOwnedLabel, CollectionGrid_GetOwnedPreviewId};
const CollectionGridOperations g_collectionCassetteOperations = {
    CollectionGrid_DrawCassettePage, CollectionGrid_InitCassettePage, nullptr, CollectionGrid_RefreshCassetteLabel, CollectionGrid_GetCassettePreviewId};


void CollectionGrid_DrawFrame() {
    float separator;
    float bottom;
    const CollectionGridFrame *frame = &(g_collectionGridFrame);
    const int8_t columns = frame->columns;
    const int8_t rows = frame->rows;
    const float depth = frame->depth;
    const float left = frame->x + 11.0f;
    const int32_t height = rows * 40;
    const float width = ((float)(columns * 40));
    CollectionGrid_DrawFrameFade(left + 4.0f, frame->y + 4.0f, width, ((float)(height + 48)), depth - 1.0f);
    CollectionGrid_DrawEdges(left, frame->y + 27.0f, depth, rows, columns);
    CollectionGrid_DrawTiles(left + 24.0f, frame->y + 24.0f, depth - 1.0f, columns, rows);
    CollectionGrid_DrawBorderRow(frame->x, frame->y, depth, columns, 1, 0);
    separator = frame->y + ((float)(height + 8));
    CollectionGrid_DrawBorderRow(frame->x, separator, depth, columns, 0, 0);
    bottom = separator + 48.0f;
    CollectionGrid_DrawBorderRow(frame->x, bottom, depth, columns, 1, 1);
    CollectionGrid_DrawTiles(left + 24.0f, bottom - 24.0f, depth - 1.0f, columns, 1);
    CollectionGrid_DrawEdges(left, bottom - 44.0f, depth, 1, columns);
    if (frame->labelSurface != -1) {
        ScreenSpaceParams *label = &(g_collectionLabelSprite);
        label->pvrSurfaceIndex = frame->labelSurface;
        label->halfScreenY = bottom - 24.0f;
        label->depthOrScale = depth;
        label->halfScreenX = ((float)(columns * 20 - 20)) + (left + 24.0f);
        AdjustScreenSpaceWithParams_0(&(*label), 0);
    }
    if (frame->selectedStackCount > 1)
        CollectionGrid_DrawStackCount((((width + left) + 8.0f) - 4.0f) - 8.0f, (bottom - 24.0f) + 4.0f, frame->selectedStackCount);
}
#endif



const SHEN_ARRAY(int8_t, 2, kCollectionHelpTokens) = {61, 62};


const SHEN_ARRAY(float, 4, kCollectionPanelMotion) = {-672.0f, 214.0f, 1.0f, 0.0f};

#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
void CollectionGrid_RefreshLabelSurface(int16_t *surface, const char *text, int32_t flags) {
    char buffer[64];
    CollectionGrid_ReleaseLabelSurface(surface);
#else
void CollectionGrid_RefreshLabelSurface(int16_t *surface, const char *text) {
    char buffer[64];
    int32_t flags;
    CollectionGrid_ReleaseLabelSurface(surface);
    *(&flags) = 0;
#endif
    sprintf(buffer, "%s", text);
    (*surface) = ((int16_t)(WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, buffer, 512,
        0xcccc, ((int16_t)(0xf000U)), flags)));
}

void CollectionGrid_SetItemLabel(int16_t *surface, int16_t item) {
    const char *text = nullptr;
    if (item < 235) {
        if (item != -1)
            text = g_ownedItemCatalog[item].itemNameId ? g_ownedItemCatalog[item].itemNameId : "ERROR";
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
        CollectionGrid_RefreshLabelSurface(surface, text, 0);
#else
        CollectionGrid_RefreshLabelSurface(surface, text);
#endif
    }
}

void CollectionGrid_ReleaseLabelSurface(int16_t *surface) {
    if ((*surface) != -1)
        ReleaseSpriteTexture((*surface));
    (*surface) = -1;
}

void CollectionGrid_DrawLabelSurface(const int16_t *surface, uint32_t color, float x, float y, float depth) {
    if ((*surface) != -1) {
        g_collectionLabelSprite.pvrSurfaceIndex = (*surface);
        g_collectionLabelSprite.halfScreenX = x;
        g_collectionLabelSprite.halfScreenY = y;
        g_collectionLabelSprite.depthOrScale = depth;
        AdjustScreenSpaceWithParams_0(&g_collectionLabelSprite, ((int32_t)(color)));
    }
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void *UI_LoadFile(const char *directory, const char *filename, int32_t token, uint32_t textureBytes) {
#if SHENMUE_DC_HOST
    return ReadFile(directory, filename, token);
#else
    int32_t enabled;
    uint32_t size;
    void *data;
    enabled = GetLoadingEnabled();
    SetLoadingEnabled(0);
    ReclaimLoadedModels();
    ReclaimActiveModels();
    if (enabled)
        navSkipNextCollisionCacheUpdate();
    size = shenOpenFile(directory, filename);
    if (size && !UI_FileExceedsMemory(textureBytes, size)) {
        data = HLib_AllocHeapMemBlock(size, token);
        if (data) {
            if (shenLoadFile(directory, filename, data, size)) {
                SetLoadingEnabled(enabled);
                if (enabled)
                    navSetLoadHold(1);
                return data;
            }
            HLib_FreeTaskDataDefault((TaskData *)data);
        }
    }
    SetLoadingEnabled(enabled);
    if (enabled)
        navSetLoadHold(1);
    return nullptr;
#endif
}

int32_t UI_FileExceedsMemory(uint32_t textureBytes, uint32_t fileBytes) {
    uint32_t total;
    uint32_t largest;
    uint32_t fragmented;
    KMUINT32 textureTotal;
    KMUINT32 textureLargest;
    int32_t heapTooSmall;
    int32_t textureTooSmall;
    HLib_GetHeapStats(&total, &largest, &fragmented);
    if (fileBytes + 32U > largest)
        heapTooSmall = 1;
    else
        heapTooSmall = 0;
    kmGetFreeTextureMem(&textureTotal, &textureLargest);
    if (textureBytes && textureBytes > textureLargest)
        textureTooSmall = 1;
    else
        textureTooSmall = 0;
    return heapTooSmall | textureTooSmall;
}
#endif
