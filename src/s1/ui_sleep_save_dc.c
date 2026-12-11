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
Task *EnqueueSYGH();
#else
void WZOG_Initialize();
extern uint16_t g_trainingFocusRequest;
#endif

SleepSaveTrainingWork g_sleepSaveTrainingWork = SHEN_ZERO;
ScreenSpaceParams g_sleepSaveTrainingIcons[4] = SHEN_ZERO;
ScreenSpaceParams g_sleepSaveTrainingLabels[4] = SHEN_ZERO;
ScreenSpaceParams g_sleepSaveTrainingBackground = SHEN_ZERO;

void UI_ICSVCallback(TaskData *unused0) {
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
    SleepSaveTrainingControl *control = &(g_sleepSaveTrainingWork.u.control);
    control->x = -176.0f;
    control->y = 118.0f;
    control->speed = 1.0f;
    control->retained0c = 0.0f;
    control->pulseChoice = 4;
    background = &(g_sleepSaveTrainingBackground);
    background->pvrSurfaceIndex = SHENMUE_IS_S1 ? 260 : 14;
    background->halfScreenX = control->x;
    background->halfScreenY = control->y;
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
        icon->halfScreenX = control->x + kSleepSaveTrainingIconX[index];
        icon->halfScreenY = control->y + kSleepSaveTrainingIconY[index];
        icon->scaledWidth = 64;
        icon->scaledHeight = 64;
        icon->positionScaleX = 1.2f;
        icon->positionScaleY = 1.2f;
#if SHENMUE_IS_S1
        *((index & 1) ? &icon->positionScaleY : &icon->positionScaleX) = 1.8f;
#endif
        icon->angle = kSleepSaveTrainingAngles[index];
        icon->depthOrScale = kSleepSaveTrainingIconDepth[index] + 1.0f;
        icon->alignmentType = 5;
        label = &(g_sleepSaveTrainingLabels[index]);
#if SHENMUE_IS_S1
        label->pvrSurfaceIndex = -1;
#else
        label->pvrSurfaceIndex = ((int16_t)(g_commonIconTextures[11]));
#endif
        label->flags14 = 0;
        label->halfScreenX = control->x + kSleepSaveTrainingLabelX[index];
        label->halfScreenY = control->y + kSleepSaveTrainingLabelY[index];
        label->scaledWidth = 128;
        label->scaledHeight = 32;
        label->positionScaleX = 1.0f;
        label->positionScaleY = 1.0f;
        label->angle = 0;
        label->depthOrScale = kSleepSaveTrainingLabelDepth[index] + 1.0f;
        label->alignmentType = 5;
    }
}

