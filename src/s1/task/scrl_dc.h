#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCRL_HPP)
#define SHENMUE_S1_TASK_SCRL_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "s1/screen_space_dc.h"
#include "common/math_dc.h"
#include "common/types_dc.h"

#include <stdbool.h>
#include <stdint.h>

enum SHEN_ENUM_CLASS SpriteUtilCommand SHEN_ENUM_BASE(uint32_t) {
    ReadSky = 0,
    ReadSlot = 1,
    LoadSlotAsSky = 2,
    ModifySky = 3,
    SetVerticalOffset = 4,
    SetHorizontalOffset = 5
};

struct SpriteUtilParams {
    SpriteUtilCommand mode;
    int16_t value;
    uint16_t reserved006;
    int32_t offset;
    uint32_t slotOrIntensity;
};


#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
enum { kSkyNameCapacity = 16 };
#else
enum { kSkyNameCapacity = 24 };
#endif

struct SkyTextureRecord {
    int32_t hasUpper;
    uint32_t upperColour;
    uint32_t clearColour;
    uint32_t fogTableReference;
    int32_t surface;
    int32_t upperSurface;
    float alphaStep;
    float alpha;
    char path[kSkyNameCapacity];
    char file[kSkyNameCapacity];
};

extern const SHEN_ARRAY(Vector2, 4, kSkySegmentCentres);
extern const SHEN_ARRAY(Vector2, 4, kSkyQuadCorners);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
SHEN_INLINE constexpr SHEN_ARRAY(Vector2, 4, kSkyUpperCentres) = {
    SHEN_ARRAY_BEGIN{-1440.0f, -676.0f}, {-480.0f, -676.0f}, {480.0f, -676.0f}, {1440.0f, -676.0f} SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(Vector2, 4, kSkyUpperCorners) = {
    SHEN_ARRAY_BEGIN{-480.0f, -496.0f}, {480.0f, -496.0f}, {-480.0f, 496.0f}, {480.0f, 496.0f} SHEN_ARRAY_END};
#else
SHEN_INLINE constexpr SHEN_ARRAY(Vector2, 4, kSkyUpperCentres) = {
    SHEN_ARRAY_BEGIN{-1440.0f, -807.75f}, {-480.0f, -807.75f}, {480.0f, -807.75f}, {1440.0f, -807.75f} SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(Vector2, 4, kSkyUpperCorners) = {
    SHEN_ARRAY_BEGIN{-480.0f, -627.75f}, {480.0f, -627.75f}, {-480.0f, 627.75f}, {480.0f, 627.75f} SHEN_ARRAY_END};
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
SHEN_INLINE constexpr float kSkyVerticalProjection = 8523.0f;
#endif

extern SHEN_ARRAY(SkyTextureRecord, 2, g_skyTextures);

extern SHEN_ARRAY(int32_t, 3, g_skySpriteLoaded);
extern SHEN_ARRAY(TaskData *, 3, g_skySpriteData);
extern char g_skySpritePaths[3][kSkyNameCapacity];
extern char g_skySpriteFiles[3][kSkyNameCapacity];

extern SHEN_ARRAY(OriginalStrip, 4, g_skyPackets);
extern SHEN_ARRAY(OriginalStrip, 4, g_skyUpperPackets);
extern SHEN_ARRAY(OriginalStrip, 4, g_skyIncomingPackets);
extern SHEN_ARRAY(OriginalStrip, 4, g_skyIncomingUpperPackets);
extern SHEN_ARRAY(OriginalStrip, 4, g_skyCloudPackets);

#ifdef SHENMUE_ENHANCEMENT_S1_SKY_FIX
SHEN_INLINE constexpr float kSkyYawToPixels = (960.0f * (360.0f / 65536.0f)) / 120.0f;
extern bool g_skyFixEnabled;
#endif
extern float g_skyScrollX;
extern float g_skyScrollY;

extern uint32_t g_cloudXY[4];
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void SCRL_SetCloudCornerColour(uint32_t colour, int32_t corner);
uint32_t SCRL_GetCloudCornerColour(int32_t corner);
void SCRL_SetOverrideClearColour(uint32_t colour);
uint32_t SCRL_GetOverrideClearColour();
void SCRL_SetShouldOverrideClearColour(uint32_t enabled);
uint32_t SCRL_GetShouldOverrideClearColour();
#endif
extern int32_t g_bSkyEnabled;

extern int32_t g_skyTextureLoaded;
extern uint32_t g_shouldOverrideClearColour;
extern uint32_t g_overrideClearColour;
extern uint32_t g_SkyClearColour;
extern int32_t g_bShowSkyTexture;

extern int32_t g_skyMode;

extern int32_t g_skyFadeFrames;

extern int32_t g_skyFadeSlot;
extern int32_t g_skyFadeFreesSlot;
extern int32_t g_shouldAdjustSky;
extern uint32_t g_skyCorner;
extern int32_t g_spriteVerticalOffset;
extern int32_t g_spriteHorizontalOffset;

extern char g_scrollRequestPath[kSkyNameCapacity];
extern char g_scrollRequestFile[kSkyNameCapacity];
extern int32_t g_scrollRequestFadeFrames;
extern int32_t g_scrollFlag;
extern void *g_scrollCurrentInfo;
extern int32_t g_bShouldFreeActiveScroll;

extern int32_t g_scrollSpriteFlags0;
extern int32_t g_scrollSpriteFlags;
extern uint32_t g_skyLuminanceEnabled;
extern uint16_t g_skyLuminanceHigh;
extern uint16_t g_skyLuminanceMiddle;
extern uint16_t g_skyLuminanceLow;
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
SHEN_INLINE constexpr shen_name SKY_SCL0 = SHEN_NAME4('S', 'C', 'L', '0');
SHEN_INLINE constexpr shen_name SKY_SCL1 = SHEN_NAME4('S', 'C', 'L', '1');
extern uint32_t g_mapLumaColours[2];
void ClearSpriteSlotNames(int32_t slot);
void ResetSkyTextureRecord(int32_t index);
uint32_t ExpandPvr16TexelToRgb888(int16_t pixel, int32_t format);
const uint32_t *LoadLuminanceFromMap(const void *data);
void SCRL_InitializeMapLuminance(void *chunk, uint32_t entry);
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
struct ScrollTaskData {
    uint32_t retained00;
    int32_t state;
};


void ResetSkyPacket(OriginalStrip *strip);
int32_t CheckForFileAt(const char *path, const char *file);
#if SHENMUE_IS_DEMO
void SCRL_SetVerticalOffset(int32_t offset);
void SCRL_SetHorizontalOffset(int32_t offset);
#endif
void SCRL_ReadSprite(const char *path, const char *file);
void SCRL_ReadSpriteSlot(const char *path, const char *file, int32_t slot);
void SCRL_AdvanceFade();
void UpdateClearColourForSky();
void SCRL_PollBackgroundRead();
void Sky_BuildQuadsAndUVs();
void Sky_DrawQuads(void *parameter);
void Sky_PresentScreenQuad();

#endif

void InitSky();
#if SHENMUE_IS_DEMO
void ReadSCRL(int32_t sky, uint32_t vertical, uint32_t horizontal, int32_t unused0);
#else
void ReadSCRL(void *mapInfo);
#endif
void LoadSPR_0(const void *sclm);
void SCRL_Callback_0(TaskData *taskData);
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
Task *SCRL_Init(int16_t queue);
#endif
bool SCRL_ValidateLifecycle();
void LoadSpriteTexture(void *data, int32_t record);
#if SHENMUE_IS_DC && SHENMUE_IS_S1
SHEN_INLINE constexpr char kSkySpriteDirectory[] = "sprite";
void SCRL_ResetPendingRead();
int32_t SCRL_IsBackgroundReadPending();
void LoadSCRL(void *data, const char *name);
void LoadSCR(void *data, const char *name, int32_t slot);
void SCRL_CopyCurrentTextureNames(const char *path, const char *file);
void SCRL_CopySpriteSlotNames(const char *path, const char *file, int32_t slot);
#else
void LoadSCRL(void *data, char *chunkName);
char *LoadSCR(void *data, char *chunkName, int32_t slot);
#endif
void Shenmue_ReadSprite_Wrapper(ScenarioContext *scenarioContext, const char *filename);
void ReadSprite_Wrapper(ScenarioContext *scenarioContext, const char *filename, int32_t slot);
void LoadSCRL1(int32_t shouldFreeSlot, int32_t slot);
void ControlSkyTextureFlags(int32_t slot, int32_t fadeFrames, int32_t freesSlot);
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
bool SCRL_LoadSprite(const char *path, const char *filename, int32_t fadeFrames);
#endif
void RefreshAndFreeCurrentSkyScroll();
void SetShouldLoadWeatherSprites(int32_t shouldLoad);
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void SCRL_SetLuminanceEnabled(uint32_t enabled);
#if SHENMUE_IS_S1
uint32_t SCRL_GetLuminanceEnabled();
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void SCRL_SetLuminanceChannels(uint16_t high, uint16_t middle, uint16_t low);
#endif
void Script_SetScrollU(ScenarioContext *context, void *rawParams);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void SCRL_SetScreenTint(uint32_t enabled, uint32_t colour);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void SCRL_SetVerticalOffset(int16_t offset);
void SCRL_SetHorizontalOffset(int16_t offset);
void SCRL_SetScreenTint(uint32_t enabled, uint32_t colour);
#endif

#endif
