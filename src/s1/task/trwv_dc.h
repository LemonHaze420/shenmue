#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_TRWV_HPP)
#define SHENMUE_S1_TASK_TRWV_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#include "s1/task/wave_dc.h"
#define g_waveMesh (g_waveRuntime.mesh)
#define g_waveRecordHead (g_waveRuntime.records)
void TRWV_ResetMapState();

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/math_dc.h"
#include "s1/hlib_dc.h"
#include <stdbool.h>
#include <stdint.h>

extern SHEN_ARRAY(TransformedWaveform *, 2, g_transformedWaveforms);
extern Task *g_trwvTask;
extern uint32_t g_transformFlags;
extern int32_t g_transformFrame;
extern int32_t g_transformFrameLimit;
extern Vector3 g_duskColourOffset;
extern int32_t g_duskPreviousMinute;
void TRWV_ResetSceneGlobals();
Task *TRWV_Init();
void TRWV_Callback(TaskData *data);

#endif

#endif
