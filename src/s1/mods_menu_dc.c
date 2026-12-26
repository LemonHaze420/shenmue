#include "shenmue_dc.h"
#include "enhancements/misc_mods_dc.h"

#if SHENMUE_DC_MODS && SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/screen_space_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/task/sond_dc.h"

int ModsMenu_CreateText(const char *text, int width) {
    return WIND_CreateCenteredTextSurface(nullptr, text, width, 0xfddd, -4096, 0);
}

void ModsMenu_FreeText(int texture) {
    ReleaseSpriteTexture(texture);
}

void ModsMenu_DrawText(int texture, int width, float x, float y, float scale) {
    ScreenSpaceParams sprite;
    sprite.halfScreenX = x;
    sprite.halfScreenY = y;
    sprite.positionScaleX = scale;
    sprite.positionScaleY = scale;
    sprite.depthOrScale = 5.0f;
    sprite.flags14 = 0;
    sprite.angle = 0;
    sprite.scaledWidth = (int16_t)width;
    sprite.scaledHeight = 32;
    sprite.alignmentType = 5;
    sprite.pvrSurfaceIndex = texture;
    AdjustScreenSpaceWithParams_0(&sprite, 0);
}

void ModsMenu_FillBox(float x, float y, int width, int height, unsigned int fill, unsigned int border) {
    DrawBorderedRectangle(x, y, 3.0f, fill, border, width, height);
}

void ModsMenu_DrawBackground(void) {
    DrawMiddleOfScreenStretchedAdjusted(0x76000000U, 0.0f);
}

int GetModShadowMode(int mode) {
    if (MOD_ENABLED(FullShadows)) {
        if (mode == 1 || mode == 9)
            return 8;
        if (mode == 0 || mode == 2 || mode == 3 || mode == 6 || mode == 10)
            return 7;
    }
    return mode;
}

void ModsMenu_PlaySound(int command) {
    shenExecuteAICACommand(command, 0, 0);
}
#endif
