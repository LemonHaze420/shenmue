#include "shenmue_dc.h"
#include "s1/ui_state_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#include "s1/inventory_retail_dc.h"
#include "s1/initialization_dc.h"
#include "s1/item_catalog_dc.h"
#include "s1/player_control_dc.h"
#include "s1/ui_collection_dc.h"
#include "s1/ui_item_menu_dc.h"
#include "s1/ui_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/ewzo_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/qte_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/tmex_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/texture_loader_dc.h"
#include "enhancements/misc_mods_dc.h"
#if SHENMUE_DC_MODS
#include "s1/task/time_dc.h"
#endif
#include <string.h>

const char *kHelpSelectorTexts[70][2] = {{nullptr, "Dummy"}, {nullptr, "Don't Try"}, {nullptr, "Help"}, {nullptr, "Don't Help"},
    {nullptr, "Buy More"}, {nullptr, "Mother's Earth"}, {nullptr, "Nine Dragons"}, {nullptr, "Father's Heaven"}, {nullptr, "Comrades"},
    {nullptr, "\xa5\xa4\xa5\xec\xa5\xba\xa5\xdf\xa5\xce\xa5\xaa\xa5\xc8\xa5\xb3"}, {nullptr, "\xa5\xa4\xa5\xec\xa5\xba\xa5\xdf"},
    {nullptr, "\xa5\xb5\xa5\xae\xa5\xe7\xa5\xa6\xa5\xa4\xa5\xf3"}, {nullptr, "\xa5\xcb\xa5\xe2\xa5\xc4"},
    {nullptr, "\xa5\xd5\xa5\xa9\xa1\xbc\xa5\xaf\xa5\xea\xa5\xd5\xa5\xc8"}, {nullptr, "\xa5\xb8\xa5\xcf\xa5\xf3\xa5\xad"},
    {nullptr, "\xa5\xb8\xa5\xe5\xa1\xbc\xa5\xb9"}, {nullptr, "\xa5\xb3\xa1\xbc\xa5\xd2\xa1\xbc"}, {nullptr, "Don't Speak"}, {nullptr, "Hello"},
    {nullptr, "Tel.Number"}, {nullptr, "About Letter"}, {nullptr, "Dried Fish"}, {nullptr, "Fried Tofu"}, {nullptr, "Mimi"}, {nullptr, "Tora"},
    {nullptr, "Chibi"}, {nullptr, "Tama"}, {nullptr, "Warehouse#8"}, {nullptr, "Area"}, {nullptr, "Address"}, {nullptr, "Chen"}, {nullptr, "Pet"},
    {nullptr, "Look"}, {nullptr, "Call"}, {nullptr, "Quit"}, {nullptr, "Sasuke"}, {nullptr, "Play"}, {nullptr, "Continue"}, {nullptr, "Yes"}, {nullptr, "No"},
    {nullptr, "Buy"}, {nullptr, "Don't Buy"}, {nullptr, "Space"}, {nullptr, "HangOn"}, {nullptr, "\xa5\xb1\xa5\xa4\xa5\xb3\xa5\xb9\xa5\xeb"},
    {nullptr, "\xa5\xaf\xa5\xdf\xa5\xc6\xa5\xb9\xa5\xeb"}, {nullptr, "Play"}, {nullptr, "Don't Play"}, {nullptr, "\xa5\xa2\xa5\xba\xa5\xb1\xa5\xeb"},
    {nullptr, "Try"}, {nullptr, "\xa5\xca\xa5\xe4\xa5\xdf\xa5\xce\xa5\xc8\xa5\xd3\xa5\xe9"},
    {nullptr, "\xa5\xdf\xa5\xe9\xa5\xa4\xa5\xce\xa5\xc8\xa5\xd3\xa5\xe9"}, {nullptr, "Gamble"}, {nullptr, "Dobuita"}, {nullptr, "Sakuragaoka"},
    {nullptr, "Yamanose"}, {nullptr, "Yard"}, {nullptr, "\xa5\xdf\xa5\xca\xa5\xc8"}, {nullptr, "Practice"}, {nullptr, "Join"}, {nullptr, "Decline"},
    {nullptr, "\xa5\xb3\xa5\xc8\xa5\xef\xa5\xeb"}, {nullptr, "Accept"}, {nullptr, "Give Demo"}, {nullptr, "Clue"}, {nullptr, "Future"},
    {nullptr, "\xa5\xce\xa5\xeb"}, {nullptr, "\xa5\xce\xa5\xe9\xa5\xca\xa5\xa4"}, {nullptr, "Right"}, {nullptr, "Left"}};

