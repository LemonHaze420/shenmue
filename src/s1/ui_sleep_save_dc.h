#if !defined(__cplusplus) && !defined(SHENMUE_S1_UI_SLEEP_SAVE_DC_HPP)
#define SHENMUE_S1_UI_SLEEP_SAVE_DC_HPP
#include "shenmue_dc.h"
#include "s1/ui_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/hlib_dc.h"
#include "s1/task/padc_dc.h"












extern SleepSaveTrainingWork g_sleepSaveTrainingWork;
extern ScreenSpaceParams g_sleepSaveTrainingIcons[4];
extern ScreenSpaceParams g_sleepSaveTrainingLabels[4];
extern ScreenSpaceParams g_sleepSaveTrainingBackground;
#define g_sleepSaveDisplayRequest (g_sleepSaveTrainingWork.saveDisplayRequest)

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
extern const int16_t kSleepSaveTrainingIconX[4];
extern const int16_t kSleepSaveTrainingIconY[4];
extern const int16_t kSleepSaveTrainingLabelX[4];
extern const int16_t kSleepSaveTrainingLabelY[4];
#else
extern const float kSleepSaveTrainingIconX[4];
extern const float kSleepSaveTrainingIconY[4];
#if SHENMUE_IS_S1
SHEN_INLINE constexpr float kSleepSaveTrainingLabelX[4] = {0.0f, -55.0f, 0.0f, 57.0f};
#else
SHEN_INLINE constexpr float kSleepSaveTrainingLabelX[4] = {0.0f, -55.0f, 0.0f, 56.0f};
#endif
extern const float kSleepSaveTrainingLabelY[4];
#endif
extern const uint32_t kSleepSaveTrainingAngles[4];
extern const float kSleepSaveTrainingIconDepth[4];
extern const float kSleepSaveTrainingLabelDepth[4];
extern const uint8_t kSleepSaveTrainingChoices[9];

void UI_ICSVCallback(TaskData *);
void UI_ICSVMainCallback(TaskData *);
#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO
void UI_ICSVInitializeSprites();
#endif
void UI_ICSVFreeLabelSurfaces();
void UI_ICSVDraw(void *);

#endif

#endif
