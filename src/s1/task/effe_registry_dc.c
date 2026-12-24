#include "shenmue_dc.h"
#include "s1/task/effe_registry_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/particle_effects_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/render_callbacks_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/game_display_dc.h"
#endif

Task *g_effeUpdateTask = nullptr;
uint32_t g_effeUpdateRequests = 0;
EffeRegistryEntry g_effeEmitterRegistry[16] = SHEN_ZERO;
EffeRegistryEntry g_effeFftRegistry[2] = SHEN_ZERO;
#if SHENMUE_IS_S1
FftEffect *g_effeFftData[2] = SHEN_ZERO;
#endif
EffeTerrainTextureRegistry g_effeTerrainTextureRegistry = SHEN_ZERO;
EffeEmitterTransform g_effeEmitterTransforms[16] = SHEN_ZERO;
int32_t g_effeScriptPaused = 0;

int32_t EFFE_AllocateEffectRegistry(int32_t mode, int32_t fftIndex, EffeRegistryCallback callback, void *argument, shen_name token) {
#if SHENMUE_IS_S1
    int32_t result = -1;
    int32_t index;
    switch (mode) {
    case 0:
        for (index = 0; index < 16; ++index) {
            if (!g_effeEmitterRegistry[index].state) {
                result = index;
                g_effeEmitterRegistry[index].state = 1;
                g_effeEmitterRegistry[index].fftIndex = fftIndex;
                g_effeEmitterRegistry[index].callback = callback;
                g_effeEmitterRegistry[index].argument = argument;
                g_effeEmitterRegistry[index].token = token;
                break;
            }
        }
        break;
    case 1:
        for (index = 0; index < 2; ++index) {
            if (!g_effeFftRegistry[index].state) {
                result = index;
                g_effeFftRegistry[index].state = 1;
                g_effeFftRegistry[index].callback = callback;
                g_effeFftRegistry[index].argument = argument;
                g_effeFftRegistry[index].token = token;
                g_effeFftData[index] = ((FftEffect *)(HLib_AllocHeapMemBlock(sizeof(FftEffect), SHEN_NAME_VALUE(TASK_PUFY))));
                InitializeFftEffect(g_effeFftData[index]);
                break;
            }
        }
        break;
    case 3:
        for (index = 0; index < 2; ++index) {
            if (!g_effeTerrainTextureRegistry.terrain[index].state) {
                result = index;
                g_effeTerrainTextureRegistry.terrain[index].state = 1;
                g_effeTerrainTextureRegistry.terrain[index].callback = callback;
                g_effeTerrainTextureRegistry.terrain[index].argument = argument;
                g_effeTerrainTextureRegistry.terrain[index].token = token;
                break;
            }
        }
        break;
    case 4:
        for (index = 0; index < 4; ++index) {
            if (!g_effeTerrainTextureRegistry.texture[index].state) {
                result = index;
                g_effeTerrainTextureRegistry.texture[index].state = 1;
                g_effeTerrainTextureRegistry.texture[index].callback = callback;
                g_effeTerrainTextureRegistry.texture[index].argument = argument;
                g_effeTerrainTextureRegistry.texture[index].token = token;
                break;
            }
        }
        break;
    }
    return result;
#else
    int32_t index;
    EffeRegistryEntry *entries;
    int32_t count;
    switch (mode) {
    case 0:
        entries = g_effeEmitterRegistry;
        count = 16;
        break;
    case 1:
        entries = g_effeFftRegistry;
        count = 2;
        break;
    case 3:
        entries = g_effeTerrainTextureRegistry.terrain;
        count = 2;
        break;
    case 4:
        entries = g_effeTerrainTextureRegistry.texture;
        count = 4;
        break;
    default:
        return -1;
    }
    for (index = 0; index < count; ++index) {
        EffeRegistryEntry *entry = &(entries[index]);
        if (entry->state)
            continue;
        entry->state = 1;
        if (mode == 0)
            entry->fftIndex = fftIndex;
        entry->callback = callback;
        entry->argument = argument;
        entry->token = token;
        return index;
    }
    return -1;
#endif
}

