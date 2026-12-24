#if !defined(__cplusplus) && !defined(SHENMUE_S1_UI_CASH_DC_HPP)
#define SHENMUE_S1_UI_CASH_DC_HPP
#include "shenmue_dc.h"
#include "s1/ui_inventory_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
extern int32_t g_cashDisplayedBalance;
extern uint8_t g_cashCurrency;
extern uint16_t g_cashSelectorElapsedFrames;
extern int8_t g_cashAutoCloseFrames;
extern IconMenuPosition g_cashBalancePosition;
extern IconMenuPosition g_cashSelectorPosition;
extern ScreenSpaceParams g_cashCurrencySprite;
extern ScreenSpaceParams g_cashBalanceDigits[8];
extern ScreenSpaceParams g_cashBalanceSuffix;
extern ScreenSpaceParams g_cashSelectorRows[2];
extern ScreenSpaceParams g_cashSelectorArrows[2];
extern ScreenSpaceParams g_cashCancelLabel;
extern float g_cashSelectorPulseScale;
void UI_ICMoInitializeSelectorSprites();
void UI_ICMoInitializeSprites();
void InitGUIStates();
void DrawCashValue(float x, float y, float scale, float depth, int32_t value, uint32_t colour);
void DrawCashAmount(float x, float y, float depth, int32_t value, int8_t type);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

extern const int32_t kCashDenominations[5];
extern const int16_t kCashCurrencySprites[4];
extern const int16_t kCashCurrencySuffixes[4];
extern const float kCashBalanceDigitOffsets[6];
extern const float kCashSelectorRowX[4];
extern const float kCashSelectorRowY[4];
extern const float kCashSelectorDepths[4];
extern const float kCashSelectorDigitOffsets[5];
extern const float kCashSelectorPulseOffsets[5];
extern const uint8_t kCashDirectionSelections[12];

extern IconMenuPosition g_cashBalancePosition;
extern ScreenSpaceParams g_cashCurrencySprite;
extern ScreenSpaceParams g_cashBalanceDigits[5];
extern ScreenSpaceParams g_cashBalanceSuffix;
extern ScreenSpaceParams g_cashSelectorRows[4];
extern ScreenSpaceParams g_cashSelectorDigits[5];
extern float g_cashSelectorPulseScale;
extern int8_t g_cashAutoCloseFrames;
void UI_ICMoInitializeSprites();
void UI_ICMoReadCurrentBalance();
void UI_ICMoUpdateBalance();
int32_t UI_ICMoBalanceStep(int32_t difference);
void UI_ICMoDrawBalance(void *);
void UI_ICMoUpdateSelector();
void UI_ICMoDrawSelector(void *);
void UI_ICMoSelectorCallback();
void UI_ICMoDrawAmount(float x, float y, float depth, int32_t value);
void UI_ICMoSetCurrency(int8_t currency);
void UI_ICMoSetRequest(uint8_t request);
int8_t UI_ICMoGetCurrency();

#endif

#endif
