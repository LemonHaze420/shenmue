#include "shenmue_dc.h"
#include "s1/ui_inventory_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/qte_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/input_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#if SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"
#endif

PadCaptureEntry *g_notificationInput = nullptr;
PadCaptureEntry *g_notificationPreviousInput = nullptr;
void UI_ICNQMainCallback(TaskData *);
void UI_ICNQDraw(void *);

#if SHENMUE_IS_DEMO
Task *g_sicnTask = nullptr;
ScreenSpaceParams g_sicnSprites[7] = {0};
ScreenSpaceParams g_sicnPrimaryOverlay = SHEN_ZERO;
uint32_t g_sicnColour = 0;
int32_t g_sicnBob = 0;
int32_t g_sicnBobStep = 0;
int32_t g_sicnSavedPauseState = 0;
uint8_t g_sicnCloseRequested = 0;
uint8_t g_sicnPausePolicy = 0;
uint8_t g_uiState = 0;
uint8_t g_sicnActive = 0;
uint8_t g_notificationClockSlot = 0;
uint8_t g_sicnPauseLatched = 0;
uint8_t g_sicnItemPromptShown = 0;
uint8_t g_sicnNotebookHelpAcknowledged = 0;
uint8_t g_sicnItemHelpAcknowledged = 0;

void UI_SICNCallback(TaskData *);
void UI_SICNDraw(void *);

bool UI_SICNIsNotebookArea() {
    uint8_t token;
    if (g_sceneId != 80)
        return false;
    token = ((uint8_t)(UI_GetDefaultHelp(1)));
    if (token == 49 || token == 97)
        return false;
    {
char area[5] = {0};
    area[0] = ((char)(g_areaId));
    area[1] = ((char)(g_areaId >> 8));
    area[2] = ((char)(g_areaId >> 16));
    area[3] = ((char)(g_areaId >> 24));
    area[4] = 0;
    return !SIMM_CompareNames(area, "TIKN");

}
}

int32_t UI_SICNQuery(uint8_t mode) {
    if (mode == 0)
        return ((int8_t)(g_uiState));
    if (mode == 1)
        return ((int8_t)(g_sicnPausePolicy));
    if (mode == 2)
        return ((int8_t)(g_sicnActive));
    return 0;
}

void UI_SICNClearAll() {
    uint8_t help;
    if (!g_sicnTask)
        return;
    help = ((uint8_t)(UI_GetDefaultHelp(1)));
    if ((help == 27 || help == 86) && UI_SICNIsNotebookArea() && !g_sicnNotebookHelpAcknowledged) {
        if (g_sicnPausePolicy)
            g_sicnPausePolicy = 0;
    } else if (!(g_pauseActiveState & 2U)) {
        if (!g_sicnItemHelpAcknowledged && (g_uiState & 0x10U)) {
            g_sicnPausePolicy = 0;
            g_sicnCloseRequested = 0;
            g_uiState &= 0x10U;
        } else {
            HLib_DestroyTask(g_sicnTask);
            g_sicnTask = nullptr;
            g_sicnActive = 0;
            g_uiState = 0;
        }
        if (g_sicnSavedPauseState & 0x20U) {
            g_pauseActiveState = g_sicnSavedPauseState;
            g_sicnSavedPauseState = 0;
        }
    } else {
        g_sicnCloseRequested = 1;
    }
}

extern const float kSicnScalesY[7];

void UI_SICNSetState(uint32_t state, int8_t policy) {
    int8_t index;
    g_sicnPausePolicy = ((uint8_t)(policy));
    g_uiState = ((uint8_t)(state));
    if (!g_uiState) {
        UI_SICNClearAll();
        return;
    }
    for (index = 0; index < 7; ++index) {
        if (state & 1U) {
            ScreenSpaceParams *sprite = &(g_sicnSprites[index]);
            sprite->pvrSurfaceIndex = ((int16_t)(kSicnSpriteIds[index]));
            sprite->flags14 = 0;
            sprite->halfScreenX = kSicnPositions[index];
            sprite->halfScreenY = 424.0f;
            sprite->scaledWidth = kSicnWidths[index];
            sprite->scaledHeight = kSicnHeights[index];
            sprite->positionScaleX = kSicnScales[index];
            sprite->positionScaleY = kSicnScalesY[index];
            sprite->depthOrScale = 8.0f;
            sprite->alignmentType = 5;
        }
        state = ((uint8_t)(state)) >> 1;
    }
}

