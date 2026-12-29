#include "shenmue_dc.h"
#include "s1/task/effe_trwv_bow_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_trwv_query_dc.h"
#include "s1/task/effe_instances_dc.h"
#include "s1/input_dc.h"
#include "s1/file_loader_dc.h"

TrwvBowSprayEmitter g_trwvBowSprayEmitters[6] = TRWV_BOW_SPRAY_DEFAULTS;
Vector3 g_trwvBowSprayOrigin = SHEN_ZERO;
uint32_t g_trwvBowSprayColour = 0;
void *g_trwvBowSprayFile = nullptr;

static void UpdateBowSprayParticle(Particle *particle, ParticleChannel *particleChannel) {
    float fraction;
    float alpha;
    particle->position.x += particle->velocity.x;
    particle->position.y += particle->velocity.y;
    particle->position.z += particle->velocity.z;
    particle->velocity.y -= 0.005f;
    particle->scale -= 0.04f;
    if (particle->scale < 0.099999995f) {
        particle->flags &= 0x7fffffffU;
        particle->update = SpawnInactiveParticle;
    }
    fraction = ((float)((particle->colour >> 24U) & 0xffU)) / 255.0f;
    alpha = fraction - 0.01f;
    if (alpha < 0.049999998f) {
        particle->flags &= 0x7fffffffU;
        particle->update = SpawnInactiveParticle;
    }
    particle->colour = (particle->colour & 0x00ffffffU) | (((uint32_t)(((int32_t)(alpha * 255.0f)))) << 24U);
}

static void SpawnBowSprayParticle(Particle *particle, ParticleChannel *particleChannel) {
    particle->flags |= 0x80000000U;
    particle->update = UpdateBowSprayParticle;
    particle->colour = g_trwvBowSprayColour;
    particle->scale = 1.0f;
}

static void UpdateBowSprayEmitters(void *unused) {
    int32_t index;
    TransformedWaveform *const waveform = g_transformedWaveforms[0];
    if (waveform->flags & 1U) {
        int32_t index;
        uint32_t colour;
        const InputSlot *input = &(g_inputState.slots[1]);
        if (input->held & 0x8000U) {
            const uint8_t *const bytes = ((const uint8_t *)(&(*input)));
            colour = (((uint32_t)(bytes[0xe])) << 24U) | (((uint32_t)(bytes[0xf])) << 16U) | (((uint32_t)(bytes[0x10])) << 8U) | bytes[0x11];
            for (index = 0; index < 6; ++index)
                g_particleChannels[g_trwvBowSprayEmitters[index].runtimeSlot].colour = colour;
            g_trwvBowSprayColour = colour;
        } else {
            for (index = 0; index < 6; ++index)
                g_particleChannels[g_trwvBowSprayEmitters[index].runtimeSlot].colour = waveform->emitterColour;
            g_trwvBowSprayColour = waveform->emitterColour;
        }
    }
    for (index = 0; index < 6; ++index) {
        TrwvBowSprayEmitter *emitter = &(g_trwvBowSprayEmitters[index]);
        Vector3 point;
        point.x = (emitter->origin.x + g_trwvBowSprayOrigin.x) - 96.0f;
        point.y = (emitter->origin.y + g_trwvBowSprayOrigin.y) + -0.0f;
        point.z = (emitter->origin.z + g_trwvBowSprayOrigin.z) - 89.0f;
        emitter->origin.y = TRWV_QueryWaveHeight(waveform->terrainSlot, &point);
    }
    for (index = 0; index < 2; ++index) {
        TrwvBowSprayEmitter *emitter;
        if (g_trwvBowSprayEmitters[index].origin.y >= 0.0f)
            g_trwvBowSprayEmitters[index].sway += 0.05f;
        else if (g_trwvBowSprayEmitters[index].origin.y < 0.0f)
            g_trwvBowSprayEmitters[index].sway -= 0.05f;
        if (g_trwvBowSprayEmitters[index].sway > 1.3f)
            g_trwvBowSprayEmitters[index].sway = 1.3f;
        else if (g_trwvBowSprayEmitters[index].sway < -0.59999999f)
            g_trwvBowSprayEmitters[index].sway = -0.59999999f;
        emitter = &(g_trwvBowSprayEmitters[index]);
        SetParticleChannelSize(emitter->runtimeSlot, emitter->width + emitter->sway, emitter->height);
    }
    index = 0;
    do {
        const TrwvBowSprayEmitter *emitter = &(g_trwvBowSprayEmitters[index]);
        SetParticleChannelPositionRange(emitter->runtimeSlot, (emitter->origin.x + g_trwvBowSprayOrigin.x) - 96.0f,
            (emitter->origin.y + g_trwvBowSprayOrigin.y) + -0.0f, (emitter->origin.z + g_trwvBowSprayOrigin.z) - 89.0f, emitter->range.x, emitter->range.y,
            emitter->range.z);
        EFFE_SetEmitterTransform(emitter->runtimeSlot, &waveform->position, &waveform->localOffset, waveform->yaw);
    } while (++index < 6);
}

