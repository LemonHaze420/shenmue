#include "shenmue_dc.h"
#include "s1/task/scrl_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/map_info_dc.h"
#include "s1/pvr_decoder_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/motion_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/texture_loader_dc.h"
#if SHENMUE_IS_S1
#include "s1/game_display_dc.h"
#include "s1/initialization_dc.h"
#include "s1/render_callbacks_dc.h"
#endif

#include <stdio.h>
#include <string.h>
#include <mathf.h>

#if SHENMUE_IS_DEMO
SHEN_ARRAY(SkyTextureRecord, 2, g_skyTextures) = SHEN_ZERO;
SHEN_ARRAY(int32_t, 3, g_skySpriteLoaded) = SHEN_ZERO;
SHEN_ARRAY(TaskData *, 3, g_skySpriteData) = SHEN_ZERO;
char g_skySpritePaths[3][kSkyNameCapacity] = SHEN_ZERO;
char g_skySpriteFiles[3][kSkyNameCapacity] = SHEN_ZERO;
#endif
SHEN_ARRAY(OriginalStrip, 4, g_skyPackets) = SHEN_ZERO;
SHEN_ARRAY(OriginalStrip, 4, g_skyUpperPackets) = SHEN_ZERO;
SHEN_ARRAY(OriginalStrip, 4, g_skyIncomingPackets) = SHEN_ZERO;
SHEN_ARRAY(OriginalStrip, 4, g_skyIncomingUpperPackets) = SHEN_ZERO;
SHEN_ARRAY(OriginalStrip, 4, g_skyCloudPackets) = SHEN_ZERO;
float g_skyScrollX = 0.0f;
float g_skyScrollY = 0.0f;
#if SHENMUE_IS_DEMO
uint32_t g_cloudXY[4] = SHEN_ZERO;
int32_t g_bSkyEnabled = 0;
int32_t g_skyTextureLoaded = 0;
uint32_t g_shouldOverrideClearColour = 0;
uint32_t g_overrideClearColour = 0;
uint32_t g_SkyClearColour = 0;
int32_t g_bShowSkyTexture = 0;
int32_t g_skyMode = 0;
int32_t g_skyFadeFrames = 0;
int32_t g_skyFadeSlot = 0;
int32_t g_skyFadeFreesSlot = 0;
int32_t g_shouldAdjustSky = 0;
uint32_t g_skyCorner = 0;
int32_t g_spriteVerticalOffset = 0;
int32_t g_spriteHorizontalOffset = 0;
char g_scrollRequestPath[kSkyNameCapacity] = SHEN_ZERO;
char g_scrollRequestFile[kSkyNameCapacity] = SHEN_ZERO;
int32_t g_scrollRequestFadeFrames = 0;
int32_t g_scrollFlag = 0;
void *g_scrollCurrentInfo = nullptr;
int32_t g_bShouldFreeActiveScroll = 0;
#endif

void ResetSkyPacket(OriginalStrip *strip) {
    strip->corner0 = 0xffffffffU;
    strip->vertexCount = 0;
    strip->normalizedY1 = 0.0f;
    strip->normalizedX2 = 0.0f;
    strip->normalizedY2 = 1.0f;
    strip->normalizedX3 = 1.0f;
    strip->normalizedY3 = 0.0f;
    strip->flags |= 0x408U;
}

