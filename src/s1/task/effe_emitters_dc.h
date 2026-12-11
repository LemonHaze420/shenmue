#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_EMITTERS_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_EMITTERS_DC_HPP
#include "shenmue_dc.h"
#include "s1/task/effe_particle_instance_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

struct SakuraEffectState {
    uint32_t counter;
    float sum;
    float rotation;
    float rotationBase;
    float rotationResponse;
    int32_t strengthShift;
    float controlScale;
    float rotationScale;
    float sizeScale;
    uint32_t *pixels;
};

#define kSakuraParticleToken ((shen_name)(SHEN_NAME4('T', 'R', 'C', 'R')))
#define kSakuraResourceToken ((shen_name)(SHEN_NAME4('T', 'A', 'K', 'I')))
extern const Vector3 kSakuraInitialVelocity;
extern const Vector3 kSakuraInitialVelocityRange;
extern const Vector3 kEfptInitialVelocity;
extern const Vector3 kEfptInitialVelocityRange;
extern SakuraEffectState g_sakuraEffectState;
extern const Vector3 kSakuraSceneOrigins[7];
extern const Vector3 kSakuraSceneRange;
extern Task *g_sakuraUpdateTask;
extern uint16_t *g_efptDefaultPixels;
#if SHENMUE_IS_S1
extern uint32_t g_effeParticleColour;
#endif
extern float g_genericParticleFloor;
extern Vector3 g_genericParticleAnchors[3];
extern const Vector4 kGenericParticleCurve[7];
void EFFE_GenericCurveParticle(Particle *, ParticleChannel *);
void EFFE_LoadSakuraResource();
void EFFE_InitializeSakuraScene();
void EFFE_UpdateSakuraScene(TaskData *);
void EFFE_SetEfptFloor(int32_t index, float floor);
int32_t EFFE_CreateSakuraInstance(const Vector3 *position, const Vector3 *range, int32_t count, float probability, uint32_t flags);
int32_t EFFE_CreateEfptInstance(
    const Vector3 *position, const Vector3 *range, int32_t count, float probability, uint32_t flags, float floor, const char *root, const char *filename);
int32_t EFFE_CreateGenericInstance(
    const Vector3 *position, const Vector3 *range, int32_t count, float probability, uint32_t flags, float floor, const char *root, const char *filename);

#endif

#endif
