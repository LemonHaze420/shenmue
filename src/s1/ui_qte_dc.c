#include "shenmue_dc.h"
#include "s1/ui_qte_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/qte_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/ui_inventory_dc.h"
#include "s1/render_callbacks_dc.h"
#include <mathf.h>
#include <string.h>
#if SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "enhancements/misc_mods_dc.h"
#endif

#if SHENMUE_IS_S1
static const uint16_t kQteSymbolSprites[5] = {263, 270, 273, 274, 0};
#else
static const uint16_t kQteSymbolSprites[5] = {17, 25, 28, 29, 0};
#endif

IconMenuPosition g_qteMenuPosition;
ScreenSpaceParams g_qtePresentation;
QteOverlayWork g_qteOverlayWork;
int8_t g_qteRequested;
int8_t g_qteAnimation;
int16_t g_qtePreviousResult;
#if SHENMUE_IS_S1
int32_t g_qteTimeoutBoostCount;
int32_t g_qteSessionActive;
int32_t g_qteFlashOnFrames = 0;
int32_t g_qteFlashOffFrames = 0;
#else
int32_t g_qteSessionFrameCount = 0;
int32_t g_qteSessionActive;
#endif

#if SHENMUE_IS_S1

#else

void UI_QteSessionControl(uint8_t mode) {
    switch (mode) {
    case 0:
        g_qteSessionFrameCount = 0;
        g_qteSessionActive = 1;
        PAUS_SetFreeState();
        break;
    case 1:
        g_qteSessionFrameCount = ((int32_t)(((uint32_t)(g_qteSessionFrameCount)) + 1U));
        break;
    case 2:
        g_qteSessionFrameCount = 0;
        PAUS_ClearFreeState();
        g_qteSessionActive = 0;
        break;
    }
}

int32_t UI_GetQteSessionFrameCount() {
    return g_qteSessionFrameCount;
}

int32_t GetQteSessionActive() {
    return g_qteSessionActive;
}

#endif

#if SHENMUE_IS_S1
void UI_QTEOverlayRequest(uint16_t expectedStatus, int16_t timeoutFrames, uint8_t flags) {
    QteOverlayWork *work = &g_qteOverlayWork;
    int8_t bit;
    work->flags = flags;
    work->timeoutScale = 1.0f;
    g_qteFlashOnFrames = 3;
    g_qteFlashOffFrames = 2;
    work->timeoutFrames = timeoutFrames > 0 ? timeoutFrames : 1;
    if (work->timeoutFrames != 0x7fff) {
        if (work->timeoutBoostEnabled && g_qteTimeoutBoostCount >= 1) {
            int16_t frames = work->timeoutPendingBonusFrames;
            if (frames > -1) {
                work->timeoutFrames += frames;
                work->timeoutPendingBonusFrames = -1;
            } else {
                work->timeoutFrames += work->timeoutAccumulatedFrames;
            }
            frames = work->timeoutMaximumFrames;
            if (work->timeoutFrames >= frames)
                work->timeoutFrames = frames;
        }
        work->timeoutFrames = (int16_t)(int32_t)((float)work->timeoutFrames * work->timeoutScale);
        if (work->timeoutFrames < 1)
            work->timeoutFrames = 1;
    }
    work->elapsed = 0;
    work->state = 2;
    work->result = 0xFFFF;
    if (!(work->flags & 0x20U)) {
        for (bit = 0; bit < 12; ++bit) {
            if (expectedStatus & (1 << bit))
                break;
        }
        expectedStatus = (uint16_t)(1 << bit);
    }
    work->expectedStatus = expectedStatus;
    g_qteRequested = 1;
    g_qteAnimation = 0;
    if (work->expectedStatus & 0xffU) {
        g_qtePresentation.pvrSurfaceIndex = 272;
        for (bit = 0; bit < 7; ++bit) {
            if (work->expectedStatus & (1 << bit))
                break;
        }
        g_qtePresentation.angle = bit << 13;
        g_qtePresentation.positionScaleY = bit == 0 || bit == 4 ? 0.9f : 1.0f;
    } else {
        for (bit = 0; bit < 4; ++bit) {
            if ((work->expectedStatus >> 8) & (1 << bit))
                break;
        }
        g_qtePresentation.pvrSurfaceIndex = kQteSymbolSprites[bit];
        g_qtePresentation.angle = 0;
        g_qtePresentation.positionScaleY = 1.0f;
    }
}
#else
void UI_QTEOverlayRequest(uint16_t expectedStatus, int16_t timeoutFrames, uint8_t flags) {
    g_qteOverlayWork.flags = flags;
    if (timeoutFrames <= 0)
        timeoutFrames = 1;
    g_qteOverlayWork.timeoutFrames = timeoutFrames;
    g_qteOverlayWork.elapsed = 0;
    g_qteOverlayWork.state = 2;
    g_qteOverlayWork.result = 0xFFFF;
    if (!(flags & 0x20U)) {
        uint8_t bit = 0;
        while (bit < 12 && !(expectedStatus & (1U << bit)))
            ++bit;
        expectedStatus = ((uint16_t)(1U << bit));
    }
    g_qteOverlayWork.expectedStatus = expectedStatus;
    g_qteRequested = 1;
    g_qteAnimation = 0;
    if (expectedStatus & 0xffU) {
        uint8_t bit;
        g_qtePresentation.pvrSurfaceIndex = SHENMUE_IS_S1 ? 272 : 27;
        bit = 0;
        while (bit < 7 && !(expectedStatus & (1U << bit)))
            ++bit;
        g_qtePresentation.angle = ((uint32_t)(bit)) << 13;
        g_qtePresentation.positionScaleY = bit == 0 || bit == 4 ? 0.9f : 1.0f;
    } else {
        uint8_t bit = 0;
        while (bit < 4 && !((expectedStatus >> 8) & (1U << bit)))
            ++bit;
        g_qtePresentation.pvrSurfaceIndex = kQteSymbolSprites[bit];
        g_qtePresentation.angle = 0;
        g_qtePresentation.positionScaleY = 1.0f;
    }
}

