#include "common/types_dc.h"
#include "shenmue_dc.h"
#include "s1/ui_help_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/wzog_training_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/font_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/task/paus_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"
#include <string.h>

HelpPageStorage g_helpPages = SHEN_ZERO;
int32_t g_helpSpriteSurfaces[18] = {0};
uint8_t g_helpClosing = 0;
uint8_t g_helpOverlayState = 0;
uint8_t g_helpTransitionCommand = 0;
int8_t g_helpOnScreenCount = 0;
int8_t g_helpRestoreFrames = 0;
uint8_t g_helpAnimationFrame = 0;
uint8_t g_helpRetryId = 0;
uint16_t g_helpAlphaStep = 0;
int16_t g_helpAlpha = 0;
uint8_t g_moveListFontLoaded = 0;

static int16_t *HelpSurface(int32_t index) {
    return ((int16_t *)(((SHEN_BYTE *)(&g_helpPages)) + 0x24 + index * 2));
}

void UI_HELPDrawColouredIcon(const ScreenSpaceParams *params, uint32_t colour);

void UI_HELPDrawColouredIcon(const ScreenSpaceParams *params, uint32_t colour) {
    AdjustScreenSpaceWithParams(params, (colour & 0x00ffffffU) | 0xff000000U, 0);
}

bool WZOG_IsHelpBlocked() {
    return g_movesMenuState == 8 || g_moveListFontLoaded != 0;
}

bool UI_HELPCanOpen() {
    return !WZOG_IsHelpBlocked() && (!(g_helpIconFlags & 1U) || g_helpButtonId == 4 || g_helpButtonId == 5);
}

void SCNT_RestartSubtitleAllocation(Task *scenario) {
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    work->dialogue.surfaceAllocationDelay = 1;
}

void UI_HELPSelectFont(uint8_t restore) {
    switch ((int8_t)(g_defaultHelpTokenId)) {
    case 20:
    case 49:
    case 79:
    case 97:
        if (restore)
            WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, 0);
        else
            WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, 1);
        break;
    case 10:
    case 14:
    case 33:
    case 34:
    case 35:
    case 36:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
        LoadFont(restore ? "WAZA.FON" : "DC_KANJI.FON");
        break;
    default:
        LoadFont("DC_KANJI.FON");
        WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, 1);
        break;
    }
}

void UI_HELPMapTrialToken() {
    if (GetAreaJumpEnabled() && g_defaultHelpTokenId < 52)
        g_defaultHelpTokenId = kTrialHelpTokenMap[g_defaultHelpTokenId];
}

void Queue_HP_SetUpHelpIcon() {
    int8_t index;
    g_helpClosing = 0;
    g_helpOverlayState = 0;
    g_helpTransitionCommand = 0;
    g_defaultHelpTokenId = 0;
    g_helpButtonId = 0;
    g_helpOnScreenCount = 0;
    g_helpRestoreFrames = 0;
    g_helpIconFlags = 0;
    g_helpAnimationFrame = 0;
    for (index = 0; index < 2; ++index)
        g_helpSpriteSurfaces[index] = -1;
    for (index = 0; index < 20; ++index)
        g_helpPageSurfaces[index] = -1;
    HLib_EnqueueTaskWithoutParameter(UI_HELPInitCallback, 15, 0);
    g_helpRetryId = 127;
}

void UI_HELPInitCallback(TaskData * unused) {
    ScreenSpaceParams *button;
    ScreenSpaceParams *page = &(g_helpPageSprite);
    page->flags14 = 0;
    page->halfScreenX = 328.0f;
    page->scaledWidth = 1024;
    page->scaledHeight = 32;
    page->positionScaleX = 1.0f;
    page->positionScaleY = 1.0f;
    page->angle = 0;
    page->depthOrScale = 12.0f;
    page->alignmentType = 5;
    button = &(g_helpButtonSprite);
    button->pvrSurfaceIndex = 37;
    button->flags14 = 0;
    button->halfScreenX = 96.0f;
    button->scaledWidth = 32;
    button->scaledHeight = 32;
    button->positionScaleX = 1.2f;
    button->positionScaleY = 1.2f;
    button->angle = 0;
    button->depthOrScale = 13.0f;
    button->alignmentType = 5;
    HLib_SetCurrentTaskMainCallback(UI_HELPCallback);
}

void LoadRetrySprite(uint8_t sprite) {
    if (g_helpRetryId == sprite)
        return;
    if (sprite > 15)
        sprite = 14;
    g_helpRetryId = sprite;
    if (sprite != 8 && sprite != 14)
        UI_HELPLoadTextureFile(kHelpRetryFiles[sprite], HELP_FILE_RETRY, g_helpSpriteSurfaces);
    {
const char *const common = sprite == 14 ? (GetAreaJumpEnabled() ? "TNRETRY1.SPR" : "TNRETRY0.SPR") : "SWMOJICG.SPR";
    UI_HELPLoadTextureFile(common, HELP_FILE_COMMON, g_helpSpriteSurfaces + 3);
    g_helpSpriteSurfaces[8] = 0;
    g_helpSpriteSurfaces[9] = 0;
    g_helpSpriteSurfaces[10] = 0;
    if (!sprite)
        UI_HELPLoadTextureFile("SWFREBTL.SPR", HELP_FILE_BATTLE, g_helpSpriteSurfaces + 11);
    else if (sprite == 3 || sprite == 7 || sprite == 8)
        UI_HELPLoadTextureFile("SWBQTECG.SPR", HELP_FILE_QTE, g_helpSpriteSurfaces + 13);
    g_helpAnimationFrame = 0;

}
}