void InitSky() {
    int32_t slot;
    int32_t letter;
    g_skyScrollX = 0.0f;
    g_skyScrollY = 0.0f;
    g_cloudXY[0] = 0;
    g_cloudXY[1] = 0;
    g_cloudXY[2] = 0;
    g_cloudXY[3] = 0;
    g_bSkyEnabled = 0;
    g_skyTextureLoaded = 0;
    g_shouldOverrideClearColour = 0;
    g_overrideClearColour = 0;
    g_SkyClearColour = 0;
    g_bShowSkyTexture = 1;
    g_skyMode = 0;
    g_skyFadeFrames = 0;
    g_skyFadeSlot = 0;
    g_skyFadeFreesSlot = 0;
    g_spriteVerticalOffset = 0;
    g_spriteHorizontalOffset = 0;
    for (slot = 0; slot < 3; ++slot) {
        g_skySpriteLoaded[slot] = 0;
        g_skySpriteData[slot] = nullptr;
        ClearSpriteSlotNames(slot);
    }
    ResetSkyTextureRecord(0);
    ResetSkyTextureRecord(1);
#if SHENMUE_IS_S1
    SCRL_ResetPendingRead();
#else
    for (letter = 0; letter < 16; ++letter) {
        g_scrollRequestPath[letter] = 0;
        g_scrollRequestFile[letter] = 0;
    }
    g_scrollRequestFadeFrames = 0;
    g_scrollFlag = 0;
    g_scrollCurrentInfo = nullptr;
    g_bShouldFreeActiveScroll = 1;
#endif
}

#if SHENMUE_IS_DEMO

void SCRL_ReadSprite(const char *path, const char *file) {
    char directory[20];
    char filename[16];
    int32_t found;
    void *data;
    if (g_skyMode)
        RefreshAndFreeCurrentSkyScroll();

    strcpy(directory, path);
    strcpy(filename, file);
    found = CheckForFileAt(directory, filename);
    if (found == 1)
        return;
    data = found ? g_skySpriteData[found - 2] : ReadFile(directory, filename, MAPINFO_SCRL);
    strcpy(g_skyTextures[0].path, directory);
    strcpy(g_skyTextures[0].file, filename);
    LoadSpriteTexture(data, 0);
    if (!found)
        HLib_FreeTaskDataDefault(((TaskData *)(data)));
}

void SCRL_ReadSpriteSlot(const char *path, const char *file, int32_t slot) {
    if (slot < 3) {
        if (g_skySpriteLoaded[slot] == 1)
            HLib_FreeTaskDataDefault(g_skySpriteData[slot]);
        g_skySpriteData[slot] = ((TaskData *)(ReadFile(path, file, MAPINFO_SCRL)));
        g_skySpriteLoaded[slot] = 1;
        strcpy(g_skySpritePaths[slot], path);
        strcpy(g_skySpriteFiles[slot], file);
    }
}

void SCRL_SetVerticalOffset(int32_t offset) {
    g_spriteVerticalOffset = ((int16_t)(offset));
}

void SCRL_SetHorizontalOffset(int32_t offset) {
    g_spriteHorizontalOffset = ((int16_t)(offset));
}
#endif

void UpdateClearColourForSky() {
    float shown;
    float incoming;
    uint32_t colour;
    int32_t shift;
    if (g_skyTextures[1].alpha
#if SHENMUE_IS_S1
        <=
#else
        ==
#endif
        0.0f) {
        g_SkyClearColour = g_skyTextures[0].clearColour;
        return;
    }
    shown = g_skyTextures[0].alpha / 255.0f;
    incoming = g_skyTextures[1].alpha / 255.0f;
    colour = 0;
    for (shift = 16; shift >= 0; shift -= 8) {
        float value = ((float)((g_skyTextures[0].clearColour >> shift) & 255U)) * shown;
        const float channel = ((float)((g_skyTextures[1].clearColour >> shift) & 255U));
        value = __builtin_fmaf(incoming, channel, value);
        colour |= (((uint32_t)(((int32_t)(value)))) & 255U) << shift;
    }
    g_SkyClearColour = colour;
}

#if SHENMUE_IS_DEMO

