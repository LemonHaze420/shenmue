#include "shenmue_dc.h"
#include "s1/ui_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/runtime_arithmetic_dc.h"
IconNotificationWork g_iconNotificationWork = SHEN_ZERO;

void UI_ICSVRequest(int8_t mode) {
#if SHENMUE_IS_S1
    g_sleepSaveTrainingState.requested = 1;
    g_sleepSaveTrainingState.scriptResult = 0;
    if (((uint8_t)(mode)) != 0xFF)
        g_sleepSaveTrainingState.mode = mode;
#else
    g_sleepSaveTrainingRequestState = 1;
    g_sleepSaveTrainingScriptResult = 0;
    if (((uint8_t)(mode)) != 0xFF)
        g_sleepSaveTrainingMode = mode;
#endif
}

int32_t UI_ICSVGetScriptResult() {
#if SHENMUE_IS_S1
    return g_sleepSaveTrainingState.scriptResult;
#else
    return g_sleepSaveTrainingScriptResult;
#endif
}

void UI_ICSVSetScriptResult(int8_t result) {
#if SHENMUE_IS_S1
    g_sleepSaveTrainingState.scriptResult = result;
#else
    g_sleepSaveTrainingScriptResult = result;
#endif
}

#if SHENMUE_IS_S1
void UI_ICONRequestNotification(uint32_t mask, int16_t delay, int16_t frames, uint16_t state) {
    int32_t secondary;
    int32_t buttons;
    ScreenSpaceParams *presentation;
    int32_t selection;
    IconNotificationWork *work = &(g_iconNotificationWork);
    work->mode = state & 0x7fffU;
    secondary = state & 0x8000U;
    if (work->mode == 2) {
        if (secondary)
            work->owners &= 0xfffdU;
        else
            work->owners &= 0xfffeU;
        if (!work->owners) {
            work->owners = 0;
            work->state = 4;
        }
        return;
    }
    if (secondary)
        work->owners |= 2U;
    else
        work->owners |= 1U;
    work->delay = delay;
    work->phase = 0;
    work->timer = 0;
    work->step = 3;
    if (!frames)
        frames = 1;
    work->repeat = 255 / frames;
    buttons = (uint16_t)mask;
    presentation = &g_iconNotificationWork.presentation;
    if (buttons & 0xff00U) {
        work->kind = 1;
        buttons >>= 8;
        for (selection = 0; selection < 4; ++selection) {
            if ((1 << selection) & (uint8_t)buttons)
                break;
        }
        work->selection = selection;
        presentation->pvrSurfaceIndex = kNotificationSymbolSprites[work->selection];
        presentation->angle = 0;
    } else {
        work->kind = 2;
        for (selection = 0; selection < 8; ++selection) {
            if ((1 << selection) & (uint8_t)mask)
                break;
        }
        work->selection = selection;
        presentation->pvrSurfaceIndex = 271;
        presentation->angle = selection << 13;
    }
    if (((int16_t)(work->owners)) <= 1)
        work->fadeCounter = 0;
    work->state = 2;
}
#else
void UI_ICONRequestNotification(uint32_t mask, int16_t delay, int16_t frames, uint16_t state) {
    bool secondary;
    uint16_t buttons;
    uint8_t selection;
    IconNotificationWork *work = &(g_iconNotificationWork);
    work->mode = state & 0x7fffU;
    secondary = (state & 0x8000U) != 0;
    if (work->mode == 2) {
        work->owners &= secondary ? 0xfffdU : 0xfffeU;
        if (!work->owners) {
            work->owners = 0;
            work->state = 4;
        }
        return;
    }
    work->owners |= secondary ? 2U : 1U;
    work->delay = delay;
    work->phase = 0;
    work->timer = 0;
    work->step = 3;
    if (!frames)
        frames = 1;
    work->repeat = ((uint16_t)(SignedModulo(frames, 0xff)));
    buttons = ((uint16_t)(mask));
    selection = 0;
    if (buttons & 0xff00U) {
        work->kind = 1;
        while (selection < 4 && !((1U << selection) & (buttons >> 8)))
            ++selection;
        work->selection = selection;
        work->presentation.pvrSurfaceIndex = kNotificationSymbolSprites[work->selection];
        work->presentation.angle = 0;
    } else {
        work->kind = 2;
        while (selection < 8 && !((1U << selection) & (buttons & 0xffU)))
            ++selection;
        work->selection = selection;
        work->presentation.pvrSurfaceIndex = 26;
        work->presentation.angle = ((uint32_t)(((int8_t)(selection)))) << 13;
    }
    if (((int16_t)(work->owners)) <= 1)
        work->fadeCounter = 0;
    work->state = 2;
}
#endif

int32_t UI_ICONNotificationIsFadingOut() {
    return g_iconNotificationWork.state == 5;
}

