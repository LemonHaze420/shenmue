#include "common/types_dc.h"
#include "shenmue_dc.h"
#include "s1/task/effe_particle_test_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/particle_effects_dc.h"
#include "platform/dc/particle_simulation_dc.h"
#include "platform/dc/matrix_dc.h"

ParticleTestAttachment g_particleTestAttachment = SHEN_ZERO;
ParticleTestParameters g_particleTestParameters = SHEN_ZERO;
Particle *g_particleTestParticles[2] = SHEN_ZERO;
uint16_t *g_particleTestPixels = nullptr;
int32_t g_particleTestChannels[2] = SHEN_ZERO;
int32_t g_particleTestFftChannel = 0;

void EFFE_SetParticleTestPosition(int32_t unused, const Vector3 *position) {
    g_particleTestAttachment.position = *position;
}

void EFFE_SetParticleTestRotation(int32_t unused, int32_t x, int32_t y, int32_t z) {
    g_particleTestAttachment.rotation.x = x;
    g_particleTestAttachment.rotation.y = y;
    g_particleTestAttachment.rotation.z = z;
}

void EFFE_InitializeParticleTestAttachment(ParticleTestAttachment *attachment) {
    attachment->position.x = 0.0f;
    attachment->position.y = -100.0f;
    attachment->position.z = 0.0f;
    attachment->direction.x = 0.0f;
    attachment->direction.y = 0.0f;
    attachment->direction.z = 0.997f;
    attachment->scale.x = 1.0f;
    attachment->scale.y = 1.0f;
    attachment->scale.z = 1.0f;
    {
    struct Vector3 initialValue0 = {0};
    attachment->velocity = initialValue0;
}
}

void EFFE_InitializeParticleTestParameters(ParticleTestParameters *parameters) {
    parameters->position.x = 22.66f;
    parameters->position.y = -0.22999999f;
    parameters->position.z = -16.269999f;
    parameters->secondPositionOffset.x = -43.93f;
    parameters->secondPositionOffset.y = 0.0f;
    parameters->secondPositionOffset.z = 0.0f;
    parameters->positionRange.x = 0.001f;
    parameters->positionRange.y = 0.001f;
    parameters->positionRange.z = 0.001f;
    parameters->velocity.x = 0.08f;
    parameters->velocity.y = 0.0f;
    parameters->velocity.z = 0.0f;
    parameters->velocityRange.x = 0.01f;
    parameters->velocityRange.y = 0.01f;
    parameters->velocityRange.z = -0.01f;
    parameters->secondVelocity.x = -0.08f;
    parameters->secondVelocity.y = 0.0f;
    parameters->secondVelocity.z = 0.0f;
    parameters->retainedVector48.x = -0.01f;
    parameters->retainedVector48.y = 0.01f;
    parameters->retainedVector48.z = -0.01f;
    parameters->width = 1.1199999f;
    parameters->height = 1.1199999f;
    parameters->colour = 0x8fffffffU;
    parameters->probability = 0.02f;
    parameters->falloffScale = 2.31f;
    parameters->falloffExponent = 4.91f;
    parameters->phaseScale = 0.47f;
    parameters->alphaStep = -0.001f;
    parameters->minimumAlpha = 0.01f;
    parameters->scaleStep = 0.04f;
}

static void ParticleTestSpawn(Particle *particle, ParticleChannel *particleChannel) {
    particle->flags |= 0x80000000U;
    particle->update = EFFE_ParticleTestMove;
    particle->attribute = ((int32_t)floatAsU32(((float)(particle->colour >> 24)) / 255.0f));
    particle->phaseStep0 = ((int32_t)(g_particleTestParameters.alphaStep));
    particle->phaseStep1 = ((int32_t)(g_particleTestParameters.minimumAlpha));
    g_particleTestScaleStep = g_particleTestParameters.scaleStep;
    particle->scale = 1.0f;
}

void EFFE_UpdateParticleTest(void *unused) {
    Vector3 transformed;
    Vector3 mirrored;
    ParticleTestAttachment *attachment = &(g_particleTestAttachment);
    ParticleTestParameters *parameters = &(g_particleTestParameters);
    PushUnitMatrix();
    Matrix4x4_preTranslate(attachment->position.x, attachment->position.y, attachment->position.z);
    Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(attachment->rotation.z)));
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(attachment->rotation.y)));
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(attachment->rotation.x)));

    Matrix4x4_TransformPoint(&parameters->position, &transformed);
    SetParticleChannelPositionRange(g_particleTestChannels[0], transformed.x, transformed.y, transformed.z, 0, 0, 0);
    mirrored.x = -parameters->position.x;
    mirrored.y = parameters->position.y;
    mirrored.z = parameters->position.z;
    Matrix4x4_TransformPoint(&mirrored, &transformed);
    SetParticleChannelPositionRange(g_particleTestChannels[1], transformed.x, transformed.y, transformed.z, 0, 0, 0);
    Matrix4x4_Transform(&parameters->velocity, &transformed);
    SetParticleChannelVelocityRange(g_particleTestChannels[0], transformed.x, transformed.y, transformed.z, 0, 0, 0);
    SetParticleChannelVelocityRange(g_particleTestChannels[1], -transformed.x, -transformed.y, -transformed.z, 0, 0, 0);
    Matrix4x4_Pop(1);
    SetParticleChannelSpawnProbability(g_particleTestChannels[0], parameters->probability);
    SetParticleChannelSize(g_particleTestChannels[0], parameters->width, parameters->height);
    SetParticleChannelSpawnProbability(g_particleTestChannels[1], parameters->probability);
    SetParticleChannelSize(g_particleTestChannels[1], parameters->width, parameters->height);
}