void SCRL_PollBackgroundRead() {
    char filename[20];
    PackSlot *const pack = ((PackSlot *)(g_scrollCurrentInfo));
    if (g_scrollFlag != 1 || !PACK_IsReady(pack) || !g_bShouldFreeActiveScroll)
        return;
    if (g_skySpriteLoaded[2] == 1)
        HLib_FreeTaskDataDefault(g_skySpriteData[2]);

    sprintf(filename, "%s.SPR", g_scrollRequestFile);
    g_skySpriteData[2] = ((TaskData *)(PACK_FindChunk(pack, filename, PACK_BIN)));
    g_skySpriteLoaded[2] = 1;
    strcpy(g_skySpritePaths[2], "scroll");
    strcpy(g_skySpriteFiles[2], filename);
    g_bShouldFreeActiveScroll = 0;
    ControlSkyTextureFlags(2, g_scrollRequestFadeFrames, 0);
}

void SetShouldLoadWeatherSprites(int32_t shouldLoad) {
    g_weatherCloudEnabled = shouldLoad;
    if (shouldLoad)
        return;
    if (g_skyMode)
        RefreshAndFreeCurrentSkyScroll();
    if (g_scrollFlag == 1 && g_scrollCurrentInfo && !PACK_IsReady(((PackSlot *)(g_scrollCurrentInfo)))) {
        int32_t index;
        PACK_CancelLoadingRead();
        for (index = 0; index < 16; ++index) {
            g_scrollRequestPath[index] = 0;
            g_scrollRequestFile[index] = 0;
        }
        g_scrollRequestFadeFrames = 0;
        g_scrollFlag = 0;
        g_scrollCurrentInfo = nullptr;
        g_bShouldFreeActiveScroll = 1;
    }
}
#endif

int32_t SCRL_ReadSkyNumber(const int32_t *chunk) {
    return !chunk ? -1 : chunk[2] < -1 ? 0 : chunk[2];
}

uint32_t SCRL_ReadVerticalOffset(const float *chunk) {
    return chunk ? ((uint32_t)(((int32_t)(chunk[2] * 8192.0f / 45.0f)))) & 0xffffU : 0;
}

uint32_t SCRL_ReadHorizontalOffset(const float *chunk) {
    return chunk ? ((uint32_t)(((int32_t)(chunk[2] * 8192.0f / 45.0f)))) & 0xffffU : 0;
}

static float ScrlMultiplyAdd(float first, float second, float sum) {
    sum = __builtin_fmaf(first, second, sum);
    return sum;
}

#if !SHENMUE_IS_S1
static void SkyPlaceCorner(float *x, float *y, float horizontalScale, float verticalScale) {
    if (horizontalScale != 1.0f)
        *x = ScrlMultiplyAdd(horizontalScale, *x - 320.0f, 320.0f);
    if (verticalScale != 1.0f)
        *y = ScrlMultiplyAdd(verticalScale, *y - 240.0f, 240.0f);
}

static void SkyRotateCorner(float *x, float *y, float sine, float cosine) {
    const float centredX = *x - 320.0f;
    const float centredY = *y - 240.0f;
    *x = (cosine * centredX - sine * centredY) + 320.0f;
    *y = ScrlMultiplyAdd(centredX, sine, cosine * centredY) + 240.0f;
}
#endif

static void SkyWriteCorner(OriginalStrip *strip, size_t corner, float x, float y, uint32_t colour) {
    (&strip->x0)[corner * 2] = x;
    (&strip->y0)[corner * 2] = y;
    (&strip->corner0)[corner] = colour;
}

void SCRL_Callback_0(TaskData *unused0) {
    uint32_t colour;
    SCRL_PollBackgroundRead();
    if (g_skyMode == 1)
        SCRL_AdvanceFade();
    UpdateClearColourForSky();
    if (g_bSkyEnabled && g_bShowSkyTexture
#if SHENMUE_IS_S1
        && g_bShouldDraw
#endif
    ) {
        Sky_BuildQuadsAndUVs();
#if SHENMUE_IS_S1
        SubmitRenderCallback(Sky_DrawQuads, nullptr);
#else
        Sky_DrawQuads(nullptr);
#endif
    }
    colour = g_shouldOverrideClearColour ? g_overrideClearColour : g_SkyClearColour;
    njSetBackColor(colour, colour, colour);
    if (g_shouldAdjustSky)
        Sky_PresentScreenQuad();
}