void shenLoadSprite(int8_t transition, uint8_t fadeTicks, uint8_t button) {
    int8_t index;
    const char *filename;
    int32_t size;
    void *data;
    if (!fadeTicks)
        g_helpAlphaStep = 256;
    else
        g_helpAlphaStep = 256 / fadeTicks;
    g_helpButtonId = button;
    g_helpTransitionCommand = ((uint8_t)(transition));
    g_helpIconFlags |= 1U;
    if (g_helpRetryId != 14 || g_helpButtonId == 4 || g_helpButtonId == 5)
        return;
    for (index = 0; index < 3; ++index) {
        if (g_helpSpriteSurfaces[index + 8])
            ReleaseSpriteTexture(g_helpSpriteSurfaces[index + 8]);
        g_helpSpriteSurfaces[index + 8] = 0;
    }
    filename = "TNGMOV00.SPR";
    if (GetAreaJumpEnabled()) {
        if (g_helpButtonId == 1)
            filename = "TNGMOV01.SPR";
        else if (g_helpButtonId == 2)
            filename = "TNTMOV01.SPR";
        else if (g_helpButtonId == 3)
            filename = "TNCHILDM.SPR";
    } else {
        if (g_helpButtonId == 1)
            filename = "TNGMOV00.SPR";
        else if (g_helpButtonId == 2)
            filename = "TNTMOV00.SPR";
        else if (g_helpButtonId == 3)
            filename = "TNADULTM.SPR";
    }
    size = ((int32_t)(shenOpenFile("sprite", filename)));
    data = HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(HELP_FILE_COMMON));
    shenLoadFile("sprite", filename, data, size);
    LoadSpriteTextureListSized(data, size, g_helpSpriteSurfaces + 8);
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
}

void UI_HELPCallback(TaskData * unused) {
    switch (g_helpOverlayState) {
    case 0:
        if (UI_HELPCanOpen() && (g_pauseActiveState & 2U)) {
            UI_HELPSelectFont(0);
            g_helpOverlayState = 1;
            g_pauseActiveState |= 0x10U;
            g_currentHelpTokenId = g_defaultHelpTokenId;
            if ((g_defaultHelpTokenId == 0 || g_defaultHelpTokenId == 39 || g_defaultHelpTokenId == 44) && !SCEN_IsActiveRuntimeObjectReady())
                g_defaultHelpTokenId = GetDialogueMode() ? 43 : 50;
            if ((g_defaultHelpTokenId == 22 || g_defaultHelpTokenId == 37) && g_sceneId == 80)
                g_defaultHelpTokenId = 51;
            UI_HELPMapTrialToken();
        }
        break;
    case 1: {
        int32_t index;
        for (index = ((int16_t)(g_currentHelpIconState)); index < 20; ++index) {
            int16_t *surface = HelpSurface(index);
            if ((*surface) != -1) {
                ReleaseSpriteTexture((*surface));
                (*surface) = -1;
            }
        }
        g_currentHelpIconState = 0xffffU;
        { int32_t index = 0;
for (; index < 20; ++index) {
            int16_t length;
            const char *const text = kHelpPages[((int8_t)(g_defaultHelpTokenId))][index];
            length = ((int16_t)(((int32_t)(((float)(strlen(text))) / 2.0f - 1.0f))));
            {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            g_helpPageSurfaces[index] =
                ((int16_t)(WIND_CreateTextSurface(control->windTask, text, kHelpTextWidths[length], 0xffffU, ((int16_t)(0xf000U)), 1, 0)));
        
}
}
}
        g_currentHelpIconState = 0;
        g_helpOverlayState = 3;
        g_helpIconFlags |= 0x80U;
        g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount + 1));
        break;
    }
    case 2:
        g_helpOnScreenCount = 0;
        g_helpOverlayState = 0;
        break;
    case 3:
        if (!(g_pauseActiveState & 2U) || (g_pauseActiveState & 0x20U)) {
            UI_HELPSelectFont(1);
            g_helpOverlayState = 4;
            g_helpRestoreFrames = 4;
            {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            SCNT_RestartSubtitleAllocation(control->scenarioTask);
        
}
}
        break;
    case 4:
        g_helpRestoreFrames = ((int8_t)(g_helpRestoreFrames - 1));
        if (g_helpRestoreFrames < 0) {
            g_helpOverlayState = 0;
            g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount - 1));
            if (g_helpOnScreenCount < 0)
                g_helpOnScreenCount = 0;
            g_helpIconFlags &= 0x7fU;
            g_defaultHelpTokenId = g_currentHelpTokenId;
        }
        break;
    case 5:
        g_helpOverlayState = 0;
        g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount + 1));
        break;
    case 7:
        g_helpOverlayState = 0;
        break;
    }
    if (g_helpTransitionCommand == 5) {
        g_helpClosing = 0;
        g_helpAlpha = 0;
        g_helpTransitionCommand = 0;
        g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount + 1));
    } else if (g_helpTransitionCommand == 7) {
        g_helpClosing = 1;
        g_helpAlpha = 255;
        g_helpTransitionCommand = 0;
    }
    if ((g_pauseActiveState & 0x22U) != 2U && ((int16_t)(g_currentHelpIconState)) >= 0 && g_helpOverlayState == 4 && ((int16_t)(g_currentHelpIconState)) < 20) {
        int32_t index;
        const int32_t first = ((int16_t)(g_currentHelpIconState));
        for (index = first; index < first + 5; ++index) {
            int16_t *surface = HelpSurface(index);
            if ((*surface) != -1) {
                ReleaseSpriteTexture((*surface));
                (*surface) = -1;
            }
        }
        g_currentHelpIconState = ((uint16_t)(g_currentHelpIconState + 5));
    }
    if ((g_helpIconFlags & 0x81U) == 1U) {
        if (!g_helpClosing) {
            g_helpAlpha = ((int16_t)(g_helpAlpha + ((int16_t)(g_helpAlphaStep))));
            if (g_helpAlpha > 255)
                g_helpAlpha = 255;
        } else {
            g_helpAlpha = ((int16_t)(g_helpAlpha - ((int16_t)(g_helpAlphaStep))));
            if (g_helpAlpha < 0) {
                g_helpAlpha = 0;
                g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount - 1));
                if (g_helpOnScreenCount < 0)
                    g_helpOnScreenCount = 0;
                g_helpIconFlags &= 0xfeU;
            }
        }
        ++g_helpAnimationFrame;
    }
    if (g_helpOnScreenCount) {
        if ((g_helpIconFlags & 1U) && ((g_helpButtonId != 4 && g_helpButtonId != 5) || g_helpOverlayState != 3))
            SubmitRenderCallback(UI_HELPDrawRetry, nullptr);
        else if (g_helpOverlayState == 3)
            SubmitRenderCallback(UI_HELPDrawPage, nullptr);
    }
}

