#include "s1/ui_inventory_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/padc_dc.h"
#include "s1/input_dc.h"
#if SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#endif
int32_t g_iconSystemMenuInputEnabled = 1;

#if SHENMUE_IS_DEMO
void UI_ICONSetSystemMenuInputEnabled(int32_t enabled) {
    g_iconSystemMenuInputEnabled = enabled;
}
#endif

void UI_ICONCaptureInput(int8_t mode) {
#if SHENMUE_IS_S1
    PadCaptureEntry *input;
    g_isPlayerGameStateActive = ((uint8_t)(mode));
    if ((input = g_iconInput) && !PADC_IsEntryCaptured(input))
#else
    g_uiInputMode = mode;
    if (!PADC_IsEntryCaptured(g_iconInput))
#endif
        g_iconPreviousInput = shenUpdateInputsInto(g_iconInput);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/padc_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/came_dc.h"
#include "s1/player_control_dc.h"
#include "s1/input_dc.h"

PadCaptureEntry *g_iconInput = nullptr;
PadCaptureEntry *g_iconPreviousInput = nullptr;
uint16_t g_iconInputCache[3] = {0};
uint8_t g_iconRootPhase = 0;
int8_t g_iconOpenDelay = 0;
uint32_t g_iconConversationLock = 0;
int8_t g_iconSubmenuMode = 0;

void UI_ICONSetSubmenuMode(int8_t mode) {
    g_iconSubmenuMode = mode;
}

int32_t UI_ICONHasSubmenuMode(uint8_t mode) {
    return ((uint8_t)(g_iconSubmenuMode)) == mode;
}

void UI_ICISOpen();
void UI_ICONMainCallback(TaskData *);

void UI_ICONRestoreInput() {
    if (PADC_IsEntryCaptured(g_iconInput))
        shenUpdateInputsInto(g_iconPreviousInput);
    g_uiInputMode = 7;
}

void UI_ICONUpdateConversationLock() {
    if (!g_iconConversationLock) {
        if (g_scnfInteractionBlocked == 1)
            g_iconConversationLock = 1;
    } else if (g_iconConversationLock == 1 && !g_scnfInteractionBlocked && !CAME_GetAuthorGameState()) {
        g_iconConversationLock = 0;
    }
}

uint8_t UI_ICONCanOpenSystemMenu() {
    uint16_t pressed;
    uint16_t held;
    UI_ICONUpdateConversationLock();
    if (!g_iconMenuEnabled || !ShouldRun() || (g_pauseActiveState & 0x22U) || UI_GetInputMode() != 7 || !g_iconRootActive || g_iconConversationLock) {
        g_iconOpenDelay = 0;
        return 0;
    }
    {
const InputSlot *const input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    pressed = input->pressedPriority;
    held = g_inputState.slots[0].held;
    if (!g_iconOpenDelay) {
        if (!(held & 0x80U) && (pressed & 2U) && g_iconSystemMenuInputEnabled && g_iconMenuEnabled == 1)
            g_iconOpenDelay = 3;
    } else if (held & 0x684U) {
        g_iconOpenDelay = 0;
    } else {
        g_iconOpenDelay = ((int8_t)(g_iconOpenDelay - 1));
        if (g_iconOpenDelay <= 0) {
            g_iconOpenDelay = 0;
            return 1;
        }
    }
    return 0;

}
}

void UI_ICONRequestSystemMenuClose() {
    g_iconRootPhase = 5;
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/player_control_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/vfma_base_dc.h"
#endif
void UI_ICONMainCallback(TaskData *data);
void UI_ICISOpen();
#if SHENMUE_IS_S1
extern uint32_t g_iconMenuEnabled;
int32_t g_iconSavedControlMode = 0;

int32_t UI_ICONSystemMenuAllowed();

#endif

void UI_ICONSetModalFlag(uint8_t index, uint8_t enabled) {
    if (index == 15) {
        if (enabled)
            g_iconModalFlags = 0xffffffffU;
        else
            g_iconModalFlags = 0;
    } else {
        if (enabled)
            g_iconModalFlags |= 1 << index;
        else
            g_iconModalFlags &= ~(1 << index);
    }
}

void UI_ICONCallback(TaskData *unused) {
#if SHENMUE_IS_S1
    InitializePlayerGameState();
    g_iconInput = AllocateClearedPADCEntry();
#else
    g_iconInput = AllocateClearedPADCEntry();
    g_uiInputMode = 7;
    g_iconOpenDelay = 0;
    g_iconRootPhase = 0;
    g_iconOverlayMode = 0;
    UI_ICONSetModalFlag(15, 0);
    g_iconConversationLock = 0;
#endif
    HLib_SetCurrentTaskMainCallback(UI_ICONMainCallback);
}
#if SHENMUE_IS_S1

uint8_t UI_ICONCanOpenSystemMenu() {
    uint16_t pressed = PADC_GetInput(MAPCTRL_GetPadCaptureEntry())->pressedPriority;
    return (pressed & 2U) && UI_ICONSystemMenuAllowed() ? 1 : 0;
}

int32_t UI_ICONSystemMenuAllowed() {
    if (!g_iconMenuEnabled || !ShouldRun() || (g_pauseActiveState & 2U) || shenGetPlayerGameState() != 7 || !g_iconRootActive ||
        SCNF_GetConversationBusyFlags() == 1 || g_bIsFighting || SRCH_ExecuteCommand(6) || !g_iconSystemMenuInputEnabled)
        return 0;
    return 1;
}

#endif

void UI_ICONMainCallback(TaskData *unused) {
    if (g_pauseActiveState & 2U) {
        g_iconInputCache[0] = 0;
        g_iconInputCache[1] = 0;
        g_iconInputCache[2] = 0;
    } else {
        g_iconInputCache[0] = PADC_GetInput(g_iconInput)->held;
        g_iconInputCache[1] = PADC_GetInput(g_iconInput)->pressedPriority;
        g_iconInputCache[2] = PADC_GetInput(g_iconInput)->repeatedPresses;
    }
    switch (g_iconRootPhase) {
    case 0:
        if (UI_ICONCanOpenSystemMenu() && g_iconMenuEnabled == 1
#if SHENMUE_IS_S1
            && !g_iconConversationLock
#endif
        ) {
#if SHENMUE_IS_S1
            g_iconSavedControlMode = ryoGetRequestedMode();
            ryoRequestNewMode(5);
#endif
            UI_ICONCaptureInput(0);
            UI_ICISOpen();
            g_iconRootPhase = 3;
#if SHENMUE_IS_S1
            *((uint8_t *)(&g_iconOverlayMode)) = 0;
#else
            g_iconOverlayMode = 0;
#endif
            UI_ICONSetModalFlag(0, 1);
        }
        break;
    case 3:
        break;
    case 5:
        UI_ICONRestoreInput();
#if SHENMUE_IS_S1
        ryoRequestNewMode(g_iconSavedControlMode);
        g_iconSavedControlMode = 0;
#endif
        g_iconRootPhase = 0;
        UI_ICONSetModalFlag(0, 0);
        break;
    }
}

#if SHENMUE_IS_S1
bool UI_ICONRequestSystemMenu() {
    if (g_isPlayerGameStateActive == 7 && g_iconMenuEnabled == 1) {
        g_iconSavedControlMode = 0;
        UI_ICONCaptureInput(0);
        UI_ICISOpen();
        g_iconRootPhase = 3;
        *((uint8_t *)(&g_iconOverlayMode)) = 0;
        UI_ICONSetModalFlag(0, 1);
        return true;
    }
    return false;
}
#endif
#endif
