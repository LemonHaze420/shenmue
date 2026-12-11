#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_PARTICLE_RENDERER_HPP)
#define SHENMUE_PLATFORM_DC_PARTICLE_RENDERER_HPP
#include "platform/dc/particles_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))

extern const Matrix4x4 kParticleScreenMatrix;

extern Matrix4x4 g_particleRenderMatrix;
extern Vector4 g_particleProjectionScales;
extern Matrix4x4 g_particleCallbackMatrix;
extern Matrix4x4 g_particleFullMatrix[2];
extern Matrix4x4 g_particleFullSecondMatrix[2];
extern Matrix4x4 g_particleXyMatrix;
extern Matrix4x4 g_particleXyzMatrix;
extern Matrix4x4 g_particleCompactMatrix[2];
extern Matrix4x4 g_particleCompactSecondMatrix[2];
extern Matrix4x4 g_particleCompactXyMatrix;
extern Matrix4x4 g_particleCompactXyzMatrix;

void PrepareParticleTransform();
void DiscardParticleMatrix(int32_t count);

#endif

#endif
