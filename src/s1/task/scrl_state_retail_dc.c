#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scrl_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/map_info_dc.h"
#include "s1/task/ctrl_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

SHEN_ARRAY(SkyTextureRecord, 2, g_skyTextures) = SHEN_ZERO;
SHEN_ARRAY(int32_t, 3, g_skySpriteLoaded) = SHEN_ZERO;
SHEN_ARRAY(TaskData *, 3, g_skySpriteData) = SHEN_ZERO;
char g_skySpritePaths[3][kSkyNameCapacity] = SHEN_ZERO;
char g_skySpriteFiles[3][kSkyNameCapacity] = SHEN_ZERO;
int32_t g_skyTextureLoaded = 0;
uint32_t g_SkyClearColour = 0;
int32_t g_bShowSkyTexture = 0;
int32_t g_skyMode = 0;
int32_t g_skyFadeFrames = 0;
int32_t g_skyFadeSlot = 0;
int32_t g_skyFadeFreesSlot = 0;
uint32_t g_cloudXY[4] = SHEN_ZERO;
uint32_t g_shouldOverrideClearColour = 0;
uint32_t g_overrideClearColour = 0;
int32_t g_bSkyEnabled = 0;
int32_t g_shouldAdjustSky = 0;
uint32_t g_skyCorner = 0;
int32_t g_spriteVerticalOffset = 0;
int32_t g_spriteHorizontalOffset = 0;
int32_t g_sentSkyNumber = 0;

int32_t SCRL_ReadEntryOverride(const void *chunk) {
    const int32_t *entry;
    if (!chunk)
        return 0;
    g_sentSkyNumber = -1;
    entry = ((const int32_t *)(chunk)) + 2;
    for (;;) {
        if (*entry == ((int32_t)(g_entryPoint))) {
            ++entry;
            while (*entry != -1) {
            }
            ++entry;
            g_sentSkyNumber = *entry;
            return 1;
        }
        if (*entry == -1)
            break;
        ++entry;
        if (*entry == -1) {
            ++entry;
            while (*entry != -1)
                ++entry;
            ++entry;
        }
    }
    return 0;
}

#pragma inline(SCRL_ResetPacket)
static void SCRL_ResetPacket(OriginalStrip *strip) {
    float *uv;
    strip->corner0 = 0xffffffffU;
    strip->vertexCount = 0;
    uv = &strip->normalizedY1;
    uv[1] = 0.0f;
    uv[0] = 0.0f;
    uv = &strip->normalizedY2;
    uv[1] = 1.0f;
    uv[0] = 1.0f;
    strip->normalizedY3 = 0.0f;
    strip->flags |= 0x400U;
    strip->flags |= 8U;
}

void ReadSCRL(void *mapInfo) {
    int32_t skyNumber;
    int32_t segment;
    const int32_t sky = SCRL_ReadSkyNumber(((const int32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_SCRL, mapInfo))));
    const uint32_t vertical = SCRL_ReadVerticalOffset(((const float *)(MAPINFO_FindNativeChunk(&MAPINFO_SCOF, mapInfo))));
    const uint32_t horizontal = SCRL_ReadHorizontalOffset(((const float *)(MAPINFO_FindNativeChunk(&MAPINFO_SHOF, mapInfo))));
    const int32_t entryHasSky = SCRL_ReadEntryOverride(MAPINFO_FindNativeChunk(&MAPINFO_SENT, mapInfo));
    InitSky();
    skyNumber = entryHasSky ? g_sentSkyNumber : sky;
    g_spriteVerticalOffset = vertical;
    g_spriteHorizontalOffset = horizontal;
    if (skyNumber == -1) {
        g_bShowSkyTexture = 0;
    } else {
        char directory[24];
        char filename[24];
        sprintf(directory, "sprite");
        sprintf(filename, "SCROLL%02d.SPR", skyNumber);
        SCRL_ReadSprite(directory, filename);
    }
    g_bSkyEnabled = 1;
    segment = 0;
    do {
        g_skyPackets[segment].flags = 0;
        SCRL_ResetPacket(&(g_skyPackets[segment]));
        g_skyIncomingPackets[segment].flags = 0;
        SCRL_ResetPacket(&(g_skyIncomingPackets[segment]));
        g_skyCloudPackets[segment].flags = 0;
        SCRL_ResetPacket(&(g_skyCloudPackets[segment]));
        g_skyPackets[segment].normalizedX3 = 0.98999995f;
        g_skyIncomingPackets[segment].normalizedX3 = 0.98999995f;
    } while (++segment < 4);
    segment = 0;
    do {
        g_skyUpperPackets[segment].flags = 0;
        SCRL_ResetPacket(&(g_skyUpperPackets[segment]));
        g_skyIncomingUpperPackets[segment].flags = 0;
        SCRL_ResetPacket(&(g_skyIncomingUpperPackets[segment]));
        g_skyUpperPackets[segment].normalizedX3 = 0.0f;
        g_skyUpperPackets[segment].normalizedY1 = 0.0f;
        g_skyUpperPackets[segment].normalizedY2 = 1.0f;
        g_skyUpperPackets[segment].normalizedX2 = 9.0f;
        g_skyIncomingUpperPackets[segment].normalizedX3 = 0.0f;
        g_skyIncomingUpperPackets[segment].normalizedY1 = 0.0f;
        g_skyIncomingUpperPackets[segment].normalizedY2 = 1.0f;
        g_skyIncomingUpperPackets[segment].normalizedX2 = 9.0f;
    } while (++segment < 4);
}

