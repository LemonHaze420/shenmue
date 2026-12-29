#include "shenmue_dc.h"

#define MATRIX_TRANSFORM(input, output) Matrix4x4_Transform(&(input), &(output))
#include "s1/task/effe_particle_test_dc.h"
#include "s1/task/effe_emitters_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/input_dc.h"
#include "s1/initialization_dc.h"
#include "s1/debug_print_dc.h"
#include "platform/dc/particle_simulation_dc.h"
#if SHENMUE_IS_S1
#include "s1/lighting_dc.h"
#endif
#include <mathf.h>

SakuraEffectState g_sakuraEffectState = SHEN_ZERO;
Task *g_sakuraUpdateTask = nullptr;
uint16_t *g_efptDefaultPixels = nullptr;
#if SHENMUE_IS_S1
uint32_t g_effeParticleColour = 0;
#endif

static void RetireEmitterParticle(Particle *particle) {
    particle->flags = 0;
    particle->update = SpawnInactiveParticle;
}

#if SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/particle_effects_dc.h"
#include "s1/task/effe_instances_dc.h"

ParticleTestLink *g_particleTestList = nullptr;
uint16_t *g_particleTestPixels = nullptr;
int32_t g_particleTestFftChannel = 0;

static void ParticleTestSpawn(Particle *particle, ParticleChannel *channel) {
    const ParticleTestParameters *parameters;
    particle->flags |= 0x80000000U;
    particle->update = EFFE_ParticleTestMove;
    parameters = ((const ParticleTestParameters *)(channel->u.user));
    particle->attribute = ((int32_t)(floatAsU32(((float)(particle->colour >> 24)) / 255.0f)));
    particle->phaseStep0 = ((int32_t)(floatAsU32(parameters->alphaStep)));
    particle->phaseStep1 = ((int32_t)(floatAsU32(parameters->minimumAlpha)));
    g_particleTestScaleStep = parameters->scaleStep;
    particle->scale = 1.0f;
}

void EFFE_SetParticleTestPosition(const Vector3 *position) {
    ((ParticleTestAttachment *)(g_particleTestList))->position = *position;
}

void EFFE_SetParticleTestRotation(int32_t x, int32_t y, int32_t z) {
    ((ParticleTestAttachment *)(g_particleTestList))->rotation.x = x;
    ((ParticleTestAttachment *)(g_particleTestList))->rotation.y = y;
    ((ParticleTestAttachment *)(g_particleTestList))->rotation.z = z;
}

void EFFE_ReleaseParticleTests() {
    ParticleTestLink *link;
    for (link = g_particleTestList; link;) {
        ParticleTestLink *const next = link->next;
        if (link->type == 2) {
            ParticleTestParameters *const parameters = ((ParticleTestParameters *)(link));
            EFFE_ReleaseEffectRegistry(0, parameters->channel);
            HLib_FreeTaskDataDefault(((TaskData *)(parameters->particles)));
        }
        if (link->type == 1 || link->type == 2)
            HLib_FreeTaskDataDefault(((TaskData *)(link)));
        link = next;
    }
    g_particleTestList = nullptr;
}

void EFFE_StartParticleTests() {
    ParticleTestLink *link;
    for (link = g_particleTestList; link;) {
        ParticleTestLink *const next = link->next;
        switch (link->type) {
        case 1:
            break;
        case 2:
            EFFE_StartEffectRegistry(0, ((ParticleTestParameters *)(link))->channel);
            break;
        }
        link = next;
    }
}

void EFFE_StopParticleTests() {
    ParticleTestLink *link;
    for (link = g_particleTestList; link;) {
        ParticleTestLink *const next = link->next;
        switch (link->type) {
        case 1:
            break;
        case 2:
            EFFE_StopEffectRegistry(0, ((ParticleTestParameters *)(link))->channel);
            break;
        }
        link = next;
    }
}

void EFFE_SetParticleTestColour(int32_t unused, int32_t alpha, int32_t red, int32_t green, int32_t blue) {
    uint32_t colour;
    uint16_t fftColour;
    ParticleTestLink *next;
    float falloff[64];
    ParticleTestLink *link;
    int32_t fftIndex;
    colour = ((alpha << 24) & 0xff000000U) | ((red << 16) & 0xff0000) | ((green << 8) & 0xff00) | (blue & 0xff);
    fftColour = ((red << 4) & 0xf00) | ((blue >> 4) & 0xf) | (green & 0xf0) | ~0xfff;
    for (link = g_particleTestList; link; link = next) {
        next = link->next;
        switch (link->type) {
        case 1:
            break;
        case 2:
            ((ParticleTestParameters *)(link))->colour = colour;
            g_particleChannels[((ParticleTestParameters *)(link))->channel].colour = ((ParticleTestParameters *)(link))->colour;
            g_particleTestPixels = ((uint16_t *)(HLib_AllocHeapMemBlock(0x200, SHEN_NAME_VALUE(kParticleTestAllocationToken))));
            fftIndex = EFFE_AllocateEffectRegistry(1, -1, nullptr, nullptr, kParticleTestAllocationToken);
            SetFftEffectColour(g_effeFftData[fftIndex], fftColour);
            SetFftEffectPixels(g_effeFftData[fftIndex], g_particleTestPixels);
            SetFftEffectActive(g_effeFftData[fftIndex], 1);
            SetParticleChannelTexture(((ParticleTestParameters *)(link))->channel, 16, 16, 0x102, ((uint32_t *)(g_particleTestPixels)));
            SetFftEffectFalloff(g_effeFftData[fftIndex], ScaleFftFalloff(((ParticleTestParameters *)(link))->falloffScale, BuildFftFalloff(((ParticleTestParameters *)(link))->falloffExponent, falloff)));
            SetFftEffectPhaseScale(g_effeFftData[fftIndex], ((ParticleTestParameters *)(link))->phaseScale);
            UpdateFftEffect(g_effeFftData[fftIndex]);
            UpdateParticleChannel(((ParticleTestParameters *)(link))->channel);
            g_particleChannels[((ParticleTestParameters *)(link))->channel].u.user = link;
            EFFE_ReleaseEffectRegistry(1, fftIndex);
            HLib_FreeTaskDataDefault(((TaskData *)(g_particleTestPixels)));
            break;
        }
    }
}

void EFFE_SetParticleTestProbability(float probability) {
    ParticleTestLink *link;
    for (link = g_particleTestList; link;) {
        ParticleTestLink *const next = link->next;
        switch (link->type) {
        case 1:
            break;
        case 2:
            ((ParticleTestParameters *)(link))->probability = probability;
            break;
        }
        link = next;
    }
}

