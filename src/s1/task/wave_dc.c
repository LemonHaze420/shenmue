#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/wave_dc.h"
#include "s1/file_loader_dc.h"
#include "platform/dc/sdk_dc.h"

float g_waveTestAmplitude = 0.84999997f;
int32_t g_waveTestPhaseStep = 15;
int32_t g_waveTestUvStep = -5;
Vector3 g_waveLayerOrigin = SHEN_ZERO;
float g_waveLayerYaw = 0.0f;
Task *g_waveLayerTask = nullptr;

Mt5Object *Wave_BuildGrid(Mt5Object *source, int32_t size);
void Wave_SubmitGrid(TaskData *);
void Wave_UpdateTest(TaskData *);

Task *Wave_LoadGrid(const char *directory, const char *primary, const char *secondary, int32_t mode) {
    g_waveRuntime.phase = 0;
    g_waveRuntime.enabled = 1;
    g_waveRuntime.primarySource = PAKF_CreateModelFromChunk(((PakChunkHeader *)(ReadFile(directory, primary, WAVE_RESOURCE))), nullptr);
    g_waveRuntime.secondarySource =
        secondary ? PAKF_CreateModelFromChunk(((PakChunkHeader *)(ReadFile(directory, secondary, WAVE_RESOURCE))), nullptr) : nullptr;
    g_waveRuntime.requestedGridSize = mode == 0 ? 9 : mode == 2 ? 33 : 17;
    g_waveRuntime.drawRoot = Wave_BuildGrid(g_waveRuntime.primarySource, g_waveRuntime.requestedGridSize);
    return HLib_EnqueueTaskWithoutParameter(Wave_SubmitGrid, 12, 2);
}

void Wave_InitializeForScene(int32_t mode, shen_name scene) {
    if ((mode == 0 && scene == WAVE_RESOURCE) || (mode == 4 && scene == WAVE_TEST_SCENE)) {
        Wave_LoadGrid(kWaveTestDirectory, kWaveTestPrimary, kWaveTestSecondary, 2);
        HLib_EnqueueTaskWithoutParameter(Wave_UpdateTest, 12, 2);
    }
}

void Wave_SetPlacement(const Vector3 *position, int32_t countX, int32_t countZ) {
    g_waveRuntime.placementCountX = countX;
    g_waveRuntime.placementCountZ = countZ;
    g_waveRuntime.placementPosition = *position;
}

void Wave_SetEnabled(int32_t enabled) {
    g_waveRuntime.enabled = enabled;
}

int32_t Wave_GetMode() {
    return g_waveRuntime.mode;
}

void Wave_SetMode(int32_t mode) {
    g_waveRuntime.transitionMode = 0;
    g_waveRuntime.transitionTarget = nullptr;
    g_waveRuntime.mode = mode;
}

void Wave_SetTransition(int32_t mode, const Vector3 *target) {
    g_waveRuntime.transitionMode = mode;
    if (target) {
        g_waveRuntime.targetStorage = *target;
        g_waveRuntime.transitionTarget = &g_waveRuntime.targetStorage;
    } else {
        g_waveRuntime.transitionTarget = nullptr;
    }
}

Task *Wave_EnqueueTask(TaskCallback callback, int16_t queue, uint16_t order);
Task *Wave_EnqueueTask(TaskCallback callback, int16_t queue, uint16_t order) {
    return HLib_EnqueueTaskWithoutParameter(callback, queue, order);
}

float Wave_NormalizeVector(Vector3 *vector);

float Wave_NormalizeVector(Vector3 *vector) {
    const float length = njScalor(vector);
    njUnitVector(vector);
    return length;
}

#endif
