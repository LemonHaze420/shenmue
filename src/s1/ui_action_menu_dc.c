#include "shenmue_dc.h"
#include "s1/ui_inventory_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

uint8_t UI_DecodeInputCode(uint16_t input, uint8_t allowedDirections) {
#if defined(SHENMUE_S1_SHC)
    uint8_t code = kIconDirectionInputCodes[input >> 12];
    int8_t scan;
    for (scan = 0; scan < 12; ++scan) {
        if ((allowedDirections & 1) && code == scan)
            break;
        allowedDirections >>= 1;
    }
    if (scan >= 12) {
        code = 13;
        if (input & 0x200)
            code = 9;
        else if (input & 0x400)
            code = 8;
        else if (input & 2)
            code = 11;
        else if (input & 4)
            code = 10;
    }
    return code;
#else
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
#endif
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
        sondExecuteAICACommand(code == 6 ? 0x500abU : 0x400abU, 0, 0);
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
        sondExecuteAICACommand(0x400abU, 0, 0);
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
            sondExecuteAICACommand(0x400abU, 0, 0);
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
#include <string.h>

#if ICSP_FIXED_WIDTH
static constexpr float selectorX[4] = {0.0f, -61.0f, 0.0f, 62.0f};
static constexpr float selectorY[4] = {-35.0f, 0.0f, 36.0f, 0.0f};
#else
static constexpr float selectorX[4] = {0.0f, -62.0f, 0.0f, 62.0f};
static constexpr float selectorY[4] = {-36.0f, 0.0f, 36.0f, 0.0f};
#endif
static constexpr float selectorIconDepth[4] = {1.0f, 2.0f, 1.0f, 3.0f};
static constexpr float selectorLabelDepth[4] = {4.0f, 4.0f, 5.0f, 5.0f};
static constexpr uint8_t selectorChoices[9] = {0, 4, 3, 4, 2, 4, 1, 4, 4};
static SHEN_CONSTEXPR const char *binaryLabels[2] = {"YES", "NO"};

#if defined(SHENMUE_S1_SHC)
#define SelectorChoice(index) (g_helpSelectorChoices[(index)])
#else
static int16_t SelectorChoice(uint32_t index) {
    const HelpSelectorWork *work = &(g_helpSelectorWork);
    int16_t choices[4];
    choices[0] = work->first;
    choices[1] = work->second;
    choices[2] = work->fourth;
    choices[3] = work->third;
    return choices[index];
}
#endif

#if defined(SHENMUE_S1_SHC)
static void BuildSelectorLabel(int8_t index);

static void BuildSelectorLabels() {
    int8_t index;
    for (index = 0; index < 4; ++index) {
        if ((uint16_t)SelectorChoice(index) == 0xffffU)
            g_quickChoiceLabels[index].pvrSurfaceIndex = -1;
        else
            BuildSelectorLabel(index);
    }
}

static void BuildSelectorLabel(int8_t index) {
    const char *text;
    const MapControlData *map;
    ScreenSpaceParams *label = &g_quickChoiceLabels[index];
    uint16_t choice = (uint16_t)SelectorChoice(index);
    int16_t width = 256;
    int32_t encoding = 0;
    text = g_helpSelectorMode < 3 ? kHelpSelectorTexts[choice][1] : binaryLabels[choice];
#if ICSP_FIXED_WIDTH
    if (g_helpSelectorPage == 0 && g_helpSelectorMode < 3 && kHelpSelectorTexts[choice][0] && strlen(kHelpSelectorTexts[choice][0]) / 2 < 5) {
        text = kHelpSelectorTexts[choice][0];
        width = 128;
        encoding = 1;
    }
#endif
    if (!text)
        text = "ERROR";
    map = (const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask);
    label->pvrSurfaceIndex = (int16_t)WIND_CreateCenteredTextSurface(map->windTask, text, width, 0xffff, 0xf000, encoding);
    label->scaledWidth = width;
    if (label->pvrSurfaceIndex == -1)
        sondExecuteAICACommand(0x20aab, 0, 0);
}
#else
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
        text = g_helpSelectorMode < 3 ? kHelpSelectorTexts[((uint16_t)(choice))][1] : binaryLabels[((uint16_t)(choice))];
        if (!text)
            text = "ERROR";
        map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        label->pvrSurfaceIndex = ((int16_t)(WIND_CreateCenteredTextSurface(map->windTask, text, 256, 0xffff, -4096, 0)));
        label->scaledWidth = 256;
        if (label->pvrSurfaceIndex == -1)
            sondExecuteAICACommand(0x20aab, 0, 0);
    }
}
#endif