void UI_HELPDrawMarkers() {
    ScreenSpaceFillParams marker;
    marker.scaledWidth = 10;
    marker.scaledHeight = 10;
    marker.positionScaleX = 1.0f;
    marker.positionScaleY = 1.0f;
    marker.angle = 0;
    marker.colour = 0xffff0000U;
    marker.maxExtent = 14.0f;
    if (g_defaultHelpTokenId == 51 || g_defaultHelpTokenId == 98) {
        marker.halfScreenX = g_defaultHelpTokenId == 51 ? 169.0f : 214.0f;
        marker.halfScreenY = u32AsFloat((uint32_t)(kHelpLayoutWords[6])) + 232.0f;
        AdjustScreenSpaceWithRenderFlags(&marker, 0);
        marker.halfScreenX += 24.0f;
        marker.halfScreenY = u32AsFloat((uint32_t)(kHelpLayoutWords[7])) + 232.0f;
        AdjustScreenSpaceWithRenderFlags(&marker, 0);
    } else {
        marker.halfScreenX = g_defaultHelpTokenId == 30 ? 319.5f : 343.5f;
        marker.halfScreenY = u32AsFloat((uint32_t)(kHelpLayoutWords[6])) + 244.0f;
        AdjustScreenSpaceWithRenderFlags(&marker, 0);
    }
}

#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_help_text_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"
#include "platform/dc/ninja_dc.h"
#include "s1/initialization_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/font_dc.h"
#include <mathf.h>
#include <string.h>

HelpTextWork g_helpTextWork = SHEN_ZERO;
uint8_t g_helpClosing = 0;
uint8_t g_helpOverlayState = 0;
uint8_t g_helpOverlayPageToken = 0;
int8_t g_helpOnScreenCount = 0;
int8_t g_helpRestoreFrames = 0;
int16_t g_helpAlpha = 0;
int16_t g_helpRetryFrames = 0;
int16_t g_helpRetryChoice = 0;
static constexpr int16_t helpRunWidths[40] = {64, 64, 64, 64, 128, 128, 128, 128, 128, 256, 256, 256, 256, 256, 256, 256, 256, 256, 512, 512, 512, 512, 512,
    512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 1024, 1024, 0, 0};
static constexpr int8_t helpColumnOffsets[4] = {0, 22, 36, 32};

static void AllocateHelpRun(int32_t index) {
    int16_t last;
    HelpTextWork *work = &(g_helpTextWork);
    work->text[work->length] = '\0';
    last = ((int16_t)(work->length - 1));
    work->lengths[index] = last;
    if (last >= 0) {
        const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        work->surfaces[index] = ((int16_t)(WIND_CreateTextSurface(map->windTask, work->text, helpRunWidths[last], 0xffff, -4096, 0, 0)));
    }
}

void UI_HELPMeasureText(const char *text) {
    HelpTextWork *work = &(g_helpTextWork);
    int32_t spaces = 0;
    char character = *text++;
    while (character) {
        if (character == '%' || character == '@') {
            if (character == '@')
                ++text;
            if (work->runLength)
                work->textWidth += helpRunWidths[work->runLength - 1];
            work->runLength = 0;
        } else if (character == '^') {
            ++text;
            spaces = 3;
        } else if (work->runLength < 36) {
            ++work->runLength;
        } else {
            work->textWidth += helpRunWidths[work->runLength - 1];
            work->runLength = 0;
        }
        if (spaces > 0) {
            character = ' ';
            --spaces;
        } else {
            character = *text++;
        }
    }
}

void UI_HELPFormatText(const char *text) {
    HelpTextWork *work = &(g_helpTextWork);
    int32_t spaces = 0;
    char character = *text++;
    while (character) {
        if (character == '%') {
            AllocateHelpRun(work->line + work->column);
            work->line = ((int8_t)(work->line + 2));
            work->tabs[work->line] = 0;
            work->length = 0;
            work->column = 0;
            work->columnOffset = 0;
        } else if (character == '@') {
            if (!work->column) {
                int16_t tab;
                if (work->length) {
                    AllocateHelpRun(work->line);
                    work->column = ((int8_t)(work->column + 1));
                    work->length = 0;
                }
                tab = ((int16_t)(*text++ - '0'));
                work->tabs[work->line + work->column] = tab;
                work->columnOffset = helpColumnOffsets[tab];
            } else {
                work->column = ((int8_t)(work->column + 1));
            }
        } else if (character == '^') {
            const char icon = *text++;
            if (work->iconCount <= 9) {
                HelpTextIcon *entry = &(work->icons[work->iconCount]);
                entry->line = ((int8_t)(work->line / 2));
                entry->column = ((int8_t)(work->length + work->columnOffset));
                switch (icon) {
                case 'A':
                    entry->id = 2;
                    break;
                case 'B':
                    entry->id = 3;
                    break;
                case 'C':
                    entry->id = 0;
                    break;
                case 'L':
                    entry->id = 6;
                    break;
                case 'N':
                    entry->id = 1;
                    break;
                case 'R':
                    entry->id = 7;
                    break;
                case 'S':
                    entry->id = 8;
                    work->text[work->length++] = ' ';
                    work->text[work->length++] = ' ';
                    break;
                case 'T':
                    entry->id = 10;
                    work->text[work->length++] = ' ';
                    work->text[work->length++] = ' ';
                    work->text[work->length++] = ' ';
                    break;
                case 'V':
                    entry->id = 9;
                    break;
                case 'W':
                    entry->id = g_playerStats.settingsFlags & 0x40U ? 7 : 6;
                    break;
                case 'X':
                    entry->id = 4;
                    break;
                case 'Y':
                    entry->id = 5;
                    break;
                case 'Z':
                    entry->id = g_playerStats.settingsFlags & 0x40U ? 6 : 7;
                    break;
                default:
                    entry->id = -1;
                    break;
                }
                if (entry->id >= 0)
                    ++work->iconCount;
            }
            spaces = 3;
        } else if (work->length < 36) {
            work->text[work->length++] = character;
        } else if (work->column) {
            work->column = ((int8_t)(work->column + 1));
        } else {
            AllocateHelpRun(work->line);
            work->text[0] = character;
            work->column = ((int8_t)(work->column + 1));
            work->length = 1;
            work->tabs[work->line + work->column] = 2;
            work->columnOffset = 36;
        }
        if (work->column > 1) {
            work->column = 1;
            while (*text != '%')
                ++text;
        }
        if (spaces > 0) {
            character = ' ';
            --spaces;
        } else {
            character = *text++;
        }
    }
}
static int32_t helpMaxTextWidth = 0;
static constexpr int16_t helpButtonIcons[11] = {298, 293, 264, 265, 268, 269, 296, 297, 294, 300, 301};
static constexpr uint32_t helpButtonColours[11] = {
    0xff0f0f0fU, 0xff0f0f0fU, 0xff3f0000U, 0xff00003fU, 0xff3f3f00U, 0xff003f00U, 0xbf000000U, 0xbf000000U, 0xff0f0f0fU, 0xff000000U, 0xff000000U};
