#include "shenmue_dc.h"
#define FLOAT_BITS(t, x) (*((const t *)(&(x))))
#include "s1/task/effe_particle_instance_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/particle_effects_dc.h"
#include <mathf.h>
#include <string.h>
#include "s1/task/effe_instances_dc.h"
#include "platform/dc/particle_simulation_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/effe_emitters_dc.h"
#endif

static uint32_t g_specialParticlePhase = 0;

static void RetireParticle(Particle *particle) {
    particle->flags = 0;
    particle->update = SpawnInactiveParticle;
}

static void SetParticleAlpha(Particle *particle, int32_t alpha) {
    particle->colour = (((uint32_t)(alpha)) << 24) | (particle->colour & 0x00ffffffU);
}

static void ParticleKind0Fade(Particle *particle, ParticleChannel *unused1) {
    float value;
    particle->position.x += particle->velocity.x;
    particle->position.y += particle->velocity.y;
    particle->position.z += particle->velocity.z;
    particle->phase1 = ((uint32_t)(particle->phase1)) + particle->phaseStep0;
    particle->scale += g_effeParticleKind0.decayStep;
    value = 1.0f - particle->scale * g_effeParticleKind0.decayScale;
    if (value < 0.0f)
        RetireParticle(particle);
    SetParticleAlpha(particle, ((int32_t)(value * 128.0f)));
}

static void ParticleKind0Rise(Particle *particle, ParticleChannel *unused1) {
    int32_t rising;
    float limit;
    particle->position.x += particle->velocity.x;
    particle->position.y += particle->velocity.y;
    particle->position.z += particle->velocity.z;
    particle->phase1 = ((uint32_t)(particle->phase1)) + particle->phaseStep0;
    particle->scale += g_effeParticleKind0.decayStep;
    rising = (particle->colour >> 24) + 6;
    limit = (1.0f - particle->scale * g_effeParticleKind0.decayScale) * 128.0f;
    if (limit > ((float)(rising)))
        SetParticleAlpha(particle, rising);
    else {
        SetParticleAlpha(particle, ((int32_t)(limit)));
        particle->update = ParticleKind0Fade;
    }
}

static void ParticleKind0Spawn(Particle *particle, ParticleChannel *unused1) {
    particle->flags = 0x80000000U;
    particle->update = ParticleKind0Rise;
    particle->scale = g_effeParticleKind0.particleScale;
    particle->phase1 = RandomInt();
    particle->phaseStep0 = 80;
}


void EFFE_SetInstanceIntensity(int32_t index, int32_t intensity) {
    const EffeInstance *const instance = g_effeParticleInstances[index];
    if (instance && instance->kind == 1)
        g_effeParticleKind1Intensity = ((float)(intensity));
}

static void ParticleKind1Drift(Particle *particle, ParticleChannel *unused1) {
    particle->position.x += particle->velocity.x;
    particle->position.y += particle->velocity.y;
    particle->position.z += particle->velocity.z;
    SetParticleAlpha(particle, ((int32_t)(g_effeParticleKind1Intensity)));
}

static void ParticleKind1Spawn(Particle *particle, ParticleChannel *unused1) {
    particle->flags = 0x80000000U;
    particle->update = ParticleKind1Drift;
    particle->scale = 1.0f;
}

static void ParticleKind2Fade(Particle *particle, ParticleChannel *unused1) {
    float value;
    particle->position.x += particle->velocity.x;
    particle->position.y += particle->velocity.y;
    particle->position.z += particle->velocity.z;
    particle->phase1 = ((uint32_t)(particle->phase1)) + particle->phaseStep0;
    particle->scale += g_effeParticleKind2.decayStep;
    value = 1.0f - particle->scale * g_effeParticleKind2.decayScale;
    if (value < 0.0f)
        RetireParticle(particle);
    SetParticleAlpha(particle, ((int32_t)((value * 0.79999995f) * 128.0f)));
}

