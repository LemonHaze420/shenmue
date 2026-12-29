#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_WIND_HPP)
#define SHENMUE_S1_TASK_WIND_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "common/math_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define WEATHER_WBLT ((shen_name)(SHEN_NAME4('W', 'B', 'L', 'T')))
#define WEATHER_S2AT ((shen_name)(SHEN_NAME4('S', '2', 'A', 'T')))
#define WEATHER_NOISE ((shen_name)(SHEN_NAME4('1', '/', 'F', 'W')))

#pragma pack(push, 1)
struct WindEntry {
    uint32_t flags;
    int32_t rowScrollOrigin;
    uint8_t **surfaceHandleSlot;
    uint8_t *rowDirtyFlags;
    uint8_t *workBuffer;
    int16_t texturePitchBytes;
    int16_t textureHeight;
    float field24;
    float field28;
    int32_t field2c;
    int16_t contentColumns;
    int16_t contentRows;
    int16_t sourceWidth;
    int16_t sourceHeight;
    float uScale;
    float vScale;
    int16_t field40;
    int16_t field42;
    int16_t drawWidth;
    int16_t drawHeight;
    int16_t cellWidthPixels;
    int16_t cellHeightPixels;
    uint8_t *cellBufferA;
    uint8_t *cellBufferB;
    int16_t cursorColumn;
    int16_t cursorRow;
    uint8_t rowEndColumns[4];
    void *heapBase;
    void *callbackContext;
    void (*callback)(WindEntry *, int32_t, void *);
    int32_t waitFlag;
};
#pragma pack(pop)

struct WindTaskData {
    uint32_t identifier;
    WindEntry entries[5];
    uint32_t tailWord;
};

#define TASK_WNDT ((shen_name)(SHEN_NAME4('W', 'N', 'D', 'T')))
#define TASK_WNDB ((shen_name)(SHEN_NAME4('W', 'N', 'D', 'B')))
extern const uint8_t kWindGlyphStamp[7][13];
struct WindWindowParameters {
    int16_t flags;
    int16_t columns;
    int16_t rows;
    int16_t left;
    int16_t top;
    int16_t offsetX;
    int16_t offsetY;
    int16_t columnSpacing;
    int16_t rowSpacing;
    int16_t drawWidth;
    int16_t drawHeight;
    int16_t sourceWidth;
    int16_t sourceHeight;
};













void WIND_SelectTextFont(Task *task, int32_t mode);
#if SHENMUE_IS_S1
typedef FontStorage WindFontStorage;
#if !defined(SHENMUE_S1_SHC)
extern const uint16_t kWindGlyphAlphaBands[8];
#endif
extern Task *g_defaultTextWindowTask;
void WIND_UpdateEntry_WindEntry_WindTaskData(WindEntry *window, WindTaskData *work);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
void WIND_StampGlyph(WindEntry *window, SHEN_CONST WindFontStorage *font, uint16_t glyph, int16_t column, int16_t row, int32_t rightHalf);
#else
void WIND_StampGlyph(WindEntry *window, SHEN_CONST WindFontStorage *font, uint16_t glyph, int16_t column, int16_t row);
#endif
void WIND_ResolveGlyphPixels(WindEntry *window, ShenmueSurfaceBuffer *surface, uint16_t foreground, uint16_t background);
void WIND_DrawGlyphs_WindEntry_WindTaskData(WindEntry *window, WindTaskData *work, int32_t row, int32_t physicalIndex);
void WIND_DrawEntry(WindEntry *window);
#else
typedef TrialFontStorage WindFontStorage;
#endif
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
typedef uint16_t WindTextBackground;
#else
typedef int16_t WindTextBackground;
#endif
extern const uint8_t kTextGlyphKernel[4];
extern const int16_t kWindJisKatakana[86];
struct WindKanaMapping {
    uint16_t glyph;
    uint16_t kana;
};
extern const WindKanaMapping kWindJisPunctuation[43];
int32_t WIND_IsMultibyteLead(uint8_t value);
uint32_t WIND_ConvertJisGlyph(uint32_t glyph);
const uint8_t *WIND_GetGlyphSource(SHEN_CONST WindFontStorage *font, uint16_t glyph);
void WIND_RasterTextGlyph(
    SHEN_CONST WindFontStorage *font, uint16_t glyph, SHEN_BYTE *destination, int32_t pitch, uint16_t foreground, uint16_t background, uint16_t transparent);