void SCRL_SetVerticalOffset(int16_t offset) {
    g_spriteVerticalOffset = offset;
}

int32_t SCRL_GetVerticalOffset() {
    return g_spriteVerticalOffset;
}

void SCRL_SetHorizontalOffset(int16_t offset) {
    g_spriteHorizontalOffset = offset;
}

int32_t SCRL_GetHorizontalOffset() {
    return g_spriteHorizontalOffset;
}

void SCRL_CopyCurrentTextureNames(const char *path, const char *file) {
    strcpy(g_skyTextures[0].path, path);
    strcpy(g_skyTextures[0].file, file);
}

void SCRL_CopySpriteSlotNames(const char *path, const char *file, int32_t slot) {
    const int8_t displacement = ((int8_t)(slot * kSkyNameCapacity));
    strcpy(((char *)(g_skySpritePaths)) + displacement, path);
    strcpy(((char *)(g_skySpriteFiles)) + displacement, file);
}

void SCRL_ReadSprite(const char *directory, const char *file) {
    char path[24];
    char filename[24];
    int32_t found;
    TaskData *data;
    if (g_skyMode)
        RefreshAndFreeCurrentSkyScroll();

    sprintf(path, kSkySpriteDirectory);
    strcpy(filename, file);
    found = CheckForFileAt(path, filename);
    switch (found) {
    case 0:
        data = ((TaskData *)(ReadFile(path, filename, SHEN_NAME4('S', 'C', 'R', 'L'))));
        break;
    case 2:
    case 3:
    case 4:
        strcpy(path, g_skySpritePaths[found - 2]);
        strcpy(filename, g_skySpriteFiles[found - 2]);
        data = g_skySpriteData[found - 2];
        break;
    }
    if (found != 1) {
        SCRL_CopyCurrentTextureNames(path, filename);
        LoadSpriteTexture(data, 0);
        if (!found)
            HLib_FreeTaskDataDefault(data);
    }
}

void SCRL_ReadSpriteSlot(const char *directory, const char *file, int32_t slot) {
    if (slot < 3) {
        char path[24];
        if (g_skySpriteLoaded[slot] == 1)
            HLib_FreeTaskDataDefault(g_skySpriteData[slot]);

        sprintf(path, kSkySpriteDirectory);
        g_skySpriteData[slot] = ((TaskData *)(ReadFile(path, file, SHEN_NAME4('S', 'C', 'R', 'L'))));
        g_skySpriteLoaded[slot] = 1;
        SCRL_CopySpriteSlotNames(path, file, slot);
    }
}

void LoadSCR(void *data, const char *name, int32_t slot) {
    if (slot < 3) {
        char path[24];
        char file[24];
        if (g_skySpriteLoaded[slot] == 1)
            HLib_FreeTaskDataDefault(g_skySpriteData[slot]);

        strcpy(path, "sprite");
        strcpy(file, name);
        g_skySpriteData[slot] = ((TaskData *)(data));
        g_skySpriteLoaded[slot] = 1;
        SCRL_CopySpriteSlotNames(path, file, slot);
    }
}

void LoadSCRL(void *data, const char *name) {
    char path[24];
    char file[24];
    if (g_skyMode)
        RefreshAndFreeCurrentSkyScroll();

    strcpy(path, kSkySpriteDirectory);
    strcpy(file, name);
    SCRL_CopyCurrentTextureNames(path, file);
    LoadSpriteTexture(data, 0);
}

void SCRL_SetCloudCornerColour(uint32_t colour, int32_t corner) {
    g_cloudXY[corner] = colour;
}

uint32_t SCRL_GetCloudCornerColour(int32_t corner) {
    return g_cloudXY[corner];
}

void SCRL_SetOverrideClearColour(uint32_t colour) {
    g_shouldOverrideClearColour = 1;
    g_overrideClearColour = colour;
}

uint32_t SCRL_GetOverrideClearColour() {
    return g_overrideClearColour;
}

void SCRL_SetShouldOverrideClearColour(uint32_t enabled) {
    g_shouldOverrideClearColour = enabled;
}

uint32_t SCRL_GetShouldOverrideClearColour() {
    return g_shouldOverrideClearColour;
}

char g_scrollRequestPath[24] = SHEN_ZERO;
char g_scrollRequestFile[24] = SHEN_ZERO;
int32_t g_scrollRequestFadeFrames = 0;
int32_t g_scrollFlag = 0;
void *g_scrollCurrentInfo = nullptr;
int32_t g_bShouldFreeActiveScroll = 0;
uint32_t g_skyLuminanceEnabled = 0;
uint16_t g_skyLuminanceHigh = 0;
uint16_t g_skyLuminanceMiddle = 0;
uint16_t g_skyLuminanceLow = 0;

void SCRL_ResetPendingRead() {
    int32_t index;
    for (index = 0; index < 24; index++) {
        g_scrollRequestPath[index] = 0;
        g_scrollRequestFile[index] = 0;
    }
    g_scrollRequestFadeFrames = 0;
    g_scrollFlag = 0;
    g_scrollCurrentInfo = nullptr;
    g_bShouldFreeActiveScroll = 1;
}

int32_t SCRL_IsBackgroundReadPending() {
    return g_scrollCurrentInfo && g_bShouldFreeActiveScroll ? 1 : 0;
}

#endif
