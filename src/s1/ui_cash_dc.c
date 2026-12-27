#include "shenmue_dc.h"
#include "s1/ui_cash_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include <string.h>
#if SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#endif
int8_t g_cashAutoCloseFrames = 0;
#if SHENMUE_IS_S1
int32_t g_cashDisplayedBalance = 0;
uint8_t g_cashCurrency = 0;
uint16_t g_cashSelectorElapsedFrames = 0;
#endif

IconMenuPosition g_cashBalancePosition = SHEN_ZERO;
ScreenSpaceParams g_cashCurrencySprite = SHEN_ZERO;
ScreenSpaceParams g_cashBalanceSuffix = SHEN_ZERO;
float g_cashSelectorPulseScale = 0.0f;
#if SHENMUE_IS_S1
IconMenuPosition g_cashSelectorPosition = SHEN_ZERO;
ScreenSpaceParams g_cashBalanceDigits[8] = SHEN_ZERO;
ScreenSpaceParams g_cashSelectorRows[2] = SHEN_ZERO;
ScreenSpaceParams g_cashSelectorArrows[2] = SHEN_ZERO;
ScreenSpaceParams g_cashCancelLabel = SHEN_ZERO;
#endif

static void InitializeCashSprite(ScreenSpaceParams *sprite, float x, float y, float depth, int16_t texture, int16_t width, int16_t height) {
    sprite->pvrSurfaceIndex = texture;
    sprite->flags14 = 0;
    sprite->halfScreenX = x;
    sprite->halfScreenY = y;
    sprite->scaledWidth = width;
    sprite->scaledHeight = height;
    sprite->positionScaleX = 1.0f;
    sprite->positionScaleY = 1.0f;
    sprite->angle = 0;
    sprite->depthOrScale = depth;
    sprite->alignmentType = 5;
}

#if SHENMUE_IS_S1

void UI_ICMoInitializeSelectorSprites() {
    int32_t count;
    ScreenSpaceParams *sprite;
    g_cashSelectorPosition.x = -176.0f;
    g_cashSelectorPosition.y = 91.0f;
    g_cashSelectorPosition.speed = 1.0f;
    g_cashSelectorPosition.retained0c = 0.0f;
    g_cashSelectorPosition.retained16 = 2;
    g_cashSelectorPulseScale = 1.0f;
    g_cashCancelLabel.positionScaleX = 1.0f;
    g_cashCancelLabel.positionScaleY = 1.0f;
    g_cashCancelLabel.scaledWidth = 128;
    g_cashCancelLabel.scaledHeight = 32;
    g_cashCancelLabel.depthOrScale = 2.0f;
    g_cashCancelLabel.alignmentType = 5;
    g_cashCancelLabel.angle = 0;
    g_cashCancelLabel.flags14 = 0;
    g_cashCancelLabel.halfScreenX = g_cashSelectorPosition.x;
    g_cashCancelLabel.halfScreenY = g_cashSelectorPosition.y;
    g_cashCancelLabel.pvrSurfaceIndex = -1;
    sprite = g_cashSelectorRows;
    count = 2;
    do {
        sprite->halfScreenY = g_cashSelectorPosition.y;
        sprite->halfScreenX = g_cashSelectorPosition.x;
        sprite->scaledWidth = 96;
        sprite->scaledHeight = 50;
        sprite->positionScaleX = 1.0f;
        sprite->positionScaleY = 1.0f;
        sprite->angle = 0;
        sprite->depthOrScale = 2.0f;
        sprite->alignmentType = 5;
        sprite->pvrSurfaceIndex = 275;
        ++sprite;
    } while (--count);
}
#endif

