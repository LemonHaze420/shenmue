#include "shenmue_dc.h"
#include "enhancements/misc_mods_dc.h"
#include "s1/task/lght_dc.h"

void Script_GetCameraInputDetails(ScenarioContext *context, void *arguments) {
    UpdateEffectLightFromCameraAndBones(((int32_t)(*((const uint32_t *)(arguments)))));
}

