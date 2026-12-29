#include "shenmue_dc.h"
#include "s1/task/scrl_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/map_info_dc.h"
#include "s1/pvr_decoder_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/texture_loader_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/task/pack_base_dc.h"
#endif
#include <string.h>

uint32_t g_mapLumaColours[2] = SHEN_ZERO;

uint32_t ExpandPvr16TexelToRgb888(int16_t pixel, int32_t format) {
    uint32_t colour;
    switch (format) {
    case 1: {
        const uint32_t red = (pixel >> 11) & 31;
        const uint32_t green = (pixel >> 5) & 63;
        const uint32_t blue = pixel & 31;
        colour = (red << 19) | (green << 10) | (blue << 3);
        break;
    }
    case 0: {
        const uint32_t red = (pixel >> 10) & 31;
        const uint32_t green = (pixel >> 5) & 31;
        const uint32_t blue = pixel & 31;
        colour = (red << 19) | (green << 11) | (blue << 3);
        break;
    }
    case 2: {
        const uint32_t red = (pixel >> 8) & 15;
        const uint32_t green = (pixel >> 4) & 15;
        const uint32_t blue = pixel & 15;
        colour = (red << 20) | (green << 12) | (blue << 4);
        break;
    }
    default:
        colour = 0;
        break;
    }
    return colour;
}

const uint32_t *LoadLuminanceFromMap(const void *data) {
    const uint32_t *words = ((const uint32_t *)(((const SHEN_BYTE *)(data)) + 16));
    const uint32_t *header;
    const int16_t *pixels;
    const char *source;
    char tag[5];
    uint8_t format;
    int16_t pixel;
    uint32_t colour;
    while (*words != SHEN_NAME4('P', 'V', 'R', 'T') && *words != SHEN_NAME4('G', 'B', 'I', 'X'))
        ++words;
    source = (const char *)words;
    tag[0] = *source++;
    tag[1] = *source++;
    tag[2] = *source++;
    tag[3] = *source;
    tag[4] = 0;
    if (!strcmp(tag, "GBIX")) {
        header = words + 3;
        pixels = (const int16_t *)(words + 7);
    } else {
        pixels = (const int16_t *)(words + 4);
        header = words;
    }
    format = (uint8_t)header[2];
#if SHENMUE_IS_S1
    pixel = SCRL_GetLuminanceEnabled() ? ConvertLuminanceTexel(*pixels, format) : *pixels;
#else
    pixel = g_skyLuminanceEnabled ? ConvertLuminanceTexel(*pixels, format) : *pixels;
#endif
    g_mapLumaColours[0] = ExpandPvr16TexelToRgb888(pixel, format);
    if (((const int16_t *)header)[6] == 8 && ((const int16_t *)header)[7] == 8) {
        g_mapLumaColours[1] = g_mapLumaColours[0];
    } else {
        pixels += ((((const int16_t *)header)[6] * ((const int16_t *)header)[7]) >> 1) * 2 - 2;
#if SHENMUE_IS_S1
        pixel = SCRL_GetLuminanceEnabled() ? ConvertLuminanceTexel(*pixels, format) : *pixels;
#else
        pixel = g_skyLuminanceEnabled ? ConvertLuminanceTexel(*pixels, format) : *pixels;
#endif
        g_mapLumaColours[1] = ExpandPvr16TexelToRgb888(pixel, format);
        colour = g_mapLumaColours[1];
        g_mapLumaColours[1] = g_mapLumaColours[0];
        g_mapLumaColours[0] = colour;
    }
    return g_mapLumaColours;
}

void LoadSpriteTexture(void *data, int32_t index) {
    int32_t surface;
    SkyTextureRecord *texture = &(g_skyTextures[index]);
    if (!index && g_skyScroll.textureLoaded) {
        ReleaseSpriteTexture(g_skyTextures[0].surface);
        if (g_skyTextures[0].hasUpper)
            ReleaseSpriteTexture(g_skyTextures[0].upperSurface);
    }

    if (*((shen_name *)(data)) == MAPINFO_SCRL) {
        SHEN_BYTE *const lower = MAPINFO_FindNativeChunk(&SKY_SCL0, data) + 8;
        const uint32_t *const colours = LoadLuminanceFromMap(lower);
        texture->upperColour = colours[0];
        texture->clearColour = colours[1];
        surface = LoadTEXN(lower);
        texture->hasUpper = 1;
        {
        SHEN_BYTE *const upper = MAPINFO_FindNativeChunk(&SKY_SCL1, data) + 8;
        texture->upperSurface = LoadTEXN(upper);
        texture->hasUpper = texture->upperSurface < 0 ? 0 : 1;
    }
    } else {
        texture->hasUpper = 0;
        {
        const uint32_t *const colours = LoadLuminanceFromMap(data);
        texture->upperColour = colours[0];
        texture->clearColour = colours[1];
        surface = LoadTEXN(data);
        texture->upperSurface = 0xffff;
    }
    }
    texture->surface = surface;
    if (!index)
        g_skyScroll.clearColour = g_skyTextures[0].clearColour;
    g_skyScroll.textureLoaded = 1;
    g_skyScroll.showSkyTexture = 1;
}

