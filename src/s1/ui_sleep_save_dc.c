#include "shenmue_dc.h"
#include "s1/ui_sleep_save_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/esop_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#else
#include "s1/ui_inventory_dc.h"
#endif
#include "s1/input_dc.h"
#include "s1/font_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/wind_dc.h"

#if SHENMUE_IS_S1
void EnqueueSYGH();
#else
void WZOG_Initialize();
extern uint16_t g_trainingFocusRequest;
#endif

#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
#define ICSV_JAPANESE 1
#else
#define ICSV_JAPANESE 0
#endif
#if SHENMUE_IS_S1 && !ICSV_JAPANESE
static const char *kSleepSaveTrainingText[4] = {"Sleep", "Save", "Training", "Settings"};
#else
static const char *kSleepSaveTrainingText[4] = {"\xc9\xca\xb3\xb1", "\xc9\xbe\xc9\xa1", "\xc8\xd6\xc8\xd3", "\xc9\xc1\xc9\xcd"};
#endif

SleepSaveTrainingWork g_sleepSaveTrainingWork = SHEN_ZERO;
ScreenSpaceParams g_sleepSaveTrainingIcons[4] = SHEN_ZERO;
ScreenSpaceParams g_sleepSaveTrainingLabels[4] = SHEN_ZERO;
ScreenSpaceParams g_sleepSaveTrainingBackground = SHEN_ZERO;

void UI_ICSVCallback(TaskData *unused0) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    ScreenSpaceParams *background;
    int8_t index;
#if ICSV_JAPANESE
    g_sleepSaveTrainingWork.input = AllocateClearedPADCEntry();
#else
    PadCaptureEntry *input = AllocateClearedPADCEntry();
    g_sleepSaveTrainingWork.input = input;
#endif
    InitializeSleepSaveTrainingMenu();
#define spriteControl (&g_sleepSaveTrainingState)
#else
    SleepSaveTrainingControl *control;
    g_sleepSaveTrainingWork.input = AllocateClearedPADCEntry();
    control = &(g_sleepSaveTrainingWork.u.control);
    control->state = 0;
    control->retained15 = 0;
    control->selection = 4;
    control->active = 0;
    control->requested = 0;
    control->scriptResult = 0;
    control->mode = 1;
    UI_ICSVInitializeSprites();
#if SHENMUE_IS_S1
    EnqueueSYGH();
#else
    WZOG_Initialize();
#endif
    HLib_SetCurrentTaskMainCallback(UI_ICSVMainCallback);
}

