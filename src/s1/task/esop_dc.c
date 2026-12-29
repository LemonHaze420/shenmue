#include "shenmue_dc.h"

#include "s1/task/esop_dc.h"
#include "s1/task/ctrl_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/char_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/ui_dc.h"
#include "s1/input_dc.h"
#include <string.h>

EasyOptionState g_easyOptionState = SHEN_ZERO;
Task *g_easyOptionTask = nullptr;
EasyOptionFile g_easyOptionFiles[200] = SHEN_ZERO;
EasyOptionText g_easyOptionConfirmText = SHEN_ZERO;
EasyOptionText g_easyOptionCreateText = SHEN_ZERO;
EasyOptionText g_easyOptionOverwriteText = SHEN_ZERO;
int16_t g_easyOptionFileCount = 0;
PadCaptureEntry *g_easyOptionPreviousPad = nullptr;
int16_t g_easyOptionFirstRow = 0;
int16_t g_easyOptionSelectedRow = 0;

void ESOP_DrawText(const EasyOptionText *text) {
    OriginalStrip strip;
    strip.flags = 0;
    strip.corner0 = 0xffffffffU;
    strip.vertexCount = 0;
    strip.normalizedX2 = 0.0f;
    strip.normalizedY1 = 0.0f;
    strip.normalizedX3 = 1.0f;
    strip.normalizedY2 = 1.0f;
    strip.normalizedY3 = 0.0f;
    strip.corner0 = ((uint32_t)(((int32_t)(text->colour))));
    UILayout_BuildQuad(&strip, 5, text->x, text->y, text->width, text->height, 1.0f, 1.0f, 0);
    strip.flags |= 0x400U;
    SetRenderFlags_UnmapAndDraw_0(&strip, text->surface, 2.0f);
}

void ESOP_DrawBackground() {
    OriginalStrip strip;
    strip.flags = 0;
    strip.corner0 = 0xffffffffU;
    strip.vertexCount = 0;
    strip.normalizedX2 = 0.0f;
    strip.normalizedY1 = 0.0f;
    strip.normalizedX3 = 1.0f;
    strip.normalizedY2 = 1.0f;
    strip.normalizedY3 = 0.0f;
    strip.corner0 = 0x7f000000U;
    PlaceScreenQuad(&strip, 5, 320, 240, 550, 320);
    strip.flags |= 0x400U;
    DrawOriginalStrip(&strip, 1.0f);
}

void ESOP_InitializeFileList() {
    int32_t index;
    for (index = 0; index < 10; ++index) {
        EasyOptionFile *file = &(g_easyOptionFiles[index]);
        file->kind = 0;
        file->index = ((int16_t)(index));
        strcpy(file->label, kEasyOptionFileLabels[index]);
    }
    {
EasyOptionFile *file = &(g_easyOptionFiles[10]);
    file->kind = -1;
    file->index = -1;
    memcpy(file->label, kEasyOptionNewFileLabel, sizeof(kEasyOptionNewFileLabel));
    g_easyOptionFileCount = 11;

}
}

void ESOP_AllocateTextSurfaces() {
    int16_t index;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Task *const wind = control->windTask;
    for (index = 0; index < g_easyOptionFileCount; ++index) {
        EasyOptionFile *file = &(g_easyOptionFiles[index]);
        file->text.width = 512;
        file->text.height = 32;
        file->text.surface = ((int16_t)(WIND_CreateCenteredTextSurface(wind, file->label, file->text.width, 0xffff, -4096, 1)));
    }
    g_easyOptionConfirmText.width = 512;
    g_easyOptionConfirmText.height = 32;
    g_easyOptionConfirmText.surface = ((int16_t)(WIND_CreateCenteredTextSurface(wind, kEasyOptionConfirmLabel, 512, 0xffff, -4096, 1)));
    g_easyOptionCreateText.width = 512;
    g_easyOptionCreateText.height = 32;
    g_easyOptionCreateText.surface = ((int16_t)(WIND_CreateCenteredTextSurface(wind, kEasyOptionCreateLabel, 512, 0xffff, -4096, 1)));
    g_easyOptionOverwriteText.width = 512;
    g_easyOptionOverwriteText.height = 32;
    g_easyOptionOverwriteText.surface = ((int16_t)(WIND_CreateCenteredTextSurface(wind, kEasyOptionOverwriteLabel, 512, 0xffff, -4096, 1)));
}

