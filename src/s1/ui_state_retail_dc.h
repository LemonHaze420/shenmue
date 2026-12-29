#if !defined(__cplusplus) && !defined(SHENMUE_S1_UI_STATE_RETAIL_DC_HPP)
#define SHENMUE_S1_UI_STATE_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/padc_dc.h"
#include "s1/ui_sleep_save_dc.h"
#include "common/math_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/qte_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

typedef SleepSaveTrainingControl SleepSaveTrainingState;

struct InventoryGridState {
    int16_t ownedEntries;
    uint16_t ownedItems;
    uint32_t pendingAction;
    uint32_t cursorPulse;
    int32_t savedMotionVisible;
    int32_t savedShadowVisible;
    int8_t selectionPage;
    int8_t selectionSlot;
    int8_t pages;
    int8_t slotsPerPage;
    SHEN_BYTE retained18[2];
    int16_t menuSelection;
};



struct SharedItemLookState {
    int16_t item;
    int16_t state;
    SHEN_CONST OwnedItemCatalogEntry *entry;
    uint8_t cassette;
    SHEN_BYTE retained09[3];
    float scale;
    float maximumScale;
    float minimumScale;
    uint32_t yaw;
    Vector3 position;
    int32_t lightYaw;
    int32_t savedAuthorState;
    int32_t savedPendingState;
    int32_t savedFieldOfView;
    int32_t savedShadowVisible;
    int32_t savedMotionVisible;
    Vector3 savedEye;
    Vector3 savedTarget;
    uint16_t savedSicnState;
    uint16_t savedSicnPausePolicy;
    uint16_t savedSicnActive;
    SHEN_BYTE retained5e[2];
    Mt5Object *model;
    PackModel *owner;
    PadCaptureEntry *previousInput;
    PadCaptureEntry *input;
    CVWKRuntimeSlot *dialogue;
    uint8_t scriptOpened;
    int8_t savedHelpToken;
    uint8_t savedHelpButton;
    SHEN_BYTE retained77;
    uint16_t remarkAnimationSet;
    uint16_t remarkMove;
    int32_t teachFrames;
};






extern uint8_t g_inventoryControlValue9;
extern uint8_t g_defaultHelpTokenId;
extern uint8_t g_currentHelpTokenId;
extern uint8_t g_helpButtonId;
extern uint16_t g_currentHelpIconState;
void UI_SetDefaultHelp(int8_t token, uint8_t button);
int32_t UI_GetDefaultHelp(int32_t token);
void LoadRetrySprite(uint8_t sprite);
void shenLoadSprite(int8_t transition, uint8_t fadeTicks, uint8_t button);
void UI_SICNShowNotebookNotification();
void EnqueueSICN(uint16_t state, uint8_t policy);
uint16_t UI_SICNQuery(int8_t mode);
void SICN_SetUiStateBits(uint16_t state, uint8_t policy);
void UI_SICNClearAll();
void SICN_ClearUiStateBits(uint16_t state);

extern InventoryGridState g_inventoryGridState;
void UI_ICONRecomputeInventoryGrid();
void UI_ICONRepairInventorySelection();
void UI_ICONClampInventorySelection(InventoryGridState *grid);

#define g_sleepSaveTrainingState (g_sleepSaveTrainingWork.u.control)
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void UI_ICSVRequest(uint8_t mode);
#else
void UI_ICSVRequest(int8_t mode);
#endif
int32_t UI_ICSVGetScriptResult();
void UI_ICSVSetScriptResult(int8_t result);
#if defined(SHENMUE_S1_SHC)
int32_t UI_ICSVGetMenuStatus();
#endif
extern uint16_t g_iconInputCache[3];
int32_t UI_GetCachedInput(uint8_t index);
extern PadCaptureEntry *g_iconInput;
extern PadCaptureEntry *g_iconPreviousInput;
extern uint8_t g_isPlayerGameStateActive;
extern uint8_t g_iconRootPhase;
extern uint16_t g_iconOverlayMode;
extern uint32_t g_iconConversationLock;

#define g_qteTimeoutStepFrames (g_qteOverlayWork.timeoutStepFrames)
#define g_qteTimeoutAccumulatedFrames (g_qteOverlayWork.timeoutAccumulatedFrames)
#define g_qteTimeoutPendingBonusFrames (g_qteOverlayWork.timeoutPendingBonusFrames)
#define g_qteTimeoutMaximumFrames (g_qteOverlayWork.timeoutMaximumFrames)
#define g_qteTimeoutBoostEnabled (g_qteOverlayWork.timeoutBoostEnabled)
void UI_SetQteTimeoutBoost(int32_t enabled);
int32_t UI_GetQteTimeoutBoost();
int32_t UI_GetQteTimeoutBoostCount();
void UI_SetQteTimeoutStepFrames(int16_t frames);
void UI_SetQteTimeoutPendingBonusFrames(int16_t frames);
void UI_SetQteTimeoutMaximumFrames(int16_t frames);