#if SHENMUE_IS_S1
void Sky_BuildQuadsAndUVs() {
    Vector3 direction;
    Vector3 eye;
    Vector3 target;
    float horizontalDistance;
    float verticalScale;
    int16_t cameraPitch;
    int32_t roll;
    float sine;
    float cosine;
    uint32_t colour;
    uint32_t incomingColour;
    int32_t mode;
    int32_t segment;
    int32_t corner;
    int32_t opaque;
    const int16_t yaw = ((int16_t)(ReturnCurrentFixed16Angle() + g_spriteHorizontalOffset));
    const float horizontalScale = 10922.0f / ((float)(CAME_GetFieldOfView()));
    g_skyScrollX = -(((float)(yaw)) * 0.058597327f);
    while (g_skyScrollX > 960.0f)
        g_skyScrollX -= 960.0f;
    while (g_skyScrollX < -960.0f)
        g_skyScrollX += 960.0f;

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    direction.x = target.x - eye.x;
    direction.y = target.y - eye.y;
    direction.z = target.z - eye.z;
    verticalScale = ((float)(((int32_t)((((((float)(((int32_t)(ArcTanFixed(tanf(0.52355135f) * 0.75f))))) / 10430.378f) * 360.0f) / 3.1415f) *
                                         8192.0f / 45.0f)) & 0xffff)) / ((float)(g_cameState.verticalFieldOfView));
    horizontalDistance = SHEN_SQRT(ScrlMultiplyAdd(direction.x, direction.x, direction.z * direction.z));
    if (SHEN_FABS(direction.y) >= 0.001f || SHEN_FABS(horizontalDistance) >= 0.001f)
        cameraPitch = ((int16_t)(ArcTan2Fixed(direction.y, horizontalDistance)));
    else
        cameraPitch = 0;
    g_skyScrollY = ((float)(((int16_t)(cameraPitch + g_spriteVerticalOffset)))) *
        (65536.0f / ((float)(((int32_t)((((((float)(((int32_t)(ArcTanFixed(tanf(0.52355135f) * 0.75f))))) / 10430.378f) * 360.0f) / 3.1415f) *
                                       8192.0f / 45.0f)) & 0xffff))) *
        0.0073242188f;
    roll = CAME_GetRollAngle();
    sine = CalculateFixedSine(((uint32_t)(roll)));
    cosine = CalculateFixedCosine(((uint32_t)(roll)));

    colour = (((uint32_t)(((int32_t)(g_skyTextures[0].alpha)))) << 24) | 0xffffffU;
    mode = g_skyMode;
    if (mode)
        incomingColour = (((uint32_t)(((int32_t)(g_skyTextures[1].alpha)))) << 24) | 0xffffffU;
    for (segment = 0; segment < 4; ++segment) {
        const float centreX = g_skyScrollX + kSkySegmentCentres[segment].x;
        const float centreY = g_skyScrollY + kSkySegmentCentres[segment].y;
        for (corner = 0; corner < 4; ++corner) {
            float cloudX;
            float cloudY;
            float x = kSkyQuadCorners[corner].x + centreX;
            float y;
            if (horizontalScale != 1.0f)
                x = ScrlMultiplyAdd(horizontalScale, x - 320.0f, 320.0f);
            y = centreY + kSkyQuadCorners[corner].y;
            if (verticalScale != 1.0f)
                y = ScrlMultiplyAdd(verticalScale, y - 240.0f, 240.0f);
            if (corner >= 2) {
                cloudX = x;
                cloudY = y;
                if (cloudY < 620.0f)
                    cloudY = 620.0f;
            }
            if (roll) {
                const float centredX = x - 320.0f;
                const float centredY = y - 240.0f;
                x = (cosine * centredX - sine * centredY) + 320.0f;
                y = ScrlMultiplyAdd(centredX, sine, cosine * centredY) + 240.0f;
                if (corner >= 2) {
                    const float cloudCentredX = cloudX - 320.0f;
                    const float cloudCentredY = cloudY - 240.0f;
                    cloudX = (cosine * cloudCentredX - sine * cloudCentredY) + 320.0f;
                    cloudY = ScrlMultiplyAdd(cloudCentredX, sine, cosine * cloudCentredY) + 240.0f;
                }
            }
            SkyWriteCorner(&(g_skyPackets[segment]), corner, x, y, colour);
            if (mode)
                SkyWriteCorner(&(g_skyIncomingPackets[segment]), corner, x, y, incomingColour);
            if (corner >= 2)
                SkyWriteCorner(&(g_skyCloudPackets[segment]), corner, cloudX, cloudY, g_cloudXY[corner]);
        }
    }
    if (g_skyTextures[0].hasUpper)
        colour = (((uint32_t)(((int32_t)(g_skyTextures[0].alpha)))) << 24) | 0xffffffU;
    else
        colour = (((uint32_t)(((int32_t)(g_skyTextures[0].alpha)))) << 24) | g_skyTextures[0].upperColour;
    if (mode) {
        if (g_skyTextures[1].hasUpper)
            incomingColour = (((uint32_t)(((int32_t)(g_skyTextures[1].alpha)))) << 24) | 0xffffffU;
        else
            incomingColour = (((uint32_t)(((int32_t)(g_skyTextures[1].alpha)))) << 24) | g_skyTextures[1].upperColour;
    }
    for (segment = 0; segment < 4; ++segment) {
        const float centreX = g_skyScrollX + kSkyUpperCentres[segment].x;
        const float centreY = g_skyScrollY + kSkyUpperCentres[segment].y;
        for (corner = 0; corner < 4; ++corner) {
            float x = kSkyUpperCorners[corner].x + centreX;
            float y;
            if (horizontalScale != 1.0f)
                x = ScrlMultiplyAdd(horizontalScale, x - 320.0f, 320.0f);
            y = kSkyUpperCorners[corner].y + centreY;
            if (verticalScale != 1.0f)
                y = ScrlMultiplyAdd(verticalScale, y - 240.0f, 240.0f);
            if (roll) {
                const float centredX = x - 320.0f;
                const float centredY = y - 240.0f;
                x = (cosine * centredX - sine * centredY) + 320.0f;
                y = ScrlMultiplyAdd(centredX, sine, cosine * centredY) + 240.0f;
            }
            SkyWriteCorner(&(g_skyUpperPackets[segment]), corner, x, y, colour);
            if (corner < 2)
                SkyWriteCorner(&(g_skyCloudPackets[segment]), corner, x, y, g_cloudXY[corner]);
            if (mode)
                SkyWriteCorner(&(g_skyIncomingUpperPackets[segment]), corner, x, y, incomingColour);
        }
    }
    opaque = g_skyTextures[0].alpha == 255.0f;
    if (opaque) {
        for (segment = 0; segment < 4; ++segment)
            g_skyPackets[segment].flags &= ~0x400U;
    } else {
        for (segment = 0; segment < 4; ++segment)
            g_skyPackets[segment].flags |= 0x400U;
    }
}
#else
void Sky_BuildQuadsAndUVs() {
    Vector3 eye;
    Vector3 target;
    Vector3 direction;
    float horizontalDistance;
    float verticalScale;
    int16_t cameraPitch;
    int16_t pitch;
    int32_t roll;
    float sine;
    float cosine;
    uint32_t cloudColours[4];
    SkyTextureRecord *shown;
    SkyTextureRecord *incoming;
    uint32_t shownAlpha;
    uint32_t incomingAlpha;
    size_t segment;
    uint32_t shownUpperColour;
    uint32_t incomingUpperColour;
    const int16_t yaw = ((int16_t)(ReturnCurrentFixed16Angle() + g_spriteHorizontalOffset));
    const float horizontalScale = 10922.0f / ((float)(CAME_GetFieldOfView()));
    uint32_t rangeIndex;
    g_skyScrollX = -(((float)(yaw)) * 0.058597326f);
    while (g_skyScrollX > 960.0f)
        g_skyScrollX -= 960.0f;
    while (g_skyScrollX < -960.0f)
        g_skyScrollX += 960.0f;

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    direction.x = target.x - eye.x;
    direction.y = target.y - eye.y;
    direction.z = target.z - eye.z;
    verticalScale = kSkyVerticalProjection /
        ((float)(
            CAME_GetTaskData()->verticalFieldOfView
            ));
    horizontalDistance = SHEN_SQRT(ScrlMultiplyAdd(direction.x, direction.x, direction.z * direction.z));
    cameraPitch = 0;
        cameraPitch = ((int16_t)(Shenmue_Atan2Fixed(direction.y, horizontalDistance)));
    pitch = ((int16_t)(cameraPitch + g_spriteVerticalOffset));
    g_skyScrollY = ((65536.0f / kSkyVerticalProjection) * ((float)(pitch))) * 0.0073242188f;
    roll = CAME_GetRollAngle();
    sine = CalculateFixedSine(((uint32_t)(roll)));
    cosine = CalculateFixedCosine(((uint32_t)(roll)));

    memcpy(cloudColours, g_cloudXY, sizeof(cloudColours));
    shown = &(g_skyTextures[0]);
    incoming = &(g_skyTextures[1]);
    shownAlpha = ((uint32_t)(((int32_t)(shown->alpha)))) << 24;
    incomingAlpha = ((uint32_t)(((int32_t)(incoming->alpha)))) << 24;
    for (segment = 0; segment < 4; ++segment) {
        size_t corner;
        const float centreX = g_skyScrollX + kSkySegmentCentres[segment].x;
        const float centreY = g_skyScrollY + kSkySegmentCentres[segment].y;
        for (corner = 0; corner < 4; ++corner) {
            float cloudX;
            float cloudY;
            float x = kSkyQuadCorners[corner].x + centreX;
            float y = centreY + kSkyQuadCorners[corner].y;
            SkyPlaceCorner(&x, &y, horizontalScale, verticalScale);
            cloudX = x;
            cloudY = y;
            if (corner < 2) {
                cloudY = (cloudY - g_skyScrollY) - 40.0f;
                if (cloudY > 0.0f)
                    cloudY = 0.0f;
            } else if (cloudY < 480.0f) {
                cloudY = 480.0f;
            }
            if (roll) {
                SkyRotateCorner(&x, &y, sine, cosine);
                SkyRotateCorner(&cloudX, &cloudY, sine, cosine);
            }
            SkyWriteCorner(&(g_skyPackets[segment]), corner, x, y, shownAlpha | 0xffffffU);
            if (g_skyMode)
                SkyWriteCorner(&(g_skyIncomingPackets[segment]), corner, x, y, incomingAlpha | 0xffffffU);
                SkyWriteCorner(&(g_skyCloudPackets[segment]), corner, cloudX, cloudY, cloudColours[corner]);
        }
    }
    shownUpperColour = shownAlpha | (shown->hasUpper ? 0xffffffU : shown->upperColour);
    incomingUpperColour = incomingAlpha | (incoming->hasUpper ? 0xffffffU : incoming->upperColour);
    for (segment = 0; segment < 4; ++segment) {
        size_t corner;
        const float centreX = g_skyScrollX + kSkyUpperCentres[segment].x;
        const float centreY = g_skyScrollY + kSkyUpperCentres[segment].y;
        for (corner = 0; corner < 4; ++corner) {
            float x = kSkyUpperCorners[corner].x + centreX;
            float y = kSkyUpperCorners[corner].y + centreY;
            SkyPlaceCorner(&x, &y, horizontalScale, verticalScale);
            if (roll)
                SkyRotateCorner(&x, &y, sine, cosine);
            SkyWriteCorner(&(g_skyUpperPackets[segment]), corner, x, y, shownUpperColour);
            if (g_skyMode)
                SkyWriteCorner(&(g_skyIncomingUpperPackets[segment]), corner, x, y, incomingUpperColour);
        }
    }
    for (rangeIndex = 0; rangeIndex < sizeof(g_skyPackets) / sizeof((g_skyPackets)[0]); ++rangeIndex) {
        if (shown->alpha == 255.0f)
            (g_skyPackets)[rangeIndex].flags &= ~0x400U;
        else
            (g_skyPackets)[rangeIndex].flags |= 0x400U;
    }
}
#endif

