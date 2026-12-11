#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_ATCK_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_ATCK_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"

#include <stdbool.h>
#include <stdint.h>

extern const IconSpriteFrame kAtckSpriteFrames[32];
enum { kAtckTimeSeparatorGlyph = 0x123 };
enum { kAtckTimeUnitGlyph = 0x124 };
extern const int32_t kAtckTimeDecimalUnits[5];
extern const int32_t kAtckTimeFrameUnits[5];
extern const int8_t kAtckBlinkGlyphLut[17];
enum { kAtckRaceLimitFrames = 10800 };
#define TASK_LAPT ((shen_name)(SHEN_NAME4('L', 'A', 'P', 'T')))

struct AtckRaceDialConfig {
    int32_t lapFrames[3];
    int8_t currentLap;
    int8_t lapCount;
    int8_t rank;
    int8_t racerCount;
};



extern Task *g_pATCK;
extern SHEN_ARRAY(int32_t, 5, g_LAPTIME_sprites);
extern ScreenSpaceParams g_atckSpriteParameters;
extern const AtckRaceDialConfig *g_RaceDial_UI;
extern const float *g_pGaugeValueSrc;
extern SHEN_ARRAY(int32_t, 3, g_RaceTimeSlots);
extern uint8_t g_ATCK_flags;
extern uint8_t g_BlinkPhase;
extern uint8_t g_ATCK_enable_state;
extern uint8_t g_racedial_state;
extern int8_t g_RaceDialMode;

void ATCK_Reset();
void ATCK_UpdateBestRaceTime(int32_t composite, int32_t slot);
void ATCK_SetRaceTimeSlot(int32_t frames, int32_t slot, float fraction);
void ATCK_StartRaceDial();
void ATCK_SetRaceDialConfig(const AtckRaceDialConfig *config);
void ATCK_SetGaugeValueSource(const float *source);
void ATCK_SetRaceDialMode(uint8_t mode);
void ATCK_SetBlinkEnabled(int32_t enabled);
int32_t ATCK_EncodeRaceSlotTime(int32_t frames, float fraction);
void shenStartForkliftRaceMode();
void FreeAtck();
void ATCK_Callback(TaskData *parameter);
void ATCK_DrawHUD(void *parameter);
int32_t ATCK_EncodeRaceDialCompositeValue(int32_t first, int32_t second, int32_t third);
int32_t ATCK_EncodedTimeToFrames(int32_t value);
int32_t ATCK_FramesToEncodedTime(int32_t frames);
int32_t ATCK_RaceFramesToEncodedTime(int32_t frames);
void ATCK_DrawRacePosition(int32_t x, int32_t y, int32_t position, int32_t count);
void ATCK_DrawRaceTime(int32_t x, int32_t y, int32_t value, int32_t mode);
void ATCK_DrawGauge();
void ATCK_DrawSprite(int32_t index, int32_t width, int32_t height, uint32_t angle, int32_t alignment, float x, float y);
void ATCK_DrawDigit(int32_t digit, int32_t mode, float x, float y, float scale);
void ATCK_DrawTimeLimit(int32_t seconds, float x, float y);

#endif

#endif
