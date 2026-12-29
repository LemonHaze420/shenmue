#include "shenmue_dc.h"
#include "s1/ui_item_menu_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_collection_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/player_control_dc.h"
#include "s1/date_time_dc.h"
#include "s1/item_catalog_dc.h"
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
#include "s1/player_stats_dc.h"
#endif
#include "s1/inventory_retail_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/texture_loader_dc.h"
#include <stdio.h>
#include "s1/task/mmtk_dc.h"
#include "s1/task/tmex_dc.h"
#include "s1/task/esop_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/save_retail_dc.h"
#if !MATCHING
int32_t HandleMovesScreenUi();
#endif

uint16_t g_iconMenuBufferedInput = 0;
uint16_t g_iconMenuFollowupInput = 0;
uint16_t g_iconSavedSicnState = 0;
uint16_t g_iconSavedSicnPolicy = 0;
uint16_t g_iconSavedSicnActive = 0;
void CollectionGrid_ReleaseLabelSurface(int16_t *surface);
void CollectionGrid_SetItemLabel(int16_t *surface, int16_t item);

#if defined(SHENMUE_S1_SHC)
int32_t UI_IsWatchItem(int16_t item);
int32_t UI_SelectWatchItem(int16_t item) {
    if (UI_IsWatchItem(item)) {
        g_iconSystemMenuState = 0;
        return 1;
    }
    return 0;
}
#endif

int32_t UI_IsWatchItem(int16_t item) {
    if (item == 3)
        return 1;
    return 0;
}

int32_t UI_GetSelectedInventoryIndex() {
    int32_t item;
    const uint8_t *count;
    const int32_t selected = g_inventoryGridState.selectionPage * g_inventoryGridState.slotsPerPage + g_inventoryGridState.selectionSlot;
    int16_t owned = 0;
    count = g_playerStats.inventoryItemCounts0To66;
    for (item = 0; item < 256; ++item, ++count) {
        if (*count) {
            if (owned == selected)
                return item;
            ++owned;
        }
    }
    return -1;
}

void UI_ICISApplyDeferredAction() {
    volatile int16_t item;
    volatile int16_t action;
    InventoryGridState *grid = &(g_inventoryGridState);
    if (grid->menuSelection == 8) {
        if ((item = ((int16_t)(UI_GetSelectedInventoryIndex()))) == -1) {
            g_iconDeferredAction = 0;
            shenExecuteAICACommand(0x800ab, 0, 0);
            return;
        }
    }
    action = g_iconDeferredAction;
    switch (action) {
    case 4:
        Load3DCassetteModelForInventory(item, false);
        shenExecuteAICACommand(0x500ab, 0, 0);
        break;
    case 2:
        grid->pendingAction = item << 16 | action;
        if (item == 51) {
            if (g_playerStats.runtimeFlags & 4U)
                g_playerStats.runtimeFlags &= ~4U;
            else
                g_playerStats.runtimeFlags |= 4U;
        }
        if (item == 52 || item == 53) {
            CVRS_BankUtility(1, "E1079");
            CVWK_OpenSequenceVoice("E1079A001");
            CVRS_BankUtility(0, "E1079");
            if (item == 52) {
                SetBatteryLife(0, 28800);
                RemoveInventoryItemCount(52, 1);
            } else {
                SetBatteryLife(1, 28800);
                RemoveInventoryItemCount(53, 1);
            }
        }
        g_iconItemMenuPhase = 6;
        break;
    case 8:
        UI_ICONSetModalFlag(5, 0);
        break;
    }
    g_iconDeferredAction = 0;
}

