#include "shenmue_dc.h"
#include "s1/task/effe_particle_instance_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/particle_effects_dc.h"
#include "s1/input_dc.h"
#include <mathf.h>

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#define PARTICLE_DECAY_STEP(value) SHEN_FMA(0.02f, (value) / 255.0f, -0.00399999973f)
#define PARTICLE_DECAY_SCALE(value) SHEN_FMA(1.0f, (value) / 255.0f, 0.7f)
#define PARTICLE_SCALE() ((g_inputState.slots[3].rightStickY / 255.0f) * 0.5f)
#define TUNING_CHANNEL(instance) \
    ((ParticleChannel *)((SHEN_BYTE *)g_particleChannels + (int16_t)((uint32_t)(instance)->channel * sizeof(ParticleChannel))))

#define TUNE_PARTICLE_FALLOFF(instance, stepInput, scaleInput) \
    do { \
        float falloff[64]; \
        (stepInput) = g_inputState.slots[3].triggers[0]; \
        (scaleInput) = g_inputState.slots[3].triggers[1]; \
        SetFftEffectFalloff(g_effeFftData[(instance)->shared->channel], \
            ScaleFftFalloff(((scaleInput) * 100.0f) / 255.0f, BuildFftFalloff(((stepInput) * 10.0f) / 255.0f - 2.0f, falloff))); \
    } while (0)

#pragma inline(TuneParticlePhase)
static void TuneParticlePhase(EffeInstance *instance) {
    if ((g_inputState.slots[2].held & 0x8000U) && (g_inputState.slots[2].held & 1U))
        SetFftEffectPhaseScale(g_effeFftData[instance->shared->channel], ((g_inputState.slots[2].rightStickY - 128.0f) / 255.0f) * 2.0f);
}

#define TUNE_PARTICLE_COLOUR(instance, sizeScale) \
    do { \
        int32_t index; \
        float sizeFactor; \
        TUNING_CHANNEL(instance)->colour = (((uint32_t)g_inputState.slots[2].triggers[0] << 16) & 0xff0000U) \
            | (((uint32_t)g_inputState.slots[2].triggers[1] << 8) & 0xff00U) | g_inputState.slots[2].leftStickX; \
        for (index = 0; index < (instance)->count; ++index) { \
            ((Particle *)(instance)->data)[index].colour &= 0xff000000U; \
            ((Particle *)(instance)->data)[index].colour |= TUNING_CHANNEL(instance)->colour; \
        } \
        sizeFactor = sizeScale; \
        (instance)->height = (g_inputState.slots[2].leftStickY / 255.0f) * sizeFactor; \
        (instance)->width = (g_inputState.slots[2].rightStickX / 255.0f) * sizeFactor; \
        SetParticleChannelSize((instance)->channel, (instance)->width, (instance)->height); \
    } while (0)

#define TUNE_PARTICLE_MOTION(instance, velocityScale, radial) \
    do { \
        const InputSlot *first; \
        const InputSlot *third = &g_inputState.slots[3]; \
        float velocityFactor = velocityScale; \
        if (radial) { \
            (instance)->velocity.x = ((third->leftStickX - 127.0f) / 255.0f) * velocityFactor; \
            (instance)->velocity.y = ((third->leftStickY - 127.0f) / 255.0f) * velocityFactor; \
            (instance)->velocity.z = ((third->rightStickX - 127.0f) / 255.0f) * velocityFactor; \
        } else { \
            (instance)->velocity.x = ((third->leftStickX) / 255.0f) * velocityFactor; \
            (instance)->velocity.y = ((third->leftStickY) / 255.0f) * velocityFactor; \
            (instance)->velocity.z = ((third->rightStickX) / 255.0f) * velocityFactor; \
        } \
        first = &g_inputState.slots[1]; \
        (instance)->velocityRange.x = (first->triggers[0] / 255.0f) * velocityFactor; \
        (instance)->velocityRange.y = (first->triggers[1] / 255.0f) * velocityFactor; \
        (instance)->velocityRange.z = (first->leftStickX / 255.0f) * velocityFactor; \
        SetParticleChannelVelocityRange((instance)->channel, (instance)->velocity.x, (instance)->velocity.y, (instance)->velocity.z, \
            (instance)->velocityRange.x, (instance)->velocityRange.y, (instance)->velocityRange.z); \
    } while (0)

