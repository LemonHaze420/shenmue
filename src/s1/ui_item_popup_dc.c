#include "shenmue_dc.h"
#include "s1/ui_inventory_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/player_stats_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/texture_loader_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/item_catalog_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/ui_collection_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"
#include "s1/render_callbacks_dc.h"
#include <stdio.h>
#include <string.h>
#endif

IconMenuPosition g_iconMenuPosition = SHEN_ZERO;
#if SHENMUE_IS_S1
#define g_itemPopupName g_collectionLabelSprite
#define g_itemPopupPhase g_itemInfoPopupPhase
#define g_itemPopupVisible g_itemInfoPopupVisible
uint8_t g_itemPopupNameLength = 0;
uint8_t g_itemPopupJinguruType = 0;
CVWKRuntimeSlot *g_itemPopupVoice = nullptr;
#else
ScreenSpaceParams g_itemPopupName = SHEN_ZERO;
uint8_t g_itemPopupPhase = 0;
uint8_t g_itemPopupVisible = 0;
int8_t g_iconOverlayMode = 0;
#endif
ScreenSpaceParams g_itemPopupIcon = SHEN_ZERO;
int8_t g_itemPopupFrames = 0;
#if SHENMUE_IS_S1
void UI_DrawItemInfoPopup(void *);
#else
#endif

#if SHENMUE_IS_DEMO

void UI_InitializeItemNameSprite() {
    g_itemPopupName.pvrSurfaceIndex = -1;
    g_itemPopupName.halfScreenX = 155.0f;
    g_itemPopupName.halfScreenY = 228.0f;
    g_itemPopupName.positionScaleX = 1.0f;
    g_itemPopupName.positionScaleY = 1.0f;
    g_itemPopupName.scaledWidth = 256;
    g_itemPopupName.scaledHeight = 32;
    g_itemPopupName.flags14 = 0;
    g_itemPopupName.alignmentType = 5;
    g_itemPopupName.angle = 0;
    g_itemPopupName.depthOrScale = 3.0f;
}

#if SHENMUE_IS_DEMO
void UI_NoOp_10() {
}
#endif

#endif

int32_t UI_IconSlideIn(IconMenuPosition *position, float target) {
    int32_t result = 0;
    float step = (target - position->x < 0.0f ? position->x - target : target - position->x) / 2.0f;
    if (step > 64.0f)
        position->speed *= 2.0f;
    else
        position->speed = step;
    if (position->speed < 1.0f)
        position->speed = 1.0f;
    else if (position->speed > 64.0f)
        position->speed = 64.0f;
    position->x += position->speed;
    if (!(position->x < target)) {
        position->x = target;
        result = 1;
    }
    return result;
}

int32_t UI_IconSlideOut(IconMenuPosition *position, float target) {
    int32_t result = 0;
    float step = (target - position->x < 0.0f ? position->x - target : target - position->x) / 2.0f;
    if (step > 64.0f)
        position->speed *= 2.0f;
    else
        position->speed = step;
    if (position->speed < 1.0f)
        position->speed = 1.0f;
    else if (position->speed > 64.0f)
        position->speed = 64.0f;
    position->x -= position->speed;
    if (position->x <= target) {
        position->x = target;
        result = 1;
    }
    return result;
}