static constexpr float helpFrameY[2][10] = {{56, 96, 136, 176, 216, 256, 296, 336, 376, 416}, {75, 115, 155, 195, 235, 275, 315, 355, 395, 320}};
static constexpr float helpFrameX[4] = {320, 165, 475, 210};
static constexpr int16_t helpFrameHeights[9] = {46, 86, 126, 166, 206, 246, 286, 326, 366};
static constexpr int16_t helpFrameWidths[3] = {600, 290, 380};
static constexpr uint32_t helpFrameColours[4] = {0x3b8c0000U, 0x3b00008cU, 0x3b008c00U, 0x3b8c8c00U};
static constexpr uint32_t helpBorderColours[4] = {0xffc04040U, 0xff4040c0U, 0xff40c040U, 0xffc0c040U};

static void DrawHelpFrame(int8_t side, int8_t colour, int8_t column, int8_t line, int8_t width, int8_t height) {
    ScreenSpaceFillParams edge;
    ScreenSpaceFillParams panel;
    panel.halfScreenX = helpFrameX[column];
    panel.halfScreenY = helpFrameY[side != 0][line];
    panel.scaledWidth = helpFrameWidths[width];
    panel.scaledHeight = helpFrameHeights[height];
    panel.positionScaleX = panel.positionScaleY = 1.0f;
    panel.angle = 0;
    panel.colour = helpFrameColours[colour];
    panel.maxExtent = 14.0f;

    edge.scaledWidth = ((int16_t)(panel.scaledWidth + 2));
    edge.scaledHeight = 2;
    edge.positionScaleX = edge.positionScaleY = 1.0f;
    edge.angle = 0;
    edge.colour = helpBorderColours[colour];
    edge.maxExtent = 14.0f;
    edge.halfScreenX = panel.halfScreenX;
    edge.halfScreenY = (panel.halfScreenY - ((float)(panel.scaledHeight)) * .5f) - 1.0f;
    AdjustScreenSpaceWithRenderFlags(&panel, 0);
    AdjustScreenSpaceWithRenderFlags(&edge, 0);
    edge.halfScreenY = ((float)(panel.scaledHeight)) * .5f + panel.halfScreenY + 1.0f;
    AdjustScreenSpaceWithRenderFlags(&edge, 0);
    edge.halfScreenX = (panel.halfScreenX - ((float)(panel.scaledWidth)) * .5f) - 1.0f;
    edge.halfScreenY = panel.halfScreenY;
    edge.scaledWidth = 2;
    edge.scaledHeight = ((int16_t)(panel.scaledHeight + 2));
    AdjustScreenSpaceWithRenderFlags(&edge, 0);
    edge.halfScreenX = ((float)(panel.scaledWidth)) * .5f + panel.halfScreenX + 1.0f;
    AdjustScreenSpaceWithRenderFlags(&edge, 0);
}

static void DrawHelpMarker(float x, float y, int8_t line) {
    ScreenSpaceFillParams marker;
    marker.scaledWidth = marker.scaledHeight = 10;
    marker.positionScaleX = marker.positionScaleY = 1.0f;
    marker.angle = 0;
    marker.colour = 0xffff0000U;
    marker.maxExtent = 17.0f;
    marker.halfScreenX = x + 18.0f;
    marker.halfScreenY = SHEN_FMA(40.0f, ((float)(line)), y) + 56.0f;
    AdjustScreenSpaceWithRenderFlags(&marker, 0);
}

#if SHENMUE_IS_S1
void UI_NoOp_0() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void UI_NoOp_8() {
}
#endif

