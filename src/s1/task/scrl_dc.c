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

const SHEN_ARRAY(Vector2, 4, kSkySegmentCentres) = {
    SHEN_ARRAY_BEGIN{-1440.0f, 60.0f}, {-480.0f, 60.0f}, {480.0f, 60.0f}, {1440.0f, 60.0f} SHEN_ARRAY_END};

const SHEN_ARRAY(Vector2, 4, kSkyQuadCorners) = {
    SHEN_ARRAY_BEGIN{-480.0f, -240.0f}, {480.0f, -240.0f}, {-480.0f, 240.0f}, {480.0f, 240.0f} SHEN_ARRAY_END};

#if SHENMUE_IS_DEMO
static const SHEN_ARRAY(Vector2, 4, kSkyUpperCentres) = {
    SHEN_ARRAY_BEGIN{-1440.0f, -676.0f}, {-480.0f, -676.0f}, {480.0f, -676.0f}, {1440.0f, -676.0f} SHEN_ARRAY_END};
static const SHEN_ARRAY(Vector2, 4, kSkyUpperCorners) = {
    SHEN_ARRAY_BEGIN{-480.0f, -496.0f}, {480.0f, -496.0f}, {-480.0f, 496.0f}, {480.0f, 496.0f} SHEN_ARRAY_END};
#else
static const SHEN_ARRAY(Vector2, 4, kSkyUpperCentres) = {
    SHEN_ARRAY_BEGIN{-1440.0f, -807.75f}, {-480.0f, -807.75f}, {480.0f, -807.75f}, {1440.0f, -807.75f} SHEN_ARRAY_END};
static const SHEN_ARRAY(Vector2, 4, kSkyUpperCorners) = {
    SHEN_ARRAY_BEGIN{-480.0f, -627.75f}, {480.0f, -627.75f}, {-480.0f, 627.75f}, {480.0f, 627.75f} SHEN_ARRAY_END};
#endif

#if SHENMUE_IS_DEMO
static const float kSkyVerticalProjection = 8523.0f;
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
SkyScrollState g_skyScroll = SHEN_ZERO;
#if SHENMUE_IS_DEMO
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
    g_skyScroll.x = 0.0f;
    g_skyScroll.y = 0.0f;
    g_skyScroll.cloudColours[0] = 0;
    g_skyScroll.cloudColours[1] = 0;
    g_skyScroll.cloudColours[2] = 0;
    g_skyScroll.cloudColours[3] = 0;
    g_skyScroll.enabled = 0;
    g_skyScroll.textureLoaded = 0;
    g_skyScroll.shouldOverrideClearColour = 0;
    g_skyScroll.overrideClearColour = 0;
    g_skyScroll.clearColour = 0;
    g_skyScroll.showSkyTexture = 1;
    g_skyScroll.mode = 0;
    g_skyScroll.fadeFrames = 0;
    g_skyScroll.fadeSlot = 0;
    g_skyScroll.fadeFreesSlot = 0;
    g_skyScroll.verticalOffset = 0;
    g_skyScroll.horizontalOffset = 0;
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
    if (g_skyScroll.mode)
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
    g_skyScroll.verticalOffset = ((int16_t)(offset));
}

int32_t GetSpriteVerticalOffset() {
    return g_skyScroll.verticalOffset;
}

void SCRL_SetHorizontalOffset(int32_t offset) {
    g_skyScroll.horizontalOffset = ((int16_t)(offset));
}
#endif

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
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
        g_skyScroll.clearColour = g_skyTextures[0].clearColour;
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
    g_skyScroll.clearColour = colour;
}
#endif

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
    if (g_skyScroll.mode)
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
    int32_t sky;
    if (!chunk)
        return -1;
    sky = chunk[2];
    if (sky < -1)
        sky = 0;
    return sky;
}

uint32_t SCRL_ReadVerticalOffset(const float *chunk) {
    return chunk ? ((uint32_t)(((int32_t)(chunk[2] * 8192.0f / 45.0f)))) & 0xffffU : 0;
}

