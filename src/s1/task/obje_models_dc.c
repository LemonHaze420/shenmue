#include "shenmue_dc.h"
#include "s1/task/obje_render_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/map_frustum_dc.h"
#if SHENMUE_IS_S1
#include "platform/dc/model_render_dc.h"
#endif

#if SHENMUE_IS_S1
static int32_t TestClipRecord(const DynamicMapClipRecord *record, bool alwaysVisible) {
    Vector3 view;
    float depth;
    float farthest;
    float horizontal;
    float vertical;
    if (!alwaysVisible && (record->category == 0 || record->category == 4))
        return MT5_IsSphereWithinDistance(&record->position, record->radius, g_modelClipParameters.primaryDistance);

    Matrix4x4_TransformPoint(&record->position, &view);
    depth = -view.z;
    farthest = depth + record->radius;
    if ((alwaysVisible || record->category != 12) && farthest < 0.0f)
        return 0;
    if (!alwaysVisible && record->category == 8 && depth - record->radius > g_modelClipParameters.secondaryDistance)
        return 0;
    if (!alwaysVisible && record->category == 12 &&
        (depth - record->radius > g_modelClipParameters.primaryDistance || g_modelClipParameters.secondaryDistance > farthest))
        return 0;
    horizontal = g_modelClipParameters.horizontalTangent * farthest + record->radius;
    if (view.x > horizontal || !(view.x > -horizontal))
        return 0;
    vertical = g_modelClipParameters.verticalTangent * farthest + record->radius;
    return view.y > vertical || !(view.y > -vertical) ? 0 : 1;
}
#else
static int32_t TestClipRecord(const DynamicMapClipRecord *record, bool alwaysVisible) {
    Vector3 view;
    float depth;
    float farthest;
    float horizontal;
    float vertical;
    if (!alwaysVisible && (record->category == 0 || record->category == 4))
        return MT5_TestPrimaryClipSphere(&record->position, record->radius);

    Matrix4x4_TransformPoint(&record->position, &view);
    depth = -view.z;
    farthest = depth + record->radius;
    if (alwaysVisible || record->category != 12) {
        if (farthest < 0.0f)
            return 0;
    }
    if (!alwaysVisible && record->category == 8 && depth - record->radius > g_modelClipParameters.y)
        return 0;
    if (!alwaysVisible && record->category == 12 && (depth - record->radius > g_modelClipParameters.x || g_modelClipParameters.y > farthest))
        return 0;
    horizontal = g_modelClipParameters.z * farthest + record->radius;
    if (view.x > horizontal || !(view.x > -horizontal))
        return 0;
    vertical = g_modelClipParameters.w * farthest + record->radius;
    return view.y > vertical || !(view.y > -vertical) ? 0 : 1;
}

#endif

static void ApplyMapNodeTransform(const Mt5Object *node) {
    TranslateCurrent(node->position.x, node->position.y, node->position.z);
    if (node->rotation.z)
        RotateCurrentZ(node->rotation.z);
    if (node->rotation.y)
        RotateCurrentY(node->rotation.y);
    if (node->rotation.x)
        RotateCurrentX(node->rotation.x);
    if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f)
        ScaleCurrent(node->scale.x, node->scale.y, node->scale.z);
}

#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
static int32_t TestViewOcclusion(const DynamicMapClipRecord *record) {
    Vector3 view;
    Matrix4x4_TransformPoint(&record->position, &view);
    view.z = -view.z;
    return COLS_TestViewOcclusionSphere(&view, record->radius);
}
#endif

static void DrawMapNodeMesh(Mt5Object *node, const DynamicMapClipRecord *record) {
    SetModelScale(record->maxScale);
    if (node->attachment)
        DrawBuiltInModelWithContext(node->mesh, node->attachment);
    else
        DrawBuiltInModel(node->mesh);
}