static void ParticleKind2Swirl(Particle *particle, ParticleChannel *unused1) {
    int32_t alpha = particle->colour >> 24;
    const int32_t angle = ((int32_t)((((float)(2 * alpha)) * 8192.0f) / 45.0f));
    const float sine = SinFixed(angle & 0xffff);
    particle->position.x = SHEN_FMA(sine, particle->velocity.x, particle->position.x);
    particle->position.y += particle->velocity.y;
    particle->position.z = SHEN_FMA(sine, particle->velocity.z, particle->position.z);
    if (++alpha >= 127) {
        particle->velocity.x = SHEN_FMA(0.0019999999f, RandomFloat(), -0.00099999994f);
        particle->velocity.z = SHEN_FMA(0.0019999999f, RandomFloat(), -0.00099999994f);
        particle->velocity.y = SHEN_FMA(particle->velocity.y, RandomFloat(), 0.00099999994f);
        particle->update = ParticleKind2Fade;
        alpha = 127;
    }
    SetParticleAlpha(particle, alpha);
}

static void ParticleKind2Spawn(Particle *particle, ParticleChannel *unused1) {
    particle->flags = 0x80000000U;
    particle->update = ParticleKind2Swirl;
    particle->scale = g_effeParticleKind2.particleScale;
    particle->phase1 = 0;
    particle->phaseStep0 = 80;
    particle->velocity.x = SinFixed(g_specialParticlePhase) * 0.0004f;
    particle->velocity.z = CosFixed(g_specialParticlePhase) * 0.0004f;
    g_specialParticlePhase += 546;
    if (particle->velocity.x < 0.0f)
        particle->phaseStep0 = -particle->phaseStep0;
    if (particle->velocity.z < 0.0f)
        particle->phaseStep0 = -particle->phaseStep0;
}

static void IntegrateRadialParticle(Particle *particle, SHEN_CREF(EffeRadialParticleParameters) parameters) {
    float radialX = BITS_TO_FLOAT(particle->attribute);
    float radialZ = BITS_TO_FLOAT(particle->phaseStep1);
    particle->position.x += particle->velocity.x + radialX;
    particle->position.y += particle->velocity.y;
    particle->position.z += particle->velocity.z + radialZ;
    radialX *= parameters.damping;
    radialZ *= parameters.damping;
    particle->attribute = FLOAT_BITS(int32_t, radialX);
    particle->phaseStep1 = FLOAT_BITS(int32_t, radialZ);
    particle->phase1 = ((uint32_t)(particle->phase1)) + particle->phaseStep0;
    particle->scale += parameters.particle.decayStep;
}

static void RadialParticleFade3(Particle *particle, ParticleChannel *unused) {
    float scale;
    float value;
    const EffeRadialParticleParameters *parameters = &(g_effeRadialParticleKinds[3 - 3]);
    IntegrateRadialParticle(particle, (*parameters));
    scale = (particle->scale * parameters->particle.decayScale) * parameters->multiplier;
    value = 1.0f - scale;
    if (value <
#if SHENMUE_IS_S1
        kParticleTuningVelocityScale
#else
        0.0f
#endif
    )
        RetireParticle(particle);
    SetParticleAlpha(particle, ((int32_t)(value * 128.0f)));
}

static void RadialParticleFade4(Particle *particle, ParticleChannel *unused) {
    float scale;
    float value;
    const EffeRadialParticleParameters *parameters = &(g_effeRadialParticleKinds[4 - 3]);
    IntegrateRadialParticle(particle, (*parameters));
    scale = (particle->scale * parameters->particle.decayScale) * parameters->multiplier;
#if SHENMUE_IS_DEMO
    scale *= 3.0f;
#endif
    value = 1.0f - scale;
    if (value <
#if SHENMUE_IS_S1
        kParticleTuningVelocityScale
#else
        0.0f
#endif
    )
        RetireParticle(particle);
    SetParticleAlpha(particle, ((int32_t)(value * 128.0f)));
}

