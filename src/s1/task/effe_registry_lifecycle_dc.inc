#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#define EFFE_TERRAIN_SLOTS g_effeTerrainRegistry
#define EFFE_TEXTURE_SLOTS g_effeTextureRegistry
#else
#define EFFE_TERRAIN_SLOTS g_effeTerrainTextureRegistry.terrain
#define EFFE_TEXTURE_SLOTS g_effeTerrainTextureRegistry.texture
#define g_effeTerrainRegistry (&g_effeTerrainTextureRegistry)->terrain
#define g_effeTextureRegistry (&g_effeTerrainTextureRegistry)->texture
#endif

#if !defined(EFFE_REGISTRY_RELEASE_ONLY)
int32_t EFFE_AllocateEffectRegistry(int32_t mode, int32_t fftIndex, EffeRegistryCallback callback, void *argument, shen_name token) {
#if SHENMUE_IS_S1
    int32_t result = -1;
    int32_t index;
    EffeRegistryEntry *entries;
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
        entries = EFFE_TERRAIN_SLOTS;
        for (index = 0; index < 2; ++index) {
            if (!entries[index].state) {
                result = index;
                entries[index].state = 1;
                entries[index].callback = callback;
                entries[index].argument = argument;
                entries[index].token = token;
                break;
            }
        }
        break;
    case 4:
        entries = EFFE_TEXTURE_SLOTS;
        for (index = 0; index < 4; ++index) {
            if (!entries[index].state) {
                result = index;
                entries[index].state = 1;
                entries[index].callback = callback;
                entries[index].argument = argument;
                entries[index].token = token;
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
        entries = EFFE_TERRAIN_SLOTS;
        count = 2;
        break;
    case 4:
        entries = EFFE_TEXTURE_SLOTS;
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
#endif

#if !defined(EFFE_REGISTRY_ALLOCATE_ONLY)
void EFFE_ReleaseEffectRegistry(int32_t mode, int32_t index) {
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    register EffeRegistryEntry *entry;
    FftEffect **effect;
#else
    EffeRegistryEntry *entry;
#endif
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
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
        effect = &g_effeFftData[index];
        SetFftEffectActive(*effect, 0);
#else
        SetFftEffectActive(
#if SHENMUE_IS_S1
            g_effeFftData[index],
#else
            index,
#endif
            0);
#endif
        entry->state = 0;
        entry->retained04 = -1;
        entry->fftIndex = -1;
        entry->callback = nullptr;
        entry->argument = nullptr;
        entry->token = kEffeEmptyRegistryToken;
        entry->retained1c = 0;
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
        HLib_FreeTaskDataDefault((TaskData *)*effect);
        return;
#else
#if SHENMUE_IS_S1
        HLib_FreeTaskDataDefault(((TaskData *)(g_effeFftData[index])));
#endif
        break;
#endif
    case 3:
        entry = &EFFE_TERRAIN_SLOTS[index];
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
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
        return;
#else
        break;
#endif
    case 4:
        entry = &EFFE_TEXTURE_SLOTS[index];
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
#endif

#if !defined(EFFE_REGISTRY_RELEASE_ONLY)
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
        if (g_effeTerrainRegistry[index].state == 1)
            g_effeTerrainRegistry[index].state = 2;
        break;
    case 4:
        if (g_effeTextureRegistry[index].state == 1)
            g_effeTextureRegistry[index].state = 2;
        break;
    }
}
#endif

#if !defined(EFFE_REGISTRY_ALLOCATE_ONLY)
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
        if (g_effeTerrainRegistry[index].state == 2)
            g_effeTerrainRegistry[index].state = 1;
        break;
    case 4:
        if (g_effeTextureRegistry[index].state == 2)
            g_effeTextureRegistry[index].state = 1;
        break;
    }
}
#endif

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
#undef g_effeTerrainRegistry
#undef g_effeTextureRegistry
#endif

#undef EFFE_TERRAIN_SLOTS
#undef EFFE_TEXTURE_SLOTS
