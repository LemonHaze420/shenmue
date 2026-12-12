#if !defined(__cplusplus) && !defined(SHENMUE_S1_UI_DC_HPP)
#define SHENMUE_S1_UI_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/screen_space_dc.h"
struct IconMenuPosition {
    float x;
    float y;
    float speed;
    float retained0c;
    float depth;
    uint16_t retained14;
    uint16_t retained16;
};

struct SleepSaveTrainingControl {
    float x;
    float y;
    float speed;
    float retained0c;
    float depth;
    uint8_t state;
    uint8_t retained15;
    int8_t pulseChoice;
    int8_t selection;
    uint8_t active;
    uint8_t requested;
    int8_t scriptResult;
    int8_t mode;
};

struct SleepSaveTrainingWork {
    union {
        SleepSaveTrainingControl control;
        IconMenuPosition position;
    } u;
    PadCaptureEntry *previousInput;
    PadCaptureEntry *input;
    union {
        uint32_t retained24;
        int16_t savedHelpToken;
    } u1;
    int32_t saveDisplayRequest;
};

extern IconMenuPosition g_iconMenuPosition;
extern int32_t g_commonIconSpriteCount;
extern int32_t g_iconSystemMenuInputEnabled;
extern uint8_t g_iconRootActive;
void UI_ICONSetSystemMenuInputEnabled(int32_t enabled);
int32_t UI_IconSlideIn(IconMenuPosition *position, float target);
int32_t UI_IconSlideOut(IconMenuPosition *position, float target);

struct IconNotificationWork {
    uint16_t timer;
    uint16_t step;
    uint16_t phase;
    uint16_t repeat;
    int16_t delay;
    uint16_t mode;
    uint16_t owners;
    uint8_t state;
    uint8_t kind;
    uint8_t fadeCounter;
    uint8_t selection;
    uint16_t retained12;
    ScreenSpaceParams presentation;
};





#if SHENMUE_IS_S1
SHEN_INLINE constexpr uint16_t kNotificationSymbolSprites[5] = {264, 265, 268, 269, 8};
#else
SHEN_INLINE constexpr uint16_t kNotificationSymbolSprites[5] = {18, 19, 23, 24, 8};
#endif
extern IconNotificationWork g_iconNotificationWork;
extern const uint16_t kNotificationButtonCodes[4];
extern const uint8_t kIconDirectionInputCodes[16];
uint8_t UI_DecodeInputCode(uint16_t input, uint8_t allowedDirections);

struct HelpSelectorWork {
    uint8_t state;
    uint8_t requested;
    int16_t first;
    int16_t second;
    int16_t fourth;
    int16_t third;
    int16_t selected;
    uint16_t frames;
    uint16_t elapsed;
#if SHENMUE_IS_S1
    float rightTarget;
    float leftTarget;
    int16_t widths[4];
    float spacing;
    int8_t previousHelpToken;
    uint8_t previousHelpButton;
    int16_t initialSelection;
    int16_t mode;
    SHEN_BYTE retained2a[2];
    int32_t savedPauseState;
#else
    uint8_t page;
    uint8_t labelTransition;
    int8_t previousHelpToken;
    uint8_t previousHelpButton;
    uint8_t areaJumpActive;
#endif
};


extern HelpSelectorWork g_helpSelectorWork;

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "s1/screen_space_dc.h"

#define UI_ProcessMessageBox SRCH_ExecuteCommand
int32_t UI_ProcessMessageBox(int32_t mode);

struct IconSpriteFrame {
    uint32_t bank;
    float u0, v0, u1, v1;
};

extern const float kSicnPositions[7];
extern const int32_t kSicnSpriteIds[7];
extern const int16_t kSicnWidths[7];
extern const int16_t kSicnHeights[7];
extern const float kSicnScales[7];
int32_t UI_SICNQuery(uint8_t mode);
void UI_SICNSetState(uint32_t state, int8_t policy);
void UI_SICNEnqueue(uint32_t state, int8_t policy);
void UI_SICNClearAll();