InventoryGridState g_inventoryGridState;
uint8_t g_inventoryControlValue9;
uint8_t g_defaultHelpTokenId;
uint8_t g_currentHelpTokenId = 0;
uint8_t g_helpButtonId;
uint16_t g_currentHelpIconState = 0;
uint16_t g_iconInputCache[3];
PadCaptureEntry *g_iconInput;
PadCaptureEntry *g_iconPreviousInput;
uint8_t g_isPlayerGameStateActive;
uint8_t g_iconRootPhase;
uint16_t g_iconOverlayMode;
uint32_t g_iconConversationLock;
uint32_t g_iconMenuEnabled;
int8_t g_actionMenuState = 0;
Task *g_sicnTask;
ScreenSpaceParams g_sicnPrimaryOverlay;
uint16_t g_uiState;
uint8_t g_sicnPausePolicy;
uint8_t g_sicnActive;
uint8_t g_sicnCloseRequested;
uint8_t g_sicnClockSlot = 0;
int32_t g_sicnSavedPauseState;
int16_t g_sicnTransientStateTimeoutFrames;
CassettePlayerState g_cassettePlayerState;
uint8_t g_cassettePlayFlag;
uint8_t g_cassetteVisibleCount;
IconMenuPosition g_cassettePanelPosition;
uint8_t g_iconMenuCloseRequested = 0;
PadCaptureEntry *g_icmcInput;
PadCaptureEntry *g_cassetteUiCachedInput;
int16_t g_cassetteSurfaces[9] = SHEN_ZERO;
CassetteSoundState g_cassetteSound = SHEN_ZERO;
uint8_t g_cashOverlayState;
uint8_t g_cashDisplayCurrency;
int16_t g_cashOverlayMode;
int32_t g_cashBalanceTarget = 0;
uint8_t g_cashBalanceAnimating;
int32_t g_cashSelectorResult;
int32_t g_cashSelectorMaximum = 0;
uint8_t g_cashSelectorActive;
int16_t g_cashSelectorTimeout;
SharedItemLookState g_sharedItemLookState;
uint16_t g_iconDeferredAction;
uint8_t g_iconSystemMenuState;
uint8_t g_iconItemMenuPhase = 0;
int8_t g_iconSavedHelpToken;
uint8_t g_iconSavedHelpButton;
#if defined(SHENMUE_S1_SHC)
uint8_t g_helpSelectorState;
uint8_t g_helpSelectorRequested;
int16_t g_helpSelectorChoices[4];
uint16_t g_helpSelectorSelected;
uint16_t g_helpSelectorFrames;
uint16_t g_helpSelectorElapsed;
#if ICSP_FIXED_WIDTH
uint8_t g_helpSelectorPage;
uint8_t g_helpSelectorLabelTransition;
#else
float g_helpSelectorRightTarget;
float g_helpSelectorLeftTarget;
int16_t g_helpSelectorWidths[4];
float g_helpSelectorSpacing;
#endif
int8_t g_helpSelectorSavedHelpToken;
uint8_t g_helpSelectorSavedHelpButton;
#if ICSP_FIXED_WIDTH
uint8_t g_helpSelectorLanguage;
#endif
uint16_t g_helpSelectorInitialSelection;
int16_t g_helpSelectorMode;
int32_t g_helpSelectorSavedPauseState;
#else
HelpSelectorWork g_helpSelectorWork;
#endif
ScreenSpaceParams g_quickChoiceLabels[4] = SHEN_ZERO;
IconMenuPosition g_quickChoicePosition = SHEN_ZERO;
ScreenSpaceParams g_quickChoiceBackgrounds[4] = SHEN_ZERO;
uint8_t g_itemInfoPopupPhase = 0;
int16_t g_itemInfoPopupSurface;
uint8_t g_itemInfoPopupVisible;

int32_t UI_IsActionMenuInactive() {
    return g_actionMenuState == 0 ? 1 : 0;
}

int32_t UI_GetInputMode() {
    return ((int8_t)(g_isPlayerGameStateActive));
}

int32_t UI_ICONHasSubmenuMode(uint8_t mode) {
    if (((uint8_t)(g_iconOverlayMode)) == mode)
        return 1;
    return 0;
}

void UI_ICONSetInputMode(int8_t mode) {
    g_isPlayerGameStateActive = ((uint8_t)(mode));
}

uint8_t shenGetPlayerGameState() {
    return g_isPlayerGameStateActive;
}

void UI_ICONSetSystemMenuInputEnabled(int32_t enabled) {
    g_iconSystemMenuInputEnabled = enabled;
}

void UI_SetIconMenuEnabled(uint32_t enabled) {
    g_iconMenuEnabled = enabled;
}

void UI_ICONSetSubmenuMode(int8_t mode) {
    *((uint8_t *)(&g_iconOverlayMode)) = ((uint8_t)(mode));
}

void UI_ICONClampInventorySelection(InventoryGridState *grid) {
    if (grid->ownedEntries < 1 && grid->menuSelection == 8) {
        grid->menuSelection = 0;
        grid->selectionSlot = 0;
    }
    if (grid->pages < grid->selectionPage + 1) {
        grid->selectionPage = 0;
        grid->selectionSlot = 0;
    }
    if (grid->ownedEntries < grid->selectionPage * grid->slotsPerPage + grid->selectionSlot + 1) {
        grid->selectionPage = 0;
        grid->selectionSlot = 0;
    }
    if (grid->selectionSlot < 0 || grid->selectionPage < 0) {
        grid->selectionSlot = 0;
        grid->selectionPage = 0;
    }
}