void ESOP_FreeTextSurfaces() {
    int16_t index;
    ReleaseSpriteTexture(g_easyOptionOverwriteText.surface);
    ReleaseSpriteTexture(g_easyOptionCreateText.surface);
    ReleaseSpriteTexture(g_easyOptionConfirmText.surface);
    for (index = g_easyOptionFileCount - 1; index >= 0; --index)
        ReleaseSpriteTexture(g_easyOptionFiles[index].text.surface);
}

void UP_InitEasyOption_ESOP_Callback(TaskData *taskData) {
    const InputSlot *const input = PADC_GetInput(g_easyOptionState.padEntry);
    switch (g_easyOptionState.state) {
    case 1: {
        MapControlData *control;
        g_easyOptionPreviousPad = shenUpdateInputsInto(g_easyOptionState.padEntry);
        control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        HLib_DelayTask(control->scenarioTask, 0);
        control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        HLib_DelayTask(control->unknownTask, 0);
        ForEachCewpEntityApplyCallback(0, SetCharacterVisibility, 0);
        g_easyOptionState.state = 2;
        break;
    }
    case 2: {
        int16_t index;
        ESOP_InitializeFileList();
        g_easyOptionSelectedRow = 0;
        for (index = 0; index < g_easyOptionFileCount; ++index) {
            if (g_easyOptionFiles[index].index == g_easyOptionState.lastFileIndex) {
                g_easyOptionSelectedRow = index;
                break;
            }
        }
        g_easyOptionFirstRow = 0;
        if (g_easyOptionSelectedRow >= 3) {
            g_easyOptionFirstRow = g_easyOptionSelectedRow - 2;
            if (g_easyOptionFirstRow > g_easyOptionFileCount - 5) {
                g_easyOptionFirstRow = g_easyOptionFileCount - 5;
                if (g_easyOptionFirstRow < 0)
                    g_easyOptionFirstRow = 0;
            }
            g_easyOptionSelectedRow -= g_easyOptionFirstRow;
        }
        g_easyOptionState.state = 3;
        break;
    }
    case 3:
        ESOP_AllocateTextSurfaces();
        { int16_t index = 0;
for (; index < 5; ++index)
            g_easyOptionFiles[g_easyOptionFirstRow + index].text.x = ((int16_t)(-256 - index * 256));
}
        g_easyOptionConfirmText.x = 320;
        g_easyOptionConfirmText.y = 350;
        g_easyOptionConfirmText.colour = -1;
        g_easyOptionCreateText.x = 320;
        g_easyOptionCreateText.y = 270;
        g_easyOptionCreateText.colour = -1;
        g_easyOptionOverwriteText.x = 320;
        g_easyOptionOverwriteText.y = 310;
        g_easyOptionOverwriteText.colour = -1;
        g_easyOptionState.state = 4;
        break;
    case 4: {
        int16_t index = 0;
        const int16_t count = g_easyOptionFileCount < 5 ? g_easyOptionFileCount : 5;
        for (; index < count; ++index) {
            EasyOptionText *text = &(g_easyOptionFiles[g_easyOptionFirstRow + index].text);
            text->x += 64;
            if (text->x > 320)
                text->x = 320;
            text->y = ((int16_t)(110 + index * 64));
            text->colour = -1;
            ESOP_DrawText(&(*text));
        }
        if (g_easyOptionFiles[g_easyOptionFirstRow + index - 1].text.x >= 320)
            g_easyOptionState.state = 5;
        ESOP_DrawBackground();
        break;
    }
    case 5: {
        if (input->pressedPriority & 0x200U)
            g_easyOptionState.state = 8;
        else if (input->pressedPriority & 0x400U)
            g_easyOptionState.state = 6;
        else {
            int16_t count;
            if ((input->repeatedPresses & 0x1000U) && (g_easyOptionSelectedRow > 0 || g_easyOptionFirstRow > 0)) {
                if (g_easyOptionSelectedRow < 3 && g_easyOptionFirstRow > 0)
                    --g_easyOptionFirstRow;
                else
                    --g_easyOptionSelectedRow;
            }
            count = g_easyOptionFileCount < 5 ? g_easyOptionFileCount : 5;
            if ((input->repeatedPresses & 0x2000U) && (g_easyOptionSelectedRow < count - 1 || g_easyOptionFirstRow < g_easyOptionFileCount - 5)) {
                if (g_easyOptionSelectedRow > 1 && g_easyOptionFirstRow < g_easyOptionFileCount - 5)
                    ++g_easyOptionFirstRow;
                else
                    ++g_easyOptionSelectedRow;
            }
        }
        {
const int16_t count = g_easyOptionFileCount < 5 ? g_easyOptionFileCount : 5;
        { int16_t index = 0;
for (; index < count; ++index) {
            EasyOptionText *text = &(g_easyOptionFiles[g_easyOptionFirstRow + index].text);
            text->x = 320;
            text->y = ((int16_t)(110 + index * 64));
            text->colour = g_easyOptionSelectedRow == index ? -256 : -1;
            ESOP_DrawText(&(*text));
        }
}
        ESOP_DrawBackground();
        break;
    
}
}
    case 6: {
        EasyOptionFile *file;
        if (input->pressedPriority & 0x200U)
            g_easyOptionState.state = 5;
        else if (input->pressedPriority & 0x400U)
            g_easyOptionState.state = 7;
        file = &(g_easyOptionFiles[g_easyOptionFirstRow + g_easyOptionSelectedRow]);
        if (file->kind < 0)
            ESOP_DrawText(&g_easyOptionCreateText);
        else {
            file->text.y = 240;
            file->text.colour = -1;
            ESOP_DrawText(&file->text);
            ESOP_DrawText(&g_easyOptionOverwriteText);
        }
        ESOP_DrawText(&g_easyOptionConfirmText);
        ESOP_DrawBackground();
        break;
    }
    case 7:
        g_easyOptionState.lastFileIndex = g_easyOptionFiles[g_easyOptionFirstRow + g_easyOptionSelectedRow].index;
        g_easyOptionState.state = 9;
        break;
    case 8:
        g_easyOptionState.state = 9;
        break;
    case 9:
        ESOP_FreeTextSurfaces();
        g_easyOptionState.state = 10;
        break;
    case 10: {
        MapControlData *control;
        shenUpdateInputsInto(g_easyOptionPreviousPad);
        ForEachCewpEntityApplyCallback(1, SetCharacterVisibility, 0);
        control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SetMainCallbackToInitForCleanup(control->unknownTask);
        control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SetMainCallbackToInitForCleanup(control->scenarioTask);
        g_easyOptionState.state = 0;
        g_sleepSaveTrainingScriptResult = 1;
        break;
    }
    default:
        g_easyOptionState.state = 0;
        break;
    }
}

