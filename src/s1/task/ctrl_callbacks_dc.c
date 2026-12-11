#include "s1/task/ctrl_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

int32_t g_mapCameraResetGate = 0;
uint32_t g_mapCameraResetAuxiliary = 0;

void MAPCTRL_SetCameraResetGate(int32_t mode) {
    g_mapCameraResetGate = mode;
    g_mapCameraResetAuxiliary = 0;
}

int32_t MAPCTRL_GetCameraResetGate() {
    return g_mapCameraResetGate;
}

void MAPCTRL_SetCameraResetAuxiliary(uint32_t mode) {
    if (g_mapCameraResetGate)
        g_mapCameraResetAuxiliary = mode;
}

uint32_t MAPCTRL_GetCameraResetAuxiliary() {
    return g_mapCameraResetAuxiliary;
}

void DWMZ_Callback(TaskData *taskData) {
    (void)taskData;
    if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo) {
        HLib_GetTaskDataForTask(g_mapControlTask);
        if (g_mapCameraResetAuxiliary) {
        }
    }
}

#endif
