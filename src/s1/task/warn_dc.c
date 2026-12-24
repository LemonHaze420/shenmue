#include "shenmue_dc.h"
#include "s1/task/warn_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/texture_loader_dc.h"
#include "platform/dc/ninja_dc.h"
#else
#include "s1/boot_dc.h"
#include "s1/texture_cache.h"
#include "s1/ui_runtime.h"
#endif
#include "s1/font_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/wind_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

int32_t g_warningState = 0;
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
int32_t g_warningMessageIndex = 0;
int32_t g_warningChoiceOrDisc = 0;
uint32_t g_warningShowColour = 0;
#endif
const char *g_warningMessage = nullptr;
uint32_t g_warningTargetColour = 0;
uint32_t g_warningPackedColour = 0;

int32_t g_warningLineBaseX = 0;
int16_t g_warningSurfaces[10] = SHEN_ZERO;
int16_t g_warningLineWidths[10] = SHEN_ZERO;

int16_t g_warningPanelX[3] = SHEN_ZERO;
int16_t g_warningPanelY[3] = SHEN_ZERO;
int16_t g_warningPanelWidth[3] = SHEN_ZERO;
int16_t g_warningPanelHeight[3] = SHEN_ZERO;

static char g_warningLineBuffer[52] = SHEN_ZERO;
static char *g_warningLineCursor = nullptr;
static int16_t *g_warningSurfaceCursor = nullptr;
static int16_t *g_warningLineWidthCursor = nullptr;
static int16_t g_warningLineIndex = 0;
static int16_t g_warningActivePanel = 0;
static int32_t g_warningReleaseIndex = 0;
static int32_t g_warningPulseFrame = 0;
static int32_t g_warningTailFrames = 0;

static void FreePVR_0(int32_t first, int32_t last);

static void WARN_LayoutMessage(const char *message);

static uint32_t WARN_BlendPackedColour(int32_t weight, uint32_t first, uint32_t second) {
    uint32_t shift;
    const uint32_t amount = ((uint32_t)(weight < 0 ? 0 : weight > 16 ? 16 : weight));
    uint32_t result = 0;
    for (shift = 0; shift < 32; shift += 8) {
        const uint32_t from = (first >> shift) & 0xffU;
        const uint32_t to = (second >> shift) & 0xffU;
        const uint32_t channel = from <= to ? from + ((amount * (to - from)) >> 4) : to + (((16U - amount) * (from - to)) >> 4);
        result |= channel << shift;
    }
    return result;
}

static void AdjustScreenSpaceCentered(int32_t panel, uint32_t fillColour, uint32_t borderColour);

static void WARN_DrawMessage(void *param) {
    ScreenSpaceParams params;
    int32_t pulse;
    int32_t weight;
    int32_t line;
    int32_t selected;
    int32_t other;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    if (!g_framePresentationPermission)
#else
    if (!g_updateRenderFrameMode)
#endif
        return;
    g_warningPulseFrame = (g_warningPulseFrame + 1) & 0x1f;
    pulse = g_warningPulseFrame;
    if ((pulse & 0x10) != 0)
        pulse = 32 - pulse;
    weight = pulse + pulse / 2;
    memset(&params, 0, sizeof(params));
    params.halfScreenX = ((float)(g_warningLineBaseX));
    params.halfScreenY = 48.0f;
    params.positionScaleX = 1.0f;
    params.positionScaleY = 1.0f;
    params.depthOrScale = 8.0f;
    params.flags14 = 0;
    params.angle = 0;
    params.scaledHeight = 32;
    params.alignmentType = 0;
    for (line = 0; line < 10; ++line) {
        params.scaledWidth = g_warningLineWidths[line];
        params.pvrSurfaceIndex = ((int16_t)(g_warningSurfaces[line]));
        if (g_warningSurfaces[line] >= 0)
            AdjustScreenSpaceWithParams_0(&params, SHENMUE_IS_DC ? 0 : 1);
        params.halfScreenY = ((float)(((double)(params.halfScreenY)) + 40.0));
    }
    if (g_warningPanelWidth[0] > 0)
        AdjustScreenSpaceCentered(0, 0x3b00008cU, 0xff4040c0U);
    selected = 2 - (g_warningChoiceOrDisc != 0);
    if (g_warningPanelWidth[selected] > 0)
        AdjustScreenSpaceCentered(selected, 0x3b00008cU, 0xff4040c0U);
    other = 3 - selected;
    if (g_warningPanelWidth[other] > 0) {
        const uint32_t border = WARN_BlendPackedColour(weight - 8, 0xffc04040U, 0xff602020U);
        AdjustScreenSpaceCentered(other, WARN_BlendPackedColour(weight - 8, 0x3b8c0000U, 0x3b460000U), border);
    }
}