#if SHENMUE_IS_S1
void UI_ICONStartItemInfoPopup(int16_t item) {
    const OwnedItemCatalogEntry *entry;
    char name[64];
    ScreenSpaceParams *icon = &(g_itemPopupIcon);
    icon->halfScreenX = -672.0f;
    icon->halfScreenY = 55.0f;
    g_itemPopupNameLength = 6;
    g_iconMenuPosition.x = -672.0f;
    g_iconMenuPosition.y = 340.0f;
    if (item >= kCassetteCatalogFirstItem) {
        const int32_t cassette = item - kCassetteCatalogFirstItem;
        if (cassette < 0 || cassette >= kCassetteCatalogCount)
            return;
        entry = &g_cassetteCatalog[cassette].entry;
        sprintf(name, "%s", entry->cassetteNameId);
        g_itemPopupJinguruType = 0;
    } else {
        if (item < 0 || item >= kOwnedItemCatalogCount)
            return;
        entry = &g_ownedItemCatalog[item];
        if (item == 5)
            g_itemPopupJinguruType = 1;
        else
            g_itemPopupJinguruType = 0;
        if (entry->itemNameId)
            sprintf(name, "%s", entry->itemNameId);
        else
            sprintf(name, "%s", "ERROR");
        if (strlen(name) >= 14)
            ++g_itemPopupNameLength;
    }
    icon->pvrSurfaceIndex = entry->iconIndex;
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    CollectionGrid_RefreshLabelSurface(&(g_itemInfoPopupSurface), name, 0);
#else
    CollectionGrid_RefreshLabelSurface(&(g_itemInfoPopupSurface), name);
#endif
    g_itemPopupPhase = 2;
    g_itemPopupVisible = 1;
    UI_ICONSetInputMode(6);
    UI_ICONSetSubmenuMode(7);
}
#else
void UI_ICONStartItemInfoPopup(int16_t item) {
    ScreenSpaceParams *icon = &(g_itemPopupIcon);
    icon->halfScreenX = -672.0f;
    icon->halfScreenY = 55.0f;
    icon->positionScaleX = 1.0f;
    icon->positionScaleY = 1.0f;
    icon->depthOrScale = 3.0f;
    icon->flags14 = 0;
    icon->angle = 0;
    {
const TrialItemCatalogEntry *entry = &(kTrialItemCatalog[item]);
    icon->pvrSurfaceIndex = ((int16_t)(entry->icon));
    icon->scaledWidth = 32;
    icon->scaledHeight = 32;
    icon->alignmentType = 5;
    g_iconMenuPosition.x = -672.0f;
    g_iconMenuPosition.y = 340.0f;
    {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    const char *const name = GetAreaJumpEnabled() && entry->alternateName ? entry->alternateName : entry->name;
    g_itemPopupName.pvrSurfaceIndex = ((int16_t)(WIND_CreateCenteredTextSurface(control->windTask, name, 256, 0xcccc, ((int16_t)(0xf000U)), 1)));
    g_itemPopupName.halfScreenX = g_iconMenuPosition.x + 115.0f;
    g_itemPopupName.halfScreenY = g_iconMenuPosition.y;
    g_itemPopupPhase = 2;
    g_itemPopupVisible = 1;

}

}
}
#endif

#if SHENMUE_IS_S1
void CollectionGrid_ReleaseLabelSurface(int16_t *surface);