static void RadialParticleRise3(Particle *particle, ParticleChannel *unused) {
    int32_t rising;
    float scale;
    float limit;
    const EffeRadialParticleParameters *parameters = &(g_effeRadialParticleKinds[3 - 3]);
    IntegrateRadialParticle(particle, (*parameters));
    rising = (particle->colour >> 24) + parameters->fadeSteps + 1;
    scale = (particle->scale * parameters->particle.decayScale) * parameters->multiplier;
#if SHENMUE_IS_S1
    if (1.0f - scale < kParticleTuningVelocityScale) {
        RetireParticle(particle);
        return;
    }
#endif
    limit = (1.0f - scale) * 128.0f;
    if (limit > ((float)(rising)))
        SetParticleAlpha(particle, rising);
    else {
        SetParticleAlpha(particle, ((int32_t)(limit)));
        particle->update = RadialParticleFade3;
    }
}

static void RadialParticleRise4(Particle *particle, ParticleChannel *unused) {
    int32_t rising;
    float scale;
    float limit;
    const EffeRadialParticleParameters *parameters = &(g_effeRadialParticleKinds[4 - 3]);
    IntegrateRadialParticle(particle, (*parameters));
    rising = (particle->colour >> 24) + parameters->fadeSteps + 1;
    scale = (particle->scale * parameters->particle.decayScale) * parameters->multiplier;
#if SHENMUE_IS_DEMO
    scale *= 10000.0f;
#endif
#if SHENMUE_IS_S1
    if (1.0f - scale < kParticleTuningVelocityScale) {
        RetireParticle(particle);
        return;
    }
#endif
    limit = (1.0f - scale) * 128.0f;
    if (limit > ((float)(rising)))
        SetParticleAlpha(particle, rising);
    else {
        SetParticleAlpha(particle, ((int32_t)(limit)));
        particle->update = RadialParticleFade4;
    }
}

static void RadialParticleSpawn3(Particle *particle, ParticleChannel *unused) {
    const uint32_t angle = RandomInt() * 2;
    const EffeRadialParticleParameters *parameters = &(g_effeRadialParticleKinds[3 - 3]);
    const float cosine = CosFixed(angle) * parameters->radius;
    const float sine = SinFixed(angle) * parameters->radius;
    particle->attribute = FLOAT_BITS(int32_t, cosine);
    particle->phaseStep1 = FLOAT_BITS(int32_t, sine);
    particle->flags = 0x80000000U;
    particle->update = RadialParticleRise3;
    particle->scale = parameters->particle.particleScale;
    particle->phase1 = RandomInt();
    particle->phaseStep0 = 80;
}

static void RadialParticleSpawn4(Particle *particle, ParticleChannel *unused) {
    const uint32_t angle = RandomInt() * 2;
    const EffeRadialParticleParameters *parameters = &(g_effeRadialParticleKinds[4 - 3]);
    const float cosine = CosFixed(angle) * parameters->radius;
    const float sine = SinFixed(angle) * parameters->radius;
    particle->attribute = FLOAT_BITS(int32_t, cosine);
    particle->phaseStep1 = FLOAT_BITS(int32_t, sine);
    particle->flags = 0x80000000U;
    particle->update = RadialParticleRise4;
    particle->scale = parameters->particle.particleScale;
    particle->phase1 = RandomInt();
    particle->phaseStep0 = 80;
}