void EFFE_SetParticleTestDimensions(float width, float height) {
    ParticleTestLink *link;
    for (link = g_particleTestList; link;) {
        ParticleTestLink *const next = link->next;
        switch (link->type) {
        case 1:
            break;
        case 2:
            ((ParticleTestParameters *)(link))->width = width;
            ((ParticleTestParameters *)(link))->height = height;
            break;
        }
        link = next;
    }
}

void EFFE_SetParticleTestFade(float scaleStep, float alphaStep) {
    ParticleTestLink *link;
    for (link = g_particleTestList; link;) {
        ParticleTestLink *const next = link->next;
        switch (link->type) {
        case 1:
            break;
        case 2:
            ((ParticleTestParameters *)(link))->scaleStep = scaleStep;
            ((ParticleTestParameters *)(link))->alphaStep = alphaStep;
            break;
        }
        link = next;
    }
}

void EFFE_SetParticleTestSpread(float position, float velocity) {
    ParticleTestLink *link;
    for (link = g_particleTestList; link;) {
        ParticleTestLink *const next = link->next;
        switch (link->type) {
        case 1:
            break;
        case 2:
            ((ParticleTestParameters *)(link))->positionSpread = position;
            ((ParticleTestParameters *)(link))->velocitySpread = velocity;
            break;
        }
        link = next;
    }
}

void EFFE_SetParticleTestSourcePosition(int32_t unused, int32_t index, const Vector3 *position) {
    ParticleTestLink *link;
    int32_t current = 0;
    for (link = g_particleTestList; link;) {
        ParticleTestLink *const next = link->next;
        switch (link->type) {
        case 1:
            break;
        case 2:
            if (current++ == index)
                ((ParticleTestParameters *)(link))->position = *position;
            break;
        }
        link = next;
    }
}

void EFFE_SetParticleTestVelocity(int32_t unused, int32_t index, const Vector3 *velocity) {
    ParticleTestLink *link;
    int32_t current = 0;
    for (link = g_particleTestList; link;) {
        ParticleTestLink *const next = link->next;
        switch (link->type) {
        case 1:
            break;
        case 2:
            if (current++ == index)
                ((ParticleTestParameters *)(link))->velocity = *velocity;
            break;
        }
        link = next;
    }
}

void EFFE_InitializeParticleTestAttachment(ParticleTestAttachment *attachment) {
    (attachment->position).x = 0.0;
    (attachment->position).y = -100.0;
    (attachment->position).z = 0.0;
    (attachment->rotation).x = 0;
    (attachment->rotation).y = 0;
    (attachment->rotation).z = 0;
    (attachment->link).type = 1;
}

int32_t EFFE_InitializeParticleTestParameters(ParticleTestParameters *parameters, int32_t kind, int32_t index) {
    float fVar1;
    (parameters->position).x = 0.0;
    (parameters->position).y = 2.0;
    (parameters->position).z = -45.0;
    parameters->positionSpread = 0.0009999999310821295;
    (parameters->velocity).x = 0.0;
    (parameters->velocity).y = 0.0;
    (parameters->velocity).z = 0.0;
    parameters->velocitySpread = 0.009999999776482582;
    parameters->width = 1.119999885559082;
    parameters->height = 1.119999885559082;
    parameters->colour = 0x7fffffff;
    parameters->probability = 0.004999999888241291;
    parameters->falloffScale = 2.309999942779541;
    parameters->falloffExponent = 4.909999847412109;
    parameters->phaseScale = 0.4699999988079071;
    parameters->alphaStep = -0.0009999999310821295;
    parameters->minimumAlpha = 0.009999999776482582;
    parameters->scaleStep = 0.03999999910593033;
    parameters->count = 600;
    switch (kind) {
    case 1:
        if (index != 0)
            return 1;
        break;
    case 2:
        if (index == 0) {
            (parameters->position).x = 22.65999984741211;
            (parameters->position).y = -0.22999998927116394;
            (parameters->position).z = -16.26999855041504;
            fVar1 = 0.07999999821186066;
        } else if (index == 1) {
            (parameters->position).x = -22.65999984741211;
            (parameters->position).y = -0.22999998927116394;
            (parameters->position).z = -16.26999855041504;
            fVar1 = -0.07999999821186066;
        } else {
            return 1;
        }
        (parameters->velocity).x = fVar1;
        break;
    }
    (parameters->link).type = 2;
    return 0;
}

static void UpdateParticleTest(void *argument) {
    Vector3 transformed;
    const ParticleTestAttachment *attachment = ((const ParticleTestAttachment *)(g_particleTestList));
    const ParticleTestParameters *parameters = ((const ParticleTestParameters *)(argument));
    PushUnitMatrix();
    MATRIX_CALL(preTranslate)(attachment->position.x, attachment->position.y, attachment->position.z);
    MATRIX_CALL(RotateAroundZ_Wrapper)(((uint16_t)(attachment->rotation.z)));
    MATRIX_CALL(RotateAroundY_Wrapper)(((uint16_t)(attachment->rotation.y)));
    MATRIX_CALL(RotateAroundX_Wrapper)(((uint16_t)(attachment->rotation.x)));

    MATRIX_TRANSFORM_POINT(parameters->position, transformed);
    SetParticleChannelPositionRange(
        parameters->channel, transformed.x, transformed.y, transformed.z, parameters->positionSpread, parameters->positionSpread, parameters->positionSpread);
    MATRIX_TRANSFORM(parameters->velocity, transformed);
    SetParticleChannelVelocityRange(
        parameters->channel, transformed.x, transformed.y, transformed.z, parameters->velocitySpread, parameters->velocitySpread, parameters->velocitySpread);
    SetParticleChannelSpawnProbability(parameters->channel, parameters->probability);
    SetParticleChannelSize(parameters->channel, parameters->width, parameters->height);
    SetParticleChannelActive(parameters->channel, 1);
    MATRIX_CALL(Pop)(1);
}