int32_t UI_ICONAdvanceItemInfoPopup() {
    int32_t complete = 0;
    switch (g_itemPopupPhase) {
    case 0:
        break;
    case 2:
        g_itemPopupPhase = 1;
        shenExecuteAICACommand(0x400abU, 0, 0);
        if (g_itemPopupJinguruType)
            g_itemPopupVoice = CVWK_OpenVoiceWithFlags("JINGURU02", 1);
        else
            g_itemPopupVoice = CVWK_OpenVoiceWithFlags("JINGURU01", 1);
        break;
    case 1:
        if (UI_IconSlideIn(&g_iconMenuPosition, 50.0f))
            g_itemPopupPhase = 3;
        break;
    case 3:
        if (++g_itemPopupFrames >= 30 && !CVWK_IsSlotActive(g_itemPopupVoice)) {
            g_itemPopupPhase = 4;
            g_itemPopupFrames = 0;
        }
        break;
    case 4:
        if (UI_IconSlideOut(&g_iconMenuPosition, -672.0f))
            g_itemPopupPhase = 5;
        break;
    case 5:
        complete = 1;
        g_itemPopupPhase = 0;
        g_iconMenuPosition.x = -672.0f;
        g_iconMenuPosition.y = 55.0f;
        CollectionGrid_ReleaseLabelSurface(&(g_itemInfoPopupSurface));
        g_itemPopupVisible = 0;
        UI_ICONSetSubmenuMode(0);
        UI_ICONSetInputMode(7);
        break;
    default:
        g_itemPopupPhase = 5;
        break;
    }
    if (g_itemPopupVisible && g_itemInfoPopupSurface != -1)
        SubmitRenderCallback(UI_DrawItemInfoPopup, nullptr);
    return complete;
}
#else
int32_t UI_ICONAdvanceItemInfoPopup() {
    int32_t complete = 0;
    switch (g_itemPopupPhase) {
    case 0:
        break;
    case 1:
        if (UI_IconSlideIn(&g_iconMenuPosition, 50.0f))
            g_itemPopupPhase = 3;
        break;
    case 2:
        g_uiInputMode = 6;
        UI_ICONSetSubmenuMode(7);
        g_itemPopupPhase = 1;
        shenExecuteAICACommand(0x400abU, 0, 0);
        break;
    case 3:
        g_itemPopupFrames = ((int8_t)(g_itemPopupFrames + 1));
        if (g_itemPopupFrames > 29
        ) {
            g_itemPopupPhase = 4;
            g_itemPopupFrames = 0;
        }
        break;
    case 4:
        if (UI_IconSlideOut(&g_iconMenuPosition, -672.0f))
            g_itemPopupPhase = 5;
        break;
    case 5:
        g_itemPopupPhase = 0;
        g_iconMenuPosition.x = -672.0f;
        g_iconMenuPosition.y = 55.0f;
        complete = 1;
        if (g_itemPopupName.pvrSurfaceIndex != -1)
            ReleaseSpriteTexture(g_itemPopupName.pvrSurfaceIndex);
        g_itemPopupName.pvrSurfaceIndex = -1;
        g_itemPopupVisible = 0;
        UI_ICONSetSubmenuMode(0);
        g_uiInputMode = 7;
        break;
    }
    if (g_itemPopupVisible && g_itemPopupName.pvrSurfaceIndex != -1)
        UI_DrawItemInfoPopup();
    return complete;
}
#endif

#if SHENMUE_IS_S1
int32_t UI_ICONIsItemInfoPopupActive() {
    if (g_itemInfoPopupPhase)
        return 1;
    return 0;
}
#endif

#if SHENMUE_IS_DEMO

void UI_ICONResetItemInfoPopup() {
    if (((uint8_t)(UI_GetInputMode())) != 6)
        return;
    g_itemPopupPhase = 0;
    g_iconMenuPosition.x = -672.0f;
    g_iconMenuPosition.y = 55.0f;
    if (g_itemPopupName.pvrSurfaceIndex != -1)
        ReleaseSpriteTexture(g_itemPopupName.pvrSurfaceIndex);
    g_itemPopupName.pvrSurfaceIndex = -1;
    g_itemPopupVisible = 0;
    UI_ICONSetSubmenuMode(0);
    g_uiInputMode = 7;
}

#endif