struct CashOverlayWork {
    uint8_t state;
    SHEN_BYTE retained01[3];
    IconMenuPosition selectorPosition;
    SHEN_BYTE retained1c[4];
    uint8_t selectorState;
    SHEN_BYTE retained21[3];
    int32_t displayedBalance;
    int8_t currency;
    SHEN_BYTE retained29[3];
    int32_t targetBalance;
    int32_t balanceStep;
    uint8_t balanceAnimating;
    SHEN_BYTE retained35[3];
    int32_t selectorResult;
};







struct ActionMenuWork {
    uint8_t state;
    SHEN_BYTE retained01;
    int16_t selection;
    uint16_t mode;
    int8_t previousHelpToken;
    uint8_t previousHelpButton;
};



extern const int16_t kHelpTokenCounts[10];
extern CashOverlayWork g_cashOverlayWork;
extern uint32_t g_cashOverlayUseCash;
extern int16_t g_cashSelectorDefaults[4];
extern ActionMenuWork g_actionMenuWork;
extern uint8_t g_defaultHelpTokenId;
extern uint8_t g_currentHelpTokenId;
extern uint8_t g_helpButtonId;
extern uint16_t g_currentHelpIconState;
void UI_SetDefaultHelp(int8_t token, uint8_t button);
int32_t UI_GetDefaultHelp(int32_t token);
void UI_ICMoResetSelectorDefaults();
void UI_ICSpSetActionMenuMode(uint16_t mode);
void UI_ICSpSetChoices(int16_t first, int16_t second, int16_t third, int16_t fourth);

