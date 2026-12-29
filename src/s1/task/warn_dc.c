#include "shenmue_dc.h"
#define SHENMUE_WARN_OWNER
#include "s1/task/warn_dc.h"
#undef SHENMUE_WARN_OWNER

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/render_callbacks_dc.h"
#if defined(SHENMUE_S1_SHC)
#include "s1/player_stats_dc.h"
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#define WARN_JAPANESE
#elif defined(SHENMUE_TARGET_S1_DC_EU)
#define WARN_EUROPEAN
#include "s1/task/scnt_dialogue_dc.h"
#endif
#endif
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

static void AdjustScreenSpaceCentered(int32_t panel, uint32_t fillColour, uint32_t borderColour);

static void WARN_DrawMessage(void *param);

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
#if defined(WARN_EUROPEAN)
    if (message >= 32)
#else
    if (message >= 29)
#endif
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
#if defined(WARN_JAPANESE)
            if (GetLanguage())
                g_warningMessage = kWarningKana[g_warningMessageIndex - 1];
            else
                g_warningMessage = kWarningKanji[g_warningMessageIndex - 1];
#elif defined(WARN_EUROPEAN)
            switch (GetMenuLanguage()) {
            case kMenuSpanish:
                g_warningMessage = kWarningSpanish[g_warningMessageIndex - 1];
                break;
            case kMenuGerman:
                g_warningMessage = kWarningGerman[g_warningMessageIndex - 1];
                break;
            case kMenuFrench:
                g_warningMessage = kWarningFrench[g_warningMessageIndex - 1];
                break;
            default:
                g_warningMessage = kWarningEnglish[g_warningMessageIndex - 1];
                break;
            }
#else
            g_warningMessage = kLegacySavingMessages[g_warningMessageIndex - 1];
