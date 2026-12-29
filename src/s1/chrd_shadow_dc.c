#include "shenmue_dc.h"
#define SHENMUE_CHRD_SHADOW_OWNER
#include "s1/chrd_dc.h"
#undef SHENMUE_CHRD_SHADOW_OWNER

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/mdlm_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/collision_dc.h"
#include "s1/scene_memory_dc.h"
#include "s1/motion_tmnm_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/char_map_events_dc.h"
#include "s1/walk3d_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/shadow_volume_dc.h"

#include <stdio.h>
#include <string.h>
#include <strings.h>

void CHRD_ApplyShadow(Character *character, const SceneTokenArgument *arguments, int32_t unused2) {
    const uint32_t *cursor = arguments[0].source + 1;
    const uint32_t *const end = cursor + arguments[0].value.integer;
    while (cursor < end) {
        SceneToken option;
        cursor = CHRD_DecodeToken(&option, kCharacterShadowTokens, cursor);
        switch (option.index) {
        case 0: {
            CHAR_SetShadowMode(character, 1);
#if SHENMUE_IS_DEMO
            character->shadowObject = CHRD_LoadShadowModel(option.arguments[0].value.string);
#else
            character->shadowModel = CHRD_LoadShadowModel(option.arguments[0].value.string);
#endif
            break;
        }
        case 1: {
            const int32_t mode = ((int32_t)(option.arguments[0].value.number));
#if SHENMUE_IS_DEMO
            CHAR_SetShadowMode(character, mode >= 8 ? 0 : mode);
#else
            CHAR_SetShadowMode(character, mode >= 12 ? 0 : mode);
#endif
            break;
        }
        case 2: {
            Vector3 position;
            position.x = option.arguments[0].value.number;
            position.y = option.arguments[1].value.number;
            position.z = option.arguments[2].value.number;
            CHAR_SetShadowPosition(character, &position);
            break;
        }
        case 3: {
            Vector3 scale;
            scale.x = option.arguments[0].value.number;
            scale.y = option.arguments[1].value.number;
            scale.z = option.arguments[2].value.number;
            CHAR_SetShadowScale(character, &scale);
            break;
        }
        case 4: {
            const int32_t yaw = ((int32_t)((option.arguments[0].value.number * 8192.0f) / 45.0f));
            CHAR_SetShadowYaw(character, ((int32_t)(((uint32_t)(yaw)) & 0xffffU)));
            break;
        }
        case 5: {
            CHAR_SetStoredShadowHeightEnabled(character, 1);
            CHAR_SetShadowHeight(character, option.arguments[0].value.number);
            break;
        }
        }
    }
}

void CHAR_SetDefaultShadow(Character *character) {
#if SHENMUE_IS_DEMO
    void **const shadow = &character->shadowObject;
#else
    void **const shadow = &character->shadowModel;
#endif
    *shadow = g_shadowMeshData;
    CHAR_SetShadowEnabled(character, 0);
}

void *CHRD_FindCachedShadowModel(const char *filename) {
    int32_t index;
    for (index = 0; index < g_shadowModelCacheCount; ++index) {
        if (!strcmp(g_shadowModelCache[index].name, filename))
            return g_shadowModelCache[index].model;
    }
    return nullptr;
}

#if SHENMUE_IS_S1
void *CHRD_LoadShadowModel(const char *name) {
    char directory[64];
    char filename[sizeof(((ShadowModelCacheEntry *)0)->name)];
    shen_name area;
    void *model;
    void *cached = nullptr;
    int32_t offset;
    int32_t index;
    const char *stem;
    if (*name == '@') {
        offset = 1;
        sprintf(directory, "scene/%02d/model", g_sceneId);
    } else if (*name == '$') {
        const char *const letters = ((const char *)(&area));
        offset = 1;
        area = g_areaId;
        sprintf(directory, "scene/%02d/%c%c%c%c", g_sceneId, letters[0], letters[1], letters[2], letters[3]);
    } else {
        offset = 0;
        sprintf(directory, "/model/chara");
    }
    stem = name + offset;
    sprintf(filename, "%s.MT5", stem);
    if (PACK_IsCharacterParseActive()) {
        model = PACK_FindCharacterModel(PACK_GetActiveReader(), filename)->model;
    } else {
        if (g_shadowModelCacheCount)
            cached = CHRD_FindCachedShadowModel(filename);
        if (!cached) {
            model = PAKF_CreateModelFromChunk(((PakChunkHeader *)(ReadFile(directory, filename, ((int32_t)((((uint32_t)(((uint8_t)(stem[2])))) << 16) | (((uint32_t)(((uint8_t)(stem[1])))) << 8) | ((uint32_t)(((uint8_t)(stem[0])))) | 0x53000000U))))), nullptr);
            if (g_shadowModelCacheCount < 10) {
                ((ShadowModelCacheEntry *)(((char *)(g_shadowModelCache)) + ((uint8_t)(g_shadowModelCacheCount * 20))))->model = model;
                for (index = 0; index < 16; ++index)
                    ((ShadowModelCacheEntry *)(((char *)(g_shadowModelCache)) + ((uint8_t)(g_shadowModelCacheCount * 20))))->name[index] = filename[index];
                ++g_shadowModelCacheCount;
            }
        } else {
            model = cached;
        }
    }
    return model;
}
#else
void *CHRD_LoadShadowModel(const char *name) {
    char filename[sizeof(((ShadowModelCacheEntry *)0)->name)];
    char directory[68];
    void *model;
    const char *stem = name;
    if (*name == '@') {
        ++stem;
        sprintf(directory, "scene/%02d/model", g_sceneId);
    } else if (*name == '$') {
        shen_name area;
        ++stem;
        area = g_areaId;
        sprintf(directory, "scene/%02d/%c%c%c%c", g_sceneId, ((const char *)(&area))[0], ((const char *)(&area))[1], ((const char *)(&area))[2], ((const char *)(&area))[3]);
    } else {
        sprintf(directory, "/model/chara");
    }

    sprintf(filename, "%s.MT5", stem);
    if (PACK_IsCharacterParseActive())
        return PACK_FindModel(PACK_GetActiveReader(), filename)->model;
    model = g_shadowModelCacheCount ? CHRD_FindCachedShadowModel(filename) : nullptr;
    if (!model) {
        const shen_name token = make_shen_name(stem[0], stem[1], stem[2], 'S');
        PakChunkHeader *const chunk = ((PakChunkHeader *)(ReadFile(directory, filename, ((int32_t)(SHEN_NAME_VALUE(token))))));
        model = PAKF_CreateModelFromChunk(chunk, nullptr);
        if (g_shadowModelCacheCount < 10) {
            ShadowModelCacheEntry *entry = &(g_shadowModelCache[g_shadowModelCacheCount]);
            entry->model = model;
            memcpy(entry->name, filename, sizeof(entry->name));
            ++g_shadowModelCacheCount;
        }
    }
    return model;
}

#endif

#endif
