#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#if SHENMUE_IS_DEMO
Matrix4x4 g_modelQueryBaseMatrix;
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/model_types_dc.h"
#include "s1/model_local_transform_dc.inc"

Mt5Object *MT5_GetGeometryRoot(Mt5Object *model) {
    if (model) {
        if (model->kind == 0x3e || model->kind > 0x7000) {
            if (model->child && model->child->child)
                return model->child->child;
        } else {
            return model;
        }
    }
    return nullptr;
}

static Vector3 *boundsMinimum;
static Vector3 *boundsMaximum;
static int32_t boundsStarted;

#define MT5_EXTEND_BOUNDS(point, field)                     \
    do {                                                    \
        if ((point).field > boundsMaximum->field)           \
            boundsMaximum->field = (point).field;           \
        else if ((point).field < boundsMinimum->field)      \
            boundsMinimum->field = (point).field;           \
    } while (0)

static void IncludeMeshBounds(Mt5Object *node) {
    BuiltInModelVertex *vertex = ((BuiltInModel *)node->mesh)->vertices;
    int32_t count = ((BuiltInModel *)node->mesh)->vertexCount;
    Vector3 point;

    Matrix4x4_TransformPoint(&vertex->position, &point);
    if (!boundsStarted) {
        *boundsMaximum = *boundsMinimum = point;
        boundsStarted = 1;
    } else {
        MT5_EXTEND_BOUNDS(point, x);
        MT5_EXTEND_BOUNDS(point, y);
        MT5_EXTEND_BOUNDS(point, z);
    }
    for (++vertex; --count; ++vertex) {
        Matrix4x4_TransformPoint(&vertex->position, &point);
        MT5_EXTEND_BOUNDS(point, x);
        MT5_EXTEND_BOUNDS(point, y);
        MT5_EXTEND_BOUNDS(point, z);
    }
}

#undef MT5_EXTEND_BOUNDS

static void IncludeNodeBounds(Mt5Object *node) {
    if (node->sibling)
        Matrix4x4_Push(nullptr);
    if (node->transform) {
        LoadMatrix(&g_modelDrawBaseMatrix);
        Matrix4x4_Multiply(node->transform);
    } else {
        MT5_APPLY_LOCAL_TRANSFORM(node);
    }
    if (node->mesh && ((BuiltInModel *)node->mesh)->vertices && ((BuiltInModel *)node->mesh)->vertexCount > 0)
        IncludeMeshBounds(node);
    if (node->child)
        IncludeNodeBounds(node->child);
    if (node->sibling) {
        Matrix4x4_Pop(1);
        IncludeNodeBounds(node->sibling);
    }
}

int32_t MT5_GetHierarchyBounds(Mt5Object *root, Vector3 *minimum, Vector3 *maximum) {
    boundsStarted = 0;
    if (root) {
        boundsMinimum = minimum;
        boundsMaximum = maximum;
        Matrix4x4_Push(nullptr);
        GetMatrix(&g_modelDrawBaseMatrix);
        IncludeNodeBounds(root);
        Matrix4x4_Pop(1);
    }
    return boundsStarted;
}

int32_t MT5_GetSubtreeBounds(Mt5Object *root, Vector3 *minimum, Vector3 *maximum) {
    Mt5Object *sibling;
    boundsStarted = 0;
    if (root) {
        boundsMinimum = minimum;
        boundsMaximum = maximum;
        sibling = root->sibling;
        root->sibling = nullptr;
        Matrix4x4_Push(nullptr);
        IncludeNodeBounds(root);
        Matrix4x4_Pop(1);
        root->sibling = sibling;
    }
    return boundsStarted;
}

#undef MT5_APPLY_LOCAL_TRANSFORM
#endif

static bool QueryNodeMatrix(Matrix4x4 *output, Mt5Object *root, Mt5Object *node) {
    if (root->sibling)
        Matrix4x4_Push(nullptr);
    if (root->transform) {
#if SHENMUE_IS_S1
        RestoreWorkMatrix();
#else
        LoadMatrix(&g_modelQueryBaseMatrix);
#endif
        Matrix4x4_Multiply(root->transform);
    } else {
        const Vector3 *vector = &root->position;
#if defined(SHENMUE_S1_SHC)
        Matrix4x4_preTranslate(vector->x, vector->y, vector->z);
#else
        njTranslate(nullptr, vector->x, vector->y, vector->z);
#endif
        Matrix4x4_RotateAroundZ_Wrapper(root->rotation.z);
        Matrix4x4_RotateAroundY_Wrapper(root->rotation.y);
        Matrix4x4_RotateAroundX_Wrapper(root->rotation.x);
        vector = &root->scale;
        Matrix4x4_Scale(vector->x, vector->y, vector->z);
    }
    GetMatrix(output);
    if (root == node) {
        if (root->sibling)
            Matrix4x4_Pop(1);
        return true;
    }
    if (root->child) {
        if (QueryNodeMatrix(output, root->child, node) == 1) {
            if (root->sibling)
                Matrix4x4_Pop(1);
            return true;
        }
    }
    if (root->sibling) {
        Matrix4x4_Pop(1);
        if (QueryNodeMatrix(output, root->sibling, node) == 1)
            return true;
    }
    return false;
}