int32_t EFFE_CreateParticleInstance(const Vector3 *position, const Vector3 *range, int32_t count, float probability, uint32_t flags, int32_t kind) {
    Vector3 velocity;
    Vector3 velocityRange;
    float falloff[64];
    ParticleUpdate spawn;
    EffeRegistryCallback tune;
    int32_t token;
    EffeInstance *instance;
    register float decayStep;
    float decayScale;
    float particleScale;
    float fftStep;
    float fftScale;
    int32_t index;
    velocity = kEffeParticleInitialVelocity;
    velocityRange = kEffeParticleInitialVelocityRange;
    index = 0;
    while (g_effeParticleInstances[index] && index < 16)
        ++index;
    if (index >= 16)
        return -1;
    token = ((int32_t)(SHEN_NAME_VALUE(kEffeParticleAllocationToken)));
    g_effeParticleInstances[index] = instance = ((EffeInstance *)(HLib_AllocHeapMemBlock(sizeof(EffeInstance), token)));
    instance->position = *position;
    instance->range = *range;
    instance->velocity = velocity;
    instance->velocityRange = velocityRange;
    instance->width = 3.0f;
    instance->height = 3.0f;
    instance->probability = probability;
    instance->shared = nullptr;
    instance->flags = flags;
    instance->count = count;
    instance->kind = kind;
    decayStep = 0.0060392144f;
    decayScale = 1.2019607f;
    particleScale = 0.1f;
    fftStep = 128.0f;
    fftScale = 128.0f;
    switch (instance->kind) {
    case 0:
        instance->decayStep = g_effeParticleKind0.decayStep = decayStep;
        instance->decayScale = g_effeParticleKind0.decayScale = decayScale;
        instance->particleScale = g_effeParticleKind0.particleScale = particleScale;
        tune = EFFE_TuneParticleKind0;
        spawn = ParticleKind0Spawn;
        break;
    case 1:
        fftStep = 128.0f;
        fftScale = 54.0f;
        instance->decayStep = decayStep;
        instance->decayScale = 0.9117647f;
        instance->particleScale = particleScale;
        g_effeParticleKind1Intensity = 32.0f;
        tune = EFFE_TuneParticleKind1;
        spawn = ParticleKind1Spawn;
        instance->velocity.x = instance->velocity.y = instance->velocity.z = 0.0f;
        instance->velocityRange.x = instance->velocityRange.y = instance->velocityRange.z = 0.0f;
        instance->width = 8.0f;
        instance->height = 1.0f;
        break;
    case 2:
        instance->decayStep = g_effeParticleKind2.decayStep = decayStep;
        instance->decayScale = g_effeParticleKind2.decayScale = decayScale;
        instance->particleScale = g_effeParticleKind2.particleScale = particleScale;
        tune = EFFE_TuneParticleKind2;
        spawn = ParticleKind2Spawn;
        break;
    case 3:
        instance->decayStep = g_effeRadialParticleKinds[0].particle.decayStep = decayStep;
        instance->decayScale = g_effeRadialParticleKinds[0].particle.decayScale = decayScale;
        instance->particleScale = g_effeRadialParticleKinds[0].particle.particleScale = particleScale;
        g_effeRadialParticleKinds[0].radius = 0.0f;
        g_effeRadialParticleKinds[0].damping = 0.0f;
        g_effeRadialParticleKinds[0].fadeSteps = 3;
        g_effeRadialParticleKinds[0].multiplier = 1.0f;
        spawn = RadialParticleSpawn3;
        tune = EFFE_TuneParticleKind3;
        break;
    case 4:
        instance->decayStep = g_effeRadialParticleKinds[1].particle.decayStep = decayStep;
        instance->decayScale = g_effeRadialParticleKinds[1].particle.decayScale = decayScale;
        instance->particleScale = g_effeRadialParticleKinds[1].particle.particleScale = particleScale;
        g_effeRadialParticleKinds[1].radius = 0.0f;
        g_effeRadialParticleKinds[1].damping = 0.0f;
        g_effeRadialParticleKinds[1].fadeSteps = 3;
        g_effeRadialParticleKinds[1].multiplier = 1.0f;
        spawn = RadialParticleSpawn4;
        tune = EFFE_TuneParticleKind4;
        break;
    }
    instance->shared = g_effeSharedInstanceData[(instance->flags >> 4) & 15U];
    if (!instance->shared) {
        instance->shared = ((EffeSharedInstanceData *)(HLib_AllocHeapMemBlock(sizeof(EffeSharedInstanceData), token)));
        g_effeSharedInstanceData[(instance->flags >> 4) & 15U] = instance->shared;
        instance->shared->channel = EFFE_AllocateEffectRegistry(1, -1, nullptr, nullptr, token);
        instance->shared->retained08 = 0xfff;
        SetFftEffectColour(
#if SHENMUE_IS_S1
            g_effeFftData[instance->shared->channel],
#else
            instance->shared->channel,
#endif
            instance->shared->retained08);
        instance->shared->data = HLib_AllocHeapMemBlock(0x21f, token);
        memset(instance->shared->data, 0xff, 0x21f);
        SetFftEffectPixels(
#if SHENMUE_IS_S1
            g_effeFftData[instance->shared->channel],
#else
            instance->shared->channel,
#endif
            ((uint16_t *)((((uintptr_t)(instance->shared->data)) + 31U) & ~31U)));
        SetFftEffectFalloff(
#if SHENMUE_IS_S1
            g_effeFftData[instance->shared->channel],
#else
            instance->shared->channel,
#endif
            ScaleFftFalloff((fftScale * 100.0f) / 255.0f, BuildFftFalloff(((fftStep * 10.0f) / 255.0f) - 2.0f, falloff)));
        SetFftEffectPhaseScale(
#if SHENMUE_IS_S1
            g_effeFftData[instance->shared->channel],
#else
            instance->shared->channel,
#endif
            0.5f);
        instance->shared->references = 0;
        instance->shared->activeChannels = 0;
    }
    ++instance->shared->references;
    instance->channel = EFFE_AllocateEffectRegistry(0, instance->shared->channel, tune, instance, token);
    instance->data = HLib_AllocHeapMemBlock(((uint32_t)(instance->count)) * sizeof(Particle), token);
    InitializeParticleChannelParticles(instance->channel, instance->count, 0, instance->data);
    SetParticleChannelCallback(instance->channel, spawn);
    SetParticleChannelPositionRange(
        instance->channel, instance->position.x, instance->position.y, instance->position.z, instance->range.x, instance->range.y, instance->range.z);
    SetParticleChannelVelocityRange(instance->channel, instance->velocity.x, instance->velocity.y, instance->velocity.z, instance->velocityRange.x,
        instance->velocityRange.y, instance->velocityRange.z);
    SetParticleChannelSpawnProbability(instance->channel, instance->probability);
    SetParticleChannelSize(instance->channel, instance->width, instance->height);
    SetParticleChannelTexture(instance->channel, 16, 16, 0x102, ((uint32_t *)((((uintptr_t)(instance->shared->data)) + 31U) & ~31U)));
    SetParticleChannelBlendMode(instance->channel, 1);
    SetParticleChannelDepthMode(instance->channel, 1);
    EFFE_StopInstance(0, index);
    EFFE_EnqueueUpdateTask();
    return index;
}