void UI_ICONRepairInventorySelection() {
    InventoryGridState *grid = &(g_inventoryGridState);
    if (grid->pages < grid->selectionPage + 1 && grid->ownedEntries < grid->selectionPage * grid->slotsPerPage) {
        do {
            grid->selectionPage = ((int8_t)(grid->selectionPage - 1));
            if (grid->selectionPage < 0) {
                grid->selectionPage = 0;
                break;
            }
        } while (grid->ownedEntries < grid->selectionPage * grid->slotsPerPage);
    }
    if (grid->ownedEntries < grid->selectionPage * grid->slotsPerPage + grid->selectionSlot + 1) {
        do {
            grid->selectionSlot = ((int8_t)(grid->selectionSlot - 1));
            if (grid->selectionSlot < 0) {
                grid->selectionSlot = ((int8_t)(grid->slotsPerPage - 1));
                grid->selectionPage = ((int8_t)(grid->selectionPage - 1));
                if (grid->selectionPage < 0) {
                    grid->selectionPage = 0;
                    grid->selectionSlot = 0;
                    break;
                }
            }
        } while (grid->ownedEntries < grid->selectionPage * grid->slotsPerPage + grid->selectionSlot + 1);
    }
    UI_ICONClampInventorySelection(&(*grid));
}

void UI_ICONRecomputeInventoryGrid() {
    uint8_t *pbVar1;
    int iVar2;
    pbVar1 = &g_playerStats.inventoryItemCounts0To66[0];
    g_inventoryGridState.ownedEntries = 0;
    g_inventoryGridState.ownedItems = 0;
    iVar2 = 0x100;
    do {
        g_inventoryGridState.ownedItems = g_inventoryGridState.ownedItems + *pbVar1;
        iVar2 = iVar2 + -1;
        if (*pbVar1 != 0) {
            g_inventoryGridState.ownedEntries = g_inventoryGridState.ownedEntries + 1;
        }
        pbVar1 = pbVar1 + 1;
    } while (iVar2 != 0);
    g_inventoryGridState.pages = 1;
    g_inventoryGridState.slotsPerPage = 8;
    if (8 < g_inventoryGridState.ownedEntries) {
        do {
            g_inventoryGridState.pages = g_inventoryGridState.pages + 1;
            if (5 < g_inventoryGridState.pages) {
                g_inventoryGridState.pages = 1;
                g_inventoryGridState.slotsPerPage = g_inventoryGridState.slotsPerPage + 1;
            }
        } while ((int)(short)g_inventoryGridState.pages * (int)(short)g_inventoryGridState.slotsPerPage
                          < (int)g_inventoryGridState.ownedEntries);
    }
    UI_ICONRepairInventorySelection();
}

void UI_ICMoSetBalanceTarget(int32_t value) {
    uint32_t balance;
    if (g_cashDisplayCurrency)
        balance = ((uint32_t)(g_playerStats.cash));
    else
        balance = g_playerStats.segaCoins;
    g_cashBalanceTarget = ((int32_t)(balance + ((uint32_t)(value))));
    if (g_cashBalanceTarget > 99999999)
        g_cashBalanceTarget = 99999999;
    else if (g_cashBalanceTarget < 0)
        g_cashBalanceTarget = 0;
    g_cashBalanceAnimating = 1;
    g_cashOverlayState = 2;
    g_cashOverlayMode = 2;
}

void UI_ICMoRequest(int32_t value, int32_t useCash) {
    if (useCash)
        g_cashDisplayCurrency = 1;
    else
        g_cashDisplayCurrency = 0;
    UI_ICMoSetBalanceTarget(value);
    g_cashSelectorActive = 0;
}

int32_t UI_ICMoIsIdle() {
    if (g_cashOverlayState == 0)
        return 1;
    return 0;
}

#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC))
void UI_NoOp_1() {
}
#endif

void UI_ICMoBeginSelector(int16_t maximumValue, int16_t frames) {
    g_cashOverlayState = 2;
    g_cashSelectorMaximum = maximumValue;
    g_cashSelectorTimeout = frames ? frames : 600;
    g_cashSelectorActive = 1;
}

int32_t UI_ICMoSelectorIsIdle() {
    if (g_cashOverlayState == 0)
        return 1;
    return 0;
}

void UI_SetDefaultHelp(int8_t token, uint8_t button) {
    if (token >= 65)
        token = 0;
    g_defaultHelpTokenId = ((uint8_t)(token));
    g_currentHelpTokenId = ((uint8_t)(token));
    g_helpButtonId = button;
    g_currentHelpIconState = 0;
}

int32_t UI_ICMoGetSelectorResult() {
    return g_cashSelectorResult;
}

void UI_ICMoShowCurrentBalance(uint8_t show) {
    g_cashOverlayMode = 1;
    if (show == '\0') {
        g_cashOverlayState = '\x04';
    }
    else {
        g_cashOverlayState = '\x02';
    }
}