void WRN_CtrlWarning_Enqueue() {
    int32_t index;
    int16_t *surface;
    g_warningState = 0;
    g_warningMessageIndex = 0;
    surface = g_warningSurfaces;
    for (index = 0; index < 10; ++index)
        *surface++ = -1;
    HLib_EnqueueTaskWithoutParameter(WARN_Callback,0xf,0);
    g_warningShowColour = 0x76000000;
    g_warningTargetColour = 0;
    g_warningPackedColour = 0;
}

#if SHENMUE_IS_S1

void WRN_SetMessage(int32_t message, int32_t choiceOrDisc) {
    if (message >= 29)
        message = 0;
    g_warningMessageIndex = message;
    g_warningChoiceOrDisc = choiceOrDisc;
}

#endif

void WARN_Callback(TaskData *taskData) {
    int32_t last;
    switch (g_warningState) {
        int32_t panel;
    case 0:
        if (g_warningMessageIndex > 0) {
            LoadFont("DC_KANJI.FON");
#if SHENMUE_IS_DC && SHENMUE_IS_S1
            WIND_SelectTextFont(nullptr, 1);
            g_warningMessage = kLegacySavingMessages[g_warningMessageIndex - 1];
            g_warningState = 1;
#else
            auto *const wind = ((WindTaskData *)(HLib_GetTaskDataForTask(g_windTask)));
            g_warningState = 1;
            wind->tailWord = 1;
            g_warningMessage = kLegacySavingMessages[g_warningMessageIndex - 1];
#endif
            g_warningTargetColour = g_warningShowColour;
        }
        break;
    case 1:
        FreePVR_0(0, 10);
        g_warningLineBaseX = 0;
        g_warningLineCursor = g_warningLineBuffer;
        g_warningSurfaceCursor = g_warningSurfaces;
        g_warningLineWidthCursor = g_warningLineWidths;
        g_warningLineIndex = 0;
        g_warningActivePanel = -1;
        for (panel = 0; panel < 3; ++panel) {
            g_warningPanelY[panel] = 99;
            g_warningPanelX[panel] = 99;
            g_warningPanelHeight[panel] = -99;
            g_warningPanelWidth[panel] = -99;
        }
        WARN_LayoutMessage(g_warningMessage);
        g_warningLineBaseX *= 14;
        g_warningLineBaseX = (620 - g_warningLineBaseX) / 2;
        for (panel = 0; panel < 3; ++panel) {
            g_warningPanelWidth[panel] -= g_warningPanelX[panel] - 1;
            g_warningPanelHeight[panel] -= g_warningPanelY[panel] - 1;
            g_warningPanelX[panel] *= 14;
            g_warningPanelWidth[panel] *= 14;
            g_warningPanelY[panel] = ((int16_t)(g_warningPanelY[panel] * 40.0f));
            g_warningPanelHeight[panel] = ((int16_t)(g_warningPanelHeight[panel] * 40.0f));
        }
        g_warningReleaseIndex = 0;
        g_warningPulseFrame = 0;
        g_warningState = 2;
        break;
    case 2:
        if (g_warningMessageIndex > 0) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
            SubmitRenderCallback(WARN_DrawMessage, nullptr);
#else
            WARN_DrawMessage(nullptr);
#endif
        } else {
            g_warningState = 3;
            g_warningTailFrames = 4;
            g_warningTargetColour = 0;
        }
        break;
    case 3:
        if (--g_warningTailFrames < 0)
            g_warningState = 0;
        last = g_warningReleaseIndex + 5;
        if (last > 10)
            last = 10;
        FreePVR_0(g_warningReleaseIndex, last);
        g_warningReleaseIndex = last;
        break;
    }

    if (g_warningPackedColour > g_warningTargetColour) {
        last = g_warningPackedColour - g_warningTargetColour;
        if (last > 0x8000000U)
            last = 0x8000000U;
        g_warningPackedColour -= last;
    } else {
        last = g_warningTargetColour - g_warningPackedColour;
        if (last > 0x8000000U)
            last = 0x8000000U;
        g_warningPackedColour += last;
    }
    if (g_warningPackedColour)
        DrawMiddleOfScreenStretchedAdjusted(g_warningPackedColour, 6.0f);
}

static void FreePVR_0(int32_t first, int32_t last) {
    int32_t index;
    int16_t *surface = &g_warningSurfaces[first];
    for (index = first; index < last; ++index) {
        if (*surface >= 0)
#if SHENMUE_IS_DC && SHENMUE_IS_S1
            ReleaseSpriteTexture(*surface);
#else
            PVR_FreeAllocatedSurfaceByIndex(*surface);
#endif
        *surface++ = -1;
    }
}

