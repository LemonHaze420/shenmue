#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_GEOMETRY_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_GEOMETRY_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <stdbool.h>
#include <stdint.h>

extern EffeParticleGeometry *g_effectParticleGeometry[16];
extern EffeGeometryGroup1 *g_effectGeometryGroup1[16];
extern EffeGeometryGroup2 *g_effectGeometryGroup2[8];
extern EffeGeometryGroup3 *g_effectGeometryGroup3[16];
extern EffeSharedGeometry *g_sharedEffectGeometry[2];
extern int32_t g_effectGeometryState;
void EFFE_ResetGeometryPools();

#endif

#endif