void ResetInventoryControlValue9() {
    g_inventoryControlValue9 = 0;
}

void UI_ICLISetSharedItemPreview(int16_t item) {
    if (((uint8_t)(UI_GetInputMode())) == 7 && !UI_ICLISharedItemMenuIsActive() && Load3DCassetteModelForInventory(item, false)) {
        g_itemLookScriptOpened = 1;
        sondExecuteAICACommand(0x500ab, 0, 0);
    }
}

#if !ICSP_FIXED_WIDTH
#if defined(SHENMUE_S1_SHC)
float UI_ICSpChoiceWidth(const int16_t *value) {
    uint16_t choice = (uint16_t)*value;
#else
float UI_ICSpChoiceWidth(int16_t choice) {
#endif
    float width = 128.0f;
    if (((uint16_t)(choice)) != 0xffffU) {
        const int32_t length = ((int32_t)(strlen(kHelpSelectorTexts[((uint16_t)(choice))][1])));
        if (length > 8)
            width += ((float)((length - 8) * 14));
    }
    return width;
}
#endif

int32_t UI_ICSpRequest(int16_t *choices, int16_t frames, int16_t selected, int16_t mode) {
    int32_t i;
#if !defined(SHENMUE_S1_SHC)
    HelpSelectorWork *work = &g_helpSelectorWork;
#endif
    g_helpSelectorSelected = -1;
    g_helpSelectorRequested = 1;
    g_helpSelectorFrames = ((uint16_t)(frames == 0x7fff ? 600 : frames));
    g_helpSelectorElapsed = 0;
    for (i = 0; i < 4; ++i) {
        if (choices[i] >= 70)
            choices[i] = -1;
    }
    if (choices[0] == choices[1] && choices[2] == choices[3] && choices[0] == choices[2]) {
        choices[3] = 0;
        choices[2] = 0;
        choices[1] = 0;
        choices[0] = 0;
    }
#if defined(SHENMUE_S1_SHC)
    g_helpSelectorChoices[0] = choices[0];
    g_helpSelectorChoices[1] = choices[1];
    g_helpSelectorChoices[3] = choices[2];
    g_helpSelectorChoices[2] = choices[3];
#if !ICSP_FIXED_WIDTH
    for (i = 0; i < 4; ++i)
        g_helpSelectorWidths[i] = (int16_t)UI_ICSpChoiceWidth(&g_helpSelectorChoices[i]);
#endif
#else
    work->first = choices[0];
    work->second = choices[1];
    work->third = choices[2];
    work->fourth = choices[3];
    work->widths[0] = ((int16_t)(UI_ICSpChoiceWidth(work->first)));
    work->widths[1] = ((int16_t)(UI_ICSpChoiceWidth(work->second)));
    work->widths[2] = ((int16_t)(UI_ICSpChoiceWidth(work->fourth)));
    work->widths[3] = ((int16_t)(UI_ICSpChoiceWidth(work->third)));
#endif
#if !ICSP_FIXED_WIDTH
    if (g_helpSelectorWidths[1] != g_helpSelectorWidths[3]) {
        if (g_helpSelectorWidths[3] < g_helpSelectorWidths[1])
            g_helpSelectorWidths[3] = g_helpSelectorWidths[1];
        else
            g_helpSelectorWidths[1] = g_helpSelectorWidths[3];
    }
    g_helpSelectorSpacing = (((float)(g_helpSelectorWidths[1])) - 128.0f) * 0.5f;
    g_helpSelectorRightTarget = ((float)(g_helpSelectorWidths[1])) + 16.0f;
    g_helpSelectorLeftTarget = -48.0f - ((float)(g_helpSelectorWidths[1]));
#endif
#if ICSP_FIXED_WIDTH
    g_helpSelectorLabelTransition = 0;
    g_helpSelectorPage = 0;
    g_helpSelectorLanguage = GetLanguage();
    if (g_helpSelectorLanguage == 1) {
        g_helpSelectorLabelTransition = 1;
        g_helpSelectorPage = (g_helpSelectorPage + 1) & 1;
    }
#endif
    g_helpSelectorMode = mode;
    g_helpSelectorInitialSelection = mode ? selected : -1;
    return 1;
}

int32_t UI_ICSpIsIdle() {
    if (g_helpSelectorState == 0)
        return 1;
    return 0;
}

int16_t UI_ICSpGetSelectedHelpToken() {
    return (int16_t)g_helpSelectorSelected;
}

void UI_ICQuFreeLabels() {
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    int8_t index;
#elif defined(SHENMUE_S1_SHC)
    int32_t index;
#else
    uint32_t index;
#endif
    for (index = 0; index < 4; ++index) {
        if (g_quickChoiceLabels[index].pvrSurfaceIndex != -1)
            ReleaseSpriteTexture(g_quickChoiceLabels[index].pvrSurfaceIndex);
        g_quickChoiceLabels[index].pvrSurfaceIndex = -1;
    }
}

void UI_ICONResetItemInfoPopup() {
    if (((uint8_t)(UI_GetInputMode())) != 6)
        return;
    g_itemInfoPopupPhase = 0;
    g_itemInfoPopupY = 55.0f;
    g_itemInfoPopupX = -672.0f;
    if (g_itemInfoPopupSurface != -1)
        ReleaseSpriteTexture(g_itemInfoPopupSurface);
    g_itemInfoPopupSurface = -1;
    g_itemInfoPopupVisible = 0;
    UI_ICONSetSubmenuMode(0);
    g_isPlayerGameStateActive = 7;
}

void UI_SetCashOverlayState(uint8_t state);
void CollectionGrid_ReleaseLabelSurface(int16_t *surface);

void UI_ResetConversationDetailsState() {
    switch (((uint8_t)(UI_GetInputMode()))) {
    case 0:
        UI_CloseConversationUIAndReturnToFreeRoam();
        break;
    case 3:
        UI_RequestActionMenuClose(5);
        break;
    case 4:
        UI_ResetForCPCT();
        break;
    case 5:
        UI_SetCashOverlayState(5);
        break;
    case 6:
        UI_ICONResetItemInfoPopup();
        break;
    }
    g_iconRootPhase = 0;
    UI_ICONSetSubmenuMode(0);
    UI_ICONSetModalFlag(15, 0);
    UI_StopPlayingCassettes();
    UI_ICONRestoreInput();
}

void UI_SICNShowNotebookNotification() {
    EnqueueSICN((uint16_t)(UI_SICNQuery(0) | 0x200U), 1);
}

void EnqueueSICN(uint16_t state, uint8_t policy) {
    if (!(g_pauseActiveState & 2) && !g_sicnTask) {
        g_sicnTask = HLib_EnqueueTaskWithoutParameter(UI_SICNCallback, 15, 0);
        if (!g_sicnTask)
            return;
        SICN_SetUiStateBits(state, policy);
        g_sicnPrimaryOverlay.halfScreenY = 424.0f;
        g_sicnPrimaryOverlay.depthOrScale = 8.0f;
        g_sicnPrimaryOverlay.flags14 = 0;
        g_sicnPrimaryOverlay.alignmentType = 5;
        g_sicnTransientStateTimeoutFrames = 300;
        g_sicnCloseRequested = 0;
        g_sicnActive = 1;
        g_sicnSavedPauseState = g_pauseActiveState;
        if (GetQteSessionActive()) {
            if (g_pauseActiveState & 0x20)
                PAUS_ClearFreeState();
        }
        if (state & 0x400U)
            sondExecuteAICACommand(0xaab, 0, 0);
    } else if (g_sicnTask) {
        SICN_SetUiStateBits(((uint16_t)(UI_SICNQuery(0) | state)), ((uint8_t)(policy | UI_SICNQuery(1))));
        if (GetQteSessionActive() && !(g_sicnSavedPauseState & 0x20) && (g_pauseActiveState & 0x20)) {
            g_sicnSavedPauseState = g_pauseActiveState;
            PAUS_ClearFreeState();
        } else {
            g_sicnSavedPauseState = g_pauseActiveState;
        }
        g_sicnTransientStateTimeoutFrames = 300;
    }
}

void UI_SICNClearAll() {
    uint16_t state = 0x0fffU;
    if (UI_SICNQuery(0) & 0x200U)
        state = 0x0dffU;
    SICN_ClearUiStateBits(state);
}

void SICN_ClearUiStateBits(uint16_t state) {
    if (!g_sicnTask)
        return;
    if (g_pauseActiveState & 2) {
        g_sicnCloseRequested = 1;
        return;
    }
    g_uiState &= ((uint16_t)(~state));
    if (!g_uiState) {
        HLib_DestroyTask(g_sicnTask);
        g_sicnTask = nullptr;
        g_sicnActive = 0;
        g_uiState = 0;
    }
    if (GetQteSessionActive()) {
        const int32_t saved = g_sicnSavedPauseState;
        if (saved & 0x20) {
            g_pauseActiveState = saved;
            g_sicnSavedPauseState = 0;
        }
    }
}

uint16_t UI_SICNQuery(int8_t mode) {
    if (((uint8_t)(mode)) == 0)
        return ((int16_t)(g_uiState));
    if (((uint8_t)(mode)) == 1)
        return g_sicnPausePolicy;
    if (((uint8_t)(mode)) == 2)
        return g_sicnActive;
    return 0;
}

void SICN_SetUiStateBits(uint16_t state, uint8_t policy) {
    g_sicnPausePolicy = policy;
    if (!GetQteSessionActive() && (g_pauseActiveState & 0x20))
        state &= 0xfffeU;
    if ((UI_SICNQuery(0) & 0x200U) && !((uint8_t)(GetNotebookHelpOverrideActive())) && ((uint8_t)(UI_GetInputMode())))
        state |= 0x200U;
    g_uiState = state;
    if (!state)
        UI_SICNClearAll();
}

void UI_SICNCallback(TaskData *task) {
    if (g_pauseActiveState & 2) {
        if (!g_sicnPausePolicy)
            g_sicnCloseRequested = 1;
        return;
    }
    if (g_sicnCloseRequested) {
        UI_SICNClearAll();
        return;
    }
    if ((g_uiState & 0x200U) && --g_sicnTransientStateTimeoutFrames < 1) {
        g_uiState &= 0xfdffU;
        if (!g_uiState) {
            UI_SICNClearAll();
            return;
        }
        SICN_SetUiStateBits(g_uiState, 1);
    }
#if SHENMUE_DC_MODS
    if ((MOD_ACTION_SELECTOR_HIDDEN() || MOD_ENABLED(HideHud)) && !g_disableClockAndActionSelector)
        return;
#endif
    if (!GetQteSessionActive() || !(g_pauseActiveState & 0x20))
        SubmitRenderCallback(SICN_PopulateHudPromptIcons, nullptr);
}

static int8_t SICN_GetPromptCount() {
    if (MAPCTRL_HasPendingModuleTransition() || (((int32_t)(g_TMEX_CurrentMode)) > 0 && !((uint8_t)(GetNotebookHelpOverrideActive()))))
        return 0;

    if (g_qteSessionActive == 1)
        return 1;
    if (!((uint8_t)(GetNotebookHelpOverrideActive()))) {
        if (g_sleepSaveTrainingState.scriptResult && ((uint8_t)(UI_GetInputMode())) && !ShouldRun())
            return 1;
        if (SCNC_GetCurrentActionType())
            return 0;
    }
    return 12;
}

bool UI_ICNQHasNotificationSlot() {
    if (!g_sfxNotificationVisible)
        return false;
    if (g_sfxNotificationKind != 2) {
        uint32_t index;
        for (index = 1; index < 5; ++index) {
            if (g_uiState & (1U << index)) {
                if (kNotificationSymbolSprites[g_sfxNotificationSelection] == kSicnPromptSprites[index])
                    return false;
            }
        }
    }
    return true;
}

static bool SICN_IsPromptStateVisible(int16_t index, uint16_t state) {
    if (!(state & 1U))
        return false;
    if (g_sfxNotificationVisible && g_sfxNotificationKind == 1 && index >= 1 && index <= 4)
        return true;
    return true;
}

void SICN_PopulateHudPromptIcons(void *context) {
    uint32_t shade;
    int32_t count;
    uint16_t state;
    int32_t x;
    bool drawn;
    uint32_t halfShade;
    int32_t index;
    if (!g_framePresentationPermission)
        return;
    shade = ((uint32_t)(((int16_t)(g_sfxNotificationPulse))));
    count = SICN_GetPromptCount();
    state = g_uiState;
    x = 576 - (((int32_t)(g_sicnClockSlot)) + g_sicnActive - 1) * 48;
    drawn = false;
    halfShade = shade >> 1U;
    for (index = 0; index < count; ++index, state >>= 1U) {
        uint32_t colour;
        ScreenSpaceParams *sprite;
        float position;
        colour = 0xff000000U;
        if (!SICN_IsPromptStateVisible(((int16_t)(index)), state))
            continue;
        switch (index) {
        case 1:
            colour |= shade;
            break;
        case 2:
        case 10:
            colour |= shade << 16U;
            break;
        case 3:
            colour |= shade << 8U;
            break;
        case 4:
            colour |= (shade << 8U) | (shade << 16U);
            break;
        case 9:
            colour |= (halfShade << 8U) | (halfShade << 16U) | halfShade;
            break;
        default:
            colour |= (shade << 8U) | (shade << 16U) | shade;
            break;
        }
        if (UI_ICNQHasNotificationSlot() && !drawn)
            x -= 48;
        drawn = true;
        sprite = &(g_sicnPrimaryOverlay);
        sprite->pvrSurfaceIndex = kSicnPromptSprites[index];
        sprite->halfScreenY = 424.0f;
        sprite->scaledWidth = kSicnPromptWidths[index];
        sprite->scaledHeight = kSicnPromptHeights[index];
        if (index) {
            sprite->positionScaleX = 1.2f;
            sprite->positionScaleY = 1.2f;
        } else {
            sprite->positionScaleX = 1.0f;
            sprite->positionScaleY = 1.0f;
        }
        sprite->depthOrScale = 8.0f;
        position = ((float)(x));
        sprite->halfScreenX = index == 10 ? 80.0f : position;
        AdjustScreenSpaceWithParams(&(*sprite), colour, 0);
        if (!index) {
            sprite->pvrSurfaceIndex = 295;
            sprite->halfScreenY = 420.0f;
            sprite->scaledWidth = 32;
            sprite->scaledHeight = 32;
            sprite->positionScaleX = 1.7f;
            sprite->positionScaleY = 1.7f;
            sprite->depthOrScale = 7.0f;
            sprite->halfScreenX = position;
            AdjustDefaultScreenSpace(&(*sprite));
        }
        if (index != 10)
            x -= 48;
    }
}

void UI_ICMCFreeLabelSurfaces() {
    int16_t *surface = g_cassetteSurfaces;
    int32_t count;
    for (count = 9; count; --count)
        CollectionGrid_ReleaseLabelSurface(surface++);
}

bool shenPrepareCassetteUI() {
    uint8_t *state = &g_cassetteCollectionUiState;
    int32_t tape;
    for (tape = 0; tape < 28; ++tape) {
        if (GetCassetteTapeCount(((uint8_t)(tape))))
            break;
    }
    if (tape < 28) {
        int32_t open;
        if (g_cassetteCollectionUiState)
            open = 1;
        else
            open = 0;
        if (open)
            return false;
        *state = 1;
        return true;
    }
    return false;
}

bool UI_ICMCBegin() {
    if (shenGetPlayerGameState() == 7 && !UI_ICLISharedItemMenuIsActive() && !((uint8_t)(GetNotebookHelpOverrideActive())) && shenPrepareCassetteUI()) {
        g_cassettePlayFlag = 1;
        return 1;
    }
    return 0;
}

int32_t UI_ICMCIsOpen() {
    if (g_cassetteCollectionUiState)
        return 1;
    return 0;
}

void UI_StopPlayingCassettes() {
    PadCaptureEntry *input;
#if MATCHING
    int32_t active;
#endif
    int32_t open;
    CassettePlayerState *player = &g_cassettePlayerState;
    if (player->state)
        open = 1;
    else
        open = 0;
    if (!open)
        return;
    UI_ICMCFreeLabelSurfaces();
    if ((*(&input) = g_icmcInput) && PADC_IsEntryCaptured(input)) {
        PadCaptureEntry **cached = &g_cassetteUiCachedInput;
        if (*cached)
            shenUpdateInputsInto(*cached);
    }
    if (player->playing) {
        ExecuteCassetteSND(&g_cassetteSound);
        player->playing = 0;
    }
    g_cassettePanelX = -660.0f;
    player->state = 0;
    player->active = 0;
    g_cassetteVisibleCount = 1;
    player->dialogue = nullptr;
#if MATCHING
    active = 0;
    if (active)
        g_batteryDecrementMask |= 2;
    else
#endif
        g_batteryDecrementMask &= 0xfdU;
}

void UI_ICLIResetSharedItemMenu() {
    SharedItemLookState *work;
    const MapControlData *control;
    work = &(g_sharedItemLookState);
    if (work->owner) {
        PAKF_ReleaseCharacterModel(work->owner);
        work->owner = nullptr;
        work->model = nullptr;
    }
    work->entry = nullptr;
    g_iconDeferredAction = 0;
    if (!g_sharedItemMenuState)
        return;
    if (g_collectionGridPhase == CollectionGridPhase_Inactive && !((uint8_t)(shenGetPlayerGameState()))) {
        UI_ICONSetModalFlag(5, 1);
        UI_ICONSetSubmenuMode(5);
    }
    UI_SetDefaultHelp(work->savedHelpToken, work->savedHelpButton);
    if (work->savedSicnActive)
        SICN_SetUiStateBits(work->savedSicnState, ((uint8_t)(work->savedSicnPausePolicy)));
    else
        UI_SICNClearAll();
    work->scriptOpened = 0;
    CAME_SetFieldOfView(work->savedFieldOfView);
    SetNewAuthorGameState(work->savedAuthorState);
    ApplyPendingGameState(work->savedPendingState);
    CAME_SetEyePosition(&work->savedEye);
    CAME_SetTargetPosition(&work->savedTarget);
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo) {
        CHAR_SetMotionFlags(control->ryo, 3, work->savedMotionVisible);
        CHAR_SetShadowVisible(control->ryo, work->savedShadowVisible);
    }
    if (work->input && PADC_IsEntryCaptured(work->input))
        shenUpdateInputsInto(work->previousInput);
    work->state = 0;
    EnqueueEWZO(1, 0, 0);
}

