#include "shenmue_dc.h"
#include "s1/character_models_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/scene_memory_dc.h"
#include "s1/task/pack_retail_dc.h"
#include <string.h>
int strcasecmp(const char *, const char *);

int32_t g_persistentCharacterModelCount = 0;
PersistentCharacterModel *g_persistentCharacterModels = nullptr;
PakFileHeader *g_persistentCharacterPakData = nullptr;
int32_t *g_persistentCharacterTextureIds = nullptr;

int32_t InitializeBuiltInCharacterModels() {
    PackSlot *pack;
    int32_t count;
    PersistentCharacterModel *models;
    char names[128][16];
    PACK_Init(3, 1);
    PACK_QueueFile("/MISC", "MODELS", 1);
    PACK_Drain();
    pack = PACK_GetReadyPack();
    if (!pack) {
        g_persistentCharacterModelCount = 0;
        g_persistentCharacterModels = nullptr;
        g_persistentCharacterPakData = nullptr;
        PACK_Shutdown();
        return 0;
    }
    g_persistentCharacterPakData = PACK_GetPakData(pack);
    g_persistentCharacterTextureIds = PACK_GetTextureIds(pack);
    HLib_FreeTaskDataDefault(((TaskData *)(g_persistentCharacterTextureIds)));
    g_persistentCharacterTextureIds = nullptr;
    count = 0;
    if (PACK_CopyDirectoryName(pack, SHEN_NAME4('C', 'H', 'R', 'M'), names[count])) {
        ++count;
        while (PACK_CopyDirectoryName(pack, 0, names[count])) {
            if (count >= 128)
                break;
            ++count;
        }
    }
    models = nullptr;
    if (count) {
        const uint32_t bytes = ((uint32_t)(count)) * sizeof(PersistentCharacterModel);
        models = ((PersistentCharacterModel *)(AllocateSceneTransient(bytes)));
        if (models) {
            int32_t index;
            int32_t nodeId;
            PersistentCharacterModel *persistent;
            Mt5Object *node = ((Mt5Object *)(&PACK_CopyDirectoryName));
            for (index = 0; index < count; ++index) {
                size_t length;
                const char *tail;
                PersistentCharacterModel *model;
                PackModel *const source = PACK_FindCharacterModel(pack, names[index]);
                model = &(models[index]);
                *((PackModel *)(model)) = *source;
                model->model.textureCount = 0;
                HLib_FreeTaskDataDefault(((TaskData *)(source)));
                strcpy(models[index].filename, names[index]);
                strcat(model->filename, ".MT5");
                length = strlen(names[index]);
                tail = &(names[index][length - 2]);
                switch (tail[1]) {
                case 'F':
                    if (tail[0] == '_') {
                        nodeId = 3;
                        node = nullptr;
                    }
                    break;
                case 'L':
                    if (tail[0] != '_') {
                        nodeId = 13;
                        node = tail[0] == 'U' ? nullptr : ((Mt5Object *)(models[index].model.model));
                    }
                    break;
                case 'R':
                    if (tail[0] != '_') {
                        nodeId = 8;
                        node = tail[0] == 'U' ? nullptr : ((Mt5Object *)(models[index].model.model));
                    }
                    break;
                default:
                    nodeId = -1;
                    node = nullptr;
                    break;
                }
                models[index].mesh = nullptr;
                if (nodeId != -1 || node) {
                    if (!node)
                        node = shenGetNodeByChildIdx(((Mt5Object *)(models[index].model.model)), nodeId);
                    if (node && node->mesh) {
                        models[index].mesh = ((BuiltInModel *)(node->mesh));
                        models[index].savedMesh = *((BuiltInModel *)(node->mesh));
                    }
                }
            }
            persistent = ((PersistentCharacterModel *)(HLib_AllocHeapMemBlock(bytes, SHEN_NAME_VALUE(MODEL_PERSISTENT))));
            if (persistent) {
                HLib_KeepMemBlockOnReset(persistent);
                memcpy(persistent, models, bytes);
            }
            models = persistent;
        }
        if (!models) {
            g_persistentCharacterModelCount = 0;
            g_persistentCharacterModels = nullptr;
            g_persistentCharacterPakData = nullptr;
            PACK_Shutdown();
            return 0;
        }
    }
    g_persistentCharacterModelCount = count;
    g_persistentCharacterModels = models;
    PACK_Shutdown();
    return count;
}

void ReleaseBuiltInCharacterModels() {
    if (g_persistentCharacterModelCount && g_persistentCharacterModels) {
        HLib_FreeTaskDataDefault(((TaskData *)(g_persistentCharacterModels)));
        HLib_FreeTaskDataDefault(((TaskData *)(g_persistentCharacterPakData)));
    }
    g_persistentCharacterModels = nullptr;
    g_persistentCharacterPakData = nullptr;
    g_persistentCharacterModelCount = 0;
}

PackModel *FindBuiltInCharacterModel(const char *filename) {
    if (filename && strlen(filename)) {
        int32_t index;
        const int32_t count = g_persistentCharacterModelCount;
        for (index = 0; index < count; ++index) {
            PersistentCharacterModel *model = &(g_persistentCharacterModels[index]);
            if (!strcasecmp(filename, model->filename)) {
                if (model->mesh)
                    *model->mesh = model->savedMesh;
                return &model->model;
            }
        }
    }
    return nullptr;
}

const char *FindBuiltInCharacterModelName(PackModel *model) {
    PackModel *pPVar1;
    int iVar2;
    if (model != (PackModel *)0x0) {
        iVar2 = 0;
        pPVar1 = (PackModel *)g_persistentCharacterModels;
        if (0 < g_persistentCharacterModelCount) {
            do {
                if (model == pPVar1) {
                    return (char *)&pPVar1[3].model;
                }
                iVar2 = iVar2 + 1;
                pPVar1 = (PackModel *)&pPVar1[4].model;
            } while (iVar2 < g_persistentCharacterModelCount);
        }
    }
    return (char *)0x0;
}

void RestoreRyoModelCacheName() {
    PackModel *const model = FindBuiltInCharacterModel("YKB_M.MT5");
    if (model && model->model)
        strncpy(((char *)(&((Mt5Object *)(model->model))->transform)), "YKBM", 4);
}

#endif
