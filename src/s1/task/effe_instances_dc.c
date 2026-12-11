#include "shenmue_dc.h"
#include "s1/task/effe_instances_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/particle_effects_dc.h"
#include "platform/dc/particle_simulation_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/effe_emitters_dc.h"
#endif
#include <mathf.h>

EffeInstance *g_effeParticleInstances[16] = SHEN_ZERO;
EffeInstance *g_effeModelInstances[16] = SHEN_ZERO;
EffeInstance *g_effeTerrainInstances[8] = SHEN_ZERO;
EffeInstance *g_effeTextureInstances[16] = SHEN_ZERO;
EffeSharedInstanceData *g_effeSharedInstanceData[2] = SHEN_ZERO;
uint32_t g_effeInstanceState = 0;

EffeParticleParameters g_effeParticleKind0 = SHEN_ZERO;
float g_effeParticleKind1Intensity = 0.0f;
EffeParticleParameters g_effeParticleKind2 = SHEN_ZERO;
EffeRadialParticleParameters g_effeRadialParticleKinds[2] = SHEN_ZERO;

void EFFE_ResetInstanceTables() {
    int32_t index;
    for (index = 0; index < 16; ++index)
        g_effeParticleInstances[index] = nullptr;
    {
    int32_t index = 0;
    for (; index < 16; ++index)
        g_effeModelInstances[index] = nullptr;
    }
    {
    int32_t index = 0;
    for (; index < 8; ++index)
        g_effeTerrainInstances[index] = nullptr;
    }
    {
    int32_t index = 0;
    for (; index < 16; ++index)
        g_effeTextureInstances[index] = nullptr;
    }
    {
    int32_t index = 0;
    for (; index < 2; ++index)
        g_effeSharedInstanceData[index] = nullptr;
    }
#if SHENMUE_IS_S1
    g_efptDefaultPixels = nullptr;
#else
    g_effeInstanceState = 0;
#endif
}

void EFFE_ReleaseInstance(int32_t mode, int32_t index) {
    EffeInstance *instance = nullptr;
    switch (mode) {
    case 0:
        instance = g_effeParticleInstances[index];
        if (instance->data)
            HLib_FreeTaskDataDefault(((TaskData *)(instance->data)));
        g_effeParticleInstances[index] = nullptr;
        break;
    case 1:
        instance = g_effeModelInstances[index];
        if (instance->data)
            HLib_FreeTaskDataDefault(((TaskData *)(instance->data)));
        g_effeModelInstances[index] = nullptr;
        break;
    case 2:
        instance = g_effeTerrainInstances[index];
        if (instance->data)
            HLib_FreeTaskDataDefault(((TaskData *)(instance->data)));
        g_effeTerrainInstances[index] = nullptr;
        break;
    case 3:
        instance = g_effeTextureInstances[index];
        if (instance->data)
            HLib_FreeTaskDataDefault(((TaskData *)(instance->data)));
        g_effeTextureInstances[index] = nullptr;
        break;
    }
    if (!instance)
        return;
    if (instance->shared) {
        switch (instance->kind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
#if SHENMUE_IS_S1
            if (instance->shared->data)
                ReleaseParticleChannelTexture(instance->channel);
#endif
            --instance->shared->references;
            if (!instance->shared->references) {
                EFFE_ReleaseEffectRegistry(1, instance->shared->channel);
                g_effeSharedInstanceData[(instance->flags >> 4) & 15U] = nullptr;
#if SHENMUE_IS_S1
                if (instance->shared->data)
#endif
                    HLib_FreeTaskDataDefault(((TaskData *)(instance->shared->data)));
#if SHENMUE_IS_S1
                if (instance->shared)
#endif
                    HLib_FreeTaskDataDefault(((TaskData *)(instance->shared)));
            }
            break;
        }
    }
    EFFE_ReleaseEffectRegistry(0, instance->channel);
    HLib_FreeTaskDataDefault(((TaskData *)(instance)));
}