int32_t TRWV_LoadBowSprayEmitters(int32_t index, const Vector3 *origin, const char *directory, const char *filename) {
    int32_t emitterIndex;
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    g_trwvBowSprayOrigin = *origin;
    waveform->emitterColour = 0x3ec6f8f6U;
    g_trwvBowSprayColour = waveform->emitterColour;
    g_trwvBowSprayFile = ReadFile(directory, filename, SHEN_NAME_VALUE(kTrwvAllocationToken));
    for (emitterIndex = 0; emitterIndex < 6; ++emitterIndex) {
        const EffePvrHeader *texture;
        g_trwvBowSprayEmitters[emitterIndex].sway = 0.59999998f;
        if (!emitterIndex)
            g_trwvBowSprayEmitters[emitterIndex].runtimeSlot = EFFE_AllocateEffectRegistry(0, -1, UpdateBowSprayEmitters, nullptr, kTrwvAllocationToken);
        else
            g_trwvBowSprayEmitters[emitterIndex].runtimeSlot = EFFE_AllocateEffectRegistry(0, -1, nullptr, nullptr, kTrwvAllocationToken);
        g_trwvBowSprayEmitters[emitterIndex].particles = ((Particle *)(HLib_AllocHeapMemBlock(((uint32_t)(g_trwvBowSprayEmitters[emitterIndex].particleCount)) << 6, SHEN_NAME_VALUE(kTrwvAllocationToken))));
#if defined(SHENMUE_S1_SHC)
        InitializeParticleChannelWithSpawnMode(g_trwvBowSprayEmitters[emitterIndex].runtimeSlot, g_trwvBowSprayEmitters[emitterIndex].particleCount, 0,
            g_trwvBowSprayEmitters[emitterIndex].particles, 0);
#else
        InitializeParticleChannelParticles(g_trwvBowSprayEmitters[emitterIndex].runtimeSlot, g_trwvBowSprayEmitters[emitterIndex].particleCount, 0, g_trwvBowSprayEmitters[emitterIndex].particles);
#endif
        SetParticleChannelPositionRange(g_trwvBowSprayEmitters[emitterIndex].runtimeSlot, (g_trwvBowSprayEmitters[emitterIndex].origin.x + g_trwvBowSprayOrigin.x) - 96.0f,
            (g_trwvBowSprayEmitters[emitterIndex].origin.y + g_trwvBowSprayOrigin.y) + -0.0f, (g_trwvBowSprayEmitters[emitterIndex].origin.z + g_trwvBowSprayOrigin.z) - 89.0f, g_trwvBowSprayEmitters[emitterIndex].range.x, g_trwvBowSprayEmitters[emitterIndex].range.y,
            g_trwvBowSprayEmitters[emitterIndex].range.z);
        SetParticleChannelCallback(g_trwvBowSprayEmitters[emitterIndex].runtimeSlot, SpawnBowSprayParticle);
        SetParticleChannelVelocityRange(g_trwvBowSprayEmitters[emitterIndex].runtimeSlot, g_trwvBowSprayEmitters[emitterIndex].velocity.x, g_trwvBowSprayEmitters[emitterIndex].velocity.y, g_trwvBowSprayEmitters[emitterIndex].velocity.z, g_trwvBowSprayEmitters[emitterIndex].velocityRange.x,
            g_trwvBowSprayEmitters[emitterIndex].velocityRange.y, g_trwvBowSprayEmitters[emitterIndex].velocityRange.z);
        SetParticleChannelSpawnProbability(g_trwvBowSprayEmitters[emitterIndex].runtimeSlot, g_trwvBowSprayEmitters[emitterIndex].probability);
        SetParticleChannelSize(g_trwvBowSprayEmitters[emitterIndex].runtimeSlot, g_trwvBowSprayEmitters[emitterIndex].width, g_trwvBowSprayEmitters[emitterIndex].height);
        texture = (EffePvrHeader *)((SHEN_BYTE *)g_trwvBowSprayFile + 0xc);
        SetParticleChannelTexture(g_trwvBowSprayEmitters[emitterIndex].runtimeSlot, texture->width, texture->height,
            texture->format, ((uint32_t *)(((SHEN_BYTE *)(g_trwvBowSprayFile)) + 0x1c)));
        SetParticleChannelBlendMode(g_trwvBowSprayEmitters[emitterIndex].runtimeSlot, 1);
        SetParticleChannelDepthMode(g_trwvBowSprayEmitters[emitterIndex].runtimeSlot, 1);
        SetParticleChannelActive(g_trwvBowSprayEmitters[emitterIndex].runtimeSlot, 1);
        g_particleChannels[g_trwvBowSprayEmitters[emitterIndex].runtimeSlot].colour = g_trwvBowSprayColour;
        EFFE_StartEffectRegistry(0, g_trwvBowSprayEmitters[emitterIndex].runtimeSlot);
    }
    HLib_FreeTaskDataDefault(((TaskData *)(g_trwvBowSprayFile)));
    return 0;
}

void TRWV_FreeBowSprayEmitters(int32_t unused) {
    int32_t index;
    EFFE_StopEffectRegistry(0, g_trwvBowSprayEmitters[0].runtimeSlot);
    for (index = 0; index < 6; ++index) {
        TrwvBowSprayEmitter *emitter = &(g_trwvBowSprayEmitters[index]);
        EFFE_ReleaseEffectRegistry(0, emitter->runtimeSlot);
        HLib_FreeTaskDataDefault(((TaskData *)(emitter->particles)));
        emitter->particles = nullptr;
    }
}

void TRWV_SetBowSprayColour(int32_t unused, uint32_t alpha, uint32_t red, uint32_t green, uint32_t blue) {
    int32_t index;
    TransformedWaveform *const waveform = g_transformedWaveforms[0];
    waveform->emitterColour = ((alpha & 0xffU) << 24U) | ((red & 0xffU) << 16U) | ((green & 0xffU) << 8U) | (blue & 0xffU);
    g_trwvBowSprayColour = waveform->emitterColour;
    for (index = 0; index < 6; ++index)
        g_particleChannels[g_trwvBowSprayEmitters[index].runtimeSlot].colour = waveform->emitterColour;
}

#endif