void Sky_DrawQuads(void *unused0) {
#if SHENMUE_IS_S1
#else
    bool drawClouds;
#endif
    uint32_t cloudColours[4];
#if SHENMUE_IS_S1
    bool drawClouds;
#endif
    SkyTextureRecord *shown;
    SkyTextureRecord *incoming;
    int32_t mode;
    size_t segment;
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
#endif

    memcpy(cloudColours, g_cloudXY, sizeof(cloudColours));
#if SHENMUE_IS_S1
    drawClouds = (cloudColours[0] | cloudColours[2]) & 0xff000000U;
#else
    drawClouds = (cloudColours[0] | cloudColours[1] | cloudColours[2] | cloudColours[3]) & 0xff000000U;
#endif
    shown = &(g_skyTextures[0]);
    incoming = &(g_skyTextures[1]);
    mode = g_skyMode;
    for (segment = 0; segment < 4; ++segment) {
        size_t corner;
        const OriginalStrip *cloud = &(g_skyCloudPackets[segment]);
        float minimum = cloud->x0;
        float maximum = cloud->x0;
        for (corner = 1; corner < 4; ++corner) {
            const float x = (&cloud->x0)[corner * 2];
            if (minimum > x)
                minimum = x;
            if (x > maximum)
                maximum = x;
        }
        if ((minimum < 0.0f && maximum < 0.0f) || (minimum > 640.0f && maximum > 640.0f))
            continue;
        SetRenderFlags_UnmapAndDraw_0(&g_skyPackets[segment], shown->surface, -10000.0f);
        if (shown->hasUpper)
            SetRenderFlags_UnmapAndDraw_0(&g_skyUpperPackets[segment], shown->upperSurface, -10000.0f);
        else
            DrawOriginalStrip(&g_skyUpperPackets[segment], -10000.0f);
        if (mode) {
            SetRenderFlags_UnmapAndDraw_0(&g_skyIncomingPackets[segment], incoming->surface, -9999.0f);
            if (incoming->hasUpper)
                SetRenderFlags_UnmapAndDraw_0(&g_skyIncomingUpperPackets[segment], incoming->upperSurface, -9999.0f);
            else
                DrawOriginalStrip(&g_skyIncomingUpperPackets[segment], -9999.0f);
        }
        if (drawClouds)
            DrawOriginalStrip(&g_skyCloudPackets[segment], -9998.0f);
    }
}

