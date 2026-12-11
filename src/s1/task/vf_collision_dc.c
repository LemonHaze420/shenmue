#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vf_collision_dc.h"
#include "s1/task/vf_contact_data_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include <mathf.h>
#include <string.h>

int32_t g_vfContactReactionCode = 0;

uint32_t vfGetActorMoveCategory(FightingMotionWorkPrefix *actor) {
    return actor->u10.cameraStateFlags & 0x100U ? kVfActorMoveCategories[actor->moveCategoryIndex] : 0;
}

void GetTransformAndTransformVector3(FightingMotionWorkPrefix *actor) {
    uint32_t index;
    for (index = 0; index < kVfCollisionProbeCount; ++index) {
        const VFContactVolumeRecord *volume = &(actor->contactVolumeRecords[index]);
        const Matrix4x4 *const transform = MOTN_GetNodeTransform(volume->node, actor->motion->previousNodes);
        Matrix4x4_Push(nullptr);
        LoadMatrix(transform);
        Matrix4x4_TransformPoint(&(volume->position), &(actor->contactProbePositions[index]));
        Matrix4x4_Pop(1);
    }
    {
VFCLTaskDataPrefix *const context = ((VFCLTaskDataPrefix *)(actor->game->collisionData));
    const Matrix4x4 *const transform = MOTN_GetNodeTransform(0, actor->motion->previousNodes);
    Matrix4x4_Push(nullptr);
    LoadMatrix(transform);
    Matrix4x4_TransformPoint(&(kVfContactRootOffset), &(context->previousContact[actor->slotIndex]));
    Matrix4x4_Pop(1);

}
}

void vfResetActorCombatRuntimeState(VFMADataPrefix *game, uint8_t index) {
    uint32_t probe;
    FightingMotionWorkPrefix *const actor = game->actors[index];
    actor->contactVolumeRecords = IMGM_GetSelectedModelName(actor->character) == kVfSpecialContactFighter ? kVfSpecialContactVolumes : kVfContactVolumes;
    GetTransformAndTransformVector3(actor);
    for (probe = 0; probe < kVfCollisionProbeCount; ++probe) {
        actor->contactProfileMasks[probe] = 0;
        actor->contactMetadataMasks[probe] = 0;
    }
    {
        float *history;
        for (history = &actor->contactShakeHistory[0]; history != &actor->contactShakeHistory[0] + sizeof(actor->contactShakeHistory) / sizeof(actor->contactShakeHistory[0]); ++history)
            *history = 0.0f;
    }
    actor->moveCategory = 0;
    actor->contactMetadataFilter = 0;
    actor->connectionMask = 0;
    actor->terrainCollisionFlags = 0;
    actor->previousTerrainCollisionFlags = 0;
    {
VFCLTaskDataPrefix *const context = ((VFCLTaskDataPrefix *)(game->collisionData));
    context->terrainOverlapFlags[index] = 0;
    context->ringContactFlags[index] = 0;

}
}

void VFCL_ResetContactProfile(FightingMotionWorkPrefix *actor) {
    actor->u18.contactProfileState = 0x9000;
}

uint8_t VFCL_PairIsInRange(VFCLTaskDataPrefix *context, uint8_t first, uint8_t second) {
    Vector3 *a;
    Vector3 *b;
    float x;
    float y;
    float z;
    VFMADataPrefix *const game = context->owner;
    if (!game->characters[first] || !game->characters[second] || !game->actors[first] || !game->actors[second])
        return 0;
    a = &(game->actors[first]->contactProbePositions[0]);
    b = &(game->actors[second]->contactProbePositions[0]);
    x = b->x - a->x;
    y = b->y - a->y;
    z = b->z - a->z;
    return SHEN_FMA(z, z, SHEN_FMA(x, x, y * y)) < 4.0f;
}

void VFCL_OffsetCachedNodeTransforms(FightingMotionWorkPrefix *actor, float x, float z) {
    MotionNodeRuntime *node = actor->motion->previousNodes;
    if (!node)
        return;
    for (; node->nodeId != -1; ++node) {
        node->transform->rows[3].x += x;
        node->transform->rows[3].z += z;
    }
}