#if SHENMUE_IS_S1
void UI_DrawItemInfoPopup(void *unused) {
#else
void UI_DrawItemInfoPopup() {
#endif
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    enum { nameOffset = 40 };
#else
    enum { nameOffset = 50 };
    if (!g_framePresentationPermission)
        return;
#endif
    g_itemPopupIcon.halfScreenX = g_iconMenuPosition.x;
    g_itemPopupIcon.halfScreenY = g_iconMenuPosition.y;
    AdjustDefaultScreenSpace(&g_itemPopupIcon);
    g_itemPopupIcon.halfScreenX += -33.0f;
#if defined(SHENMUE_S1_SHC)
    UI_DrawIconFrame(g_itemPopupIcon.halfScreenX, (&g_iconMenuPosition)->y + -25.0f, 3.0f, (int8_t)g_itemPopupNameLength);
    CollectionGrid_DrawLabelSurface(&g_itemInfoPopupSurface, 0xff000000U,
        g_itemPopupIcon.halfScreenX + (float)(((int8_t)g_itemPopupNameLength - 1) * 20) + nameOffset, (&g_iconMenuPosition)->y, 3.0f);
#else
    UI_DrawIconFrame(g_itemPopupIcon.halfScreenX, g_iconMenuPosition.y - 25.0f, 3.0f, g_itemPopupNameLength);
    g_itemPopupName.halfScreenX = g_itemPopupIcon.halfScreenX + ((float)((g_itemPopupNameLength - 1) * 20)) + 50.0f;
    g_itemPopupName.halfScreenY = g_iconMenuPosition.y;
    g_itemPopupName.depthOrScale = 3.0f;
    g_itemPopupName.pvrSurfaceIndex = g_itemInfoPopupSurface;
    if (g_itemInfoPopupSurface != -1)
        AdjustScreenSpaceWithParams_0(&g_itemPopupName, ((int32_t)(0xff000000U)));
#endif
#else
    g_itemPopupIcon.halfScreenX = g_iconMenuPosition.x;
    g_itemPopupIcon.halfScreenY = g_iconMenuPosition.y;
    g_itemPopupName.halfScreenX = g_itemPopupIcon.halfScreenX + 115.0f;
    g_itemPopupName.halfScreenY = g_itemPopupIcon.halfScreenY;
    AdjustDefaultScreenSpace(&g_itemPopupIcon);
    UI_DrawIconFrame(g_itemPopupIcon.halfScreenX - 15.0f, g_itemPopupIcon.halfScreenY - 15.0f, 3.0f, 7);
    DrawScreenSpaceSprite(&g_itemPopupName);
#endif
}

#if SHENMUE_IS_DEMO
void UI_DrawIconFrame(float x, float y, float depth, int32_t segments) {
    constexpr int16_t sprites[5] = {1, 2, 3, 4, 5};
    constexpr int16_t widths[5] = {32, 40, 40, 40, 32};
    constexpr int16_t heights[5] = {32, 16, 16, 16, 32};
    ScreenSpaceParams sprite;
    sprite.positionScaleX = 1.0f;
    sprite.positionScaleY = 1.0f;
    sprite.angle = 0;
    sprite.flags14 = 0;
    sprite.depthOrScale = depth;
    sprite.alignmentType = 5;
    { int8_t index = 0;
for (; index <= segments; ++index) {
        float column;
        const int32_t part = index == 0 ? 0 : index == 1 ? 1 : index == segments - 1 ? 3 : index == segments ? 4 : 2;
        sprite.pvrSurfaceIndex = sprites[part];
        sprite.scaledWidth = widths[part];
        sprite.scaledHeight = heights[part];
        sprite.depthOrScale = depth;
        column = x + ((float)(index * 32));
        sprite.halfScreenX = column;
        sprite.halfScreenY = index == 0 || index == segments ? y : y - 11.0f;
        sprite.flags14 = 0;
        AdjustDefaultScreenSpace(&sprite);
        sprite.flags14 = 0x300;
        sprite.halfScreenY = index == 0 || index == segments ? y + 32.0f : y + 43.0f;
        sprite.halfScreenX = x + ((float)((segments - index) * 32));
        AdjustDefaultScreenSpace(&sprite);
        sprite.pvrSurfaceIndex = 11;
        sprite.scaledWidth = 32;
        sprite.scaledHeight = 54;
        sprite.halfScreenY = y + 16.0f;
        sprite.halfScreenX = column;
        sprite.depthOrScale = depth - 2.0f;
        AdjustDefaultScreenSpace(&sprite);
    }
}
    {
OriginalStrip fill;
    fill.flags = 8;
    fill.corner0 = 0x05000020U;
    fill.corner1 = 0x05000020U;
    fill.corner2 = 0xbf000000U;
    fill.corner3 = 0xbf000000U;
    fill.vertexCount = 0;
    fill.normalizedY1 = 0.0f;
    fill.normalizedX2 = 0.0f;
    fill.normalizedY2 = 1.0f;
    fill.normalizedX3 = 1.0f;
    fill.normalizedY3 = 0.0f;
    PlaceScreenQuad(&fill, 4, ((int32_t)(x - 11.0f)), ((int32_t)(y + 16.0f)), ((int32_t)(32.0f * ((float)(segments + 1)) - 12.0f)), 54);
    fill.flags |= 0x400U;
    DrawOriginalStrip(&fill, depth - 1.0f);
}
}
#endif

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const TrialItemCatalogEntry kTrialItemCatalog[49] = {{ 0x40,
                                                                          0x0,
                                                                          "\x4d\x4d\x41\x30\x32\x30\x31\x47\x2e\x4d\x54\x35",
                                                                          {0x4000U, 0x400cccccU, 0x3fb33333U, 0x404cccccU, 0x0U},
                                                                          "\xa5\xe1\xa5\xe2\xc4\xa2",
                                                                          "\xa5\xe1\xa5\xe2\xa4\xc1\xa4\xe7\xa4\xa6"},
    { 0x42,
         0x0,
         "\x50\x4e\x58\x30\x32\x48\x49\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f333333U, 0x3e999999U, 0x3f733333U, 0x1U},
         "\xcb\xb1\xd1\xe0\xb6\xc0",
         nullptr},
    { 0x46,
         0x0,
         "\x54\x55\x42\x30\x32\x30\x31\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3fa33333U, 0x3f399999U, 0x40000000U, 0x1U},
         "\xc5\xe1\xa4\xce\xc4\xd7",
         nullptr},
    { 0x52,
         0x0,
         "\x48\x4f\x55\x53\x37\x30\x32\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f999999U, 0x3f4cccccU, 0x40000000U, 0x1U},
         "\xcc\xaf\xcc\xf4",
         nullptr},
    { 0x53,
         0x0,
         "\x48\x41\x54\x53\x37\x30\x32\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f999999U, 0x3f4cccccU, 0x40000000U, 0x1U},
         "\xb4\xf1\xcc\xf4",
         nullptr},
    { 0x54,
         0x0,
         nullptr,
         {0x0U, 0x3f800000U, 0x0U, 0x41200000U, 0x0U},
         "\xc1\xb4\xb5\xbb\xb4\xac\xca\xaa",
         nullptr},
    { 0x55,
         0x0,
         "\x53\x59\x41\x53\x37\x30\x31\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3ee66666U, 0x3e999999U, 0x3f4cccccU, 0x0U},
         "\xbc\xcc\xbf\xbf",
         nullptr},
    { 0x44,
         0x0,
         "\x46\x55\x54\x48\x49\x30\x32\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3ed99999U, 0x3e666666U, 0x3f0cccccU, 0x0U},
         "\xbe\xd2\xb2\xf0\xbe\xf5",
         nullptr},
    { 0x3e,
         0x0,
         nullptr,
         {0x0U, 0x3f800000U, 0x0U, 0x41200000U, 0x0U},
         "\xa5\xb3\xa5\xf3\xa5\xd1\xa5\xb9",
         nullptr},
    { 0x3f,
         0x0,
         "\x4b\x41\x49\x53\x35\x30\x31\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f000000U, 0x3eb33333U, 0x3f400000U, 0x1U},
         "\xb2\xfb\xc3\xe6\xc5\xc5\xc5\xf4",
         nullptr},
    { 0x43,
         0x0,
         "\x4b\x45\x59\x4b\x33\x30\x32\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f666666U, 0x3ee66666U, 0x3f866666U, 0x1U},
         "\xc6\xe6\xa4\xce\xb8\xb0",
         nullptr},
    { 0x41,
         0x0,
         "\x4d\x41\x4c\x53\x35\x34\x30\x47\x2e\x4d\x54\x35",
         {0x4000U, 0x3f000000U, 0x3ea66666U, 0x3f400000U, 0x0U},
         "\xbc\xeb\xa4\xce\xbc\xea\xbb\xe6",
         nullptr},
    { 0x54,
         0x0,
         nullptr,
         {0x0U, 0x3f800000U, 0x0U, 0x41200000U, 0x0U},
         "\xb5\xbb\xb4\xac\xa4\xad\xca\xaa",
         nullptr},
    { 0x54,
         0x0,
         nullptr,
         {0x0U, 0x3f800000U, 0x0U, 0x41200000U, 0x0U},
         "\xb5\xbb\xb4\xac\xa4\xad\xca\xaa",
         nullptr},
    { 0x58,
         0x0,
         nullptr,
         {0x0U, 0x3f000000U, 0x3ea66666U, 0x3f133333U, 0x0U},
         "\xcf\xd3\xbb\xfe\xb7\xd7",
         "\xa4\xa6\xa4\xc7\xa4\xc9\xa4\xb1\xa4\xa4"},
    { 0x49,
         0x0,
         "\x4d\x41\x54\x4d\x34\x30\x30\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f999999U, 0x3f4cccccU, 0x40200000U, 0x0U},
         "\xa5\xde\xa5\xc3\xa5\xc1",
         nullptr},
    { 0x47,
         0x0,
         "\x4b\x45\x59\x4b\x33\x30\x32\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f999999U, 0x3f4cccccU, 0x40200000U, 0x0U},
         "\xa4\xb5\xa4\xd3\xa4\xbf\xb8\xb0",
         nullptr},
    { 0x48,
         0x0,
         "\x4b\x45\x59\x53\x35\x30\x30\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f999999U, 0x3f4cccccU, 0x40200000U, 0x0U},
         "\xcc\xaf\xa4\xca\xb8\xb0",
         nullptr},
    { 0x4a,
         0x0,
         nullptr,
         {0x0U, 0x3f999999U, 0x3f4cccccU, 0x40200000U, 0x0U},
         "\xa4\xed\xa4\xa6\xa4\xbd\xa4\xaf",
         nullptr},
    { 0x4c,
         0x0,
         "\x48\x41\x46\x4b\x33\x30\x30\x47\x2e\x4d\x54\x35",
         {0xc000U, 0x3f800000U, 0x3f000000U, 0x3fa00000U, 0x0U},
         "\xc7\xf2\xcd\xd5",
         nullptr},
    { 0x59,
         0x0,
         nullptr,
         {0x0U, 0x3f999999U, 0x3f4cccccU, 0x40200000U, 0x0U},
         "\xc4\xd7\xcc\xb5\xa4\xb7\xa4\xce\xc5\xe1",
         nullptr},
    { 0x57,
         0x0,
         nullptr,
         {0x0U, 0x3f999999U, 0x3f4cccccU, 0x40200000U, 0x0U},
         "\xc4\xd7\xa4\xa2\xa4\xea\xa4\xce\xc5\xe1",
         nullptr},
    { 0x4d,
         0x0,
         nullptr,
         {0x0U, 0x3f999999U, 0x3f4cccccU, 0x40200000U, 0x0U},
         "\xc3\xe6\xb9\xf1\xa4\xce\xc0\xb1\xba\xc2\xa4\xce\xcb\xdc",
         nullptr},
    { 0x5a,
         0x0,
         "\x53\x52\x50\x33\x48\x30\x30\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3eccccccU, 0x3e4cccccU, 0x3f199999U, 0x0U},
         "\xa5\xd1\xa5\xf3\xa5\xd5\xa5\xec\xa5\xc3\xa5\xc8",
         nullptr},
    { 0x4e,
         0x0,
         "\x4e\x4b\x46\x53\x37\x30\x34\x47\x2e\x4d\x54\x35",
         {0x0U, 0x40000000U, 0x3f800000U, 0x40266666U, 0x0U},
         "\xa5\xb5\xa5\xe9\xa5\xdf",
         nullptr},
    { 0x4b,
         0x0,
         "\x44\x45\x4e\x4b\x33\x30\x34\x47\x2e\x4d\x54\x35",
         {0xc000U, 0x3f8cccccU, 0x3f199999U, 0x3fccccccU, 0x0U},
         "\xc5\xc5\xc3\xd3",
         nullptr},
    { 0x4f,
         0x0,
         "\x4e\x4b\x46\x53\x33\x30\x33\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f4cccccU, 0x3f000000U, 0x3f800000U, 0x0U},
         "\xa5\xc4\xa5\xca\xb4\xcc",
         nullptr},
    { 0x50,
         0x0,
         "\x4d\x4c\x4b\x53\x33\x30\x31\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3ee147aeU, 0x3e4cccccU, 0x3f199999U, 0x0U},
         "\xb5\xed\xc6\xfd\xa4\xd3\xa4\xf3",
         nullptr},
    { 0x5c,
         0x0,
         nullptr,
         {0x0U, 0x3ee147aeU, 0x3e4cccccU, 0x3f199999U, 0x0U},
         "\xb5\xfb\xa4\xce\xc0\xda\xa4\xea\xbf\xc8",
         nullptr},
    { 0x5b,
         0x0,
         "\x4e\x49\x50\x4b\x33\x30\x32\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3ee147aeU, 0x3e4cccccU, 0x3f199999U, 0x0U},
         "\xbc\xd1\xb4\xb3\xa4\xb7",
         nullptr},
    { 0x45,
         0x0,
         "\x4b\x41\x5a\x53\x35\x30\x31\x47\x2e\x4d\x54\x35",
         {0x0U, 0x40000000U, 0x3f800000U, 0x40400000U, 0x0U},
         "\xbc\xf3\xbe\xfe\xa4\xea",
         nullptr},
    { 0x51,
         0x0,
         "\x4b\x55\x53\x4b\x33\x30\x30\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f4cccccU, 0x3f000000U, 0x3f999999U, 0x0U},
         "\xa5\xc4\xa5\xb2\xa4\xce\xa4\xaf\xa4\xb7",
         nullptr},
    { 0x5d,
         0x0,
         "\x53\x41\x46\x53\x35\x30\x31\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f4cccccU, 0x3f000000U, 0x3f666666U, 0x0U},
         "\xba\xe2\xc9\xdb",
         nullptr},
    { 0x56,
         0x0,
         "\x4b\x42\x45\x53\x37\x30\x31\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f000000U, 0x3e999999U, 0x3f333333U, 0x0U},
         "\xbe\xe1\xf1\xc4\xa4\xce\xca\xc9\xbb\xe6",
         nullptr},
    { 0x5e,
         0x0,
         "\x59\x55\x4b\x30\x32\x48\x47\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f199999U, 0x3eccccccU, 0x3f666666U, 0x0U},
         "\xcc\xbe\xbb\xc9",
         "\xa4\xe1\xa4\xa4\xa4\xb7"},
    { 0x5f,
         0x0,
         "\x4f\x4d\x4d\x53\x33\x30\x32\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f800000U, 0x3f199999U, 0x3fccccccU, 0x0U},
         "\xa4\xaa\xbc\xe9\xa4\xea",
         nullptr},
    { 0x60,
         0x0,
         "\x4d\x4b\x49\x53\x33\x30\x31\x47\x2e\x4d\x54\x35",
         {0x4000U, 0x3eb33333U, 0x3e800000U, 0x3ef0a3d7U, 0x0U},
         "\xb1\xc6\xca\xa7\xa4\xa4\xa4\xce\xb4\xac\xa4\xad\xca\xaa",
         nullptr},
    { 0x61,
         0x0,
         "\x4d\x4b\x49\x53\x33\x30\x32\x47\x2e\x4d\x54\x35",
         {0x4000U, 0x3eb33333U, 0x3e800000U, 0x3ef0a3d7U, 0x0U},
         "\xb1\xdf\xb7\xee\xa4\xce\xb4\xac\xa4\xad\xca\xaa",
         nullptr},
    { 0x62,
         0x0,
         "\x4d\x4b\x49\x53\x33\x30\x33\x47\x2e\x4d\x54\x35",
         {0x4000U, 0x3eb33333U, 0x3e800000U, 0x3ef0a3d7U, 0x0U},
         "\xb3\xbb\xc4\xcc\xa4\xb7\xa4\xce\xb4\xac\xa4\xad\xca\xaa",
         nullptr},
    { 0x6d,
         0x0,
         "\x53\x48\x41\x53\x35\x30\x30\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3ee66666U, 0x3e999999U, 0x3f4cccccU, 0x0U},
         "\xbc\xcc\xbf\xbf",
         "\xa4\xb7\xa4\xe3\xa4\xb7\xa4\xf3"},
    { 0x64,
         0x0,
         "\x48\x4e\x47\x53\x35\x30\x30\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f400000U, 0x3f000000U, 0x3fa00000U, 0x0U},
         "\xa5\xcf\xa5\xf3\xa5\xb0\xa5\xaa\xa5\xf3",
         nullptr},
    { 0x63,
         0x0,
         "\x53\x50\x48\x53\x37\x30\x31\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3f400000U, 0x3f000000U, 0x3fa00000U, 0x0U},
         "\xa5\xb9\xa5\xda\xa1\xbc\xa5\xb9\xa5\xcf\xa5\xea\xa5\xa2",
         nullptr},
    { 0x65,
         0x0,
         "\x53\x50\x42\x4b\x36\x52\x45\x47\x2e\x4d\x54\x35",
         {0x0U, 0x40000000U, 0x3f800000U, 0x40600000U, 0x0U},
         "\xa5\xb9\xa1\xbc\xa5\xd1\xa1\xbc\xa5\xdc\xa1\xbc\xa5\xeb",
         nullptr},
    { 0x66,
         0x0,
         "\x53\x50\x42\x4b\x36\x42\x52\x47\x2e\x4d\x54\x35",
         {0x0U, 0x40000000U, 0x3f800000U, 0x40600000U, 0x0U},
         "\xa5\xb9\xa1\xbc\xa5\xd1\xa1\xbc\xa5\xdc\xa1\xbc\xa5\xeb",
         nullptr},
    { 0x67,
         0x0,
         "\x53\x50\x42\x4b\x36\x59\x45\x47\x2e\x4d\x54\x35",
         {0x0U, 0x40000000U, 0x3f800000U, 0x40600000U, 0x0U},
         "\xa5\xb9\xa1\xbc\xa5\xd1\xa1\xbc\xa5\xdc\xa1\xbc\xa5\xeb",
         nullptr},
    { 0x68,
         0x0,
         "\x47\x41\x43\x52\x30\x42\x4e\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3fc00000U, 0x3f400000U, 0x40200000U, 0x0U},
         "\xa5\xd3\xa5\xf3\xa5\xba\xa5\xd3\xa1\xbc\xa5\xf3",
         nullptr},
    { 0x69,
         0x0,
         "\x53\x41\x49\x4b\x36\x57\x48\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3fc00000U, 0x3f400000U, 0x40200000U, 0x0U},
         "\xa4\xb5\xa4\xa4\xa4\xb3\xa4\xed\xa1\xca\xc7\xf2\xa1\xcb",
         nullptr},
    { 0x6a,
         0x0,
         "\x53\x41\x49\x4b\x36\x42\x4b\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3fc00000U, 0x3f400000U, 0x40200000U, 0x0U},
         "\xa4\xb5\xa4\xa4\xa4\xb3\xa4\xed\xa1\xca\xb9\xf5\xa1\xcb",
         nullptr},
    { 0x6b,
         0x0,
         "\x53\x41\x49\x4b\x36\x52\x45\x47\x2e\x4d\x54\x35",
         {0x0U, 0x3fc00000U, 0x3f400000U, 0x40200000U, 0x0U},
         "\xa4\xb5\xa4\xa4\xa4\xb3\xa4\xed\xa1\xca\xc0\xd6\xa1\xcb",
         nullptr}};
#endif
