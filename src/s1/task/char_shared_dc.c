#include "shenmue_dc.h"
#define ENUM_VALUE(type, name) name
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#if SHENMUE_IS_DEMO

void SetCharacterRenderOpacity(Character *character, float opacity) {
    if (character)
        character->renderOpacity = opacity;
}

#endif

#if SHENMUE_IS_DEMO
void ApplyEulerAnglesToNode(CharacterNodePrefix *node, const Vector3i *rotation) {
#else
void ApplyEulerAnglesToNode(CharacterNode *node, const Vector3i *rotation) {
#endif
    Matrix4x4 matrix;
    Vector3 position;
#if SHENMUE_IS_DEMO
    if (node->transformLink) {
        PushUnitMatrix();
        TransformCharacterHierarchyZYX(node->transformLink);
        Matrix4x4_preTranslate(node->localPosition.x, node->localPosition.y, node->localPosition.z);
#else
    if (node->child) {
        PushUnitMatrix();
        TransformCharacterHierarchyZYX(node->child);
        Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
#endif
        GetTranslation(&position);
        njInvertMatrix(nullptr);
        Matrix4x4_preTranslate(position.x, position.y, position.z);
        Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
        GetMatrix(&matrix);
        Matrix4x4_Pop(1);
#if SHENMUE_IS_DEMO
        Matrix4x4_ExtractEulerAngles(&matrix, &node->localRotation);
    } else {
        node->localRotation.x = rotation->x;
        node->localRotation.y = rotation->y;
        node->localRotation.z = rotation->z;
#else
        Matrix4x4_ExtractEulerAngles(&matrix, &node->rotation);
    } else {
        node->rotation.x = rotation->x;
        node->rotation.y = rotation->y;
        node->rotation.z = rotation->z;
#endif
    }
}

void CalculateAttachmentRelativeTransform(const Matrix4x4 *source, Vector3 *position, Vector3i *rotation) {
    Matrix4x4 result;
    Matrix4x4_Push(nullptr);
    LoadMatrix(source);
    njInvertMatrix(nullptr);
#if SHENMUE_IS_S1
    Matrix4x4_preTranslate(position->x, position->y, position->z);
#else
    njTranslate(nullptr, position->x, position->y, position->z);
#endif
#if SHENMUE_IS_S1
    CHAR_RotateHierarchyXYZ(rotation->x, rotation->y, rotation->z);
#else
    Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
#endif

    GetMatrix(&result);
    GetTranslation(position);
    Matrix4x4_Pop(1);
    Matrix4x4_ExtractEulerAngles(&result, rotation);
}

void CaptureAttachmentRelativeTransform(Character *character, FixedObjectWork *work, const Matrix4x4 *source) {
    Matrix4x4 result;
    PushUnitMatrix();
    TransformCharacterHierarchyZYX(CHAR_GetTransformNode(character));
    if (work->flags & 1U) {
        Matrix4x4_RotateAroundX_Wrapper(-work->offsetRotation.x);
        Matrix4x4_RotateAroundY_Wrapper(-work->offsetRotation.y);
        Matrix4x4_RotateAroundZ_Wrapper(-work->offsetRotation.z);
        Matrix4x4_preTranslate(-work->offsetPosition.x, -work->offsetPosition.y, -work->offsetPosition.z);
    }
    GetTranslation(&work->position);

    GetMatrix(&result);
    Matrix4x4_Pop(1);
    Matrix4x4_ExtractEulerAngles(&result, &work->rotation);
    CalculateAttachmentRelativeTransform(source, &work->position, &work->rotation);
}

void CalculateMatrixRotationFromParamsHelper(Character *target, Character *source, int32_t nodeId) {
    const Matrix4x4 *transform;
    Matrix4x4 matrix;
    FixedObjectWork *const work = ((FixedObjectWork *)(GetHeapMemoryForMODL(target, SHEN_NAME_VALUE(COMPONENT_FIXO))));
    if (MOTM_HasComponent(source)) {
        transform = GetTransformForFACE_ForSpecificChara(source, nodeId);
        if (transform) {
            work->state = 1;
            work->sourceNodeOrMatrix = ((uint32_t)(nodeId));
            work->owner = source;
            CaptureAttachmentRelativeTransform(target, work, transform);
            return;
        }
    }
    work->state = 3;
    work->owner = source;
    PushUnitMatrix();
    TransformCharacterHierarchyZYX(CHAR_GetTransformNode(source));
    GetMatrix(&matrix);
    Matrix4x4_Pop(1);
    CaptureAttachmentRelativeTransform(target, work, &matrix);
}

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/scen/scen_dc.h"
#include "s1/task/ctrl_dc.h"
#include <float.h>
#include "s1/motion_dc.h"

bool shenPushCharaAwayFromOtherChara(ScenarioContext *context, shen_name targetId, shen_name sourceId) {
    Vector3 targetSpine;
    Vector3 sourceSpine;
    Vector3 sourceExtremities[4];
    Vector3 position;
    float minimum;
    float separation;
    float displacement;
    uint32_t rangeIndex;
    uint16_t yaw;
    Character *target;
    Task *scenarioTask = context && context->task ? context->task->task : nullptr;
    if (!scenarioTask && g_mapControlTask && g_mapControlTask->task_data_ptr)
        scenarioTask = ((MapControlData *)(g_mapControlTask->task_data_ptr))->scenarioTask;
    memset(sourceExtremities, 0, sizeof(sourceExtremities));
    mtwkGetCharaBonePosition(CHID_Find(scenarioTask, SHEN_NAME_VALUE(sourceId)), 0x0c, &(sourceExtremities[0]));
    mtwkGetCharaBonePosition(CHID_Find(scenarioTask, SHEN_NAME_VALUE(sourceId)), 0x12, &(sourceExtremities[1]));
    mtwkGetCharaBonePosition(CHID_Find(scenarioTask, SHEN_NAME_VALUE(sourceId)), 0x1b, &(sourceExtremities[2]));
    mtwkGetCharaBonePosition(CHID_Find(scenarioTask, SHEN_NAME_VALUE(sourceId)), 0x22, &(sourceExtremities[3]));

    memset(&targetSpine, 0, sizeof(targetSpine));
    memset(&sourceSpine, 0, sizeof(sourceSpine));
    mtwkGetCharaBonePosition(CHID_Find(scenarioTask, SHEN_NAME_VALUE(targetId)), 2, &(targetSpine));
    mtwkGetCharaBonePosition(CHID_Find(scenarioTask, SHEN_NAME_VALUE(sourceId)), 2, &(sourceSpine));

    minimum = FLT_MAX;
    for (rangeIndex = 0; rangeIndex < sizeof(sourceExtremities) / sizeof((sourceExtremities)[0]); ++rangeIndex) {
        const float deltaX = targetSpine.x - (sourceExtremities)[rangeIndex].x;
        const float deltaZ = targetSpine.z - (sourceExtremities)[rangeIndex].z;
        const float distanceSquared = deltaX * deltaX + deltaZ * deltaZ;
        if (distanceSquared < minimum)
            minimum = distanceSquared;
    }
    separation = 0.29999998f;
    if (minimum >= separation)
        return false;

    yaw = ((uint16_t)(Shenmue_Atan2Fixed(targetSpine.x - sourceSpine.x, targetSpine.z - sourceSpine.z) + 0x8000U));
    displacement = separation - minimum;
    target = CHID_Find(scenarioTask, SHEN_NAME_VALUE(targetId));
    CHAR_GetPosition(target, &position);
    position.x += -sin_fixed16(((int16_t)(yaw))) * displacement;
    position.z += -sin_fixed16(fixed16_cosine_angle(yaw)) * displacement;
    CHAR_SetWorldPosition(target, &position);
    return true;
}

#endif