static void DrawHelpPageFrames(uint8_t page) {
    switch (page) {
    case 0:
        DrawHelpFrame(1, 3, 1, 2, 1, 1);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(0, 0, 1, 6, 1, 2);
        DrawHelpFrame(1, 2, 2, 5, 1, 1);
        break;
    case 1:
        DrawHelpFrame(0, 2, 1, 5, 1, 2);
        DrawHelpFrame(1, 1, 2, 5, 1, 3);
        break;
    case 2:
        DrawHelpFrame(0, 2, 1, 4, 1, 2);
        DrawHelpFrame(1, 1, 2, 4, 1, 3);
        break;
    case 3:
        DrawHelpFrame(0, 2, 1, 6, 1, 0);
        break;
    case 4:
        DrawHelpFrame(0, 2, 0, 6, 0, 0);
        break;
    case 6:
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        DrawHelpFrame(1, 1, 2, 6, 1, 3);
        break;
    case 7:
        DrawHelpFrame(0, 0, 1, 5, 1, 0);
        DrawHelpFrame(0, 1, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 2, 7, 1, 0);
        break;
    case 8:
        DrawHelpFrame(0, 0, 1, 6, 1, 2);
        DrawHelpFrame(0, 2, 2, 6, 1, 2);
        break;
    case 9:
        DrawHelpFrame(0, 0, 1, 7, 1, 2);
        DrawHelpFrame(0, 2, 2, 7, 1, 2);
        break;
    case 10:
        DrawHelpFrame(1, 2, 0, 3, 0, 3);
        break;
    case 11:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(1, 2, 2, 4, 1, 1);
        break;
    case 12:
        DrawHelpFrame(0, 0, 1, 3, 1, 0);
        DrawHelpFrame(0, 2, 2, 3, 1, 0);
        break;
    case 13:
        DrawHelpFrame(1, 0, 1, 7, 1, 3);
        DrawHelpFrame(1, 1, 2, 6, 1, 1);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        break;
    case 14:
        DrawHelpFrame(0, 0, 1, 5, 1, 0);
        DrawHelpFrame(1, 2, 2, 6, 1, 3);
        DrawHelpFrame(0, 3, 1, 7, 1, 0);
        break;
    case 15:
        DrawHelpFrame(0, 0, 1, 5, 1, 2);
        DrawHelpFrame(1, 2, 2, 5, 1, 3);
        DrawHelpFrame(0, 3, 1, 8, 1, 0);
        break;
    case 17:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(1, 2, 2, 4, 1, 1);
        break;
    case 18:
        DrawHelpFrame(0, 1, 1, 5, 1, 2);
        DrawHelpFrame(0, 2, 2, 4, 1, 0);
        break;
    case 19:
        DrawHelpFrame(1, 0, 1, 5, 1, 3);
        DrawHelpFrame(0, 2, 2, 4, 1, 0);
        DrawHelpMarker(21.0f, 0.0f, 4);
        DrawHelpMarker(45.0f, 0.0f, 4);
        DrawHelpMarker(33.0f, -12.0f, 6);
        DrawHelpMarker(33.0f, 12.0f, 7);
        break;
    case 20:
        DrawHelpFrame(0, 0, 1, 3, 1, 2);
        DrawHelpFrame(1, 2, 2, 3, 1, 3);
        DrawHelpFrame(0, 3, 1, 6, 1, 0);
        break;
    case 22:
        DrawHelpFrame(0, 0, 1, 3, 1, 2);
        break;
    case 23:
        DrawHelpFrame(0, 0, 1, 3, 1, 2);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(1, 3, 1, 6, 1, 1);
        DrawHelpFrame(1, 2, 2, 6, 1, 1);
        break;
    case 24:
        DrawHelpFrame(0, 3, 1, 3, 1, 0);
        DrawHelpFrame(0, 2, 2, 3, 1, 0);
        break;
    case 25:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(1, 2, 2, 4, 1, 1);
        break;
    case 27:
        DrawHelpFrame(0, 2, 0, 6, 0, 0);
        break;
    case 28:
        DrawHelpFrame(1, 2, 2, 8, 1, 1);
        DrawHelpFrame(1, 0, 1, 8, 1, 1);
        break;
    case 29:
        DrawHelpFrame(0, 2, 1, 4, 1, 2);
        DrawHelpFrame(1, 1, 2, 4, 1, 3);
        break;
    case 31:
        DrawHelpFrame(0, 0, 1, 3, 1, 0);
        DrawHelpFrame(1, 2, 2, 3, 1, 1);
        break;
    case 32:
        DrawHelpFrame(0, 0, 1, 3, 1, 0);
        DrawHelpFrame(1, 2, 2, 3, 1, 1);
        break;
    case 33:
        DrawHelpFrame(0, 0, 1, 3, 1, 0);
        DrawHelpFrame(1, 2, 2, 3, 1, 1);
        break;
    case 34:
        DrawHelpFrame(0, 0, 1, 3, 1, 0);
        DrawHelpFrame(1, 2, 2, 3, 1, 1);
        break;
    case 35:
        DrawHelpFrame(0, 2, 0, 5, 0, 0);
        break;
    case 36:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        break;
    case 37:
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    case 38:
        DrawHelpFrame(0, 2, 0, 5, 0, 0);
        break;
    case 39:
        DrawHelpFrame(1, 0, 1, 2, 1, 1);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(0, 3, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    case 40:
        DrawHelpFrame(1, 0, 1, 2, 1, 1);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(0, 3, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    case 41:
        DrawHelpFrame(1, 0, 1, 2, 1, 1);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(0, 3, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    case 42:
        DrawHelpFrame(1, 0, 1, 2, 1, 1);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(0, 3, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    case 43:
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    case 47:
        DrawHelpFrame(1, 2, 0, 7, 0, 3);
        break;
    case 48:
        DrawHelpFrame(1, 0, 1, 2, 1, 1);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(0, 3, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    case 49:
        DrawHelpFrame(1, 0, 1, 2, 1, 1);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(0, 3, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    case 50:
        DrawHelpFrame(1, 0, 1, 2, 1, 1);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(0, 3, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    case 51:
        DrawHelpFrame(1, 0, 1, 7, 1, 3);
        DrawHelpFrame(1, 1, 2, 6, 1, 1);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        break;
    case 52:
        DrawHelpFrame(1, 0, 3, 4, 2, 1);
        break;
    case 53:
        DrawHelpFrame(1, 0, 0, 4, 0, 1);
        break;
    case 54:
        DrawHelpFrame(0, 2, 0, 5, 0, 2);
        break;
    case 55:
        DrawHelpFrame(0, 0, 1, 4, 1, 2);
        DrawHelpFrame(1, 2, 2, 4, 1, 3);
        DrawHelpFrame(0, 3, 1, 7, 1, 0);
        break;
    case 58:
        DrawHelpFrame(0, 0, 1, 3, 1, 0);
        DrawHelpFrame(0, 2, 2, 3, 1, 0);
        DrawHelpMarker(21.0f, 0.0f, 3);
        DrawHelpMarker(45.0f, 0.0f, 3);
        break;
    case 59:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(0, 2, 2, 4, 1, 0);
        break;
    case 60:
        DrawHelpFrame(1, 0, 1, 6, 1, 1);
        DrawHelpFrame(0, 2, 1, 9, 1, 0);
        DrawHelpFrame(1, 1, 2, 6, 1, 1);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        break;
    case 61:
        DrawHelpFrame(0, 0, 1, 6, 1, 0);
        DrawHelpFrame(0, 2, 2, 6, 1, 0);
        DrawHelpFrame(0, 3, 2, 8, 1, 0);
        break;
    case 62:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(0, 2, 2, 4, 1, 0);
        DrawHelpFrame(0, 3, 2, 6, 1, 0);
        break;
    case 63:
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    case 64:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(0, 2, 2, 4, 1, 0);
        DrawHelpFrame(0, 3, 2, 6, 1, 0);
        DrawHelpMarker(33.0f, -12.0f, 4);
        DrawHelpMarker(33.0f, 12.0f, 4);
        break;
    }
}

static bool HelpMenuBlocked() {
    const uint8_t state = g_wzogTraining.menuState;
    return state == 3 || state == 4 || state == 5 || state == 6 || state == 7 || state == 9;
}

static void SelectHelpFont(uint8_t restore) {
    switch (((int8_t)(g_currentHelpTokenId))) {
    case 19: {
        Task *task = g_mapControlTask;
        if (restore)
            WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(task)))->windTask, 0);
        else
            WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(task)))->windTask, 1);
        break;
    }
    case 10:
    case 13:
    case 31:
    case 32:
    case 33:
    case 34:
    case 51:
    case 60:
        if (restore)
            LoadFont("WAZA.FON");
        else
            LoadFont("DC_KANJI.FON");
        break;
    default:
        LoadFont("DC_KANJI.FON");
        WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, 1);
        break;
    }
}

