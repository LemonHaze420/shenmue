#include "s1/task/effe_geometry_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

EffeParticleGeometry *g_effectParticleGeometry[16] = SHEN_ZERO;
EffeGeometryGroup1 *g_effectGeometryGroup1[16] = SHEN_ZERO;
EffeGeometryGroup2 *g_effectGeometryGroup2[8] = SHEN_ZERO;
EffeGeometryGroup3 *g_effectGeometryGroup3[16] = SHEN_ZERO;
EffeSharedGeometry *g_sharedEffectGeometry[2] = SHEN_ZERO;
int32_t g_effectGeometryState = 0;

void EFFE_ResetGeometryPools() {
    int32_t index;
    for (index = 0; index < 16; ++index)
        g_effectParticleGeometry[index] = nullptr;
    for (index = 0; index < 16; ++index)
        g_effectGeometryGroup1[index] = nullptr;
    for (index = 0; index < 8; ++index)
        g_effectGeometryGroup2[index] = nullptr;
    for (index = 0; index < 16; ++index)
        g_effectGeometryGroup3[index] = nullptr;
    for (index = 0; index < 2; ++index)
        g_sharedEffectGeometry[index] = nullptr;
    g_effectGeometryState = 0;
}

#endif