SHEN_INLINE constexpr IconSpriteFrame kIconSpriteFrames[] = {{8, 0.5f, 0.25f, 0.75f, 0.5f}, {8, 0.0f, 0.75f, 0.25f, 1.0f}, {8, 0.75f, 0.875f, 1.0f, 1.0f},
    {8, 0.75f, 0.75f, 1.0f, 0.875f}, {8, 0.75f, 0.625f, 1.0f, 0.75f}, {8, 0.25f, 0.75f, 0.5f, 1.0f}, {8, 0.375f, 0.5f, 0.5f, 0.75f},
    {8, 0.75f, 0.5f, 0.625f, 0.75f}, {8, 0.625f, 0.5f, 0.75f, 0.75f}, {8, 0.75f, 0.5f, 1.0f, 0.625f}, {8, 0.5f, 0.75f, 0.75f, 1.0f},
    {11, 0.0f, 0.0f, 0.25f, 0.25f}, {11, 0.0f, 0.25f, 0.5f, 0.5f}, {11, 0.5f, 0.25f, 1.0f, 0.5f}, {10, 0.0f, 0.0f, 1.0f, 1.0f}, {9, 0.0f, 0.5f, 0.5f, 1.0f},
    {11, 0.0f, 0.5f, 1.0f, 1.0f}, {0, 0.0f, 0.0f, 1.0f, 1.0f}, {7, 0.0f, 0.25f, 0.25f, 0.5f}, {7, 0.25f, 0.25f, 0.5f, 0.5f}, {7, 0.5f, 0.0f, 0.75f, 0.25f},
    {7, 0.0f, 0.0f, 0.25f, 0.25f}, {7, 0.25f, 0.0f, 0.5f, 0.25f}, {7, 0.5f, 0.25f, 0.75f, 0.5f}, {7, 0.75f, 0.25f, 1.0f, 0.5f}, {1, 0.0f, 0.0f, 1.0f, 1.0f},
    {7, 0.75f, 0.5f, 1.0f, 0.75f}, {2, 0.0f, 0.0f, 1.0f, 1.0f}, {3, 0.0f, 0.0f, 1.0f, 1.0f}, {4, 0.0f, 0.0f, 1.0f, 1.0f}, {7, 0.5f, 0.5f, 0.75f, 0.75f},
    {7, 0.5f, 0.75f, 1.0f, 1.0f}, {9, 0.5f, 0.0f, 1.0f, 0.5f}, {11, 0.25f, 0.0f, 0.5f, 0.25f}, {9, 0.5f, 0.5f, 1.0f, 1.0f}, {7, 0.0f, 0.5f, 0.25f, 0.75f},
    {7, 0.25f, 0.5f, 0.5f, 0.75f}, {7, 0.0f, 0.75f, 0.25f, 1.0f}, {7, 0.25f, 0.75f, 0.5f, 1.0f}, {7, 0.75f, 0.0f, 1.0f, 0.25f}, {8, 0.0f, 0.0f, 0.25f, 0.25f},
    {8, 0.25f, 0.0f, 0.5f, 0.25f}, {8, 0.5f, 0.0f, 0.75f, 0.25f}, {13, 0.0f, 0.5f, 1.0f, 1.0f}, {12, 0.0f, 0.75f, 1.0f, 1.0f}, {8, 0.75f, 0.25f, 1.0f, 0.5f},
    {8, 0.0f, 0.625f, 0.125f, 0.75f}, {8, 0.125f, 0.625f, 0.25f, 0.75f}, {8, 0.25f, 0.625f, 0.375f, 0.75f}, {8, 0.0f, 0.5f, 0.125f, 0.625f},
    {8, 0.125f, 0.5f, 0.25f, 0.625f}, {8, 0.25f, 0.5f, 0.375f, 0.625f}, {8, 0.0f, 0.375f, 0.125f, 0.5f}, {8, 0.125f, 0.375f, 0.25f, 0.5f},
    {8, 0.25f, 0.375f, 0.375f, 0.5f}, {8, 0.375f, 0.375f, 0.5f, 0.5f}, {8, 0.0f, 0.25f, 0.125f, 0.375f}, {8, 0.125f, 0.25f, 0.25f, 0.375f},
    {8, 0.25f, 0.25f, 0.375f, 0.375f}, {8, 0.375f, 0.25f, 0.5f, 0.375f}, {13, 0.0f, 0.0f, 0.5f, 0.5f}, {13, 0.5f, 0.375f, 0.625f, 0.5f},
    {5, 0.0f, 0.75f, 0.25f, 1.0f}, {5, 0.25f, 0.75f, 0.5f, 1.0f}, {5, 0.5f, 0.75f, 0.75f, 1.0f}, {5, 0.75f, 0.75f, 1.0f, 1.0f}, {5, 0.0f, 0.5f, 0.25f, 0.75f},
    {5, 0.25f, 0.5f, 0.5f, 0.75f}, {5, 0.5f, 0.5f, 0.75f, 0.75f}, {5, 0.75f, 0.5f, 1.0f, 0.75f}, {5, 0.0f, 0.25f, 0.25f, 0.5f}, {5, 0.25f, 0.25f, 0.5f, 0.5f},
    {5, 0.5f, 0.25f, 0.75f, 0.5f}, {5, 0.75f, 0.25f, 1.0f, 0.5f}, {5, 0.0f, 0.0f, 0.25f, 0.25f}, {5, 0.25f, 0.0f, 0.5f, 0.25f}, {5, 0.5f, 0.0f, 0.75f, 0.25f},
    {5, 0.75f, 0.0f, 1.0f, 0.25f}, {6, 0.0f, 0.75f, 0.25f, 1.0f}, {6, 0.25f, 0.75f, 0.5f, 1.0f}, {6, 0.5f, 0.75f, 0.75f, 1.0f}, {6, 0.75f, 0.75f, 1.0f, 1.0f},
    {6, 0.0f, 0.5f, 0.25f, 0.75f}, {6, 0.25f, 0.5f, 0.5f, 0.75f}, {6, 0.5f, 0.5f, 0.75f, 0.75f}, {6, 0.75f, 0.5f, 1.0f, 0.75f}, {6, 0.0f, 0.25f, 0.25f, 0.5f},
    {6, 0.25f, 0.25f, 0.5f, 0.5f}, {6, 0.5f, 0.25f, 0.75f, 0.5f}, {6, 0.75f, 0.25f, 1.0f, 0.5f}, {6, 0.0f, 0.0f, 0.25f, 0.25f}, {6, 0.25f, 0.0f, 0.5f, 0.25f},
    {6, 0.5f, 0.0f, 0.75f, 0.25f}, {6, 0.75f, 0.0f, 1.0f, 0.25f}, {14, 0.0f, 0.75f, 0.25f, 1.0f}, {14, 0.25f, 0.75f, 0.5f, 1.0f},
    {14, 0.5f, 0.75f, 0.75f, 1.0f}, {14, 0.75f, 0.75f, 1.0f, 1.0f}, {14, 0.0f, 0.5f, 0.25f, 0.75f}, {14, 0.25f, 0.5f, 0.5f, 0.75f},
    {14, 0.5f, 0.5f, 0.75f, 0.75f}, {14, 0.75f, 0.5f, 1.0f, 0.75f}, {14, 0.0f, 0.25f, 0.25f, 0.5f}, {14, 0.25f, 0.25f, 0.5f, 0.5f},
    {14, 0.5f, 0.25f, 0.75f, 0.5f}, {14, 0.75f, 0.25f, 1.0f, 0.5f}, {14, 0.0f, 0.0f, 0.25f, 0.25f}, {14, 0.25f, 0.0f, 0.5f, 0.25f},
    {9, 0.0f, 0.25f, 0.5f, 0.5f}, {14, 0.5f, 0.0f, 0.75f, 0.25f}, {7, 0.0f, 0.25f, 0.25f, 0.5f}};