#if SHENMUE_IS_S1

int32_t EFFE_ConfigureParticleInstance(
    register int32_t kind, register int32_t index, const Vector3 *position, const Vector3 *range, int32_t count, float probability, uint32_t flags) {
    Vector3 velocity;
    Vector3 velocityRange;
    float falloff[64];
    ParticleUpdate spawn;
    register EffeInstance *instance;
    float decayStep;
    float decayScale;
    float particleScale;
    velocity = kEffeParticleInitialVelocity;
    velocityRange = kEffeParticleInitialVelocityRange;
    instance = g_effeParticleInstances[index];
    instance->position = *position;
    instance->range = *range;
    instance->velocity = velocity;
    instance->velocityRange = velocityRange;
    instance->width = 3.0f;
    instance->height = 3.0f;
    instance->probability = probability;
    instance->flags = flags;
    instance->count = count;
    instance->kind = kind;
    decayScale = 1.2019607f;
    decayStep = 0.0060392144f;
    particleScale = 0.1f;
    switch (instance->kind) {
    case 0:
        instance->decayStep = g_effeParticleKind0.decayStep = decayStep;
        instance->decayScale = g_effeParticleKind0.decayScale = decayScale;
        instance->particleScale = g_effeParticleKind0.particleScale = particleScale;
#if defined(SHENMUE_S1_SHC)
        spawn = SpawnInactiveParticle;
#else
        spawn = ParticleKind0Spawn;
#endif
        break;
    case 1:
        instance->decayStep = decayStep;
        instance->decayScale = 0.9117647f;
        instance->particleScale = particleScale;
        g_effeParticleKind1Intensity = 32.0f;
        spawn = ParticleKind1Spawn;
        instance->velocity.x = instance->velocity.y = instance->velocity.z = 0.0f;
        instance->velocityRange.x = instance->velocityRange.y = instance->velocityRange.z = 0.0f;
        instance->width = 8.0f;
        instance->height = 1.0f;
        break;
    case 2:
        instance->decayStep = g_effeParticleKind2.decayStep = decayStep;
        instance->decayScale = g_effeParticleKind2.decayScale = decayScale;
        instance->particleScale = g_effeParticleKind2.particleScale = particleScale;
        spawn = ParticleKind2Spawn;
        break;
    case 3:
        instance->decayStep = g_effeRadialParticleKinds[0].particle.decayStep = decayStep;
        instance->decayScale = g_effeRadialParticleKinds[0].particle.decayScale = decayScale;
        instance->particleScale = g_effeRadialParticleKinds[0].particle.particleScale = particleScale;
        g_effeRadialParticleKinds[0].radius = 0.0f;
        g_effeRadialParticleKinds[0].damping = 0.0f;
        g_effeRadialParticleKinds[0].fadeSteps = 3;
        g_effeRadialParticleKinds[0].multiplier = 1.0f;
        spawn = RadialParticleSpawn3;
        break;
    case 4:
        instance->decayStep = g_effeRadialParticleKinds[1].particle.decayStep = decayStep;
        instance->decayScale = g_effeRadialParticleKinds[1].particle.decayScale = decayScale;
        instance->particleScale = g_effeRadialParticleKinds[1].particle.particleScale = particleScale;
        g_effeRadialParticleKinds[1].radius = 0.0f;
        g_effeRadialParticleKinds[1].damping = 0.0f;
        g_effeRadialParticleKinds[1].fadeSteps = 3;
        g_effeRadialParticleKinds[1].multiplier = 1.0f;
        spawn = RadialParticleSpawn4;
        break;
    }
    if (instance->shared) {
        SetFftEffectFalloff(g_effeFftData[instance->shared->channel], ScaleFftFalloff(5.0f, BuildFftFalloff(2.8f, falloff)));
        SetFftEffectPhaseScale(g_effeFftData[instance->shared->channel], 0.299999983f);
    }
    SetParticleChannelCallback(instance->channel, spawn);
    SetParticleChannelPositionRange(
        instance->channel, instance->position.x, instance->position.y, instance->position.z, instance->range.x, instance->range.y, instance->range.z);
    SetParticleChannelVelocityRange(instance->channel, instance->velocity.x, instance->velocity.y, instance->velocity.z, instance->velocityRange.x,
        instance->velocityRange.y, instance->velocityRange.z);
    SetParticleChannelSpawnProbability(instance->channel, instance->probability);
    SetParticleChannelSize(instance->channel, instance->width, instance->height);
    SetParticleChannelBlendMode(instance->channel, 1);
    SetParticleChannelDepthMode(instance->channel, 1);
    return index;
}
#endif

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3 kEffeParticleInitialVelocity = {0.0f, 0.007999999f, 0.0f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3 kEffeParticleInitialVelocityRange = {0.012999999f, 0.0039999997f, 0.012999999f};
#endif
