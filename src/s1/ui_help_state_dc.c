#include "shenmue_dc.h"
#include "s1/ui_help_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"

uint8_t g_helpIconFlags = 0;

uint8_t UI_HELPGetActiveFlag() {
    return g_helpIconFlags & 1U;
}

void UI_HELPLoadTextureFile(const char *filename, shen_name tag, int32_t *surfaces) {
    const int32_t size = ((int32_t)(shenOpenFile("sprite", filename)));
    void *const data = HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(tag));
    shenLoadFile("sprite", filename, data, size);
    LoadSpriteTextureListSized(data, size, surfaces);
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"

int32_t g_helpRetrySurfaces[5] = SHEN_ZERO;
int32_t g_helpIconSurfaces[3] = SHEN_ZERO;
uint8_t g_helpRetryId = 0;
uint8_t g_helpTransitionCommand = 0;
uint8_t g_helpTransitionPending = 0;
uint16_t g_helpRetryPromptRequested = 0;
uint16_t g_helpAlphaStep = 0;

void LoadRetrySprite(uint8_t sprite) {
    int8_t index;
    if (g_helpRetryId == sprite)
        return;
    g_helpRetryId = 14;
    g_helpRetryPromptRequested = 0;
#if defined(SHENMUE_S1_SHC)
    UI_HELPLoadTextureFile(GetLanguage() ? "TNRETRY1.SPR" : "TNRETRY0.SPR", HELP_FILE_COMMON, g_helpRetrySurfaces);
#else
    UI_HELPLoadTextureFile(GetAreaJumpEnabled() ? "TNRETRY1.SPR" : "TNRETRY0.SPR", HELP_FILE_COMMON, g_helpRetrySurfaces);
#endif
    for (index = 0; index < 3; ++index)
        g_helpIconSurfaces[index] = -1;
}

void shenLoadSprite(int8_t transition, register uint8_t fadeTicks, uint8_t button) {
    char *filename;
    int8_t index;
    g_helpAlphaStep = fadeTicks ? ((uint16_t)(SignedDivide(256, fadeTicks))) : 256;
    g_helpButtonId = button;
    g_helpTransitionCommand = ((uint8_t)(transition));
    g_helpIconFlags |= 1U;
    g_helpTransitionPending = 0;
    if (button == 4 || button == 5)
        return;
    for (index = 0; index < 3; ++index) {
        if (g_helpIconSurfaces[index] != -1)
            ReleaseSpriteTexture(g_helpIconSurfaces[index]);
        g_helpIconSurfaces[index] = -1;
    }

    filename = "TNPUSH_A.SPR";
#if defined(SHENMUE_S1_SHC)
    if (GetLanguage()) {
#else
    if (GetAreaJumpEnabled()) {
#endif
        if (button == 1)
            filename = "TNGMOV01.SPR";
        else if (button == 2)
            filename = "TNTMOV01.SPR";
        else if (button == 3)
            filename = "TNRANKIN.SPR";
    } else {
        if (button == 1)
            filename = "TNGMOV00.SPR";
        else if (button == 2)
            filename = "TNTMOV00.SPR";
        else if (button == 3)
            filename = "TNRANKIN.SPR";
    }
    UI_HELPLoadTextureFile(filename, HELP_FILE_COMMON, g_helpIconSurfaces);
}

static void UI_SetButtonHelp(uint8_t visible, uint8_t frames, uint8_t button, int16_t x, int16_t y) {
    g_helpRetryFrames = x;
    g_helpRetryChoice = y;
    *(uint8_t *)&g_helpRetryPromptRequested = 1;
    shenLoadSprite(visible ? 7 : 5, frames, button);
}

void SetFightResultHelp(uint8_t visible, uint8_t frames, int16_t x, int16_t y) {
    UI_SetButtonHelp(visible, frames, 3, x, y);
}

#endif