bool Load3DCassetteModelForInventory(int16_t item, bool cassette) {
    SharedItemLookState *work = &(g_sharedItemLookState);
    work->cassette = ((uint8_t)(cassette));
    if ((work->state && ((uint8_t)(GetNotebookHelpOverrideActive()))) || item < 0)
        return false;
    if (cassette) {
        const CassetteTapeState *tape = nullptr;
        if (item < 32) {
            uint32_t index;
            for (index = 0; index < 32; ++index) {
                const CassetteTapeState *entry = &g_playerStats.cassetteTapes[index];
                if (((int8_t)(entry->id)) == item) {
                    tape = entry;
                    break;
                }
            }
        }
        if (!tape)
            return false;
        work->item = item;
        work->state = 2;
        work->entry = &g_cassetteCatalog[((size_t)(item))].entry;
    } else {
        if (item == 3 || !GetInventoryItemCount(((uint16_t)(item))))
            return false;
        work->item = item;
        work->state = 2;
        work->entry = &g_ownedItemCatalog[((size_t)(item))];
    }
    return true;
}

bool UI_ICLISharedItemMenuIsActive() {
    if (g_sharedItemMenuState)
        return 1;
    return 0;
}

void InitializeSleepSaveTrainingMenu() {
    g_sleepSaveTrainingState.state = 0;
    g_sleepSaveTrainingState.retained15 = 0;
    g_sleepSaveTrainingState.selection = 4;
    g_sleepSaveTrainingState.active = 0;
    g_sleepSaveTrainingState.requested = 0;
    g_sleepSaveTrainingState.scriptResult = 0;
    g_sleepSaveTrainingState.mode = 1;
}

