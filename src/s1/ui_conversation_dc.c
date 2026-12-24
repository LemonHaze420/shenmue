#include "s1/ui_item_menu_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/ui_quick_choice_dc.h"
#include "s1/notebook_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/srch_dc.h"

void UI_ICMoWaitCloseAnimation() {
    if (((uint8_t)(UI_GetInputMode())) == 5) {
        g_cashOverlayWork.state = 5;
        g_cashOverlayWork.selectorState = 5;
    }
}

void UI_ResetForCPCT() {
    if (((uint8_t)(UI_GetInputMode())) != 4)
        return;
    g_helpSelectorWork.state = 0;
    UI_ICONSetSubmenuMode(0);
    UI_ICONSetModalFlag(10, 0);
    UI_ICQuFreeLabels();
    g_helpSelectorWork.requested = 0;
    g_quickChoicePosition.x = -176.0f;
    UI_ICONRestoreInput();
    UI_SetDefaultHelp(g_helpSelectorWork.previousHelpToken, g_helpSelectorWork.previousHelpButton);
}

void UI_CloseConversationUIAndReturnToFreeRoam() {
    const MapControlData *control;
    if (((uint8_t)(UI_GetInputMode())))
        return;
    MEMO_RequestClose();
    SRCH_ShutdownInspection();
    if (g_itemLookWork.state)
        UI_CloseItemLook();
    g_iconSystemMenuSelection = 8;
    g_iconCollectionAction = 2;
    g_iconDeferredAction = 0;
    CAME_SetOverrideActive(1);
    SetNewAuthorGameState(0);
    g_iconCameraTransition.mode = 0;
    UI_ICONRequestSystemMenuClose();
    g_iconItemMenuPhase = 0;
    UI_ICONSetModalFlag(5, 0);
    if (g_itemPopupName.pvrSurfaceIndex >= 0) {
        ReleaseSpriteTexture(g_itemPopupName.pvrSurfaceIndex);
        g_itemPopupName.pvrSurfaceIndex = -1;
    }
    UI_SetDefaultHelp(((int8_t)(g_iconSavedHelpToken)), g_iconSavedHelpButton);
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo) {
        CHAR_SetMotionFlags(control->ryo, 3, g_iconSavedMotionVisible);
        CHAR_SetShadowVisible(control->ryo, g_iconSavedShadowVisible);
        SetCharacterRenderOpacity(control->ryo, 1.0f);
    }
    UI_SICNClearAll();
}

void UI_ResetConversationDetailsState() {
    switch (((uint8_t)(UI_GetInputMode()))) {
    case 0:
        UI_CloseConversationUIAndReturnToFreeRoam();
        break;
    case 3:
        g_actionMenuWork.state = 5;
        break;
    case 4:
        UI_ResetForCPCT();
        break;
    case 5:
        g_cashOverlayWork.state = 5;
        g_cashOverlayWork.selectorState = 5;
        break;
    case 6:
        UI_ICONResetItemInfoPopup();
        break;
    }
    g_iconRootPhase = 0;
    UI_ICONSetSubmenuMode(0);
    UI_ICONSetModalFlag(15, 0);
    UI_ICONRestoreInput();
}

#endif