#endif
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
            g_warningPanelX[panel] = g_warningPanelY[panel] = 99;
            g_warningPanelWidth[panel] = g_warningPanelHeight[panel] = -99;
        }
        WARN_LayoutMessage(g_warningMessage);
        g_warningLineBaseX *= kWarningGlyphWidth;
        g_warningLineBaseX = (620 - g_warningLineBaseX) / 2;
        for (panel = 0; panel < 3; ++panel) {
            g_warningPanelWidth[panel] -= g_warningPanelX[panel] - 1;
            g_warningPanelHeight[panel] -= g_warningPanelY[panel] - 1;
            g_warningPanelX[panel] *= kWarningGlyphWidth;
            g_warningPanelWidth[panel] *= kWarningGlyphWidth;
            g_warningPanelY[panel] *= 40.0f;
            g_warningPanelHeight[panel] *= 40.0f;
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

static uint32_t WARN_BlendPackedColour(int32_t weight, uint32_t first, uint32_t second);

static void WARN_DrawMessage(void *param) {
    ScreenSpaceParams params;
    int32_t pulse;
    int32_t line;
    const int16_t *widths;
    const int16_t *surfaces;
    int32_t selected;
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    if (!g_framePresentationPermission)
#else
    if (!g_updateRenderFrameMode)
#endif
        return;
#endif
    g_warningPulseFrame = (g_warningPulseFrame + 1) & 0x1f;
    pulse = g_warningPulseFrame;
    if ((pulse & 0x10) != 0)
        pulse = 32 - pulse;
    pulse += pulse / 2 - 8;
    params.flags14 = 0;
    params.alignmentType = 0;
    params.depthOrScale = 8.0f;
    params.positionScaleX = 1.0f;
    params.positionScaleY = 1.0f;
    params.angle = 0;
    params.halfScreenX = (float)g_warningLineBaseX;
    params.halfScreenY = 48.0f;
    params.scaledHeight = 32;
#if !defined(SHENMUE_S1_SHC)
    params.flags16 = 0;
    params.reserved23 = 0;
#endif
    widths = g_warningLineWidths;
    surfaces = g_warningSurfaces;
    for (line = 10; line > 0; --line) {
        params.scaledWidth = *widths++;
        params.pvrSurfaceIndex = *surfaces++;
        if (params.pvrSurfaceIndex >= 0)
#if SHENMUE_IS_DC
            DrawScreenSpaceSprite(&params);
#else
            AdjustScreenSpaceWithParams_0(&params, 1);
#endif
        params.halfScreenY += 40.0f;
    }
    if (g_warningPanelWidth[0] > 0)
        AdjustScreenSpaceCentered(0, 0x3b00008cU, 0xff4040c0U);
    selected = g_warningChoiceOrDisc ? 1 : 2;
    if (g_warningPanelWidth[selected] > 0)
        AdjustScreenSpaceCentered(selected, 0x3b00008cU, 0xff4040c0U);
    selected = 3 - selected;
    if (g_warningPanelWidth[selected] > 0) {
        AdjustScreenSpaceCentered(selected, WARN_BlendPackedColour(pulse, 0x3b8c0000U, 0x3b460000U),
            WARN_BlendPackedColour(pulse, 0xffc04040U, 0xff602020U));
    }
}

static uint32_t WARN_BlendChannel(int32_t weight, uint32_t first, uint32_t second) {
    if (weight < 0)
        weight = 0;
    if (weight > 16)
        weight = 16;
    first &= 255U;
    second &= 255U;
    if (first > second)
        first = second + (((16U - weight) * (first - second)) >> 4);
    else
        first += (weight * (second - first)) >> 4;
    return (uint8_t)first;
}

static uint32_t WARN_BlendPackedColour(int32_t weight, uint32_t first, uint32_t second) {
    uint32_t result = WARN_BlendChannel(weight, first, second);
    result |= WARN_BlendChannel(weight, first >> 8, second >> 8) << 8;
    result |= WARN_BlendChannel(weight, first >> 16, second >> 16) << 16;
    result |= WARN_BlendChannel(weight, first >> 24, second >> 24) << 24;
    return result;
}

static void AdjustScreenSpaceCentered(int32_t panel, uint32_t fillColour, uint32_t borderColour) {
    const int16_t left = ((int16_t)(g_warningPanelX[panel] + g_warningLineBaseX - 5));
    const int16_t top = ((int16_t)(g_warningPanelY[panel] + 43));
    const int16_t width = ((int16_t)(g_warningPanelWidth[panel] + 8));
    const int16_t height = ((int16_t)(g_warningPanelHeight[panel] + 1));
    ScreenSpaceFillParams params;
    float one;
    params.alignmentType = 0;
    params.maxExtent = 7.0f;
    one = 1.0f;
    params.positionScaleY = one;
    params.positionScaleX = one;
    params.angle = 0;
    params.colour = fillColour;
    params.halfScreenX = ((float)(left));
    params.halfScreenY = ((float)(top));
    params.scaledWidth = width;
    params.scaledHeight = height;
    DrawScaledScreenSpaceFill(&params);
    params.colour = borderColour;
    params.scaledWidth = ((int16_t)(params.scaledWidth + 2));
    params.scaledHeight = 2;
    params.halfScreenX = params.halfScreenX - one;
    params.halfScreenY = params.halfScreenY - one;
    DrawScaledScreenSpaceFill(&params);
    params.halfScreenY = params.halfScreenY + ((float)(height));
    DrawScaledScreenSpaceFill(&params);
    params.scaledWidth = 2;
    params.scaledHeight = ((int16_t)(height + 2));
    params.halfScreenY = ((float)(top - 1));
    DrawScaledScreenSpaceFill(&params);
    params.halfScreenX = params.halfScreenX + ((float)(width));
    DrawScaledScreenSpaceFill(&params);
}

#if defined(WARN_EUROPEAN)
static int32_t WARN_CountGlyphs(const char *text) {
    int32_t length = 0;
    while (*text) {
        if (IsEucJpLeadByte(*text))
            ++text;
        ++text;
        ++length;
    }
    return length;
}
#elif defined(WARN_JAPANESE)
#define WARN_CountGlyphs(text) (strlen(text) / 2)
#else
#define WARN_CountGlyphs(text) strlen(text)
#endif

static void WARN_LayoutMessage(const char *message) {
    char character;
    int16_t lastColumn;
    while ((character = *message++) != 0) {
        if (character == kWarningLineBreak) {
            *g_warningLineCursor = 0;
            lastColumn = (int16_t)WARN_CountGlyphs(g_warningLineBuffer);
            --lastColumn;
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
#if defined(SHENMUE_S1_SHC)
                    *g_warningSurfaceCursor = (int16_t)WIND_CreateLeftAlignedTextSurface(nullptr, g_warningLineBuffer,
                        *g_warningLineWidthCursor, 0xffff, 0xf000, kWarningTextEncoding);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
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
#if defined(WARN_JAPANESE)
        } else if (character >= '1' && character <= '6') {
#else
        } else if (character == '@') {
#endif
            size_t length;
            int16_t panel;
            int8_t control;
#if !defined(WARN_JAPANESE)
            character = *message++;
#endif
            *g_warningLineCursor = 0;
            length = WARN_CountGlyphs(g_warningLineBuffer);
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
#if defined(WARN_JAPANESE)
        } else if (character == '7') {
            const char *digit = &kWarningDiscDigits[g_warningChoiceOrDisc * 2];
            *g_warningLineCursor++ = *digit++;
            *g_warningLineCursor++ = *digit;
        } else if (character == '9') {
            int8_t code = *message++;
            int16_t phrase = code <= 'Z' ? code - 'A' : code - 'a' + 26;
            WARN_LayoutMessage(kWarningLongPhrases[phrase]);
        } else if (character >= 'A' && character <= 'Z') {
            int16_t phrase = character - 'A';
            WARN_LayoutMessage(kWarningPhrases[phrase]);
        } else if (character >= 'a' && character <= 'z') {
            int16_t phrase = character - 'a' + 26;
            WARN_LayoutMessage(kWarningPhrases[phrase]);
        } else {
            *g_warningLineCursor++ = character;
            *g_warningLineCursor++ = *message++;
#else
        } else if (character == '^') {
            *g_warningLineCursor++ = ((char)(g_warningChoiceOrDisc)) + '0';
        } else {
            *g_warningLineCursor++ = character;
#if defined(WARN_EUROPEAN)
            if (IsEucJpLeadByte(character))
                *g_warningLineCursor++ = *message++;
#endif
#endif
        }
    }
}

#if defined(WARN_JAPANESE)
const int8_t kWarningLineWidthBuckets[23] = {2, 4, 8, 8, 16, 16, 16, 16, 16, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 64, 64, 64, 64};
#else
const int8_t kWarningLineWidthBuckets[42] = {2, 4, 4, 4, 8, 8, 8, 8, 8, 16, 16, 16, 16, 16, 16, 16, 16, 16, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 64, 64, 64, 64, 64, 64};
#endif