static void HighlightSelectorChoice(uint8_t index) {
    g_quickChoicePosition.retained16 = index;
    g_helpSelectorSelected = SelectorChoice(index);
    g_quickChoiceBackgrounds[index].depthOrScale = 6.0f;
    g_quickChoiceLabels[index].depthOrScale = 7.0f;
}

static void ReadSelectorInput() {
    const uint16_t input = (uint16_t)UI_GetCachedInput(1);
    uint8_t code = UI_DecodeInputCode(input & 0xff3fU, 0x55);
    if (code == 0 || code == 2 || code == 4 || code == 6) {
        const uint8_t index = selectorChoices[code];
        if (SelectorChoice(index) == -1) {
            code = 13;
        } else {
            sondExecuteAICACommand(0x500ab, 0, 0);
            g_helpSelectorState = 4;
            HighlightSelectorChoice(index);
        }
    } else if (code == 9 && (g_helpSelectorMode == 2 || g_helpSelectorMode == 5)) {
        sondExecuteAICACommand(0x100ab, 0, 0);
        g_helpSelectorState = 4;
        g_helpSelectorSelected = -1;
    }
#if ICSP_FIXED_WIDTH
    if ((input & 0xc0) && !g_helpSelectorLabelTransition) {
        g_helpSelectorLabelTransition = 1;
        g_helpSelectorPage = (g_helpSelectorPage + 1) & 1;
    }
#endif
    if (code == 13) {
        g_helpSelectorElapsed = ((uint16_t)(g_helpSelectorElapsed + 1U));
        if (g_helpSelectorFrames <= g_helpSelectorElapsed) {
            g_helpSelectorState = 4;
            if ((uint16_t)g_helpSelectorInitialSelection == 0xffffU) {
                sondExecuteAICACommand(0x100ab, 0, 0);
                g_helpSelectorSelected = -1;
            } else {
                uint8_t index;
                sondExecuteAICACommand(0x500ab, 0, 0);
                for (index = 0; index < 4; ++index) {
                    if (SelectorChoice(index) == g_helpSelectorInitialSelection) {
                        HighlightSelectorChoice(index);
                        return;
                    }
                }
            }
        }
    }
}

static void DrawSelector(void *unused) {
    register uint32_t index;
#if !ICSP_FIXED_WIDTH
    float spacing[4];
#endif
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
#if !ICSP_FIXED_WIDTH
    spacing[0] = 0.0f;
    spacing[1] = -g_helpSelectorSpacing;
    spacing[2] = 0.0f;
    spacing[3] = g_helpSelectorSpacing;
#endif
    for (index = 0; index < 4; ++index) {
        ScreenSpaceParams *background = &g_quickChoiceBackgrounds[index];
        ScreenSpaceParams *label = &g_quickChoiceLabels[index];
#if ICSP_FIXED_WIDTH
        background->halfScreenX = label->halfScreenX = g_quickChoicePosition.x + selectorX[index];
#else
        background->halfScreenX = label->halfScreenX = (g_quickChoicePosition.x + selectorX[index]) + spacing[index];
#endif
        background->halfScreenY = label->halfScreenY = g_quickChoicePosition.y + selectorY[index];
#if !ICSP_FIXED_WIDTH
        background->scaledWidth = g_helpSelectorWidths[index];
#endif
        if (label->pvrSurfaceIndex != -1)
            AdjustScreenSpaceWithParams_0(label, 0);
        if (SelectorChoice(index) != -1)
            AdjustDefaultScreenSpace(background);
    }
}