extern int8_t g_actionMenuState;
int32_t UI_IsActionMenuInactive();
int32_t UI_GetInputMode();
void UI_ICONSetInputMode(int8_t mode);
void UI_DrawIconFrame(float x, float y, float depth, int32_t segments);
void UI_SetIconMenuEnabled(uint32_t enabled);
void UI_RequestActionMenuClose();
void UI_ICONRequestNotification(uint32_t mask, int16_t delay, int16_t frames, uint16_t state);
int32_t UI_ICONNotificationIsFadingOut();
int32_t UI_ICSpRequest(int16_t *choices, int16_t frames, int16_t selected, int16_t mode);
int32_t UI_ICSpIsIdle();
int16_t UI_ICSpGetSelectedHelpToken();
void UI_ICMoRequest(int32_t value, int32_t useCash);
int32_t UI_ICMoIsIdle();
void UI_ICMoBeginSelector(int16_t maximumValue, int16_t frames);
int32_t UI_ICMoSelectorIsIdle();
int32_t UI_ICMoGetSelectorResult();
void UI_ResetConversationDetailsState();
void UI_ICMoWaitCloseAnimation();
void UI_ResetForCPCT();
void UI_CloseConversationUIAndReturnToFreeRoam();
bool UI_ICLISharedItemMenuIsActive();
void UI_ICLIResetSharedItemMenu();
void UI_ICLISetSharedItemPreview(int16_t item);
bool Load3DCassetteModelForInventory(int16_t item, bool cassette);
void UI_StopPlayingCassettes();
int32_t UI_ICMCIsOpen();
void UI_ICMCFreeLabelSurfaces();
bool shenPrepareCassetteUI();
bool UI_ICMCBegin();
void UI_ICONStartItemInfoPopup(int16_t item);
int32_t UI_ICONAdvanceItemInfoPopup();
int32_t UI_ICONIsItemInfoPopupActive();
void UI_ICONSetSubmenuMode(int8_t mode);
int32_t UI_ICONHasSubmenuMode(uint8_t mode);
void UI_ICONSetModalFlag(uint8_t index, uint8_t enabled);
uint32_t UI_ICONGetModalFlag(uint8_t index);
void UI_ICONRestoreInput();
void UI_ICONCaptureInput(int8_t mode);
void UI_ICQuFreeLabels();
void UI_ICONResetItemInfoPopup();
bool UI_ICONRequestSystemMenu();
void UI_ICONRequestSystemMenuClose();

extern Task *g_sicnTask;
extern uint16_t g_uiState;
extern uint8_t g_sicnPausePolicy;
extern uint8_t g_sicnActive;
extern uint8_t g_sicnCloseRequested;
extern const int16_t kSicnPromptSprites[12];
extern const int16_t kSicnPromptWidths[12];
extern const int16_t kSicnPromptHeights[12];
#define g_sfxNotificationPulse (g_iconNotificationWork.timer)
#define g_sfxNotificationKind (g_iconNotificationWork.kind)
#define g_sfxNotificationVisible (g_iconNotificationWork.fadeCounter)
#define g_sfxNotificationSelection (g_iconNotificationWork.selection)
extern uint8_t g_sicnClockSlot;
bool UI_ICNQHasNotificationSlot();
extern int32_t g_sicnSavedPauseState;
extern int16_t g_sicnTransientStateTimeoutFrames;
void UI_SICNCallback(TaskData *data);
void SICN_PopulateHudPromptIcons(void *data);

extern int32_t g_helpRetrySurfaces[5];
extern int32_t g_helpIconSurfaces[3];
extern uint8_t g_helpRetryId;
extern uint8_t g_helpTransitionCommand;
extern uint8_t g_helpTransitionPending;
extern uint16_t g_helpRetryPromptRequested;
extern uint16_t g_helpAlphaStep;

struct CassettePlayerState {
    uint8_t state;
    uint8_t active;
    int8_t selection;
    int8_t first;
    int8_t playingTape;
    uint8_t playing;
    int16_t ownedCount;
    int16_t savedHelpToken;
    int16_t savedHelpButton;
    CVWKRuntimeSlot *dialogue;
};



extern CassettePlayerState g_cassettePlayerState;
#define g_cassetteCollectionUiState (g_cassettePlayerState.state)
#define g_icmcCassetteIsPlayerActive (g_cassettePlayerState.active)
#define g_cassettePlaying (g_cassettePlayerState.playing)
extern uint8_t g_cassettePlayFlag;
#define g_currentCassetteDialogue (g_cassettePlayerState.dialogue)
extern uint8_t g_cassetteVisibleCount;
extern IconMenuPosition g_cassettePanelPosition;
#define g_cassettePanelX (g_cassettePanelPosition.x)
extern uint8_t g_iconMenuCloseRequested;
extern PadCaptureEntry *g_icmcInput;
extern PadCaptureEntry *g_cassetteUiCachedInput;
extern int16_t g_cassetteSurfaces[9];
extern CassetteSoundState g_cassetteSound;