void EFFE_StartInstance(int32_t mode, int32_t index) {
    EffeInstance *instance = nullptr;
    switch (mode) {
    case 0:
        instance = g_effeParticleInstances[index];
        EFFE_StartEffectRegistry(0, instance->channel);
        break;
    case 1:
        instance = g_effeModelInstances[index];
        EFFE_StartEffectRegistry(0, instance->channel);
        break;
    case 2:
        instance = g_effeTerrainInstances[index];
        EFFE_StartEffectRegistry(0, instance->channel);
        break;
    case 3:
        instance = g_effeTextureInstances[index];
        EFFE_StartEffectRegistry(0, instance->channel);
        break;
    }
    if (!instance)
        return;
    if (instance->shared) {
        switch (instance->kind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            EFFE_StartEffectRegistry(1, instance->shared->channel);
            instance->shared->activeChannels |= 1 << instance->channel;
            break;
        }
    }
    instance->flags |= 2U;
}

void EFFE_StopInstance(int32_t mode, int32_t index) {
    EffeInstance *instance = nullptr;
    switch (mode) {
    case 0:
        instance = g_effeParticleInstances[index];
        if (!instance)
            return;
        EFFE_StopEffectRegistry(0, instance->channel);
        break;
    case 1:
        instance = g_effeModelInstances[index];
        if (!instance)
            return;
        EFFE_StopEffectRegistry(0, instance->channel);
        break;
    case 2:
        instance = g_effeTerrainInstances[index];
        if (!instance)
            return;
        EFFE_StopEffectRegistry(0, instance->channel);
        break;
    case 3:
        instance = g_effeTextureInstances[index];
        if (!instance)
            return;
        EFFE_StopEffectRegistry(0, instance->channel);
        break;
    }
    if (!instance)
        return;
    if (instance->shared) {
        switch (instance->kind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            instance->shared->activeChannels &= ~(1 << instance->channel);
            if (!instance->shared->activeChannels)
                EFFE_StopEffectRegistry(1, instance->shared->channel);
            break;
        }
    }
    instance->flags &= ~2U;
}

int32_t EFFE_GetInstanceActive(int32_t mode, int32_t index) {
    const EffeInstance *instance = nullptr;
    switch (mode) {
    case 0:
        instance = g_effeParticleInstances[index];
        break;
    case 1:
        instance = g_effeModelInstances[index];
        break;
    case 2:
        instance = g_effeTerrainInstances[index];
        break;
    case 3:
        instance = g_effeTextureInstances[index];
        break;
    }
    if (!instance)
        return -1;
    if (instance->flags & 2U)
        return 1;
    return 0;
}

void EFFE_SetInstancePositionRange(int32_t mode, int32_t index, const Vector3 *position, const Vector3 *range) {
    EffeInstance *instance = nullptr;
    switch (mode) {
    case 0:
        instance = g_effeParticleInstances[index];
        break;
    case 1:
        instance = g_effeModelInstances[index];
        break;
    case 2:
        instance = g_effeTerrainInstances[index];
        break;
    case 3:
        instance = g_effeTextureInstances[index];
        break;
    }
    if (instance) {
        instance->position = *position;
        instance->range = *range;
        SetParticleChannelPositionRange(
            instance->channel, instance->position.x, instance->position.y, instance->position.z, instance->range.x, instance->range.y, instance->range.z);
    }
}

void EFFE_SetInstanceVelocityRange(int32_t mode, int32_t index, const Vector3 *velocity, const Vector3 *range) {
    EffeInstance *instance = nullptr;
    switch (mode) {
    case 0:
        instance = g_effeParticleInstances[index];
        break;
    case 1:
        instance = g_effeModelInstances[index];
        break;
    case 2:
        instance = g_effeTerrainInstances[index];
        break;
    case 3:
        instance = g_effeTextureInstances[index];
        break;
    }
    if (instance) {
        instance->velocity = *velocity;
        instance->velocityRange = *range;
        SetParticleChannelVelocityRange(instance->channel, instance->velocity.x, instance->velocity.y, instance->velocity.z, instance->velocityRange.x,
            instance->velocityRange.y, instance->velocityRange.z);
    }
}

void EFFE_SetInstanceSpawnProbability(int32_t mode, int32_t index, float probability) {
    EffeInstance *instance = nullptr;
    switch (mode) {
    case 0:
        instance = g_effeParticleInstances[index];
        break;
    case 1:
        instance = g_effeModelInstances[index];
        break;
    case 2:
        instance = g_effeTerrainInstances[index];
        break;
    case 3:
        instance = g_effeTextureInstances[index];
        break;
    default:
        break;
    }
    if (instance) {
        instance->probability = probability;
        SetParticleChannelSpawnProbability(instance->channel, probability);
    }
}