void UI_ICMoInitializeSprites() {
#if SHENMUE_IS_S1
    ScreenSpaceParams *sprite;
    int32_t count;
    g_cashBalancePosition.x = -516.0f;
    g_cashBalancePosition.y = 340.0f;
    g_cashBalancePosition.speed = 1.0f;
    g_cashBalancePosition.retained0c = 0.0f;
    g_cashBalancePosition.retained16 = 2;
    g_cashBalancePosition.depth = 3.0f;
    g_cashBalanceSuffix.flags14 = 0;
    g_cashBalanceSuffix.halfScreenX = g_cashBalancePosition.x;
    g_cashBalanceSuffix.halfScreenY = g_cashBalancePosition.y + 10.0f;
    g_cashBalanceSuffix.scaledWidth = 16;
    g_cashBalanceSuffix.scaledHeight = 16;
    g_cashBalanceSuffix.positionScaleX = 1.0f;
    g_cashBalanceSuffix.positionScaleY = 1.0f;
    g_cashBalanceSuffix.angle = 0;
    g_cashBalanceSuffix.depthOrScale = g_cashBalancePosition.depth;
    g_cashBalanceSuffix.alignmentType = 5;
    g_cashCurrencySprite.pvrSurfaceIndex = 275;
    g_cashCurrencySprite.flags14 = 0;
    g_cashCurrencySprite.halfScreenX = g_cashBalancePosition.x;
    g_cashCurrencySprite.halfScreenY = g_cashBalancePosition.y;
    g_cashCurrencySprite.scaledWidth = 80;
    g_cashCurrencySprite.scaledHeight = 40;
    g_cashCurrencySprite.positionScaleX = 1.0f;
    g_cashCurrencySprite.positionScaleY = 1.0f;
    g_cashCurrencySprite.angle = 0;
    g_cashCurrencySprite.depthOrScale = g_cashBalancePosition.depth - 1.0f;
    g_cashCurrencySprite.alignmentType = 5;
    sprite = g_cashBalanceDigits;
    count = 8;
    do {
        sprite->pvrSurfaceIndex = 277;
        sprite->flags14 = 0;
        sprite->halfScreenX = g_cashBalancePosition.x;
        sprite->halfScreenY = g_cashBalancePosition.y + 10.0f;
        sprite->scaledWidth = 16;
        sprite->scaledHeight = 16;
        sprite->positionScaleX = 1.0f;
        sprite->positionScaleY = 1.0f;
        sprite->angle = 0;
        sprite->depthOrScale = g_cashBalancePosition.depth;
        sprite->alignmentType = 5;
        ++sprite;
    } while (--count);
    sprite = g_cashSelectorArrows;
    count = 2;
    do {
        sprite->pvrSurfaceIndex = count == 1 ? 289 : 290;
        sprite->flags14 = 0;
        sprite->halfScreenX = g_cashBalancePosition.x;
        sprite->halfScreenY = g_cashBalancePosition.y;
        sprite->scaledWidth = 16;
        sprite->scaledHeight = 16;
        sprite->positionScaleX = 1.0f;
        sprite->positionScaleY = 1.5f;
        sprite->angle = 0;
        sprite->depthOrScale = g_cashBalancePosition.depth;
        sprite->alignmentType = 5;
        ++sprite;
    } while (--count);
    UI_ICMoInitializeSelectorSprites();
#else
    int32_t index;
    g_cashBalancePosition.x = -516.0f;
    g_cashBalancePosition.y = 340.0f;
    g_cashBalancePosition.speed = 1.0f;
    g_cashBalancePosition.retained0c = 0.0f;
    g_cashBalancePosition.retained16 = 4;
    g_cashBalancePosition.depth = 3.0f;
    InitializeCashSprite(&(g_cashBalanceSuffix), g_cashBalancePosition.x + 32.0f, g_cashBalancePosition.y + 10.0f, g_cashBalancePosition.depth,
        g_cashBalanceSuffix.pvrSurfaceIndex, 16, 16);
    InitializeCashSprite(&(g_cashCurrencySprite), g_cashBalancePosition.x, g_cashBalancePosition.y, g_cashBalancePosition.depth - 1.0f,
        kCashCurrencySprites[g_cashOverlayWork.currency], 80, 40);
    { int32_t index = 0;
for (; index < 5; ++index)
        InitializeCashSprite(&g_cashBalanceDigits[index], g_cashBalancePosition.x + kCashBalanceDigitOffsets[index], g_cashBalancePosition.y + 10.0f,
            g_cashBalancePosition.depth, 46, 16, 16);
}
    {
IconMenuPosition *position = &(g_cashOverlayWork.selectorPosition);
    position->x = -176.0f;
    position->y = 91.0f;
    position->speed = 1.0f;
    position->retained0c = 0.0f;
    position->retained16 = 4;
    { int32_t index = 0;
for (; index < 4; ++index)
        InitializeCashSprite(&g_cashSelectorRows[index], position->x + kCashSelectorRowX[index], position->y + kCashSelectorRowY[index],
            kCashSelectorDepths[index] + 1.0f, 43, 96, 50);
}
    { int32_t index = 0;
for (; index < 5; ++index)
        InitializeCashSprite(&g_cashSelectorDigits[index], (position->x + kCashSelectorRowX[0]) + kCashSelectorDigitOffsets[0],
            position->y + kCashSelectorRowY[0], 5.0f, 46, 16, 16);
}
    g_cashSelectorPulseScale = 1.0f;
}
#endif
}

