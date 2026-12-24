#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/came_dc.h"

void Script_camSetRotationStepSize(ScenarioContext *context, void *params) {
    CAME_SetRotationStepSize(*((const int32_t *)(params)));
}

void Script_SetCameraFlags(ScenarioContext *context, void *params) {
    CAME_SetCameraFlags(*((const int32_t *)(params)));
}

void Script_SetCamFactor(ScenarioContext *context, void *params) {
    CAME_SetLookAroundCameraBias(*((const float *)(params)));
}

#endif