#endif

#if SHENMUE_IS_S1

void UI_ICQuCallback(TaskData *taskData) {
#else

void UI_ICMCCallback(TaskData *taskData) {
#endif
    g_qteOverlayWork.state = 0;
    UI_QteInitializeSprite();
    g_qteSessionActive = 0;
#if SHENMUE_IS_S1
    g_qteTimeoutBoostEnabled = 1;
    g_qteTimeoutStepFrames = 4;
    g_qteTimeoutAccumulatedFrames = 0;
    g_qteTimeoutPendingBonusFrames = -1;
    g_qteTimeoutMaximumFrames = 32;
    g_qteOverlayWork.timeoutScale = 1.0f;
    HLib_SetCurrentTaskMainCallback(UI_ICQuMainCallback);
#else
    HLib_SetCurrentTaskMainCallback(UI_ICMCMainCallback);
#endif
}

#if SHENMUE_IS_S1

void UI_ICQuMainCallback(TaskData *taskData) {
#else

void UI_ICMCMainCallback(TaskData *taskData) {
#endif
    QteOverlayWork *work = &(g_qteOverlayWork);
    const uint8_t flags = work->flags;
    switch (work->state) {
#if SHENMUE_IS_S1
    case 0:
        break;
#endif

    case 2:
        if (flags & 1U)
            shenExecuteAICACommand(0x700ab, 0, 0);
        UI_ICONCaptureInput(2);
        work->state = 1;
        UI_ICONSetSubmenuMode(11);
        UI_ICONSetModalFlag(11, 1);
        g_qteRequested = 1;
        g_qtePreviousResult = -1;
        g_qteMenuPosition.x = 320.0f;
        break;
    case 1:
        work->state = 3;
        break;

#if SHENMUE_IS_S1
    case 5:
        if (((flags & 4U) && (uint16_t)g_qtePreviousResult != 0xa000U) || (uint8_t)UI_IconSlideOut(&g_qteMenuPosition, -176.0f)) {
            UI_ICONRestoreInput();
            work->state = 0;
            UI_ICONSetSubmenuMode(0);
            UI_ICONSetModalFlag(11, 0);
        }
#else
    case 3:
        if (flags & 0x20U)
            UI_QteReadDirectionInput();
        else
            UI_QteReadInput();
#endif

        break;
    case 4:
        if (flags & 0x10U) {
            work->state = 0;
            UI_ICONSetSubmenuMode(0);
            UI_ICONSetModalFlag(11, 0);
            g_qteMenuPosition.x = -176.0f;
            UI_ICONRestoreInput();
        } else {
            work->state = 5;
        }
        break;

#if SHENMUE_IS_S1
    case 3:
        if (flags & 0x20U)
            UI_QteReadDirectionInput();
        else
            UI_QteReadInput();
#else
    case 5:
        if ((uint8_t)UI_IconSlideOut(&g_qteMenuPosition, -176.0f)) {
            UI_ICONRestoreInput();
            work->state = 0;
            UI_ICONSetSubmenuMode(0);
            UI_ICONSetModalFlag(11, 0);
        }
#endif

        break;
    }
    if ((work->flags & 2U) && UI_ICONGetModalFlag(11) && g_qteRequested)
        SubmitRenderCallback(UI_QteDraw, nullptr);
}

#if SHENMUE_IS_S1
void UI_QteReadInput() {
    QteOverlayWork *work;
    register const int32_t input = ((uint16_t)(UI_GetCachedInput(1) & 0xf6c6));
    register uint16_t mask = kQteDirectionMasks[(uint8_t)(input >> 12)];
    int8_t count = 0;
    if (input & 0x400U) {
        ++count;
        mask |= 0x100U;
    }
    if (input & 0x200U) {
        ++count;
        mask |= 0x200U;
    }
    if (input & 2U) {
        ++count;
        mask |= 0x800U;
    }
    if (input & 4U) {
        ++count;
        mask |= 0x400U;
    }
    work = &g_qteOverlayWork;
    {
        const int32_t expected = work->expectedStatus;
        if (!(mask & 0xf00U)) {
            if (expected == 1 && (input & 0x1000U))
                mask = 1;
            if (expected == 0x10 && (input & 0x2000U))
                mask = 0x10;
            if (expected == 0x40 && (input & 0x4000U))
                mask = 0x40;
            if (expected == 4 && (input & 0x8000U))
                mask = 4;
        }
    }
#if SHENMUE_DC_MODS
    if (MOD_ENABLED(QteSuccess)) {
        mask = work->expectedStatus;
        count = 0;
    }
#endif
    if (mask) {
        work->result = ((int16_t)(mask));
        if (count >= 2 || ((g_qteOverlayWork.result & 0xf00U) && ((int8_t)(g_qteOverlayWork.result)))) {
            (work->flags & 8U) && (work->flags & 1U) ? shenExecuteAICACommand(0x900ab, 0, 0) : shenExecuteAICACommand(0xa00ab, 0, 0);
            work->result = 0;
            UpdateAveragedRuntimeStatPageSlot(1, work->elapsed);
        } else {
            if (work->result == (int16_t)work->expectedStatus) {
                work->result |= 0x2000;
                (work->flags & 8U) && (work->flags & 1U) ? shenExecuteAICACommand(0xa00ab, 0, 0) : shenExecuteAICACommand(0x900ab, 0, 0);
                UpdateAveragedRuntimeStatPageSlot(0, work->elapsed);
            } else {
                work->result = 0;
                (work->flags & 8U) && (work->flags & 1U) ? shenExecuteAICACommand(0x900ab, 0, 0) : shenExecuteAICACommand(0xa00ab, 0, 0);
                UpdateAveragedRuntimeStatPageSlot(1, work->elapsed);
            }
        }
        work->state = 4;
        g_qteRequested = 1;
    } else if (work->timeoutFrames != 0x80) {
        if (++work->elapsed > work->timeoutFrames) {
            work->result = ((int16_t)(0xa000U));
            g_qtePreviousResult = work->result;
            work->state = 4;
            work->timeoutFrames = 0;
            (work->flags & 8U) && (work->flags & 1U) ? shenExecuteAICACommand(0x900ab, 0, 0) : shenExecuteAICACommand(0xa00ab, 0, 0);
            UpdateAveragedRuntimeStatPageSlot(1, work->elapsed);
            g_qteRequested = 1;
        }
    }
    UI_QteUpdateBlink();
}
#else
void UI_QteReadInput() {
    QteOverlayWork *work = &(g_qteOverlayWork);
    const uint16_t input = g_iconInputCache[1];
    uint16_t mask = kQteDirectionMasks[input >> 12U];
    int8_t count = 0;
    if (input & 0x400U) {
        ++count;
        mask |= 0x100U;
    }
    if (input & 0x200U) {
        ++count;
        mask |= 0x200U;
    }
    if (input & 2U) {
        ++count;
        mask |= 0x800U;
    }
    if (input & 4U) {
        ++count;
        mask |= 0x400U;
    }
    if (!(mask & 0xf00U)) {
        if (work->expectedStatus == 1 && (input & 0x1000U))
            mask = 1;
        if (work->expectedStatus == 0x10 && (input & 0x2000U))
            mask = 0x10;
        if (work->expectedStatus == 0x40 && (input & 0x4000U))
            mask = 0x40;
        if (work->expectedStatus == 4 && (input & 0x8000U))
            mask = 4;
    }
    if (mask) {
        work->result = ((int16_t)(mask));
        if (count >= 2 || ((mask & 0xf00U) && ((int8_t)(mask)))) {
            shenExecuteAICACommand((work->flags & 8U) && (work->flags & 1U) ? 0x900ab : 0xa00ab, 0, 0);
            work->result = 0;
            work->flags &= 0xefU;
        } else if (mask == work->expectedStatus) {
            work->result = ((int16_t)(mask | 0x2000U));
            shenExecuteAICACommand((work->flags & 8U) && (work->flags & 1U) ? 0xa00ab : 0x900ab, 0, 0);
            if (work->flags & 4U)
                work->flags |= 0x10U;
        } else {
            work->result = 0;
            shenExecuteAICACommand((work->flags & 8U) && (work->flags & 1U) ? 0x900ab : 0xa00ab, 0, 0);
            work->flags &= 0xefU;
        }
        work->state = 4;
        g_qteRequested = 1;
    } else if (work->timeoutFrames != 0x80) {
        work->elapsed = ((int16_t)(((uint16_t)(work->elapsed)) + 1U));
        if (work->elapsed > work->timeoutFrames) {
            work->result = ((int16_t)(0xa000U));
            g_qtePreviousResult = work->result;
            work->state = 4;
            work->timeoutFrames = 0;
            shenExecuteAICACommand((work->flags & 8U) && (work->flags & 1U) ? 0x900ab : 0xa00ab, 0, 0);
            work->flags &= 0xefU;
            g_qteRequested = 1;
        }
    }
    UI_QteUpdateBlink();
}
#endif

#if SHENMUE_IS_S1
void UI_QteReadDirectionInput() {
    const int32_t input = ((uint16_t)(UI_GetCachedInput(1) & 0xf6c6));
    uint16_t mask = kQteDirectionMasks[(uint8_t)(input >> 12)];
    QteOverlayWork *work = &(g_qteOverlayWork);
    const int32_t expected = work->expectedStatus;
    if (expected & 0x40U) {
        mask &= 0xeeU;
        if (input & 0x4000U)
            mask = 0x40;
        if (input & 0x8000U)
            mask = 4;
    } else {
        mask &= 0xbbU;
        if (input & 0x1000U)
            mask = 1;
        if (input & 0x2000U)
            mask = 0x10;
    }
#if SHENMUE_DC_MODS
    if (MOD_ENABLED(QteSuccess))
        mask = (uint16_t)expected;
#endif
    if (expected & mask) {
        work->result = ((int16_t)(mask | 0x2000U));
        (work->flags & 8) && (work->flags & 1U) ? shenExecuteAICACommand(0xa00ab, 0, 0) : shenExecuteAICACommand(0x900ab, 0, 0);
        work->state = 4;
        UpdateAveragedRuntimeStatPageSlot(0, work->elapsed);
    } else if (work->timeoutFrames != 0x80) {
        if (++work->elapsed > work->timeoutFrames) {
            work->result = ((int16_t)(0xa000U));
            g_qtePreviousResult = work->result;
            work->state = 4;
            work->timeoutFrames = 0;
            (work->flags & 8U) && (work->flags & 1U) ? shenExecuteAICACommand(0x900ab, 0, 0) : shenExecuteAICACommand(0xa00ab, 0, 0);
            UpdateAveragedRuntimeStatPageSlot(1, work->elapsed);
            g_qteRequested = 1;
        }
    }
    UI_QteUpdateBlink();
}
#else
void UI_QteReadDirectionInput() {
    QteOverlayWork *work = &(g_qteOverlayWork);
    const uint16_t input = g_iconInputCache[1];
    uint16_t mask = kQteDirectionMasks[input >> 12U];
    if (work->expectedStatus & 0x40U) {
        mask &= 0xeeU;
        if (input & 0x4000U)
            mask = 0x40;
        if (input & 0x8000U)
            mask = 4;
    } else {
        mask &= 0xbbU;
        if (input & 0x1000U)
            mask = 1;
        if (input & 0x2000U)
            mask = 0x10;
    }
    if (work->expectedStatus & mask) {
        work->result = ((int16_t)(mask | 0x2000U));
        shenExecuteAICACommand((work->flags & 8U) && (work->flags & 1U) ? 0xa00ab : 0x900ab, 0, 0);
        work->state = 4;
    } else if (work->timeoutFrames != 0x80) {
        work->elapsed = ((int16_t)(((uint16_t)(work->elapsed)) + 1U));
        if (work->elapsed > work->timeoutFrames) {
            work->result = ((int16_t)(0xa000U));
            g_qtePreviousResult = work->result;
            work->state = 4;
            work->timeoutFrames = 0;
            shenExecuteAICACommand((work->flags & 8U) && (work->flags & 1U) ? 0x900ab : 0xa00ab, 0, 0);
            g_qteRequested = 1;
        }
    }
    UI_QteUpdateBlink();
}
#endif

void UI_QteInitializeSprite() {
    ScreenSpaceParams *sprite;
    g_qteMenuPosition.x = -176.0f;
    g_qteMenuPosition.y = 240.0f;
    g_qteMenuPosition.speed = 1.0f;
    g_qteMenuPosition.retained0c = 0.0f;
    g_qteMenuPosition.retained16 = 0;
    g_qteMenuPosition.depth = 3.0f;
    sprite = &(g_qtePresentation);
    sprite->pvrSurfaceIndex = SHENMUE_IS_S1 ? 263 : 17;
    sprite->flags14 = 0;
    sprite->halfScreenX = g_qteMenuPosition.x;
    sprite->halfScreenY = g_qteMenuPosition.y;
    sprite->scaledWidth = 64;
    sprite->scaledHeight = 64;
    sprite->positionScaleX = 1.0f;
    sprite->positionScaleY = 1.0f;
    sprite->angle = 0;
    sprite->depthOrScale = g_qteMenuPosition.depth;
    sprite->alignmentType = 5;
#if SHENMUE_IS_S1
    g_qteTimeoutBoostCount = 0;
#else
    g_qteSessionFrameCount = 0;
#endif
}

void UI_QteUpdateBlink() {
    if (g_qteOverlayWork.state != 3)
        return;
    if (g_qteRequested == 1) {
#if SHENMUE_IS_S1
        if (++g_qteAnimation >= g_qteFlashOnFrames) {
#else
        if (++g_qteAnimation >= 3) {
#endif
            g_qteRequested = 0;
            g_qteAnimation = 0;
        }
        if (g_qteAnimation == 1 && (g_qteOverlayWork.flags & 1U))
            shenExecuteAICACommand(0x700ab, 0, 0);
    } else {
#if SHENMUE_IS_S1
        if (++g_qteAnimation >= g_qteFlashOffFrames) {
#else
        if (++g_qteAnimation >= 2) {
#endif
            g_qteRequested = 1;
            g_qteAnimation = 0;
        }
    }
}

void UI_QteDraw(void *unused) {
    ScreenSpaceParams *sprite = &(g_qtePresentation);
    sprite->halfScreenX = g_qteMenuPosition.x;
    if (g_qteOverlayWork.flags & 0x20U) {
        int8_t index;
        for (index = 0; index < 8; ++index) {
            if (g_qteOverlayWork.expectedStatus & (1 << index)) {
                sprite->angle = index * 0x2000;
                sprite->halfScreenX = SHEN_FMA(55.0f, CalculateFixedSine(sprite->angle), g_qteMenuPosition.x);
                sprite->halfScreenY = -(CalculateFixedCosine(sprite->angle) * 55.0f) + g_qteMenuPosition.y;
                AdjustDefaultScreenSpace(&g_qtePresentation);
            }
        }
    } else {
        AdjustDefaultScreenSpace(&g_qtePresentation);
    }
}

void EVT_AT_ResultQTE() {
    g_qteOverlayWork.result = 0xFFFF;
    g_qteOverlayWork.state = 4;
}

int16_t EV_ConsumeQteResult() {
    short sVar1;
    sVar1 = g_qteOverlayWork.result;
    g_qteOverlayWork.result = 0xffff;
    return sVar1;
}

void EVT_AT_QTE(uint16_t expectedStatus, int16_t timeoutFrames, int8_t promptMode, uint8_t bonusFrames, int32_t unused) {
    uint8_t flags;
    int16_t timeout;
#if SHENMUE_IS_S1
    if (promptMode == 4) {
        timeout = timeoutFrames;
    } else {
        if (timeoutFrames != 0x7fff)
            timeout = ((int16_t)(bonusFrames + timeoutFrames));
        else
            timeout = timeoutFrames;
    }
#else
    if (promptMode != 4) {
        if (timeoutFrames != 0x7fff)
            timeout = ((int16_t)(bonusFrames + timeoutFrames));
        else
            timeout = timeoutFrames;
    } else
        timeout = timeoutFrames;
#endif

    if (promptMode == 2)
        flags = 7;
    if (promptMode == 3)
        flags = 11;
    if (promptMode == 0 || promptMode == 1)
        flags = 3;
    if (promptMode == 4)
        flags = 0x17;
    if (promptMode == 5)
        flags = 0x37;
    UI_QTEOverlayRequest(expectedStatus, timeout, flags);
}

uint8_t EV_IsQteIdle() {
    if (!g_qteOverlayWork.state)
        return true;
    return false;
}

#if SHENMUE_IS_S1

void UI_SetQteTimeoutStepFrames(int16_t frames) {
    (&g_qteOverlayWork)->timeoutStepFrames = frames < 0 ? 4 : frames;
}

void UI_SetQteTimeoutBoost(int32_t enabled) {
    g_qteTimeoutBoostEnabled = enabled;
}

int32_t UI_GetQteTimeoutBoost() {
    return g_qteTimeoutBoostEnabled;
}

void UI_SetQteTimeoutPendingBonusFrames(int16_t frames) {
    g_qteTimeoutPendingBonusFrames = frames;
}

void UI_SetQteTimeoutMaximumFrames(int16_t frames) {
    g_qteTimeoutMaximumFrames = frames;
}

void UI_QteSessionControl(uint8_t mode) {
    switch (mode) {
    case 0:
        g_qteTimeoutBoostCount = 0;
        g_qteSessionActive = 1;
        g_qteTimeoutAccumulatedFrames = 0;
        PAUS_SetFreeState();
        break;
    case 1:
        if (g_qteSessionActive == 1) {
            if (++g_qteTimeoutBoostCount <= 2)
                g_qteTimeoutAccumulatedFrames = ((int16_t)(g_qteTimeoutAccumulatedFrames + g_qteTimeoutStepFrames));
        }
        break;
    case 2:
        g_qteTimeoutBoostCount = 0;
        PAUS_ClearFreeState();
        g_qteTimeoutBoostEnabled = 1;
        g_qteTimeoutStepFrames = 4;
        g_qteTimeoutAccumulatedFrames = 0;
        g_qteTimeoutPendingBonusFrames = -1;
        g_qteTimeoutMaximumFrames = 32;
        g_qteSessionActive = 0;
        break;
    }
}

int32_t UI_GetQteTimeoutBoostCount() {
    return g_qteTimeoutBoostCount;
}

int32_t GetQteSessionActive() {
    return g_qteSessionActive;
}

void UpdateAveragedRuntimeStatPageSlot(int8_t slotIndex, int32_t sampleValue) {
    const int32_t offset = slotIndex * 2;
    SHEN_BYTE *const pages = ((SHEN_BYTE *)(&g_playerStats.pages));
    const uint16_t count = *((uint16_t *)(pages + 0xe70 + offset));
    const uint32_t stored = *((uint16_t *)(pages + 0xe74 + offset));
    uint32_t next = count + 1;
    float average;
    if (count)
        average = SHEN_FMA(((float)(count)), ((float)(stored)) / 100.0f, ((float)(sampleValue))) / ((float)(next));
    else
        average = ((float)(sampleValue));
    if (average <= 0.01f)
        average = 0.01f;
    if (next >= 0xffffU)
        next = 0xffffU;
    *((uint16_t *)(pages + 0xe70 + offset)) = ((uint16_t)(next));
    *((uint16_t *)(pages + 0xe74 + offset)) = ((uint16_t)(((int32_t)(average * 100.0f))));
}

#endif

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const uint16_t kQteDirectionMasks[16] = {0, 1, 0x10, 0, 0x40, 0x80, 0x20, 0, 4, 2, 8, 0, 0x6772, 0x3e2d, 0x7974, 0x6570};
#endif