int32_t EFFE_InitializeParticleTest() {
    ParticleTestParameters *parameters;
    float falloff[64];
    parameters = &(g_particleTestParameters);
    EFFE_InitializeParticleTestParameters(parameters);
    EFFE_InitializeParticleTestAttachment(&g_particleTestAttachment);
    g_particleTestParticles[0] = ((Particle *)(HLib_AllocHeapMemBlock(0x9600, kParticleTestAllocationToken)));
    g_particleTestParticles[1] = ((Particle *)(HLib_AllocHeapMemBlock(0x9600, kParticleTestAllocationToken)));
    g_particleTestPixels = ((uint16_t *)(HLib_AllocHeapMemBlock(0x200, kParticleTestAllocationToken)));
    g_particleTestFftChannel = EFFE_AllocateEffectRegistry(1, -1, nullptr, nullptr, kParticleTestAllocationToken);
    g_particleTestChannels[0] = EFFE_AllocateEffectRegistry(0, -1, EFFE_UpdateParticleTest, nullptr, kParticleTestAllocationToken);
    EFFE_StartEffectRegistry(0, g_particleTestChannels[0]);
    g_particleTestChannels[1] = EFFE_AllocateEffectRegistry(0, -1, nullptr, nullptr, kParticleTestAllocationToken);
    EFFE_StartEffectRegistry(0, g_particleTestChannels[1]);
    SetFftEffectColour(g_particleTestFftChannel, 0xffff);
    SetFftEffectPixels(g_particleTestFftChannel, g_particleTestPixels);
    SetFftEffectActive(g_particleTestFftChannel, 1);
#if defined(SHENMUE_S1_SHC)
    InitializeParticleChannelWithSpawnMode(g_particleTestChannels[0], 600, 0, g_particleTestParticles[0], 0);
#else
    InitializeParticleChannelParticles(g_particleTestChannels[0], 600, 0, g_particleTestParticles[0]);
#endif
    SetParticleChannelPositionRange(g_particleTestChannels[0], parameters->position.x, parameters->position.y, parameters->position.z,
        parameters->positionRange.x, parameters->positionRange.y, parameters->positionRange.z);
    SetParticleChannelCallback(g_particleTestChannels[0], ParticleTestSpawn);
    SetParticleChannelVelocityRange(g_particleTestChannels[0], parameters->velocity.x, parameters->velocity.y, parameters->velocity.z,
        parameters->velocityRange.x, parameters->velocityRange.y, parameters->velocityRange.z);
    SetParticleChannelSpawnProbability(g_particleTestChannels[0], parameters->probability);
    SetParticleChannelSize(g_particleTestChannels[0], parameters->width, parameters->height);
    SetParticleChannelTexture(g_particleTestChannels[0], 16, 16, 0x102, ((uint32_t *)(g_particleTestPixels)));
    SetParticleChannelBlendMode(g_particleTestChannels[0], 1);
    SetParticleChannelDepthMode(g_particleTestChannels[0], 1);
    SetParticleChannelActive(g_particleTestChannels[0], 1);
    g_particleChannels[g_particleTestChannels[0]].colour = parameters->colour;
#if defined(SHENMUE_S1_SHC)
    InitializeParticleChannelWithSpawnMode(g_particleTestChannels[1], 600, 0, g_particleTestParticles[1], 0);
#else
    InitializeParticleChannelParticles(g_particleTestChannels[1], 600, 0, g_particleTestParticles[1]);
#endif
    SetParticleChannelPositionRange(g_particleTestChannels[1], parameters->position.x + parameters->secondPositionOffset.x,
        parameters->position.y + parameters->secondPositionOffset.y, parameters->position.z + parameters->secondPositionOffset.z,
        parameters->positionRange.x, parameters->positionRange.y, parameters->positionRange.z);
    SetParticleChannelCallback(g_particleTestChannels[1], ParticleTestSpawn);
    SetParticleChannelVelocityRange(g_particleTestChannels[1], parameters->secondVelocity.x, parameters->secondVelocity.y, parameters->secondVelocity.z,
        parameters->velocityRange.x, parameters->velocityRange.y, parameters->velocityRange.z);
    SetParticleChannelSpawnProbability(g_particleTestChannels[1], parameters->probability);
    SetParticleChannelSize(g_particleTestChannels[1], parameters->width, parameters->height);
    SetParticleChannelTexture(g_particleTestChannels[1], 16, 16, 0x102, ((uint32_t *)(g_particleTestPixels)));
    SetParticleChannelBlendMode(g_particleTestChannels[1], 1);
    SetParticleChannelDepthMode(g_particleTestChannels[1], 1);
    SetParticleChannelActive(g_particleTestChannels[1], 1);
    g_particleChannels[g_particleTestChannels[1]].colour = parameters->colour;
    SetFftEffectFalloff(g_particleTestFftChannel, ScaleFftFalloff(parameters->falloffScale, BuildFftFalloff(parameters->falloffExponent, falloff)));
    SetFftEffectPhaseScale(g_particleTestFftChannel, parameters->phaseScale);
    UpdateFftEffects();
    UpdateParticleChannel(g_particleTestChannels[0]);
    UpdateParticleChannel(g_particleTestChannels[1]);
    EFFE_ReleaseEffectRegistry(1, g_particleTestFftChannel);
    return 0;
}

#endif