void UI_ResetForCPCT() {
    if (((uint8_t)(UI_GetInputMode())) != 4)
        return;
    g_helpSelectorState = 0;
    UI_ICONSetSubmenuMode(0);
    UI_ICONSetModalFlag(10, 0);
    UI_ICQuFreeLabels();
    g_helpSelectorRequested = 0;
    g_quickChoicePanelX = -176.0f;
    UI_ICONRestoreInput();
    UI_SetDefaultHelp(g_helpSelectorSavedHelpToken, g_helpSelectorSavedHelpButton);
    if (g_helpSelectorSavedPauseState & 0x20) {
        g_pauseActiveState = g_helpSelectorSavedPauseState;
        g_helpSelectorSavedPauseState = 0;
    }
}

int32_t UI_GetCachedInput(uint8_t index) {
    return ((int16_t)(g_iconInputCache[index]));
}

void UI_ICONRequestSystemMenuClose() {
    g_iconRootPhase = 5;
}

void UI_ICONRestoreInput() {
    PadCaptureEntry *input;
    if ((*(&input) = g_iconInput) && PADC_IsEntryCaptured(input)) {
        PadCaptureEntry **previous = &g_iconPreviousInput;
        if (*previous) {
            shenUpdateInputsInto(*previous);
            *previous = nullptr;
        }
    }
    g_isPlayerGameStateActive = 7;
}