#pragma inline(TuneParticleProbability)
static void TuneParticleProbability(EffeInstance *instance) {
    instance->probability = (g_inputState.slots[1].leftStickY / 255.0f) * 0.099999995f;
    SetParticleChannelSpawnProbability(instance->channel, instance->probability);
}

#pragma inline(TuneRadialParticle)
static void TuneRadialParticle(EffeRadialParticleParameters *radial) {
    if (g_inputState.slots[1].held & 0x8000U) {
        radial->fadeSteps = g_inputState.slots[1].rightStickX / 3;
        radial->multiplier = (g_inputState.slots[1].rightStickY / 255.0f) * 10.0f;
    }
    if (g_inputState.slots[1].held & 0x2000U) {
        radial->radius = g_inputState.slots[1].rightStickX / 255.0f;
        radial->damping = g_inputState.slots[1].rightStickY / 255.0f;
    }
}

void EFFE_TuneParticleKind0(void *argument) {
    EffeInstance *instance = (EffeInstance *)argument;
    float stepInput;
    float scaleInput;
    if (!(instance->flags & 1U))
        return;
    TUNE_PARTICLE_FALLOFF(instance, stepInput, scaleInput);
    TuneParticlePhase(instance);
    instance->decayStep = g_effeParticleKind0.decayStep = PARTICLE_DECAY_STEP(stepInput);
    instance->decayScale = g_effeParticleKind0.decayScale = PARTICLE_DECAY_SCALE(scaleInput);
    TUNE_PARTICLE_COLOUR(instance, 10.0f);
    TUNE_PARTICLE_MOTION(instance, 0.099999995f, 0);
    instance->particleScale = g_effeParticleKind0.particleScale = PARTICLE_SCALE();
    TuneParticleProbability(instance);
}

void EFFE_TuneParticleKind1(void *argument) {
    EffeInstance *instance = (EffeInstance *)argument;
    float stepInput;
    float scaleInput;
    if (!(instance->flags & 1U))
        return;
    TUNE_PARTICLE_FALLOFF(instance, stepInput, scaleInput);
    instance->decayStep = PARTICLE_DECAY_STEP(stepInput);
    instance->decayScale = PARTICLE_DECAY_SCALE(scaleInput);
    g_effeParticleKind1Intensity = (float)g_inputState.slots[1].rightStickY;
    TUNE_PARTICLE_COLOUR(instance, 10.0f);
    TUNE_PARTICLE_MOTION(instance, 0.099999995f, 0);
    instance->particleScale = PARTICLE_SCALE();
    TuneParticleProbability(instance);
}

void EFFE_TuneParticleKind2(void *argument) {
    EffeInstance *instance = (EffeInstance *)argument;
    float stepInput;
    float scaleInput;
    if (!(instance->flags & 1U))
        return;
    TUNE_PARTICLE_FALLOFF(instance, stepInput, scaleInput);
    instance->decayStep = g_effeParticleKind2.decayStep = PARTICLE_DECAY_STEP(stepInput);
    instance->decayScale = g_effeParticleKind2.decayScale = PARTICLE_DECAY_SCALE(scaleInput);
    TUNE_PARTICLE_COLOUR(instance, 0.19999999f);
    TUNE_PARTICLE_MOTION(instance, 0.0029999998f, 0);
    instance->particleScale = g_effeParticleKind2.particleScale = PARTICLE_SCALE();
    TuneParticleProbability(instance);
}

void EFFE_TuneParticleKind3(void *argument) {
    EffeInstance *instance = (EffeInstance *)argument;
    float stepInput;
    float scaleInput;
    if (!(instance->flags & 1U))
        return;
    TUNE_PARTICLE_FALLOFF(instance, stepInput, scaleInput);
    instance->decayStep = g_effeRadialParticleKinds[0].particle.decayStep = PARTICLE_DECAY_STEP(stepInput);
    instance->decayScale = g_effeRadialParticleKinds[0].particle.decayScale = PARTICLE_DECAY_SCALE(scaleInput);
    TuneParticlePhase(instance);
    TUNE_PARTICLE_COLOUR(instance, 10.0f);
    TUNE_PARTICLE_MOTION(instance, 0.099999995f, 1);
    instance->particleScale = g_effeRadialParticleKinds[0].particle.particleScale = PARTICLE_SCALE();
    if (!(g_inputState.slots[1].held & 0x200U))
        TuneParticleProbability(instance);
    TuneRadialParticle(&g_effeRadialParticleKinds[0]);
}