void EFFE_SetInstanceSize(int32_t mode, int32_t index, float size) {
    EffeInstance *instance = nullptr;
    switch (mode) {
    case 0:
        instance = g_effeParticleInstances[index];
        break;
    case 1:
        instance = g_effeModelInstances[index];
        break;
    case 2:
        instance = g_effeTerrainInstances[index];
        break;
    case 3:
        instance = g_effeTextureInstances[index];
        break;
    }
    if (instance) {
        instance->width = size;
        instance->height = size;
        SetParticleChannelSize(instance->channel, instance->width, size);
    }
}

void EFFE_SetInstanceDimensions(int32_t mode, int32_t index, float width, float height) {
    EffeInstance *instance = nullptr;
    switch (mode) {
    case 0:
        instance = g_effeParticleInstances[index];
        break;
    case 1:
        instance = g_effeModelInstances[index];
        break;
    case 2:
        instance = g_effeTerrainInstances[index];
        break;
    case 3:
        instance = g_effeTextureInstances[index];
        break;
    }
    if (instance) {
        instance->width = width;
        instance->height = height;
        SetParticleChannelSize(instance->channel, instance->width, height);
    }
}

void EFFE_SetInstanceColour(int32_t mode, int32_t index, uint32_t alpha, uint32_t red, uint32_t green, uint32_t blue) {
    const uint32_t colour = ((alpha << 24) & 0xff000000U) | ((red << 16) & 0xff0000U) | ((green << 8) & 0xff00U) | (blue & 255U);
    EffeInstance *instance;
    int32_t particle;
    switch (mode) {
    case 0:
        instance = g_effeParticleInstances[index];
        if (instance) {
#if SHENMUE_IS_S1
            ((ParticleChannel *)(((SHEN_BYTE *)(g_particleChannels)) + ((int16_t)(((uint32_t)(instance->channel)) * sizeof(ParticleChannel)))))->colour = colour;
#else
            g_particleChannels[instance->channel].colour = colour;
#endif
            for (particle = 0; particle < instance->count; ++particle)
#if SHENMUE_IS_S1
                ((Particle *)(instance->data))[particle].colour = ((ParticleChannel *)(((SHEN_BYTE *)(g_particleChannels)) + ((int16_t)(((uint32_t)(instance->channel)) * sizeof(ParticleChannel)))))->colour;
#else
                ((Particle *)(instance->data))[particle].colour = g_particleChannels[instance->channel].colour;
#endif
        }
        break;
    case 1:
        instance = g_effeModelInstances[index];
        if (instance) {
#if SHENMUE_IS_S1
            ((ParticleChannel *)(((SHEN_BYTE *)(g_particleChannels)) + ((int16_t)(((uint32_t)(instance->channel)) * sizeof(ParticleChannel)))))->colour = colour;
#else
            g_particleChannels[instance->channel].colour = colour;
#endif
            for (particle = 0; particle < instance->count; ++particle)
#if SHENMUE_IS_S1
                ((Particle *)(instance->data))[particle].colour = ((ParticleChannel *)(((SHEN_BYTE *)(g_particleChannels)) + ((int16_t)(((uint32_t)(instance->channel)) * sizeof(ParticleChannel)))))->colour;
#else
                ((Particle *)(instance->data))[particle].colour = g_particleChannels[instance->channel].colour;
#endif
        }
        break;
    case 2:
        break;
    case 3:
        break;
    }
}

void EFFE_SetInstanceParticleScale(int32_t mode, int32_t index, float scale) {
    EffeInstance *instance = nullptr;
    switch (mode) {
    case 0:
        instance = g_effeParticleInstances[index];
        switch (instance->kind) {
        case 0:
            g_effeParticleKind0.particleScale = scale;
            break;
        case 1:
            break;
        case 2:
            g_effeParticleKind2.particleScale = scale;
            break;
        case 3:
            g_effeRadialParticleKinds[0].particle.particleScale = scale;
            break;
        case 4:
            g_effeRadialParticleKinds[1].particle.particleScale = scale;
            break;
        }
        break;
    case 1:
        instance = g_effeModelInstances[index];
        break;
    case 2:
        instance = g_effeTerrainInstances[index];
        break;
    case 3:
        instance = g_effeTextureInstances[index];
        break;
    }
    if (instance)
        instance->particleScale = scale;
}