void UI_ICMoWaitCloseAnimation() {
    if (((uint8_t)(UI_GetInputMode())) == 5)
        g_cashOverlayState = 5;
}

void InitializePlayerGameState() {
    g_iconInput = nullptr;
    g_iconPreviousInput = nullptr;
    g_isPlayerGameStateActive = 7;
    g_iconRootPhase = 0;
    UI_ICONSetSubmenuMode(0);
    UI_ICONSetModalFlag(15, 0);
    g_iconConversationLock = 0;
}

void UI_RequestActionMenuClose() {
}

#if SHENMUE_IS_S1
int32_t UI_ReturnZero_0() {
    return 0;
}
#endif

#if SHENMUE_IS_S1
void UI_NoOp_3() {
}
#endif

#if SHENMUE_IS_S1
void UI_NoOp_4() {
}
#endif

#if SHENMUE_IS_S1
void UI_NoOp_5() {
}
#endif

#if SHENMUE_IS_S1
int32_t UI_ReturnOne_0() {
    return 1;
}
#endif

#if SHENMUE_IS_S1
void UI_NoOp_6() {
}
#endif

#if SHENMUE_IS_S1
void UI_NoOp_7() {
}
#endif

#if SHENMUE_IS_S1
int32_t UI_ReturnOne_1() {
    return 1;
}
#endif

