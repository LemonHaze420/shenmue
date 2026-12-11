#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_LCDM_HPP)
#define SHENMUE_S1_TASK_LCDM_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct LcdmUtilityParameters {
    uint32_t mode;
    uint32_t dataOffset;
};



#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct LcdmTaskData {
    const uint8_t *data;
    const uint8_t *vibrationCursor;
    int8_t displayState;
    int8_t vibrationState;
    int16_t vibrationFrames;
    uint8_t pixels[192 * 8];
    uint8_t vibrationPacket[4];
};





extern const uint8_t lcdmBitmapMasks[8];

void LCDM_Init();
void LCDM_Callback(TaskData *taskData);
extern const uint8_t lcdmBitmaps[2][194];
SHEN_INLINE constexpr uint8_t lcdmVibrationStop[1] = {0xff};
SHEN_INLINE constexpr uint8_t lcdmVibrationPulse[10] = {0xf0, 0xe0, 0x20, 0, 0, 0x20, 0xf0, 0xe0, 0x20, 0xff};
SHEN_INLINE constexpr uint8_t lcdmVibrationRamp[25] = {
    0xf0, 0xe0, 8, 0xf2, 0xe4, 8, 0xf4, 0xe8, 8, 0xf6, 0xec, 8, 0xf8, 0xf0, 8, 0xfa, 0xf4, 8, 0xfc, 0xf8, 8, 0xfe, 0xfc, 8, 0xff};
SHEN_INLINE SHEN_CONSTEXPR const uint8_t *lcdmVibrationPatterns[3] = {lcdmVibrationStop, lcdmVibrationPulse, lcdmVibrationRamp};
void LCDM_SetVibrationPattern(uintptr_t pattern);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
struct LcdmTaskData {
    int8_t vibrationState;
    SHEN_BYTE retained01[3];
    const uint8_t *vibrationCursor;
    int16_t vibrationFrames;
    uint8_t vibrationPacket[4];
    SHEN_BYTE retained0e[2];
    int32_t displayPending;
    uint8_t pixels[192 * 8];
    uint8_t scoreBitmapHeader[2];
    uint8_t scoreBitmap[194];
    void *archive;
    const uint8_t *packedEntries[16];
    const uint8_t *startText;
    const uint8_t *countText;
    const uint8_t *endText;
    uint8_t largeDigitsHigh[10][44];
    uint8_t largeDigitsLow[10][44];
    uint8_t smallDigitsHigh[10][20];
    uint8_t smallDigitsLow[10][20];
    uint8_t ordinalSuffixes[4][16];
    const uint8_t *buttonGlyphs[9];
    const uint8_t *glyphTable[8];
    uint8_t buttonLookup[8];
};


















struct LcdmArchiveHeader {
    shen_name name;
    int32_t count;
    int32_t tableOffset;
};
struct LcdmArchiveEntry {
    shen_name name[2];
    uint32_t retained08;
    int32_t dataOffset;
};

SHEN_INLINE char lcdmSmallDigitResourceName[9] = "BT_S?   ";
SHEN_INLINE char lcdmLargeDigitResourceName[9] = "BT_L?   ";
extern const int32_t kLcdmTextStartOffsets[5];
extern const int32_t kLcdmTextRowY[3];
SHEN_INLINE constexpr uint8_t lcdmVibrationStop[1] = {0xff};
SHEN_INLINE constexpr uint8_t lcdmVibrationPulse[10] = {0xf0, 0xe0, 0x20, 0, 0, 0x20, 0xf0, 0xe0, 0x20, 0xff};
SHEN_INLINE constexpr uint8_t lcdmVibrationRamp[25] = {
    0xf0, 0xe0, 8, 0xf2, 0xe4, 8, 0xf4, 0xe8, 8, 0xf6, 0xec, 8, 0xf8, 0xf0, 8, 0xfa, 0xf4, 8, 0xfc, 0xf8, 8, 0xfe, 0xfc, 8, 0xff};
const uint8_t *lcdmFindArchiveEntry(const LcdmArchiveHeader *archive, const char *name);
void LCDM_SetVibrationPattern(uintptr_t pattern);
void LCDM_Callback(TaskData *parameter);
void LCDM_ReleaseArchive();
#endif

extern Task *g_lcdmTask;
extern LcdmTaskData *g_lcdmTaskData;
extern const uint8_t *const lcdmPackedBitmapTable[3];
extern uint8_t g_lcdmBlankBitmap[194];

void LCDM_APICode();
void lcdmInit(uintptr_t bitmap);
void LCDM_ShowFightEndText();
void lcdmSetValues(int32_t round, int32_t defeatedEnemies);
void lcdmDrawButtonGlyph(int32_t x, int32_t y, const uint8_t *glyph);
void lcdmRenderButtonGlyphs(const uint8_t *glyphList);
void lcdmRenderButtonCommands(const int32_t *commands);
#if SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t LCDM_Init();
#endif
void LCDM_Shutdown();
void Script_LCDM_Utils(ScenarioContext *context, void *rawParams);

#endif