extern int32_t g_commonIconTextures[15];
extern int8_t g_uiInputMode;
extern int8_t g_iconSubmenuMode;
void UI_ICONSetSubmenuMode(int8_t mode);
int32_t UI_ICONHasSubmenuMode(uint8_t mode);
extern int8_t g_iconSystemMenuSelection;
#include "s1/ui_item_menu_dc.h"
#define g_itemPreviewState (g_itemLookWork.state)
extern SleepSaveTrainingWork g_sleepSaveTrainingWork;
#define g_sleepSaveTrainingRequestState (g_sleepSaveTrainingWork.u.control.requested)
#define g_sleepSaveTrainingScriptResult (g_sleepSaveTrainingWork.u.control.scriptResult)
#define g_sleepSaveTrainingMode (g_sleepSaveTrainingWork.u.control.mode)

int32_t EnqueueICON();
int32_t UI_GetInputMode();
bool UI_InventoryAllowsClock();
int32_t UI_ICSpBeginBinarySelector(int16_t first, int16_t second, int16_t third, int16_t fourth, uint16_t fifth);
int32_t UI_ICSpBinarySelectorComplete();
int16_t UI_ICSpGetSelectedHelpToken();
void UI_ICSVRequest(int8_t mode);
int32_t UI_ICSVGetScriptResult();
void UI_ICSVSetScriptResult(int8_t result);
int32_t UI_ICSpRequest(int16_t first, int16_t second, int16_t third, int16_t fourth, uint16_t fifth);
int32_t UI_ICSpIsIdle();
void UI_ICSpRequestActionMenu(uint32_t mode);
int32_t UI_ICSpActionMenuComplete();
int16_t UI_ICSpActionMenuResult();
void UI_ICMoRequest(int32_t value, int32_t useCash);
int32_t UI_ICMoIsIdle();
void UI_ICMoShowCurrentBalance(bool show);
void UI_ICMoBeginSelector(int32_t first, int32_t second, int32_t third, int32_t fourth);
int32_t UI_ICMoSelectorIsIdle();
int32_t UI_ICMoGetSelectorResult();
void UI_ICONRequestNotification(uint32_t mask, int16_t delay, int16_t frames, uint16_t state);
int32_t UI_ICONNotificationIsFadingOut();
void UI_ResetConversationDetailsState();
void UI_ICMoWaitCloseAnimation();
void UI_ResetForCPCT();
void UI_CloseConversationUIAndReturnToFreeRoam();
void UI_ICONResetItemInfoPopup();
void UI_ICONStartItemInfoPopup(int16_t item);
int32_t UI_ICONAdvanceItemInfoPopup();

#endif

#endif