void UI_RefreshSystemMenuCaption() {
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    extern const char *const kInventoryMenuLabels[8];
    extern const char *const kInventoryMenuReadings[7];
    extern const char *const kInventoryMenuWeekdays[7];
    extern const char *const kInventoryMenuDayReadings[7];
    extern const char *const kInventoryMenuDigits[10];
    int32_t item;
    int32_t kanji;
    char caption[32];
    char day[8];
    char month[8];
    char weekday[16];
    const InventoryGridState *grid = &g_inventoryGridState;
    const GameDateTime *date = &g_currentDateTime;

    item = (int16_t)UI_GetSelectedInventoryIndex();
    CollectionGrid_ReleaseLabelSurface(&g_itemInfoPopupSurface);
    kanji = GetLanguage() ? 0 : 1;
    if (grid->menuSelection == 8) {
        CollectionGrid_SetItemLabel(&g_itemInfoPopupSurface, item);
        return;
    }
    if (grid->menuSelection == 7) {
        if (!kanji)
            sprintf(weekday, "%s", kInventoryMenuDayReadings[date->dayOfWeek]);
        else
            sprintf(weekday, "%s", kInventoryMenuWeekdays[date->dayOfWeek]);
        if (date->day < 10)
            sprintf(day, "%s", kInventoryMenuDigits[date->day]);
        else
            sprintf(day, "%s%s", kInventoryMenuDigits[date->day / 10], kInventoryMenuDigits[date->day % 10]);
        if (date->month < 10)
            sprintf(month, "%s", kInventoryMenuDigits[date->month]);
        else
            sprintf(month, "%s%s", kInventoryMenuDigits[date->month / 10], kInventoryMenuDigits[date->month % 10]);
        if (!kanji)
            sprintf(caption, "%s\xa1\xbf%s\xa1\xa1%s\xa5\xe8\xa5\xa6", month, day, weekday);
        else
            sprintf(caption, "%s\xb7\xee%s\xc6\xfc%s\xcd\xcb", month, day, weekday);
    } else if (grid->menuSelection != 8) {
        if (!kanji && kInventoryMenuReadings[grid->menuSelection])
            sprintf(caption, "%s", kInventoryMenuReadings[grid->menuSelection]);
        else
            sprintf(caption, "%s", kInventoryMenuLabels[grid->menuSelection]);
    }
    CollectionGrid_RefreshLabelSurface(&g_itemInfoPopupSurface, caption, kanji);
#else
    int32_t item;
    char caption[32];
    const InventoryGridState *grid = &(g_inventoryGridState);
    const GameDateTime *date = &(g_currentDateTime);
    static const char *const labels[7] = {"Resume", "Settings", "Moves Scroll", "Notebook", "Collection", "Cassette Tapes", "Tokens"};
    static const char *const months[12] = {"Jan", "Feb", "Mar", "Apr", nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, "Nov", "Dec"};
    static const char *const weekdays[7] = {"Sun", "Mon", "Tue", "Wed", "Thr", "Fri", "Sat"};
    static const char *const numbers[10] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"};
    item = ((int16_t)(UI_GetSelectedInventoryIndex()));
    CollectionGrid_ReleaseLabelSurface(&(g_itemInfoPopupSurface));
    if (grid->menuSelection == 8) {
        CollectionGrid_SetItemLabel(&(g_itemInfoPopupSurface), item);
        return;
    }
    if (grid->menuSelection == 7) {
        char day[8];
        if (date->day < 10)
            sprintf(day, "%s", numbers[date->day]);
        else
            sprintf(day, "%s%s", numbers[date->day / 10], numbers[date->day % 10]);
        if (months[date->month - 1])
            sprintf(caption, "%s %s,(%s)", months[date->month - 1], day, weekdays[date->dayOfWeek]);
        else
            sprintf(caption, "%s,%s (%s)", "ERR", day, weekdays[date->dayOfWeek]);
    } else {
        sprintf(caption, "%s", labels[grid->menuSelection]);
    }
    CollectionGrid_RefreshLabelSurface(&(g_itemInfoPopupSurface), caption);
#endif
}

void UI_ICSSCallback(TaskData *unused) {
    g_iconSystemMenuState = 7;
    HLib_SetCurrentTaskMainCallback(UI_ICSSMainCallback);
}

