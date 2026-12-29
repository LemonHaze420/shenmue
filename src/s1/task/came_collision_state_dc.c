#include "shenmue_dc.h"

void UpdateCombatCamera();

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/task/came_dc.h"
#include "platform/dc/sdk_dc.h"

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void CAME_SetCollisionEnabled(int32_t enabled) {
    g_CameraCollisionEnabled = enabled;
}
#endif

int32_t CAME_IsCollisionEnabled() {
    return g_CameraCollisionEnabled;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void CAME_SetOverrideActive(int32_t active) {
    g_CameraOverrideActiveFlag = ((int8_t)(active));
}
#endif

#endif
