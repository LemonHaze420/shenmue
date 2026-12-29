#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/startup_assets_dc.h"
#include "s1/shadow_volume_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/mt5_types_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/chrd_base_dc.h"
#include "s1/chrd_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/motion_model_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/lighting_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/came_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/ninja_dc.h"
#include <stdio.h>
#include <string.h>

int32_t g_moveShadowFileCount = 0;
SHEN_ARRAY(MoveShadowFileEntry, 8, g_moveShadowFiles) = SHEN_ZERO;
ShadowCaster *g_shadowCasters = nullptr;
ShadowCaster *g_armShadowCasters = nullptr;
void *g_shadowMeshData = nullptr;
SHEN_ARRAY(ShadowModelCacheEntry, 10, g_shadowModelCache) = SHEN_ZERO;
int32_t g_shadowModelCacheCount = 0;
uint32_t g_defaultLightMask = 0;
float g_defaultLightRadius = 0.0f;
MoveShadowSettings g_moveShadow = SHEN_ZERO;
float g_shadowBlackness = 0.0f;
int32_t g_shadowFlag = 0;
float g_shadowRange = 0.0f;
int32_t g_projectedShadowsEnabled = 1;
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/shadow_volume_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/lighting_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#endif

void BuildShadowCasterVB(Mt5Object *model, ShadowCaster *caster) {
    for (;;) {
        int32_t index;
        Mt5Object *node;
        const Vector3 *const source = ((const Vector3 *)(caster->sourceVertices));
        Vector3 *const vertices = ((Vector3 *)(caster->volume.vertices));
        const Vector3 *const normals = ((const Vector3 *)(caster->sourceNormals));
        ShadowFace *const faces = ((ShadowFace *)(caster->volume.faces));
        node = shenGetNodeByChildIdx(model, caster->nodeId);
        if (node)
            LoadMatrix(node->transform);
        for (index = 0; index < caster->volume.vertexCount; ++index)
            Matrix4x4_TransformPoint(&source[index], &vertices[index]);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
        { int32_t index = 0;
for (; index < caster->volume.faceCount; ++index)
            Matrix4x4_Transform(&normals[index], &faces[index].normal);
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
        for (index = 0; index < caster->volume.faceCount; ++index)
            Matrix4x4_Transform(&normals[index], &faces[index].normal);
#endif
        LoadMatrix(g_matrixStack.top.stack - 1);
        g_shadowCasterList[0] = &caster->volume;
        DrawShadowVolumes(g_shadowCasterList, &g_moveShadow);
        if (caster->child)
            BuildShadowCasterVB(model, ((ShadowCaster *)(caster->child)));
        caster = ((ShadowCaster *)(caster->sibling));
        if (!caster)
            return;
    }
}

void UpdateStencilShadowVolumesForParts(const Vector3 *worldPosition, void *model, void *unused, Character *lightOverride) {
    uint32_t mask;
    float radius;
    uint32_t index;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    if (!g_projectedShadowsEnabled)
        return;
#endif
    g_moveShadow.flags &= ~1U;
    mask = lightOverride ? lightOverride->lightMask : g_defaultLightMask;
    radius = lightOverride ? lightOverride->lightRadius : g_defaultLightRadius;
    for (index = 0; index < 32; ++index) {
        Vector3 direction;
        float upward;
        uint32_t type;
        if (!(mask & (1U << index)) || GetLightEnabled(index) != 1)
            continue;

        type = GetLightBaseType(index);
        if (type == 2) {
            GetLightDirection(index, &direction);
            njUnitVector(&direction);
            upward = direction.y;
            Matrix4x4_Transform(&direction, &direction);
            g_shadowLightDirection.x = -direction.x;
            g_shadowLightDirection.y = -direction.y;
            g_shadowLightDirection.z = -direction.z;
            g_moveShadow.flags &= ~1U;
        } else if (type == 3 || type == 4) {
            float distance;
            Vector3 point;
            GetLightPosition(index, &point);
            direction.x = point.x - worldPosition->x;
            direction.y = point.y - worldPosition->y;
            direction.z = point.z - worldPosition->z;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
            distance = direction.y * direction.y;
            distance = SHEN_FMA(direction.x, direction.x, distance);
            distance = SHEN_FMA(direction.z, direction.z, distance);
            distance = SHEN_SQRT(distance);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
            distance = SHEN_SQRT(SHEN_FMA(direction.z, direction.z, SHEN_FMA(direction.x, direction.x, direction.y * direction.y)));
#endif
            if (distance > radius)
                continue;
            njUnitVector(&direction);
            upward = direction.y;
            if (g_shadowFlag == 0) {
                Matrix4x4_Transform(&direction, &direction);
                g_shadowLightDirection = direction;
            } else {
                Matrix4x4_TransformPoint(&point, &point);
                g_shadowLightDirection = point;
                g_moveShadow.flags |= 1U;
            }
        } else {
            continue;
        }
        if (upward < 0.0f) {
            const float length = 1.8f / -upward;
            g_shadowLength = length > 50.0f ? 50.0f : length;
        } else {
            g_shadowLength = 50.0f;
        }
        Matrix4x4_Push(nullptr);
        BuildShadowCasterVB(((Mt5Object *)(model)), g_shadowCasters);
        Matrix4x4_Pop(1);
    }
}

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void DrawProjectedMotionShadow(const Vector3 *position, Mt5Object *model, Mt5Object *shadowModel, Character *character, float height, float direction) {
    Vector3 eye;
    uint32_t mask;
    float directionalOpacity;
    float maximumOpacity;
    uint32_t index;
    float opacity;
    if (!g_projectedShadowsEnabled || !shadowModel || direction == 0.0f)
        return;

    CAME_GetEyePosition(&eye);
    if (!(eye.y > height))
        return;
    {
ShadowPlane plane = {0};
    plane.point.x = 0.0f;
    plane.point.y = height + 0.012999999f;
    plane.point.z = 0.0f;
    plane.normal.x = 0.0f;
    plane.normal.y = 1.0f;
    plane.normal.z = 0.0f;
    if (model != shadowModel) {
        MOTN_ClearModelTransforms(shadowModel);
        MT5_CopyModelTransforms(model, shadowModel);
    }
    DisableLightingForShadow();
    mask = character ? character->lightMask : g_defaultLightMask;

    maximumOpacity = 0.54999995f;
    for (index = 0; index < 32; ++index) {
        if ((mask & (1U << index)) && GetLightEnabled(index) == 1 && GetLightBaseType(index) == 2) {
            float distance;
            Vector3 view;
            Matrix4x4_TransformPoint(position, &view);
            distance = CalculatePlanarMagnitude(view.x, view.z);
            if (distance < 0.0f)
                distance = 0.0f;
            directionalOpacity = maximumOpacity - (maximumOpacity * distance) / lightGetShadowRange();
            if (directionalOpacity < 0.0f)
                directionalOpacity = 0.0f;
            else if (directionalOpacity > maximumOpacity)
                directionalOpacity = maximumOpacity;
            break;
        }
    }
    opacity = direction;
    { uint32_t index = 0;
for (; index < 32; ++index) {
        Vector3 lightPoint;
        Vector3 vector;
        uint32_t type;
        Vector3 offset;
        if (!(mask & (1U << index)) || GetLightEnabled(index) != 1)
            continue;

        type = GetLightBaseType(index);
        if (type == 2) {
            GetLightDirection(index, &vector);
            lightPoint.x = position->x - vector.x;
            lightPoint.y = position->y - vector.y;
            lightPoint.z = position->z - vector.z;
            opacity = directionalOpacity;
        } else if (type == 3 || type == 4) {
            GetLightPosition(index, &lightPoint);
            if (direction == -1.0f) {
                float magnitude;
                float factor;
                vector.x = position->x - lightPoint.x;
                vector.y = position->y - lightPoint.y;
                vector.z = position->z - lightPoint.z;
                magnitude = vector.y * vector.y;
                {
    float fmaValue0 = magnitude;
    float fmaValue1 = vector.x;
    float fmaValue2 = vector.z;
    fmaValue0 = SHEN_FMA(fmaValue1, fmaValue1, fmaValue0);
    fmaValue0 = SHEN_FMA(fmaValue2, fmaValue2, fmaValue0);
    fmaValue0 = SHEN_SQRT(fmaValue0);
    magnitude = fmaValue0;
}
                vector.x /= magnitude;
                vector.y /= magnitude;
                vector.z /= magnitude;
                factor = 0.19999999f;
                opacity = -njInnerProduct(&plane.normal, &vector);
                opacity += factor;
                opacity -= factor / opacity;
                if (opacity < 0.0f)
                    opacity = 0.0f;
                else if (opacity > 1.0f)
                    opacity = 1.0f;
            }
        } else {
            opacity = 0.0f;
        }
        if (opacity == 0.0f)
            continue;
        Matrix4x4_Push(nullptr);
        ResetGraphicsWorkspace();
        offset.x = position->x - lightPoint.x;
        offset.y = position->y - lightPoint.y;
        offset.z = position->z - lightPoint.z;
        ApplyPlanarShadowProjection(&plane, &offset);
        MT5_DrawOrdinaryHierarchyTransparent(shadowModel, opacity);
        Matrix4x4_Pop(1);
    }
}
    RestoreLightingAfterShadow();

}
}

void DrawProjectedCharacterShadow(CharacterDrawCallback draw, const Vector3 *position, const Vector3i *rotation, const Vector3 *scale, void * unused,
    void *shadowModel, Character *character, float groundHeight, float direction) {
    Vector3 eye;
    bool scaled;
    float maxScale;
    uint32_t mask;
    uint32_t index;
    if (!g_projectedShadowsEnabled || !shadowModel || direction == 0.0f)
        return;

    CAME_GetEyePosition(&eye);
    if (!(eye.y > groundHeight))
        return;
    {
ShadowPlane plane = {0};
    plane.point.x = 0.0f;
    plane.point.y = groundHeight + 0.012999999f;
    plane.point.z = 0.0f;
    plane.normal.x = 0.0f;
    plane.normal.y = 1.0f;
    plane.normal.z = 0.0f;
    scaled = scale->x != 1.0f || scale->y != 1.0f || scale->z != 1.0f;
    maxScale = 1.0f;
    if (scaled) {
        maxScale = scale->x;
        if (scale->y > maxScale)
            maxScale = scale->y;
        if (scale->z > maxScale)
            maxScale = scale->z;
    }
    DisableLightingForShadow();
    mask = character ? character->lightMask : g_defaultLightMask;
    for (index = 0; index < 32; ++index) {
        Vector3 lightPoint;
        Vector3 vector;
        float opacity;
        uint32_t type;
        Vector3 offset;
        if (!(mask & (1U << index)) || GetLightEnabled(index) != 1)
            continue;

        opacity = direction;
        type = GetLightBaseType(index);
        if (type == 2) {
            GetLightDirection(index, &vector);
            lightPoint.x = position->x - vector.x;
            lightPoint.y = position->y - vector.y;
            lightPoint.z = position->z - vector.z;
            if (direction == -1.0f) {
                opacity = -njInnerProduct(&plane.normal, &vector);
                opacity -= 0.08f / opacity;
                if (opacity < 0.0f)
                    opacity = 0.0f;
                else if (opacity > 1.0f)
                    opacity = 1.0f;
            }
        } else if (type == 3 || type == 4) {
            GetLightPosition(index, &lightPoint);
            if (direction == -1.0f) {
                float magnitude;
                vector.x = position->x - lightPoint.x;
                vector.y = position->y - lightPoint.y;
                vector.z = position->z - lightPoint.z;
                magnitude = vector.y * vector.y;
                {
    float fmaValue0 = magnitude;
    float fmaValue1 = vector.x;
    float fmaValue2 = vector.z;
    fmaValue0 = SHEN_FMA(fmaValue1, fmaValue1, fmaValue0);
    fmaValue0 = SHEN_FMA(fmaValue2, fmaValue2, fmaValue0);
    fmaValue0 = SHEN_SQRT(fmaValue0);
    magnitude = fmaValue0;
}
                vector.x /= magnitude;
                vector.y /= magnitude;
                vector.z /= magnitude;
                opacity = -njInnerProduct(&plane.normal, &vector);
                opacity -= 0.08f / opacity;
                if (opacity < 0.0f)
                    opacity = 0.0f;
                else if (opacity > 1.0f)
                    opacity = 1.0f;
            }
        } else {
            opacity = 0.0f;
        }
        if (opacity == 0.0f)
            continue;
        Matrix4x4_Push(nullptr);
        ResetGraphicsWorkspace();
        offset.x = position->x - lightPoint.x;
        offset.y = position->y - lightPoint.y;
        offset.z = position->z - lightPoint.z;
        ApplyPlanarShadowProjection(&plane, &offset);
        njTranslate(nullptr, position->x, position->y, position->z);
        if (rotation->z)
            njRotateZ(nullptr, rotation->z);
        if (rotation->y)
            njRotateY(nullptr, rotation->y);
        if (rotation->x)
            njRotateX(nullptr, rotation->x);
        if (scaled)
            njScale(nullptr, scale->x, scale->y, scale->z);
        SetModelScale(maxScale);
        draw(shadowModel, opacity);
        Matrix4x4_Pop(1);
    }
    RestoreLightingAfterShadow();

}
}

void DrawProjectedBuiltInShadow(
    const Vector3 *position, const Vector3i *rotation, const Vector3 *scale, BuiltInModel *model, Character *character, float groundHeight) {
    Vector3 eye;
    bool scaled;
    float maxScale;
    uint32_t mask;
    uint32_t index;
    if (!g_projectedShadowsEnabled || !model)
        return;

    CAME_GetEyePosition(&eye);
    if (!(eye.y > groundHeight))
        return;
    {
ShadowPlane plane = {0};
    plane.point.x = 0.0f;
    plane.point.y = groundHeight + 0.012999999f;
    plane.point.z = 0.0f;
    plane.normal.x = 0.0f;
    plane.normal.y = 1.0f;
    plane.normal.z = 0.0f;
    scaled = scale->x != 1.0f || scale->y != 1.0f || scale->z != 1.0f;
    maxScale = 1.0f;
    if (scaled) {
        maxScale = scale->x;
        if (scale->y > maxScale)
            maxScale = scale->y;
        if (scale->z > maxScale)
            maxScale = scale->z;
    }
    mask = character ? character->lightMask : g_defaultLightMask;
    for (index = 0; index < 32; ++index) {
        Vector3 lightPoint;
        Vector3 vector;
        float opacity;
        uint32_t type;
        Vector3 offset;
        if (!(mask & (1U << index)) || GetLightEnabled(index) != 1)
            continue;

        type = GetLightBaseType(index);
        if (type == 2) {
            GetLightDirection(index, &vector);
            lightPoint.x = position->x - vector.x;
            lightPoint.y = position->y - vector.y;
            lightPoint.z = position->z - vector.z;
        } else if (type == 3 || type == 4) {
            float magnitude;
            GetLightPosition(index, &lightPoint);
            vector.x = position->x - lightPoint.x;
            vector.y = position->y - lightPoint.y;
            vector.z = position->z - lightPoint.z;
            magnitude = vector.y * vector.y;
            {
    float fmaValue0 = magnitude;
    float fmaValue1 = vector.x;
    float fmaValue2 = vector.z;
    fmaValue0 = SHEN_FMA(fmaValue1, fmaValue1, fmaValue0);
    fmaValue0 = SHEN_FMA(fmaValue2, fmaValue2, fmaValue0);
    fmaValue0 = SHEN_SQRT(fmaValue0);
    magnitude = fmaValue0;
}
            vector.x /= magnitude;
            vector.y /= magnitude;
            vector.z /= magnitude;
        } else {
            continue;
        }
        opacity = -njInnerProduct(&plane.normal, &vector);
        opacity -= 0.08f / opacity;
        if (opacity < 0.0f)
            opacity = 0.0f;
        else if (opacity > 1.0f)
            opacity = 1.0f;
        if (opacity == 0.0f)
            continue;
        Matrix4x4_Push(nullptr);
        ResetGraphicsWorkspace();
        offset.x = position->x - lightPoint.x;
        offset.y = position->y - lightPoint.y;
        offset.z = position->z - lightPoint.z;
        ApplyPlanarShadowProjection(&plane, &offset);
        njTranslate(nullptr, position->x, position->y, position->z);
        if (rotation->z)
            njRotateZ(nullptr, rotation->z);
        if (rotation->y)
            njRotateY(nullptr, rotation->y);
        if (rotation->x)
            njRotateX(nullptr, rotation->x);
        if (scaled)
            njScale(nullptr, scale->x, scale->y, scale->z);
        SetModelScale(maxScale);
        if (opacity == 1.0f)
            DrawBuiltInModel(model);
        else
            DrawBuiltInModelAlpha(model, opacity);
        Matrix4x4_Pop(1);
    }

}
}

void lightSetShadowRange(float range) {
    if (0.1f > range)
        range = 0.1f;
    g_shadowRange = range;
}

float lightGetShadowRange() noexcept {
    return g_shadowRange;
}

void InitializeMapShadowRange(void *chunk) {
    g_shadowRange = chunk ? ((const float *)(chunk))[2] : 14.0f;
}

void InitializeMapModifierVolumes() {
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    void * scratch;

    kmUseAnotherModifier(MAPINFO_FindNativeChunk(&MAPINFO_MVTR, control->mapInfo) != nullptr);
    scratch = HLib_AllocHeapMemBlock(kShadowWorkspaceBytes, TASK_MVSW);
    g_moveShadow.flags = 0;
    g_moveShadow.vertexCapacity = 1000;
    g_moveShadow.edgeCapacity = 1000;
    g_moveShadow.faceCapacity = 1000;
    lightSetShadowBlackness(0.5f);
    g_shadowFlag = 0;
    SetupShadowVB(scratch, &g_moveShadow);
}

void InitializeCharacterShadowState() {
    g_defaultLightMask = 15;
    g_defaultLightRadius = 10.0f;
    g_shadowModelCacheCount = 0;
    {
        ShadowModelCacheEntry *entry;
        for (entry = &g_shadowModelCache[0]; entry != &g_shadowModelCache[0] + sizeof(g_shadowModelCache) / sizeof(g_shadowModelCache[0]); ++entry) {
            (*entry).model = nullptr;
            memset((*entry).name, 0, sizeof((*entry).name));
        }
    }
}

static ShadowCaster *LoadShadowCasters(const char *name) {
    MoveShadowFile *file;
    int32_t count;
    int32_t slot;
    char directory[16];
    char filename[16];
    sprintf(directory, "/model/object/");
    sprintf(filename, "%s.MVS", name);
    file = nullptr;
    count = g_moveShadowFileCount;
    if (count > 8)
        count = 8;
    slot = 0;
    for (; slot < count; ++slot) {
        if (!strcmp(g_moveShadowFiles[slot].name, filename))
            file = g_moveShadowFiles[slot].file;
    }
    if (!file) {
        const char first = ((char)(g_moveShadowFileCount / 10 + '0'));
        const char second = ((char)(g_moveShadowFileCount % 10 + '0'));
        file = ((MoveShadowFile *)(ReadLooseFile(directory, filename, make_shen_name('M', 'V', first, second))));
        (((TaskData *)(file)) - 1)->alignment |= 1;
        if (slot < 8) {
            g_moveShadowFiles[slot].file = file;
            strcpy(g_moveShadowFiles[slot].name, filename);
        }
        ++g_moveShadowFileCount;
    }
    if (!file->relocated) {
        file->root += ((uintptr_t)(file));
        RelocateShadowCasters(((ShadowCaster *)(file->root)), ((SHEN_BYTE *)(file)));
        file->relocated = 1;
    }
    return ((ShadowCaster *)(file->root));
}

static void PrepareShadowMeshTree(Mt5RuntimeNode *node) {
    if (node->sceneBindingOffset)
        PrepareUntexturedModel(((void *)(node->sceneBindingOffset)), nullptr, nullptr);
    if (node->childOffset)
        PrepareShadowMeshTree(((Mt5RuntimeNode *)(node->childOffset)));
    if (node->siblingOffset)
        PrepareShadowMeshTree(((Mt5RuntimeNode *)(node->siblingOffset)));
    node->attachmentOffset = 0;
}

void SetupMoveShadow() {
    g_moveShadowFileCount = 0;
    g_shadowCasters = LoadShadowCasters("SYD_MUNE");
    g_armShadowCasters = LoadShadowCasters("SYD_HIJI");
}

void LoadShadowMesh() {
    Mt5RuntimeNode *root;
    SHEN_BYTE *const data = ((SHEN_BYTE *)(ReadLooseFile("/model/chara", "SYD_S.MT5", SHEN_NAME4('S', 'H', 'D', 'S'))));
    SHEN_BYTE *cursor;
    uint32_t * allocation;

    (((TaskData *)(data)) - 1)->alignment |= 1;
    cursor = data;
    {
SHEN_BYTE *textureData = nullptr;
    root = nullptr;
    for (;;) {
        const uint32_t *const chunk = ((const uint32_t *)(cursor));
        if (chunk[0] == SHEN_NAME4('H', 'R', 'C', 'M')) {
            root = ((Mt5RuntimeNode *)(data + chunk[2]));
        } else if (chunk[0] == SHEN_NAME4('T', 'E', 'X', 'D')) {
            textureData = cursor;
        } else if (chunk[0] == SHEN_NAME4('P', 'T', 'R', 'L')) {
            uint32_t index;
            for (index = 0; index < chunk[2]; ++index) {
                uint32_t *const pointer = ((uint32_t *)(data + chunk[index + 3]));
                if (*pointer)
                    *pointer += ((uintptr_t)(data));
            }
            break;
        }
        cursor += chunk[1];
    }
    PrepareShadowMeshTree(root);
    if (textureData)
        HLib_ShrinkMemBlock(data, textureData - data);
    allocation = ((uint32_t *)(HLib_AllocHeapMemBlock(16, TASK_MAI)));
    allocation[0] = ((uintptr_t)(data));
    allocation[1] = ((uintptr_t)(root));
    allocation[2] = 0;
    allocation[3] = 0;
    g_shadowMeshData = root;

}
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "s1/task/char_hand_dc.h"
#include "s1/model_types_dc.h"
#include "common/matrix_stack_dc.h"
#include "s1/hand_shadow_dc.inc"
#endif
