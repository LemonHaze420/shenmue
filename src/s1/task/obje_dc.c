#include "shenmue_dc.h"
#include "s1/task/obje_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include "s1/motion_model_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

ObjectLightParameters g_objectLightParameters = SHEN_ZERO;

void InitializeMapLightParameters() {
    g_objectLightParameters.enabled = 0;
    g_objectLightParameters.type = 3;
    g_objectLightParameters.intensity = 1.0f;
    g_objectLightParameters.colour.x = 1.0f;
    g_objectLightParameters.colour.y = 1.0f;
    g_objectLightParameters.colour.z = 1.0f;
    g_objectLightParameters.colour.w = 1.0f;
#if SHENMUE_IS_DEMO
    g_objectLightParameters.falloff = 0.25f;
#endif
    g_objectLightParameters.range = 2.0f;
#if !SHENMUE_IS_DEMO
    g_objectLightParameters.falloff = 0.25f;
#endif
}

#endif