static void AdjustScreenSpaceCentered(int32_t panel, uint32_t fillColour, uint32_t borderColour) {
    const int16_t width = ((int16_t)(g_warningPanelWidth[panel] + 8));
    const int16_t height = ((int16_t)(g_warningPanelHeight[panel] + 1));
    const int16_t top = ((int16_t)(g_warningPanelY[panel] + 43));
    ScreenSpaceFillParams params;
    float one;
    params.alignmentType = 0;
    params.maxExtent = 7.0f;
    one = 1.0f;
    params.positionScaleY = one;
    params.positionScaleX = one;
    params.angle = 0;
    params.colour = fillColour;
    params.halfScreenX = ((float)(((int16_t)(g_warningPanelX[panel] + g_warningLineBaseX - 5))));
    params.halfScreenY = ((float)(top));
    params.scaledWidth = width;
    params.scaledHeight = height;
    AdjustScreenSpaceWithRenderFlags(&params, 1);
    params.colour = borderColour;
    params.scaledWidth = ((int16_t)(params.scaledWidth + 2));
    params.scaledHeight = 2;
    params.halfScreenX = params.halfScreenX - one;
    params.halfScreenY = params.halfScreenY - one;
    AdjustScreenSpaceWithRenderFlags(&params, 1);
    params.halfScreenY = params.halfScreenY + ((float)(height));
    AdjustScreenSpaceWithRenderFlags(&params, 1);
    params.scaledWidth = 2;
    params.scaledHeight = ((int16_t)(height + 2));
    params.halfScreenY = ((float)(top - 1));
    AdjustScreenSpaceWithRenderFlags(&params, 1);
    params.halfScreenX = params.halfScreenX + ((float)(width));
    AdjustScreenSpaceWithRenderFlags(&params, 1);
}

static void WARN_LayoutMessage(const char *message) {
    char character;
    int16_t lastColumn;
    while ((character = *message++) != 0) {
        if (character == '%') {
            *g_warningLineCursor = 0;
            lastColumn = ((int16_t)(strlen(g_warningLineBuffer) - 1));
            if (lastColumn >= 0) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
                KMUINT32 totalFree;
                KMUINT32 largestFree;
#endif
                if (g_warningLineBaseX < lastColumn)
                    g_warningLineBaseX = lastColumn;
                *g_warningLineWidthCursor = ((int16_t)(kWarningLineWidthBuckets[lastColumn] << 4));
#if SHENMUE_IS_DC && SHENMUE_IS_S1
                kmGetFreeTextureMem(&totalFree, &largestFree);
#else
                const uint32_t largestFree = ((uint32_t)(HLib_GetLargestMallocFreeBlock()));
#endif
                if (!largestFree || largestFree > ((uint32_t)(*g_warningLineWidthCursor << 5))) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
                    *g_warningSurfaceCursor = ((int16_t)(WIND_CreateTextSurface(nullptr, g_warningLineBuffer, *g_warningLineWidthCursor, 0xffff, ((int16_t)(0xf000U)), 0, 0)));
#else
                    *g_warningSurfaceCursor = AllocatePVRSurface(g_warningLineBuffer, *g_warningLineWidthCursor, 0xffff, 0xf000, 0, false);
#endif
                }
            }
            if (g_warningActivePanel >= 0) {
                g_warningPanelX[g_warningActivePanel] = 0;
                if (g_warningPanelWidth[g_warningActivePanel] < lastColumn)
                    g_warningPanelWidth[g_warningActivePanel] = lastColumn;
                g_warningPanelHeight[g_warningActivePanel] = g_warningLineIndex;
            }
            g_warningLineCursor = g_warningLineBuffer;
            ++g_warningSurfaceCursor;
            ++g_warningLineWidthCursor;
            ++g_warningLineIndex;
        } else if (character == '@') {
            size_t length;
            int16_t panel;
            int8_t control;
            character = *message++;
            *g_warningLineCursor = 0;
            length = strlen(g_warningLineBuffer);
            control = ((int8_t)(character - '1'));
            panel = ((int16_t)(control / 2));
            if (control & 1) {
                if (g_warningPanelWidth[panel] < (int16_t)(length - 1))
                    g_warningPanelWidth[panel] = ((int16_t)(length - 1));
                g_warningPanelHeight[panel] = g_warningLineIndex;
                g_warningActivePanel = -1;
            } else {
                g_warningPanelWidth[panel] = ((int16_t)(length));
                g_warningPanelX[panel] = ((int16_t)(length));
                g_warningPanelHeight[panel] = g_warningLineIndex;
                g_warningPanelY[panel] = g_warningLineIndex;
                g_warningActivePanel = panel;
            }
        } else if (character == '^') {
            *g_warningLineCursor++ = ((char)(g_warningChoiceOrDisc)) + '0';
        } else {
            *g_warningLineCursor++ = character;
        }
    }
}


const int8_t kWarningLineWidthBuckets[42] = {2, 4, 4, 4, 8, 8, 8, 8, 8, 16, 16, 16, 16, 16, 16, 16, 16, 16, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 64, 64, 64, 64, 64, 64};