#if defined(SHENMUE_S1_SHC) && ICSP_FIXED_WIDTH
static void UpdateSelectorLabelTransition(void) {
    int8_t index;
    const uint8_t phase = g_helpSelectorLabelTransition;
    for (index = 0; index < 4; ++index) {
        if (phase == 1) {
            g_quickChoiceLabels[index].scaledHeight -= 10;
            if (g_quickChoiceLabels[index].scaledHeight <= 0) {
                g_helpSelectorLabelTransition = 3;
                g_quickChoiceLabels[index].scaledHeight = 0;
            }
        } else if (phase == 2) {
            g_quickChoiceLabels[index].scaledHeight += 10;
            if (g_quickChoiceLabels[index].scaledHeight >= 32) {
                g_quickChoiceLabels[index].scaledHeight = 32;
                g_helpSelectorLabelTransition = 0;
            }
        }
    }
    if (g_helpSelectorLabelTransition == 3) {
        UI_ICQuFreeLabels();
        BuildSelectorLabels();
        g_helpSelectorLabelTransition = 2;
    }
}
#endif

static void UpdateSelector(TaskData *taskData) {
    switch (g_helpSelectorState) {
    case 0:
        if (g_helpSelectorRequested) {
            sondExecuteAICACommand(0x400ab, 0, 0);
            g_helpSelectorState = 1;
            UI_ICONCaptureInput(4);
            BuildSelectorLabels();
            UI_ICONSetSubmenuMode(10);
            UI_ICONSetModalFlag(10, 1);
            g_helpSelectorSelected = -1;
            g_helpSelectorSavedHelpToken = ((int8_t)(UI_GetDefaultHelp(1)));
            g_helpSelectorSavedHelpButton = ((uint8_t)(UI_GetDefaultHelp(0)));
            g_helpSelectorSavedPauseState = g_pauseActiveState;
            if (g_pauseActiveState & 0x20)
                PAUS_ClearFreeState();
            g_quickChoicePosition.x = g_helpSelectorLeftTarget;
            UI_SetDefaultHelp(36, 0);
        }
        break;
#if defined(SHENMUE_S1_SHC)
    case 1:
        if ((uint8_t)UI_IconSlideIn(&g_quickChoicePosition, g_helpSelectorRightTarget))
            g_helpSelectorState = 3;
        break;
    case 5:
        if ((uint8_t)UI_IconSlideOut(&g_quickChoicePosition, g_helpSelectorLeftTarget)) {
            g_helpSelectorState = 0;
            UI_ICONRestoreInput();
            UI_ICONSetSubmenuMode(0);
            UI_ICONSetModalFlag(10, 0);
            UI_ICQuFreeLabels();
            g_helpSelectorRequested = 0;
            UI_SetDefaultHelp(g_helpSelectorSavedHelpToken, g_helpSelectorSavedHelpButton);
            if (g_helpSelectorSavedPauseState & 0x20) {
                g_pauseActiveState = g_helpSelectorSavedPauseState;
                g_helpSelectorSavedPauseState = 0;
            }
        }
        break;
#endif
    case 3:
        if (((uint8_t)(UI_ICONHasSubmenuMode(10))))
            ReadSelectorInput();
        break;
    case 4:
        if (g_quickChoicePosition.retained16 == 4) {
            sondExecuteAICACommand(0x400ab, 0, 0);
            g_helpSelectorState = 5;
        }
        break;
    }
#if ICSP_FIXED_WIDTH
    if (g_helpSelectorLabelTransition)
        UpdateSelectorLabelTransition();
#endif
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

#if defined(SHENMUE_S1_SHC)
void UI_ICSpCallback(TaskData *taskData) {
    uint8_t index;
    g_helpSelectorState = 0;
    g_helpSelectorSelected = 0xffff;
    g_helpSelectorRequested = 0;
    g_helpSelectorFrames = 600;
    g_helpSelectorElapsed = 0;
#if ICSP_FIXED_WIDTH
    g_helpSelectorPage = 0;
    g_helpSelectorLabelTransition = 0;
#else
    g_helpSelectorRightTarget = 144.0f;
    g_helpSelectorLeftTarget = -176.0f;
    g_helpSelectorSpacing = 0.0f;
#endif
    g_helpSelectorInitialSelection = 0xffff;
    g_quickChoicePosition.x = -176.0f;
    g_quickChoicePosition.y = 91.0f;
    g_quickChoicePosition.speed = 1.0f;
    g_quickChoicePosition.retained0c = 0.0f;
    g_quickChoicePosition.retained16 = 4;
    g_quickChoicePosition.depth = 1.0f;
    for (index = 0; index < 4; ++index) {
        g_quickChoiceBackgrounds[index].pvrSurfaceIndex = 262;
        g_quickChoiceBackgrounds[index].flags14 = 0;
        g_quickChoiceBackgrounds[index].halfScreenX = g_quickChoicePosition.x + selectorX[index];
        g_quickChoiceBackgrounds[index].halfScreenY = g_quickChoicePosition.y + selectorY[index];
        g_quickChoiceBackgrounds[index].scaledWidth = 128;
        g_quickChoiceBackgrounds[index].scaledHeight = 64;
        g_quickChoiceBackgrounds[index].positionScaleX = 1.0f;
        g_quickChoiceBackgrounds[index].positionScaleY = 1.0f;
        g_quickChoiceBackgrounds[index].angle = 0;
        g_quickChoiceBackgrounds[index].depthOrScale = selectorIconDepth[index] + 1.0f;
        g_quickChoiceBackgrounds[index].alignmentType = 5;
        g_quickChoiceLabels[index].pvrSurfaceIndex = -1;
        g_quickChoiceLabels[index].flags14 = 0;
        g_quickChoiceLabels[index].halfScreenX = g_quickChoicePosition.x + selectorX[index];
        g_quickChoiceLabels[index].halfScreenY = g_quickChoicePosition.y + selectorY[index];
        g_quickChoiceLabels[index].scaledWidth = 128;
        g_quickChoiceLabels[index].scaledHeight = 32;
        g_quickChoiceLabels[index].positionScaleX = 1.0f;
        g_quickChoiceLabels[index].positionScaleY = 1.0f;
        g_quickChoiceLabels[index].angle = 0;
        g_quickChoiceLabels[index].depthOrScale = selectorLabelDepth[index] + 1.0f;
        g_quickChoiceLabels[index].alignmentType = 5;
#if !ICSP_FIXED_WIDTH
        g_helpSelectorWidths[index] = 128;
#endif
    }
    HLib_SetCurrentTaskMainCallback(UpdateSelector);
}
#else
void UI_ICSpCallback(TaskData *taskData) {
    uint32_t index;
    g_helpSelectorState = 0;
    g_helpSelectorSelected = -1;
    g_helpSelectorRequested = 0;
    g_helpSelectorFrames = 600;
    g_helpSelectorElapsed = 0;
    g_quickChoicePosition.x = -176.0f;
    g_helpSelectorRightTarget = 144.0f;
    g_helpSelectorLeftTarget = -176.0f;
    g_quickChoicePosition.retained0c = 0.0f;
    g_helpSelectorSpacing = 0.0f;
    g_helpSelectorInitialSelection = -1;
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
        g_helpSelectorWidths[index] = 128;
    }
    HLib_SetCurrentTaskMainCallback(UpdateSelector);
}
#endif

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const uint8_t kIconDirectionInputCodes[16] = {13, 0, 4, 13, 6, 7, 5, 13, 2, 1, 3, 13, 13, 13, 13, 13};
#endif
