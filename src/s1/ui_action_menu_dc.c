#include "shenmue_dc.h"
#include "s1/ui_inventory_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

uint8_t UI_DecodeInputCode(uint16_t input, uint8_t allowedDirections) {
    const uint8_t direction = kIconDirectionInputCodes[input >> 12];
    int32_t scan = 0;
    while (scan < 12) {
        if ((allowedDirections & 1U) && direction == scan)
            return direction;
        ++scan;
        allowedDirections >>= 1;
    }
    if (input & 0x200U)
        return 9;
    if (input & 0x400U)
        return 8;
    if (input & 2U)
        return 11;
    if (input & 4U)
        return 10;
    return 13;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/render_callbacks_dc.h"

IconMenuPosition g_actionMenuPosition = SHEN_ZERO;
ScreenSpaceParams g_actionMenuSprites[2] = SHEN_ZERO;

static constexpr int16_t kActionMenuSprites[2] = {13, 12};
static constexpr float kActionMenuOffsets[2] = {-36.0f, 36.0f};
static constexpr float kActionMenuDepths[2] = {1.0f, 2.0f};
static constexpr float kActionMenuSelectionDepths[2] = {3.0f, 2.0f};

void UI_ICSpMainCallback(TaskData *);

void UI_ICSpInitializeSprites() {
    int32_t index;
    g_actionMenuPosition.x = -176.0f;
    g_actionMenuPosition.y = 91.0f;
    g_actionMenuPosition.speed = 1.0f;
    g_actionMenuPosition.retained0c = 0.0f;
    g_actionMenuPosition.retained16 = 4;
    g_actionMenuPosition.depth = 7.0f;
    for (index = 0; index < 2; ++index) {
        ScreenSpaceParams *sprite = &(g_actionMenuSprites[index]);
        sprite->pvrSurfaceIndex = kActionMenuSprites[index];
        sprite->flags14 = 0;
        sprite->halfScreenX = g_actionMenuPosition.x + kActionMenuOffsets[index];
        sprite->halfScreenY = g_actionMenuPosition.y;
        sprite->scaledWidth = 64;
        sprite->scaledHeight = 32;
        sprite->positionScaleX = 1.0f;
        sprite->positionScaleY = 1.0f;
        sprite->angle = 0;
        sprite->depthOrScale = kActionMenuDepths[index] + 1.0f;
        sprite->alignmentType = 5;
    }
}

void UI_ICSpCallback(TaskData *taskData) {
    g_actionMenuWork.state = 0;
    g_actionMenuWork.selection = -1;
    g_actionMenuWork.mode = 0x7fff;
    UI_ICSpInitializeSprites();
    HLib_SetCurrentTaskMainCallback(UI_ICSpMainCallback);
}

void UI_ICSpReadInput() {
    const uint8_t code = UI_DecodeInputCode(g_iconInputCache[1], 0x44);
    if (code == 6 || code == 2) {
        uint16_t selected;
        shenExecuteAICACommand(code == 6 ? 0x500abU : 0x400abU, 0, 0);
        selected = code == 6 ? 0 : 1;
        g_actionMenuPosition.retained16 = selected;
        g_actionMenuSprites[selected].depthOrScale = kActionMenuSelectionDepths[selected] + 1.0f;
        g_actionMenuWork.state = 4;
        g_actionMenuWork.selection = code == 6 ? 1 : 0;
    } else if (g_actionMenuWork.mode != 0x7fff) {
        g_actionMenuWork.mode = ((uint16_t)(g_actionMenuWork.mode - 1));
        if (((int16_t)(g_actionMenuWork.mode)) <= 0) {
            g_actionMenuWork.mode = 0x7fff;
            g_actionMenuWork.state = 4;
            g_actionMenuWork.selection = -1;
        }
    }
}

void UI_ICSpDraw(void *unused) {
    int32_t index;
    for (index = 0; index < 2; ++index) {
        ScreenSpaceParams *sprite = &(g_actionMenuSprites[index]);
        sprite->halfScreenX = g_actionMenuPosition.x + kActionMenuOffsets[index];
        sprite->halfScreenY = g_actionMenuPosition.y;
        if (g_actionMenuPosition.retained16 == index) {
            sprite->positionScaleX += 0.25f;
            sprite->positionScaleY += 0.25f;
            if (sprite->positionScaleX >= 2.0f) {
                sprite->positionScaleX = 1.0f;
                sprite->positionScaleY = 1.0f;
                g_actionMenuPosition.retained16 = 4;
                sprite->depthOrScale = kActionMenuDepths[index] + 1.0f;
            }
        }
        AdjustDefaultScreenSpace(&(*sprite));
    }
}

void UI_ICSpMainCallback(TaskData *taskData) {
    switch (g_actionMenuWork.state) {
    case 0:
        break;
    case 1:
        if (!(g_pauseActiveState & 2U) && UI_IconSlideIn(&g_actionMenuPosition, 90.0f))
            g_actionMenuWork.state = 3;
        else
            UI_SetDefaultHelp(40, 0);
        break;
    case 2:
        shenExecuteAICACommand(0x400abU, 0, 0);
        g_actionMenuWork.state = 1;
        g_iconOverlayMode = 8;
        UI_ICONSetModalFlag(8, 1);
        UI_ICONCaptureInput(3);
        g_actionMenuWork.previousHelpToken = ((int8_t)(UI_GetDefaultHelp(1)));
        g_actionMenuWork.previousHelpButton = ((uint8_t)(UI_GetDefaultHelp(0)));
        break;
    case 3:
        UI_ICSpReadInput();
        break;
    case 4:
        if (g_actionMenuPosition.retained16 == 4) {
            shenExecuteAICACommand(0x400abU, 0, 0);
            g_actionMenuWork.state = 5;
        }
        break;
    case 5:
        if (UI_IconSlideOut(&g_actionMenuPosition, -176.0f)) {
            g_actionMenuWork.state = 0;
            g_iconOverlayMode = 0;
            UI_ICONSetModalFlag(8, 0);
            UI_ICONRestoreInput();
            UI_SetDefaultHelp(g_actionMenuWork.previousHelpToken, g_actionMenuWork.previousHelpButton);
        }
        break;
    }
    if (UI_ICONGetModalFlag(8))
        SubmitRenderCallback(UI_ICSpDraw, nullptr);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/initialization_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/texture_loader_dc.h"

static constexpr float selectorX[4] = {0.0f, -62.0f, 0.0f, 62.0f};
static constexpr float selectorY[4] = {-36.0f, 0.0f, 36.0f, 0.0f};
static constexpr float selectorIconDepth[4] = {1.0f, 2.0f, 1.0f, 3.0f};
static constexpr float selectorLabelDepth[4] = {4.0f, 4.0f, 5.0f, 5.0f};
static constexpr uint8_t selectorChoices[9] = {0, 4, 3, 4, 2, 4, 1, 4, 4};
static SHEN_CONSTEXPR const char *binaryLabels[2] = {"YES", "NO"};

static int16_t SelectorChoice(uint32_t index) {
    const HelpSelectorWork *work = &(g_helpSelectorWork);
    int16_t choices[4];
    choices[0] = work->first;
    choices[1] = work->second;
    choices[2] = work->fourth;
    choices[3] = work->third;
    return choices[index];
}

static void BuildSelectorLabels() {
    uint32_t index;
    for (index = 0; index < 4; ++index) {
        const char *text;
        const MapControlData *map;
        ScreenSpaceParams *label = &(g_quickChoiceLabels[index]);
        const int16_t choice = SelectorChoice(index);
        if (choice == -1) {
            label->pvrSurfaceIndex = -1;
            continue;
        }
        text = g_helpSelectorWork.mode < 3 ? kHelpSelectorTexts[((uint16_t)(choice))][1] : binaryLabels[((uint16_t)(choice))];
        if (!text)
            text = "ERROR";
        map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        label->pvrSurfaceIndex = ((int16_t)(WIND_CreateCenteredTextSurface(map->windTask, text, 256, 0xffff, -4096, 0)));
        label->scaledWidth = 256;
        if (label->pvrSurfaceIndex == -1)
            shenExecuteAICACommand(0x20aab, 0, 0);
    }
}

static void HighlightSelectorChoice(uint8_t index) {
    g_quickChoicePosition.retained16 = index;
    g_helpSelectorWork.selected = SelectorChoice(index);
    g_quickChoiceBackgrounds[index].depthOrScale = 6.0f;
    g_quickChoiceLabels[index].depthOrScale = 7.0f;
}

static void ReadSelectorInput() {
    HelpSelectorWork *work = &(g_helpSelectorWork);
    uint8_t code = UI_DecodeInputCode(((uint16_t)(UI_GetCachedInput(1))) & 0xff3fU, 0x55);
    if (code == 0 || code == 2 || code == 4 || code == 6) {
        const uint8_t index = selectorChoices[code];
        if (SelectorChoice(index) == -1) {
            code = 13;
        } else {
            shenExecuteAICACommand(0x500ab, 0, 0);
            work->state = 4;
            HighlightSelectorChoice(index);
        }
    } else if (code == 9 && (work->mode == 2 || work->mode == 5)) {
        shenExecuteAICACommand(0x100ab, 0, 0);
        work->state = 4;
        work->selected = -1;
    }
    if (code == 13) {
        work->elapsed = ((uint16_t)(work->elapsed + 1U));
        if (work->frames <= work->elapsed) {
            work->state = 4;
            if (work->initialSelection == -1) {
                shenExecuteAICACommand(0x100ab, 0, 0);
                work->selected = -1;
            } else {
                uint8_t index;
                shenExecuteAICACommand(0x500ab, 0, 0);
                for (index = 0; index < 4; ++index) {
                    if (SelectorChoice(index) == work->initialSelection) {
                        HighlightSelectorChoice(index);
                        return;
                    }
                }
            }
        }
    }
}

static void DrawSelector(void *unused) {
    HelpSelectorWork *work;
    uint32_t index;
    float spacing[4];
    if (!g_framePresentationPermission)
        return;
    work = &(g_helpSelectorWork);
    spacing[0] = 0.0f;
    spacing[1] = -work->spacing;
    spacing[2] = 0.0f;
    spacing[3] = work->spacing;
    for (index = 0; index < 4; ++index) {
        ScreenSpaceParams *background = &(g_quickChoiceBackgrounds[index]);
        ScreenSpaceParams *label = &(g_quickChoiceLabels[index]);
        background->halfScreenX = label->halfScreenX = (g_quickChoicePosition.x + selectorX[index]) + spacing[index];
        background->halfScreenY = label->halfScreenY = g_quickChoicePosition.y + selectorY[index];
        background->scaledWidth = work->widths[index];
        if (label->pvrSurfaceIndex != -1)
            AdjustScreenSpaceWithParams_0(&(*label), 0);
        if (SelectorChoice(index) != -1)
            AdjustDefaultScreenSpace(&(*background));
    }
}

static void UpdateSelector(TaskData *taskData) {
    HelpSelectorWork *work = &(g_helpSelectorWork);
    switch (work->state) {
    case 0:
        if (work->requested) {
            shenExecuteAICACommand(0x400ab, 0, 0);
            work->state = 1;
            UI_ICONCaptureInput(4);
            BuildSelectorLabels();
            UI_ICONSetSubmenuMode(10);
            UI_ICONSetModalFlag(10, 1);
            work->selected = -1;
            work->previousHelpToken = ((int8_t)(UI_GetDefaultHelp(1)));
            work->previousHelpButton = ((uint8_t)(UI_GetDefaultHelp(0)));
            work->savedPauseState = g_pauseActiveState;
            if (g_pauseActiveState & 0x20)
                PAUS_ClearFreeState();
            g_quickChoicePosition.x = work->leftTarget;
            UI_SetDefaultHelp(36, 0);
        }
        break;

        break;
    case 3:
        if (((uint8_t)(UI_ICONHasSubmenuMode(10))))
            ReadSelectorInput();
        break;
    case 4:
        if (g_quickChoicePosition.retained16 == 4) {
            shenExecuteAICACommand(0x400ab, 0, 0);
            work->state = 5;
        }
        break;

        break;
    }
    if (!UI_ICONGetModalFlag(10))
        return;
    if (g_quickChoicePosition.retained16 != 4) {
        const int16_t index = ((int16_t)(g_quickChoicePosition.retained16));
        ScreenSpaceParams *label = &(g_quickChoiceLabels[index]);
        ScreenSpaceParams *background = &(g_quickChoiceBackgrounds[index]);
        label->positionScaleX += 0.25f;
        label->positionScaleY += 0.25f;
        background->positionScaleX += 0.25f;
        background->positionScaleY += 0.25f;
        if (label->positionScaleX >= 2.0f) {
            label->positionScaleX = label->positionScaleY = 1.0f;
            background->positionScaleX = background->positionScaleY = 1.0f;
            label->depthOrScale = selectorLabelDepth[index] + 1.0f;
            background->depthOrScale = selectorIconDepth[index] + 1.0f;
            g_quickChoicePosition.retained16 = 4;
        }
    }
    SubmitRenderCallback(DrawSelector, nullptr);
}

void UI_ICSpCallback(TaskData *taskData) {
    uint32_t index;
    HelpSelectorWork *work = &(g_helpSelectorWork);
    work->state = 0;
    work->selected = -1;
    work->requested = 0;
    work->frames = 600;
    work->elapsed = 0;
    g_quickChoicePosition.x = -176.0f;
    work->rightTarget = 144.0f;
    work->leftTarget = -176.0f;
    g_quickChoicePosition.retained0c = 0.0f;
    work->spacing = 0.0f;
    work->initialSelection = -1;
    g_quickChoicePosition.y = 91.0f;
    g_quickChoicePosition.speed = 1.0f;
    g_quickChoicePosition.retained16 = 4;
    g_quickChoicePosition.depth = 1.0f;
    for (index = 0; index < 4; ++index) {
        ScreenSpaceParams *background = &(g_quickChoiceBackgrounds[index]);
        ScreenSpaceParams *label = &(g_quickChoiceLabels[index]);
        background->pvrSurfaceIndex = 262;
        label->pvrSurfaceIndex = -1;
        background->flags14 = label->flags14 = 0;
        background->halfScreenX = label->halfScreenX = g_quickChoicePosition.x + selectorX[index];
        background->halfScreenY = label->halfScreenY = g_quickChoicePosition.y + selectorY[index];
        background->scaledWidth = label->scaledWidth = 128;
        background->scaledHeight = 64;
        label->scaledHeight = 32;
        background->positionScaleX = background->positionScaleY = label->positionScaleX = label->positionScaleY = 1.0f;
        background->angle = label->angle = 0;
        background->depthOrScale = selectorIconDepth[index] + 1.0f;
        label->depthOrScale = selectorLabelDepth[index] + 1.0f;
        background->alignmentType = label->alignmentType = 5;
        work->widths[index] = 128;
    }
    HLib_SetCurrentTaskMainCallback(UpdateSelector);
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const uint8_t kIconDirectionInputCodes[16] = {13, 0, 4, 13, 6, 7, 5, 13, 2, 1, 3, 13, 13, 13, 13, 13};
#endif