void Sky_PresentScreenQuad() {
    OriginalStrip strip;
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
#endif

    strip.flags = 0;
    strip.corner0 = g_skyCorner;
    strip.vertexCount = 0;
    strip.normalizedY1 = 0.0f;
    strip.normalizedX2 = 0.0f;
    strip.normalizedY2 = 1.0f;
    strip.normalizedX3 = 1.0f;
    strip.normalizedY3 = 0.0f;
    AdjustAspectRatioMatrix(&strip, 5, 320, 240, 640, 480, 0);
    strip.flags |= 0x400U;
    DrawOriginalStrip(&strip, 5.0f);
}

#if SHENMUE_IS_DEMO

void ReadSCRL(int32_t sky, uint32_t vertical, uint32_t horizontal, int32_t unused0) {
    int32_t segment;
    InitSky();
    g_spriteVerticalOffset = ((int32_t)(vertical));
    g_spriteHorizontalOffset = ((int32_t)(horizontal));
    if (sky == -1) {
        g_bShowSkyTexture = 0;
    } else {
        char directory[20];
        char filename[16];
        sprintf(directory, "scroll");
        sprintf(filename, "SCROLL%02d.SPR", sky);
        SCRL_ReadSprite(directory, filename);
    }
    g_bSkyEnabled = 1;
    for (segment = 0; segment < 4; ++segment) {
        g_skyPackets[segment].flags = 0;
        ResetSkyPacket(&g_skyPackets[segment]);
        g_skyIncomingPackets[segment].flags = 0;
        ResetSkyPacket(&g_skyIncomingPackets[segment]);
        g_skyCloudPackets[segment].flags = 0;
        ResetSkyPacket(&g_skyCloudPackets[segment]);
        g_skyPackets[segment].normalizedX3 = 0.99f;
        g_skyIncomingPackets[segment].normalizedX3 = 0.99f;
    }
    for (segment = 0; segment < 4; ++segment) {
        g_skyUpperPackets[segment].flags = 0;
        ResetSkyPacket(&g_skyUpperPackets[segment]);
        g_skyIncomingUpperPackets[segment].flags = 0;
        ResetSkyPacket(&g_skyIncomingUpperPackets[segment]);
        g_skyUpperPackets[segment].normalizedX3 = 0.0f;
        g_skyUpperPackets[segment].normalizedY1 = 0.0f;
        g_skyUpperPackets[segment].normalizedY2 = 1.0f;
        g_skyUpperPackets[segment].normalizedX2 = 8.0f;
        g_skyIncomingUpperPackets[segment].normalizedX3 = 0.0f;
        g_skyIncomingUpperPackets[segment].normalizedY1 = 0.0f;
        g_skyIncomingUpperPackets[segment].normalizedY2 = 1.0f;
        g_skyIncomingUpperPackets[segment].normalizedX2 = 8.0f;
    }
}
#endif