void MT5_GetNodeMatrix(Matrix4x4 *output, Mt5Object *root, Mt5Object *node) {
    Matrix4x4_Push(nullptr);
#if SHENMUE_IS_S1
    SaveWorkMatrix();
#else
    GetMatrix(&g_modelQueryBaseMatrix);
#endif
    QueryNodeMatrix(output, root, node);
    Matrix4x4_Pop(1);
}

#if SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include "s1/character_models_retail_dc.h"
#endif
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1

static uint32_t g_mt5Slots[MT5_SLOT_COUNT];

void MT5_ClearSlots(void) {
    int32_t i;
    for (i = 0; i < MT5_SLOT_COUNT; ++i)
        g_mt5Slots[i] = 0;
}

int32_t MT5_AddSlot(uint32_t entry) {
    int32_t i;
    for (i = 0; i < MT5_SLOT_COUNT; ++i) {
        if (!g_mt5Slots[i]) {
            g_mt5Slots[i] = entry;
            return 1;
        }
    }
    return 0;
}

int32_t MT5_RemoveSlot(uint32_t entry) {
    int32_t i;
    for (i = 0; i < MT5_SLOT_COUNT; ++i) {
        if (g_mt5Slots[i] == entry) {
            g_mt5Slots[i] = 0;
            return 1;
        }
    }
    return 0;
}

static void MT5_RebaseMovedNodes(Mt5Object *node, uintptr_t delta) {
    if (node->parent)
        node->parent = (Mt5Object *)((uintptr_t)node->parent + delta);

    if (node->mesh) {
        BuiltInModel *model = (BuiltInModel *)((uintptr_t)node->mesh - delta);
        node->mesh = model;
        model->vertices = (BuiltInModelVertex *)((uintptr_t)model->vertices + delta);
        model->polygons = (uint16_t *)((uintptr_t)model->polygons - delta);
    }
    if (node->child) {
        node->child = (Mt5Object *)((uintptr_t)node->child + delta);
        MT5_RebaseMovedNodes(node->child, delta);
    }
    if (node->sibling) {
        node->sibling = (Mt5Object *)((uintptr_t)node->sibling + delta);
        MT5_RebaseMovedNodes(node->sibling, delta);
    }
}

void MT5_RebaseMovedHierarchy(const Mt5Object *oldRoot, Mt5Object *newRoot) {
    MT5_RebaseMovedNodes(newRoot, (uintptr_t)newRoot - (uintptr_t)oldRoot);
}

#endif
#if SHENMUE_IS_S1

#include "s1/scene_memory_dc.h"
#include "s1/task/pack_retail_dc.h"
#include <string.h>
int strcasecmp(const char *, const char *);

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
        while (PACK_CopyDirectoryName(pack, 0, names[count]) && count < 128)
            ++count;
    }
    if (count) {
        const uint32_t bytes = ((uint32_t)(count)) * sizeof(PersistentCharacterModel);
        models = ((PersistentCharacterModel *)(AllocateSceneTransient(bytes)));
        if (models) {
            int32_t index;
            int32_t nodeId;
            PersistentCharacterModel *persistent;
            Mt5Object *node = ((Mt5Object *)(&PACK_CopyDirectoryName));
            for (index = 0; index < count; ++index) {
                const char *tail;
                PersistentCharacterModel *model;
                char *const filename = names[index];
                PackModel *const source = PACK_FindCharacterModel(pack, filename);
                model = &(models[index]);
                *((PackModel *)(model)) = *source;
                model->model.textureCount = 0;
                HLib_FreeTaskDataDefault(((TaskData *)(source)));
                strcpy(models[index].filename, filename);
                strcat(model->filename, ".MT5");
                tail = filename + strlen(filename) - 2;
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
    } else {
        models = nullptr;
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

#endif
