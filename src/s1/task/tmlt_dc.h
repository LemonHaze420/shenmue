#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_TMLT_HPP)
#define SHENMUE_S1_TASK_TMLT_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "common/types_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define TASK_TMLT ((shen_name)(SHEN_NAME4('T', 'M', 'L', 'T')))

enum TMLTControlMode {
    TMLTControlMode_Init = 0,
    TMLTControlMode_Update = 1,
    TMLTControlMode_Disable = 2,
    TMLTControlMode_Destroy = 3,
    TMLTControlMode_GetTimeLeft = 4,
    TMLTControlMode_InitAndReset = 5
};
#define TMLT_CONTROL_MODE(name) TMLTControlMode_##name

struct TMLTControlRequest {
    TMLTControlMode mode;
    int32_t seconds;
};




extern Task *g_TMLT_Task;
extern int16_t g_tmp_tmlt_textures_initialised;
extern SHEN_ARRAY(int32_t, 10, g_tmltDigitPVRs);
extern int32_t g_tmltDotPVR0;
extern int32_t g_tmltDotPVR1;
extern int16_t g_BeepIntervalFrames;
extern int16_t g_BeepFrameCounter;
extern uint8_t g_tmlt_Active;
extern int16_t g_FrameCounter30;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
extern int16_t g_curr_time_left;
SHEN_INLINE constexpr SHEN_ARRAY(int16_t, 11, kTimeLimitBeepIntervals) = {2, 2, 5, 7, 9, 13, 17, 21, 24, 27, 30};
SHEN_INLINE constexpr char kTimeLimitRemainingCaption[] = "\xbb\xc4\xa4\xea";
SHEN_INLINE constexpr char kTimeLimitSeparatorCaption[] = "\xa1\xa7";
void InitTMLT();
void TMLT_SetTimeLeft(int16_t seconds);
void TMLT_Disable();
void TMLT_Toggle();
int16_t TMLT_GetTimeLeft();
void TMLT_Draw(void *parameter);
#else
extern int32_t g_curr_time_left;

void InitTMLT(int16_t texturesInitialised);
SHEN_INLINE constexpr SHEN_ARRAY(int16_t, 11, kTimeLimitBeepIntervals) = {2, 2, 5, 7, 9, 13, 17, 21, 24, 27, 30};
SHEN_INLINE constexpr char kTimeLimitRemainingCaption[] = "TIME";
SHEN_INLINE constexpr char kTimeLimitSeparatorCaption[] = "\xa1\xa7";
void TMLT_SetTimeLeft(int32_t seconds);
void TMLT_Disable();
int32_t TMLT_GetTimeLeft();
void TMLT_Draw(void *parameter);
#endif
void FreeTMLT();
void TMLT_Callback(TaskData *taskData);

#endif