static int16_t *HelpSurface(int32_t index) {
    return ((int16_t *)(((SHEN_BYTE *)(&g_helpTextWork)) + offsetof(HelpTextWork, surfaces) + index * 2));
}

void Queue_HP_SetUpHelpIcon() {
    int8_t surfaceIndex;
    int16_t *surface;
    g_helpClosing = 0;
    g_helpOverlayState = 0;
    g_helpTransitionCommand = 0;
    g_helpOverlayPageToken = 0;
    g_defaultHelpTokenId = 0;
    g_currentHelpTokenId = 0;
    g_helpButtonId = 0;
    g_helpOnScreenCount = 0;
    g_helpRestoreFrames = 0;
    g_helpIconFlags = 0;
    g_helpTransitionPending = 0;
    surface = g_helpTextWork.surfaces;
    for (surfaceIndex = 0; surfaceIndex < (int32_t)(sizeof(g_helpTextWork.surfaces) / sizeof(g_helpTextWork.surfaces[0])); ++surfaceIndex)
        *surface++ = -1;
    HLib_EnqueueTaskWithoutParameter(UI_HELPInitCallback, 15, 0);
    g_helpRetryId = 127;
    g_helpRetryFrames = 0;
    g_helpRetryChoice = 0;
    g_helpRetryPromptRequested = 0;
}

void UI_HELPInitCallback(TaskData *unused0) {
    ScreenSpaceParams *button;
    ScreenSpaceParams *page = &(g_helpTextWork.page);
    page->flags14 = 0;
    page->scaledWidth = 1024;
    page->scaledHeight = 32;
    page->positionScaleX = page->positionScaleY = 1.0f;
    page->angle = 0;
    page->depthOrScale = 15.0f;
    page->alignmentType = 4;
    button = &(g_helpTextWork.button);
    button->pvrSurfaceIndex = helpButtonIcons[0];
    button->flags14 = 0;
    button->scaledWidth = button->scaledHeight = 32;
    button->positionScaleX = button->positionScaleY = 1.2f;
    button->angle = 0;
    button->depthOrScale = 16.0f;
    button->alignmentType = 4;
    HLib_SetCurrentTaskMainCallback(UI_HELPCallback);
}