void EFFE_TranslateInstanceParticles(int32_t mode, int32_t index, const Vector3 *translation) {
    int32_t particle;
    EffeInstance *instance = nullptr;
    switch (mode) {
    case 0:
        instance = g_effeParticleInstances[index];
        break;
    case 1:
        instance = g_effeModelInstances[index];
        break;
    case 2:
        instance = g_effeTerrainInstances[index];
        break;
    case 3:
        instance = g_effeTextureInstances[index];
        break;
    }
    if (instance) {
        for (particle = 0; particle < instance->count; ++particle) {
            ((Particle *)(instance->data))[particle].position.x += translation->x;
            ((Particle *)(instance->data))[particle].position.y += translation->y;
            ((Particle *)(instance->data))[particle].position.z += translation->z;
        }
    }
}

void EFFE_SetInstanceRadialParameters(int32_t index, float radius, float damping) {
    EffeRadialParticleParameters *parameters;
    const EffeInstance *const instance = g_effeParticleInstances[index];
    if (!instance || (instance->kind != 3 && instance->kind != 4))
        return;
    parameters = &(g_effeRadialParticleKinds[instance->kind - 3]);
    parameters->radius = radius;
    parameters->damping = damping;
}

void EFFE_SetInstanceFadeParameters(int32_t index, float duration, float multiplier) {
    int32_t steps;
    const EffeInstance *const instance = g_effeParticleInstances[index];
    if (!instance)
        return;
    steps = ((int32_t)(SHEN_FMA(13.888888f, duration - 1.0f, 3.0f)));
    switch (instance->kind) {
    case 3:
        if (steps >= 0)
            g_effeRadialParticleKinds[0].fadeSteps = steps;
        else
            g_effeRadialParticleKinds[0].fadeSteps = 0;
        g_effeRadialParticleKinds[0].multiplier = multiplier;
        break;
    case 4:
        if (steps >= 0)
            g_effeRadialParticleKinds[1].fadeSteps = steps;
        else
            g_effeRadialParticleKinds[1].fadeSteps = 0;
        g_effeRadialParticleKinds[1].multiplier = multiplier;
        break;
    }
}

void EFFE_SetInstanceDecayStep(int32_t index, int32_t intensity) {
    float value;
    float step;
    EffeInstance *const instance = g_effeParticleInstances[index];
    value = ((float)(intensity));
    if (!instance)
        return;
    if (instance->shared) {
        float table[64];
        SetFftEffectFalloff(
#if SHENMUE_IS_S1
            g_effeFftData[instance->shared->channel],
#else
            instance->shared->channel,
#endif
            ScaleFftFalloff((instance->decayScale - 0.7f) * 100.0f, BuildFftFalloff((value * 10.0f) / 255.0f - 2.0f, table)));
    }
    step = SHEN_FMA(0.02f, value / 255.0f, -0.004f);
    switch (instance->kind) {
    case 0:
        g_effeParticleKind0.decayStep = step;
        break;
    case 1:
        break;
    case 2:
        g_effeParticleKind2.decayStep = step;
        break;
    case 3:
        g_effeRadialParticleKinds[0].particle.decayStep = step;
        break;
    case 4:
        g_effeRadialParticleKinds[1].particle.decayStep = step;
        break;
    default:
        return;
    }
    instance->decayStep = step;
}

void EFFE_SetInstanceDecayScale(int32_t index, int32_t intensity) {
    float value;
    float scale;
    EffeInstance *const instance = g_effeParticleInstances[index];
    value = ((float)(intensity));
    if (!instance)
        return;
    if (instance->shared) {
        float table[64];
        SetFftEffectFalloff(
#if SHENMUE_IS_S1
            g_effeFftData[instance->shared->channel],
#else
            instance->shared->channel,
#endif
            ScaleFftFalloff((value * 100.0f) / 255.0f, BuildFftFalloff(((instance->decayStep + 0.004f) * 10.0f) / 0.02f - 2.0f, table)));
    }
    scale = SHEN_FMA(1.0f, value / 255.0f, 0.7f);
    switch (instance->kind) {
    case 0:
        g_effeParticleKind0.decayScale = scale;
        break;
    case 1:
        break;
    case 2:
        g_effeParticleKind2.decayScale = scale;
        break;
    case 3:
        g_effeRadialParticleKinds[0].particle.decayScale = scale;
        break;
    case 4:
        g_effeRadialParticleKinds[1].particle.decayScale = scale;
        break;
    default:
        return;
    }
    instance->decayScale = scale;
}