MotionNodeRuntime *VFCL_GetCachedMotionNodes(MotionInformationPrefix *motion) {
    return motion->cachedNodes;
}

float VFCL_SweptProbeDistance(FightingMotionWorkPrefix *first, FightingMotionWorkPrefix *second, uint8_t a, uint8_t b) {
    Vector3 point;
    const Vector3 *previousA = &(first->previousContactProbePositions[a]);
    const Vector3 *previousB = &(second->previousContactProbePositions[b]);
    const Vector3 *currentA = &(first->contactProbePositions[a]);
    const Vector3 *currentB = &(second->contactProbePositions[b]);
    Vector3 previous = {0};
    previous.x = previousB->x - previousA->x;
    previous.y = previousB->y - previousA->y;
    previous.z = previousB->z - previousA->z;
    {
Vector3 current = {0};
    current.x = currentB->x - currentA->x;
    current.y = currentB->y - currentA->y;
    current.z = currentB->z - currentA->z;
    {
Vector3 delta = {0};
    delta.x = current.x - previous.x;
    delta.y = current.y - previous.y;
    delta.z = current.z - previous.z;
    {
float projection = -(previous.x * delta.x);
    projection -= previous.y * delta.y;
    projection -= previous.z * delta.z;
    point = previous;
    if (projection > 0.0f) {
        const float length = SHEN_FMA(delta.z, delta.z, SHEN_FMA(delta.x, delta.x, delta.y * delta.y));
        if (projection > length) {
            point = current;
        } else {
            const float fraction = projection / length;
            point.x = SHEN_FMA(delta.x, fraction, previous.x);
            point.y = SHEN_FMA(delta.y, fraction, previous.y);
            point.z = SHEN_FMA(delta.z, fraction, previous.z);
        }
    }
    return (point.x * point.x + point.y * point.y) + point.z * point.z;

}

}

}
}

void VFCL_MoveActorContact(FightingMotionWorkPrefix *actor, float x, float z) {
    Vector3 position;
    if (x + z == 0.0f)
        return;
    actor->motion->currentRootPosition.x += x;
    actor->motion->currentRootPosition.z += z;
    actor->u2.cameraPosition.x += x;
    actor->u2.cameraPosition.z += z;
    actor->u1.position.x += x;
    actor->u1.position.z += z;

    CHAR_GetPosition(actor->character, &position);
    position.x += x;
    position.z += z;
    CHAR_SetWorldPosition(actor->character, &position);
    {
VFCLTaskDataPrefix *const context = ((VFCLTaskDataPrefix *)(actor->game->collisionData));
    context->contactDisplacement[actor->slotIndex].x += x;
    context->contactDisplacement[actor->slotIndex].y += z;
    {
    size_t arrayIndex1;
    for (arrayIndex1 = 0; arrayIndex1 < sizeof(actor->contactProbePositions) / sizeof(actor->contactProbePositions[0]); ++arrayIndex1) {
        Vector3 *point = &actor->contactProbePositions[arrayIndex1];

        (*point).x += x;
        (*point).z += z;
    
    }
}
    context->previousContact[actor->slotIndex].x += x;
    context->previousContact[actor->slotIndex].z += z;

}
}

