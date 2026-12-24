#include "shenmue_dc.h"
#include "s1/ui_quick_choice_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/ui_cash_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/texture_loader_dc.h"

ScreenSpaceParams g_quickChoiceBackgrounds[4] = {0};
ScreenSpaceParams g_quickChoiceLabels[4] = {0};
IconMenuPosition g_quickChoicePosition = SHEN_ZERO;

void UI_ICQuInitializeSprites() {
    int32_t index;
    IconMenuPosition *position = &(g_quickChoicePosition);
    position->x = -176.0f;
    position->y = 91.0f;
    position->speed = 1.0f;
    position->retained0c = 0.0f;
    position->retained16 = 4;
    position->depth = 1.0f;
    for (index = 0; index < 4; ++index) {
        ScreenSpaceParams *label;
        ScreenSpaceParams *background = &(g_quickChoiceBackgrounds[index]);
        background->pvrSurfaceIndex = 16;
        background->flags14 = 0;
        background->halfScreenX = position->x + kQuickChoiceRowX[index];
        background->halfScreenY = position->y + kQuickChoiceRowY[index];
        background->scaledWidth = 128;
        background->scaledHeight = 64;
        background->positionScaleX = 1.0f;
        background->positionScaleY = 1.0f;
        background->angle = 0;
        background->depthOrScale = kQuickChoiceBackgroundDepths[index] + 1.0f;
        background->alignmentType = 5;
        label = &(g_quickChoiceLabels[index]);
        label->pvrSurfaceIndex = -1;
        label->flags14 = 0;
        label->halfScreenX = position->x + kQuickChoiceRowX[index];
        label->halfScreenY = position->y + kQuickChoiceRowY[index];
        label->scaledWidth = 128;
        label->scaledHeight = 32;
        label->positionScaleX = 1.0f;
        label->positionScaleY = 1.0f;
        label->angle = 0;
        label->depthOrScale = kQuickChoiceLabelDepths[index] + 1.0f;
        label->alignmentType = 5;
    }
}

void UI_ICQuLoadLabel(int8_t index) {
    const HelpSelectorWork *work = &(g_helpSelectorWork);
    int16_t choices[4] = {0};
    choices[0] = work->first;
    choices[1] = work->second;
    choices[2] = work->fourth;
    choices[3] = work->third;
    {
ScreenSpaceParams *label = &(g_quickChoiceLabels[index]);
    const int32_t width = work->page ? 256 : 128;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    label->pvrSurfaceIndex = ((int16_t)(WIND_CreateCenteredTextSurface(control->windTask, kQuickChoiceTexts[((uint16_t)(choices[index]))][work->page ? 1 : 0],
        width, 0xffff, ((int16_t)(((uint16_t)(0xf000)))), work->page ? 0 : 1)));
    label->scaledWidth = ((int16_t)(width));

}
}

void UI_ICQuBuildLabels() {
    int8_t index;
    const HelpSelectorWork *work = &(g_helpSelectorWork);
    int16_t choices[4] = {0};
    choices[0] = work->first;
    choices[1] = work->second;
    choices[2] = work->fourth;
    choices[3] = work->third;
    for (index = 0; index < 4; ++index) {
        ScreenSpaceParams *label = &(g_quickChoiceLabels[index]);
        if (choices[index] == -1) {
            label->pvrSurfaceIndex = -1;
            label->scaledWidth = 0;
            label->scaledHeight = 0;
        } else {
            UI_ICQuLoadLabel(index);
            label->scaledHeight = 32;
        }
    }
}

void UI_ICQuFreeLabels() {
    int32_t index;
    const HelpSelectorWork *work = &(g_helpSelectorWork);
    int16_t choices[4] = {0};
    choices[0] = work->first;
    choices[1] = work->second;
    choices[2] = work->fourth;
    choices[3] = work->third;
    for (index = 0; index < 4; ++index) {
        ScreenSpaceParams *label = &(g_quickChoiceLabels[index]);
        if (choices[index] != -1 && label->pvrSurfaceIndex != -1) {
            ReleaseSpriteTexture(label->pvrSurfaceIndex);
            label->pvrSurfaceIndex = -1;
        }
    }
}

