#include "shenmue_dc.h"

#include "s1/task/trwv_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/wave_dc.h"

WaveRuntimeState g_waveRuntime = SHEN_ZERO;

void TRWV_ResetMapState() {
    g_waveRecordHead = nullptr;
    g_waveRuntime.layers = nullptr;
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
SHEN_ARRAY(TransformedWaveform *, 2, g_transformedWaveforms) = SHEN_ZERO;
Task *g_trwvTask = nullptr;
uint32_t g_transformFlags = 0;
int32_t g_transformFrame = 0;
int32_t g_transformFrameLimit = 0;
Vector3 g_duskColourOffset = SHEN_ZERO;
int32_t g_duskPreviousMinute = 0;

void TRWV_ResetSceneGlobals() {
    int32_t index;
    for (index = 0; index < 2; ++index)
        g_transformedWaveforms[index] = nullptr;
    g_transformFrameLimit = 0;
    g_transformFrame = 0;
    g_duskPreviousMinute = 0;
    g_transformFlags = 1;
    g_duskColourOffset.x = 0.0f;
    g_duskColourOffset.y = 0.0f;
    g_duskColourOffset.z = 0.0f;
}

Task *TRWV_Init() {
    g_trwvTask = HLib_EnqueueTaskWithoutParameter(TRWV_Callback, 12, 8);
    return g_trwvTask;
}
#endif
