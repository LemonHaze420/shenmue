#if !defined(__cplusplus) && !defined(SHENMUE_S1_UI_ITEM_MENU_DC_HPP)
#define SHENMUE_S1_UI_ITEM_MENU_DC_HPP
#include "shenmue_dc.h"
#include "s1/ui_inventory_dc.h"
#include "s1/hlib_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void UI_ICISCallback(TaskData *);
void UI_ICISMainCallback(TaskData *);
void UI_ICISOpen();
void UI_ICISHandleInput();
void UI_ICSSCallback(TaskData *);
void UI_ICSSMainCallback(TaskData *);
void UI_ICLICallback(TaskData *);
void UI_ICLIMainCallback(TaskData *);
int32_t UI_GetSelectedInventoryIndex();
bool UI_MoveSystemInventorySelection(InventoryGridState *grid, uint16_t input);
void UI_RefreshSystemMenuCaption();
void UI_DrawItemMenu(void *data);
extern uint16_t g_iconMenuBufferedInput;
extern uint16_t g_iconMenuFollowupInput;
extern uint16_t g_iconSavedSicnState;
extern uint16_t g_iconSavedSicnPolicy;
extern uint16_t g_iconSavedSicnActive;
extern ScreenSpaceParams g_itemPopupIcon;
#define g_iconUtilitySprite (g_itemPopupIcon)
#define g_iconCashSprite (g_collectionInfoSprite)
#define g_iconCaptionSprite (g_collectionLabelSprite)

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
struct IconCameraTransition {
    Vector3 eye;
    Vector3 savedEye;
    Vector3 targetEye;
    Vector3 eyeStep;
    Vector3 target;
    Vector3 savedTarget;
    Vector3 targetTarget;
    Vector3 targetStep;
    float alpha;
    float savedAlpha;
    float alphaStep;
    int32_t savedAuthorState;
#if SHENMUE_IS_S1
    int32_t savedPendingState;
#endif
    int32_t frames;
    int32_t frame;
    uint8_t mode;
    SHEN_BYTE retainedMode[3];
};




extern IconCameraTransition g_iconCameraTransition;
void UI_BeginIconCameraTransition(IconCameraTransition *work);
void UI_RestoreIconCameraTransition(IconCameraTransition *work);
uint8_t UI_UpdateIconCameraTransition(IconCameraTransition *work);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/math_dc.h"
#include "s1/model_loader_dc.h"
struct ItemLookWork {
    uint8_t state;
    uint8_t autoRotation;
    uint16_t item;
    float scale;
    float maximumScale;
    float minimumScale;
    Vector3i rotation;
    Vector3 position;
    Mt5Object *model;
    PackModel *owner;
    int32_t savedAuthorState;
    int32_t savedPendingState;
};
extern CVWKRuntimeSlot *g_itemLookDialogue;
extern CVWKRuntimeSlot *g_itemLookJingle;
struct ItemPreviewDraw {
    Mt5Object *model;
    Vector3 position;
    Vector3i rotation;
    float scale;
};




extern ItemLookWork g_itemLookWork;
extern int32_t g_itemLookSavedMotionVisible;
extern int32_t g_itemLookSavedShadowVisible;
void UI_DrawItemPreview(void *data);
void UI_DrawItemPreviewModel(ItemPreviewDraw *object);
void UI_AimItemPreviewLight(const Vector3 *position, uint32_t light);
bool UI_LoadItemLookModel(ItemLookWork *work, uint16_t item);
void UI_InitializeItemLookModel(ItemLookWork *work);
void UI_UpdateItemLookInput();
void UI_CloseItemLook();
void UI_UpdateTrialItemLook();
#define TASK_ICLI ((shen_name)(SHEN_NAME4('I', 'C', 'L', 'I')))
#define TASK_ICSS ((shen_name)(SHEN_NAME4('I', 'C', 'S', 'S')))
extern const int16_t kItemMenuCaptionTextures[8];
extern const int16_t kItemMenuUtilityItems[7];
extern const uint8_t kItemMenuUtilityModes[8];
extern const int16_t kItemMenuBorderWidths[10];
extern const int16_t kItemMenuBorderHeights[10];
extern const float kItemMenuBorderOffsets[10];
extern const uint8_t kItemMenuBottomBorder[5];
extern uint8_t g_iconItemMenuPhase;
extern uint32_t g_iconItemMenuRequest;
extern int32_t g_iconSavedMotionVisible;
extern int32_t g_iconSavedShadowVisible;
extern uint16_t g_iconDeferredAction;
extern uint16_t g_iconCollectionAction;
extern uint8_t g_iconMenuPulse;
extern uint8_t g_iconMenuPulseRising;
extern uint8_t g_iconMenuCloseRequested;
extern uint16_t g_iconMenuBufferedInput;
extern uint8_t g_iconItemLookScriptOpened;
extern int32_t g_iconItemLookLightYaw;
extern uint8_t g_iconSavedHelpToken;
extern uint8_t g_iconSavedHelpButton;
extern uint8_t g_iconSavedSicnState;
extern uint8_t g_iconSavedSicnPolicy;
extern uint8_t g_iconSavedSicnActive;
extern ScreenSpaceParams g_iconItemCursor;
extern ScreenSpaceParams g_iconItemMenuCaption;
extern ScreenSpaceParams g_iconItemMenuSprites[10];
extern ScreenSpaceParams g_iconItemMenuMarker;
void UI_ICISOpen();
void UI_ICISHandleInput();
void UI_InitializeItemMenuPosition();
void UI_InitializeItemMenuSprites();
void UI_InitializeItemMenuCaption();
void UI_ChooseInventoryPageSize();
void UI_ApplyDeferredItemAction();
void UI_DrawItemMenu(void *data);
void UI_DrawInventoryGrid();
void UI_DrawItemMenuCursor();
void UI_DrawItemMenuBorder();
void UI_DrawItemMenuBackground();
void UI_DrawItemMenuLabels();
void UI_DrawItemMenuCaption();
void UI_DrawEmptyItemCaption();
void UI_MoveInventorySelection(uint8_t input);
int32_t UI_GetSelectedInventoryIndex();
void UI_ICISMainCallback(TaskData *data);
void UI_ICLICallback(TaskData *data);
void UI_ICLIMainCallback(TaskData *data);
void UI_ICSSCallback(TaskData *data);
void UI_ICSSMainCallback(TaskData *data);

#endif

#endif
