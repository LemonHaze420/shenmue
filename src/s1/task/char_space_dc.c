#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#pragma section ALIGN32
Matrix4x4 g_characterTransformScratch = SHEN_ZERO;
#pragma section

#if SHENMUE_IS_DEMO
typedef CharacterNodePrefix CharacterSpaceNode;
#else
typedef CharacterNode CharacterSpaceNode;
#endif

void CHAR_RotateHierarchyXYZ(int32_t x, int32_t y, int32_t z) {
    Matrix4x4_SetViewMatrixFromEuler(x, y, z);
}

void WorldToMatrixLocalPoint(const Matrix4x4 *matrix, Vector3 *point) {
    volatile float y;
    volatile float z;
    Vector4 local;
    Matrix4x4 transform;
    Vector3 world;
    volatile float x;
    transform = *matrix;
    world = *point;

    x = -transform.rows[3].x;
    x = x + world.x;
    y = -transform.rows[3].y;
    y = y + world.y;
    z = -transform.rows[3].z;
    z = z + world.z;
    local.x = x;
    local.y = y;
    local.z = z;
    local.w = 0.0f;
    point->z = InnerProduct4(&local, &transform.rows[2]);
    point->y = InnerProduct4(&local, &transform.rows[1]);
    point->x = InnerProduct4(&local, &transform.rows[0]);
}

void TransformCharacterHierarchyZYX(const CharacterSpaceNode *node) {
#if SHENMUE_IS_DEMO
    Vector3 *position;
#endif
#if SHENMUE_IS_DEMO
    Vector3i *rotation;
#else
    const Vector3 *position;
    const Vector3i *rotation;
#endif
#if SHENMUE_IS_DEMO
    if (node->transformLink)
        TransformCharacterHierarchyZYX(node->transformLink);
    position = &(node->localPosition);
    rotation = &(node->localRotation);
#else
    if (node->child)
        TransformCharacterHierarchyZYX(node->child);
    position = &(node->position);
    rotation = &(node->rotation);
#endif
    TranslateVector(&(*position));
    CHAR_RotateHierarchyXYZ(rotation->x, rotation->y, rotation->z);
}

void GetPositionForEntity_Vector3(const CharacterSpaceNode *node, Vector3 *position) {
#if SHENMUE_IS_DEMO
    Vector3 *local;
#endif
    Vector3 world;
#if SHENMUE_IS_DEMO
    const CharacterSpaceNode *const parent = node->transformLink;
    local = &(node->localPosition);
#else
    const CharacterSpaceNode *const parent = node->child;
    const Vector3 *local = &(node->position);
#endif
    if (!parent) {
        position->z = local->z;
        position->y = local->y;
        position->x = local->x;
        return;
    }
    GetMatrix(&g_characterTransformScratch);
    njUnitMatrix(nullptr);
    TransformCharacterHierarchyZYX(node);

    GetTranslation(&world);
    LoadMatrix(&g_characterTransformScratch);
    position->z = world.z;
    position->y = world.y;
    position->x = world.x;
}

void WorldToEntityLocalPoint(const CharacterSpaceNode *node, Vector3 *point) {
    Matrix4x4 transform;
    GetMatrix(&g_characterTransformScratch);
    njUnitMatrix(nullptr);
    TransformCharacterHierarchyZYX(node);

    GetMatrix(&transform);
    LoadMatrix(&g_characterTransformScratch);
    WorldToMatrixLocalPoint(&transform, point);
}

void SetPositionForEntity(CharacterSpaceNode *node, const Vector3 *position) {
#if SHENMUE_IS_DEMO
    Vector3 *local;
#endif
    Matrix4x4 transform;
    Vector3 converted;
#if SHENMUE_IS_DEMO
    const CharacterSpaceNode *const parent = node->transformLink;
    local = &(node->localPosition);
#else
    const CharacterSpaceNode *const parent = node->child;
    Vector3 *local = &(node->position);
#endif
    if (!parent) {
        local->x = position->x;
        local->y = position->y;
        local->z = position->z;
        return;
    }
    GetMatrix(&g_characterTransformScratch);
    njUnitMatrix(nullptr);
    TransformCharacterHierarchyZYX(parent);

    GetMatrix(&transform);
    LoadMatrix(&g_characterTransformScratch);
    converted = *position;
    WorldToMatrixLocalPoint(&transform, &converted);
    local->z = converted.z;
    local->y = converted.y;
    local->x = converted.x;
}

#if SHENMUE_IS_DEMO
void LocalToEntityWorldPoint(const CharacterNodePrefix *node, Vector3 *point) {
#else
void LocalToEntityWorldPoint(const CharacterNode *node, Vector3 *point) {
#endif
    GetMatrix(&g_characterTransformScratch);
    njUnitMatrix(nullptr);
    TransformCharacterHierarchyZYX(node);
    Matrix4x4_TransformPoint(point, point);
    LoadMatrix(&g_characterTransformScratch);
}

void CHAR_LocalToWorldPoint(Character *character, const Vector3 *local, Vector3 *world) {
#if SHENMUE_IS_DEMO
    CharacterNodePrefix *node;
#else
    CharacterNode *node;
#endif
    *world = *local;
#if SHENMUE_IS_DEMO
    node = CHAR_GetTransformNode(character);
    if (node->transformLink)
        LocalToEntityWorldPoint(node->transformLink, world);
#else
    node = CHAR_GetTransformNode(character);
    if (node->child)
        LocalToEntityWorldPoint(node->child, world);
#endif
}

void CHAR_WorldToLocalPoint(Character *character, const Vector3 *world, Vector3 *local) 
#if SHENMUE_IS_S1
{
    CharacterNode *node;
    const float *source = &world->x;
    local->x = *source++;
    local->y = *source++;
    local->z = *source;
    node = (character->entity).node.child;
    if (node == (CharacterNode *)0x0) {
        return;
    }
    WorldToEntityLocalPoint(node,local);
}
#else
{
    CharacterNodePrefix *node;
    *local = *world;
    node = CHAR_GetTransformNode(character);
    if (node->transformLink)
        WorldToEntityLocalPoint(node->transformLink, local);
}
#endif

#if SHENMUE_IS_S1

void RotateCharacterHierarchyXYZ(const CharacterNode *node) {
    if (node->child)
        RotateCharacterHierarchyXYZ(node->child);
    CHAR_RotateHierarchyXYZ(node->rotation.x, node->rotation.y, node->rotation.z);
}

void WorldToEntityLocalVector(const CharacterNode *node, Vector3 *vector) {
    Matrix4x4 rotation;
    Vector3 world;
    Vector4 input;
    Vector3 local;
    int32_t axis;
    GetMatrix(&g_characterTransformScratch);
    njUnitMatrix(nullptr);
    RotateCharacterHierarchyXYZ(node);

    GetMatrix(&rotation);
    LoadMatrix(&g_characterTransformScratch);
    world = *vector;
    input.x = world.x;
    input.y = world.y;
    input.z = world.z;
    input.w = 0.0f;

    for (axis = 0; axis < 3; ++axis)
        (&(local).x)[axis] = InnerProduct4(&rotation.rows[axis], &input);
    vector->z = local.z;
    vector->y = local.y;
    vector->x = local.x;
}

#endif

#endif