#if SHENMUE_IS_S1
static void ClearSkyTextureRecordNames(int32_t index) {
    const uint32_t displacement = ((uint32_t)(index * sizeof(SkyTextureRecord))) & 0xffU;
    SkyTextureRecord *const texture = ((SkyTextureRecord *)(((SHEN_BYTE *)((&g_skyTextures[0]))) + displacement));
    int32_t letter = 0;
    for (; letter < 24; ++letter) {
        texture->path[letter] = 0;
        texture->file[letter] = 0;
    }
}

#endif
void ClearSpriteSlotNames(int32_t slot) {
#if SHENMUE_IS_S1
    const int8_t displacement = ((int8_t)(slot * kSkyNameCapacity));
    char *const path = ((char *)(g_skySpritePaths)) + displacement;
    char *const file = ((char *)(g_skySpriteFiles)) + displacement;
    {
    int32_t index = 0;
    for (; index < 24; ++index) {
        path[index] = 0;
        file[index] = 0;
    }
    }
#else
    { int32_t index = 0;
for (; index < 16; ++index) {
        g_skySpritePaths[slot][index] = 0;
        g_skySpriteFiles[slot][index] = 0;
    }
}
#endif
}

#if SHENMUE_IS_S1
static SkyTextureRecord *SkyTextureRecordAt(uint8_t displacement) {
    return ((SkyTextureRecord *)(((SHEN_BYTE *)((&g_skyTextures[0]))) + displacement));
}

#endif
void ResetSkyTextureRecord(int32_t index) {
#if SHENMUE_IS_S1
    SkyTextureRecord *texture = SkyTextureRecordAt(((uint8_t)(index * sizeof(SkyTextureRecord))));
#else
    SkyTextureRecord *texture = &(g_skyTextures[index]);
#endif
    texture->upperColour = 0;
    texture->clearColour = 0;
    texture->hasUpper = 0;
    texture->fogTableReference = 0;
    texture->surface = 0xffff;
    texture->upperSurface = 0xffff;
    texture->alphaStep = 0.0f;
    texture->alpha = index ? 0.0f : 255.0f;
#if SHENMUE_IS_S1
    ClearSkyTextureRecordNames(index);
#else
    {
    int32_t letter = 0;
    for (; letter < 16; ++letter) {
        texture->path[letter] = 0;
        texture->file[letter] = 0;
    }
    }
#endif
}

void RefreshAndFreeCurrentSkyScroll() {
    if (!g_skyScroll.mode)
        return;
    ReleaseSpriteTexture(g_skyTextures[0].surface);
    if (g_skyTextures[0].hasUpper)
        ReleaseSpriteTexture(g_skyTextures[0].upperSurface);
#if SHENMUE_IS_S1
    {
    SkyTextureRecord *const incoming = &g_skyTextures[1];
    SkyTextureRecord *const shown = &g_skyTextures[0];
    shown->upperColour = incoming->upperColour;
    shown->clearColour = incoming->clearColour;
    shown->hasUpper = incoming->hasUpper;
    shown->fogTableReference = incoming->fogTableReference;
    shown->surface = incoming->surface;
    shown->upperSurface = incoming->upperSurface;
    shown->alpha = 255.0f;
    }
#else
    g_skyTextures[0].upperColour = 0;
    g_skyTextures[0].clearColour = 0;
    g_skyTextures[0].hasUpper = 0;
    g_skyTextures[0].fogTableReference = 0;
    g_skyTextures[0].surface = 0;
    g_skyTextures[0].upperSurface = 0;
    g_skyTextures[0].alpha = 255.0f;
#endif
    ResetSkyTextureRecord(1);
    g_skyScroll.fadeFrames = 0;
    g_skyScroll.mode = 0;
#if SHENMUE_IS_S1
    {
    const int8_t displacement = ((int8_t)(g_skyScroll.fadeSlot * kSkyNameCapacity));
    SCRL_CopyCurrentTextureNames(((char *)(g_skySpritePaths)) + displacement, ((char *)(g_skySpriteFiles)) + displacement);
    }
#else
    strcpy(g_skyTextures[0].path, g_skySpritePaths[g_skyScroll.fadeSlot]);
    strcpy(g_skyTextures[0].file, g_skySpriteFiles[g_skyScroll.fadeSlot]);
#endif
    LoadSpriteTexture(g_skySpriteData[g_skyScroll.fadeSlot], 0);
    if (g_skyScroll.fadeFreesSlot == 1) {
        HLib_FreeTaskDataDefault(g_skySpriteData[g_skyScroll.fadeSlot]);
        g_skySpriteData[g_skyScroll.fadeSlot] = nullptr;
        g_skySpriteLoaded[g_skyScroll.fadeSlot] = 0;
        ClearSpriteSlotNames(g_skyScroll.fadeSlot);
    }
    if (g_scrollCurrentInfo) {
        g_skySpriteData[g_skyScroll.fadeSlot] = nullptr;
        g_skySpriteLoaded[g_skyScroll.fadeSlot] = 0;
        ClearSpriteSlotNames(g_skyScroll.fadeSlot);
#if SHENMUE_IS_S1
        SCRL_ResetPendingRead();
#else
        PACK_FreeSlot(((PackSlot *)(g_scrollCurrentInfo)));
        { int32_t letter = 0;
for (; letter < 16; ++letter) {
            g_scrollRequestPath[letter] = 0;
            g_scrollRequestFile[letter] = 0;
        }
}
        g_scrollRequestFadeFrames = 0;
        g_scrollFlag = 0;
        g_scrollCurrentInfo = nullptr;
        g_bShouldFreeActiveScroll = 1;
#endif
    }
}