static void DrawMapNodeTree(Mt5Object *node, int32_t occlusion) {
    if (node->sibling)
        Matrix4x4_Push(nullptr);
    ApplyMapNodeTransform(node);
    if (node->mesh) {
        g_activeClipRecord = g_clipRecords + g_clipRecordCount;
        if (g_activeClipRecord->category != 255 && TestClipRecord(g_activeClipRecord, false) &&
            (!occlusion || COLS_TestWorldOcclusionSphere(&g_activeClipRecord->position, g_activeClipRecord->radius)))
            DrawMapNodeMesh(node, g_activeClipRecord);
        ++g_clipRecordCount;
    }
    if (node->child)
        DrawMapNodeTree(node->child, occlusion);
    if (node->sibling) {
        Matrix4x4_Pop(1);
        DrawMapNodeTree(node->sibling, occlusion);
    }
}

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
static void DrawClipRecordBatch(DynamicMapClipRecord *const *records, int32_t count, bool occlusion, bool alwaysVisible) {
    do {
        Mt5Object *node;
        DynamicMapClipRecord *const record = *records++;
        node = &(*record->node);
        LoadMatrix(&g_mapClipBaseMatrix);
        if (node->mesh) {
            ApplyMapNodeTransform(node);
            if (TestClipRecord(record, alwaysVisible) &&
                (!occlusion || record->category == 4 ||
#if SHENMUE_IS_S1
                    TestViewOcclusion(record)
#else
                    COLS_TestWorldOcclusionSphere(&record->position, record->radius)
#endif
                        ))
                DrawMapNodeMesh(&((*node)), record);
        }
    } while (--count);
    LoadMatrix(&g_mapClipBaseMatrix);
}

#if SHENMUE_IS_S1

static void DrawAlphaClipRecordBatch(DynamicMapClipRecord *const *records, int32_t count, bool alwaysVisible, float opacity) {
    do {
        Mt5Object *node;
        DynamicMapClipRecord *const record = *records++;
        node = &(*record->node);
        LoadMatrix(&g_mapAlphaClipBaseMatrix);
        if (node->mesh) {
            ApplyMapNodeTransform(node);
            if (TestClipRecord(record, alwaysVisible) && (alwaysVisible || record->category == 4 || TestViewOcclusion(record))) {
                SetModelScale(record->maxScale);
                if (node->attachment)
                    g_modelVertexColours = ((const uint32_t *)(node->attachment));
                DrawBuiltInModelAlpha(node->mesh, opacity);
            }
        }
    } while (--count);
    LoadMatrix(&g_mapAlphaClipBaseMatrix);
}
#endif
#endif

void OBJE_DrawMapModel(Mt5Object *model, int32_t slot) {
    DynamicMapEntry *entry;
    if (!model)
        return;
    g_clipRecordCount = 0;
    g_clipRecords = DYNM_GetClipRecords(((int16_t)(slot)));
    entry = &(g_dynamicMapSlots[slot]);
    Matrix4x4_Push(nullptr);
    if (entry->position.x != 0.0f || entry->position.y != 0.0f || entry->position.z != 0.0f || entry->yaw) {
        TranslateCurrent(entry->position.x, entry->position.y, entry->position.z);
        RotateCurrentY(entry->yaw);
    }
    DrawMapNodeTree(model, COLS_GetMapOccluderCount() && entry->occlusionEnabled);
    Matrix4x4_Pop(1);
}

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
void MT5_DrawClipRecords(DynamicMapClipRecord *const *records, int32_t count) {
    DrawClipRecordBatch(records, count, false, false);
}

void MT5_DrawOccludedClipRecords(DynamicMapClipRecord *const *records, int32_t count) {
    DrawClipRecordBatch(records, count, true, false);
}

void MT5_DrawAlwaysVisibleClipRecords(DynamicMapClipRecord *const *records, int32_t count) {
    DrawClipRecordBatch(records, count, false, true);
}

#if SHENMUE_IS_S1

void MT5_DrawAlphaClipRecords(DynamicMapClipRecord *const *records, int32_t count, float opacity) {
    DrawAlphaClipRecordBatch(records, count, false, opacity);
}

void MT5_DrawAlwaysVisibleAlphaClipRecords(DynamicMapClipRecord *const *records, int32_t count, float opacity) {
    DrawAlphaClipRecordBatch(records, count, true, opacity);
}
#endif
#endif

#endif