void UI_ICQuUpdateLabelTransition() {
    int8_t index;
    HelpSelectorWork *work = &(g_helpSelectorWork);
    const uint8_t phase = work->labelTransition;
    int16_t choices[4] = {0};
    choices[0] = work->first;
    choices[1] = work->second;
    choices[2] = work->fourth;
    choices[3] = work->third;
    for (index = 0; index < 4; ++index) {
        ScreenSpaceParams *label;
        if (choices[index] == -1)
            continue;
        label = &(g_quickChoiceLabels[index]);
        if (phase == 1) {
            label->scaledHeight = ((int16_t)(label->scaledHeight - 10));
            if (label->scaledHeight < 1) {
                work->labelTransition = 2;
                label->scaledHeight = 0;
                if (label->pvrSurfaceIndex != -1) {
                    ReleaseSpriteTexture(label->pvrSurfaceIndex);
                    label->pvrSurfaceIndex = -1;
                }
                UI_ICQuLoadLabel(index);
            }
        } else if (phase == 2) {
            label->scaledHeight = ((int16_t)(label->scaledHeight + 10));
            if (label->scaledHeight >= 32) {
                label->scaledHeight = 32;
                work->labelTransition = 0;
            }
        }
    }
}

void UI_ICQuReadInput() {
    HelpSelectorWork *work = &(g_helpSelectorWork);
    const uint16_t input = g_iconInputCache[1];
    uint8_t code = UI_DecodeInputCode(input, 0x55);
    if (code == 0 || code == 2 || code == 4 || code == 6) {
        const uint8_t row = kCashDirectionSelections[code];
        int16_t choices[4] = {0};
    choices[0] = work->first;
    choices[1] = work->second;
    choices[2] = work->fourth;
    choices[3] = work->third;
        if (choices[row] == -1) {
            code = 13;
        } else {
            shenExecuteAICACommand(0x500abU, 0, 0);
            work->state = 4;
            g_quickChoicePosition.retained16 = row;
            work->selected = choices[row];
            g_quickChoiceBackgrounds[row].depthOrScale = 5.0f;
            g_quickChoiceLabels[row].depthOrScale = 6.0f;
        }
    }
    if ((input & 0xc0U) && !work->labelTransition) {
        work->labelTransition = 1;
        work->page = (work->page + 1) & 1U;
    }
    if (code == 13 && work->frames != 0x7fff) {
        ++work->elapsed;
        if (((int16_t)(work->elapsed)) >= ((int16_t)(work->frames))) {
            shenExecuteAICACommand(0x500abU, 0, 0);
            work->state = 4;
            work->selected = -1;
        }
    }
}