void UI_ICSVInitializeSprites() {
    ScreenSpaceParams *background;
    int32_t index;
    SleepSaveTrainingControl *spriteControl = &(g_sleepSaveTrainingWork.u.control);
#endif
    spriteControl->x = -176.0f;
    spriteControl->y = 118.0f;
    spriteControl->speed = 1.0f;
    spriteControl->retained0c = 0.0f;
    spriteControl->pulseChoice = 4;
    background = &(g_sleepSaveTrainingBackground);
    background->pvrSurfaceIndex = SHENMUE_IS_S1 ? 260 : 14;
    background->halfScreenX = spriteControl->x;
    background->halfScreenY = spriteControl->y;
    background->scaledWidth = 128;
    background->scaledHeight = 128;
    background->positionScaleX = 1.0f;
    background->positionScaleY = 1.0f;
    background->depthOrScale = 1.0f;
    background->alignmentType = 5;
    background->flags14 = 0;
    background->angle = 0;
    for (index = 0; index < 4; ++index) {
        ScreenSpaceParams *label;
        ScreenSpaceParams *icon = &(g_sleepSaveTrainingIcons[index]);
        icon->pvrSurfaceIndex = SHENMUE_IS_S1 ? 261 : 15;
        icon->flags14 = 0;
        icon->halfScreenX = spriteControl->x + kSleepSaveTrainingIconX[index];
        icon->halfScreenY = spriteControl->y + kSleepSaveTrainingIconY[index];
        icon->scaledWidth = 64;
        icon->scaledHeight = 64;
        icon->positionScaleX = 1.2f;
        icon->positionScaleY = 1.2f;
#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
        *((index & 1) ? &icon->positionScaleY : &icon->positionScaleX) = 1.8f;
#endif
        icon->angle = kSleepSaveTrainingAngles[index];
        icon->depthOrScale = kSleepSaveTrainingIconDepth[index] + 1.0f;
        icon->alignmentType = 5;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !ICSV_JAPANESE
        if (index & 1)
            g_sleepSaveTrainingIcons[index].positionScaleY = 1.8f;
        else
            g_sleepSaveTrainingIcons[index].positionScaleX = 1.8f;
#endif
        label = &(g_sleepSaveTrainingLabels[index]);
#if SHENMUE_IS_S1
        label->pvrSurfaceIndex = -1;
#else
        label->pvrSurfaceIndex = ((int16_t)(g_commonIconTextures[11]));
#endif
        label->flags14 = 0;
        label->halfScreenX = spriteControl->x + kSleepSaveTrainingLabelX[index];
        label->halfScreenY = spriteControl->y + kSleepSaveTrainingLabelY[index];
        label->scaledWidth = 128;
        label->scaledHeight = 32;
        label->positionScaleX = 1.0f;
        label->positionScaleY = 1.0f;
        label->angle = 0;
        label->depthOrScale = kSleepSaveTrainingLabelDepth[index] + 1.0f;
        label->alignmentType = 5;
    }
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#undef spriteControl
    EnqueueSYGH();
    HLib_SetCurrentTaskMainCallback(UI_ICSVMainCallback);
#endif
}

void UI_ICSVFreeLabelSurfaces() {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    int8_t index;
#else
    int32_t index;
#endif
    for (index = 0; index < 4; ++index) {
#if SHENMUE_IS_S1
        if (g_sleepSaveTrainingLabels[index].pvrSurfaceIndex != -1)
#endif
            ReleaseSpriteTexture(g_sleepSaveTrainingLabels[index].pvrSurfaceIndex);
#if SHENMUE_IS_S1
        g_sleepSaveTrainingLabels[index].pvrSurfaceIndex = -1;
#endif
    }
}