void EFFE_TuneParticleKind4(void *argument) {
    EffeInstance *instance = (EffeInstance *)argument;
    float stepInput;
    float scaleInput;
    if (!(instance->flags & 1U))
        return;
    TUNE_PARTICLE_FALLOFF(instance, stepInput, scaleInput);
    instance->decayStep = g_effeRadialParticleKinds[1].particle.decayStep = PARTICLE_DECAY_STEP(stepInput);
    instance->decayScale = g_effeRadialParticleKinds[1].particle.decayScale = PARTICLE_DECAY_SCALE(scaleInput);
    TuneParticlePhase(instance);
    TUNE_PARTICLE_COLOUR(instance, 10.0f);
    TUNE_PARTICLE_MOTION(instance, 0.099999995f, 1);
    instance->particleScale = g_effeRadialParticleKinds[1].particle.particleScale = PARTICLE_SCALE();
    if (!(g_inputState.slots[1].held & 0x200U))
        TuneParticleProbability(instance);
    TuneRadialParticle(&g_effeRadialParticleKinds[1]);
}

#undef TUNE_PARTICLE_FALLOFF
#undef TUNE_PARTICLE_COLOUR
#undef TUNE_PARTICLE_MOTION
#undef TUNING_CHANNEL
#undef PARTICLE_DECAY_STEP
#undef PARTICLE_DECAY_SCALE
#undef PARTICLE_SCALE
#else
#if defined(SHENMUE_S1_SHC)
#pragma inline(TuneParticleInstance)
#endif
static void TuneParticleInstance(int32_t kind, EffeInstance *instance) {
    InputSlot *first;
    InputSlot *second;
    InputSlot *third;
    float stepInput;
    float scaleInput;
    float falloff[64];
    float step;
    float scale;
    EffeParticleParameters *parameters;
    Particle *particles;
    int32_t index;
    float particleScale;
    FftEffectHandle fft;
    ParticleChannel *channel;
    float sizeScale;
    float velocityScale;
    if (!(instance->flags & 1U))
        return;
    first = &(g_inputState.slots[1]);
    second = &(g_inputState.slots[2]);
    third = &(g_inputState.slots[3]);
    stepInput = third->triggers[0];
    scaleInput = third->triggers[1];
#if SHENMUE_IS_S1
    fft = g_effeFftData[instance->shared->channel];
#else
    fft = instance->shared->channel;
#endif

    BuildFftFalloff(((stepInput * 10.0f) / 255.0f) - 2.0f, falloff);
    ScaleFftFalloff((scaleInput * 100.0f) / 255.0f, falloff);
    SetFftEffectFalloff(fft, falloff);
    if (kind == 0 && (second->held & 0x8001U) == 0x8001U)
        SetFftEffectPhaseScale(fft, ((((float)(second->rightStickY)) - 128.0f) / 255.0f) * 2.0f);
    step = SHEN_FMA(kParticleTuningStepScale, stepInput / 255.0f, kParticleTuningStepBias);
    scale = SHEN_FMA(1.0f, scaleInput / 255.0f, kParticleTuningDecayBias);
    parameters = nullptr;
    if (kind == 0)
        parameters = &g_effeParticleKind0;
    else if (kind == 2)
        parameters = &g_effeParticleKind2;
    else if (kind >= 3)
        parameters = &g_effeRadialParticleKinds[kind - 3].particle;
    if (kind != 1)
        parameters->decayStep = step;
    instance->decayStep = step;
    if (kind != 1)
        parameters->decayScale = scale;
    instance->decayScale = scale;
    if (kind == 1)
        g_effeParticleKind1Intensity = ((float)(first->rightStickY));
    if ((kind == 3 || (SHENMUE_IS_S1 && kind == 4)) && (second->held & 0x8001U) == 0x8001U)
        SetFftEffectPhaseScale(fft, ((((float)(second->rightStickY)) - 128.0f) / 255.0f) * 2.0f);
#if SHENMUE_IS_S1
    channel = ((ParticleChannel *)(((SHEN_BYTE *)(g_particleChannels)) + ((int16_t)(((uint32_t)(instance->channel)) * sizeof(ParticleChannel)))));
#else
    channel = &(g_particleChannels[instance->channel]);
#endif
    channel->colour = (((uint32_t)(second->triggers[0])) << 16) | (((uint32_t)(second->triggers[1])) << 8) | second->leftStickX;
    particles = ((Particle *)(instance->data));
    for (index = 0; index < instance->count; ++index)
        particles[index].colour = (particles[index].colour & 0xff000000U) | channel->colour;
    sizeScale = kind == 2 ? kParticleTuningFineSizeScale : 10.0f;
    instance->height = (((float)(second->leftStickY)) / 255.0f) * sizeScale;
    instance->width = (((float)(second->rightStickX)) / 255.0f) * sizeScale;
    SetParticleChannelSize(instance->channel, instance->width, instance->height);
    velocityScale = kind == 2 ? kParticleTuningFineVelocityScale : kParticleTuningVelocityScale;
    if (kind >= 3) {
        instance->velocity.x = ((((float)(third->leftStickX)) - 127.0f) / 255.0f) * velocityScale;
        instance->velocity.y = ((((float)(third->leftStickY)) - 127.0f) / 255.0f) * velocityScale;
        instance->velocity.z = ((((float)(third->rightStickX)) - 127.0f) / 255.0f) * velocityScale;
    } else {
        instance->velocity.x = (((float)(third->leftStickX)) / 255.0f) * velocityScale;
        instance->velocity.y = (((float)(third->leftStickY)) / 255.0f) * velocityScale;
        instance->velocity.z = (((float)(third->rightStickX)) / 255.0f) * velocityScale;
    }
    instance->velocityRange.x = (((float)(first->triggers[0])) / 255.0f) * velocityScale;
    instance->velocityRange.y = (((float)(first->triggers[1])) / 255.0f) * velocityScale;
    instance->velocityRange.z = (((float)(first->leftStickX)) / 255.0f) * velocityScale;
    SetParticleChannelVelocityRange(instance->channel, instance->velocity.x, instance->velocity.y, instance->velocity.z, instance->velocityRange.x,
        instance->velocityRange.y, instance->velocityRange.z);
    particleScale = (((float)(third->rightStickY)) / 255.0f) * 0.5f;
    if (kind != 1)
        parameters->particleScale = particleScale;
    instance->particleScale = particleScale;
    if (kind < 3 || !(first->held & 0x200U)) {
        instance->probability = (((float)(first->leftStickY)) / 255.0f) * kParticleTuningVelocityScale;
        SetParticleChannelSpawnProbability(instance->channel, instance->probability);
    }
    if (kind >= 3) {
        EffeRadialParticleParameters *radial = &(g_effeRadialParticleKinds[kind - 3]);
        if (first->held & 0x8000U) {
            radial->fadeSteps = first->rightStickX / 3;
            radial->multiplier = (((float)(first->rightStickY)) / 255.0f) * 10.0f;
        }
        if (first->held & 0x2000U) {
            radial->radius = ((float)(first->rightStickX)) / 255.0f;
            radial->damping = ((float)(first->rightStickY)) / 255.0f;
        }
    }
}

void EFFE_TuneParticleKind0(void *argument) {
    TuneParticleInstance(0, ((EffeInstance *)(argument)));
}

void EFFE_TuneParticleKind1(void *argument) {
    TuneParticleInstance(1, ((EffeInstance *)(argument)));
}

void EFFE_TuneParticleKind2(void *argument) {
    TuneParticleInstance(2, ((EffeInstance *)(argument)));
}

void EFFE_TuneParticleKind3(void *argument) {
    TuneParticleInstance(3, ((EffeInstance *)(argument)));
}

void EFFE_TuneParticleKind4(void *argument) {
    TuneParticleInstance(4, ((EffeInstance *)(argument)));
}

#endif
#endif