void UI_SICNEnqueue(uint32_t state, int8_t policy) {
    if (UI_SICNIsNotebookArea()) {
        const uint8_t help = ((uint8_t)(UI_GetDefaultHelp(1)));
        if (!help || help == 56) {
            if (g_sicnNotebookHelpAcknowledged)
                state &= 0xfeU;
            if (g_sicnItemHelpAcknowledged)
                state &= 0xefU;
            if (!((uint8_t)(state)))
                return;
        }
    }
    if (!(g_pauseActiveState & 2U) && !g_sicnTask) {
        ScreenSpaceParams *overlay;
        g_sicnTask = HLib_EnqueueTaskWithoutParameter(UI_SICNCallback, 15, 0);
        UI_SICNSetState(state, policy);
        overlay = &(g_sicnPrimaryOverlay);
        overlay->pvrSurfaceIndex = 33;
        overlay->flags14 = 0;
        overlay->halfScreenX = kSicnPositions[1];
        overlay->halfScreenY = 420.0f;
        overlay->scaledWidth = 32;
        overlay->scaledHeight = 32;
        overlay->positionScaleX = 1.7f;
        overlay->positionScaleY = 1.7f;
        overlay->depthOrScale = 7.0f;
        overlay->alignmentType = 5;
        g_sicnColour = 0xff000000U;
        g_sicnBob = 0;
        g_sicnBobStep = 10;
        g_sicnCloseRequested = 0;
        g_sicnActive = 1;
        g_sicnPauseLatched = 0;
        g_sicnSavedPauseState = g_pauseActiveState;
        if (g_pauseActiveState & 0x20U)
            g_pauseActiveState &= ~0x20U;
    } else if (g_sicnTask) {
        const int32_t previousPolicy = UI_SICNQuery(1);
        const int32_t previousState = UI_SICNQuery(0);
        UI_SICNSetState(previousState | state, ((int8_t)(policy | previousPolicy)));
        if (!(g_sicnSavedPauseState & 0x20U) && (g_pauseActiveState & 0x20U)) {
            g_sicnSavedPauseState = g_pauseActiveState;
            g_pauseActiveState &= ~0x20U;
        } else {
            g_sicnSavedPauseState = g_pauseActiveState;
        }
    }
}

void UI_SICNCallback(TaskData * unused) {
    if (g_pauseActiveState & 2U) {
        if (!g_sicnPauseLatched) {
            if (!g_sicnNotebookHelpAcknowledged && UI_SICNIsNotebookArea()) {
                const uint8_t help = ((uint8_t)(UI_GetDefaultHelp(1)));
                if (!help || help == 56)
                    g_sicnNotebookHelpAcknowledged = 1;
            }
            if (!g_sicnPausePolicy)
                g_sicnCloseRequested = UI_SICNIsNotebookArea() && !g_sicnNotebookHelpAcknowledged ? 0 : 1;
            g_sicnPauseLatched = 1;
        }
        return;
    }
    g_sicnPauseLatched = 0;
    if (g_sicnCloseRequested) {
        UI_SICNClearAll();
        return;
    }
    g_sicnBob += g_sicnBobStep;
    if (g_sicnBob <= 0)
        g_sicnBobStep = 10;
    else if (g_sicnBob >= 95)
        g_sicnBobStep = -10;
    if (!GetQteSessionActive() || !(g_pauseActiveState & 0x20U))
        SubmitRenderCallback(UI_SICNDraw, nullptr);
}

void UI_SICNDraw(void * unused) {
    uint8_t state;
    int32_t drawn;
    int32_t index;
    int32_t count;
    if (GetQteSessionActive() == 1) {
        count = 1;
    } else if (((uint8_t)(UI_GetDefaultHelp(1))) == 49 || ((uint8_t)(UI_GetDefaultHelp(1))) == 97) {
        count = 7;
    } else {
        count = ShouldRun() ? 7 : 1;
    }
    state = g_uiState;
    drawn = 0;
    for (index = 0; index < count; ++index) {
        g_sicnColour = 0xff000000U;
        if (state & 1U) {
            int32_t slot;
            const uint32_t pulse = ((uint32_t)(g_sicnBob));
            if (index == 1)
                g_sicnColour |= pulse;
            else if (index == 2)
                g_sicnColour |= pulse << 16;
            else if (index == 4)
                g_sicnColour |= pulse << 8;
            else
                g_sicnColour |= (pulse << 16) | (pulse << 8) | pulse;
            slot = drawn + g_sicnActive + g_notificationClockSlot - 1;
            g_sicnSprites[index].halfScreenX = kSicnPositions[slot];
            AdjustScreenSpaceWithParams(&g_sicnSprites[index], g_sicnColour, 0);
            if (!index) {
                g_sicnPrimaryOverlay.halfScreenX = kSicnPositions[slot];
                AdjustDefaultScreenSpace(&g_sicnPrimaryOverlay);
            }
            ++drawn;
        }
        state >>= 1;
    }
}

#endif