void UI_CloseConversationUIAndReturnToFreeRoam() {
    const MapControlData *control;
    if (((uint8_t)(UI_GetInputMode())))
        return;
    CloseNotebook();
    TMEX_ForceClosePresentation();
    shenRefreshUI();
    UI_ICLIResetSharedItemMenu();
    CollectionGrid_ResetForConversation();
    UI_StopPlayingCassettes();
    g_iconSystemMenuState = 7;
    g_iconDeferredAction = 0;
    CAME_SetConversationInactive(1);
    SetNewAuthorGameState(0);
    g_iconCameraTransitionMode = 0;
    UI_ICONRequestSystemMenuClose();
    g_itemInfoPopupX = -672.0f;
    g_iconItemMenuPhase = 0;
    UI_ICONSetModalFlag(5, 0);
    CollectionGrid_ReleaseLabelSurface(&g_itemInfoPopupSurface);
    UI_SetDefaultHelp(g_iconSavedHelpToken, g_iconSavedHelpButton);
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo) {
        CHAR_SetMotionFlags(control->ryo, 3, g_iconSavedMotionVisible);
        CHAR_SetShadowVisible(control->ryo, g_iconSavedShadowVisible);
        CHAR_SetRenderOpacity(control->ryo, 1.0f);
    }
    UI_SICNClearAll();
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int16_t kSicnPromptSprites[12] = {294, 265, 264, 269, 268, 298, 297, 293, 296, 2, 302, 245};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int16_t kSicnPromptWidths[12] = {64, 32, 32, 32, 32, 32, 32, 32, 32, 32, 128, 32};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int16_t kSicnPromptHeights[12] = {64, 32, 32, 32, 32, 32, 32, 32, 32, 32, 64, 32};
#endif