void LoadSPR_0(const void *chunk) {
    const int32_t *entry;
    char directory[kSkyNameCapacity];
    int32_t index;
    if (!chunk)
        return;
    entry = ((const int32_t *)(chunk)) + 2;

#if SHENMUE_IS_S1
    sprintf(directory, "sprite");
#else
    sprintf(directory, "scroll");
#endif
    for (index = 0; index < 3 && entry[0] != -1; ++index, entry += 2) {
        char filename[kSkyNameCapacity];
        sprintf(filename, "SCROLL%02d.SPR", entry[1]);
        if (entry[0] < 3)
            SCRL_ReadSpriteSlot(directory, filename, entry[0]);
    }
}

Task *SCRL_Init(int16_t queue) {
    Task *const task = HLib_EnqueueTaskWithParameter(SCRL_Callback_0, queue, 6, sizeof(ScrollTaskData));
    ScrollTaskData *const data = ((ScrollTaskData *)(HLib_GetTaskDataForTask(task)));
    data->state = 0;
    return task;
}

#endif

const SHEN_ARRAY(Vector2, 4, kSkySegmentCentres) = {
    SHEN_ARRAY_BEGIN{-1440.0f, 60.0f}, {-480.0f, 60.0f}, {480.0f, 60.0f}, {1440.0f, 60.0f} SHEN_ARRAY_END};

const SHEN_ARRAY(Vector2, 4, kSkyQuadCorners) = {
    SHEN_ARRAY_BEGIN{-480.0f, -240.0f}, {480.0f, -240.0f}, {-480.0f, 240.0f}, {480.0f, 240.0f} SHEN_ARRAY_END};