void UI_ICNQCallback(TaskData *task) {
    IconNotificationWork *work;
    ScreenSpaceParams *sprite;
    g_notificationInput = AllocateClearedPADCEntry();
    work = &(g_iconNotificationWork);
    work->state = 0;
    work->phase = 0;
    work->timer = 0;
    work->step = 3;
    work->delay = 0;
    work->fadeCounter = 0;
    work->owners = 0;
    g_sicnActive = 0;
#if SHENMUE_IS_S1
    g_sicnClockSlot = 0;
#else
    g_notificationClockSlot = 0;
    g_sicnPauseLatched = 0;
    g_sicnItemPromptShown = 0;
#endif
    g_sicnTask = nullptr;
    g_sicnCloseRequested = 0;
    g_sicnSavedPauseState = 0;
    g_uiState = 0;
    g_sicnPausePolicy = SHENMUE_IS_S1 ? 1 : 0;
    sprite = &(work->presentation);
    sprite->pvrSurfaceIndex = SHENMUE_IS_S1 ? 264 : 18;
    sprite->flags14 = 0;
    sprite->halfScreenX = SHENMUE_IS_S1 ? 576.0f : 528.0f;
    sprite->halfScreenY = 424.0f;
    sprite->scaledWidth = 32;
    sprite->scaledHeight = 32;
#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
    sprite->positionScaleX = 1.1999999f;
    sprite->positionScaleY = 1.1999999f;
#else
    sprite->positionScaleX = 1.2f;
    sprite->positionScaleY = 1.2f;
#endif
    sprite->angle = 0;
    sprite->depthOrScale = 3.0f;
    sprite->alignmentType = 5;
    HLib_SetCurrentTaskMainCallback(UI_ICNQMainCallback);
}

void UI_ICNQMainCallback(TaskData *task) {
    int16_t alphaStep;
    const uint16_t pressed = PADC_GetInput(g_notificationInput)->pressedPriority;
    IconNotificationWork *work = &(g_iconNotificationWork);
#if SHENMUE_IS_DEMO
    if (g_sceneId == 80 && work->owners) {
        GameDateTime date;
        shenGetCurrentDateTime(&date);
        if (((int8_t)(date.hours)) >= 19) {
            work->owners = 0;
            work->state = 4;
            g_sicnCloseRequested = 1;
        }
    }
#endif
    alphaStep = ((int16_t)(work->repeat));
    switch (work->state) {
    case 1:
        work->phase = ((uint16_t)(work->phase + alphaStep));
        if (((int16_t)(work->phase)) >= 255) {
            work->phase = 255;
            work->state = 3;
        }
        break;
    case 2:
        if (!work->mode)
            g_notificationPreviousInput = shenUpdateInputsInto(g_notificationInput);
        work->fadeCounter = 1;
        work->state = 1;
        break;
    case 3: {
        uint8_t completed = 0;
        if (!work->mode) {
            const uint8_t code = UI_DecodeInputCode(pressed, 255);
            if (code != 13 && ((work->kind == 2 && code == work->selection) || (work->kind == 1 && code == kNotificationButtonCodes[work->selection]))) {
                shenExecuteAICACommand(0x900abU, 0, 0);
                completed = 1;
            }
            if (work->delay != 0x7fff) {
                work->delay = ((int16_t)(work->delay - 1));
                if (work->delay <= 0) {
                    work->delay = 0;
                    completed = 1;
                }
            }
        }
        if (completed)
            work->state = 4;
        break;
    }
    case 4:
        work->state = 5;
        work->phase = 0;
        break;
    case 5:
        work->phase = ((uint16_t)(work->phase - alphaStep));
        if (((int16_t)(work->phase)) <= 0) {
            work->phase = 0;
            if (!work->mode)
                shenUpdateInputsInto(g_notificationPreviousInput);
            work->fadeCounter = 0;
            work->state = 0;
        }
        break;
    }
    if (SHENMUE_IS_S1 || work->state == 3) {
        work->timer = ((uint16_t)(work->timer + work->step));
        if (((int16_t)(work->timer)) <= 0) {
#if SHENMUE_IS_S1
            work->timer = 0;
#endif
            work->step = 3;
        } else if (((int16_t)(work->timer)) >= (SHENMUE_IS_S1 ? 63 : 47)) {
#if SHENMUE_IS_S1
            work->timer = 63;
#endif
            work->step = ((uint16_t)(-3));
        }
    }
#if SHENMUE_IS_DEMO
    g_notificationClockSlot = shenGetCanUpdate() ? 1 : 0;
    if (g_sceneId == 80 && !g_sicnItemHelpAcknowledged) {
        if (!g_sicnItemPromptShown) {
            if (((int8_t)(GetTrialInventoryItemCount(34)))) {
                if (((uint8_t)(UI_SICNQuery(2)))) {
                    const int32_t policy = UI_SICNQuery(1);
                    UI_SICNSetState(UI_SICNQuery(0) | 0x10U, ((int8_t)(policy)));
                } else if (!(g_pauseActiveState & 0x20U)) {
                    UI_SICNEnqueue(UI_SICNQuery(0) | 0x10U, 0);
                }
                if (((uint8_t)(UI_SICNQuery(0))) & 0x10U)
                    g_sicnItemPromptShown = 1;
            }
        } else if (!((uint8_t)(UI_GetInputMode()))) {
            g_sicnItemHelpAcknowledged = 1;
            if (g_sicnNotebookHelpAcknowledged) {
                UI_SICNClearAll();
            } else {
                const int32_t policy = UI_SICNQuery(1);
                UI_SICNSetState(UI_SICNQuery(0) & 0xffefU, ((int8_t)(policy)));
            }
        }
    }
    if (work->fadeCounter)
        SubmitRenderCallback(UI_ICNQDraw, nullptr);
#else
    g_sicnClockSlot = shenGetCanUpdate() ? 1 : 0;
    if (UI_ICNQHasNotificationSlot())
        UI_ICNQDraw(nullptr);
#endif
}