int32_t UI_GetDefaultHelp(int32_t token) {
    if (token == 1) {
        return (int)(char)g_defaultHelpTokenId;
    }
    return (int)(char)g_helpButtonId;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/hlib_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/ctrl_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"

uint8_t g_defaultHelpTokenId = 0;
uint8_t g_currentHelpTokenId = 0;
uint8_t g_helpButtonId = 0;
uint16_t g_currentHelpIconState = 0;

void UI_SetDefaultHelp(int8_t token, uint8_t button) {
    if (token > 98)
        token = 0;
    g_defaultHelpTokenId = ((uint8_t)(token));
    g_currentHelpTokenId = ((uint8_t)(token));
    g_helpButtonId = button;
    g_currentHelpIconState = 0;
}

CashOverlayWork g_cashOverlayWork = SHEN_ZERO;
uint32_t g_cashOverlayUseCash = 0;
int16_t g_cashSelectorDefaults[4] = {0};
ActionMenuWork g_actionMenuWork = SHEN_ZERO;

void UI_ICMoResetSelectorDefaults() {
    g_cashSelectorDefaults[0] = 5;
    g_cashSelectorDefaults[1] = 10;
    g_cashSelectorDefaults[3] = 1;
    g_cashSelectorDefaults[2] = 50;
}

void UI_ICMoBeginSelector(int32_t unused, int32_t unused1, int32_t unused2, int32_t unused3) {
    g_cashOverlayWork.selectorState = 2;
    g_cashOverlayWork.state = 2;
    UI_ICMoResetSelectorDefaults();
}

int32_t UI_ICMoSelectorIsIdle() {
    return g_cashOverlayWork.selectorState == 0;
}

int32_t UI_ICMoGetSelectorResult() {
    return g_cashOverlayWork.selectorResult;
}

void UI_ICMoRequest(int32_t value, int32_t useCash) {
    uint32_t current;
    g_cashOverlayUseCash = useCash != 0;
    current = useCash ? ((uint32_t)(g_playerStats.cash)) : g_playerStats.segaCoins;
    g_cashOverlayWork.targetBalance = ((int32_t)(current + ((uint32_t)(value))));
    if (g_cashOverlayWork.targetBalance > 99999)
        g_cashOverlayWork.targetBalance = 99999;
    else if (g_cashOverlayWork.targetBalance < 0)
        g_cashOverlayWork.targetBalance = 0;
    g_cashOverlayWork.balanceAnimating = 1;
    g_cashOverlayWork.state = 2;
}

void UI_ICMoShowCurrentBalance(bool show) {
    g_cashOverlayWork.state = show ? 2 : 4;
}

int32_t UI_ICMoIsIdle() {
    return g_cashOverlayWork.state == 0;
}

void UI_ICSpSetActionMenuMode(uint16_t mode) {
    g_actionMenuWork.mode = mode;
}

void UI_ICSpRequestActionMenu(uint32_t mode) {
    UI_ICSpSetActionMenuMode(((uint16_t)(mode)));
    g_actionMenuWork.state = 2;
    g_actionMenuWork.selection = -1;
}

int32_t UI_ICSpActionMenuComplete() {
    return g_actionMenuWork.state == 0;
}

int16_t UI_ICSpActionMenuResult() {
    return g_actionMenuWork.selection;
}

HelpSelectorWork g_helpSelectorWork = SHEN_ZERO;

void UI_ICSpSetChoices(int16_t first, int16_t second, int16_t third, int16_t fourth) {
    const int32_t scene = g_sceneId == 80 ? 1 : g_sceneId;
    const int16_t count = kHelpTokenCounts[scene];
    if (count <= first)
        first = -1;
    if (count <= second)
        second = -1;
    if (count <= third)
        third = -1;
    if (count <= fourth)
        fourth = -1;
    g_helpSelectorWork.first = first;
    g_helpSelectorWork.second = second;
    g_helpSelectorWork.third = third;
    g_helpSelectorWork.fourth = fourth;
}

int32_t UI_ICSpRequest(int16_t first, int16_t second, int16_t third, int16_t fourth, uint16_t fifth) {
    g_helpSelectorWork.selected = -1;
    g_helpSelectorWork.requested = 1;
    g_helpSelectorWork.frames = fifth;
    g_helpSelectorWork.elapsed = 0;
    UI_ICSpSetChoices(first, second, third, fourth);
    g_helpSelectorWork.labelTransition = 0;
    g_helpSelectorWork.page = 0;
    g_helpSelectorWork.areaJumpActive = GetAreaJumpEnabled();
    if (g_helpSelectorWork.areaJumpActive == 1) {
        g_helpSelectorWork.labelTransition = 1;
        g_helpSelectorWork.page = (g_helpSelectorWork.page + 1) & 1U;
    }
    return 1;
}

int32_t UI_ICSpIsIdle() {
    return g_helpSelectorWork.state == 0;
}

int32_t UI_ICSpBeginBinarySelector(int16_t unused, int16_t unused1, int16_t unused2, int16_t unused3, uint16_t unused4) {
    return 1;
}

int32_t UI_ICSpBinarySelectorComplete() {
    return 1;
}

int16_t UI_ICSpGetSelectedHelpToken() {
    return g_helpSelectorWork.selected;
}

int8_t g_uiInputMode = 0;
int8_t g_iconSystemMenuSelection = 0;

int32_t EnqueueICON() {
    const int32_t size = ((int32_t)(shenOpenFile("sprite", "COMICON.SPR")));
    void *const data = HLib_AllocHeapMemBlock(size, SHEN_NAME4('I', 'C', 'O', 'N'));
    shenLoadFile("sprite", "COMICON.SPR", data, size);
    g_commonIconSpriteCount = LoadSpriteTextureListSized(data, size, g_commonIconTextures);
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    return g_commonIconSpriteCount;
}

int32_t UI_GetInputMode() {
    return g_uiInputMode;
}

bool UI_InventoryAllowsClock() {
    return (g_iconSystemMenuSelection != 8 && g_iconSystemMenuSelection != 9) || g_itemPreviewState == 1;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int16_t kHelpTokenCounts[10] = {42, 42, 42, 42, 42, 42, 42, 42, 42, 42};
#endif