void UI_HELPCallback(TaskData *unused0) {
    switch (g_helpOverlayState) {
    case 0:
        if (!HelpMenuBlocked() && (!(g_helpIconFlags & 1U) || g_helpButtonId == 4 || g_helpButtonId == 5) && (g_pauseActiveState & 2U)) {
            uint8_t *count;
            SelectHelpFont(0);
            g_helpOverlayState = 1;
            g_defaultHelpTokenId = g_currentHelpTokenId;
            if ((g_currentHelpTokenId == 0 || g_currentHelpTokenId == 37 || g_currentHelpTokenId == 45 || g_currentHelpTokenId == 46) &&
                SCEN_IsHelpConversationAvailable())
                g_currentHelpTokenId = GetDialogueMode() ? 38 : 43;
            if (g_currentHelpTokenId == 21)
                g_currentHelpTokenId = 35;
            if (g_currentHelpTokenId != 36 && ((g_scenarioFunctionWork->u.flagBytes[1] & 0x40U) || SRCH_ExecuteCommand(6)))
                g_currentHelpTokenId = GetDialogueMode() ? 38 : 43;
            if (((int8_t)(g_currentHelpTokenId)) < 0 || g_currentHelpTokenId >= 65)
                g_currentHelpTokenId = 21;
            count = &(g_playerStats.pages.helpCounts[g_currentHelpTokenId]);
            if (++(*count) == 0)
                --(*count);
            g_helpOverlayPageToken = g_currentHelpTokenId;
        }
        break;
    case 1: {
        int32_t index;
        HelpTextWork *work;
        KMUINT32 total, largest;
        for (index = ((int16_t)(g_currentHelpIconState)); index < 20; ++index) {
            int16_t *surface = HelpSurface(index);
            if ((*surface) != -1) {
                ReleaseSpriteTexture((*surface));
                (*surface) = -1;
            }
        }
        work = &(g_helpTextWork);
        work->runLength = 0;
        work->textWidth = 0;
        UI_HELPMeasureText(helpPageText[g_helpOverlayPageToken]);
        if (helpMaxTextWidth < work->textWidth)
            helpMaxTextWidth = work->textWidth;
        kmGetFreeTextureMem(&total, &largest);
        if (largest && largest < ((uint32_t)(work->textWidth)) * 32U)
            g_helpOverlayPageToken = 21;
        g_currentHelpIconState = 0xffff;
        work->lengths[0] = 0;
        work->length = work->column = work->line = 0;
        work->iconCount = 0;
        work->columnOffset = helpColumnOffsets[0];
        UI_HELPFormatText(helpPageText[g_helpOverlayPageToken]);
        g_currentHelpIconState = 0;
        g_helpOverlayState = 3;
        g_helpIconFlags |= 0x80U;
        g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount + 1));
        break;
    }
    case 2:
        g_helpOnScreenCount = 0;
        g_helpOverlayState = 0;
        break;
    case 3:
        SEQ_Cleanup();
        if (!(g_pauseActiveState & 2U) || (g_pauseActiveState & 0x20U)) {
            SelectHelpFont(1);
            g_helpOverlayState = 4;
            g_helpRestoreFrames = 4;
        }
        break;
    case 4:
        g_helpRestoreFrames = ((int8_t)(g_helpRestoreFrames - 1));
        if (g_helpRestoreFrames < 0) {
            g_helpOverlayState = 0;
            g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount - 1));
            if (g_helpOnScreenCount < 0)
                g_helpOnScreenCount = 0;
            g_helpIconFlags &= 0x7fU;
            g_currentHelpTokenId = g_defaultHelpTokenId;
        }
        break;
    case 5:
        g_helpOverlayState = 0;
        g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount + 1));
        break;
    case 7:
        g_helpOverlayState = 0;
        break;
    }
    if (g_helpTransitionCommand == 5) {
        g_helpClosing = 0;
        g_helpAlpha = 0;
        g_helpTransitionCommand = 0;
        g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount + 1));
    } else if (g_helpTransitionCommand == 7) {
        g_helpClosing = 1;
        g_helpAlpha = 255;
        g_helpTransitionCommand = 0;
    }
    if ((g_pauseActiveState & 0x22U) != 2U && ((int16_t)(g_currentHelpIconState)) >= 0 && g_helpOverlayState == 4 && ((int16_t)(g_currentHelpIconState)) < 20) {
        int32_t index;
        const int16_t first = ((int16_t)(g_currentHelpIconState));
        for (index = first; index < first + 5; ++index) {
            int16_t *surface = HelpSurface(index);
            if ((*surface) != -1) {
                ReleaseSpriteTexture((*surface));
                (*surface) = -1;
            }
        }
        g_currentHelpIconState = ((uint16_t)(g_currentHelpIconState + 5));
    }
    if ((g_helpIconFlags & 0x81U) == 1U) {
        if (!g_helpClosing) {
            g_helpAlpha = ((int16_t)(g_helpAlpha + ((int16_t)(g_helpAlphaStep))));
            if (g_helpAlpha > 255)
                g_helpAlpha = 255;
        } else {
            g_helpAlpha = ((int16_t)(g_helpAlpha - ((int16_t)(g_helpAlphaStep))));
            if (g_helpAlpha < 0) {
                g_helpAlpha = 0;
                g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount - 1));
                if (g_helpOnScreenCount < 0)
                    g_helpOnScreenCount = 0;
                g_helpIconFlags &= 0xfeU;
                g_helpRetryPromptRequested = 0;
            }
        }
        ++g_helpTransitionPending;
    }
    if (g_helpOnScreenCount) {
        if ((g_helpIconFlags & 1U) && ((g_helpButtonId != 4 && g_helpButtonId != 5) || g_helpOverlayState != 3))
            SubmitRenderCallback(UI_HELPDrawRetry, nullptr);
        else if (g_helpOverlayState == 3 && !(g_pauseActiveState & 0x10U))
            SubmitRenderCallback(UI_HELPDrawPage, nullptr);
    }
}

void UI_HELPDrawRetry(void *unused0) {
    OriginalStrip strip;
    if (!g_framePresentationPermission)
        return;

    strip.flags = 0;
    strip.corner0 = 0xffffffffU;
    strip.vertexCount = 0;
    strip.normalizedY1 = strip.normalizedX2 = strip.normalizedY3 = 0.0f;
    strip.normalizedY2 = strip.normalizedX3 = 1.0f;
    strip.normalizedX1 = 0.0f;
    strip.flags |= 0x400U;
    if (g_helpButtonId == 0) {
        if (!(g_helpTransitionPending & 0x10U)) {
            AdjustAspectRatioMatrix(&strip, 5, 320, 256, 512, 96, 0);
            strip.normalizedY1 = 0.0f;
            strip.normalizedX2 = .4f;
            strip.normalizedY2 = 1.0f;
            strip.normalizedX3 = .6f;
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpIconSurfaces[0], 17.0f);
        }
        DrawMiddleOfScreenStretchedAdjusted(0xbf000000U, 7.0f);
        return;
    }
    strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
    switch (g_helpButtonId) {
    case 1:
    case 2: {
        const bool jump = GetAreaJumpEnabled() != 0;
        const int32_t size = jump ? 512 : g_helpButtonId == 1 ? 256 : 128;
        const int32_t x = jump ? 320 : 240;
        AdjustAspectRatioMatrix(&strip, 5, x, 240, size, size, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpIconSurfaces[0], 15.0f);
        if (size != 512) {
            AdjustAspectRatioMatrix(&strip, 5, 416, 240, 256, 256, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpIconSurfaces[1], 15.0f);
        }
        break;
    }
    case 3:
        if (!((uint8_t)(g_helpRetryPromptRequested))) {
            g_helpRetryFrames = 320;
            g_helpRetryChoice = 240;
        }
        AdjustAspectRatioMatrix(&strip, 5, g_helpRetryFrames, g_helpRetryChoice, 256, 256, 0);
        strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpIconSurfaces[0], 1.0f);
        break;
    case 4:
    case 5: {
        const bool jump = GetAreaJumpEnabled() != 0;
        const int32_t x = jump ? 260 : 288;
        const int32_t size = jump ? 256 : 128;
        AdjustAspectRatioMatrix(&strip, 5, x, 240, 64, 64, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpRetrySurfaces[g_helpButtonId == 4 ? 0 : 1], 15.0f);
        AdjustAspectRatioMatrix(&strip, 5, 360, 240, size, size, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpRetrySurfaces[2], 15.0f);
        break;
    }
    }
}