void UI_ICQuDraw(void * unused) {
    int8_t index;
    for (index = 0; index < 4; ++index) {
        g_quickChoiceLabels[index].halfScreenX = g_quickChoicePosition.x + kQuickChoiceRowX[index];
        g_quickChoiceLabels[index].halfScreenY = g_quickChoicePosition.y + kQuickChoiceRowY[index];
        g_quickChoiceBackgrounds[index].halfScreenX = g_quickChoicePosition.x + kQuickChoiceRowX[index];
        g_quickChoiceBackgrounds[index].halfScreenY = g_quickChoicePosition.y + kQuickChoiceRowY[index];
        if (g_quickChoicePosition.retained16 == index) {
            g_quickChoiceLabels[index].positionScaleX += 0.25f;
            g_quickChoiceLabels[index].positionScaleY += 0.25f;
            g_quickChoiceBackgrounds[index].positionScaleX += 0.25f;
            g_quickChoiceBackgrounds[index].positionScaleY += 0.25f;
            if (!(2.0f > g_quickChoiceLabels[index].positionScaleX)) {
                g_quickChoiceLabels[index].positionScaleX = 1.0f;
                g_quickChoiceLabels[index].positionScaleY = 1.0f;
                g_quickChoiceBackgrounds[index].positionScaleX = 1.0f;
                g_quickChoiceBackgrounds[index].positionScaleY = 1.0f;
                g_quickChoiceLabels[index].depthOrScale = kQuickChoiceLabelDepths[index] + 1.0f;
                g_quickChoiceBackgrounds[index].depthOrScale = kQuickChoiceBackgroundDepths[index] + 1.0f;
                g_quickChoicePosition.retained16 = 4;
            }
        }
        if (g_quickChoiceBackgrounds[index].scaledWidth && ((uint16_t)((&g_helpSelectorWork.first)[index])) != 0xffffU) {
            AdjustScreenSpaceWithParams_0(&g_quickChoiceLabels[index], 0);
            AdjustDefaultScreenSpace(&g_quickChoiceBackgrounds[index]);
        }
    }
}

void UI_ICQuCallback(TaskData * unused) {
    HelpSelectorWork *work = &(g_helpSelectorWork);
    work->state = 0;
    work->selected = -1;
    work->requested = 0;
    work->frames = 0x7fff;
    work->elapsed = 0;
    work->page = 0;
    work->labelTransition = 0;
    UI_ICQuInitializeSprites();
    HLib_SetCurrentTaskMainCallback(UI_ICQuMainCallback);
}

void UI_ICQuMainCallback(TaskData * unused) {
    HelpSelectorWork *work = &(g_helpSelectorWork);
    switch (work->state) {
    case 0:
        if (work->requested) {
            shenExecuteAICACommand(0x400abU, 0, 0);
            UI_ICONCaptureInput(4);
            work->state = 1;
            UI_ICQuBuildLabels();
            UI_ICONSetSubmenuMode(10);
            UI_ICONSetModalFlag(10, 1);
            work->selected = -1;
            work->previousHelpToken = ((int8_t)(UI_GetDefaultHelp(1)));
            work->previousHelpButton = ((uint8_t)(UI_GetDefaultHelp(0)));
            g_quickChoicePosition.x = -176.0f;
        }
        break;
    case 1:
        if (!(g_pauseActiveState & 2U) && UI_IconSlideIn(&g_quickChoicePosition, 144.0f))
            work->state = 3;
        else
            UI_SetDefaultHelp(38, 0);
        break;
    case 3:
        if (UI_ICONHasSubmenuMode(10))
            UI_ICQuReadInput();
        break;
    case 4:
        if (g_quickChoicePosition.retained16 == 4) {
            shenExecuteAICACommand(0x400abU, 0, 0);
            work->state = 5;
        }
        break;
    case 5:
        if (UI_IconSlideOut(&g_quickChoicePosition, -176.0f)) {
            UI_ICONRestoreInput();
            work->state = 0;
            UI_ICONSetSubmenuMode(0);
            UI_ICONSetModalFlag(10, 0);
            UI_ICQuFreeLabels();
            work->requested = 0;
            UI_SetDefaultHelp(work->previousHelpToken, work->previousHelpButton);
        }
        break;
    }
    if (work->labelTransition)
        UI_ICQuUpdateLabelTransition();
    if (UI_ICONGetModalFlag(10))
        SubmitRenderCallback(UI_ICQuDraw, nullptr);
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kQuickChoiceRowX[4] = {0.0f, -61.0f, 0.0f, 62.0f};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kQuickChoiceRowY[4] = {-35.0f, 0.0f, 36.0f, 0.0f};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kQuickChoiceBackgroundDepths[4] = {1.0f, 2.0f, 1.0f, 3.0f};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kQuickChoiceLabelDepths[4] = {4.0f, 4.0f, 5.0f, 5.0f};
#endif