uint32_t SCRL_ReadHorizontalOffset(const float *chunk) {
    return chunk ? ((uint32_t)(((int32_t)(chunk[2] * 8192.0f / 45.0f)))) & 0xffffU : 0;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#define SKY_QUAD_CORNER (*corners)
#define SKY_UPPER_CORNER (*corners)
#define ScrlMultiplyAdd(first, second, sum) ((first) * (second) + (sum))
#else
#define SKY_QUAD_CORNER kSkyQuadCorners[corner]
#define SKY_UPPER_CORNER kSkyUpperCorners[corner]
static float ScrlMultiplyAdd(float first, float second, float sum) {
    sum = __builtin_fmaf(first, second, sum);
    return sum;
}
#endif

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

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
static void SkyWriteCorner(OriginalStrip *strip, size_t corner, float x, float y, uint32_t colour) {
    (&strip->x0)[corner * 2] = x;
    (&strip->y0)[corner * 2] = y;
    (&strip->corner0)[corner] = colour;
}
#endif

void SCRL_Callback_0(TaskData *unused0) {
    uint32_t colour;
    const SkyScrollState *scroll;
    SCRL_PollBackgroundRead();
    scroll = &g_skyScroll;
    if (scroll->mode == 1)
        SCRL_AdvanceFade();
    UpdateClearColourForSky();
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    if (g_bShouldDraw && scroll->enabled && scroll->showSkyTexture) {
#else
    if (scroll->enabled && scroll->showSkyTexture
#if SHENMUE_IS_S1
        && g_bShouldDraw
#endif
    ) {
#endif
        Sky_BuildQuadsAndUVs();
#if SHENMUE_IS_S1
        SubmitRenderCallback(Sky_DrawQuads, nullptr);
#else
        Sky_DrawQuads(nullptr);
#endif
    }
    colour = scroll->shouldOverrideClearColour ? scroll->overrideClearColour : scroll->clearColour;
    njSetBackColor(colour, colour, colour);
    if (scroll->screenTintEnabled)
        Sky_PresentScreenQuad();
}

#if SHENMUE_IS_S1
#if !defined(SHENMUE_S1_SHC)
static inline int32_t CAME_GetVerticalFieldOfView(void) {
    return g_cameState.verticalFieldOfView;
}
#endif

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
#if defined(SHENMUE_S1_SHC)
    OriginalStrip *shown;
    OriginalStrip *incoming;
    OriginalStrip *cloud;
    const Vector2 *centres;
    const Vector2 *quadCorners;
#endif
    const int32_t angle = ReturnCurrentFixed16Angle();
    const int32_t yaw = angle + g_skyScroll.horizontalOffset;
    const float horizontalScale = 10922.0f / ((float)(CAME_GetFieldOfView()));
    g_skyScroll.x = -(((float)((int16_t)yaw)) * 0.058597327f);
    while (g_skyScroll.x > 960.0f)
        g_skyScroll.x -= 960.0f;
    while (g_skyScroll.x < -960.0f)
        g_skyScroll.x += 960.0f;

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    direction.x = target.x - eye.x;
    direction.y = target.y - eye.y;
    direction.z = target.z - eye.z;
    verticalScale = ((float)(((int32_t)((((((float)(((int32_t)(ArcTanFixed(tanf(0.52355135f) * 0.75f))))) / 10430.378f) * 360.0f) / 3.1415f) *
                                         8192.0f / 45.0f)) & 0xffff)) / ((float)(CAME_GetVerticalFieldOfView()));
    horizontalDistance = SHEN_SQRT(ScrlMultiplyAdd(direction.x, direction.x, direction.z * direction.z));
    if (SHEN_FABS(direction.y) >= 0.001f || SHEN_FABS(horizontalDistance) >= 0.001f)
        cameraPitch = ((int16_t)(ArcTan2Fixed(direction.y, horizontalDistance)));
    else
        cameraPitch = 0;
    g_skyScroll.y = ((float)(((int16_t)(cameraPitch + g_skyScroll.verticalOffset)))) *
        (65536.0f / ((float)(((int32_t)((((((float)(((int32_t)(ArcTanFixed(tanf(0.52355135f) * 0.75f))))) / 10430.378f) * 360.0f) / 3.1415f) *
                                       8192.0f / 45.0f)) & 0xffff))) *
        0.0073242188f;
    roll = CAME_GetRollAngle();
    sine = CalculateFixedSine(((uint32_t)(roll)));
    cosine = CalculateFixedCosine(((uint32_t)(roll)));

    colour = (((uint32_t)(((int32_t)(g_skyTextures[0].alpha)))) << 24) | 0xffffffU;
    mode = g_skyScroll.mode;
    if (mode)
        incomingColour = (((uint32_t)(((int32_t)(g_skyTextures[1].alpha)))) << 24) | 0xffffffU;
#if defined(SHENMUE_S1_SHC)
    shown = g_skyPackets;
    incoming = g_skyIncomingPackets;
    cloud = g_skyCloudPackets;
    centres = kSkySegmentCentres;
    quadCorners = kSkyQuadCorners;
    segment = 4;
    while (segment--) {
        const float centreX = g_skyScroll.x + centres->x;
        const float centreY = g_skyScroll.y + centres->y;
        const Vector2 *corners = quadCorners;
        Vector2 *shownXY = (Vector2 *)&shown->x0;
        Vector2 *incomingXY = (Vector2 *)&incoming->x0;
        Vector2 *cloudXY = (Vector2 *)&cloud->x0;
        uint32_t *shownColours = &shown->corner0;
        uint32_t *incomingColours = &incoming->corner0;
        uint32_t *cloudColours = &cloud->corner0;
#else
    for (segment = 0; segment < 4; ++segment) {
        const float centreX = g_skyScroll.x + kSkySegmentCentres[segment].x;
        const float centreY = g_skyScroll.y + kSkySegmentCentres[segment].y;
#endif
        for (corner = 0; corner < 4; ++corner) {
            float cloudX;
            float cloudY;
            float x = SKY_QUAD_CORNER.x + centreX;
            float y;
            if (horizontalScale != 1.0f)
                x = ScrlMultiplyAdd(horizontalScale, x - 320.0f, 320.0f);
            y = centreY + SKY_QUAD_CORNER.y;
            if (verticalScale != 1.0f)
                y = ScrlMultiplyAdd(verticalScale, y - 240.0f, 240.0f);
            if (corner >= 2) {
                cloudX = x;
                if ((cloudY = y) < 620.0f)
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
#if defined(SHENMUE_S1_SHC)
            shownXY->x = x;
            shownXY->y = y;
            *shownColours = colour;
            if (mode) {
                incomingXY->x = x;
                incomingXY->y = y;
                *incomingColours = incomingColour;
            }
            if (corner >= 2) {
                cloudXY->x = cloudX;
                cloudXY->y = cloudY;
                *cloudColours = g_skyScroll.cloudColours[corner];
            }
            ++shownXY;
            ++incomingXY;
            ++cloudXY;
            ++shownColours;
            ++incomingColours;
            ++cloudColours;
            ++corners;
#else
            SkyWriteCorner(&(g_skyPackets[segment]), corner, x, y, colour);
            if (mode)
                SkyWriteCorner(&(g_skyIncomingPackets[segment]), corner, x, y, incomingColour);
            if (corner >= 2)
                SkyWriteCorner(&(g_skyCloudPackets[segment]), corner, cloudX, cloudY, g_skyScroll.cloudColours[corner]);
#endif
        }
#if defined(SHENMUE_S1_SHC)
        ++shown;
        ++incoming;
        ++cloud;
        ++centres;
#endif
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
#if defined(SHENMUE_S1_SHC)
    shown = g_skyUpperPackets;
    incoming = g_skyIncomingUpperPackets;
    cloud = g_skyCloudPackets;
    centres = kSkyUpperCentres;
    quadCorners = kSkyUpperCorners;
    segment = 4;
    while (segment) {
        const float centreX = g_skyScroll.x + centres->x;
        const float centreY = g_skyScroll.y + centres->y;
        const Vector2 *corners = quadCorners;
        Vector2 *shownXY = (Vector2 *)&shown->x0;
        Vector2 *incomingXY = (Vector2 *)&incoming->x0;
        Vector2 *cloudXY = (Vector2 *)&cloud->x0;
        uint32_t *shownColours = &shown->corner0;
        uint32_t *incomingColours = &incoming->corner0;
        uint32_t *cloudColours = &cloud->corner0;
#else
    for (segment = 0; segment < 4; ++segment) {
        const float centreX = g_skyScroll.x + kSkyUpperCentres[segment].x;
        const float centreY = g_skyScroll.y + kSkyUpperCentres[segment].y;
#endif
        for (corner = 0; corner < 4; ++corner) {
            float x = SKY_UPPER_CORNER.x + centreX;
            float y;
            if (horizontalScale != 1.0f)
                x = ScrlMultiplyAdd(horizontalScale, x - 320.0f, 320.0f);
            y = SKY_UPPER_CORNER.y + centreY;
            if (verticalScale != 1.0f)
                y = ScrlMultiplyAdd(verticalScale, y - 240.0f, 240.0f);
            if (roll) {
                const float centredX = x - 320.0f;
                const float centredY = y - 240.0f;
                x = (cosine * centredX - sine * centredY) + 320.0f;
                y = ScrlMultiplyAdd(centredX, sine, cosine * centredY) + 240.0f;
            }
#if defined(SHENMUE_S1_SHC)
            shownXY->x = x;
            shownXY->y = y;
            *shownColours = colour;
            if (corner < 2) {
                cloudXY->x = x;
                cloudXY->y = y;
                *cloudColours = g_skyScroll.cloudColours[corner];
            }
            if (mode) {
                incomingXY->x = x;
                incomingXY->y = y;
                *incomingColours = incomingColour;
            }
            ++shownXY;
            ++incomingXY;
            ++cloudXY;
            ++shownColours;
            ++incomingColours;
            ++cloudColours;
            ++corners;
#else
            SkyWriteCorner(&(g_skyUpperPackets[segment]), corner, x, y, colour);
            if (corner < 2)
                SkyWriteCorner(&(g_skyCloudPackets[segment]), corner, x, y, g_skyScroll.cloudColours[corner]);
            if (mode)
                SkyWriteCorner(&(g_skyIncomingUpperPackets[segment]), corner, x, y, incomingColour);
#endif
        }
#if defined(SHENMUE_S1_SHC)
        --segment;
        ++shown;
        ++incoming;
        ++cloud;
        ++centres;
#endif
    }
#if defined(SHENMUE_S1_SHC)
    opaque = 0;
    if (g_skyTextures[0].alpha == 255.0f)
        opaque = 1;
#else
    opaque = g_skyTextures[0].alpha == 255.0f;
#endif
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
    const int16_t yaw = ((int16_t)(ReturnCurrentFixed16Angle() + g_skyScroll.horizontalOffset));
    const float horizontalScale = 10922.0f / ((float)(CAME_GetFieldOfView()));
    uint32_t rangeIndex;
    g_skyScroll.x = -(((float)(yaw)) * 0.058597326f);
    while (g_skyScroll.x > 960.0f)
        g_skyScroll.x -= 960.0f;
    while (g_skyScroll.x < -960.0f)
        g_skyScroll.x += 960.0f;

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
    pitch = ((int16_t)(cameraPitch + g_skyScroll.verticalOffset));
    g_skyScroll.y = ((65536.0f / kSkyVerticalProjection) * ((float)(pitch))) * 0.0073242188f;
    roll = CAME_GetRollAngle();
    sine = CalculateFixedSine(((uint32_t)(roll)));
    cosine = CalculateFixedCosine(((uint32_t)(roll)));

    memcpy(cloudColours, g_skyScroll.cloudColours, sizeof(cloudColours));
    shown = &(g_skyTextures[0]);
    incoming = &(g_skyTextures[1]);
    shownAlpha = ((uint32_t)(((int32_t)(shown->alpha)))) << 24;
    incomingAlpha = ((uint32_t)(((int32_t)(incoming->alpha)))) << 24;
    for (segment = 0; segment < 4; ++segment) {
        size_t corner;
        const float centreX = g_skyScroll.x + kSkySegmentCentres[segment].x;
        const float centreY = g_skyScroll.y + kSkySegmentCentres[segment].y;
        for (corner = 0; corner < 4; ++corner) {
            float cloudX;
            float cloudY;
            float x = kSkyQuadCorners[corner].x + centreX;
            float y = centreY + kSkyQuadCorners[corner].y;
            SkyPlaceCorner(&x, &y, horizontalScale, verticalScale);
            cloudX = x;
            cloudY = y;
            if (corner < 2) {
                cloudY = (cloudY - g_skyScroll.y) - 40.0f;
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
            if (g_skyScroll.mode)
                SkyWriteCorner(&(g_skyIncomingPackets[segment]), corner, x, y, incomingAlpha | 0xffffffU);
                SkyWriteCorner(&(g_skyCloudPackets[segment]), corner, cloudX, cloudY, cloudColours[corner]);
        }
    }
    shownUpperColour = shownAlpha | (shown->hasUpper ? 0xffffffU : shown->upperColour);
    incomingUpperColour = incomingAlpha | (incoming->hasUpper ? 0xffffffU : incoming->upperColour);
    for (segment = 0; segment < 4; ++segment) {
        size_t corner;
        const float centreX = g_skyScroll.x + kSkyUpperCentres[segment].x;
        const float centreY = g_skyScroll.y + kSkyUpperCentres[segment].y;
        for (corner = 0; corner < 4; ++corner) {
            float x = kSkyUpperCorners[corner].x + centreX;
            float y = kSkyUpperCorners[corner].y + centreY;
            SkyPlaceCorner(&x, &y, horizontalScale, verticalScale);
            if (roll)
                SkyRotateCorner(&x, &y, sine, cosine);
            SkyWriteCorner(&(g_skyUpperPackets[segment]), corner, x, y, shownUpperColour);
            if (g_skyScroll.mode)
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
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    SkyTextureRecord *shown;
    SkyTextureRecord *incoming;
    int32_t mode;
    int32_t drawClouds;
    int32_t segment;
    OriginalStrip *sky;
    OriginalStrip *upper;
    OriginalStrip *cloud;
    OriginalStrip *fade;
    OriginalStrip *fadeUpper;
    int32_t hasUpper;
    int32_t fadeHasUpper;
    if (!g_framePresentationPermission)
        return;

    drawClouds = 0;
    if (((const uint8_t *)g_skyScroll.cloudColours)[3] || ((const uint8_t *)g_skyScroll.cloudColours)[11])
        drawClouds = 1;
    sky = g_skyPackets;
    upper = g_skyUpperPackets;
    cloud = g_skyCloudPackets;
    mode = g_skyScroll.mode;
    hasUpper = g_skyTextures[0].hasUpper;
    if (mode) {
        fadeHasUpper = g_skyTextures[1].hasUpper;
        fade = g_skyIncomingPackets;
        fadeUpper = g_skyIncomingUpperPackets;
    }
    shown = &g_skyTextures[0];
    incoming = shown + 1;
    for (segment = 0; segment < 4; ++segment) {
        const Vector2 *point = (const Vector2 *)&cloud->x0;
        float minimum = point[0].x;
        float maximum;
        if (minimum > point[1].x)
            minimum = point[1].x;
        if (minimum > point[2].x)
            minimum = point[2].x;
        if (minimum > point[3].x)
            minimum = point[3].x;
        maximum = point[0].x;
        if (maximum < point[1].x)
            maximum = point[1].x;
        if (maximum < point[2].x)
            maximum = point[2].x;
        if (maximum < point[3].x)
            maximum = point[3].x;
        if (!((minimum < 0.0f && maximum < 0.0f) || (minimum > 640.0f && maximum > 640.0f))) {
            SetRenderFlags_UnmapAndDraw_0(sky, shown->surface, -10000.0f);
            if (hasUpper)
                SetRenderFlags_UnmapAndDraw_0(upper, shown->upperSurface, -10000.0f);
            else
                DrawOriginalStrip(upper, -10000.0f);
            if (mode) {
                SetRenderFlags_UnmapAndDraw_0(fade, incoming->surface, -9999.0f);
                if (fadeHasUpper)
                    SetRenderFlags_UnmapAndDraw_0(fadeUpper, incoming->upperSurface, -9999.0f);
                else
                    DrawOriginalStrip(fadeUpper, -9999.0f);
            }
            if (drawClouds)
                DrawOriginalStrip(cloud, -9998.0f);
        }
        ++sky;
        ++upper;
        ++cloud;
        if (mode) {
            ++fade;
            ++fadeUpper;
        }
    }
#else
#if !SHENMUE_IS_S1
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

    memcpy(cloudColours, g_skyScroll.cloudColours, sizeof(cloudColours));
#if SHENMUE_IS_S1
    drawClouds = (cloudColours[0] | cloudColours[2]) & 0xff000000U;
#else
    drawClouds = (cloudColours[0] | cloudColours[1] | cloudColours[2] | cloudColours[3]) & 0xff000000U;
#endif
    shown = &(g_skyTextures[0]);
    incoming = &(g_skyTextures[1]);
    mode = g_skyScroll.mode;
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
#endif
}

void SCRL_SetCloudCornerColour(uint32_t colour, int32_t corner) {
    g_skyScroll.cloudColours[corner] = colour;
}

uint32_t SCRL_GetCloudCornerColour(int32_t corner) {
    return g_skyScroll.cloudColours[corner];
}

void SCRL_SetOverrideClearColour(uint32_t colour) {
    g_skyScroll.shouldOverrideClearColour = 1;
    g_skyScroll.overrideClearColour = colour;
}

uint32_t SCRL_GetOverrideClearColour() {
    return g_skyScroll.overrideClearColour;
}

void SCRL_SetShouldOverrideClearColour(uint32_t enabled) {
    g_skyScroll.shouldOverrideClearColour = enabled;
}

uint32_t SCRL_GetShouldOverrideClearColour() {
    return g_skyScroll.shouldOverrideClearColour;
}

void SCRL_SetSkyEnabled(int32_t enabled) {
    g_skyScroll.enabled = enabled;
}

void Sky_PresentScreenQuad() {
    OriginalStrip strip;
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
#endif

    strip.flags = 0;
    strip.corner0 = g_skyScroll.screenTint;
    strip.vertexCount = 0;
    strip.normalizedY1 = 0.0f;
    strip.normalizedX2 = 0.0f;
    strip.normalizedY2 = 1.0f;
    strip.normalizedX3 = 1.0f;
    strip.normalizedY3 = 0.0f;
    PlaceScreenQuad(&strip, 5, 320, 240, 640, 480);
    strip.flags |= 0x400U;
    DrawOriginalStrip(&strip, 5.0f);
}

#if SHENMUE_IS_DEMO

void ReadSCRL(int32_t sky, uint32_t vertical, uint32_t horizontal, int32_t unused0) {
    int32_t segment;
    InitSky();
    g_skyScroll.verticalOffset = ((int32_t)(vertical));
    g_skyScroll.horizontalOffset = ((int32_t)(horizontal));
    if (sky == -1) {
        g_skyScroll.showSkyTexture = 0;
    } else {
        char directory[20];
        char filename[16];
        sprintf(directory, "scroll");
        sprintf(filename, "SCROLL%02d.SPR", sky);
        SCRL_ReadSprite(directory, filename);
    }
    g_skyScroll.enabled = 1;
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
#if defined(SHENMUE_S1_SHC)
    for (index = 0; index < 3; ++index, ++entry) {
        char filename[kSkyNameCapacity];
        const int32_t slot = *entry;
        if (slot == -1)
            break;
        sprintf(filename, "SCROLL%02d.SPR", *++entry);
        if (slot < 3)
            SCRL_ReadSpriteSlot(directory, filename, slot);
    }
#else
    for (index = 0; index < 3 && entry[0] != -1; ++index, entry += 2) {
        char filename[kSkyNameCapacity];
        sprintf(filename, "SCROLL%02d.SPR", entry[1]);
        if (entry[0] < 3)
            SCRL_ReadSpriteSlot(directory, filename, entry[0]);
    }
#endif
}

#if SHENMUE_IS_DEMO
int32_t SCRL_ReturnZero_0() {
    return 0;
}
#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void UpdateClearColourForSky() {
    if (g_skyTextures[1].alpha > 0.0f) {
        const SkyTextureRecord *texture = &g_skyTextures[0];
        enum { blueByte = sizeof(texture->hasUpper) + sizeof(texture->upperColour), greenByte, redByte };
        uint32_t packed;
        float weight = g_skyTextures[0].alpha / 255.0f;
        float red = ((const uint8_t *)texture)[redByte] * weight;
        float green = ((const uint8_t *)texture)[greenByte] * weight;
        float blue = ((const uint8_t *)texture)[blueByte] * weight;
        ++texture;
        weight = texture->alpha / 255.0f;
        red = __builtin_fmaf(weight, ((const uint8_t *)texture)[redByte], red);
        green = __builtin_fmaf(weight, ((const uint8_t *)texture)[greenByte], green);
        blue = __builtin_fmaf(weight, ((const uint8_t *)texture)[blueByte], blue);
        packed = ((int32_t)red & 255) << 16;
        packed |= ((int32_t)green & 255) << 8;
        packed |= (int32_t)blue & 255;
        g_skyScroll.clearColour = packed;
    } else {
        g_skyScroll.clearColour = g_skyTextures[0].clearColour;
    }
}
#endif

Task *SCRL_Init(int16_t queue) {
    Task *const task = HLib_EnqueueTaskWithParameter(SCRL_Callback_0, queue, 6, sizeof(ScrollTaskData));
    ScrollTaskData *const data = ((ScrollTaskData *)(HLib_GetTaskDataForTask(task)));
    data->state = 0;
    return task;
}

#endif