void UI_ICISMainCallback(TaskData *task) {
    register const MapControlData *const map = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = map->ryo;
    if (ryo && g_iconItemMenuPhase && ((uint8_t)(ryoGetControlMode())) == 2)
        CHAR_SetDisplacementHandled(ryo, 1);
    if (!(g_pauseActiveState & 2)) {
        if (g_iconItemMenuPhase == 3) {
            const int32_t pressed = ((uint16_t)(UI_GetCachedInput(1))) & 0x202U;
            if (pressed & 0x200U) {
                if (g_iconMenuFollowupInput)
                    g_iconMenuFollowupInput = 0;
                else if (g_iconMenuBufferedInput)
                    g_iconMenuBufferedInput = 0;
            } else if (pressed & 2U) {
                if (!g_iconMenuBufferedInput)
                    g_iconMenuBufferedInput = pressed;
                else if (!g_iconMenuFollowupInput)
                    g_iconMenuFollowupInput = pressed;
            }
        }
        switch (g_iconItemMenuPhase) {
        case 2:
            g_iconItemMenuPhase = 3;
            UI_ICONSetSubmenuMode(5);
            g_iconMenuCloseRequested = 0;
            if (ryo) {
                g_iconSavedMotionVisible = CHAR_HasMotionFlags(ryo, 3);
                g_iconSavedShadowVisible = CHAR_IsShadowVisible(ryo);
            }
            g_iconMenuPosition.x = -672.0f;
            g_iconMenuPosition.y = 55.0f;
            g_iconCameraTransition.mode = 1;
            g_iconCameraTransition.savedPendingState = CAME_GetPendingGameState();
            g_iconCameraTransition.savedAuthorState = g_iconCameraTransition.savedPendingState == 0 ? CAME_GetAuthorGameState() : 0;
            SetNewAuthorGameState(9);
            ApplyPendingGameState(0);
            UI_BeginIconCameraTransition(&g_iconCameraTransition);
            UI_ICONClampInventorySelection(&g_inventoryGridState);
            UI_RefreshSystemMenuCaption();
            g_itemInfoPopupPhase = 1;
            break;
        case 3:
            if (UI_UpdateIconCameraTransition(&g_iconCameraTransition)) {
                g_iconSavedHelpToken = ((int8_t)(UI_GetDefaultHelp(1)));
                g_iconSavedHelpButton = ((uint8_t)(UI_GetDefaultHelp(0)));
                g_iconSavedSicnActive = ((uint16_t)(UI_SICNQuery(2)));
                g_iconSavedSicnPolicy = ((uint16_t)(UI_SICNQuery(1)));
                g_iconSavedSicnState = ((uint16_t)(UI_SICNQuery(0)));
                UI_ICONSetModalFlag(5, 1);
                g_iconMenuPosition.x = -55.0f;
                g_iconItemMenuPhase = 4;
                UI_SetDefaultHelp(17, 0);
                if (g_iconSavedSicnActive)
                    SICN_SetUiStateBits(39, 1);
                else
                    EnqueueSICN(39, 1);
                if (g_iconMenuBufferedInput) {
                    if (g_inventoryGridState.menuSelection == 8 || UI_IsWatchItem(((int16_t)(UI_GetSelectedInventoryIndex())))) {
                        if (g_ownedItemCatalog[((int16_t)(UI_GetSelectedInventoryIndex()))].modelName)
                            UI_ICONSetModalFlag(5, 0);
                    } else if (g_inventoryGridState.menuSelection != 6 && g_inventoryGridState.menuSelection != 7) {
                        UI_ICONSetModalFlag(5, 0);
                    }
                } else {
                    shenExecuteAICACommand(0x400ab, 0, 0);
                }
            }

            break;
        case 6:
            g_iconItemMenuPhase = 5;
            UI_ICONSetModalFlag(0, 1);
            if (g_iconSavedSicnActive)
                SICN_SetUiStateBits(g_iconSavedSicnState, g_iconSavedSicnPolicy);
            else
                UI_SICNClearAll();
            break;
        case 5:
            if (g_iconMenuCloseRequested || UI_IconSlideOut(&g_iconMenuPosition, -672.0f)) {
                UI_ICONSetModalFlag(5, 0);
                g_itemInfoPopupPhase = 0;
                if (g_iconCameraTransition.savedAuthorState == 0) {
                    CAME_SetConversationInactive(0);
                    ApplyPendingGameState(g_iconCameraTransition.savedPendingState);
                    SetNewAuthorGameState(g_iconCameraTransition.savedAuthorState);
                    g_iconCameraTransition.mode = 0;
                    g_iconItemMenuPhase = 0;
                    g_iconMenuCloseRequested = 0;
                    UI_ICONRequestSystemMenuClose();
                } else {
                    UI_RestoreIconCameraTransition(&g_iconCameraTransition);
                    g_iconItemMenuPhase = 7;
                }
                CollectionGrid_ReleaseLabelSurface(&(g_itemInfoPopupSurface));
                UI_SetDefaultHelp(g_iconSavedHelpToken, g_iconSavedHelpButton);
            }

            break;
        case 7:
            if (g_iconCameraTransition.mode && UI_UpdateIconCameraTransition(&g_iconCameraTransition)) {
                ApplyPendingGameState(g_iconCameraTransition.savedPendingState);
                SetNewAuthorGameState(g_iconCameraTransition.savedAuthorState);
                g_iconCameraTransition.mode = 0;
                g_iconItemMenuPhase = 0;
                g_iconMenuCloseRequested = 0;
                UI_ICONRequestSystemMenuClose();
            }
            break;
        case 4:
            if (UI_ICONHasSubmenuMode(5) && g_iconSystemMenuState == 7 && !UI_ICMCIsOpen()) {
                if (g_iconMenuCloseRequested) {
                    UI_ICONSetModalFlag(5, 0);
                    g_iconItemMenuPhase = 6;
                } else {
                    UI_ICISHandleInput();
                }
            }
            break;
        }
    }
    if (UI_ICONGetModalFlag(5) && !UI_ICMCIsOpen())
        SubmitRenderCallback(UI_DrawItemMenu, &g_inventoryGridState);
}