int32_t EFFE_InitializeParticleTest(int32_t count, int32_t kind) {
    int32_t index;
    float falloff[64];
    ParticleTestAttachment *attachment;
    ParticleTestParameters *parameters;
    g_particleTestPixels = ((uint16_t *)(HLib_AllocHeapMemBlock(0x200, SHEN_NAME_VALUE(kParticleTestAllocationToken))));
    g_particleTestFftChannel = EFFE_AllocateEffectRegistry(1, -1, nullptr, nullptr, kParticleTestAllocationToken);
    SetFftEffectColour(g_effeFftData[g_particleTestFftChannel], -1);
    SetFftEffectPixels(g_effeFftData[g_particleTestFftChannel], g_particleTestPixels);
    SetFftEffectActive(g_effeFftData[g_particleTestFftChannel], 1);
    attachment = ((ParticleTestAttachment *)(HLib_AllocHeapMemBlock(sizeof(ParticleTestAttachment), SHEN_NAME_VALUE(kParticleTestAllocationToken))));
    g_particleTestList = &attachment->link;
    EFFE_InitializeParticleTestAttachment(attachment);
    attachment->link.next = nullptr;
    for (index = 0;; ++index) {
        parameters = ((ParticleTestParameters *)(HLib_AllocHeapMemBlock(sizeof(ParticleTestParameters), SHEN_NAME_VALUE(kParticleTestAllocationToken))));
        if (EFFE_InitializeParticleTestParameters(parameters, kind, index)) {
            HLib_FreeTaskDataDefault(((TaskData *)(parameters)));
            break;
        }
        parameters->count = count;
        parameters->particles = HLib_AllocHeapMemBlock(parameters->count * sizeof(Particle), SHEN_NAME_VALUE(kParticleTestAllocationToken));
        parameters->channel = EFFE_AllocateEffectRegistry(0, -1, UpdateParticleTest, parameters, kParticleTestAllocationToken);
#if defined(SHENMUE_S1_SHC)
        InitializeParticleChannelWithSpawnMode(parameters->channel, parameters->count, 0, parameters->particles, 0);
#else
        InitializeParticleChannelParticles(parameters->channel, parameters->count, 0, parameters->particles);
#endif
        SetParticleChannelCallback(parameters->channel, ParticleTestSpawn);
        SetParticleChannelSpawnProbability(parameters->channel, parameters->probability);
        SetParticleChannelSize(parameters->channel, parameters->width, parameters->height);
        SetParticleChannelTexture(parameters->channel, 16, 16, 0x102, ((uint32_t *)(g_particleTestPixels)));
        SetFftEffectFalloff(g_effeFftData[g_particleTestFftChannel], ScaleFftFalloff(parameters->falloffScale, BuildFftFalloff(parameters->falloffExponent, falloff)));
        SetFftEffectPhaseScale(g_effeFftData[g_particleTestFftChannel], parameters->phaseScale);
        UpdateFftEffect(g_effeFftData[g_particleTestFftChannel]);
        UpdateParticleChannel(parameters->channel);
        g_particleChannels[parameters->channel].u.user = parameters;
        SetParticleChannelBlendMode(parameters->channel, 1);
        SetParticleChannelDepthMode(parameters->channel, 1);
        SetParticleChannelActive(parameters->channel, 0);
        g_particleChannels[parameters->channel].colour = parameters->colour;
        parameters->link.next = attachment->link.next;
        attachment->link.next = &parameters->link;
    }
    EFFE_ReleaseEffectRegistry(1, g_particleTestFftChannel);
    HLib_FreeTaskDataDefault(((TaskData *)(g_particleTestPixels)));
    return 0;
}


#endif


void EFFE_SetEfptFloor(int32_t index, float floor) {
    Particle *particles;
    int32_t particle;
    EffeInstance *instance = &(*g_effeModelInstances[index]);
    instance->floor = floor;
    particles = ((Particle *)(instance->data));
    for (particle = 0; particle < instance->count; ++particle)
        particles[particle].attribute = ((uintptr_t)(&instance->floor));
}

#define ADVANCE_EFPT_FALL(p) \
    do { \
        const float floor = *(const float *)(p)->attribute; \
        if (floor > (p)->position.y) { \
            (p)->flags = 0; \
            (p)->update = SpawnInactiveParticle; \
        } else { \
            (p)->position.y += (p)->velocity.y; \
            (p)->position.x += (p)->velocity.x; \
            (p)->position.z += (p)->velocity.z; \
            (p)->velocity.y = -0.005f + (p)->velocity.y; \
        } \
    } while (0)

static void EfptFall(Particle *particle, ParticleChannel *unused0) {
    ADVANCE_EFPT_FALL(particle);
}

static void EfptFallFade(Particle *particle, ParticleChannel *unused0) {
    ADVANCE_EFPT_FALL(particle);
    if (particle->scale > 0.00099999994f) {
        if (0.099999995f < particle->scale)
            particle->scale -= 0.01f;
        else
            particle->scale -= 0.00099999994f;
    }
}

static void EfptFallShrink(Particle *particle, ParticleChannel *unused0) {
    ADVANCE_EFPT_FALL(particle);
    if (0.19999999f < particle->scale)
        particle->scale -= 0.005f;
}

#undef ADVANCE_EFPT_FALL

static void EfptSpawnFall(Particle *particle, ParticleChannel *unused0) {
    particle->flags = 0x80000000U;
    particle->update = EfptFall;
}

static void EfptSpawnFade(Particle *particle, ParticleChannel *unused0) {
    particle->flags = 0x80000000U;
    particle->update = EfptFallFade;
}

static void EfptSpawnRing(Particle *particle, ParticleChannel *unused0) {
    uint32_t angle;
    particle->flags = 0x80000000U;
    particle->update = EfptFallFade;
    angle = RandomInt() * 2U;
    particle->position.x += CosFixed(angle) * particle->velocity.x;
    particle->position.z += SinFixed(angle) * particle->velocity.x;
    particle->velocity.x = CosFixed(angle) * particle->velocity.z;
    particle->velocity.z = SinFixed(angle) * particle->velocity.z;
    particle->phaseStep1 = 0;
}

static void EfptSpawnShrink(Particle *particle, ParticleChannel *unused0) {
    particle->flags = 0x80000000U;
    particle->update = EfptFallShrink;
}

