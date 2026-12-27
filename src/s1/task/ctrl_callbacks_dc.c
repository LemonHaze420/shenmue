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

uint32_t MAPCTRL_GetCameraResetAuxiliary() {
    return g_mapCameraResetAuxiliary;
}

void MAPCTRL_SetCameraResetAuxiliary(uint32_t mode) {
    if (g_mapCameraResetGate)
        g_mapCameraResetAuxiliary = mode;
}

void DWMZ_Callback(TaskData *taskData) {
    (void)taskData;
    if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo) {
        HLib_GetTaskDataForTask(g_mapControlTask);
        if (g_mapCameraResetAuxiliary) {
        }
    }
}

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
void DWMZ_NoOp_0() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
int32_t DWMZ_ReturnZero_0() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
int32_t DWMZ_ReturnZero_1() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
float DWMZ_ReturnZero_2() {
    return 0.0f;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
int32_t DWMZ_ReturnZero_3() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
int32_t DWMZ_ReturnZero_4() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
int32_t DWMZ_ReturnZero_5() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
float DWMZ_ReturnZero_6() {
    return 0.0f;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
int32_t DWMZ_ReturnZero_7() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
float DWMZ_ReturnZero_8() {
    return 0.0f;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
int32_t DWMZ_ReturnZero_9() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
void DWMZ_NoOp_1() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
float DWMZ_ReturnZero_10() {
    return 0.0f;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
void DWMZ_NoOp_2() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
void DWMZ_NoOp_3() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
void DWMZ_NoOp_4() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
void DWMZ_NoOp_5() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
void DWMZ_NoOp_6() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
void DWMZ_NoOp_7() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
void DWMZ_NoOp_8() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC)
void DWMZ_NoOp_9() {
}
#endif

#endif
