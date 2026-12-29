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

Task *g_effeUpdateTask;
uint32_t g_effeUpdateRequests;
EffeRegistryEntry g_effeEmitterRegistry[16];
EffeRegistryEntry g_effeFftRegistry[2];
#if SHENMUE_IS_S1
FftEffect *g_effeFftData[2];
#endif
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
EffeRegistryEntry g_effeTerrainRegistry[2] = SHEN_ZERO;
EffeRegistryEntry g_effeTextureRegistry[4] = SHEN_ZERO;
#else
EffeTerrainTextureRegistry g_effeTerrainTextureRegistry = SHEN_ZERO;
#endif
EffeEmitterTransform g_effeEmitterTransforms[16];
int32_t g_effeScriptPaused;

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
#define EFFE_REGISTRY_ALLOCATE_ONLY
#include "s1/task/effe_registry_lifecycle_dc.inc"
#undef EFFE_REGISTRY_ALLOCATE_ONLY
#endif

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
        g_effeEmitterRegistry[index].state = 0;
        g_effeEmitterRegistry[index].retained04 = -1;
        g_effeEmitterRegistry[index].fftIndex = -1;
        g_effeEmitterRegistry[index].callback = nullptr;
        g_effeEmitterRegistry[index].argument = nullptr;
        g_effeEmitterRegistry[index].token = kEffeEmptyRegistryToken;
        g_effeEmitterRegistry[index].retained1c = 0;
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
#if defined(SHENMUE_S1_SHC)
    EffeRegistryEntry *entry = g_effeTerrainRegistry;
#else
    EffeRegistryEntry *entry = g_effeTerrainTextureRegistry.terrain;
#endif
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
#if defined(SHENMUE_S1_SHC)
    EffeRegistryEntry *entry = g_effeTextureRegistry;
#else
    EffeRegistryEntry *entry = g_effeTerrainTextureRegistry.texture;
#endif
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

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void EFFE_ReleaseUpdateTask() {
    if (g_effeUpdateTask) {
        --g_effeUpdateRequests;
        if (!g_effeUpdateRequests) {
            HLib_DestroyTask(g_effeUpdateTask);
            g_effeUpdateTask = nullptr;
        }
    }
}

int32_t EFFE_HasUpdateTask() {
    if (!g_effeUpdateTask)
        return 0;
    return 1;
}

void EFFE_DrawRegisteredEmitters(void *unused) {
    int32_t index;
    if (!g_framePresentationPermission)
        return;
    for (index = 0; index < 16; ++index) {
        if (g_effeEmitterRegistry[index].state && g_bShouldDraw) {
            if (g_effeEmitterTransforms[index].enabled) {
                Matrix4x4_Push(nullptr);
                Matrix4x4_preTranslate(g_effeEmitterTransforms[index].position.x, g_effeEmitterTransforms[index].position.y,
                    g_effeEmitterTransforms[index].position.z);
                Matrix4x4_RotateAroundZ_Wrapper(g_effeEmitterTransforms[index].rotation.z);
                Matrix4x4_RotateAroundY_Wrapper(g_effeEmitterTransforms[index].rotation.y);
                Matrix4x4_RotateAroundX_Wrapper(g_effeEmitterTransforms[index].rotation.x);
                Matrix4x4_preTranslate(g_effeEmitterTransforms[index].offset.x, g_effeEmitterTransforms[index].offset.y,
                    g_effeEmitterTransforms[index].offset.z);
                DrawParticleChannel(index);
                Matrix4x4_Pop(1);
            } else {
                DrawParticleChannel(index);
            }
        }
    }
}

void EFFE_UpdateRegisteredEffects(TaskData *taskData) {
    int32_t index;
    for (index = 0; index < 2; ++index) {
        if (g_effeFftRegistry[index].state == 2) {
            if (!g_effeScriptPaused && g_effeFftRegistry[index].callback)
                g_effeFftRegistry[index].callback(g_effeFftRegistry[index].argument);
            UpdateFftEffect(g_effeFftData[index]);
        }
    }
    for (index = 0; index < 16; ++index) {
        if (g_effeEmitterRegistry[index].state == 2) {
            if (g_effeEmitterRegistry[index].callback)
                g_effeEmitterRegistry[index].callback(g_effeEmitterRegistry[index].argument);
            if (g_effeEmitterRegistry[index].fftIndex >= 0 && !g_effeScriptPaused)
                UpdateParticleChannel(index);
        }
    }
    SubmitRenderCallback(EFFE_DrawRegisteredEmitters, nullptr);
}
#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "s1/task/effe_registry_lifecycle_dc.inc"
#endif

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
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    g_effeEmitterTransforms[index].position = *position;
    g_effeEmitterTransforms[index].offset = *offset;
    g_effeEmitterTransforms[index].rotation.x = 0;
    g_effeEmitterTransforms[index].rotation.y = yaw;
    g_effeEmitterTransforms[index].rotation.z = 0;
    g_effeEmitterTransforms[index].enabled = 1;
#else
    const int16_t displacement = ((int16_t)(index * sizeof(EffeEmitterTransform)));
    EffeEmitterTransform *transform = ((EffeEmitterTransform *)(((SHEN_BYTE *)(g_effeEmitterTransforms)) + displacement));
    transform->position = *position;
    transform->offset = *offset;
    transform->rotation.x = 0;
    transform->rotation.y = yaw;
    transform->rotation.z = 0;
    transform->enabled = 1;
#endif
    return 0;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
int32_t EFFE_SetEmitterTransformXYZ(int32_t index, const Vector3 *position, const Vector3 *offset, int32_t pitch, int32_t yaw, int32_t roll) {
    g_effeEmitterTransforms[index].position = *position;
    g_effeEmitterTransforms[index].offset = *offset;
    g_effeEmitterTransforms[index].rotation.x = pitch;
    g_effeEmitterTransforms[index].rotation.y = yaw;
    g_effeEmitterTransforms[index].rotation.z = roll;
    g_effeEmitterTransforms[index].enabled = 1;
    return 0;
}
#endif

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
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

#endif