void EFFE_SetInstanceFftPhaseScale(int32_t index, float scale) {
    const EffeInstance *instance = g_effeParticleInstances[index];
    SetFftEffectPhaseScale(
#if SHENMUE_IS_S1
        g_effeFftData[instance->shared->channel],
#else
        instance->shared->channel,
#endif
        scale);
}

void EFFE_SetInstanceFftFalloff(int32_t index, float exponent, float scale) {
    float table[64];
    const EffeInstance *const instance = g_effeParticleInstances[index];

    SetFftEffectFalloff(
#if SHENMUE_IS_S1
        g_effeFftData[instance->shared->channel],
#else
        instance->shared->channel,
#endif
        ScaleFftFalloff(scale, BuildFftFalloff(exponent, table)));
}

void EFFE_ReleaseEffectRegistry(int32_t mode, int32_t index) {
    EffeRegistryEntry *entry;
#if MATCHING
    volatile uint32_t emitterToken;
    volatile uint32_t fftToken;
    volatile uint32_t terrainToken;
    volatile uint32_t textureToken;
#endif
    switch (mode) {
    case 0:
        entry = &g_effeEmitterRegistry[index];
#if MATCHING
        emitterToken = (uint32_t)entry->token;
#endif
        SetParticleChannelActive(index, 0);
        entry->state = 0;
        entry->retained04 = -1;
        entry->fftIndex = -1;
        entry->callback = nullptr;
        entry->argument = nullptr;
        entry->token = kEffeEmptyRegistryToken;
        entry->retained1c = 0;
        break;
    case 1:
        entry = &g_effeFftRegistry[index];
#if MATCHING
        fftToken = (uint32_t)entry->token;
#endif
        SetFftEffectActive(
#if SHENMUE_IS_S1
            g_effeFftData[index],
#else
            index,
#endif
            0);
        entry->state = 0;
        entry->retained04 = -1;
        entry->fftIndex = -1;
        entry->callback = nullptr;
        entry->argument = nullptr;
        entry->token = kEffeEmptyRegistryToken;
        entry->retained1c = 0;
#if SHENMUE_IS_S1
        HLib_FreeTaskDataDefault(((TaskData *)(g_effeFftData[index])));
#endif
        break;
    case 3:
        entry = &g_effeTerrainTextureRegistry.terrain[index];
#if MATCHING
        terrainToken = (uint32_t)entry->token;
#endif
        entry->state = 0;
        entry->retained04 = -1;
        entry->fftIndex = -1;
        entry->callback = nullptr;
        entry->argument = nullptr;
        entry->token = kEffeEmptyRegistryToken;
        entry->retained1c = 0;
        break;
    case 4:
        entry = &g_effeTerrainTextureRegistry.texture[index];
#if MATCHING
        textureToken = (uint32_t)entry->token;
#endif
        entry->state = 0;
        entry->retained04 = -1;
        entry->fftIndex = -1;
        entry->callback = nullptr;
        entry->argument = nullptr;
        entry->token = kEffeEmptyRegistryToken;
        entry->retained1c = 0;
        break;
    }
}

void EFFE_StopEffectRegistry(int32_t mode, int32_t index) {
    switch (mode) {
    case 0:
        if (g_effeEmitterRegistry[index].state == 2) {
            g_effeEmitterRegistry[index].state = 1;
            SetParticleChannelActive(index, 0);
        }
        break;
    case 1:
        if (g_effeFftRegistry[index].state == 2) {
            g_effeFftRegistry[index].state = 1;
            SetFftEffectActive(
#if SHENMUE_IS_S1
                g_effeFftData[index],
#else
                index,
#endif
                0);
        }
        break;
    case 3:
        if (g_effeTerrainTextureRegistry.terrain[index].state == 2)
            g_effeTerrainTextureRegistry.terrain[index].state = 1;
        break;
    case 4:
        if (g_effeTerrainTextureRegistry.texture[index].state == 2)
            g_effeTerrainTextureRegistry.texture[index].state = 1;
        break;
    }
}

#endif