void UI_ICISHandleInput() {
    InventoryGridState *grid = &(g_inventoryGridState);
    uint16_t input = UI_GetCachedInput(1);
    if (grid->ownedEntries <= 0)
        input &= 0xcfffU;
    if (g_iconMenuBufferedInput && (input & 0xf6c6U)) {
        g_iconMenuBufferedInput = 0;
        g_iconMenuFollowupInput = 0;
        UI_ICONSetModalFlag(5, 1);
    }
    input |= g_iconMenuBufferedInput;
    g_iconMenuBufferedInput = 0;
    if (g_iconDeferredAction)
        input = 0;
    if (input & 0x200U) {
        shenExecuteAICACommand(0x100ab, 0, 0);
        g_iconItemMenuPhase = 6;
    } else {
        if (grid->menuSelection != 8)
            g_iconMenuFollowupInput = 0;
        if (UI_MoveSystemInventorySelection(&(*grid), input)) {
            shenExecuteAICACommand(0x200ab, 0, 0);
            UI_RefreshSystemMenuCaption();
        }
    }
    if (g_iconDeferredAction)
        UI_ICISApplyDeferredAction();
}

void UI_ICISCallback(TaskData *task) {
    InventoryGridState *grid;
    HLib_EnqueueTaskWithoutParameter(UI_ICLICallback, CurrentTask->taskIndex, 0);
    HLib_EnqueueTaskWithoutParameter(UI_ICSSCallback, CurrentTask->taskIndex, 0);
    ICIS_Init();
    CollectionGrid_Reset();
    g_iconItemMenuPhase = 0;
    UI_ICONSetModalFlag(5, 0);
    grid = &(g_inventoryGridState);
    grid->pendingAction = 0;
    grid->ownedEntries = 0;
    grid->selectionPage = 0;
    grid->selectionSlot = 0;
    grid->pages = 1;
    grid->slotsPerPage = 8;
    grid->menuSelection = 8;
    grid->cursorPulse = 0;
    grid->retained18[1] = ((SHEN_BYTE)(1));
    g_iconMenuCloseRequested = 0;
    g_itemInfoPopupPhase = 0;
    g_itemInfoPopupVisible = 0;
    g_iconMenuBufferedInput = 0;
    g_iconMenuFollowupInput = 0;
    g_iconCameraTransition.mode = 0;
    HLib_SetCurrentTaskMainCallback(UI_ICISMainCallback);
}

void UI_ICISOpen() {
    g_iconItemMenuPhase = 2;
    UI_ICONRecomputeInventoryGrid();
    g_iconMenuBufferedInput = 0;
    g_iconMenuFollowupInput = 0;
}

