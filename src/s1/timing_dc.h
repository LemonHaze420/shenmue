#if !defined(__cplusplus) && !defined(SHENMUE_S1_TIMING_HPP)
#define SHENMUE_S1_TIMING_HPP
#include "shenmue_dc.h"

#include <stdbool.h>
#include <stdint.h>

enum SHEN_ENUM_CLASS TimeMode SHEN_ENUM_BASE(int32_t) { InitializeGlobalTime = 0, UpdateGlobalTime = 1, UpdateInputTime = 2, ReturnNewTime = 3 };

SHEN_INLINE constexpr float kSeqFramesPerSecond = 30.0f;

extern uint8_t CycleManager_bHasQueriedFrameTime;
extern float CycleManager_timePerTick;
extern float frameTime;
extern float g_LastFrameTime;
extern int32_t g_CurrentFrameDelta;
extern int32_t CycleManager_DeltaTime;
extern int32_t CycleManager_DeltaTime_0;
extern int32_t g_TimeDelta;
extern uint8_t g_bEnableFrameTimeSmoothing;
extern float fFrameTimeMs;

float QueryFrameTime();
void UpdateFrameTiming();
int32_t FrameTimeUtil(TimeMode mode);
float ScaleByFrameTime30fps(float value);
#ifdef SHENMUE_ENHANCEMENT_S1_NPC_60FPS_FIX
#if SHENMUE_ENHANCEMENT_S1_NPC_60FPS_FIX
float GetNpcMovementFrameScale();
#endif
#endif

SHEN_INLINE int32_t FrameTimeTicks(float elapsed) {
    return ((int32_t)(((int32_t)(elapsed))));
}

#endif
