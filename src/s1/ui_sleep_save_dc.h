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

extern const float kSleepSaveTrainingIconX[4];
extern const float kSleepSaveTrainingIconY[4];
#if SHENMUE_IS_S1
SHEN_INLINE constexpr float kSleepSaveTrainingLabelX[4] = {0.0f, -55.0f, 0.0f, 57.0f};
#else
SHEN_INLINE constexpr float kSleepSaveTrainingLabelX[4] = {0.0f, -55.0f, 0.0f, 56.0f};
#endif
extern const float kSleepSaveTrainingLabelY[4];
extern const uint32_t kSleepSaveTrainingAngles[4];
extern const float kSleepSaveTrainingIconDepth[4];
extern const float kSleepSaveTrainingLabelDepth[4];
extern const uint8_t kSleepSaveTrainingChoices[9];
#if SHENMUE_IS_S1
SHEN_INLINE SHEN_CONSTEXPR const char *kSleepSaveTrainingText[4] = {"Sleep", "Save", "Training", "Settings"};
#else
SHEN_INLINE SHEN_CONSTEXPR const char *kSleepSaveTrainingText[4] = {"\xc9\xca\xb3\xb1", "\xc9\xbe\xc9\xa1", "\xc8\xd6\xc8\xd3", "\xc9\xc1\xc9\xcd"};
#endif

void UI_ICSVCallback(TaskData *);
void UI_ICSVMainCallback(TaskData *);
void UI_ICSVInitializeSprites();
void UI_ICSVFreeLabelSurfaces();
void UI_ICSVDraw(void *);

#endif

#endif