void EFFE_StartEffectRegistry(int32_t mode, int32_t index) {
    switch (mode) {
    case 0:
        if (g_effeEmitterRegistry[index].state == 1) {
            g_effeEmitterRegistry[index].state = 2;
            SetParticleChannelActive(index, 1);
        }
        break;
    case 1:
        if (g_effeFftRegistry[index].state == 1) {
            g_effeFftRegistry[index].state = 2;
            SetFftEffectActive(
#if SHENMUE_IS_S1
                g_effeFftData[index],
#else
                index,
#endif
                ((int32_t)(0x80000000U)));
        }
        break;
    case 3:
        if (g_effeTerrainTextureRegistry.terrain[index].state == 1)
            g_effeTerrainTextureRegistry.terrain[index].state = 2;
        break;
    case 4:
        if (g_effeTerrainTextureRegistry.texture[index].state == 1)
            g_effeTerrainTextureRegistry.texture[index].state = 2;
        break;
    }
}

#if SHENMUE_IS_DEMO

void EFFE_TrialReservedRequest(uint32_t unused, uint32_t unused2, float unused3, float unused4, uint32_t unused5) {
}
#endif

void InitEffectTablesNative() {
    int32_t index;
    InitializeParticleChannels();
#if SHENMUE_IS_DEMO
    InitializeFftEffects();
#endif
    REFB_Initialize();
    InitializeTerrainEffects();
    g_effeUpdateTask = nullptr;
    for (index = 0; index < 16; ++index) {
        EffeRegistryEntry *entry = &(g_effeEmitterRegistry[index]);
        entry->state = 0;
        entry->retained04 = -1;
        entry->fftIndex = -1;
        entry->callback = nullptr;
        entry->argument = nullptr;
        entry->token = kEffeEmptyRegistryToken;
        entry->retained1c = 0;
        g_effeEmitterTransforms[index].enabled = 0;
    }
#if SHENMUE_IS_S1
    {
    EffeRegistryEntry *entry = g_effeFftRegistry;
    for (index = 0; index < 2; ++index, ++entry) {
        entry->state = 0;
        entry->retained04 = -1;
        entry->fftIndex = -1;
        entry->callback = nullptr;
        entry->argument = nullptr;
        entry->token = kEffeEmptyRegistryToken;
        entry->retained1c = 0;
    }
    }
    {
    EffeRegistryEntry *entry = g_effeTerrainTextureRegistry.terrain;
    for (index = 0; index < 2; ++index, ++entry) {
        entry->state = 0;
        entry->retained04 = -1;
        entry->fftIndex = -1;
        entry->callback = nullptr;
        entry->argument = nullptr;
        entry->token = kEffeEmptyRegistryToken;
        entry->retained1c = 0;
    }
    }
    {
    EffeRegistryEntry *entry = g_effeTerrainTextureRegistry.texture;
    for (index = 0; index < 4; ++index, ++entry) {
        entry->state = 0;
        entry->retained04 = -1;
        entry->fftIndex = -1;
        entry->callback = nullptr;
        entry->argument = nullptr;
        entry->token = kEffeEmptyRegistryToken;
        entry->retained1c = 0;
    }
    }
#else
    for (index = 0; index < 2; ++index) {
        EffeRegistryEntry *entry = &(g_effeFftRegistry[index]);
        entry->state = 0;
        entry->retained04 = -1;
        entry->fftIndex = -1;
        entry->callback = nullptr;
        entry->argument = nullptr;
        entry->token = kEffeEmptyRegistryToken;
        entry->retained1c = 0;
    }
    for (index = 0; index < 2; ++index) {
        EffeRegistryEntry *entry = &(g_effeTerrainTextureRegistry.terrain[index]);
        entry->state = 0;
        entry->retained04 = -1;
        entry->fftIndex = -1;
        entry->callback = nullptr;
        entry->argument = nullptr;
        entry->token = kEffeEmptyRegistryToken;
        entry->retained1c = 0;
    }
    for (index = 0; index < 4; ++index) {
        EffeRegistryEntry *entry = index < 2 ? &(g_effeTerrainTextureRegistry.terrain[index]) : &(g_effeTerrainTextureRegistry.texture[index - 2]);
        entry->state = 0;
        entry->retained04 = -1;
        entry->fftIndex = -1;
        entry->callback = nullptr;
        entry->argument = nullptr;
        entry->token = kEffeEmptyRegistryToken;
        entry->retained1c = 0;
    }
#endif
    g_effeScriptPaused = 0;
#if SHENMUE_IS_DEMO
    EFFE_InitializeTextureTasks();
#endif
}

