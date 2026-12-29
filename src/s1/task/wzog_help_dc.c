#define SHENMUE_WZOG_HELP_OWNER
#include "s1/task/wzog_dc.h"
#undef SHENMUE_WZOG_HELP_OWNER

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/initialization_dc.h"
#include "s1/input_dc.h"
#include "s1/font_dc.h"
#include "s1/render_callbacks_dc.h"
#include <stdio.h>
#include <string.h>

static void DrawMoveHelp(void *unused0) {
    if (!g_framePresentationPermission)
        return;
    if (g_wzogHelpRectangle.width == 520 && g_wzogHelpRectangle.height == 296) {
        size_t surfaceIndex;
        int16_t surface;
        float y;
        DrawMiddleOfScreenStretchedAdjusted(0x7f000000, 10.0f);
        y = 94.0f;
        for (surfaceIndex = 0; surfaceIndex < sizeof(g_wzogHelpSurfaces) / sizeof((g_wzogHelpSurfaces)[0]); ++surfaceIndex) {
            surface = (g_wzogHelpSurfaces)[surfaceIndex];
            if (surface != -1) {
                g_wzogHelpTextSprite.pvrSurfaceIndex = surface;
                g_wzogHelpTextSprite.halfScreenY = y;
                AdjustScreenSpaceWithParams_0(&g_wzogHelpTextSprite, 0);
            }
            y += 40.0f;
        }
    }
    DrawBorderedRectangle(g_wzogHelpRectangle.centreX, g_wzogHelpRectangle.x, g_wzogHelpRectangle.depth, g_wzogHelpRectangle.colour, 0x7fffffff,
        g_wzogHelpRectangle.width, g_wzogHelpRectangle.height);
}

void WZOG_UpdateMoveHelp(TaskData *unused0) {
    if (!(g_wzogTransitionFlags & 0xf0U) && g_wzogTraining.menuState != 8)
        return;
    if (!(g_pauseActiveState & 2)) {
        const uint16_t pressed = g_inputState.slots[0].pressedPriority;
        if ((pressed & 4U) || (g_wzogTraining.helpPopupState && (pressed & 0x200U))) {
            shenExecuteAICACommand(0x408ab, 0, 0);
            g_wzogTraining.helpPopupState = (g_wzogTraining.helpPopupState + 1) & 0xf1U;
            if (!(g_wzogTraining.helpPopupState & 1U))
                g_wzogTraining.helpPopupState |= 0x10U;
            else {
                uint8_t bank;
                uint8_t move;
                bool valid;
                const uint8_t counts[4] = {0, 19, 18, 14};
                const uint16_t packed =
                    ((uint16_t)((g_wzogTransitionFlags & 0xf0U) ? WZOG_InitMoves(g_wzogTraining.u.selectedMove, 2, 0) :
                                                                  WZOG_InitMoves(((int8_t)(g_wzogTraining.u.trainingSelections[g_wzogTraining.category])), 2, g_wzogTraining.category)));
                bank = packed >> 8;
                move = packed;
                valid = bank > 0 && bank < 4 && move < counts[bank];
                if (valid) {
                    const MapControlData *control;
                    char description[256];
                    int32_t length;
                    int32_t offset;
                    int32_t row;
                    const char *const source = bank == 1 ? kMovesHandDescriptions[move] :
                        bank == 2                        ? kMovesLegDescriptions[move] :
                                                           kMovesThrowDescriptions[move];
                    const char *const title = bank == 1 ? kMovesMenuHand[move].englishName :
                        bank == 2                       ? kMovesMenuLeg[move].englishName :
                                                          kMovesMenuThrow[move].englishName;

                    length = 0;
                    while (length < 252 && source[length]) {
                        description[length] = source[length];
                        ++length;
                    }
                    if (length < 252)
                        description[length++] = '.';
                    description[length] = 0;
                    LoadFont("DC_KANJI.FON");
                    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                    if (WZOG_HasTextureSpace(512, 32)) {
                        char text[44];
                        sprintf(text, "[ %s ]", title);
                        g_wzogHelpSurfaces[0] = ((int16_t)(WIND_CreateTextSurface(control->windTask, text, 512, 0xffff, 0xf000, 0, 0)));
                    }
                    offset = 0;
                    for (row = 1; row < 7; ++row) {
                        char text[44];
                        int32_t copied;
                        if (!WZOG_HasTextureSpace(512, 32)) {
                            valid = false;
                            break;
                        }

                        copied = 0;
                        while (copied < 36 && description[offset + copied]) {
                            text[copied] = description[offset + copied];
                            ++copied;
                        }
                        text[copied] = 0;
                        offset += 36;
                        WZOG_PadAsciiText(text, 36);
                        g_wzogHelpSurfaces[row] = ((int16_t)(WIND_CreateTextSurface(control->windTask, text, 512, 0xffff, 0xf000, 0, 0)));
                        if (copied < 36)
                            break;
                    }
                    LoadFont("WAZA.FON");
                }
                if (valid) {
                    g_wzogHelpRectangle.width = 2;
                    g_wzogHelpRectangle.height = 2;
                    g_wzogHelpRectangle.x = 216.0f;
                    g_wzogHelpRectangle.depth = 11.0f;
                    g_wzogHelpRectangle.colour = 0x7f0000ff;
                } else
                    g_wzogTraining.helpPopupState = (g_wzogTraining.helpPopupState + 1) & 0xf1U;
            }
            if (!(g_wzogTraining.helpPopupState & 1U))
                WZOG_FreeHelpSurfaces(0);
        }
        if (g_wzogTraining.helpPopupState & 1U) {
            g_wzogHelpRectangle.height = ((int16_t)(g_wzogHelpRectangle.height + 25));
            if (g_wzogHelpRectangle.height >= 296) {
                g_wzogHelpRectangle.height = 296;
                g_wzogHelpRectangle.width = ((int16_t)(g_wzogHelpRectangle.width + 152));
                if (g_wzogHelpRectangle.width > 520)
                    g_wzogHelpRectangle.width = 520;
            }
        } else if (g_wzogTraining.helpPopupState & 0x10U) {
            g_wzogHelpRectangle.width = ((int16_t)(g_wzogHelpRectangle.width - 152));
            if (g_wzogHelpRectangle.width < 2) {
                g_wzogHelpRectangle.width = 2;
                g_wzogHelpRectangle.height = ((int16_t)(g_wzogHelpRectangle.height - 25));
                if (g_wzogHelpRectangle.height < 2)
                    g_wzogHelpRectangle.height = 2;
            }
            if (g_wzogHelpRectangle.height == 2)
                g_wzogTraining.helpPopupState = 0;
        }
    }
    if (g_wzogTraining.helpPopupState)
        SubmitRenderCallback(DrawMoveHelp, nullptr);
}

#endif