void InitGUIStates() {
#if SHENMUE_IS_S1
    g_cashDisplayedBalance = 0;
    g_cashCurrency = 0;
    g_cashBalanceTarget = 0;
    g_cashBalanceAnimating = 0;
    g_cashSelectorResult = 0;
#else
    g_cashOverlayWork.displayedBalance = 0;
    g_cashOverlayWork.currency = 0;
    memset(g_cashOverlayWork.retained29, 0, sizeof(g_cashOverlayWork.retained29));
    g_cashOverlayWork.targetBalance = 0;
    g_cashOverlayWork.balanceAnimating = 0;
    g_cashOverlayWork.selectorResult = 0;
#endif
    UI_ICMoInitializeSprites();
#if SHENMUE_IS_S1
    g_cashOverlayState = 0;
    g_cashDisplayCurrency = 1;
    g_cashAutoCloseFrames = 0;
    g_cashSelectorMaximum = 0;
    g_cashSelectorActive = 0;
    g_cashSelectorElapsedFrames = 0;
    g_cashOverlayMode = 0;
    g_cashSelectorTimeout = 600;
#else
    g_cashOverlayWork.state = 0;
    g_cashOverlayWork.selectorState = 0;
    g_cashOverlayUseCash = 1;
    g_cashAutoCloseFrames = 0;
#endif
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#include "s1/initialization_dc.h"
#include "s1/inventory_retail_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/telm_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/texture_loader_dc.h"

int32_t g_cashBalanceStep = 0;
int16_t g_cashSavedSicnPolicy = 0;
int16_t g_cashSavedSicnState = 0;
int16_t g_cashSavedSicnActive = 0;

static inline constexpr int32_t cashDenominations[8] = {10000000, 1000000, 100000, 10000, 1000, 100, 10, 1};
static inline constexpr int16_t cashDigits[10] = {277, 278, 279, 280, 281, 282, 283, 284, 285, 286};

static void ReadCurrentCashBalance() {
    if (g_cashDisplayCurrency) {
        g_cashCurrencySprite.pvrSurfaceIndex = 275;
        g_cashCurrencySprite.scaledWidth = 80;
        g_cashCurrencySprite.scaledHeight = 40;
        g_cashDisplayedBalance = g_playerStats.cash;
    } else {
        g_cashCurrencySprite.pvrSurfaceIndex = 276;
        g_cashCurrencySprite.scaledWidth = 40;
        g_cashCurrencySprite.scaledHeight = 40;
        g_cashDisplayedBalance = ((int32_t)(g_playerStats.segaCoins));
    }
}

static void SetCashDigits(int32_t value) {
    int32_t index;
    for (index = 0; index < 8; ++index) {
        int32_t digit = 0;
        while (value >= cashDenominations[index]) {
            value -= cashDenominations[index];
            ++digit;
        }
        g_cashBalanceDigits[index].pvrSurfaceIndex = cashDigits[digit];
    }
}

static void DrawCashDigits(uint32_t colour) {
    int32_t first = 0;
    while (first < 7 && g_cashBalanceDigits[first].pvrSurfaceIndex == 277)
        ++first;
    for (; first < 8; ++first)
        DrawIconSprite(&g_cashBalanceDigits[first], colour);
}

void DrawCashValue(float x, float y, float scale, float depth, int32_t value, uint32_t colour) {
    float step;
    int32_t index;
    SetCashDigits(value);
    step = scale * 16.0f;
    for (index = 7; index >= 0; --index) {
        ScreenSpaceParams *digit = &(g_cashBalanceDigits[index]);
        digit->halfScreenX = x;
        x -= step;
        digit->halfScreenY = y;
        digit->depthOrScale = depth;
        digit->positionScaleX = scale;
        digit->positionScaleY = scale;
    }
    DrawCashDigits(colour);
}

void DrawCashAmount(float x, float y, float depth, int32_t value, int8_t type) {
    float digitsX;
    ScreenSpaceParams *prefix = &(g_cashBalanceSuffix);
    const float offsets[2] = {0.0f, 4.0f};
    const float *offset = &offsets[type];
    prefix->depthOrScale = depth;
    if (!type) {
        int32_t index;
        prefix->scaledWidth = 16;
        prefix->scaledHeight = 16;
        prefix->pvrSurfaceIndex = 287;
        digitsX = x + 16.0f;
        for (index = 0; index < 8; ++index) {
            if (value >= cashDenominations[index])
                break;
            prefix->halfScreenX -= 16.0f;
        }
        prefix->halfScreenX = index < 8 ? digitsX - ((float)((8 - index) * 16)) : digitsX - 16.0f;
    } else {
        prefix->scaledWidth = 24;
        prefix->scaledHeight = 24;
        digitsX = x;
        prefix->pvrSurfaceIndex = 288;
        prefix->halfScreenX = x + (float)(prefix->scaledWidth >> 1) + 8.0f;
    }
    prefix->halfScreenY = y - *offset;
    DrawIconSprite(&(*prefix), 0xff656565U);
    DrawCashValue(digitsX, y, 1.0f, depth, value, 0xff656565U);
}

static int32_t CashAnimationStep(int32_t difference) {
    int32_t step;
    int32_t denominationIndex;
    const int32_t sign = difference < 0 ? -1 : 1;
    if (difference < 0)
        difference = ((int32_t)(0U - ((uint32_t)(difference))));
    step = 0;
    for (denominationIndex = 0; denominationIndex < (int32_t)(sizeof(cashDenominations) / sizeof(cashDenominations[0])); ++denominationIndex) {
        const int32_t denomination = cashDenominations[denominationIndex];
        if (difference >= denomination)
            step += denomination;
        while (difference >= denomination)
            difference -= denomination;
    }
    return step * sign;
}

static void UpdateCashBalance() {
    if (g_cashBalanceAnimating) {
        if (g_cashBalanceTarget < g_cashDisplayedBalance) {
            const int32_t difference = ((int32_t)(((uint32_t)(g_cashDisplayedBalance)) - ((uint32_t)(g_cashBalanceTarget))));
            g_cashBalanceStep = CashAnimationStep(difference);
            g_cashDisplayedBalance = ((int32_t)(((uint32_t)(g_cashDisplayedBalance)) - ((uint32_t)(g_cashBalanceStep))));
            if (g_cashDisplayedBalance <= g_cashBalanceTarget)
                g_cashDisplayedBalance = g_cashBalanceTarget;
        } else if (g_cashDisplayedBalance < g_cashBalanceTarget) {
            const int32_t difference = ((int32_t)(((uint32_t)(g_cashBalanceTarget)) - ((uint32_t)(g_cashDisplayedBalance))));
            g_cashBalanceStep = CashAnimationStep(difference);
            g_cashDisplayedBalance = ((int32_t)(((uint32_t)(g_cashDisplayedBalance)) + ((uint32_t)(g_cashBalanceStep))));
            if (g_cashBalanceTarget <= g_cashDisplayedBalance)
                g_cashDisplayedBalance = g_cashBalanceTarget;
        }
        if (!g_cashDisplayCurrency)
            g_playerStats.segaCoins = ((uint32_t)(g_cashDisplayedBalance));
        else
            g_playerStats.cash = g_cashDisplayedBalance;
        shenExecuteAICACommand(0xd00ab, 0, 0);
    }
    if (g_cashDisplayedBalance == g_cashBalanceTarget) {
        g_cashBalanceAnimating = 0;
        if (!g_cashSelectorActive && g_cashOverlayMode != 1) {
            g_cashAutoCloseFrames = ((int8_t)(((uint8_t)(((uint8_t)(g_cashAutoCloseFrames)) + 1U))));
            if (g_cashAutoCloseFrames > 29) {
                g_cashOverlayState = 4;
                g_cashAutoCloseFrames = 0;
            }
        }
    }
}

static void UpdateCashSelector() {
    uint16_t pressed;
    uint16_t repeated;
    if ((int16_t)g_cashBalancePosition.retained16 != 2)
        return;
    pressed = (uint16_t)UI_GetCachedInput(1);
    repeated = (uint16_t)UI_GetCachedInput(2);
    if (!g_cashSelectorResult)
        pressed &= 0xfbffU;
    if (pressed & 0x400U) {
        g_cashOverlayState = 4;
    } else if (repeated & 0x4000U) {
        g_cashSelectorResult = ((int32_t)(((uint32_t)(g_cashSelectorResult)) + 100U));
        if (g_cashSelectorResult >= g_cashSelectorMaximum)
            g_cashSelectorResult = g_cashSelectorMaximum;
        g_cashBalancePosition.retained16 = 0;
        shenExecuteAICACommand(0x500ab, 0, 0);
    } else if (pressed & 0x8200U) {
        if (!g_cashSelectorResult)
            g_cashOverlayState = 4;
        else
            g_cashSelectorResult = 0;
        shenExecuteAICACommand(0x400ab, 0, 0);
        g_cashBalancePosition.retained16 = 1;
    }
    if ((pressed & 0x8200U) || (repeated & 0x4000U)) {
        const uint8_t state = (uint8_t)UI_SICNQuery(0);
        if (!g_cashSelectorResult && (state & 4U))
            SICN_SetUiStateBits(0x20, 1);
        if (g_cashSelectorResult && !(state & 4U))
            SICN_SetUiStateBits(0x24, 1);
    }
}

static void DrawCashBalance(void *param) {
    int32_t value;
    if (!g_framePresentationPermission)
        return;
    value = g_cashSelectorActive ? ((int32_t)(((uint32_t)(g_cashDisplayedBalance)) - ((uint32_t)(g_cashSelectorResult)))) : g_cashDisplayedBalance;
    g_cashCurrencySprite.halfScreenX = g_cashBalancePosition.x;
    g_cashCurrencySprite.halfScreenY = g_cashBalancePosition.y;
    AdjustDefaultScreenSpace(&g_cashCurrencySprite);
    UI_DrawIconFrame(g_cashBalancePosition.x - 63.0f, g_cashBalancePosition.y - 21.0f, 2.0f, 6);
    DrawCashAmount(g_cashBalancePosition.x + 148.0f, g_cashBalancePosition.y + 10.0f, g_cashBalancePosition.depth, value, g_cashCurrency ? 0 : 1);
}

static void DrawCashSelector(void *param) {
    float x;
    int32_t index;
    float amountX;
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    x = g_cashBalancePosition.x + 17.0f;
    for (index = 0; index < 2; ++index) {
        ScreenSpaceParams *row = &(g_cashSelectorRows[index]);
        row->halfScreenX = x;
        if (g_cashBalancePosition.retained16 == index && !PAUS_GetMenuPauseState()) {
            g_cashSelectorPulseScale += 0.25f;
            if (g_cashSelectorPulseScale >= 2.0f) {
                g_cashSelectorPulseScale = 1.0f;
                g_cashBalancePosition.retained16 = 2;
            }
            row->positionScaleX = row->positionScaleY = g_cashSelectorPulseScale;
        }
        AdjustScreenSpaceWithAlpha(&(*row), 0xb0ffffffU);
        x += 94.0f;
    }
    amountX = g_cashBalancePosition.x + 54.0f;
    DrawCashValue(g_cashSelectorRows[0].halfScreenX + 16.0f, g_cashSelectorRows[0].halfScreenY, g_cashSelectorRows[0].positionScaleX,
        g_cashSelectorRows[0].depthOrScale + 1.0f, 100, 0xff656565U);
    DrawCashAmount(amountX - 6.0f, 171.0f, 3.0f, g_cashSelectorResult, ((int8_t)(g_cashDisplayCurrency)));
    g_cashCancelLabel.halfScreenX = g_cashSelectorRows[1].halfScreenX;
    g_cashCancelLabel.halfScreenY = g_cashSelectorRows[1].halfScreenY;
    g_cashCancelLabel.positionScaleX = g_cashSelectorRows[1].positionScaleX;
    g_cashCancelLabel.positionScaleY = g_cashSelectorRows[1].positionScaleY;
    if (g_cashCancelLabel.pvrSurfaceIndex != -1)
        AdjustScreenSpaceWithParams_0(&g_cashCancelLabel, 0);
}

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
void UI_NoOp_1() {
}
#endif

void UI_ICMoCallback(TaskData *taskData) {
    RefreshBatteryLifeForCassettes();
    switch (g_cashOverlayState) {
    case 0:
        break;
    case 2:
        shenExecuteAICACommand(0x400ab, 0, 0);
        ReadCurrentCashBalance();
        g_cashOverlayState = 1;
        UI_ICONSetModalFlag(12, 1);
        g_cashBalancePosition.x = -516.0f;
        g_cashBalancePosition.retained16 = 2;
        if (g_cashOverlayMode == 1 || telmIsAnyActive())
            UI_ICONSetInputMode(5);
        else
            UI_ICONCaptureInput(5);
        g_cashSelectorResult = 0;
        g_cashSelectorElapsedFrames = 0;
        if (g_cashSelectorActive) {
            const MapControlData *control;
            if (g_cashCancelLabel.pvrSurfaceIndex != -1)
                ReleaseSpriteTexture(g_cashCancelLabel.pvrSurfaceIndex);
            g_cashCancelLabel.pvrSurfaceIndex = -1;
            control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            g_cashCancelLabel.pvrSurfaceIndex = ((int16_t)(WIND_CreateCenteredTextSurface(control->windTask, "cancel", 128, 0xffff, -4096, 0)));
        }
        break;
    case 1:
        if (UI_IconSlideIn(&g_cashBalancePosition, 80.0f)) {
            if (g_cashSelectorActive) {
                g_cashSavedSicnPolicy = ((int16_t)(UI_SICNQuery(1)));
                g_cashSavedSicnState = ((int16_t)(UI_SICNQuery(0)));
                g_cashSavedSicnActive = ((int16_t)(UI_SICNQuery(2)));
                if (!g_cashSavedSicnActive)
                    EnqueueSICN(0x20, 1);
                else
                    SICN_SetUiStateBits(0x20, 1);
            }
            g_cashOverlayState = 3;
        }

        break;
    case 5:
        if (UI_IconSlideOut(&g_cashBalancePosition, -516.0f)) {
            g_cashOverlayState = 0;
            UI_ICONSetModalFlag(12, 0);
            if (g_cashOverlayMode == 1 || telmIsAnyActive())
                UI_ICONSetInputMode(7);
            else
                UI_ICONRestoreInput();
            UI_ICONSetSubmenuMode(0);
            g_cashBalanceAnimating = 0;
            g_cashDisplayCurrency = 1;
            g_cashOverlayMode = 0;
            if (g_cashSelectorActive) {
                if (!g_cashSavedSicnActive)
                    UI_SICNClearAll();
                else
                    SICN_SetUiStateBits(((uint16_t)(g_cashSavedSicnState)), ((uint8_t)(g_cashSavedSicnPolicy)));
            }
            g_cashSelectorActive = 0;
            if (g_cashCancelLabel.pvrSurfaceIndex != -1)
                ReleaseSpriteTexture(g_cashCancelLabel.pvrSurfaceIndex);
            g_cashCancelLabel.pvrSurfaceIndex = -1;
        }

        break;
    case 4:
        if (g_cashBalancePosition.retained16 == 2) {
            shenExecuteAICACommand(0x400ab, 0, 0);
            g_cashOverlayState = 5;
        }
        break;
    case 3:
        g_cashSelectorElapsedFrames = ((uint16_t)(g_cashSelectorElapsedFrames + 1U));
        if (!g_cashSelectorActive) {
            if (g_cashSelectorElapsedFrames > 44) {
                g_cashSelectorElapsedFrames = 45;
                UpdateCashBalance();
            }
        } else if (((int16_t)(g_cashSelectorElapsedFrames)) < g_cashSelectorTimeout) {
            UpdateCashSelector();
        } else {
            g_cashOverlayState = 4;
            g_cashBalancePosition.retained16 = 1;
            shenExecuteAICACommand(0x100ab, 0, 0);
            g_cashSelectorResult = 0;
        }
        break;
    }
    if (UI_ICONGetModalFlag(12)) {
        SubmitRenderCallback(DrawCashBalance, nullptr);
        if (g_cashSelectorActive)
            SubmitRenderCallback(DrawCashSelector, nullptr);
    }
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/player_stats_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/render_callbacks_dc.h"
#include <string.h>

ScreenSpaceParams g_cashBalanceDigits[5] = SHEN_ZERO;
ScreenSpaceParams g_cashSelectorRows[4] = SHEN_ZERO;
ScreenSpaceParams g_cashSelectorDigits[5] = SHEN_ZERO;

void UI_ICMoSetCurrency(int8_t currency) {
    g_cashOverlayWork.currency = currency;
}

void UI_ICMoSetRequest(uint8_t request) {
    g_cashOverlayWork.state = request;
}

int8_t UI_ICMoGetCurrency() {
    return g_cashOverlayWork.currency;
}

static void SetCashDigits(ScreenSpaceParams *digits, int32_t value) {
    int32_t index;
    for (index = 0; index < 5; ++index) {
        uint8_t digit = 0;
        while (value >= kCashDenominations[index]) {
            value -= kCashDenominations[index];
            ++digit;
        }
        digits[index].pvrSurfaceIndex = ((int16_t)(46 + digit));
    }
}

static void DrawCashDigits(ScreenSpaceParams *digits) {
    int32_t index = 0;
    while (index < 4 && digits[index].pvrSurfaceIndex == 46)
        ++index;
    for (; index < 5; ++index)
        AdjustDefaultScreenSpace(&digits[index]);
}

void UI_ICMoReadCurrentBalance() {
    if (!g_cashOverlayUseCash) {
        g_cashCurrencySprite.pvrSurfaceIndex = 45;
        g_cashOverlayWork.displayedBalance = ((int32_t)(g_playerStats.segaCoins));
        g_cashCurrencySprite.scaledWidth = 40;
    } else {
        g_cashCurrencySprite.pvrSurfaceIndex = kCashCurrencySprites[g_cashOverlayWork.currency];
        g_cashOverlayWork.displayedBalance = g_playerStats.cash;
        g_cashCurrencySprite.scaledWidth = 80;
    }
    g_cashCurrencySprite.scaledHeight = 40;
}

int32_t UI_ICMoBalanceStep(int32_t difference) {
    int32_t step;
    int32_t index;
    const int32_t sign = difference < 0 ? -1 : 1;
    if (difference < 0)
        difference = ((int32_t)(0U - ((uint32_t)(difference))));
    step = 0;
    for (index = 0; index < 5; ++index) {
        if (difference >= kCashDenominations[index])
            step += kCashDenominations[index];
        while (difference >= kCashDenominations[index])
            difference -= kCashDenominations[index];
    }
    return step * sign;
}

void UI_ICMoUpdateBalance() {
    CashOverlayWork *work = &(g_cashOverlayWork);
    if (work->balanceAnimating == 1) {
        if (work->displayedBalance > work->targetBalance) {
            work->balanceStep = UI_ICMoBalanceStep(work->displayedBalance - work->targetBalance);
            work->displayedBalance -= work->balanceStep;
            if (work->displayedBalance <= work->targetBalance)
                work->displayedBalance = work->targetBalance;
        } else if (work->displayedBalance < work->targetBalance) {
            work->balanceStep = UI_ICMoBalanceStep(work->targetBalance - work->displayedBalance);
            work->displayedBalance += work->balanceStep;
            if (work->displayedBalance >= work->targetBalance)
                work->displayedBalance = work->targetBalance;
        }
        if (g_cashOverlayUseCash)
            g_playerStats.cash = work->displayedBalance;
        else
            g_playerStats.segaCoins = ((uint32_t)(work->displayedBalance));
    }
    if (work->displayedBalance == work->targetBalance) {
        work->balanceAnimating = 0;
        if (!UI_ICONHasSubmenuMode(13)) {
            g_cashAutoCloseFrames = ((int8_t)(((uint8_t)(g_cashAutoCloseFrames)) + 1U));
            if (g_cashAutoCloseFrames > 29) {
                work->state = 4;
                g_cashAutoCloseFrames = 0;
            }
        }
    }
}

void UI_ICMoDrawAmount(float x, float y, float depth, int32_t value) {
    int32_t rangeIndex;
    int32_t length;
    float adjustment;
    int32_t index;
    for (rangeIndex = 0; rangeIndex < (int32_t)(sizeof(g_cashBalanceDigits) / sizeof((g_cashBalanceDigits)[0])); ++rangeIndex) {
        ScreenSpaceParams *digit = &((g_cashBalanceDigits)[rangeIndex]);
        digit->depthOrScale = depth;
        digit->halfScreenY = y;
    }
    g_cashBalanceSuffix.depthOrScale = depth;
    length = 0;
    if (g_cashOverlayWork.currency == 1) {
        length = value >= 10000 ? 5 : value >= 1000 ? 4 : value >= 100 ? 3 : value >= 10 ? 2 : 1;
    }

    if (!g_cashOverlayUseCash) {
        g_cashBalanceSuffix.pvrSurfaceIndex = 59;
        g_cashBalanceSuffix.scaledWidth = 24;
        g_cashBalanceSuffix.scaledHeight = 24;
        adjustment = 4.0f;
    } else {
        g_cashBalanceSuffix.pvrSurfaceIndex = kCashCurrencySuffixes[g_cashOverlayWork.currency];
        g_cashBalanceSuffix.scaledWidth = 16;
        g_cashBalanceSuffix.scaledHeight = 16;
        adjustment = 0.0f;
    }
    g_cashBalanceSuffix.halfScreenX = ((32.0f - ((float)(length)) * 16.0f) + x) + adjustment;
    g_cashBalanceSuffix.halfScreenY = y - adjustment;
    for (index = 0; index < 5; ++index) {
        g_cashBalanceDigits[index].halfScreenX = kCashBalanceDigitOffsets[index] + x;
        if (length)
            g_cashBalanceDigits[index].halfScreenX += 16.0f;
    }
    SetCashDigits(g_cashBalanceDigits, value);
    DrawCashDigits(g_cashBalanceDigits);
    AdjustDefaultScreenSpace(&g_cashBalanceSuffix);
}

void UI_ICMoDrawBalance(void *param) {
    const int32_t value =
        UI_ICONHasSubmenuMode(13) ? g_cashOverlayWork.displayedBalance - g_cashOverlayWork.selectorResult : g_cashOverlayWork.displayedBalance;
    g_cashCurrencySprite.halfScreenX = g_cashBalancePosition.x - 10.0f;
    g_cashCurrencySprite.halfScreenY = g_cashBalancePosition.y;
    AdjustDefaultScreenSpace(&g_cashCurrencySprite);
    UI_DrawIconFrame(g_cashBalancePosition.x - 50.0f, g_cashBalancePosition.y - 15.0f, 2.0f, 6);
    UI_ICMoDrawAmount(g_cashBalancePosition.x + 80.0f, g_cashBalancePosition.y + 10.0f, g_cashBalancePosition.depth, value);
}

void UI_ICMoUpdateSelector() {
    const uint8_t input = UI_DecodeInputCode(g_iconInputCache[2], 0x55);
    CashOverlayWork *work = &(g_cashOverlayWork);
    if (input == 0 || input == 2 || input == 4 || input == 6) {
        if (work->selectorPosition.retained16 == 4) {
            shenExecuteAICACommand(0x500abU, 0, 0);
            work->selectorPosition.retained16 = kCashDirectionSelections[input];
            work->selectorResult += g_cashSelectorDefaults[work->selectorPosition.retained16];
            if (work->selectorResult >= work->displayedBalance)
                work->selectorResult = work->displayedBalance;
        }
    } else if (input == 8) {
        work->selectorState = 4;
        work->state = 4;
    } else if (input == 9) {
        if (!work->selectorResult) {
            work->state = 4;
            work->selectorState = 4;
        } else {
            work->selectorResult = 0;
        }
    }
}

void UI_ICMoDrawSelector(void *param) {
    int32_t row;
    IconMenuPosition *position = &(g_cashOverlayWork.selectorPosition);
    for (row = 0; row < 4; ++row) {
        int32_t index;
        ScreenSpaceParams *sprite = &(g_cashSelectorRows[row]);
        sprite->halfScreenX = position->x + kCashSelectorRowX[row];
        sprite->halfScreenY = position->y + kCashSelectorRowY[row];
        if (position->retained16 == row) {
            g_cashSelectorPulseScale += 0.25f;
            if (!(2.0f > g_cashSelectorPulseScale)) {
                g_cashSelectorPulseScale = 1.0f;
                position->retained16 = 4;
            }
        }
        AdjustScreenSpaceWithParams(&(*sprite), 0xb0000000U, 0);
        for (index = 0; index < 5; ++index) {
            ScreenSpaceParams *digit = &(g_cashSelectorDigits[index]);
            digit->halfScreenX = (position->x + kCashSelectorRowX[row]) + kCashSelectorDigitOffsets[index];
            digit->halfScreenY = position->y + kCashSelectorRowY[row];
            digit->positionScaleX = 1.0f;
            digit->positionScaleY = 1.0f;
            if (position->retained16 == row) {
                digit->halfScreenX = (position->x + kCashSelectorRowX[row]) + kCashSelectorPulseOffsets[index];
                digit->positionScaleX = g_cashSelectorPulseScale;
                digit->positionScaleY = g_cashSelectorPulseScale;
            }
        }
        SetCashDigits(g_cashSelectorDigits, g_cashSelectorDefaults[row]);
        DrawCashDigits(g_cashSelectorDigits);
    }
    UI_ICMoDrawAmount(position->x - 6.0f, position->y + 80.0f, g_cashSelectorDigits[0].depthOrScale, g_cashOverlayWork.selectorResult);
}

void UI_ICMoSelectorCallback() {
    CashOverlayWork *work = &(g_cashOverlayWork);
    switch (work->selectorState) {
    int32_t rangeIndex;
    case 1:
        if (UI_IconSlideIn(&work->selectorPosition, 112.0f))
            work->selectorState = 3;

        break;
    case 2:
        shenExecuteAICACommand(0x400abU, 0, 0);
        work->selectorState = 1;
        work->selectorResult = 0;
        for (rangeIndex = 0; rangeIndex < (int32_t)(sizeof(g_cashSelectorRows) / sizeof((g_cashSelectorRows)[0])); ++rangeIndex) {
            ScreenSpaceParams *sprite = &((g_cashSelectorRows)[rangeIndex]);
            sprite->pvrSurfaceIndex = kCashCurrencySprites[work->currency];
        }
        UI_ICONSetSubmenuMode(13);
        UI_ICONSetModalFlag(13, 1);
        break;
    case 3:
        UI_ICMoUpdateSelector();
        break;
    case 4:
        if (work->selectorPosition.retained16 == 4) {
            shenExecuteAICACommand(0x400abU, 0, 0);
            work->selectorState = 5;
        }
        break;
    case 5:
        if (UI_IconSlideOut(&work->selectorPosition, -176.0f)) {
            UI_ICONRestoreInput();
            work->selectorState = 0;
            UI_ICONSetSubmenuMode(0);
            UI_ICONSetModalFlag(13, 0);
        }

        break;
    }
    if (UI_ICONGetModalFlag(13))
        SubmitRenderCallback(UI_ICMoDrawSelector, nullptr);
}

void UI_ICMoCallback(TaskData *taskData) {
    CashOverlayWork *work = &(g_cashOverlayWork);
    switch (work->state) {
    case 1:
        if (UI_IconSlideIn(&g_cashBalancePosition, 80.0f))
            work->state = 3;

        break;
    case 2:
        shenExecuteAICACommand(0x400abU, 0, 0);
        UI_ICMoReadCurrentBalance();
        work->state = 1;
        UI_ICONSetModalFlag(12, 1);
        UI_ICONCaptureInput(5);
        break;
    case 3:
        UI_ICMoUpdateBalance();
        break;
    case 4:
        shenExecuteAICACommand(0x400abU, 0, 0);
        work->state = 5;
        break;
    case 5:
        if (UI_IconSlideOut(&g_cashBalancePosition, -516.0f)) {
            work->state = 0;
            UI_ICONSetModalFlag(12, 0);
            UI_ICONRestoreInput();
            UI_ICONSetSubmenuMode(0);
            work->balanceAnimating = 0;
            g_cashOverlayUseCash = 1;
        }

        break;
    }
    if (UI_ICONGetModalFlag(12))
        SubmitRenderCallback(UI_ICMoDrawBalance, nullptr);
    UI_ICMoSelectorCallback();
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int32_t kCashDenominations[5] = {10000, 1000, 100, 10, 1};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int16_t kCashCurrencySprites[4] = {43, 43, 43, 45};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int16_t kCashCurrencySuffixes[4] = {58, 56, 57, 59};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kCashBalanceDigitOffsets[6] = {-48.0f, -32.0f, -16.0f, 0.0f, 16.0f, 32.0f};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kCashSelectorRowX[4] = {0.0f, -46.0f, 0.0f, 47.0f};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kCashSelectorRowY[4] = {-35.0f, 0.0f, 36.0f, 0.0f};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kCashSelectorDepths[4] = {1.0f, 2.0f, 1.0f, 3.0f};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kCashSelectorDigitOffsets[5] = {-56.0f, -40.0f, -24.0f, -8.0f, 8.0f};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kCashSelectorPulseOffsets[5] = {-68.0f, -48.0f, -28.0f, -8.0f, 12.0f};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint8_t kCashDirectionSelections[12] = {0, 4, 3, 4, 2, 4, 1, 4, 4, 0, 2, 0};
#endif