void VFCL_UpdateEnemyCollisionCache() {
    CollisionQuery query;
    Matrix4x4_Push(nullptr);
    {
        CollisionQuery clearedQuery = {0};
        query = clearedQuery;
    }
    query.mode = CQ_Circle;
    query.shape.circle.radius = kVfTerrainContactVolume.radius;
    {
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(g_vfEnemySlots) / sizeof(g_vfEnemySlots[0]); ++arrayIndex0) {
        VFEnemySlot *slot = &g_vfEnemySlots[arrayIndex0];

        if (!(*slot).character)
            continue;
        if ((*slot).state == 2) {
            int8_t offset;
            Vector3 *point;
            const VFCLTaskDataPrefix *const context = ((const VFCLTaskDataPrefix *)((*slot).fighter->game->collisionData));
            offset = ((int8_t)((*slot).slotIndex * sizeof(Vector3)));
            point = ((const Vector3 *)(((const SHEN_BYTE *)(context->previousContact)) + offset));
            query.shape.circle.center.x = point->x;
            query.shape.circle.center.y = point->z;
            COLS_SelectCharacterMapQuery(CHAR_GetTransformNode((*slot).character));
            if (!((int8_t)(ExecuteMathFnWrapper(((const CollisionLineQuery *)(&query)), MAPCTRL_GetCollisionMask())))) {
                CHAR_GetPosition((*slot).character, &(*slot).lastClearContactPosition);
                (*slot).shouldSetPosition = 1;
            }
        } else if ((*slot).state == 1) {
            Vector3 point;
            const Matrix4x4 *const transform = MOTN_GetNodeTransform(kVfTerrainContactVolume.node, (*slot).motion->previousNodes);
            LoadMatrix(transform);

            Matrix4x4_TransformPoint(&kVfTerrainContactVolume.position, &point);
            query.shape.circle.center.x = point.x;
            query.shape.circle.center.y = point.z;
            COLS_SelectCharacterMapQuery(CHAR_GetTransformNode((*slot).character));
            if (!((int8_t)(ExecuteMathFnWrapper(((const CollisionLineQuery *)(&query)), MAPCTRL_GetCollisionMask())))) {
                CHAR_GetPosition((*slot).character, &(*slot).lastClearContactPosition);
                (*slot).shouldSetPosition = 1;
            } else if ((*slot).shouldSetPosition) {
                CHAR_SetWorldPosition((*slot).character, &(*slot).lastClearContactPosition);
            }
        }
    
    }
}
    Matrix4x4_Pop(1);
}

void VFCL_Callback(TaskData *data) {
    uint8_t index;
    uint8_t first;
    VFCLTaskDataPrefix *const context = ((VFCLTaskDataPrefix *)(data));
    VFMADataPrefix *const game = context->owner;
    for (index = 0; index < 4; ++index) {
        context->contactDisplacement[index].x = 0.0f;
        context->contactDisplacement[index].y = 0.0f;
        if (!game->characters[index])
            continue;
        {
FightingMotionWorkPrefix *const actor = game->actors[index];
        memcpy(actor->previousContactProbePositions, actor->contactProbePositions, sizeof(actor->contactProbePositions));
        context->currentContact[index] = context->previousContact[index];
        GetTransformAndTransformVector3(actor);
        VFCL_ResetContactProfile(actor);
    
}
}
    for (first = 0; first < 4; ++first) {
        uint8_t second;
        for (second = 0; second < first; ++second) {
            uint8_t resolve;
            if (VFCL_PairIsInRange(context, first, second) != 1)
                continue;
            VFCL_ResolvePush(context, first, second);
            {
FightingMotionWorkPrefix *const a = game->actors[first];
            FightingMotionWorkPrefix *const b = game->actors[second];
            resolve = game->slotTeamId[first] != game->slotTeamId[second];
            if ((a->u10.cameraStateFlags & 0x80000U) && !(a->motionFlags & 0x800U))
                resolve = a->u.secondActor != b;
            if ((b->u10.cameraStateFlags & 0x80000U) && !(b->motionFlags & 0x800U))
                resolve = b->u.secondActor != a;
            if ((a->motionFlags & 0x400U) && (b->motionFlags & 0x800U) && b->u.secondActor == a)
                resolve = 0;
            if ((b->motionFlags & 0x400U) && (a->motionFlags & 0x800U) && a->u.secondActor == b)
                resolve = 0;
            if (resolve == 1)
                VFCL_ResolveAttack(context, first, second);
        
}
}
    }
    { uint8_t index = 0;
for (; index < 4; ++index)
        VFCL_TraceActorTerrain(context, index);
}
    VFCL_ResolveTerrain(context);
    VFCL_UpdateEnemyCollisionCache();
    vfUpdateStageObjects(game);
    VFCL_ResolvePairedDrift(context);
    { uint8_t index = 0;
for (; index < 4; ++index) {
        Vector2 displacement;
        if (!game->characters[index])
            continue;
        {
FightingMotionWorkPrefix *const actor = game->actors[index];
        VFCL_UpdateActorTerrain(actor);
        displacement = context->contactDisplacement[index];
        if (displacement.x + displacement.y != 0.0f)
            VFCL_OffsetCachedNodeTransforms(actor, displacement.x, displacement.y);
    
}
}
}
}

#endif