void UI_ICSVMainCallback(TaskData *unused0) {
    SleepSaveTrainingWork *work = &(g_sleepSaveTrainingWork);
    SleepSaveTrainingControl *control = &(work->u.control);
#if ICSV_JAPANESE
    PadCaptureEntry **const previousCapture = &g_sleepSaveTrainingWork.previousInput;
#else
#define previousCapture (&work->previousInput)
#endif
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    const int16_t input = PADC_GetInput(work->input)->pressedPriority;
    switch ((int8_t)control->state) {
#else
    const uint16_t input = PADC_GetInput(work->input)->pressedPriority;
    switch (control->state) {
#endif
    case 0:
        if (control->requested) {
            int32_t index;
            LoadFont("WAZA.FON");
#if SHENMUE_IS_S1
            g_sleepSaveTrainingWork.u1.savedHelpToken = 45;
#endif
            UI_SetDefaultHelp(10, 0);
#if SHENMUE_IS_S1
            UI_SICNClearAll();
            EnqueueSICN(3, 1);
            if (!((uint8_t)control->mode & 1))
                SICN_ClearUiStateBits(2);
#endif
            shenExecuteAICACommand(0x400abU, 0, 0);
            *previousCapture = shenUpdateInputsInto(work->input);
            control->state = 1;
            control->selection = 4;
            control->active = 1;
            for (index = 0; index < 4; ++index) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
                g_sleepSaveTrainingLabels[index].pvrSurfaceIndex = -1;
                if (!((uint8_t)control->mode & 2) || (index & 1)) {
                    g_sleepSaveTrainingLabels[index].pvrSurfaceIndex = (int16_t)WIND_CreateCenteredTextSurface(
                        ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask,
                        kSleepSaveTrainingText[index], 128, 0xffffU, 0xf000U, ICSV_JAPANESE);
                    if (g_sleepSaveTrainingLabels[index].pvrSurfaceIndex == -1)
                        shenExecuteAICACommand(0x20aab, 0, 0);
                }
#else
                const MapControlData *map;
#if SHENMUE_IS_S1
                g_sleepSaveTrainingLabels[index].pvrSurfaceIndex = -1;
                if ((control->mode & 2) && !(index & 1))
                    continue;
#endif
                map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                g_sleepSaveTrainingLabels[index].pvrSurfaceIndex = ((int16_t)(WIND_CreateCenteredTextSurface(
                    map->windTask, kSleepSaveTrainingText[index], 128, 0xffffU, ((int16_t)(0xf000U)), SHENMUE_IS_S1 ? 0 : 1)));
#if SHENMUE_IS_S1
                if (g_sleepSaveTrainingLabels[index].pvrSurfaceIndex == -1)
                    shenExecuteAICACommand(0x20aab, 0, 0);
#endif
#endif
            }
        }
        break;
    case 1:
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        if ((uint8_t)UI_IconSlideIn(&work->u.position, 120.0f))
#else
        if (UI_IconSlideIn(&work->u.position, 120.0f))
#endif
            control->state = 2;
        break;
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
    case 2: {
        uint8_t code = UI_DecodeInputCode(input, 0x55);
        if ((control->mode & 2) && (code == 4 || !code))
            code = 13;
        if (code == 0 || code == 2 || code == 4 || code == 6) {
            const uint8_t choice = kSleepSaveTrainingChoices[code];
            shenExecuteAICACommand(0x500abU, 0, 0);
            control->state = 3;
            control->pulseChoice = ((int8_t)(choice));
            control->selection = ((int8_t)(choice));
            g_sleepSaveTrainingIcons[choice].depthOrScale = SHENMUE_IS_S1 && !ICSV_JAPANESE ? 7.0f : 5.0f;
            g_sleepSaveTrainingLabels[choice].depthOrScale = SHENMUE_IS_S1 && !ICSV_JAPANESE ? 8.0f : 6.0f;
        } else if (code == 9 && (control->mode & 1)) {
            shenExecuteAICACommand(0x100abU, 0, 0);
            control->state = 3;
        }
        break;
    }
#else
    case 5:
        if ((uint8_t)UI_IconSlideOut(&work->u.position, -176.0f)) {
            control->state = 0;
            UI_ICSVFreeLabelSurfaces();
            shenUpdateInputsInto(*previousCapture);
            control->active = 0;
            control->requested = 0;
            control->scriptResult = 1;
            LoadFont("DC_KANJI.FON");
        }

        break;
#endif
    case 3:
        if (control->pulseChoice == 4) {
            if (control->selection == 4) {
#if SHENMUE_IS_S1
                UI_SetDefaultHelp((int8_t)g_sleepSaveTrainingWork.u1.savedHelpToken, 0);
                UI_SICNClearAll();
#else
                UI_SetDefaultHelp(0, 0);
#endif
                control->state = 5;
            }
#if SHENMUE_IS_DEMO
            else if (control->selection == 3) {
                control->selection = 4;
                control->state = 2;
            }
#endif
            else {
                control->state = 4;
            }
        }
        break;
    case 4:
        control->state = 0;
        UI_ICSVFreeLabelSurfaces();
        shenUpdateInputsInto(*previousCapture);
        control->active = 0;
        control->requested = 0;
        control->x = -176.0f;
        switch (control->selection) {
#if SHENMUE_IS_S1
        case 3:
            LoadFont("DC_KANJI.FON");
            ESOP_RequestOpen(1);
            control->scriptResult = 0;
            UI_SetDefaultHelp((int8_t)g_sleepSaveTrainingWork.u1.savedHelpToken, 0);
            UI_SICNClearAll();
            EnqueueSICN(39, 1);
            break;
#endif
        case 0:
            LoadFont("DC_KANJI.FON");
            control->scriptResult = 2;
#if SHENMUE_IS_S1
            UI_SetDefaultHelp((int8_t)g_sleepSaveTrainingWork.u1.savedHelpToken, 0);
            UI_SICNClearAll();
#else
            UI_SetDefaultHelp(0, 0);
#endif
            break;
        case 1:
            LoadFont("DC_KANJI.FON");
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
            if (!SAVE_GetScreenFlag()) {
#else
            if (!SAVE_GetDisplayModuleState()) {
#endif
                SAVE_OpenDisplayModule(2);
#else
            if (!work->saveDisplayRequest) {
                work->saveDisplayRequest = 1;
#endif
                control->scriptResult = 0;
            }
            UI_SetDefaultHelp(11, 0);
#if SHENMUE_IS_S1
            UI_SICNClearAll();
#endif
            break;
        case 2:
#if SHENMUE_IS_S1
            g_wzogTransitionFlags = 1;
#else
            g_trainingFocusRequest = 1;
#endif
            control->scriptResult = 0;
#if SHENMUE_IS_S1
            UI_SICNClearAll();
#endif
            break;
#if !SHENMUE_IS_S1
        case 3:
            control->scriptResult = 1;
            break;
#endif
        }
        break;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    case 2: {
        uint8_t code = UI_DecodeInputCode(input, 0x55);
        if (((uint8_t)control->mode & 2) && (code == 4 || !code))
            code = 13;
        if (code == 0 || code == 2 || code == 4 || code == 6) {
            int8_t choice;
            shenExecuteAICACommand(0x500abU, 0, 0);
            control->state = 3;
            choice = (int8_t)kSleepSaveTrainingChoices[code];
            control->selection = control->pulseChoice = choice;
            g_sleepSaveTrainingIcons[choice].depthOrScale = SHENMUE_IS_S1 && !ICSV_JAPANESE ? 7.0f : 5.0f;
            g_sleepSaveTrainingLabels[choice].depthOrScale = SHENMUE_IS_S1 && !ICSV_JAPANESE ? 8.0f : 6.0f;
        } else if (code == 9 && (control->mode & 1)) {
            shenExecuteAICACommand(0x100abU, 0, 0);
            control->state = 3;
        }
        break;
    }
#else
    case 5:
        if (UI_IconSlideOut(&work->u.position, -176.0f)) {
            control->state = 0;
            UI_ICSVFreeLabelSurfaces();
            shenUpdateInputsInto(*previousCapture);
            control->active = 0;
            control->requested = 0;
            control->scriptResult = 1;
            LoadFont("DC_KANJI.FON");
        }

        break;
#endif
    }
    if (!control->active)
        return;
    if (control->pulseChoice != 4) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#define pulseIndex (control->pulseChoice)
#define pulseLabel (&g_sleepSaveTrainingLabels[pulseIndex])
#define pulseIcon (&g_sleepSaveTrainingIcons[pulseIndex])
#else
        const uint8_t pulseIndex = (uint8_t)control->pulseChoice;
        ScreenSpaceParams *pulseLabel = &g_sleepSaveTrainingLabels[pulseIndex];
        ScreenSpaceParams *pulseIcon = &g_sleepSaveTrainingIcons[pulseIndex];
#endif
        pulseLabel->positionScaleX += SHENMUE_IS_S1 && !ICSV_JAPANESE ? 0.125f : 0.25f;
        pulseLabel->positionScaleY += 0.25f;
        pulseIcon->positionScaleX += 0.25f;
        pulseIcon->positionScaleY += 0.25f;
        if ((SHENMUE_IS_S1 && !ICSV_JAPANESE ? pulseLabel->positionScaleY : pulseLabel->positionScaleX) >= 2.0f) {
            pulseLabel->positionScaleX = 1.0f;
            pulseLabel->positionScaleY = 1.0f;
            pulseLabel->depthOrScale = kSleepSaveTrainingLabelDepth[pulseIndex] + 1.0f;
            pulseIcon->positionScaleX = 1.2f;
            pulseIcon->positionScaleY = 1.2f;
#if SHENMUE_IS_S1 && !ICSV_JAPANESE
            *((pulseIndex & 1) ? &pulseIcon->positionScaleY : &pulseIcon->positionScaleX) = 1.8f;
#endif
            pulseIcon->depthOrScale = kSleepSaveTrainingIconDepth[pulseIndex] + 1.0f;
            control->pulseChoice = 4;
        }
    }
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#undef pulseIcon
#undef pulseLabel
#undef pulseIndex
#endif
    SubmitRenderCallback(UI_ICSVDraw, nullptr);
#if !ICSV_JAPANESE
#undef previousCapture
#endif
}

void UI_ICSVDraw(void *unused0) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    register SleepSaveTrainingControl *control;
    register int8_t index;
#elif defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    SleepSaveTrainingControl *control;
    int8_t index;
#else
    SleepSaveTrainingControl *control;
    int32_t index;
#endif
#if SHENMUE_IS_S1 && !(defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP))
    if (!g_framePresentationPermission)
        return;
#endif
    control = &(g_sleepSaveTrainingWork.u.control);
    g_sleepSaveTrainingBackground.halfScreenX = control->x;
    AdjustDefaultScreenSpace(&g_sleepSaveTrainingBackground);
    for (index = 0; index < 4; ++index) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        g_sleepSaveTrainingLabels[index].halfScreenX = control->x + kSleepSaveTrainingLabelX[index];
        g_sleepSaveTrainingIcons[index].halfScreenX = control->x + kSleepSaveTrainingIconX[index];
        if (g_sleepSaveTrainingLabels[index].pvrSurfaceIndex != -1)
            DrawScreenSpaceSprite(&g_sleepSaveTrainingLabels[index]);
        if (!((uint8_t)control->mode & 2) || (index & 1))
            AdjustDefaultScreenSpace(&g_sleepSaveTrainingIcons[index]);
#else
#if SHENMUE_IS_S1
        {
            ScreenSpaceParams *icon;
#else
        if (!(control->mode & 2) || index == 1 || index == 3) {
            ScreenSpaceParams *icon;
#endif
            ScreenSpaceParams *label = &(g_sleepSaveTrainingLabels[index]);
            label->halfScreenX = control->x + kSleepSaveTrainingLabelX[index];
#if SHENMUE_IS_S1
            if (label->pvrSurfaceIndex != -1)
#endif
                AdjustScreenSpaceWithParams_0(&(*label), 0);
            icon = &(g_sleepSaveTrainingIcons[index]);
            icon->halfScreenX = control->x + kSleepSaveTrainingIconX[index];
#if SHENMUE_IS_S1
            if (!(control->mode & 2) || (index & 1))
#endif
                AdjustDefaultScreenSpace(&(*icon));
        }
#endif
    }
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
const int16_t kSleepSaveTrainingIconX[4] = {0, -61, 0, 62};
const int16_t kSleepSaveTrainingIconY[4] = {-49, 0, 50, 0};
#if ICSV_JAPANESE
const int16_t kSleepSaveTrainingLabelX[4] = {0, -55, 0, 56};
#else
const int16_t kSleepSaveTrainingLabelX[4] = {0, -55, 0, 57};
#endif
const int16_t kSleepSaveTrainingLabelY[4] = {-44, 0, 43, 0};
#else
const float kSleepSaveTrainingIconX[4] = {0.0f, -61.0f, 0.0f, 62.0f};
const float kSleepSaveTrainingIconY[4] = {-49.0f, 0.0f, 50.0f, 0.0f};
const float kSleepSaveTrainingLabelY[4] = {-44.0f, 0.0f, 43.0f, 0.0f};
#endif
const uint32_t kSleepSaveTrainingAngles[4] = {0, 0xc000, 0x8000, 0x4000};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const float kSleepSaveTrainingIconDepth[4] = {1.0f, 2.0f, 1.0f, 3.0f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const float kSleepSaveTrainingLabelDepth[4] = {4.0f, 4.0f, 5.0f, 5.0f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const uint8_t kSleepSaveTrainingChoices[9] = {0, 4, 3, 4, 2, 4, 1, 4, 4};
#endif
