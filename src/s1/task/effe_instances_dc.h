#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_INSTANCES_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_INSTANCES_DC_HPP
#include "s1/task/effe_registry_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/math_dc.h"
#include "s1/hlib_dc.h"
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

struct EffeSharedInstanceData {
    int32_t channel;
    void *data;
    uint32_t retained08;
    int16_t references;
    uint16_t activeChannels;
};

struct EffeInstance {
    int32_t channel;
    int32_t count;
    void *data;
    Vector3 position;
    Vector3 range;
    Vector3 velocity;
    Vector3 velocityRange;
    uint32_t flags;
    float width;
    float height;
    float probability;
    float particleScale;
    float decayScale;
    float decayStep;
    uint32_t retained58;
    EffeSharedInstanceData *shared;
    uint32_t kind;
    float floor;
};
struct EffeParticleParameters {
    float decayStep;
    float decayScale;
    float particleScale;
};
struct EffeRadialParticleParameters {
    EffeParticleParameters particle;
    float radius;
    float damping;
    int32_t fadeSteps;
    float multiplier;
};







extern EffeInstance *g_effeParticleInstances[16];
extern EffeInstance *g_effeModelInstances[16];
extern EffeInstance *g_effeTerrainInstances[8];
extern EffeInstance *g_effeTextureInstances[16];
extern EffeSharedInstanceData *g_effeSharedInstanceData[2];
extern uint32_t g_effeInstanceState;
extern EffeParticleParameters g_effeParticleKind0;
extern float g_effeParticleKind1Intensity;
extern EffeParticleParameters g_effeParticleKind2;
extern EffeRadialParticleParameters g_effeRadialParticleKinds[2];
void EFFE_ResetInstanceTables();
void EFFE_ReleaseEffectRegistry(int32_t mode, int32_t index);
void EFFE_StopEffectRegistry(int32_t mode, int32_t index);
void EFFE_ReleaseInstance(int32_t mode, int32_t index);
void EFFE_StopInstance(int32_t mode, int32_t index);
void EFFE_SetInstanceSpawnProbability(int32_t mode, int32_t index, float probability);
void EFFE_StartInstance(int32_t mode, int32_t index);
int32_t EFFE_GetInstanceActive(int32_t mode, int32_t index);
void EFFE_SetInstancePositionRange(int32_t mode, int32_t index, const Vector3 *position, const Vector3 *range);
void EFFE_SetInstanceVelocityRange(int32_t mode, int32_t index, const Vector3 *velocity, const Vector3 *range);
void EFFE_SetInstanceDimensions(int32_t mode, int32_t index, float width, float height);
void EFFE_SetInstanceSize(int32_t mode, int32_t index, float size);
void EFFE_SetInstanceColour(int32_t mode, int32_t index, uint32_t alpha, uint32_t red, uint32_t green, uint32_t blue);
void EFFE_SetInstanceParticleScale(int32_t mode, int32_t index, float scale);
void EFFE_SetInstanceDecayStep(int32_t index, int32_t intensity);
void EFFE_SetInstanceDecayScale(int32_t index, int32_t intensity);
void EFFE_SetInstanceIntensity(int32_t index, int32_t intensity);
void EFFE_SetInstanceFftPhaseScale(int32_t index, float scale);
void EFFE_SetInstanceFftFalloff(int32_t index, float exponent, float scale);
void EFFE_TranslateInstanceParticles(int32_t mode, int32_t index, const Vector3 *translation);
void EFFE_SetInstanceRadialParameters(int32_t index, float radius, float damping);
void EFFE_SetInstanceFadeParameters(int32_t index, float duration, float multiplier);

#endif

#endif
