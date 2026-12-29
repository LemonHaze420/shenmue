#if !defined(__cplusplus) && !defined(SHENMUE_S1_UI_COLLECTION_HPP)
#define SHENMUE_S1_UI_COLLECTION_HPP

#include "shenmue_dc.h"
#include "s1/screen_space_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

enum SHEN_ENUM_CLASS CollectionGridPhase SHEN_ENUM_BASE(int8_t) {
    CollectionGridPhase_Inactive = 0,
    OpenInit = 1,
    SlidingIn = 2,
    CollectionGridPhase_Active = 3,
    WaitingPreviewClose = 4,
    CollectionGridPhase_Closing = 6,
    PageSlideOut = 7,
    PageSlideIn = 8
};

struct CollectionGridFrame {
    float depth;
    float x;
    float y;
    int8_t selectedRow;
    int8_t selectedColumn;
    int8_t columns;
    int8_t rows;
    int16_t labelSurface;
    uint16_t selectedStackCount;
};

struct CollectionGridOperations {
    void (*drawPage)();
    void (*initPage)();
    bool (*handleInput)(uint16_t);
    void (*refreshSelectionLabel)();
    int16_t (*getPreviewId)();
};

extern const SHEN_ARRAY(int8_t, 2, kCollectionHelpTokens);
extern const SHEN_ARRAY(float, 4, kCollectionPanelMotion);

extern CollectionGridPhase g_collectionGridPhase;
extern const CollectionGridOperations *g_collectionGridOperations;
extern const CollectionGridOperations g_collectionOwnedOperations;
extern const CollectionGridOperations g_collectionCassetteOperations;
extern CollectionGridFrame g_collectionGridFrame;
extern SHEN_ARRAY(float, 4, g_collectionGridPanelMotion);
extern float g_collectionGridDepth;
extern float g_collectionGridTargetX;
extern uint16_t g_collectionGridPanelValue;
extern int8_t g_collectionGridMode;
extern int8_t g_collectionSavedHelpToken;
extern uint8_t g_collectionSavedButtonPrompt;
extern int16_t g_collectionPageEntryCount;
extern int16_t g_collectionOwnedEntryCount;
extern int8_t g_collectionOwnedPage;
extern int8_t g_collectionOwnedPageCount;
extern const uint8_t *g_collectionOwnedCounts;
extern SHEN_CONST OwnedItemCatalogEntry *g_collectionOwnedCatalog;
extern int16_t g_collectionOwnedBaseCatalogId;
extern uint32_t g_collectionGridDirty;
extern uint32_t g_collectionCursorPulse;
extern uint8_t g_collectionCursorPulseRising;
extern ScreenSpaceParams g_collectionCursorSprite;
extern ScreenSpaceParams g_collectionLabelSprite;
extern ScreenSpaceParams g_collectionInfoSprite;
extern ScreenSpaceParams g_collectionCassetteSprite;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#define g_itemInfoPopupDepth g_iconMenuPosition.depth
#define g_itemInfoPopupParameter g_iconMenuPosition.retained16
void CollectionGrid_DrawBorderRow(float x, float y, float depth, int32_t columns, int32_t outer, int32_t bottom);
void CollectionGrid_DrawTiles(float x, float y, float depth, int32_t columns, int32_t rows);
void CollectionGrid_DrawEdges(float x, float y, float depth, int32_t rows, int32_t columns);
#else
extern float g_itemInfoPopupDepth;
extern uint16_t g_itemInfoPopupParameter;
#endif
extern SHEN_ARRAY(ScreenSpaceParams, 4, g_collectionBorderSprites);
extern OriginalStrip g_collectionTileStrip;
extern OriginalStrip g_collectionEdgeStrip;

void ICIS_Init();
void CollectionGrid_Reset();
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void CollectionGrid_ResetForConversation();
#endif
bool CollectionGrid_Tick();
void CollectionGrid_HandleInput();
void CollectionGrid_Draw();
void CollectionGrid_Close();
bool CollectionGrid_MoveCursor(CollectionGridFrame *frame, uint16_t input, int16_t count);
void CollectionGrid_RefreshOwnedLabel();
void CollectionGrid_RefreshCassetteLabel();
void CollectionGrid_InitOwnedPage();
void CollectionGrid_InitCassettePage();
bool CollectionGrid_HandleOwnedPageInput(uint16_t input);
void CollectionGrid_DrawOwnedPage();
void CollectionGrid_DrawCassettePage();
int16_t CollectionGrid_GetOwnedPreviewId();
int16_t CollectionGrid_GetCassettePreviewId();
void CollectionGrid_SetOwnedPage(int32_t page);
void CollectionGrid_DrawFrame();
void CollectionGrid_DrawLabelSurface(const int16_t *surface, uint32_t color, float x, float y, float depth);
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
void CollectionGrid_RefreshLabelSurface(int16_t *surface, const char *text, int32_t flags);
#else
void CollectionGrid_RefreshLabelSurface(int16_t *surface, const char *text);
#endif
void CollectionGrid_DrawEdges_int32_t(float x, float y, int32_t rows, int32_t columns);
void CollectionGrid_DrawTiles_int32_t(float x, float y, int32_t columns, int32_t rows);
void CollectionGrid_DrawFrameFade(float x, float y, float width, float height, float depth);
void CollectionGrid_DrawOwnedIcons(
    SHEN_CONST uint8_t *counts, int32_t columns, SHEN_CONST OwnedItemCatalogEntry *catalog, int32_t count, float x, float y, float depth, int32_t maxEntries);
void CollectionGrid_DrawStackCount(float x, float y, uint16_t count);


bool Load3DCassetteModelForInventory(int16_t id, bool cassette);

#endif