void SCRL_SetScreenTint(uint32_t enabled, uint32_t colour) {
    if (enabled) {
        g_skyScroll.screenTintEnabled = 1;
        g_skyScroll.screenTint = colour;
    } else {
        g_skyScroll.screenTintEnabled = 0;
        g_skyScroll.screenTint = 0;
    }
}

int32_t CheckForFileAt(const char *path, const char *file) {
    int32_t slot;
    if (!strcmp(g_skyTextures[0].path, path) && !strcmp(g_skyTextures[0].file, file))
        return 1;
    for (slot = 0; slot < 3; ++slot) {
        if (!strcmp(g_skySpritePaths[slot], path) && !strcmp(g_skySpriteFiles[slot], file))
            return slot + 2;
    }
    return 0;
}

void LoadSCRL1(int32_t shouldFreeSlot, int32_t slot) {
    if (slot >= 3 || g_skySpriteLoaded[slot] != 1)
        return;
#if SHENMUE_IS_S1
    if (g_skyScroll.mode)
        RefreshAndFreeCurrentSkyScroll();
    {
    const int8_t displacement = ((int8_t)(slot * kSkyNameCapacity));
    SCRL_CopyCurrentTextureNames(((char *)(g_skySpritePaths)) + displacement, ((char *)(g_skySpriteFiles)) + displacement);
    }
#else
    strcpy(g_skyTextures[0].path, g_skySpritePaths[slot]);
    strcpy(g_skyTextures[0].file, g_skySpriteFiles[slot]);
#endif
    LoadSpriteTexture(g_skySpriteData[slot], 0);
    if (shouldFreeSlot) {
        HLib_FreeTaskDataDefault(g_skySpriteData[slot]);
        g_skySpriteData[slot] = nullptr;
        g_skySpriteLoaded[slot] = 0;
        ClearSpriteSlotNames(slot);
    }
}

void ControlSkyTextureFlags(int32_t slot, int32_t frames, int32_t freesSlot) {
    if (slot < 3 && g_skySpriteLoaded[slot] == 1 && g_skyScroll.mode != 1) {
#if SHENMUE_IS_S1
        const int8_t displacement = ((int8_t)(slot * kSkyNameCapacity));
        float step;
        SCRL_CopyCurrentTextureNames(((char *)(g_skySpritePaths)) + displacement, ((char *)(g_skySpriteFiles)) + displacement);
        LoadSpriteTexture(g_skySpriteData[slot], 1);
        step = 255.0f / ((float)(frames));
        g_skyTextures[0].alphaStep = step;
        g_skyTextures[1].alphaStep = -step;
        g_skyTextures[0].alpha = 255.0f;
        g_skyTextures[1].alpha = 0.0f;
        g_skyScroll.fadeSlot = slot;
        g_skyScroll.fadeFreesSlot = freesSlot;
        g_skyScroll.fadeFrames = frames;
        g_skyScroll.mode = 1;
#else
        strcpy(g_skyTextures[0].path, g_skySpritePaths[slot]);
        strcpy(g_skyTextures[0].file, g_skySpriteFiles[slot]);
        LoadSpriteTexture(g_skySpriteData[slot], 1);
        g_skyTextures[0].alpha = 255.0f;
        g_skyTextures[0].alphaStep = 255.0f / ((float)(frames));
        g_skyTextures[1].alphaStep = -g_skyTextures[0].alphaStep;
        g_skyTextures[1].alpha = 0.0f;
        g_skyScroll.mode = 1;
        g_skyScroll.fadeFrames = frames;
        g_skyScroll.fadeSlot = slot;
        g_skyScroll.fadeFreesSlot = freesSlot;
#endif
    }
}

void SCRL_AdvanceFade() {
    g_skyScroll.fadeFrames = ((int32_t)(((uint32_t)(g_skyScroll.fadeFrames)) - 1U));
    g_skyTextures[0].alpha -= g_skyTextures[0].alphaStep;
    g_skyTextures[1].alpha -= g_skyTextures[1].alphaStep;
    if (g_skyScroll.fadeFrames < 0)
        RefreshAndFreeCurrentSkyScroll();
}

#endif