static void EfptTune(void *argument) {
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    InputSlot *first;
    InputSlot *second;
    float scale;
    float bias;
    uint32_t red, green, blue, alpha;
    int32_t index;
    EffeInstance *instance = ((EffeInstance *)(argument));
    if (!(instance->flags & 1U))
        return;
    bias = -0.099999995f;
    scale = 0.19999999f;
    first = &(g_inputState.slots[1]);
    instance->velocity.x = SHEN_FMA(scale, first->triggers[0] / 255.0f, bias);
    instance->velocity.y = SHEN_FMA(scale, first->triggers[1] / 255.0f, bias);
    instance->velocity.z = SHEN_FMA(scale, first->leftStickX / 255.0f, bias);
    second = &(g_inputState.slots[2]);
    instance->velocityRange.x = SHEN_FMA(scale, second->leftStickY / 255.0f, bias);
    instance->velocityRange.y = SHEN_FMA(scale, second->rightStickX / 255.0f, bias);
    instance->velocityRange.z = SHEN_FMA(scale, second->rightStickY / 255.0f, bias);
    SetParticleChannelVelocityRange(instance->channel, instance->velocity.x, instance->velocity.y, instance->velocity.z, instance->velocityRange.x,
        instance->velocityRange.y, instance->velocityRange.z);
    if (first->held & 0x800U) {
        instance->probability = (g_inputState.slots[1].leftStickY / 255.0f) * 0.099999995f;
        SetParticleChannelSpawnProbability(instance->channel, instance->probability);
    }
    first = &(g_inputState.slots[1]);
    instance->width = (first->rightStickX / 255.0f) * 0.099999995f;
    instance->height = instance->width;
    SetParticleChannelSize(instance->channel, instance->width, instance->height);
    red = g_inputState.slots[2].triggers[0];
    green = g_inputState.slots[2].triggers[1];
    blue = g_inputState.slots[2].leftStickX;
    alpha = first->rightStickY;
    g_particleChannels[instance->channel].colour = (((uint32_t)alpha << 24) & 0xff000000U)
        | (((uint32_t)red << 16) & 0xff0000U) | (((uint32_t)green << 8) & 0xff00U) | blue;
    for (index = 0; index < instance->count; ++index)
        ((Particle *)instance->data)[index].colour = g_particleChannels[instance->channel].colour;
#else
    InputSlot *first;
    InputSlot *second;
    float scale;
    float bias;
    ParticleChannel *channel;
    Particle *particles;
    int32_t index;
    EffeInstance *instance = ((EffeInstance *)(argument));
    if (!(instance->flags & 1U))
        return;
    first = &(g_inputState.slots[1]);
    second = &(g_inputState.slots[2]);
    scale = 0.19999999f;
    bias = -0.099999995f;
    instance->velocity.x = SHEN_FMA(scale, first->triggers[0] / 255.0f, bias);
    instance->velocity.y = SHEN_FMA(scale, first->triggers[1] / 255.0f, bias);
    instance->velocity.z = SHEN_FMA(scale, first->leftStickX / 255.0f, bias);
    instance->velocityRange.x = SHEN_FMA(scale, second->leftStickY / 255.0f, bias);
    instance->velocityRange.y = SHEN_FMA(scale, second->rightStickX / 255.0f, bias);
    instance->velocityRange.z = SHEN_FMA(scale, second->rightStickY / 255.0f, bias);
    SetParticleChannelVelocityRange(instance->channel, instance->velocity.x, instance->velocity.y, instance->velocity.z, instance->velocityRange.x,
        instance->velocityRange.y, instance->velocityRange.z);
    if (first->held & 0x800U) {
        instance->probability = (first->leftStickY / 255.0f) * 0.099999995f;
        SetParticleChannelSpawnProbability(instance->channel, instance->probability);
    }
    instance->width = (first->rightStickX / 255.0f) * 0.099999995f;
    instance->height = instance->width;
    SetParticleChannelSize(instance->channel, instance->width, instance->height);
    channel = &(g_particleChannels[instance->channel]);
    channel->colour =
        (((uint32_t)(first->rightStickY)) << 24) | (((uint32_t)(second->triggers[0])) << 16) | (((uint32_t)(second->triggers[1])) << 8) | second->leftStickX;
    particles = ((Particle *)(instance->data));
    for (index = 0; index < instance->count; ++index)
        particles[index].colour = channel->colour;
#endif
}

int32_t EFFE_CreateEfptInstance(
    register const Vector3 *position, const Vector3 *range, int32_t count, float probability, uint32_t flags, float floor, const char *root, const char *filename) {
    Vector3 velocity;
    Vector3 velocityRange;
    int32_t token;
    EffeInstance *instance;
    int32_t index;
    int32_t particle;
    register SHEN_BYTE *file;
    velocity = kEfptInitialVelocity;
    velocityRange = kEfptInitialVelocityRange;
    index = 0;
    while (g_effeModelInstances[index] && index < 16)
        ++index;
    if (index >= 16)
        return -1;
    EFFE_EnqueueUpdateTask();
    token = SHEN_NAME_VALUE(kEffeParticleAllocationToken);
    g_effeModelInstances[index] = instance = ((EffeInstance *)(HLib_AllocHeapMemBlock(sizeof(EffeInstance), token)));
    instance->channel = EFFE_AllocateEffectRegistry(0, -1, EfptTune, instance, kEffeParticleAllocationToken);
    instance->count = count;
    instance->data = HLib_AllocHeapMemBlock(((uint32_t)(count)) * sizeof(Particle), token);
    instance->position = *position;
    instance->range = *range;
    instance->velocity = velocity;
    instance->velocityRange = velocityRange;
    instance->width = 0.02f;
    instance->height = 0.02f;
    instance->probability = probability;
    instance->shared = nullptr;
    instance->flags = flags;
    instance->decayStep = 0.0f;
    instance->decayScale = 1.0f;
    instance->particleScale = 1.0f;
    instance->kind = 0;
    instance->floor = floor;
    InitializeParticleChannelParticles(instance->channel, instance->count, 0, instance->data);
    switch ((instance->flags >> 8) & 15U) {
    case 0:
        SetParticleChannelCallback(instance->channel, EfptSpawnFall);
        break;
    case 1:
        SetParticleChannelCallback(instance->channel, EfptSpawnFade);
        break;
    case 2:
        SetParticleChannelCallback(instance->channel, EfptSpawnRing);
        break;
    case 3:
        SetParticleChannelCallback(instance->channel, EfptSpawnShrink);
        break;
    }
    SetParticleChannelPositionRange(instance->channel, instance->position.x, instance->position.y, instance->position.z, instance->range.x,
        instance->range.y, instance->range.z);
    SetParticleChannelVelocityRange(instance->channel, instance->velocity.x, instance->velocity.y, instance->velocity.z, instance->velocityRange.x,
        instance->velocityRange.y, instance->velocityRange.z);
    SetParticleChannelBlendMode(instance->channel, 1);
    SetParticleChannelSize(instance->channel, instance->width, instance->height);
    SetParticleChannelSpawnProbability(instance->channel, instance->probability);
    if (root && filename) {
        file = ((SHEN_BYTE *)(ReadFile(root, filename, token)));
        SetParticleChannelTexture(instance->channel, 32, 32, 0xd02, ((uint32_t *)(file + 0x1c)));
    } else {
        if (!g_efptDefaultPixels) {
            int32_t pixel;
            g_efptDefaultPixels = ((uint16_t *)(HLib_AllocHeapMemBlock(0x200, token)));
            for (pixel = 0; pixel < 256; ++pixel)
                g_efptDefaultPixels[pixel] = 0x7fff;
        }
        SetParticleChannelTexture(instance->channel, 16, 16, 0x902, ((uint32_t *)(g_efptDefaultPixels)));
    }
    EFFE_StopInstance(1, index);
    for (particle = 0; particle < instance->count; ++particle)
        ((Particle *)(instance->data))[particle].attribute = ((uintptr_t)(&instance->floor));
    return index;
}

