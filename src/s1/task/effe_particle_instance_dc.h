#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_PARTICLE_INSTANCE_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_PARTICLE_INSTANCE_DC_HPP
#include "shenmue_dc.h"
#include "s1/task/effe_instances_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/particle_simulation_dc.h"

#define kEffeParticleAllocationToken ((shen_name)(SHEN_NAME4('E', 'F', 'P', 'T')))
extern const Vector3 kEffeParticleInitialVelocity;
extern const Vector3 kEffeParticleInitialVelocityRange;
SHEN_INLINE constexpr float kParticleTuningStepScale = 0.02f;
SHEN_INLINE constexpr float kParticleTuningStepBias = -0.0039999997f;
SHEN_INLINE constexpr float kParticleTuningDecayBias = 0.7f;
SHEN_INLINE constexpr float kParticleTuningVelocityScale = 0.099999994f;
SHEN_INLINE constexpr float kParticleTuningFineVelocityScale = 0.0029999998f;
SHEN_INLINE constexpr float kParticleTuningFineSizeScale = 0.19999999f;
void EFFE_TuneParticleKind0(void *);
void EFFE_TuneParticleKind1(void *);
void EFFE_TuneParticleKind2(void *);
void EFFE_TuneParticleKind3(void *);
void EFFE_TuneParticleKind4(void *);
int32_t EFFE_CreateParticleInstance(const Vector3 *position, const Vector3 *range, int32_t count, float probability, uint32_t flags, int32_t kind);

#if SHENMUE_IS_S1
int32_t EFFE_ConfigureParticleInstance(
    int32_t kind, int32_t index, const Vector3 *position, const Vector3 *range, int32_t count, float probability, uint32_t flags);
#endif

#endif

#endif