extern uint32_t g_iconModalFlags;
extern uint8_t g_cashOverlayState;
extern uint8_t g_cashDisplayCurrency;
extern int16_t g_cashOverlayMode;
extern int32_t g_cashBalanceTarget;
extern uint8_t g_cashBalanceAnimating;
extern int32_t g_cashSelectorResult;
extern int32_t g_cashSelectorMaximum;
extern uint8_t g_cashSelectorActive;
extern int16_t g_cashSelectorTimeout;
extern SharedItemLookState g_sharedItemLookState;
#define g_sharedItemMenuState (g_sharedItemLookState.state)
#define g_itemLookScriptOpened (g_sharedItemLookState.scriptOpened)
extern uint16_t g_iconDeferredAction;
extern uint8_t g_iconSystemMenuState;
#define g_iconCameraTransitionMode (g_iconCameraTransition.mode)
extern uint8_t g_iconItemMenuPhase;
#define g_iconSavedMotionVisible (g_inventoryGridState.savedMotionVisible)
#define g_iconSavedShadowVisible (g_inventoryGridState.savedShadowVisible)
extern int8_t g_iconSavedHelpToken;
extern uint8_t g_iconSavedHelpButton;
extern const char *kHelpSelectorTexts[70][2];
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
#define ICSP_FIXED_WIDTH 1
#else
#define ICSP_FIXED_WIDTH 0
#endif

#if defined(SHENMUE_S1_SHC)
extern uint8_t g_helpSelectorState;
extern uint8_t g_helpSelectorRequested;
extern int16_t g_helpSelectorChoices[4];
extern uint16_t g_helpSelectorSelected;
extern uint16_t g_helpSelectorFrames;
extern uint16_t g_helpSelectorElapsed;
#if ICSP_FIXED_WIDTH
#define g_helpSelectorLeftTarget (-176.0f)
#define g_helpSelectorRightTarget 144.0f
extern uint8_t g_helpSelectorPage;
extern uint8_t g_helpSelectorLabelTransition;
#else
extern float g_helpSelectorRightTarget;
extern float g_helpSelectorLeftTarget;
extern int16_t g_helpSelectorWidths[4];
extern float g_helpSelectorSpacing;
#endif
extern int8_t g_helpSelectorSavedHelpToken;
extern uint8_t g_helpSelectorSavedHelpButton;
#if ICSP_FIXED_WIDTH
extern uint8_t g_helpSelectorLanguage;
#endif
extern uint16_t g_helpSelectorInitialSelection;
extern int16_t g_helpSelectorMode;
extern int32_t g_helpSelectorSavedPauseState;
#else
#define g_helpSelectorState (g_helpSelectorWork.state)
#define g_helpSelectorRequested (g_helpSelectorWork.requested)
#define g_helpSelectorSelected (g_helpSelectorWork.selected)
#define g_helpSelectorFrames (g_helpSelectorWork.frames)
#define g_helpSelectorElapsed (g_helpSelectorWork.elapsed)
#define g_helpSelectorRightTarget (g_helpSelectorWork.rightTarget)
#define g_helpSelectorLeftTarget (g_helpSelectorWork.leftTarget)
#define g_helpSelectorWidths (g_helpSelectorWork.widths)
#define g_helpSelectorSpacing (g_helpSelectorWork.spacing)
#define g_helpSelectorSavedHelpToken (g_helpSelectorWork.previousHelpToken)
#define g_helpSelectorSavedHelpButton (g_helpSelectorWork.previousHelpButton)
#define g_helpSelectorInitialSelection (g_helpSelectorWork.initialSelection)
#define g_helpSelectorMode (g_helpSelectorWork.mode)
#define g_helpSelectorSavedPauseState (g_helpSelectorWork.savedPauseState)
#endif
extern IconMenuPosition g_quickChoicePosition;
extern ScreenSpaceParams g_quickChoiceBackgrounds[4];
extern ScreenSpaceParams g_quickChoiceLabels[4];
#define g_quickChoicePanelX (g_quickChoicePosition.x)
extern uint8_t g_itemInfoPopupPhase;
#define g_itemInfoPopupX (g_iconMenuPosition.x)
#define g_itemInfoPopupY (g_iconMenuPosition.y)
extern int16_t g_itemInfoPopupSurface;
extern uint8_t g_itemInfoPopupVisible;

void InitializePlayerGameState();
void InitializeSleepSaveTrainingMenu();
uint8_t shenGetPlayerGameState();

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void UI_ICMoShowCurrentBalance(uint8_t show);

#endif

#endif