void SakuraTuneScene() {
    int32_t index;
    const InputSlot *first = &(g_inputState.slots[1]);
    const InputSlot *third;
    g_effeTerrainInstances[0]->probability = (((float)(first->triggers[0])) * 1.0f) / 255.0f;
    g_effeTerrainInstances[1]->probability = (((float)(first->triggers[1])) * 1.0f) / 255.0f;
    g_effeTerrainInstances[2]->probability = (((float)(first->leftStickX)) * 1.0f) / 255.0f;
    g_effeTerrainInstances[3]->probability = (((float)(first->leftStickY)) * 1.0f) / 255.0f;
    g_effeTerrainInstances[4]->probability = (((float)(first->rightStickX)) * 1.0f) / 255.0f;
    g_effeTerrainInstances[5]->probability = (((float)(first->rightStickY)) * 1.0f) / 255.0f;
    third = &(g_inputState.slots[3]);
    g_effeTerrainInstances[6]->probability = (((float)(third->triggers[0])) * 1.0f) / 255.0f;
    g_effeTerrainInstances[7]->probability = (((float)(third->triggers[1])) * 1.0f) / 255.0f;
    g_sakuraEffectState.rotationScale = (third->leftStickX * 0.001f) / 255.0f;
    for (index = 0; index < 8; ++index) {
#if defined(SHENMUE_S1_SHC)
        EffeInstance *instance = g_effeTerrainInstances[index];
        SetParticleChannelSpawnProbability(instance->channel, (third->leftStickY * 0.005f) / 255.0f);
#else
        SetParticleChannelSpawnProbability(g_effeTerrainInstances[index]->channel, (third->leftStickY * 0.005f) / 255.0f);
#endif
    }
    third = &(g_inputState.slots[3]);
    g_sakuraEffectState.rotationBase = ((third->rightStickX - 128) * 0.00049999997f) / 255.0f;
    g_sakuraEffectState.strengthShift = ((int32_t)(((float)(10 * third->rightStickY)) / 255.0f));
    if (g_bDebugLog) {
        set_debug_text_position(1, 5);
        DrawText_Debug(
            "%d %d %d %d %d %d\n\r", g_inputState.slots[1].triggers[0], g_inputState.slots[1].triggers[1], g_inputState.slots[1].leftStickX,
            g_inputState.slots[1].leftStickY, g_inputState.slots[1].rightStickX, g_inputState.slots[1].rightStickY);
        DrawText_Debug(
            "%d %d %d %d %d %d\n\r", g_inputState.slots[3].triggers[0], g_inputState.slots[3].triggers[1], g_inputState.slots[3].leftStickX,
            g_inputState.slots[3].leftStickY, g_inputState.slots[3].rightStickX, g_inputState.slots[3].rightStickY);
    }
}

void SakuraTune(void *argument) {
#if SHENMUE_IS_S1
    Vector4 colour;
#endif
#if SHENMUE_IS_S1
    float intensity;
#endif
    EffeInstance *instance = ((EffeInstance *)(argument));
    if (instance->flags & 1U) {
        float scale;
        const InputSlot *first;
        const InputSlot *third = &(g_inputState.slots[3]);
        instance->width = (third->triggers[0] / 255.0f) * 2.0f;
        instance->height = (third->triggers[1] / 255.0f) * 2.0f;
        SetParticleChannelSize(instance->channel, instance->width, instance->height);
        scale = 0.04f;
        instance->velocity.x = ((third->leftStickX - 128) / 255.0f) * scale;
        instance->velocity.y = ((third->leftStickY - 128) / 255.0f) * scale;
        instance->velocity.z = ((third->rightStickX - 128) / 255.0f) * scale;
        first = &(g_inputState.slots[1]);
        instance->velocityRange.x = ((first->triggers[0] - 128) / 255.0f) * scale;
        instance->velocityRange.y = ((first->triggers[1] - 128) / 255.0f) * scale;
        instance->velocityRange.z = ((first->leftStickX - 128) / 255.0f) * scale;
        SetParticleChannelVelocityRange(instance->channel, instance->velocity.x, instance->velocity.y, instance->velocity.z, instance->velocityRange.x,
            instance->velocityRange.y, instance->velocityRange.z);
        scale = 1.0f;
        instance->particleScale = (third->rightStickY / 255.0f) * scale;
        instance->probability = (first->leftStickY / 255.0f) * 0.00099999994f;
        SetParticleChannelSpawnProbability(instance->channel, instance->probability);
    }
#if SHENMUE_IS_S1

    GetRenderLightColour(0, &colour);
    intensity = GetLightIntensity(0);
    colour.y *= intensity;
    colour.z *= intensity;
    colour.w *= intensity;
    g_effeParticleColour = (((uint32_t)(((int32_t)(colour.x * 255.0f)))) << 24) | (((uint32_t)(((int32_t)(colour.y * 255.0f)))) << 16) |
        (((uint32_t)(((int32_t)(colour.z * 255.0f)))) << 8) | ((uint32_t)(((int32_t)(colour.w * 255.0f))));
#endif
}

static void SakuraGrounded(Particle *particle, ParticleChannel *unused0) {
    particle->attribute = ((uint32_t)(particle->attribute)) + 1U;
    if (particle->attribute > 180)
        RetireEmitterParticle(particle);
}