void UI_ICSSMainCallback(TaskData *unused) {
    switch (((int8_t)(g_iconSystemMenuState))) {
    case 8:
        UI_ICONSetModalFlag(5, 1);
        g_iconSystemMenuState = 7;
        UI_RefreshSystemMenuCaption();
        break;
    case 4:
        if (((uint8_t)(ProcessNotebookStates()))) {
            g_iconSavedSicnState &= 0xfdffU;
            g_iconSystemMenuState = 8;
            shenExecuteAICACommand(0x100ab, 0, 0);
        }
        break;
    case 0:
        if (((uint8_t)(TMEX_Callback(nullptr)))) {
            g_iconSystemMenuState = 8;
            shenExecuteAICACommand(0x100ab, 0, 0);
        }
        break;
    case 1:
        if (((int8_t)(CollectionGrid_Tick()))) {
            g_iconSystemMenuState = 8;
            shenExecuteAICACommand(0x100ab, 0, 0);
        }
        break;
    case 2:
        if (!SAVE_GetDisplayModuleState()) {
            g_iconSystemMenuState = 8;
            TIME_SetUpdateEnabled(1);
        }
        break;
    case 5:
        if (((uint8_t)(HandleMovesScreenUi()))) {
            g_iconSystemMenuState = 8;
            shenExecuteAICACommand(0x100ab, 0, 0);
        }
        break;
    case 6:
        if (!((uint8_t)(ESOP_IsActive()))) {
            g_iconSystemMenuState = 8;
            shenExecuteAICACommand(0x100ab, 0, 0);
        }
        break;
    case 7:
        break;
    default:
        g_iconSystemMenuState = 8;
        break;
    }
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/lighting_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/texture_loader_dc.h"

uint8_t g_iconItemMenuPhase = 0;
uint32_t g_iconItemMenuRequest = 0;
int32_t g_iconSavedMotionVisible = 0;
int32_t g_iconSavedShadowVisible = 0;
uint16_t g_iconDeferredAction = 0;
uint16_t g_iconCollectionAction = 0;
uint8_t g_iconMenuPulse = 0;
uint8_t g_iconMenuPulseRising = 0;
uint8_t g_iconMenuCloseRequested = 0;
uint16_t g_iconMenuBufferedInput = 0;
uint8_t g_iconItemLookScriptOpened = 0;
int32_t g_iconItemLookLightYaw = 0;
uint8_t g_iconSavedHelpToken = 0;
uint8_t g_iconSavedHelpButton = 0;
uint8_t g_iconSavedSicnState = 0;
uint8_t g_iconSavedSicnPolicy = 0;
uint8_t g_iconSavedSicnActive = 0;
ScreenSpaceParams g_iconItemCursor = SHEN_ZERO;
ScreenSpaceParams g_iconItemMenuCaption = SHEN_ZERO;
ScreenSpaceParams g_iconItemMenuSprites[10] = {0};
ScreenSpaceParams g_iconItemMenuMarker = SHEN_ZERO;

void UI_ICISCallback(TaskData *task) {
    HLib_EnqueueTaskWithoutParameter(UI_ICLICallback, CurrentTask->taskIndex, 0);
    HLib_EnqueueTaskWithoutParameter(UI_ICSSCallback, CurrentTask->taskIndex, 0);
    UI_InitializeItemMenuPosition();
    g_iconItemMenuRequest = 0;
    g_iconItemMenuPhase = 0;
    UI_ICONSetModalFlag(5, 0);
    g_inventoryOwnedEntryCount = 0;
    g_inventorySelectionPage = 0;
    g_inventorySelectionSlot = 0;
    g_inventoryPageCount = 0;
    g_inventorySelectedItem = 0;
    g_iconMenuPulse = 0;
    g_iconMenuPulseRising = 1;
    g_inventoryDirty = 0;
    g_inventorySlotsPerPage = 5;
    RebuildTrialInventory();
    UI_InitializeItemMenuSprites();
    UI_InitializeItemMenuCaption();
    UI_InitializeItemNameSprite();
    g_iconMenuCloseRequested = 0;
    g_iconMenuBufferedInput = 0;
    g_iconCameraTransition.mode = 0;
    HLib_SetCurrentTaskMainCallback(UI_ICISMainCallback);
}

void UI_ICISOpen() {
    uint8_t pageEntries;
    int32_t index;
    g_iconItemMenuPhase = 2;
    RebuildTrialInventory();
    UI_ChooseInventoryPageSize();
    g_iconMenuPosition.x = -672.0f;
    g_iconMenuPosition.speed = 1.0f;
    g_inventoryPageCount = 0;
    pageEntries = 0;
    for (index = 0; index < 64; ++index) {
        if (g_playerStats.trialInventory[index].itemId != -1) {
            ++pageEntries;
            if ((g_inventoryPageCount + 1) * g_inventorySlotsPerPage == index)
                ++g_inventoryPageCount;
            if (((uint8_t)(g_inventorySlotsPerPage)) <= pageEntries)
                pageEntries = 0;
        }
    }
}

void UI_ICISMainCallback(TaskData *task) {
    if (g_iconItemMenuPhase == 2 || g_iconItemMenuPhase == 3) {
        const uint16_t input = g_iconInputCache[1] & 0x6c6U;
        if (input && input != g_iconMenuBufferedInput)
            g_iconMenuBufferedInput = input;
    } else {
        g_iconMenuBufferedInput = 0;
    }
    switch (g_iconItemMenuPhase) {
    case 0:
        if (g_iconCameraTransition.mode && UI_UpdateIconCameraTransition(&g_iconCameraTransition)) {
            SetNewAuthorGameState(g_iconCameraTransition.savedAuthorState);
            g_iconCameraTransition.mode = 0;
            UI_ICONRequestSystemMenuClose();
        }

        break;
    case 2: {
        g_iconItemMenuCaption.pvrSurfaceIndex = kItemMenuCaptionTextures[g_cashOverlayWork.currency];
        g_iconItemMenuPhase = 3;
        g_iconSubmenuMode = 5;
        UI_ICONSetModalFlag(5, 1);
        {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (control->ryo) {
            g_iconSavedMotionVisible = CHAR_HasMotionFlags(control->ryo, 3);
            g_iconSavedShadowVisible = ccowHasAnyCharaFlags(control->ryo, 0x10);
        }
        g_iconItemLookScriptOpened = 0;
        g_iconCameraTransition.mode = 1;
        g_iconCameraTransition.savedAuthorState = CAME_GetAuthorGameState();
        SetNewAuthorGameState(9);
        UI_BeginIconCameraTransition(&g_iconCameraTransition);
        g_iconSavedHelpToken = ((uint8_t)(UI_GetDefaultHelp(1)));
        g_iconSavedHelpButton = ((uint8_t)(UI_GetDefaultHelp(0)));
        g_iconSavedSicnActive = ((uint8_t)(UI_SICNQuery(2)));
        g_iconSavedSicnPolicy = ((uint8_t)(UI_SICNQuery(1)));
        g_iconSavedSicnState = ((uint8_t)(UI_SICNQuery(0))) & 0xefU;
        break;
    
}
}
    case 3:
        if (!(g_pauseActiveState & 2) && UI_UpdateIconCameraTransition(&g_iconCameraTransition)) {
            g_iconMenuPosition.x = -55.0f;
            g_iconItemMenuPhase = 4;
            if (g_iconMenuBufferedInput & 2U) {
                g_inventorySelectedItem = 0;
                g_inventorySelectionPage = 0;
                g_inventorySelectionSlot = 0;
                UI_ICISHandleInput();
            } else {
                UI_SetDefaultHelp(18, 0);
                shenExecuteAICACommand(0x400abU, 0, 0);
                UI_SICNEnqueue(15, 1);
                UI_SICNSetState(15, 1);
            }
        }
        break;
    case 4:
        if (g_iconSubmenuMode == 5 && !g_itemPreviewState && g_iconSystemMenuSelection == 8)
            UI_ICISHandleInput();
        break;
    case 5:
        if (!(g_pauseActiveState & 2) && UI_IconSlideOut(&g_iconMenuPosition, -672.0f)) {
            g_iconItemMenuPhase = 0;
            UI_ICONSetModalFlag(5, 0);
            if (!g_iconCameraTransition.savedAuthorState) {
                CAME_SetOverrideActive(0);
                SetNewAuthorGameState(g_iconCameraTransition.savedAuthorState);
                g_iconCameraTransition.mode = 0;
                UI_ICONRequestSystemMenuClose();
            } else {
                UI_RestoreIconCameraTransition(&g_iconCameraTransition);
            }
            if (g_itemPopupName.pvrSurfaceIndex >= 0) {
                ReleaseSpriteTexture(g_itemPopupName.pvrSurfaceIndex);
                g_itemPopupName.pvrSurfaceIndex = -1;
            }
            UI_SetDefaultHelp(((int8_t)(g_iconSavedHelpToken)), g_iconSavedHelpButton);
        }
        break;
    case 6:
        if (!(g_pauseActiveState & 2)) {
            g_iconItemMenuPhase = 5;
            UI_ICONSetModalFlag(0, 1);
            if (g_iconSavedSicnActive)
                UI_SICNSetState(g_iconSavedSicnState, ((int8_t)(g_iconSavedSicnPolicy)));
            else
                UI_SICNClearAll();
        }
        break;
    }
    if (g_iconDeferredAction)
        UI_ApplyDeferredItemAction();
    if (UI_ICONGetModalFlag(5)) {
        SubmitRenderCallback(UI_DrawItemMenu, nullptr);
        if (g_inventoryOwnedEntryCount)
            UI_DrawItemMenuCaption();
        else
            UI_DrawEmptyItemCaption();
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int16_t kItemMenuCaptionTextures[8] = {43, 43, 43, 45, 58, 56, 57, 59};
#endif
