#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_PARTICLE_TEST_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_PARTICLE_TEST_DC_HPP
#include "shenmue_dc.h"
#include "s1/task/effe_particle_instance_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct ParticleTestAttachment {
    SHEN_BYTE retained00[8];
    Vector3 position;
    Vector3 direction;
    Vector3 velocity;
    Vector3i rotation;
    Vector3 scale;
    uint32_t retained44;
};
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
struct ParticleTestLink {
    ParticleTestLink *next;
    int32_t type;
};
struct ParticleTestAttachment {
    ParticleTestLink link;
    Vector3 position;
    Vector3i rotation;
};
#endif

struct ParticleTestParameters {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    Vector3 position;
    Vector3 secondPositionOffset;
    Vector3 positionRange;
    Vector3 velocity;
    Vector3 velocityRange;
    Vector3 secondVelocity;
    Vector3 retainedVector48;
    float width;
    uint32_t retained58;
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
    ParticleTestLink link;
    int32_t channel;
    int32_t count;
    void *particles;
    Vector3 position;
    float positionSpread;
    Vector3 velocity;
    float velocitySpread;
    float width;
#endif
    float height;
    uint32_t colour;
    float probability;
    float falloffScale;
    float falloffExponent;
    float phaseScale;
    float scaleStep;
    float alphaStep;
    float minimumAlpha;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#define kParticleTestAllocationToken ((shen_name)(SHEN_NAME4('E', 'F', 'C', 'T')))
extern ParticleTestAttachment g_particleTestAttachment;
extern ParticleTestParameters g_particleTestParameters;
extern Particle *g_particleTestParticles[2];
extern uint16_t *g_particleTestPixels;
extern int32_t g_particleTestChannels[2];
extern int32_t g_particleTestFftChannel;
extern float g_particleTestScaleStep;
int32_t EFFE_InitializeParticleTest();
void EFFE_SetParticleTestPosition(int32_t ignored, const Vector3 *position);
void EFFE_SetParticleTestRotation(int32_t ignored, int32_t x, int32_t y, int32_t z);
void EFFE_InitializeParticleTestAttachment(ParticleTestAttachment *attachment);
void EFFE_InitializeParticleTestParameters(ParticleTestParameters *parameters);
void EFFE_UpdateParticleTest(void *argument);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
extern ParticleTestLink *g_particleTestList;
#define kParticleTestAllocationToken ((shen_name)(SHEN_NAME4('E', 'F', 'C', 'T')))
extern uint16_t *g_particleTestPixels;
extern int32_t g_particleTestFftChannel;
extern float g_particleTestScaleStep;
int32_t EFFE_InitializeParticleTest(int32_t count, int32_t kind);
void EFFE_StartParticleTests();
void EFFE_StopParticleTests();
void EFFE_ReleaseParticleTests();
void EFFE_SetParticleTestPosition(const Vector3 *position);
void EFFE_SetParticleTestRotation(int32_t x, int32_t y, int32_t z);
void EFFE_SetParticleTestProbability(float probability);
void EFFE_SetParticleTestDimensions(float width, float height);
void EFFE_SetParticleTestColour(int32_t unused, int32_t alpha, int32_t red, int32_t green, int32_t blue);
void EFFE_SetParticleTestFade(float scaleStep, float alphaStep);
void EFFE_SetParticleTestSpread(float position, float velocity);
void EFFE_SetParticleTestSourcePosition(int32_t unused, int32_t index, const Vector3 *position);
void EFFE_SetParticleTestVelocity(int32_t unused, int32_t index, const Vector3 *velocity);
void EFFE_InitializeParticleTestAttachment(ParticleTestAttachment *attachment);
int32_t EFFE_InitializeParticleTestParameters(ParticleTestParameters *parameters, int32_t kind, int32_t index);
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void EFFE_ParticleTestMove(Particle *particle, ParticleChannel *channel);

#endif

#endif