void WIND_ClearTextSurface(uint16_t *destination, int32_t width, int32_t height, uint16_t colour);
int32_t WIND_CreateTextSurface(Task *task, const char *text, int32_t width, uint16_t foreground, WindTextBackground background, int32_t encoding, int32_t centered);
int32_t WIND_CreateCenteredTextSurface(Task *task, const char *text, int32_t width, uint16_t foreground, WindTextBackground background, int32_t encoding);
#if defined(SHENMUE_S1_SHC)
int32_t WIND_CreateLeftAlignedTextSurface(Task *task, const char *text, int32_t width, uint16_t foreground, WindTextBackground background, int32_t encoding);
#endif
int32_t WIND_CreateVerticalTextSurface(Task *task, const char *text, int32_t height, uint16_t foreground, WindTextBackground background);
Task *EnqueueWNDT(int16_t queue);
Task *WIND_InitializeWeatherTask();
WindEntry *WIND_CreateWindow(Task *task, const WindWindowParameters *parameters);
void WIND_SetCallback(WindEntry *window, void (*callback)(WindEntry *, int32_t, void *), void *context);
void WIND_ReleaseSurface(WindEntry *window);
void WIND_AllocateSurface(WindEntry *window);
void WIND_ClearEntry(WindEntry *window);
void WIND_SetWait(WindEntry *window, int32_t wait);
void WIND_RequestAdvance(WindEntry *window);
void WIND_ClearAdvanceRequest(WindEntry *window);
void WIND_Show(WindEntry *window);

struct WeatherWindData {
    int32_t gustAngle;
    int32_t currentAngle;
    int32_t targetAngle;
    int32_t angleStep;
    int32_t angleFramesRemaining;
    float gustStrength;
    float currentStrength;
    float targetStrength;
    float strengthDelta;
    int32_t strengthFramesRemaining;
    Vector3 gustVector;
    float strengthDivisor;
    int32_t gustFramesRemaining;
};









extern Task *g_windTask;
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "s1/task/weather_state_dc.h"
#else
extern WeatherWindData *g_weatherWindData;
#endif
extern float g_windPulseTimer;
extern float g_fWINDIntensity;
extern int32_t g_WINDAngle;

Task *WIND_Init();
void WIND_Destroy();
bool WIND_ValidateLifecycle();
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void WIND_EnsureWeatherData();
#else
WeatherWindData *WIND_EnsureWeatherData();
#endif
WeatherWindData *WIND_GetWeatherData();
void Weather_Wind_UpdateFromWDAT(WeatherWindData *wind);
void WIND_UpdateWeatherData();
void WIND_ResetWeatherDataForScene();
void WIND_DestroyWeatherData();
void WIND_InitSakuraWindLUT(float *noise, uint32_t count, uint32_t taps);
void WIND_InitializeSakuraWindState();
void WIND_Callback(TaskData *taskData);
void WIND_Callback_1(TaskData *taskData);
void WIND_Callback_0(TaskData *taskData);
void WIND_UpdateEntry(void *entry);
void WIND_DrawGlyphs(void *entry, int32_t flagOffset, int32_t examined, int32_t index);
void WIND_AspectRatioPass(void *entry);
uint32_t RasterizeFontGlyph(const void *font, uint16_t glyph, void *pixels, int32_t pitch, uint16_t foreground, uint16_t background);

void Script_Weather_WindUtils(ScenarioContext *context, void *rawParameters);

#endif
