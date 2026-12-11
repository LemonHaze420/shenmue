#if !defined(__cplusplus) && !defined(SHENMUE_S1_UI_INVENTORY_DC_HPP)
#define SHENMUE_S1_UI_INVENTORY_DC_HPP
#include "shenmue_dc.h"
#include "s1/ui_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/screen_space_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/padc_dc.h"

struct TrialItemCatalogEntry {
    uint16_t icon;
    uint16_t retained02;
    const char *model;
    uint32_t retained08[5];
    const char *name;
    const char *alternateName;
};



extern const TrialItemCatalogEntry kTrialItemCatalog[49];

extern IconMenuPosition g_iconMenuPosition;
extern ScreenSpaceParams g_itemPopupName;
extern ScreenSpaceParams g_itemPopupIcon;
extern uint8_t g_itemPopupPhase;
extern int8_t g_itemPopupFrames;
extern uint8_t g_itemPopupVisible;
extern int8_t g_iconOverlayMode;
extern Task *g_iconRootTask;
extern uint8_t g_iconRootActive;
extern int32_t g_iconMenuEnabled;
extern PadCaptureEntry *g_iconInput;
extern PadCaptureEntry *g_iconPreviousInput;
extern uint16_t g_iconInputCache[3];
extern uint32_t g_iconModalFlags;
extern uint8_t g_iconRootPhase;
extern int8_t g_iconOpenDelay;
extern uint32_t g_iconConversationLock;
extern int32_t g_iconSystemMenuInputEnabled;
extern Task *g_sicnTask;
extern uint8_t g_uiState;
extern uint8_t g_sicnPausePolicy;
extern uint8_t g_sicnActive;
extern uint8_t g_sicnNotebookHelpAcknowledged;
extern uint8_t g_sicnItemHelpAcknowledged;
void UI_ICONSetModalFlag(uint8_t index, uint8_t enabled);
void UI_ICONSetSystemMenuInputEnabled(int32_t enabled);
uint32_t UI_ICONGetModalFlag(uint8_t index);
void UI_ICONCaptureInput(int8_t mode);
void UI_ICONRestoreInput();
uint8_t UI_DecodeInputCode(uint16_t input, uint8_t allowedDirections);
void UI_ICONMainCallback(TaskData *data);
void UI_ICONRequestSystemMenuClose();
void UI_GUITasksEnqueue();
void UI_ICONCallback(TaskData *data);
void UI_ICISCallback(TaskData *data);
void UI_ICSpCallback(TaskData *data);
void UI_ICMoCallback(TaskData *data);
void UI_ICQuCallback(TaskData *data);
void UI_ICMCCallback(TaskData *data);
void UI_ICNQCallback(TaskData *data);
void UI_ICSVCallback(TaskData *data);
void Queue_HP_SetUpHelpIcon();
void InitGUIStates();
void TMEX_Reset();
void MEMO_Reset();
void UI_DrawIconFrame(float x, float y, float depth, int32_t segments);
void UI_DrawItemInfoPopup();
void UI_InitializeItemNameSprite();
int32_t UI_IconSlideIn(IconMenuPosition *position, float target);
int32_t UI_IconSlideOut(IconMenuPosition *position, float target);

#endif

#endif