void UI_HELPDrawPage(void *unused0) {
    HelpTextWork *work;
    int32_t index;
    if (!g_framePresentationPermission)
        return;
    DrawMiddleOfScreenStretchedAdjusted(0x9f000000U, 13.0f);
    work = &(g_helpTextWork);
    for (index = 0; index < 20; ++index) {
        work->page.pvrSurfaceIndex = work->surfaces[index];
        if (work->surfaces[index] >= 0) {
            work->page.scaledWidth = helpRunWidths[work->lengths[index]];
            work->page.halfScreenX = SHEN_FMA(14.0f, ((float)(helpColumnOffsets[work->tabs[index]])), 16.0f);
            work->page.halfScreenY = SHEN_FMA(40.0f, ((float)(index / 2)), 56.0f);
            AdjustScreenSpaceWithParams_0(&work->page, 0);
        }
    }
    for (index = 0; index < work->iconCount; ++index) {
        const HelpTextIcon *icon = &(work->icons[index]);
        ScreenSpaceParams *button = &(work->button);
        button->halfScreenX = SHEN_FMA(14.0f, ((float)(icon->column)), 18.0f);
        button->halfScreenY = SHEN_FMA(40.0f, ((float)(icon->line)), 56.0f);
        button->depthOrScale = 16.0f;
        button->scaledWidth = button->scaledHeight = 32;
        button->positionScaleX = button->positionScaleY = 1.2f;
        button->angle = 0;
        if (icon->id == 8) {
            button->scaledWidth = button->scaledHeight = 64;
            button->positionScaleX = 1.0f;
            button->positionScaleY = .8f;
            button->halfScreenY += 5.0f;
        } else if (icon->id == 10) {
            button->scaledWidth = 128;
            button->scaledHeight = 64;
            button->positionScaleX = button->positionScaleY = .6f;
        }
        button->pvrSurfaceIndex = helpButtonIcons[icon->id];
        DrawIconSprite(&(*button), helpButtonColours[icon->id]);
    }
    DrawHelpPageFrames(g_helpOverlayPageToken);
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint8_t kTrialHelpTokenMap[52] = {56, 57, 58, 60, 61, 62, 63, 64, 67, 68, 69, 11, 12, 13, 14, 74, 75, 76, 77, 78, 79, 80, 22, 82, 83, 84,
    85, 86, 87, 65, 66, 59, 88, 70, 71, 72, 73, 81, 89, 91, 92, 93, 94, 95, 90, 52, 53, 54, 55, 97, 96, 98};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int16_t kHelpTextWidths[28] = {
    32, 64, 128, 128, 256, 256, 256, 256, 256, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 1024, 1024, 1024, 1024, 64, 128, 256, 512, 1024};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint32_t kHelpLayoutWords[123] = {0xc3300000U, 0xc3080000U, 0xc2c00000U, 0xc2600000U, 0xc1800000U,
    0x41c00000U, 0x42800000U, 0x42d00000U, 0x43100000U, 0x43380000U, 0xff0f0f0fU, 0xff0f0f0fU, 0xff3f0000U, 0xff00003fU, 0xff3f3f00U, 0xff003f00U, 0xbf000000U,
    0xbf000000U, 0xff0f0f0fU, 0xff000000U, 0xff003f00U, 0xff000000U, 0xff000000U, 0xff000000U, 0x1e0025U, 0x130012U, 0x180017U, 0x240023U, 0x270020U, 0x2c006cU,
    0x1b001bU, 0x43580000U, 0x43580000U, 0x43600000U, 0x43600000U, 0x43600000U, 0x43600000U, 0x43580000U, 0x43600000U, 0x43600000U, 0x43660000U, 0x43680000U,
    0x43600000U, 0x43600000U, 0x43600000U, 0x43600000U, 0x0U, 0x43a00000U, 0x43900000U, 0x43a00000U, 0x438e0000U, 0x43a00000U, 0x43a00000U, 0x43a00000U,
    0x43a00000U, 0x43a00000U, 0x43a00000U, 0x43a00000U, 0x43a00000U, 0x43a00000U, 0x43a00000U, 0x43a00000U, 0x43080000U, 0x42f00000U, 0x42f00000U, 0x42f00000U,
    0x43000000U, 0x43000000U, 0x43080000U, 0x43000000U, 0x43000000U, 0x42f00000U, 0x42f00000U, 0x43000000U, 0x43000000U, 0x43000000U, 0x43000000U, 0x42600000U,
    0x42c00000U, 0x43080000U, 0x43300000U, 0x43580000U, 0x43800000U, 0x43940000U, 0x43a80000U, 0x43bc0000U, 0x43d00000U, 0x42960000U, 0x42e60000U, 0x431b0000U,
    0x43430000U, 0x436b0000U, 0x43898000U, 0x439d8000U, 0x43b18000U, 0x43c58000U, 0x43a00000U, 0x43250000U, 0x43ed8000U, 0x56002eU, 0xa6007eU, 0xf600ceU,
    0x146011eU, 0x244016eU, 0x122U, 0x3b8c0000U, 0x3b00008cU, 0x3b008c00U, 0x3b8c8c00U, 0xffc04040U, 0xff4040c0U, 0xff40c040U, 0xffc0c040U, 0x0U, 0x42c00000U,
    0x43200000U, 0x43900000U, 0x44080000U, 0x0U, 0x42000000U, 0x42c00000U, 0x43200000U, 0x43600000U};
#endif
