#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_QTE_HPP)
#define SHENMUE_S1_TASK_QTE_HPP

#include <stdbool.h>
#include <stdint.h>
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include "s1/screen_space_dc.h"
#include <stddef.h>
#endif


#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
struct QteOverlayWork {
    int8_t state;
    uint8_t flags;
    uint16_t expectedStatus;
    int16_t timeoutFrames;
    int16_t elapsed;
    uint16_t result;
    SHEN_BYTE retained0a[2];
#if SHENMUE_IS_S1
    int16_t timeoutStepFrames;
    int16_t timeoutAccumulatedFrames;
    int16_t timeoutPendingBonusFrames;
    int16_t timeoutMaximumFrames;
    int32_t timeoutBoostEnabled;
    float timeoutScale;
#endif
};


#if SHENMUE_IS_S1






SHEN_INLINE constexpr uint16_t kQteSymbolSprites[5] = {263, 270, 273, 274, 0};
extern int32_t g_qteTimeoutBoostCount;
extern int32_t g_qteFlashOnFrames;
extern int32_t g_qteFlashOffFrames;
#else


SHEN_INLINE constexpr uint16_t kQteSymbolSprites[5] = {17, 25, 28, 29, 0};
#endif
extern int8_t g_qteRequested;
extern int8_t g_qteAnimation;
extern int16_t g_qtePreviousResult;
extern int32_t g_qteSessionActive;
extern ScreenSpaceParams g_qtePresentation;
extern QteOverlayWork g_qteOverlayWork;
int32_t GetQteSessionActive();
void UI_QTEOverlayRequest(uint16_t expectedStatus, int16_t timeoutFrames, uint8_t flags);
void UI_QteSessionControl(uint8_t mode);
int32_t UI_GetQteSessionFrameCount();
#endif

void EVT_AT_ResultQTE();
int16_t EV_ConsumeQteResult();
void EVT_AT_QTE(uint16_t expectedStatus, int16_t timeoutFrames, int8_t promptMode, uint8_t bonusFrames, int32_t unused);
uint8_t EV_IsQteIdle();

#endif