void EFFE_EnqueueUpdateTask() {
    if (!g_effeUpdateTask)
        g_effeUpdateTask = HLib_EnqueueTaskWithoutParameter(EFFE_UpdateRegisteredEffects, 8, 8);
    ++g_effeUpdateRequests;
}

void EFFE_SetScriptPaused(int32_t paused) {
    int32_t index;
    if (paused) {
        for (index = 0; index < 16; ++index)
            SetParticleChannelEnabled(index, 0);
        g_effeScriptPaused = 1;
    } else {
        for (index = 0; index < 16; ++index)
            SetParticleChannelEnabled(index, 1);
        g_effeScriptPaused = 0;
    }
}

int32_t EFFE_GetScriptPaused() {
    return g_effeScriptPaused;
}

int32_t EFFE_SetEmitterTransform(int32_t index, const Vector3 *position, const Vector3 *offset, int32_t yaw) {
    const int16_t displacement = ((int16_t)(index * sizeof(EffeEmitterTransform)));
    EffeEmitterTransform *transform = ((EffeEmitterTransform *)(((SHEN_BYTE *)(g_effeEmitterTransforms)) + displacement));
    transform->position = *position;
    transform->offset = *offset;
    transform->rotation.x = 0;
    transform->rotation.y = yaw;
    transform->rotation.z = 0;
    transform->enabled = 1;
    return 0;
}

void EFFE_UpdateRegisteredEffects(TaskData *taskData) {
    int32_t index;
    bool hasFft = false;
    for (index = 0; index < 2; ++index) {
        EffeRegistryEntry *entry = &(g_effeFftRegistry[index]);
        if (entry->state != 2)
            continue;
        hasFft = true;
        if (!g_effeScriptPaused && entry->callback)
            entry->callback(entry->argument);
#if SHENMUE_IS_S1
        UpdateFftEffect(g_effeFftData[index]);
#endif
    }
#if SHENMUE_IS_DEMO
    if (!g_effeScriptPaused && hasFft)
        UpdateFftEffects();
#endif
    for (index = 0; index < 16; ++index) {
        EffeRegistryEntry *entry = &(g_effeEmitterRegistry[index]);
        if (entry->state != 2)
            continue;
        if (entry->callback)
            entry->callback(entry->argument);
        if (entry->fftIndex >= 0 && !g_effeScriptPaused)
            UpdateParticleChannel(index);
    }
    SubmitRenderCallback(EFFE_DrawRegisteredEmitters, nullptr);
}

void EFFE_DrawRegisteredEmitters(void *unused) {
    int32_t index;
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
#endif
    for (index = 0; index < 16; ++index) {
        EffeEmitterTransform *transform;
        if (!g_effeEmitterRegistry[index].state)
            continue;
#if SHENMUE_IS_S1
        if (!g_bShouldDraw)
            continue;
#endif
        transform = &(g_effeEmitterTransforms[index]);
        if (!transform->enabled) {
            DrawParticleChannel(index);
        } else {
            Matrix4x4_Push(nullptr);
            njTranslate(nullptr, transform->position.x, transform->position.y, transform->position.z);
            njRotateZ(nullptr, transform->rotation.z);
            njRotateY(nullptr, transform->rotation.y);
            njRotateX(nullptr, transform->rotation.x);
            njTranslate(nullptr, transform->offset.x, transform->offset.y, transform->offset.z);
            DrawParticleChannel(index);
            Matrix4x4_Pop(1);
        }
    }
}

#endif