void UI_ICNQDraw(void *context) {
#if SHENMUE_IS_S1
    ScreenSpaceParams *sprite;
#endif
    const IconNotificationWork *work = &(g_iconNotificationWork);
#if SHENMUE_IS_S1
    const uint32_t pulse = ((uint32_t)(work->timer));
#else
    const uint32_t pulse = ((uint32_t)(((int16_t)(work->timer))));
#endif
    uint32_t colour = 0xff000000U;
    if (work->kind == 1) {
        switch (work->selection) {
        case 0:
            colour |= pulse << 16;
            break;
        case 1:
            colour |= SHENMUE_IS_S1 ? pulse : (pulse << 8) + pulse;
            break;
        case 2:
            colour |= (pulse << 16) + (pulse << 8);
            break;
        case 3:
            colour |= pulse << 8;
            break;
        }
    } else {
        colour |= (pulse << 16) + (pulse << 8) + pulse + (SHENMUE_IS_S1 ? 0x999999U : 0U);
    }
#if SHENMUE_IS_S1
    sprite = &(g_iconNotificationWork.presentation);
    sprite->halfScreenX = g_sicnClockSlot ? 528.0f : 576.0f;
    DrawIconSprite(&(*sprite), (((uint32_t)(((int16_t)(work->phase)))) << 24) | (colour & 0x00ffffffU));
#else
    {
int32_t slot = ((int8_t)(g_sicnActive)) + ((int8_t)(g_notificationClockSlot));
    if ((g_uiState & 0x10U) && (g_uiState & 1U))
        ++slot;
    {
OriginalStrip strip;
    strip.flags = 0;
    strip.corner0 = 0x00ffffffU | (((uint32_t)(((int16_t)(work->phase)))) << 24);
    strip.vertexCount = colour;
    strip.normalizedY1 = strip.normalizedX2 = strip.normalizedY3 = 0.0f;
    strip.normalizedY2 = strip.normalizedX3 = 1.0f;
    {
const ScreenSpaceParams *sprite = &(work->presentation);
    UILayout_BuildQuad(&strip, sprite->alignmentType, ((int32_t)(kSicnPositions[((uint8_t)(slot))])), ((int32_t)(sprite->halfScreenY)), sprite->scaledWidth,
        sprite->scaledHeight, sprite->positionScaleX, sprite->positionScaleY, sprite->angle);
    {
const IconSpriteFrame *frame = &(kIconSpriteFrames[sprite->pvrSurfaceIndex]);
    strip.normalizedY1 = frame->u0;
    strip.normalizedX2 = frame->v0;
    strip.normalizedY2 = frame->u1;
    strip.normalizedX3 = frame->v1;
    strip.flags |= sprite->flags14 | 0x400U;
    {
const uint16_t texture = ((uint16_t)(frame->bank > 14 ? 0 : g_commonIconTextures[frame->bank]));
    SetRenderFlags_UnmapAndDraw_0(&strip, texture, sprite->depthOrScale);
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const uint16_t kNotificationButtonCodes[4] = {8, 9, 10, 11};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kSicnPositions[7] = {576.0f, 528.0f, 480.0f, 432.0f, 384.0f, 336.0f, 288.0f};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int32_t kSicnSpriteIds[7] = {32, 19, 18, 37, 24, 32, 32};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int16_t kSicnWidths[7] = {64, 32, 32, 32, 32, 64, 64};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int16_t kSicnHeights[7] = {64, 32, 32, 32, 32, 64, 64};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kSicnScales[7] = {1.0f, 1.2f, 1.2f, 1.2f, 1.2f, 1.0f, 1.0f};
const float kSicnScalesY[7] = {1.0f, 1.2f, 1.2f, 1.2f, 1.2f, 1.0f, 1.0f};
#endif