void SetupESOP(TaskData *taskData) {
    g_easyOptionState.state = 0;
    g_easyOptionState.lastFileIndex = -1;
    g_easyOptionState.padEntry = AllocateClearedPADCEntry();
    HLib_SetCurrentTaskMainCallback(UP_InitEasyOption_ESOP_Callback);
}

Task *ESOP_Init() {
    g_easyOptionTask = HLib_EnqueueTaskWithoutParameter(SetupESOP, 8, 2);
    return g_easyOptionTask;
}

void ESOP_Shutdown() {
    HLib_DestroyTask(g_easyOptionTask);
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/time_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/input_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"
#include "s1/ui_sleep_save_dc.h"
#include "s1/texture_loader_dc.h"
#include "enhancements/misc_mods_dc.h"
#include "platform/dc/screen_dc.h"

#define ESOP_MAX_I8(a, b) ((int8_t)(a) < (int8_t)(b) ? (int8_t)(b) : (int8_t)(a))
#define ESOP_MIN_I8(a, b) ((int8_t)(b) < (int8_t)(a) ? (int8_t)(b) : (int8_t)(a))

EasyOptionState g_easyOptionState = SHEN_ZERO;
#define g_easyOptionRequest g_easyOptionState.embeddedOwner
#define g_easyOptionActive g_easyOptionState.state
static ScreenSpaceParams optionButtons = SHEN_ZERO;
static SHEN_CONSTEXPR const char *optionLabels[15] = {"Dialog/Text", "Sound", "Area Jump", "Toggle Run/", "Zoom Control", "Shenmue Mode", "Cinema Mode",
    "Text Mode", "Game Mode", "Mono", "Stereo", "ON", "OFF", " :Run ", " :Zoom"};
static constexpr uint8_t optionWidthShifts[15] = {2, 1, 1, 2, 2, 2, 2, 1, 1, 0, 1, 0, 0, 1, 1};
static SHEN_CONSTEXPR const char *dialogueHelp[4][2] = {{"Play using dialog only", "to aid your progress."},
    {"Play using both dialog and text.", "Text is displayed when skip is used."}, {"Play using both dialog and text", "to aid your progress."},
    {"Play using text only", "to aid your progress."}};
static SHEN_CONSTEXPR const char *optionHelp[3][2] = {{"Toggle the sound setting", "between stereo or mono."},
    {"Enable |Area Jump+ from the Hazuki", "entrance in certain situations."}, {"Toggle the Run and Zoom", "control buttons."}};

static void FreeOptionSurface(int16_t *surface);

#if SHENMUE_DC_MODS
static int16_t modsLabel = -1;
static const char *modsHelp[2] = {"Turn optional changes", "to the game on or off."};
#endif

static void FreeOptionLabels() {
    size_t index;
    for (index = 0; index < sizeof(g_easyOptionState.labels) / sizeof(g_easyOptionState.labels[0]); ++index)
        FreeOptionSurface(&g_easyOptionState.labels[index]);
#if SHENMUE_DC_MODS
    ModsMenu_Close();
    FreeOptionSurface(&modsLabel);
#endif
}

static void FreeOptionHelp() {
    size_t index;
    for (index = 0; index < sizeof(g_easyOptionState.helpSurfaces) / sizeof(g_easyOptionState.helpSurfaces[0]); ++index)
        FreeOptionSurface(&g_easyOptionState.helpSurfaces[index]);
}

static void RefreshOptionHelp() {
    const char *const *lines;
    EasyOptionState *state = &(g_easyOptionState);
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    FreeOptionHelp();
#if SHENMUE_DC_MODS
    if (ModsMenu_EntrySelected())
        lines = modsHelp;
    else
#endif
        lines = state->selectedOption == 0 ? dialogueHelp[state->optionValues[0]] : optionHelp[state->selectedOption - 1];
    state->helpSurfaces[0] = ((int16_t)(WIND_CreateCenteredTextSurface(map->windTask, lines[0], 512, 0xfddd, -4096, 0)));
    if (lines[1])
        state->helpSurfaces[1] = ((int16_t)(WIND_CreateCenteredTextSurface(map->windTask, lines[1], 512, 0xfddd, -4096, 0)));
}

static void AllocateOptionLabels() {
    const MapControlData *map;
    int32_t index;
    EasyOptionState *state = &(g_easyOptionState);
    FreeOptionHelp();
    FreeOptionLabels();
    map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    for (index = 0; index < 15; ++index)
        state->labels[index] =
            ((int16_t)(WIND_CreateCenteredTextSurface(map->windTask, optionLabels[index], 64 << optionWidthShifts[index], 0xfddd, -4096, 0)));
#if SHENMUE_DC_MODS
    modsLabel = ((int16_t)(WIND_CreateCenteredTextSurface(map->windTask, MODS_ENTRY_LABEL, 64, 0xfddd, -4096, 0)));
#endif
    RefreshOptionHelp();
}

static void SetOptionRowTokens() {
    EasyOptionState *state = &(g_easyOptionState);
    constexpr int8_t dialogueTokens[4] = {6, 5, 8, 7};
    state->rowTokens[0][0] = 0;
    state->rowTokens[0][1] = dialogueTokens[state->optionValues[0]];
    state->rowTokens[0][2] = -1;
    state->rowTokens[1][0] = 1;
    state->rowTokens[1][1] = 9;
    state->rowTokens[1][2] = 10;
    state->rowTokens[2][0] = 2;
    state->rowTokens[2][1] = 11;
    state->rowTokens[2][2] = 12;
    state->rowTokens[3][0] = 3;
    state->rowTokens[3][1] = 13;
    state->rowTokens[3][2] = 14;
    state->optionCount = 4;
    state->binaryValueTokens[0] = 14;
    state->binaryValueTokens[1] = 13;
}

static void InitializeOptionValues() {
    EasyOptionState *state = &(g_easyOptionState);
    state->optionValues[0] = GetDialogueMode();
    state->optionValues[1] = SOND_GetSystemOutputMode() == 0;
    state->optionValues[2] = ((uint8_t)(GetAreaJumpEnabled())) == 0;
    state->optionValues[3] = GetDefaultTriggerLayout();
}

static void ApplyOptionValues() {
    EasyOptionState *state = &(g_easyOptionState);
    SetDialogueMode(state->optionValues[0]);
    SOND_SetSystemOutputMode(state->optionValues[1] == 0);
    SetAreaJumpEnabled(state->optionValues[2] == 0);
    SetDefaultTriggerLayout(state->optionValues[3]);
}

static void HandleOptionInput() {
    EasyOptionState *state = &(g_easyOptionState);
    const uint16_t repeated = PADC_GetInput(state->input)->repeatedPresses;
    const uint16_t pressed = PADC_GetInput(state->input)->pressedPriority;
    const int8_t previousOption = state->selectedOption;
    const int8_t previousValue = state->selectedValue;
#if SHENMUE_DC_MODS
    if (ModsMenu_IsOpen()) {
        ModsMenu_Update(pressed, repeated);
        return;
    }
    {
        int selected = ModsMenu_EntrySelected();
        if (ModsMenu_HandleOption(state->selectedOption == 3, pressed, repeated)) {
            if (selected != ModsMenu_EntrySelected())
                RefreshOptionHelp();
            return;
        }
    }
#endif
    state->selectedValue = state->optionValues[state->selectedOption];
    if (pressed & 0x600U) {
        state->state = 4;
        ApplyOptionValues();
        sondExecuteAICACommand(0x900ab, 0, 0);
    } else if (repeated & 0x3000U) {
        if (repeated & 0x1000U)
            state->selectedOption = ESOP_MAX_I8(0, state->selectedOption - 1);
        else if (repeated & 0x2000U)
            state->selectedOption = ESOP_MIN_I8(3, state->selectedOption + 1);

        state->selectedValue = state->optionValues[state->selectedOption];
    } else if (repeated & 0xc000U) {
        if (repeated & 0x4000U)
            state->selectedValue = ESOP_MAX_I8(0, state->selectedValue - 1);
        else if (repeated & 0x8000U)
            state->selectedValue = ESOP_MIN_I8(state->selectedOption ? 1 : 3, state->selectedValue + 1);

        state->optionValues[state->selectedOption] = state->selectedValue;
    }
    if (previousOption != state->selectedOption || previousValue != state->selectedValue) {
        SetOptionRowTokens();
        RefreshOptionHelp();
        sondExecuteAICACommand(0x200ab, 0, 0);
    }
}

static void DrawOptionToken(int8_t token, float x, float y) {
    EasyOptionState *state = &(g_easyOptionState);
    ScreenSpaceParams *sprite = &(state->sprite);
    sprite->halfScreenX = x;
    sprite->halfScreenY = y;
    sprite->scaledWidth = ((int16_t)(64 << optionWidthShifts[token]));
    sprite->pvrSurfaceIndex = state->labels[token];
    if (sprite->pvrSurfaceIndex != -1)
        AdjustScreenSpaceWithParams_0(&(*sprite), 0);
}

static void DrawOptionRow(const int8_t *tokens, const Vector2 *position) {
    DrawOptionToken(tokens[0], position->x, position->y);
    DrawOptionToken(tokens[1], position->x + (tokens[2] == -1 ? 300.0f : 200.0f), position->y);
    if (tokens[2] != -1)
        DrawOptionToken(tokens[2], position->x + 400.0f, position->y);
}

static void DrawOptionArrow(int16_t x, int16_t y, bool left) {
    const float offset = left ? 16.0f : -16.0f;
    const uint32_t colour = (((uint32_t)(g_easyOptionState.pulse + 51)) << 16) | 0xbf000000U;
    NJS_POLYGON_VTX vertices[3];
    vertices[0].x = ((float)(x)) + offset;
    vertices[0].y = ((float)(y)) - 16.0f;
    vertices[0].z = 103.0f;
    vertices[0].col = colour;
    vertices[1].x = ((float)(x)) + offset;
    vertices[1].y = ((float)(y)) + 16.0f;
    vertices[1].z = 103.0f;
    vertices[1].col = colour;
    vertices[2].x = ((float)(x)) - offset;
    vertices[2].y = ((float)(y));
    vertices[2].z = 103.0f;
    vertices[2].col = colour;
#if defined(SHENMUE_S1_SHC)
    DrawTranslucentScreenPolygon(3, vertices);
#else
    njDrawPolygon(vertices, 3, 1);
#endif
}

static void DrawOptionFrame(const Vector2 *position, float width, float height, bool selected);

static void DrawOptions() {
    Vector2 position;
    int32_t tokenRow;
    int8_t lastRow[3];
    int32_t value;
    int32_t row;
    EasyOptionState *state = &(g_easyOptionState);
    state->pulse = ((int16_t)(state->pulse + state->pulseStep));
    if (state->pulse <= 32)
        state->pulseStep = 2;
    else if (state->pulse >= 80)
        state->pulseStep = -2;
    position.x = state->position.x;
    position.y = state->position.y;
    for (tokenRow = 0; tokenRow < 4; ++tokenRow) {
        DrawOptionRow(state->rowTokens[tokenRow], &position);
        position.y += 44.0f;
    }
    position.y -= 4.0f;
    lastRow[0] = ((int8_t)(state->optionCount));
    lastRow[1] = state->binaryValueTokens[0];
    lastRow[2] = state->binaryValueTokens[1];
    DrawOptionRow(lastRow, &position);
    state->sprite.halfScreenX = state->position.x + 184.0f;
    state->sprite.halfScreenY = state->position.y + 236.0f;
    state->sprite.scaledWidth = 512;
    state->sprite.pvrSurfaceIndex = state->helpSurfaces[0];
    if (state->sprite.pvrSurfaceIndex != -1)
        AdjustScreenSpaceWithParams_0(&state->sprite, 0);
    state->sprite.pvrSurfaceIndex = state->helpSurfaces[1];
    state->sprite.halfScreenY += 40.0f;
    if (state->sprite.pvrSurfaceIndex != -1)
        AdjustScreenSpaceWithParams_0(&state->sprite, 0);
    position.x = state->sprite.halfScreenX;
    position.y = state->position.y + 256.0f;
    DrawOptionFrame(&position, 568.0f, 120.0f, false);
    position.x = state->position.x;
    position.y = state->position.y;
    DrawOptionFrame(&position, 200.0f, 40.0f, state->selectedOption == 0);
    position.x += 300.0f;
    DrawOptionFrame(&position, 240.0f, 40.0f, true);
    if (state->optionValues[0])
        DrawOptionArrow(((int16_t)(position.x - 148.0f)), ((int16_t)(position.y)), true);
    if (state->optionValues[0] != 3)
        DrawOptionArrow(((int16_t)(position.x + 148.0f)), ((int16_t)(position.y)), false);
    position.x = state->position.x;
    position.y = state->position.y + 152.0f;
    DrawOptionFrame(&position, 200.0f, 80.0f, state->selectedOption == 3
#if SHENMUE_DC_MODS
                    && !ModsMenu_EntrySelected()
#endif
    );
    for (value = 0; value < 2; ++value) {
        position.x = state->position.x + ((float)(value * 200)) + 200.0f;
        DrawOptionFrame(&position, 136.0f, 80.0f, state->optionValues[3] == value);
    }
    optionButtons.depthOrScale = state->sprite.depthOrScale;
    optionButtons.pvrSurfaceIndex = 296;
    optionButtons.halfScreenY = state->position.y + 132.0f;
    optionButtons.halfScreenX = state->position.x + 152.0f;
    DrawIconSprite(&optionButtons, 0xff000000U);
    optionButtons.halfScreenX += 200.0f;
    DrawIconSprite(&optionButtons, 0xff000000U);
    optionButtons.pvrSurfaceIndex = 297;
    optionButtons.halfScreenY += 40.0f;
    optionButtons.halfScreenX = state->position.x + 152.0f;
    DrawIconSprite(&optionButtons, 0xff000000U);
    optionButtons.halfScreenX += 200.0f;
    DrawIconSprite(&optionButtons, 0xff000000U);
    for (row = 1; row < 3; ++row) {
        int32_t value;
        position.x = state->position.x;
        position.y = state->position.y + ((float)(row * 44));
        DrawOptionFrame(&position, 200.0f, 40.0f, state->selectedOption == row);
        for (value = 0; value < 2; ++value) {
            position.x = state->position.x + ((float)(value * 200)) + 200.0f;
            DrawOptionFrame(&position, 136.0f, 40.0f, state->optionValues[row] == value);
        }
    }
#if SHENMUE_DC_MODS
    position.x = state->position.x + 184.0f;
    position.y = state->position.y + 342.0f;
    DrawOptionFrame(&position, 200.0f, 40.0f, ModsMenu_EntrySelected());
    state->sprite.halfScreenX = position.x;
    state->sprite.halfScreenY = position.y;
    state->sprite.scaledWidth = 64;
    state->sprite.pvrSurfaceIndex = modsLabel;
    if (state->sprite.pvrSurfaceIndex != -1)
        AdjustScreenSpaceWithParams_0(&state->sprite, 0);
#endif
    DrawMiddleOfScreenStretchedAdjusted(0x76000000U, 0.0f);
}

void SetupESOP(TaskData *taskData) {
    EasyOptionState *state = &(g_easyOptionState);
    size_t index;
    state->input = nullptr;
    state->input = AllocateClearedPADCEntry();
    state->pulse = 32;
    state->pulseStep = 2;
    state->selectedOption = 0;
    state->selectedValue = 0;
    state->embeddedOwner = 0;
    state->state = 0;
    state->visible = 0;
    for (index = 0; index < sizeof(state->labels) / sizeof(state->labels[0]); ++index)
        state->labels[index] = -1;
    for (index = 0; index < sizeof(state->helpSurfaces) / sizeof(state->helpSurfaces[0]); ++index)
        state->helpSurfaces[index] = -1;
    state->position.x = -50.0f;
    state->position.y = 100.0f;
    state->position.speed = 1.0f;
    state->position.retained0c = 0.0f;
    state->position.depth = 3.0f;
    state->position.retained16 = 4;
    state->sprite.halfScreenX = -50.0f;
    state->sprite.positionScaleX = 1.0f;
    state->sprite.positionScaleY = state->sprite.positionScaleX;
    state->sprite.depthOrScale = 5.0f;
    state->sprite.flags14 = 0;
    state->sprite.angle = 0;
    state->sprite.scaledWidth = 256;
    state->sprite.scaledHeight = 32;
    state->sprite.alignmentType = 5;
    optionButtons.scaledWidth = 32;
    optionButtons.scaledHeight = 32;
    optionButtons.positionScaleX = 1.0f;
    optionButtons.positionScaleY = 1.0f;
    optionButtons.depthOrScale = 5.0f;
    optionButtons.alignmentType = 5;
    optionButtons.angle = 0;
    optionButtons.flags14 = 0;
    optionButtons.halfScreenX = 0.0f;
    optionButtons.halfScreenY = 0.0f;
    optionButtons.pvrSurfaceIndex = 0;
    HLib_SetCurrentTaskMainCallback(UP_InitEasyOption_ESOP_Callback);
}

static void FreeOptionSurface(int16_t *surface) {
    if ((*surface) != -1)
        ReleaseSpriteTexture((*surface));
    (*surface) = -1;
}

static void DrawOptionFrame(const Vector2 *position, float width, float height, bool selected) {
#if MATCHING
    volatile uint32_t fill;
    volatile uint32_t border;
#else
    uint32_t fill;
    uint32_t border;
#endif
    if (selected) {
        fill = (((uint32_t)(g_easyOptionState.pulse)) << 16) | 0xbf000000U;
        border = 0xff650000U;
    } else {
        border = 0xff000065U;
        fill = 0xbf000020U;
    }
    DrawBorderedRectangle(position->x, position->y, 3.0f, fill, border, ((int32_t)(width)), ((int32_t)(height)));
}

void UP_InitEasyOption_ESOP_Callback(TaskData *taskData) {
    EasyOptionState *state = &(g_easyOptionState);
    if (!(g_pauseActiveState & 2U)) {
        switch (state->state) {
        case 1:
            HUD_SetDefaultPromptsSuppressed(1);
            if (state->input && !PADC_IsEntryCaptured(state->input))
                state->previousInput = shenUpdateInputsInto(state->input);
            state->previousHelpToken = ((uint8_t)(UI_GetDefaultHelp(1)));
            UI_SetDefaultHelp(12, 0);
            state->state = 2;
            state->visible = 1;
            state->position.x = -640.0f;
            state->position.y = 65.0f;
#if SHENMUE_DC_MODS
            ModsMenu_ResetEntry();
#endif
            InitializeOptionValues();
            state->selectedValue = state->optionValues[state->selectedOption];
            SetOptionRowTokens();
            AllocateOptionLabels();
            if (!state->embeddedOwner) {
                state->previousSicnState = ((uint16_t)(UI_SICNQuery(0)));
                state->previousSicnPolicy = ((uint8_t)(UI_SICNQuery(1)));
                state->previousSicnActive = ((uint8_t)(UI_SICNQuery(2)));
                if (state->previousSicnActive)
                    SICN_SetUiStateBits(39, 1);
                else
                    EnqueueSICN(39, 1);
            }
            break;
        case 2:
            if (UI_IconSlideIn(&state->position, 135.0f))
                state->state = 3;

            break;
        case 3:
            HandleOptionInput();
            break;
        case 4:
            if (UI_IconSlideOut(&state->position, -640.0f)) {
                state->state = 0;
                if (state->previousInput && PADC_IsEntryCaptured(state->input))
                    shenUpdateInputsInto(state->previousInput);
                state->visible = 0;
                FreeOptionHelp();
                FreeOptionLabels();
                if (state->embeddedOwner) {
                    g_sleepSaveTrainingWork.u.control.requested = 1;
                    g_sleepSaveTrainingWork.u.control.scriptResult = 0;
                }
                if (!state->embeddedOwner) {
                    if (state->previousSicnActive)
                        SICN_SetUiStateBits(state->previousSicnState, state->previousSicnPolicy);
                    else
                        UI_SICNClearAll();
                    HUD_SetDefaultPromptsSuppressed(0);
                }
                UI_SetDefaultHelp(((int8_t)(state->previousHelpToken)), 0);
            }

            break;
        }
    }
#if SHENMUE_DC_MODS
    if (state->visible && ModsMenu_IsOpen())
        ModsMenu_Draw();
    else
#endif
    if (state->visible)
        DrawOptions();
}
#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S1) && (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const char kEasyOptionFileLabels[10][40] = {"\xb2\xb8\xc5\xc4\xcf\xb0\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1\x20\x31\x39\x38\x37"
                                                            "\xa1\xbf\x20\x34\xa1\xbf\x20\x38\x20\x20\x20\x20\x39\xa1\xa7\x31\x38",
    "\xa3\xc8\xa3\xcf\xa3\xd3\xa3\xd4\xa3\xc5\xa3\xcc\xa1\xa1\x20\x31\x39\x38\x38"
    "\xa1\xbf\x20\x31\xa1\xbf\x32\x38\x20\x20\x20\x32\x39\xa1\xa7\x33\x32",
    "\xca\xb8\xc9\xf0\xc9\xc0\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1\x20\x31\x39\x38\x39"
    "\xa1\xbf\x20\x35\xa1\xbf\x31\x31\x20\x20\x20\x34\x35\xa1\xa7\x32\x34",
    "\xbd\xa8\xb1\xcd\xa4\xce\xc9\xf4\xb2\xb0\xa1\xa1\xa1\xa1\x20\x31\x39\x39\x30"
    "\xa1\xbf\x20\x39\xa1\xbf\x32\x32\x20\x20\x20\x35\x38\xa1\xa7\x35\x39",
    "\xa5\xec\xa5\xf3\xa4\xce\xa5\xa2\xa5\xb8\xa5\xc8\xa1\xa1\x20\x31\x39\x39\x31"
    "\xa1\xbf\x20\x32\xa1\xbf\x20\x31\x20\x20\x20\x36\x37\xa1\xa7\x30\x34",
    "\xcc\xda\xc4\xc2\xbd\xc9\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1\x20\x31\x39\x39\x32"
    "\xa1\xbf\x20\x34\xa1\xbf\x31\x35\x20\x20\x20\x38\x31\xa1\xa7\x34\x31",
    "\xc2\xe7\xc5\xc4\xb6\xe8\xc2\xe7\xc4\xbb\xb5\xef\xa1\xa1\x20\x31\x39\x39\x33"
    "\xa1\xbf\x20\x36\xa1\xbf\x32\x36\x20\x20\x20\x39\x38\xa1\xa7\x31\x31",
    "\xb6\xe5\xce\xb6\xbe\xeb\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1\x20\x31\x39\x39\x34"
    "\xa1\xbf\x20\x38\xa1\xbf\x33\x31\x20\x20\x31\x32\x33\xa1\xa7\x32\x32",
    "\xa5\xef\xa5\xf3\xa5\xc1\xa5\xe3\xa5\xa4\xa1\xa1\xa1\xa1\x20\x31\x39\x39\x35"
    "\xa1\xbf\x31\x30\xa1\xbf\x20\x35\x20\x20\x33\x32\x31\xa1\xa7\x33\x33",
    "\xa5\xa2\xa5\xd0\xa5\xc7\xa5\xa3\xa1\xbc\xa5\xf3\xa1\xa1\x20\x31\x39\x39\x36"
    "\xa1\xbf\x31\x32\xa1\xbf\x20\x38\x20\x20\x37\x38\x39\xa1\xa7\x34\x34"};
#endif