void UI_ICSVFreeLabelSurfaces() {
    int32_t index;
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
    const uint16_t input = PADC_GetInput(work->input)->pressedPriority;
    switch (control->state) {
    case 0:
        if (control->requested) {
            int32_t index;
            LoadFont("WAZA.FON");
#if SHENMUE_IS_S1
            work->u1.savedHelpToken = 45;
#endif
            UI_SetDefaultHelp(10, 0);
#if SHENMUE_IS_S1
            UI_SICNClearAll();
            EnqueueSICN(3, 1);
            if (!(control->mode & 1))
                SICN_ClearUiStateBits(2);
#endif
            shenExecuteAICACommand(0x400abU, 0, 0);
            work->previousInput = shenUpdateInputsInto(work->input);
            control->state = 1;
            control->selection = 4;
            control->active = 1;
            for (index = 0; index < 4; ++index) {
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
            }
        }
        break;
    case 1:
        if (UI_IconSlideIn(&work->u.position, 120.0f))
            control->state = 2;

        break;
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
            g_sleepSaveTrainingIcons[choice].depthOrScale = SHENMUE_IS_S1 ? 7.0f : 5.0f;
            g_sleepSaveTrainingLabels[choice].depthOrScale = SHENMUE_IS_S1 ? 8.0f : 6.0f;
        } else if (code == 9 && (control->mode & 1)) {
            shenExecuteAICACommand(0x100abU, 0, 0);
            control->state = 3;
        }
        break;
    }
    case 3:
        if (control->pulseChoice == 4) {
            if (control->selection == 4) {
#if SHENMUE_IS_S1
                UI_SetDefaultHelp(((int8_t)(work->u1.savedHelpToken)), 0);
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
        shenUpdateInputsInto(work->previousInput);
        control->active = 0;
        control->requested = 0;
        control->x = -176.0f;
        switch (control->selection) {
        case 0:
            LoadFont("DC_KANJI.FON");
            control->scriptResult = 2;
#if SHENMUE_IS_S1
            UI_SetDefaultHelp(((int8_t)(work->u1.savedHelpToken)), 0);
            UI_SICNClearAll();
#else
            UI_SetDefaultHelp(0, 0);
#endif
            break;
        case 1:
            LoadFont("DC_KANJI.FON");
#if SHENMUE_IS_S1
            if (!SAVE_GetDisplayModuleState()) {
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
        case 3:
#if SHENMUE_IS_S1
            LoadFont("DC_KANJI.FON");
            ESOP_RequestOpen(1);
            control->scriptResult = 0;
            UI_SetDefaultHelp(((int8_t)(work->u1.savedHelpToken)), 0);
            UI_SICNClearAll();
            EnqueueSICN(39, 1);
#else
            control->scriptResult = 1;
#endif
            break;
        }
        break;
    case 5:
        if (UI_IconSlideOut(&work->u.position, -176.0f)) {
            control->state = 0;
            UI_ICSVFreeLabelSurfaces();
            shenUpdateInputsInto(work->previousInput);
            control->active = 0;
            control->requested = 0;
            control->scriptResult = 1;
            LoadFont("DC_KANJI.FON");
        }

        break;
    }
    if (!control->active)
        return;
    if (control->pulseChoice != 4) {
        const uint8_t choice = ((uint8_t)(control->pulseChoice));
        ScreenSpaceParams *label = &(g_sleepSaveTrainingLabels[choice]);
        ScreenSpaceParams *icon = &(g_sleepSaveTrainingIcons[choice]);
        label->positionScaleX += SHENMUE_IS_S1 ? 0.125f : 0.25f;
        label->positionScaleY += 0.25f;
        icon->positionScaleX += 0.25f;
        icon->positionScaleY += 0.25f;
        if ((SHENMUE_IS_S1 ? label->positionScaleY : label->positionScaleX) >= 2.0f) {
            label->positionScaleX = 1.0f;
            label->positionScaleY = 1.0f;
            label->depthOrScale = kSleepSaveTrainingLabelDepth[choice] + 1.0f;
            icon->positionScaleX = 1.2f;
            icon->positionScaleY = 1.2f;
#if SHENMUE_IS_S1
            *((choice & 1) ? &icon->positionScaleY : &icon->positionScaleX) = 1.8f;
#endif
            icon->depthOrScale = kSleepSaveTrainingIconDepth[choice] + 1.0f;
            control->pulseChoice = 4;
        }
    }
    SubmitRenderCallback(UI_ICSVDraw, nullptr);
}

void UI_ICSVDraw(void *unused0) {
    SleepSaveTrainingControl *control;
    int32_t index;
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
#endif
    control = &(g_sleepSaveTrainingWork.u.control);
    g_sleepSaveTrainingBackground.halfScreenX = control->x;
    AdjustDefaultScreenSpace(&g_sleepSaveTrainingBackground);
    for (index = 0; index < 4; ++index) {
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
    }
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const float kSleepSaveTrainingIconX[4] = {0.0f, -61.0f, 0.0f, 62.0f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const float kSleepSaveTrainingIconY[4] = {-49.0f, 0.0f, 50.0f, 0.0f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const float kSleepSaveTrainingLabelY[4] = {-44.0f, 0.0f, 43.0f, 0.0f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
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