static void SakuraFalling(Particle *particle, ParticleChannel *unused0) {
    particle->phase1 = ((uint32_t)(particle->phase1)) + particle->phaseStep0;
    particle->phase2 = ((uint32_t)(particle->phase2)) + particle->phaseStep1;
#if SHENMUE_IS_S1
    if (particle->position.y < 0.005f) {
#else
    if (0.001f > particle->position.y) {
#endif
        particle->velocity.x = 0.0f;
        particle->velocity.y = 0.0f;
        particle->velocity.z = 0.0f;
#if SHENMUE_IS_S1
        particle->attribute = 0;
        particle->position.y = 0.001f;
        particle->phase0 = 0x4000;
        particle->phase1 = 0;
#else
        particle->phase2 = 0x4000;
        particle->attribute = 0;
#endif
        particle->update = SakuraGrounded;
    } else {
        particle->position.x += particle->velocity.x;
        particle->position.y += particle->velocity.y;
        particle->position.z += particle->velocity.z;
        particle->velocity.x += g_sakuraEffectState.rotation;
    }
}

void SakuraSpawn(Particle *particle, ParticleChannel *unused0) {
    particle->flags = 0x80000000U;
    particle->update = SakuraFalling;
    particle->phase0 = RandomInt() * 2;
    particle->phase1 = RandomInt() * 2;
    particle->phase2 = RandomInt() * 2;
    particle->attribute = 512;
    particle->phaseStep0 = 512;
    particle->phaseStep1 = 512;
#if SHENMUE_IS_S1
    particle->colour = g_effeParticleColour;
#endif
}

int32_t EFFE_CreateSakuraInstance(const Vector3 *position, const Vector3 *range, int32_t count, float probability, uint32_t flags) {
    Vector3 velocity;
    Vector3 velocityRange;
    EffeInstance *instance;
    void *data;
    int32_t channel;
    int32_t index;
    velocity = kSakuraInitialVelocity;
    velocityRange = kSakuraInitialVelocityRange;
    index = 0;
    while (g_effeTerrainInstances[index] && index < 8)
        ++index;
    if (index >= 8)
        return -1;
    instance = g_effeTerrainInstances[index] = ((EffeInstance *)(HLib_AllocHeapMemBlock(sizeof(EffeInstance), SHEN_NAME_VALUE(kEffeParticleAllocationToken))));
    instance->count = count;
    data = HLib_AllocHeapMemBlock(((uint32_t)(count)) * sizeof(Particle), SHEN_NAME_VALUE(kSakuraParticleToken));
    instance->data = data;
    channel = EFFE_AllocateEffectRegistry(0, -1, SakuraTune, instance, kSakuraParticleToken);
    instance->channel = channel;
    instance->position = *position;
    instance->range = *range;
    instance->velocity = velocity;
    instance->velocityRange = velocityRange;
#if SHENMUE_IS_S1
    instance->width = 0.03f;
    instance->height = 0.04f;
#else
    instance->width = 0.099999995f;
    instance->height = 0.06f;
#endif
    instance->probability = probability;
    instance->shared = nullptr;
    instance->flags = flags;
    instance->decayStep = 0.0f;
    instance->decayScale = 0.0f;
    instance->particleScale = 1.0f;
    InitializeParticleChannelParticles(channel, count, 0, data);
    SetParticleChannelCallback(channel, SakuraSpawn);
    SetParticleChannelSize(channel, instance->width, instance->height);
    SetParticleChannelPositionRange(channel, instance->position.x, instance->position.y, instance->position.z, instance->range.x, instance->range.y,
        instance->range.z);
    SetParticleChannelVelocityRange(channel, instance->velocity.x, instance->velocity.y, instance->velocity.z, instance->velocityRange.x,
        instance->velocityRange.y, instance->velocityRange.z);
    SetParticleChannelSpawnProbability(channel, instance->probability);
    SetParticleChannelBlendMode(channel, 1);
#if SHENMUE_IS_S1
    SetParticleChannelTexture(channel, 32, 32, 0x100, g_sakuraEffectState.pixels);
#else
    SetParticleChannelTexture(channel, 64, 64, 0x100, g_sakuraEffectState.pixels);
#endif
    SetParticleChannelActive(channel, 1);
    EFFE_EnqueueUpdateTask();
#if SHENMUE_IS_S1
    g_particleChannels[channel].flags |= 0x08000000U;
#endif
    EFFE_StopInstance(2, channel);
    return index;
}

void EFFE_LoadSakuraResource() {
    int32_t index;
    SHEN_BYTE *file;
    g_sakuraEffectState.counter = 0;
    g_sakuraEffectState.sum = 0.0f;
    g_sakuraEffectState.rotation = 0.0f;
    g_sakuraEffectState.rotationBase = 0.0f;
#if SHENMUE_IS_S1
    g_sakuraEffectState.rotationResponse = ((1.0f - fast_expf_approx(-0.0016666665f)) * 0.0027239998f) / 0.1f;
#else
    g_sakuraEffectState.rotationResponse = ((1.0f - expf(-0.0016666665f)) * 0.0027239998f) / 0.1f;
#endif
    g_sakuraEffectState.strengthShift = 0;
    g_sakuraEffectState.controlScale = 1.0f;
    g_sakuraEffectState.rotationScale = 0.0001f;
    g_sakuraEffectState.sizeScale = 2.0f;
    file = ((SHEN_BYTE *)(ReadFile("model/object", "sakura.pvr", SHEN_NAME_VALUE(kSakuraResourceToken))));
    g_sakuraEffectState.pixels = ((uint32_t *)(file + 0x1c));
    for (index = 0; index < 8; ++index)
        g_effeTerrainInstances[index] = nullptr;
}

void EFFE_UpdateSakuraScene(TaskData *unused0) {
    int32_t index;
    g_sakuraEffectState.sum = 0.0f;
    for (index = 0; index < 8; ++index) {
#if SHENMUE_IS_S1
        g_sakuraEffectState.sum += SinFixed(((int32_t)((((float)((g_sakuraEffectState.counter << g_sakuraEffectState.strengthShift) * 0xffffU)) * g_effeTerrainInstances[index]->probability) / 60.0f)));
#else
        const uint32_t shifted = g_sakuraEffectState.counter << (g_sakuraEffectState.strengthShift & 31);
        g_sakuraEffectState.sum += SinFixed(((int32_t)((((float)((shifted << 16) - shifted)) * g_effeTerrainInstances[index]->probability) / 60.0f)));
#endif
    }
    g_sakuraEffectState.rotation = SHEN_FMA(g_sakuraEffectState.sum, g_sakuraEffectState.rotationScale, g_sakuraEffectState.rotationBase);
    SakuraTuneScene();
    ++g_sakuraEffectState.counter;
}

void EFFE_InitializeSakuraScene() {
    struct SakuraSceneOrigins {
        Vector3 values[7];
    };
    int32_t index;
    struct SakuraSceneOrigins origins;
    Vector3 range;
    origins = *((const struct SakuraSceneOrigins *)(kSakuraSceneOrigins));
    range = kSakuraSceneRange;
    EFFE_LoadSakuraResource();
    for (index = 0; index < 7; ++index) {
        const int32_t instance = EFFE_CreateSakuraInstance(&origins.values[((int8_t)(index))], &range, 2000, 0.0f, 0);
        EFFE_StartInstance(2, instance);
    }
    g_sakuraUpdateTask = HLib_EnqueueTaskWithoutParameter(EFFE_UpdateSakuraScene, 8, 8);
}



#include <mathf.h>

static void GenericBezier(Vector4 *output, const Vector4 *first, const Vector4 *second, const Vector4 *third, const Vector4 *last, float time) {
    float inverse;
    float tt;
    float it;
    float ii;
    float ttt;
    float itt;
    float iii;
    float iit;
    inverse = 1.0 - time;
    tt = time * time;
    it = inverse * time;
    ii = inverse * inverse;
    ttt = tt * time;
    itt = it * time;
    iii = ii * inverse;
    iit = ii * time;
    output->x = iit * second->x * 3.0 + iii * first->x + itt * third->x * 3.0 + ttt * last->x;
    output->y = iit * second->y * 3.0 + iii * first->y + itt * third->y * 3.0 + ttt * last->y;
    output->z = iit * second->z * 3.0 + iii * first->z + itt * third->z * 3.0 + ttt * last->z;
    output->w = iit * second->w * 3.0 + iii * first->w + itt * third->w * 3.0 + ttt * last->w;
}

void EFFE_GenericCurveParticle(Particle *particle, ParticleChannel *unused1) {
    Vector3 *anchor;
    float baseX;
    float sineX;
    float baseY;
    int32_t halfY;
    int32_t phaseY;
    float sineY;
    float baseZ;
    int32_t halfZ;
    int32_t phaseZ;
    float sineZ;
    Vector4 point;
    bool active = true;
    if (1.0f > particle->velocity.y)
        GenericBezier(&point, &kGenericParticleCurve[0], &kGenericParticleCurve[1], &kGenericParticleCurve[2], &kGenericParticleCurve[3], particle->velocity.y);
    else if (2.0f > particle->velocity.y)
        GenericBezier(
            &point, &kGenericParticleCurve[3], &kGenericParticleCurve[4], &kGenericParticleCurve[5], &kGenericParticleCurve[6], particle->velocity.y + -1.0f);
    else {
        particle->flags = 0;
        particle->update = SpawnInactiveParticle;
        active = false;
    }
    anchor = &(g_genericParticleAnchors[1]);

    if (active)
        baseX = anchor->x + point.x;
    sineX = SinFixed(particle->phase1);
    if (active)
        particle->position.x = SHEN_FMA(1.0f, point.w * sineX, baseX);

    if (active)
        baseY = anchor->y + point.y;
    halfY = particle->phase1 / 2;
    phaseY = ((int32_t)(((uint32_t)(halfY)) * 3U));
    sineY = SinFixed(phaseY);
    if (active)
        particle->position.y = SHEN_FMA(0.29999998f, point.w * sineY, baseY);

    if (active)
        baseZ = anchor->z + point.z;
    halfZ = particle->phase1 / 2;
    phaseZ = ((int32_t)(((uint32_t)(halfZ)) * 5U));
    sineZ = SinFixed(phaseZ);
    if (active)
        particle->position.z = SHEN_FMA(1.0f, point.w * sineZ, baseZ);
    particle->phase1 = ((int32_t)(((uint32_t)(particle->phase1)) + ((uint32_t)(particle->phaseStep0))));
    particle->phase2 = ((int32_t)(((uint32_t)(particle->phase2)) + ((uint32_t)(particle->phaseStep1))));
    particle->velocity.y += 0.02222222f;
}


#include "s1/file_loader_dc.h"
#include "platform/dc/particle_simulation_dc.h"
#include <mathf.h>

float g_genericParticleFloor = 0.0f;
Vector3 g_genericParticleAnchors[3] = SHEN_ZERO;

#if defined(SHENMUE_S1_SHC)
#define GENERIC_PARTICLE_ABS(v) (0.0f > (v) ? -(v) : (v))
#else
#define GENERIC_PARTICLE_ABS(v) SHEN_FABS(v)
#endif

static void GenericDrift(Particle *particle, ParticleChannel *particleChannel) {
    float drop;
    particle->phase1 = ((uint32_t)particle->phase1) + particle->phaseStep0;
    particle->phase2 = ((uint32_t)particle->phase2) + particle->phaseStep1;
    if (g_genericParticleFloor > particle->position.y) {
        particle->flags = 0;
        particle->update = SpawnInactiveParticle;
        return;
    }
    drop = SinFixed(particle->phase1) * particle->velocity.y;
    if (drop > 0.0f)
        drop = -drop;
    if (0.015999999f > GENERIC_PARTICLE_ABS(particle->velocity.x) + GENERIC_PARTICLE_ABS(particle->velocity.z)) {
        if (drop > -0.015999999f)
            drop = -0.015999999f;
        particle->phase2 = ((uint32_t)(particle->phase2)) + (((uint32_t)(particle->phaseStep1)) << 3);
    }
    particle->position.y += drop;
    particle->position.x = SHEN_FMA(SinFixed(particle->phase1), particle->velocity.x, particle->position.x);
    particle->position.z = SHEN_FMA(SinFixed(particle->phase1), particle->velocity.z, particle->position.z);
}

static void GenericFall(Particle *particle, ParticleChannel *particleChannel) {
    float x;
    float z;
    particle->phase1 = ((uint32_t)particle->phase1) + particle->phaseStep0;
    particle->phase2 = ((uint32_t)particle->phase2) + particle->phaseStep1;
    if (g_genericParticleFloor > particle->position.y) {
        particle->flags = 0;
        particle->update = SpawnInactiveParticle;
        return;
    }
    particle->position.y += (-GENERIC_PARTICLE_ABS(CosFixed(particle->phase1) * 0.015f) + particle->velocity.y) + -0.015999999f;
    particle->position.x += SHEN_FMA(0.01f, SinFixed(particle->phase1), particle->velocity.x);
    particle->position.z += SHEN_FMA(0.01f, SinFixed(particle->phase1), particle->velocity.z);
    x = particle->position.x - g_genericParticleAnchors[0].x;
    z = particle->position.z - g_genericParticleAnchors[0].z;
    if (SHEN_FMA(x, x, z * z) > 64.0f) {
        particle->flags = 0;
        particle->update = SpawnInactiveParticle;
    }
}

static void GenericAttract(Particle *particle, ParticleChannel *particleChannel) {
    float x;
    float z;
    float distance;
    float inward;
    float tangent;
    float friction;
    if (particle->position.y < -0.5f || particle->position.y > 8.0f) {
        particle->flags = 0;
        particle->update = SpawnInactiveParticle;
        return;
    }
    x = g_genericParticleAnchors[2].x - particle->position.x;
    z = g_genericParticleAnchors[2].z - particle->position.z;
    distance = SHEN_FMA(x, x, z * z);
    if (0.01f > distance)
        distance = 0.01f;
    particle->position.x += SHEN_FMA(0.01f, SinFixed(particle->phase1), particle->velocity.x);
    particle->position.y += (-GENERIC_PARTICLE_ABS(CosFixed(particle->phase1) * 0.015f) + particle->velocity.y) + -0.015999999f;
    particle->position.z += SHEN_FMA(0.01f, SinFixed(particle->phase1), particle->velocity.z);
    x /= distance;
    z /= distance;
    inward = 0.014117645f;
    tangent = 0.001960784f;
    friction = 0.97843134f;
    particle->velocity.x += (x * inward) - (z * tangent);
    particle->velocity.y = (GENERIC_PARTICLE_ABS(SinFixed(particle->phase1)) / distance) * 0.07725489f;
    particle->velocity.z += SHEN_FMA(inward, z, x * tangent);
    particle->velocity.x *= friction;
    particle->velocity.z *= friction;
    particle->phase1 = ((uint32_t)particle->phase1) + particle->phaseStep0;
    particle->phase2 = ((uint32_t)particle->phase2) + particle->phaseStep1;
}

#undef GENERIC_PARTICLE_ABS

#define INIT_GENERIC_PHASES(p) \
    do { \
        (p)->phase0 = RandomInt() * 2; \
        (p)->phase1 = RandomInt() * 2; \
        (p)->phase2 = RandomInt() * 2; \
    } while (0)

static void GenericSpawnDrift(Particle *particle, ParticleChannel *particleChannel) {
    particle->flags = 0x90000000U;
    particle->update = GenericDrift;
    INIT_GENERIC_PHASES(particle);
    particle->phaseStep0 = 512;
    particle->phaseStep1 = 512;
}

static void GenericSpawnFall(Particle *particle, ParticleChannel *particleChannel) {
    particle->flags = 0x90000000U;
    particle->update = GenericFall;
    INIT_GENERIC_PHASES(particle);
    particle->phaseStep0 = (RandomInt() >> 4) + 256;
    particle->phaseStep1 = 512;
}

static void GenericSpawnCurve(Particle *particle, ParticleChannel *particleChannel) {
    particle->flags = 0x90000000U;
    particle->update = EFFE_GenericCurveParticle;
    INIT_GENERIC_PHASES(particle);
    particle->phaseStep0 = (RandomInt() >> 5) + 256;
    particle->phaseStep1 = 512;
    particle->velocity.y = 0.0f;
}

static void GenericSpawnAttract(Particle *particle, ParticleChannel *particleChannel) {
    particle->flags = 0x90000000U;
    particle->update = GenericAttract;
    INIT_GENERIC_PHASES(particle);
    particle->phaseStep0 = (RandomInt() >> 5) + 512;
    particle->phaseStep1 = 512;
}

#undef INIT_GENERIC_PHASES

int32_t EFFE_CreateGenericInstance(
    const Vector3 *position, const Vector3 *range, int32_t count, float probability, uint32_t flags, float floor, const char *root, const char *filename) {
    Vector3 velocity = {0.0059999996f, -0.015f, 0.0059999996f};
    Vector3 velocityRange = {0.011999999f, 0.001f, 0.011999999f};
    uint32_t *texture;
    Vector3 *anchor;
    int32_t token;
    EffeInstance *instance;
    register int32_t particle;
    int32_t index;
    index = 0;
    while (g_effeTextureInstances[index] && index < 16)
        ++index;
    if (index >= 16)
        return -1;
    token = SHEN_NAME_VALUE(kEffeParticleAllocationToken);
    texture = ((uint32_t *)(ReadFile(root, filename, token)));
    texture = ((uint32_t *)(((SHEN_BYTE *)(texture)) + 0x1c));
    EFFE_EnqueueUpdateTask();
    g_effeTextureInstances[index] = instance = ((EffeInstance *)(HLib_AllocHeapMemBlock(sizeof(EffeInstance), token)));
    instance->channel = EFFE_AllocateEffectRegistry(0, -1, nullptr, nullptr, token);
    instance->count = count;
    instance->data = HLib_AllocHeapMemBlock(((uint32_t)(count)) * sizeof(Particle), token);
    for (particle = 0; particle < count; ++particle)
        ((Particle *)(instance->data))[particle].attribute = index;
    instance->position = *position;
    instance->range = *range;
    instance->velocity = velocity;
    instance->velocityRange = velocityRange;
    instance->width = 0.04f;
    instance->height = 0.08f;
    instance->probability = probability;
    instance->shared = nullptr;
    instance->flags = flags;
    instance->decayStep = 0.0f;
    instance->decayScale = 0.0f;
    instance->particleScale = 1.0f;
    instance->kind = 0;
    InitializeParticleChannelParticles(instance->channel, instance->count, 0, instance->data);
    switch ((instance->flags >> 8) & 255U) {
    case 0:
        SetParticleChannelCallback(instance->channel, GenericSpawnDrift);
        break;
    case 1:
        SetParticleChannelCallback(instance->channel, GenericSpawnFall);
        anchor = &(g_genericParticleAnchors[0]);
        anchor->x = instance->position.x;
        anchor->y = instance->position.y;
        anchor->z = instance->position.z;
        break;
    case 2:
        SetParticleChannelCallback(instance->channel, GenericSpawnCurve);
        anchor = &(g_genericParticleAnchors[1]);
        anchor->x = instance->position.x;
        anchor->y = instance->position.y;
        anchor->z = instance->position.z;
        break;
    case 3:
        SetParticleChannelCallback(instance->channel, GenericSpawnAttract);
        anchor = &(g_genericParticleAnchors[2]);
        anchor->x = instance->position.x;
        anchor->y = instance->position.y;
        anchor->z = instance->position.z;
        break;
    }
    SetParticleChannelPositionRange(
        instance->channel, instance->position.x, instance->position.y, instance->position.z, instance->range.x, instance->range.y, instance->range.z);
    SetParticleChannelVelocityRange(instance->channel, instance->velocity.x, instance->velocity.y, instance->velocity.z, instance->velocityRange.x,
        instance->velocityRange.y, instance->velocityRange.z);
    SetParticleChannelBlendMode(instance->channel, 1);
    SetParticleChannelSize(instance->channel, instance->width, instance->height);
    SetParticleChannelSpawnProbability(instance->channel, instance->probability);
    SetParticleChannelTexture(instance->channel, 16, 32, 0xd02, texture);
    EFFE_StopInstance(3, index);
    g_genericParticleFloor = floor;
    return index;
}


#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3 kSakuraInitialVelocity = {0.0f, -0.0079999995f, 0.0f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3 kSakuraInitialVelocityRange = {0.0019999999f, 0.00099999994f, 0.0019999999f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3 kEfptInitialVelocity = {0.00099999994f, 0.099999995f, 0.00099999994f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3 kEfptInitialVelocityRange = {0.00099999994f, 0.00099999994f, 0.00099999994f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3 kSakuraSceneOrigins[7] = {{2.9285f, 8.2785f, -2.2399998f}, {0.048499998f, 6.9385f, -3.2399998f},
    {-3.1114998f, 4.6784997f, -1.2399999f}, {-1.6515f, 4.9585f, 0.73999995f}, {1.4684999f, 4.9385f, 2.67999984f}, {3.1285f, 4.3184996f, 3.02f},
    {4.3285f, 6.5985f, -0.06f}};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3 kSakuraSceneRange = {0.7f, 0.7f, 0.7f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector4 kGenericParticleCurve[7] = {{0.0f, 0.0f, 0.0f, 0.19999999f}, {0.0f, 1.5f, 0.0f, 0.59999997f}, {-1.5f, 1.5f, 0.0f, 0.79999996f},
    {-1.5f, 2.0f, -1.5f, 0.79999996f}, {-1.5f, 2.5f, -3.0f, 0.79999996f}, {1.0f, 2.5f, -3.0f, 0.79999996f}, {1.0f, 5.0f, -2.5f, 2.0f}};
#endif
