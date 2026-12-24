#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vf_collision_math_dc.h"
#include "s1/matrix_stack_dc.h"
#include "s1/task/char_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/effe_animation_dc.h"
#include "s1/model_loader_dc.h"
#include <mathf.h>
#include "platform/dc/matrix_dc.h"
#include "s1/task/vf_ground_effect_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/ctrl_dc.h"
#include <string.h>
VFStageObject g_vfStageObjectPool[24] = {0};
VFMADataPrefix *g_vfStageCollisionGame = nullptr;
int32_t g_vfStageObjectHandledSlots = 0;
VFStageAnimationWork g_vfStageAnimationWork[10] = {0};
VFStageObject *g_vfFreeStageObjects = nullptr;

void vfInitializeStageObjects() {
    int32_t index;
    VFStageObject **link;
    for (index = 0; index < 10; ++index) {
        memset(&g_vfStageAnimationWork[index], 0, sizeof(VFStageAnimationWork));
        g_vfStageAnimationWork[index].index = -1;
    }
    g_vfStageObjects = nullptr;
    link = &g_vfFreeStageObjects;
    { int32_t index = 0;
for (; index < 24; ++index) {
        VFStageObject *object = &g_vfStageObjectPool[index];
        *link = object;
        memset(object, 0, sizeof(VFStageObject));
        object->index = index;
        object->previousLink = link;
        link = &object->next;
    }
}
    *link = nullptr;
}

void vfResetStageObjectAcceleration(VFStageObject *object) {
    object->u1.acceleration.x = 0.0f;
    object->u1.acceleration.y = 0.0f;
    object->u1.acceleration.z = 0.0f;
    object->flags &= ~0x60U;
}

void vfSetStageObjectHit(int16_t index, Character *character) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageObject)));
    VFStageObject *object = ((VFStageObject *)(((SHEN_BYTE *)(g_vfStageObjectPool)) + offset));
    object->velocity.x = 0.0f;
    object->velocity.y = 0.0f;
    object->velocity.z = 0.0f;
    vfResetStageObjectAcceleration(&(*object));
    object->flags &= 0xfffffd84U;
    if (character) {
        if (object->definition->flags & 0x40U) {
            int32_t angle;
            Vector3 position;
            CHAR_GetPosition(character, &position);
            angle = ((int32_t)(ArcTan2Fixed(position.z - object->position.z, position.x - object->position.x)));
            if (!((((uint32_t)(-angle)) - ((uint32_t)(object->u.orientation[1]))) & 0x8000U))
                object->flags |= 0x200U;
            object->cachedOrientation = object->u.orientation[0];
        }
        object->hitCharacter = character;
        object->flags |= 1U;
    }
}

void vfSetStageObjectVelocity(int16_t index, float x, float y, float z) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageObject)));
    VFStageObject *object = ((VFStageObject *)(((SHEN_BYTE *)(g_vfStageObjectPool)) + offset));
    object->velocity.x = x;
    object->velocity.y = y;
    object->velocity.z = z;
}

void vfUpdateStageObjects(VFMADataPrefix *game) {
    VFStageObject *object;
    Matrix4x4_Push(nullptr);
    g_vfStageCollisionGame = game;
    for (object = g_vfStageObjects; object; object = object->next)
        object->retained10 = 0;
    g_vfStageObjectHandledSlots = 0;
    VFCL_CheckAllStageIntersections(game);
    VFCL_UpdateStageObjectPhysics(game);
    VFCL_TriggerStageObjectReaction(game);
    VFCL_EvaluateStageObjectAnimations();
    Matrix4x4_Pop(1);
}

void VFCL_TriggerStageObjectReaction(VFMADataPrefix *game) {
    uint8_t slot;
    for (slot = 0; slot < 4; ++slot) {
        uint8_t reaction;
        VFStageObject *object;
        if (!game->characters[slot])
            continue;
        {
FightingMotionWorkPrefix *const actor = game->actors[slot];
        if (((int8_t)(actor->slotIndex)) != game->playerSlot || (g_vfStageObjectHandledSlots & (1U << (int8_t)actor->slotIndex)) != 0)
            continue;
        reaction = ((uint8_t)(actor->hitParameter));
        if ((actor->u10.hitStateFlags2 & 0x100U) == 0 || (reaction != 1 && reaction != 4 && reaction != 15))
            return;
        for (object = g_vfStageObjects; object; object = object->next) {
            if ((object->retained08 & 2U) == 0 || (object->retained10 & (1U << (int8_t)actor->slotIndex)) == 0)
                continue;
            if ((((int16_t)(ArcTan2Fixed(actor->u2.contactCurrentPosition.x - object->position.x, actor->u2.contactCurrentPosition.z - object->position.z) -
                     actor->facingYaw + 0x4000U)) & 0x8000) != 0)
                continue;
            vfSetStageObjectVelocity(object->index, -(CalculateFixedSine(actor->facingYaw) * (0.5f - object->definition->launchResponse * 0.0166f)), 0.0f,
                -(CalculateFixedCosine(actor->facingYaw) * (0.5f - object->definition->launchResponse * 0.0166f)));
            if ((object->definition->flags & 0x40U) != 0)
                VFCL_RotateStageObjectVector(object, &object->velocity);
            object->hitCharacter = actor->character;
        }
        return;
    
}
}
}

void VFCL_EvaluateStageObjectAnimations() {
    VFStageObject *object;
    for (object = g_vfStageObjects; object; object = object->next) {
        int32_t index;
        if (object->mode != 1)
            continue;
        {
const VFStageAnimationWork *const definition = object->definition;
        for (index = 0; index < definition->animatedNodeCount; ++index) {
            Mt5Object *const node = shenGetNodeByChildIdx(((Mt5Object *)(object->secondaryCharacter->attachmentControl)), definition->animatedNodeKinds[index]);
            EFFE_EvaluateAnimationTransform(definition->keyframeData, index, object->frameIndex, &node->position, &node->rotation);
            node->position.x *= 10.0f;
            node->position.y *= 10.0f;
            node->position.z *= 10.0f;
        }
        object->frameIndex = ((int32_t)(((uint32_t)(object->frameIndex)) + definition->frameRate));
        if (((uint32_t)(object->frameIndex)) >= definition->maximumFrame) {
            object->frameIndex = ((int32_t)(definition->maximumFrame));
            object->mode = 2;
        }
    
}
}
}

bool vfclActorNearStageObject(const FightingMotionWorkPrefix *actor, const VFStageObject *object) {
    Vector3 *position;
    float x;
    float y;
    float z;
    const VFCLTaskDataPrefix *const collision = ((const VFCLTaskDataPrefix *)(actor->game->collisionData));
    position = &(collision->previousContact[actor->slotIndex]);
    x = position->x - object->position.x;
    y = position->y - object->position.y;
    z = position->z - object->position.z;
    return !(SHEN_FMA(z, z, SHEN_FMA(x, x, y * y)) > 16.0f);
}

bool vfclStageObjectsNearby(const VFStageObject *first, const VFStageObject *second) {
    const float x = first->position.x - second->position.x;
    const float y = first->position.y - second->position.y;
    const float z = first->position.z - second->position.z;
    return !(SHEN_FMA(z, z, SHEN_FMA(x, x, y * y)) > 16.0f);
}

bool vfclStageSpheresIntersect(const Vector3 *first, const Vector3 *second, float firstRadius, float secondRadius) {
    const float radius = firstRadius + secondRadius;
    const float x = first->x - second->x;
    const float y = first->y - second->y;
    const float z = first->z - second->z;
    return !(SHEN_FMA(z, z, SHEN_FMA(x, x, y * y)) > radius * radius);
}

bool vfclStageSphereParallelogram(const Vector3 *sphere, const Vector3 *origin, const Vector3 *firstEdge, const Vector3 *secondEdge, float radius) {
    CollisionQuery query;
    query.mode = CQ_Circle;
    query.shape.circle.radius = radius;
    query.shape.circle.center.x = sphere->x;
    query.shape.circle.center.y = sphere->z;
    {
CollisionParallelogram box = {0};
    box.origin.x = origin->x;
    box.origin.y = origin->z;
    box.edgeA.x = firstEdge->x;
    box.edgeA.y = firstEdge->z;
    box.edgeB.x = secondEdge->x;
    box.edgeB.y = secondEdge->z;
    return VFCL_TestShapeParallelogram(&query, &box) != 0;

}
}

bool vfclStageParallelogramsIntersect(const Vector3 *firstOrigin, const Vector3 *firstEdgeA, const Vector3 *firstEdgeB, const Vector3 *secondOrigin,
    const Vector3 *secondEdgeA, const Vector3 *secondEdgeB) {
    CollisionQuery query;
    query.mode = CQ_Parallelogram;
    query.shape.parallelogram.origin.x = firstOrigin->x;
    query.shape.parallelogram.origin.y = firstOrigin->z;
    query.shape.parallelogram.edgeA.x = firstEdgeA->x;
    query.shape.parallelogram.edgeA.y = firstEdgeA->z;
    query.shape.parallelogram.edgeB.x = firstEdgeB->x;
    query.shape.parallelogram.edgeB.y = firstEdgeB->z;
    {
CollisionParallelogram box = {0};
    box.origin.x = secondOrigin->x;
    box.origin.y = secondOrigin->z;
    box.edgeA.x = secondEdgeA->x;
    box.edgeA.y = secondEdgeA->z;
    box.edgeB.x = secondEdgeB->x;
    box.edgeB.y = secondEdgeB->z;
    return VFCL_TestShapeParallelogram(&query, &box) != 0;

}
}

void vfclCheckStageObjectProximity(VFStageObject *object, VFStageHitProbe *probe) {
    VFStageObject *other;
    for (other = g_vfStageObjects; other; other = other->next) {
        int32_t first;
        if ((other->definition->flags & (other->mode ? 4U : 2U)) == 0 || other == object || !vfclStageObjectsNearby(other, object))
            continue;
        {
const VFStageObjectDefinition *const otherDefinition = other->definition;
        const VFStageObjectDefinition *const definition = object->definition;
        for (first = 0; first < otherDefinition->shapeCount; ++first) {
            const float *const a = other->worldShapes[first].values;
            if (otherDefinition->shapes[first].type == 1) {
                int32_t second;
                Vector3 sphere = {0};
    sphere.x = a[0];
    sphere.y = a[1];
    sphere.z = a[2];
                for (second = 0; second < definition->shapeCount; ++second) {
                    bool hit;
                    const float *const b = object->worldShapes[second].values;

                    if (definition->shapes[second].type == 1) {
                        Vector3 next = {0};
    next.x = b[0] + object->velocity.x;
    next.y = b[1] + object->velocity.y;
    next.z = b[2] + object->velocity.z;
                        hit = vfclStageSpheresIntersect(&sphere, &next, otherDefinition->shapes[first].values[3], definition->shapes[second].values[3]);
                    } else {
                        Vector3 origin = {0};
    origin.x = b[0] + object->velocity.x;
    origin.y = 0.0f;
    origin.z = b[1] + object->velocity.z;
                        {
Vector3 firstEdge = {0};
    firstEdge.x = b[2];
    firstEdge.y = 0.0f;
    firstEdge.z = b[3];
                        {
Vector3 secondEdge = {0};
    secondEdge.x = b[4];
    secondEdge.y = 0.0f;
    secondEdge.z = b[5];
                        hit = vfclStageSphereParallelogram(&sphere, &origin, &firstEdge, &secondEdge, otherDefinition->shapes[first].values[3]);
                    
}

}
}
                    if (hit) {
                        probe->other = other;
                        probe->hitState |= 8U;
                        return;
                    }
                }
            } else {
                int32_t second;
                Vector3 origin = {0};
    origin.x = a[0];
    origin.y = 0.0f;
    origin.z = a[1];
                {
Vector3 firstEdge = {0};
    firstEdge.x = a[2];
    firstEdge.y = 0.0f;
    firstEdge.z = a[3];
                {
Vector3 secondEdge = {0};
    secondEdge.x = a[4];
    secondEdge.y = 0.0f;
    secondEdge.z = a[5];
                for (second = 0; second < definition->shapeCount; ++second) {
                    bool hit;
                    const float *const b = object->worldShapes[second].values;

                    if (definition->shapes[second].type == 1) {

                        Vector3 sphere = {0};
    sphere.x = b[0] + object->velocity.x;
    sphere.y = b[1];
    sphere.z = b[2] + object->velocity.z;
                        hit = vfclStageSphereParallelogram(&sphere, &origin, &firstEdge, &secondEdge, definition->shapes[second].values[3]);
                    } else {
                        Vector3 next = {0};
    next.x = b[0] + object->velocity.x;
    next.y = 0.0f;
    next.z = b[1] + object->velocity.z;
                        {
Vector3 nextFirst = {0};
    nextFirst.x = b[2];
    nextFirst.y = 0.0f;
    nextFirst.z = b[3];
                        {
Vector3 nextSecond = {0};
    nextSecond.x = b[4];
    nextSecond.y = 0.0f;
    nextSecond.z = b[5];
                        hit = vfclStageParallelogramsIntersect(&origin, &firstEdge, &secondEdge, &next, &nextFirst, &nextSecond);
                    
}

}
}
                    if (hit) {
                        probe->other = other;
                        probe->hitState |= 8U;
                        return;
                    }
                }
            
}

}
}
        }
    
}
}
}

void vfclCheckStageWorldHit(VFStageObject *object, VFStageHitProbe *probe) {
    CollisionLineQuery query;
    int8_t index;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(object->currentCharacter));
    {
const VFStageObjectDefinition *const definition = object->definition;

    query.mode = CQ_Circle;
    for (index = 0; index < definition->shapeCount; ++index) {
        switch (definition->shapes[index].type) {
        case 1:
            query.end.x = definition->shapes[index].values[3];
            query.end.y = object->worldShapes[index].values[0] + object->velocity.x;
            query.start.x = object->worldShapes[index].values[2] + object->velocity.z;
            break;
        case 2: {
            const float firstLength = SHEN_FMA(object->worldShapes[index].values[2], object->worldShapes[index].values[2],
                object->worldShapes[index].values[3] * object->worldShapes[index].values[3]);
            const float secondLength = SHEN_FMA(object->worldShapes[index].values[4], object->worldShapes[index].values[4],
                object->worldShapes[index].values[5] * object->worldShapes[index].values[5]);
            if (firstLength > secondLength)
                query.end.x = SHEN_SQRT(firstLength) / 2.0f;
            else
                query.end.x = SHEN_SQRT(secondLength) / 2.0f;
            query.end.y = object->worldShapes[index].values[0] + object->velocity.x +
                (object->worldShapes[index].values[2] + object->worldShapes[index].values[4]) / 2.0f;
            query.start.x = object->worldShapes[index].values[1] + object->velocity.z +
                (object->worldShapes[index].values[3] + object->worldShapes[index].values[5]) / 2.0f;
            break;
        }
        }
        if (((int8_t)(ExecuteMathFnWrapper(&query, MAPCTRL_GetCollisionMask()))) != 0) {
            probe->hitState |= 2U;
            return;
        }
    }

}
}

bool vfclCheckStageActorContact(VFStageObject *object, FightingMotionWorkPrefix *actor, int32_t useVelocity) {
    Vector3 point;
    Vector3 firstEdge;
    Vector3 secondEdge;
    Vector3 velocity;
    const VFStageObjectDefinition *definition;
    int32_t index;
    int32_t node;
    if (!vfclActorNearStageObject(actor, object))
        return false;
    definition = object->definition;
    if (useVelocity)
        velocity = object->velocity;
    else {
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
    }
    for (index = 0; index < definition->shapeCount; ++index) {
        switch (definition->shapes[(int8_t)index].type) {
        case 1:
            point.x = object->worldShapes[(int8_t)index].values[0] + velocity.x;
            point.y = object->worldShapes[(int8_t)index].values[1] + velocity.y;
            point.z = object->worldShapes[(int8_t)index].values[2] + velocity.z;
            for (node = 0; node < 19; ++node)
                if (vfclStageSpheresIntersect(&actor->contactProbePositions[(uint8_t)node], &point, actor->contactVolumeRecords[node].radius,
                        definition->shapes[(int8_t)index].values[3]))
                    return true;
            break;
        case 2:
            point.x = object->worldShapes[(int8_t)index].values[0] + velocity.x;
            point.y = 0.0f;
            point.z = object->worldShapes[(int8_t)index].values[1] + velocity.z;
            firstEdge.x = object->worldShapes[(int8_t)index].values[2];
            firstEdge.y = 0.0f;
            firstEdge.z = object->worldShapes[(int8_t)index].values[3];
            secondEdge.x = object->worldShapes[(int8_t)index].values[4];
            secondEdge.y = 0.0f;
            secondEdge.z = object->worldShapes[(int8_t)index].values[5];
            if (vfclStageSphereParallelogram(&((const VFCLTaskDataPrefix *)(actor->game->collisionData))->previousContact[(int8_t)actor->slotIndex], &point,
                    &firstEdge, &secondEdge, kVfTerrainContactVolume.radius))
                return true;
            break;
        }
    }
    return false;
}

void vfclCheckStageActors(VFStageObject *object, VFStageHitProbe *probe, VFMADataPrefix *game) {
    int32_t slot;
    for (slot = 0; slot < 4; ++slot) {
        if (!game->characters[slot])
            continue;
        {
FightingMotionWorkPrefix *const actor = game->actors[slot];
        if ((object->flags & 1U) != 0 && object->hitCharacter == actor->character)
            continue;
        if (vfclCheckStageActorContact(object, actor, 1)) {
            probe->hitState |= 4U;
            probe->actor = actor;
            return;
        }
    
}
}
}

void vfclSeparateStageObjectFromActor(FightingMotionWorkPrefix *actor, VFStageObject *object, const VFStageObjectShape *shape) {
    uint32_t probe;
    float best =
        SHEN_SQRT(SHEN_FMA(object->contactDisplacement.x, object->contactDisplacement.x, object->contactDisplacement.y * object->contactDisplacement.y));
    for (probe = 0; probe < 19; ++probe) {
        float pushX;
        float pushZ;
        const Vector3 *position = &(actor->contactProbePositions[probe]);
        float x = shape->values[0] - position->x;
        const float y = shape->values[1] - position->y;
        float z = shape->values[2] - position->z;
        float distance = SHEN_SQRT(SHEN_FMA(z, z, SHEN_FMA(x, x, y * y)));
        const float penetration = actor->contactVolumeRecords[probe].radius + shape->values[3] - distance + 0.01f;
        if (!(penetration > 0.0f))
            continue;

        if (distance == 0.0f) {
            x = object->position.x - actor->u2.contactCurrentPosition.x;
            z = object->position.z - actor->u2.contactCurrentPosition.z;
            distance = SHEN_SQRT(SHEN_FMA(x, x, z * z));
            if (distance == 0.0f) {
                pushX = object->contactDisplacement.x > 0.0f ? penetration : -penetration;
                pushZ = 0.0f;
            } else {
                pushX = penetration * x / distance;
                pushZ = penetration * z / distance;
            }
        } else {
            pushX = penetration * x / distance;
            pushZ = penetration * z / distance;
        }
        if (SHEN_FMA(pushX, object->contactDisplacement.x, pushZ * object->contactDisplacement.y) < 0.0f) {
            if (!(SHEN_FMA(object->position.x - actor->u2.contactCurrentPosition.x, pushX, (object->position.z - actor->u2.contactCurrentPosition.z) * pushZ) >
                    0.0f))
                continue;
        } else if (!(penetration > best)) {
            continue;
        }
        object->contactDisplacement.x = pushX;
        object->contactDisplacement.y = pushZ;
        best = penetration;
    }
}

void vfclSlideStageObjectFromActor(FightingMotionWorkPrefix *actor, VFStageObject *object, const VFStageObjectShape *shape) {
    Vector3 center;
    Vector3 move;
    CollisionCircleSweepQuery sweep;
    CollisionQuery box;
    Vector3 *previous;
    Vector3 *current;
    box.mode = CQ_Parallelogram;
    {
        CollisionParallelogram *const parallelogram = &box.shape.parallelogram;
        parallelogram->origin.x = shape->values[0];
        parallelogram->origin.y = shape->values[1];
        parallelogram->edgeA.x = shape->values[2];
        parallelogram->edgeA.y = shape->values[3];
        parallelogram->edgeB.x = shape->values[4];
        parallelogram->edgeB.y = shape->values[5];
    }
    {
        VFCLTaskDataPrefix *const collision = ((VFCLTaskDataPrefix *)(actor->game->collisionData));
        previous = &(collision->previousContact[actor->slotIndex]);
        current = &(collision->currentContact[actor->slotIndex]);
    }
    sweep.type = CQ_Unknown10;
    sweep.result.fraction = 1e+37f;
    sweep.result.flags.result = 0;
    sweep.result.flags.hitRecordRequested = 1;
    sweep.direction.x = previous->x - current->x;
    sweep.direction.y = previous->z - current->z;
    sweep.position.x = current->x;
    sweep.position.y = current->z;
    sweep.width = kVfTerrainContactVolume.radius;
    sweep.result.flags.alternate = 0;
    COLS_DispatchSweptQuery(&box, &sweep);
    switch (sweep.result.flags.result) {
    case 1: {
        float remaining;
        float cosine;
        uint32_t angle;
        if (!(1.0f > sweep.result.fraction) || sweep.result.fraction < 0.0f)
            return;
        remaining = 1.0f - sweep.result.fraction;
        center.x = (current->x - previous->x) * remaining;
        center.z = (current->z - previous->z) * remaining;
        cosine = CalculateFixedCosine(sweep.result.hitRecord);
        center.x *= cosine;
        center.z *= cosine;
        vfRotateRootTranslation(sweep.result.hitRecord, &center, &move);
        angle = ArcTan2Fixed(move.z, move.x);
        move.x = SHEN_FMA(0.01f, CalculateFixedCosine(angle), move.x);
        move.z = SHEN_FMA(0.01f, CalculateFixedSine(angle), move.z);
        if (SHEN_FMA(move.x, move.x, move.z * move.z) >
            SHEN_FMA(object->contactDisplacement.x, object->contactDisplacement.x, object->contactDisplacement.y * object->contactDisplacement.y)) {
            object->contactDisplacement.x = -move.x;
            object->contactDisplacement.y = -move.z;
        }
        break;
    }
    case 2:
        move.x = previous->x - current->x;
        move.z = previous->z - current->z;
        center.x = (shape->values[2] + shape->values[4]) / 2.0f + shape->values[0] - current->x;
        center.z = (shape->values[3] + shape->values[5]) / 2.0f + shape->values[1] - current->z;
        if (SHEN_FMA(center.x, move.x, move.z * center.z) > 0.0f) {
            object->contactDisplacement.x = move.x;
            object->contactDisplacement.y = move.z;
            center.y = 0.0f;
            (void)VFCL_SetVectorLength(&move, &center, 0.00125f);
            object->contactDisplacement.x += move.x;
            object->contactDisplacement.y += move.z;
        }
        break;
    }
}

void vfclUpdateStageObjectSeparation(FightingMotionWorkPrefix *actor, VFStageObject *object) {
    int32_t index;
    const VFStageObjectDefinition *const definition = object->definition;
    for (index = 0; index < definition->shapeCount; ++index) {
        VFStageObjectShape *const shape = &object->worldShapes[index];
        if (definition->shapes[index].type == 1) {
            shape->values[3] = definition->shapes[index].values[3];
            vfclSeparateStageObjectFromActor(actor, object, shape);
        } else if (definition->shapes[index].type == 2) {
            vfclSlideStageObjectFromActor(actor, object, shape);
        }
    }
}

bool vfclStageActorWouldHitMap(FightingMotionWorkPrefix *actor, float x, float z) {
    Vector3 *position;
    CollisionLineQuery query;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(actor->character));
    {
const VFCLTaskDataPrefix *const collision = ((const VFCLTaskDataPrefix *)(actor->game->collisionData));
    position = &(collision->previousContact[actor->slotIndex]);

    query.mode = CQ_Circle;
    query.end.x = kVfTerrainContactVolume.radius;
    query.end.y = position->x + x;
    query.start.x = position->z + z;
    return ((int8_t)(ExecuteMathFnWrapper(&query, MAPCTRL_GetCollisionMask()))) != 0;

}
}

void vfclBreakStageObject(VFStageObject *object) {
    object->flags &= ~0x62U;
    object->mode = 1;
    object->frameIndex = object->definition->startFrame;
    if (object->definition->reactionSoundCommand)
        shenExecuteAICACommand(object->definition->reactionSoundCommand, 0, 0);
    if ((object->flags & 1U) != 0)
        vfSetStageObjectHit(object->index, nullptr);
    CHAR_SetMotionFlags(object->secondaryCharacter, 3, 1);
    CHAR_SetMotionFlags(object->character, 3, 0);
    object->currentCharacter = object->secondaryCharacter;
    CHAR_SetWorldPosition(object->currentCharacter, &object->position);
    CHAR_SetWorldRotation(object->currentCharacter, &object->u.rotation);
    vfSpawnGroundImpactEffect(99, object->currentCharacter);
    vfResetStageObjectAcceleration(object);
    object->retained10 = 0;
    object->velocity.x = 0.0f;
    object->velocity.z = 0.0f;
}

void vfclSnapStageObjectYaw(VFStageObject *object, const Vector3 *direction) {
    uint32_t bearing;
    uint16_t relative;
    if ((direction->x == 0.0f && direction->z == 0.0f) || (object->definition->flags & 8U) == 0)
        return;
    bearing = ArcTan2Fixed(direction->x, direction->z);
    relative = ((uint16_t)(bearing - ((uint32_t)(object->u.rotation.y)) + 0x8000U));
    if (relative > 0x2000U) {
        uint32_t yaw = ((uint32_t)(object->u.rotation.y));
        if (relative <= 0x6000U)
            yaw += 0x4000U;
        else if (relative <= 0xa000U)
            yaw += 0x8000U;
        else if (relative <= 0xe000U)
            yaw += 0xc000U;
        object->u.rotation.y = ((int32_t)(yaw & 0xffffU));
    }
}

FightingMotionWorkPrefix *vfclFindStageCharacterActor(Character *character, VFMADataPrefix *game) {
    int32_t slot;
    if (!character)
        return nullptr;
    for (slot = 0; slot < 4; ++slot) {
        if (game->characters[slot] == character)
            return game->actors[slot];
    }
    return nullptr;
}

void vfclUpdateAttachedStageObject(VFStageObject *object, VFMADataPrefix *game) {
    const FightingMotionWorkPrefix *const actor = vfclFindStageCharacterActor(object->hitCharacter, game);
    if (actor && (actor->u10.hitStateFlags2 & 0x4000U) != 0 && (object->retained08 & 0x400000U) == 0) {
        vfSetStageObjectHit(object->index, nullptr);
        return;
    }
    {
const VFStageAnimationWork *const definition = object->definition;
    if ((object->retained08 & 0x800000U) != 0) {
        Vector3 position;
        InitializeTransformConstants();

        mtwkGetCharaBonePosition(object->hitCharacter, ((uint8_t)(definition->boneId)), &position);
        Matrix4x4_preTranslate(position.x, position.y, position.z);
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(MOTM_GetWorldYaw(object->hitCharacter))));
        Matrix4x4_preTranslate(definition->position.x, definition->position.y, definition->position.z);
        Matrix4x4_SetViewMatrixFromEuler(definition->rotation.y, definition->rotation.x, definition->rotation.z);
        if ((definition->flags & 0x40U) != 0) {
            Matrix4x4 matrix;
            if ((object->flags & 0x200U) != 0)
                Matrix4x4_RotateAroundY_Wrapper(0x8000);
            Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(object->cachedOrientation)));
            GetTranslation(&object->position);

            GetMatrix(&matrix);
            VFCL_ExtractPlanarEuler(&matrix, &object->u.rotation);
        } else {
            Matrix4x4 matrix;
            GetTranslation(&object->position);

            GetMatrix(&matrix);
            Matrix4x4_ExtractEulerAngles(&matrix, &object->u.rotation);
        }
    } else {
        object->position = definition->position;
        object->u.rotation = definition->rotation;
        Matrix4x4_TransformMatrixAndCalculateEulerAngles(
            GetTransformForFACE_ForSpecificChara(object->hitCharacter, ((uint8_t)(definition->boneId))), &object->position, &object->u.rotation);
    }

}
}

void vfclAlignStageObjectAxis(VFStageObject *object, const Vector3 *axis, int32_t vertical) {
    Matrix4x4 matrix;
    Vector3 target;
    if (vertical) {
        {
    target.x = 0.0f;
    target.y = 1.0f;
    target.z = 0.0f;
}
    } else {
        {
    target.x = axis->x;
    target.y = 0.0f;
    target.z = axis->z;
}
        VFCL_NormalizeVectorUnchecked(&target);
    }
    InitializeTransformConstants();
    VFCL_AlignCurrentMatrix(axis, &target);
    Matrix4x4_SetViewMatrixFromEuler(object->u.rotation.y, object->u.rotation.x, object->u.rotation.z);

    GetMatrix(&matrix);
    Matrix4x4_ExtractEulerAngles(&matrix, &object->u.rotation);
}

void vfclSetStageObjectRestingOrientation(VFStageObject *object) {
    uint32_t flags;
    Vector3 axis;
    InitializeTransformConstants();
    Matrix4x4_SetViewMatrixFromEuler(object->u.rotation.y, object->u.rotation.x, object->u.rotation.z);
    flags = object->definition->flags;

    if ((flags & 0x1c00U) != 0) {
        if ((flags & 0x400U) != 0) {
            {
                Vector3 basis = {1.0f, 0.0f, 0.0f};
                Matrix4x4_Transform(&basis, &axis);
            }
            if (axis.y != 1.0f && axis.y != -1.0f)
                vfclAlignStageObjectAxis(object, &axis, 0);
            else
                {
    object->u.rotation.x = 0;
    object->u.rotation.y = 0;
    object->u.rotation.z = 0;
}
        } else if ((flags & 0x800U) != 0) {
            {
                Vector3 basis = {0.0f, 1.0f, 0.0f};
                Matrix4x4_Transform(&basis, &axis);
            }
            if (axis.y == 1.0f || axis.y == -1.0f)
                {
    object->u.rotation.x = 0x4000;
    object->u.rotation.y = 0;
    object->u.rotation.z = 0;
}
            else
                vfclAlignStageObjectAxis(object, &axis, 0);
        } else {
            {
                Vector3 basis = {0.0f, 0.0f, 1.0f};
                Matrix4x4_Transform(&basis, &axis);
            }
            if (axis.y == 1.0f || axis.y == -1.0f)
                {
    object->u.rotation.x = 0;
    object->u.rotation.y = 0;
    object->u.rotation.z = 0;
}
            else
                vfclAlignStageObjectAxis(object, &axis, 0);
        }
    } else {
        if ((flags & 0x2000U) != 0)
            {
                Vector3 basis = {1.0f, 0.0f, 0.0f};
                Matrix4x4_Transform(&basis, &axis);
            }
        else if ((flags & 0x4000U) != 0)
            {
                Vector3 basis = {0.0f, 1.0f, 0.0f};
                Matrix4x4_Transform(&basis, &axis);
            }
        else
            {
                Vector3 basis = {0.0f, 0.0f, 1.0f};
                Matrix4x4_Transform(&basis, &axis);
            }
        if (axis.y != 1.0f && axis.y != -1.0f)
            vfclAlignStageObjectAxis(object, &axis, 1);
    }
}

void vfclAdvanceStageObjectSimple(VFStageObject *object, VFStageHitProbe *probe) {
    float floor;
    const VFStageAnimationWork *definition;
    object->position.x += object->contactDisplacement.x;
    object->position.z += object->contactDisplacement.y;
    definition = object->definition;
    floor = vfGetCharacterGroundHeight(nullptr, &object->position) + definition->groundOffset;
    if (!(object->position.y > floor)) {
        if (object->velocity.x == 0.0f && object->velocity.z == 0.0f && object->contactDisplacement.x == 0.0f && object->contactDisplacement.y == 0.0f) {
            object->velocity.y = 0.0f;
            if (floor > object->position.y) {
                object->position.y = floor;
                probe->hitState |= 0x10U;
            }
            return;
        }
        if ((object->flags & 0x10U) != 0) {
            if ((object->definition->flags & 0x40U) != 0)
                VFCL_RotateStageObjectVector(object, &object->velocity);
            object->velocity.x *= 0.59999996f;
            object->velocity.z *= 0.59999996f;
            if ((definition->flags & 0xfc00U) != 0)
                vfclSetStageObjectRestingOrientation(object);
        }
        if ((object->retained08 & 0x1000000U) != 0) {
            object->velocity.y = floor - object->position.y;
            object->velocity.x = 0.0f;
            object->velocity.z = 0.0f;
        } else {
            Vector3 ahead;
            object->velocity.y = floor - object->position.y;
            object->velocity.x *= 0.91999996f;
            object->velocity.z *= 0.91999996f;
            ahead.x = object->position.x + object->velocity.x;
            ahead.y = object->position.y + 10.0f;
            ahead.z = object->position.z + object->velocity.z;
            if (vfGetCharacterGroundHeight(nullptr, &ahead) + definition->groundOffset > floor) {
                object->velocity.x = 0.0f;
                object->velocity.z = 0.0f;
            }
        }
    } else {
        Vector3 ahead;
        float aheadFloor;
        ahead.x = object->position.x + object->velocity.x;
        ahead.y = object->position.y + 10.0f;
        ahead.z = object->position.z + object->velocity.z;
        aheadFloor = vfGetCharacterGroundHeight(nullptr, &ahead) + definition->groundOffset;
        if (aheadFloor > object->position.y) {
            object->velocity.x = 0.0f;
            object->velocity.z = 0.0f;
            aheadFloor = floor;
        }
        object->velocity.y -= 0.032666665f;
        if (!(object->position.y + object->velocity.y > aheadFloor))
            object->velocity.y = aheadFloor - object->position.y;
        if ((object->flags & 2U) != 0 && (definition->flags & 0x380U) != 0) {
            Matrix4x4 matrix;
            InitializeTransformConstants();
            Matrix4x4_SetViewMatrixFromEuler(object->u.rotation.x, object->u.rotation.y, object->u.rotation.z);
            if ((definition->flags & 0x80U) != 0)
                Matrix4x4_RotateAroundX_Wrapper(definition->axisRotateStep);
            else if ((definition->flags & 0x100U) != 0)
                Matrix4x4_RotateAroundY_Wrapper(definition->axisRotateStep);
            else
                Matrix4x4_RotateAroundZ_Wrapper(definition->axisRotateStep);
            GetMatrix(&matrix);
            Matrix4x4_ExtractEulerAngles(&matrix, &object->u.rotation);
        }
    }
    object->position.x += object->velocity.x;
    object->position.y += object->velocity.y;
    object->position.z += object->velocity.z;
    if ((0.0f > object->velocity.x ? -object->velocity.x : object->velocity.x) < 0.01f && (0.0f > object->velocity.z ? -object->velocity.z : object->velocity.z) < 0.01f) {
        object->velocity.x = 0.0f;
        object->velocity.z = 0.0f;
    }
    probe->hitState |= 0x10U;
}

void vfclUpdateStageObjectGroundMotion(VFStageObject *object) {
    float floor;
    object->position.x += object->contactDisplacement.x;
    object->position.z += object->contactDisplacement.y;
    {
const VFStageAnimationWork *const definition = object->definition;
    floor = vfGetCharacterGroundHeight(nullptr, &object->position) + definition->groundOffset;
    if (object->position.y > floor) {
        Vector3 ahead = {0};
    ahead.x = object->position.x + object->velocity.x;
    ahead.y = object->position.y + 10.0f;
    ahead.z = object->position.z + object->velocity.z;
        {
float aheadFloor = vfGetCharacterGroundHeight(nullptr, &ahead) + definition->groundOffset;
        if (aheadFloor > object->position.y) {
            object->velocity.x = 0.0f;
            object->velocity.z = 0.0f;
            aheadFloor = floor;
        }
        object->velocity.y -= 0.032666665f;
        if (!(object->position.y + object->velocity.y > aheadFloor))
            object->velocity.y = aheadFloor - object->position.y;
    
}
} else {
        Vector3 normal;
        Vector3 first = {0};
    first.x = object->position.x;
    first.y = object->position.y + 10.0f;
    first.z = object->position.z + -0.01f;
        first.y = vfGetCharacterGroundHeight(nullptr, &first);
        {
Vector3 second = {0};
    second.x = object->position.x + 0.0084999995f;
    second.y = object->position.y + 10.0f;
    second.z = object->position.z + 0.005f;
        second.y = vfGetCharacterGroundHeight(nullptr, &second);
        {
Vector3 third = {0};
    third.x = object->position.x + -0.0084999995f;
    third.y = object->position.y + 10.0f;
    third.z = object->position.z + 0.005f;
        third.y = vfGetCharacterGroundHeight(nullptr, &third);

        VFCL_CalculatePlaneNormal(&first, &second, &third, &normal);
        if (normal.y == 1.0f) {
            Vector3 ahead;
            float aheadFloor;
            object->velocity.y = floor - object->position.y;
            object->velocity.x *= 0.91999996f;
            object->velocity.z *= 0.91999996f;
            {
    ahead.x = object->position.x + object->velocity.x;
    ahead.y = object->position.y + 10.0f;
    ahead.z = object->position.z + object->velocity.z;
}
            aheadFloor = vfGetCharacterGroundHeight(nullptr, &ahead) + definition->groundOffset;
            if (aheadFloor > floor) {
                if (aheadFloor - floor > 0.14999999f) {
                    object->velocity.x = 0.0f;
                    object->velocity.z = 0.0f;
                } else {
                    object->velocity.y = aheadFloor - object->position.y;
                }
            }
        } else {
            Vector3 ahead;
            float aheadFloor;
            if ((object->flags & 0x10U) != 0 && (object->velocity.x != 0.0f || object->velocity.z != 0.0f)) {
                Vector3 secondAxis;
                Vector3 local;
                uint32_t angle;
                Vector3 direction = {0};
    direction.x = object->velocity.x;
    direction.y = 0.0f;
    direction.z = object->velocity.z;
                {
const float length = Vector3_NormalizeInPlace(&(direction));
                Vector3 firstAxis;
                VFCL_CrossProduct(&direction, &normal, &firstAxis);
                VFCL_NormalizeVectorUnchecked(&firstAxis);

                VFCL_CrossProduct(&firstAxis, &normal, &secondAxis);
                {
Matrix4x4 basis = {0};
    basis.rows[0].x = firstAxis.x;
    basis.rows[0].y = firstAxis.y;
    basis.rows[0].z = firstAxis.z;
    basis.rows[0].w = 0.0f;
    basis.rows[1].x = normal.x;
    basis.rows[1].y = normal.y;
    basis.rows[1].z = normal.z;
    basis.rows[1].w = 0.0f;
    basis.rows[2].x = secondAxis.x;
    basis.rows[2].y = secondAxis.y;
    basis.rows[2].z = secondAxis.z;
    basis.rows[2].w = 0.0f;
    basis.rows[3].x = 0.0f;
    basis.rows[3].y = 0.0f;
    basis.rows[3].z = 0.0f;
    basis.rows[3].w = 1.0f;
                LoadMatrix(&basis);
                VFCL_TransposeCurrentMatrix();

                Matrix4x4_Transform(&(direction), &(local));
                angle = ArcTan2Fixed(local.y, local.z) & 0xffffU;
                {
const int32_t rotation = angle > 0x4000U && angle < 0xc000U ? 0x8000 - ((int32_t)(angle)) : -((int32_t)(angle));
                Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(rotation)));
                Matrix4x4_Multiply(&basis);
                Matrix4x4_Transform(&(direction), &(local));
                VFCL_ScaleVector(&object->velocity, &local, length);
            
}

}

}
} else {
                Vector3 along;
                float scale;
                Vector3 acceleration;
                Vector3 down = {0.0f, -1.0f, 0.0f};
                VFCL_CrossProduct(&down, &normal, &down);
                VFCL_NormalizeVectorUnchecked(&down);

                VFCL_CrossProduct(&down, &normal, &along);
                if (along.y > 0.0f) {
                    along.x = -along.x;
                    along.y = -along.y;
                    along.z = -along.z;
                }
                {
    down.x = 0.0f;
    down.y = -1.0f;
    down.z = 0.0f;
}
                scale = njInnerProduct(&down, &along) * 0.032666665f;

                VFCL_ScaleVector(&acceleration, &along, scale);
                object->velocity.x += acceleration.x;
                object->velocity.y += acceleration.y;
                object->velocity.z += acceleration.z;
            }
            {
    ahead.x = object->position.x + object->velocity.x;
    ahead.y = object->position.y + 10.0f;
    ahead.z = object->position.z + object->velocity.z;
}
            aheadFloor = vfGetCharacterGroundHeight(nullptr, &ahead) + definition->groundOffset;
            if (!(object->position.y + object->velocity.y > aheadFloor + 0.01f)) {
                if ((aheadFloor - object->position.y) - object->velocity.y > 0.14999999f) {
                    object->velocity.x = 0.0f;
                    object->velocity.z = 0.0f;
                    object->velocity.y = floor - object->position.y;
                } else {
                    object->velocity.y = aheadFloor - object->position.y;
                }
            }
        }
    
}

}
}
    object->position.x += object->velocity.x;
    object->position.y += object->velocity.y;
    object->position.z += object->velocity.z;
    if (SHEN_FABS(object->velocity.x) < 0.01f && SHEN_FABS(object->velocity.z) < 0.01f) {
        object->velocity.x = 0.0f;
        object->velocity.z = 0.0f;
    }

}
}

void vfclFilterObjectHit(FightingMotionWorkPrefix *actor, VFStageObject *object);

static bool StageObjectMovingFast(SHEN_CREF(Vector3) velocity) {
    const float limit = 0.02f;
    return (0.0f > velocity.x ? -velocity.x : velocity.x) > limit || (0.0f > velocity.y ? -velocity.y : velocity.y) > limit ||
        (0.0f > velocity.z ? -velocity.z : velocity.z) > limit;
}

void vfclResolveStageObjectResponse(VFStageObject *object, VFMADataPrefix *game, VFStageHitProbe *probe) {
    if ((object->definition->flags & (object->mode ? 4U : 2U)) == 0)
        return;
    vfclCheckStageObjectProximity(object, probe);
    if ((probe->hitState & 8U) != 0) {
        VFStageObject *const other = probe->other;
        if (!object->mode && (object->retained08 & 0x80U) != 0 &&
            ((object->retained08 & 0x20U) != 0 ||
                ((object->retained08 & 0x10U) != 0 && StageObjectMovingFast(object->velocity) &&
                    SHEN_FMA(object->velocity.x, other->position.x - probe->position.x, (other->position.z - probe->position.z) * object->velocity.z) >
                        0.0f))) {
            Vector3 direction = {0};
    direction.x = -object->velocity.x;
    direction.y = 0.0f;
    direction.z = -object->velocity.z;
            vfclSnapStageObjectYaw(object, &direction);
            vfclBreakStageObject(object);
        }
        object->flags &= ~2U;
        vfResetStageObjectAcceleration(object);
        object->position.x = probe->position.x;
        object->position.z = probe->position.z;
        if (!other->mode && (other->retained08 & 0x80U) != 0 &&
            ((other->retained08 & 0x20U) != 0 || ((other->retained08 & 0x10U) != 0 && StageObjectMovingFast(object->velocity)))) {
            Vector3 direction = {0};
    direction.x = object->velocity.x;
    direction.y = 0.0f;
    direction.z = object->velocity.z;
            vfclSnapStageObjectYaw(other, &direction);
            vfclBreakStageObject(other);
            other->velocity.x = 0.0f;
            other->velocity.z = 0.0f;
            other->contactDisplacement.x = 0.0f;
            other->contactDisplacement.y = 0.0f;
            other->flags &= ~2U;
            vfResetStageObjectAcceleration(other);
        } else {
            other->flags &= ~2U;
            vfResetStageObjectAcceleration(other);
            if ((other->retained08 & 1U) != 0 && (other->flags & 1U) == 0) {
                other->velocity.x = other->velocity.x + object->velocity.x;
                other->velocity.z = other->velocity.z + object->velocity.z;
                other->contactDisplacement.x = other->contactDisplacement.x + object->contactDisplacement.x;
                other->contactDisplacement.y = other->contactDisplacement.y + object->contactDisplacement.y;
                if ((other->definition->flags & 0x40U) != 0) {
                    Vector3 slide;
                    VFCL_RotateStageObjectVector(other, &other->velocity);
                    {
    slide.x = other->contactDisplacement.x;
    slide.y = 0.0f;
    slide.z = other->contactDisplacement.y;
}
                    VFCL_RotateStageObjectVector(other, &slide);
                    other->contactDisplacement.x = slide.x;
                    other->contactDisplacement.y = slide.z;
                }
            }
        }
        object->velocity.x = 0.0f;
        object->velocity.z = 0.0f;
    } else {
        vfclCheckStageWorldHit(object, probe);
        if ((probe->hitState & 3U) != 0) {
            if (!object->mode && (object->retained08 & 0x100U) != 0 &&
                ((object->retained08 & 0x20U) != 0 || ((object->retained08 & 0x10U) != 0 && StageObjectMovingFast(object->velocity)))) {
                Vector3 direction = {0};
    direction.x = -object->velocity.x;
    direction.y = 0.0f;
    direction.z = -object->velocity.z;
                vfclSnapStageObjectYaw(object, &direction);
                vfclBreakStageObject(object);
            }
            object->flags &= ~2U;
            vfResetStageObjectAcceleration(object);
            object->position.x = probe->position.x;
            object->position.z = probe->position.z;
            object->velocity.x = 0.0f;
            object->velocity.z = 0.0f;
        } else {
            vfclCheckStageActors(object, probe, game);
            if ((probe->hitState & 4U) != 0) {
                FightingMotionWorkPrefix *const actor = probe->actor;
                object->retained10 |= 1U << ((uint8_t)(actor->slotIndex));
                vfclFilterObjectHit(actor, object);
                if (!object->mode && (object->retained08 & 0x40U) != 0) {
                    if ((object->retained08 & 0x20U) != 0 || ((object->retained08 & 0x10U) != 0 && StageObjectMovingFast(object->velocity))) {
                        Vector3 direction = {0};
    direction.x = -object->velocity.x;
    direction.y = 0.0f;
    direction.z = -object->velocity.z;
                        vfclSnapStageObjectYaw(object, &direction);
                        vfclBreakStageObject(object);
                    } else if ((object->retained08 & 0x200U) != 0 &&
                        ((actor->u10.hitStateFlags2 & 0x80000U) != 0 ||
                            ((actor->u10.hitStateFlags2 & 0x10U) != 0 && (actor->u10.hitStateFlags2 & 0x4000U) != 0))) {
                        Vector3 direction = {0};
    direction.x = -object->velocity.x;
    direction.y = 0.0f;
    direction.z = -object->velocity.z;
                        vfclSnapStageObjectYaw(object, &direction);
                        vfclBreakStageObject(object);
                    }
                }
                object->flags &= ~2U;
                vfResetStageObjectAcceleration(object);
                object->position.x = probe->position.x;
                object->position.z = probe->position.z;
                object->velocity.x = 0.0f;
                object->velocity.z = 0.0f;
            }
        }
    }
    object->contactDisplacement.x = 0.0f;
    object->contactDisplacement.y = 0.0f;
}

void vfclProcessStageHit(VFStageObject *object, FightingMotionWorkPrefix *actor, uint8_t guardState, int16_t hitParameter, int8_t hitDamage) {
    FightingMotionWorkPrefix attacker;
    g_vfStageObjectHandledSlots |= 1U << (int8_t)actor->slotIndex;
    {
FightingMotionWorkPrefix *const owner = vfclFindStageCharacterActor(object->hitCharacter, actor->game);
    if ((object->flags & 1U) != 0 && owner && (object->retained08 & 0x4000U) != 0) {
        VFCL_ApplyImpact(owner, actor);
        return;
    }
    memset(&attacker, 0, sizeof(attacker));
    attacker.game = actor->game;
    {
FightingMotionWorkPrefix *const target = actor->target;
    FightingMotionWorkPrefix *const source = actor->u.hitSourceActor;
    actor->target = &attacker;
    actor->u.hitSourceActor = &attacker;
    attacker.target = actor;
    attacker.u.hitSourceActor = actor;
    attacker.u10.hitStateFlags2 = 0x100U;
    if (guardState == 0xffU) {
        const float ground = vfGetCharacterGroundHeight(nullptr, &object->position);
        if (0.59999996f > object->position.y - ground)
            guardState = 2;
        else if (object->position.y - ground > 1.1999999f)
            guardState = 0;
        else
            guardState = 1;
    }
    if (((uint16_t)(hitParameter)) >= 8 && ((uint16_t)(hitParameter)) <= 15)
        attacker.hitParameter = ((uint16_t)(1U << ((uint16_t)(hitParameter))));
    attacker.guardState = guardState;
    switch (guardState) {
    case 0:
        attacker.hitParameter |= 0x1eU;
        break;
    case 1:
        attacker.hitParameter |= 0x1fU;
        break;
    case 2:
        attacker.hitParameter |= 0x20U;
        break;
    }
    attacker.hitDirectionAngle = ArcTan2Fixed(object->position.x - actor->u2.contactCurrentPosition.x, object->position.z - actor->u2.contactCurrentPosition.z);
    attacker.hitDamage = ((uint8_t)(hitDamage));
    attacker.guardLevel = 100;
    attacker.postReactionAnimationId = 0x11c;
    VFCL_ApplyImpact(&attacker, actor);
    actor->target = target;
    actor->u.hitSourceActor = source;

}

}
}

void vfclFilterObjectHit(FightingMotionWorkPrefix *actor, VFStageObject *object) {
    uint32_t hitState;
    if ((((uint32_t)(g_vfStageObjectHandledSlots)) & (1U << (int8_t)actor->slotIndex)) != 0)
        return;
    hitState = actor->u10.hitStateFlags2;
    if ((hitState & 0x10064000U) != 0 || (actor->moveFlags & 0x40000U) != 0 ||
        ((hitState & 0x80000U) != 0 && (actor->u.hitSourceActor->u10.hitStateFlags2 & 0x40000U) != 0))
        return;
    if (object->hitCharacter == actor->character)
        return;
    {
const VFStageObjectDefinition *const definition = object->definition;
    if ((object->flags & 1U) != 0 && (object->retained08 & 0x4000U) != 0) {
        uint32_t category;
        int32_t probe;
        const VFContactVolumeRecord *records;
        FightingMotionWorkPrefix *const owner = vfclFindStageCharacterActor(object->hitCharacter, actor->game);
        if (!owner)
            return;
        category = vfGetActorMoveCategory(owner);
        records = actor->contactVolumeRecords;
        for (probe = 0; probe < 19; probe++) {
            if (records[probe].node == ((uint8_t)(definition->boneId)) && (records[probe].mask & category) != 0)
                goto hit;
        }
        return;
    } else if ((object->retained08 & 0x2000U) == 0) {
        if ((object->retained08 & 0x1000U) == 0)
            return;
        if (!((0.0f > object->velocity.x ? -object->velocity.x : object->velocity.x) > 0.02f ||
                (0.0f > object->velocity.y ? -object->velocity.y : object->velocity.y) > 0.02f ||
                (0.0f > object->velocity.z ? -object->velocity.z : object->velocity.z) > 0.02f))
            return;
        if (!(SHEN_FMA(object->velocity.x, actor->u2.contactCurrentPosition.x - object->position.x,
                  (actor->u2.contactCurrentPosition.z - object->position.z) * object->velocity.z) > 0.0f))
            return;
    }
hit:
    vfclProcessStageHit(object, actor, ((uint8_t)(definition->hitReactionGuardType)), definition->hitParameter, definition->hitGuardStrength);
    if (definition->hitReactionSoundCommand)
        shenExecuteAICACommand(definition->hitReactionSoundCommand, 0, 0);

}
}

void vfclResolveStageObjectMotion(VFStageObject *object, VFMADataPrefix *game, VFStageHitProbe *probe) {
    float ground;
    if ((object->flags & 1U) != 0) {
        vfclUpdateAttachedStageObject(object, game);
        probe->hitState |= 0x10U;
    } else if ((object->definition->flags & 0x80000000U) != 0) {
        vfclUpdateStageObjectGroundMotion(object);
        probe->hitState |= 0x10U;
    } else {
        vfclAdvanceStageObjectSimple(object, probe);
    }
    if ((object->flags & 1U) == 0 && (probe->hitState & 0x10U) != 0)
        vfclResolveStageObjectResponse(object, game, probe);
    ground = vfGetCharacterGroundHeight(nullptr, &object->position);
    if (object->position.y > ground + object->definition->groundOffset) {
        object->flags &= ~0x18U;
    } else if ((object->flags & 8U) != 0) {
        object->flags &= ~0x10U;
    } else {
        if (-0.13066666f > object->velocity.y && object->definition->landingSoundCommand)
            shenExecuteAICACommand(object->definition->landingSoundCommand, 0, 0);
        object->flags = (object->flags | 0x18U) & ~2U;
    }
}

void vfclCreateStageAngularVelocity(VFStageObject *object, const Vector3 *direction) {
    Vector3 up;
    Vector3 axis;
    Matrix4x4 matrix;
    Vector3i rotation;
    const float amount = ((float)(object->definition->rotationAmount)) * VFCL_VectorLength(direction);
    const uint16_t pitch = ((uint16_t)(TruncateToInt32(amount)));
    InitializeTransformConstants();
    Matrix4x4_RotateAroundY_Wrapper(ArcTan2Fixed(direction->x, direction->z));
    Matrix4x4_RotateAroundX_Wrapper(pitch);
    {
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
}

    Matrix4x4_Transform(&(up), &(axis));
    InitializeTransformConstants();
    VFCL_AlignCurrentMatrix(&up, &axis);

    GetMatrix(&matrix);

    Matrix4x4_ExtractEulerAngles(&matrix, &rotation);
    InitializeTransformConstants();
    Matrix4x4_SetViewMatrixFromEuler(rotation.y, rotation.x, rotation.z);
    Matrix4x4_SetViewMatrixFromEuler(object->u.rotation.y, object->u.rotation.x, object->u.rotation.z);
    GetMatrix(&matrix);
    Matrix4x4_ExtractEulerAngles(&matrix, &object->u.rotation);
    object->u1.angularVelocity = rotation;
    object->flags |= 0x20U;
}

void vfclAdjustStageAngularVelocity(VFStageObject *object, const Vector3 *direction) {
    Vector3 axis;
    Matrix4x4 matrix;
    const float amount = ((float)(object->definition->rotationAmount)) * VFCL_VectorLength(direction);
    int32_t pitch = ((uint16_t)(TruncateToInt32(amount)));
    InitializeTransformConstants();
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(0U - ((uint32_t)(object->u.rotation.y)))));

    Matrix4x4_Transform(&(*direction), &(axis));
    if (axis.z < 0.0f)
        pitch = -pitch;
    InitializeTransformConstants();
    Matrix4x4_SetViewMatrixFromEuler(object->u.rotation.y, object->u.rotation.x, object->u.rotation.z);
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(pitch)));
    {
    object->u1.angularVelocity.x = pitch;
    object->u1.angularVelocity.y = 0;
    object->u1.angularVelocity.z = 0;
}
    object->flags |= 0x40U;

    GetMatrix(&matrix);
    VFCL_ExtractPlanarEuler(&matrix, &object->u.rotation);
}

void vfclReapplyStageAngularVelocity(VFStageObject *object) {
    Matrix4x4 matrix;
    InitializeTransformConstants();
    if ((object->flags & 0x20U) != 0) {
        Matrix4x4_SetViewMatrixFromEuler(object->u1.angularVelocity.y, object->u1.angularVelocity.x, object->u1.angularVelocity.z);
        Matrix4x4_SetViewMatrixFromEuler(object->u.rotation.y, object->u.rotation.x, object->u.rotation.z);
    } else {
        Matrix4x4_SetViewMatrixFromEuler(object->u.rotation.y, object->u.rotation.x, object->u.rotation.z);
        Matrix4x4_SetViewMatrixFromEuler(object->u1.angularVelocity.y, object->u1.angularVelocity.x, object->u1.angularVelocity.z);
    }

    GetMatrix(&matrix);
    Matrix4x4_ExtractEulerAngles(&matrix, &object->u.rotation);
}

void VFCL_UpdateStageObjectPhysics(VFMADataPrefix *game) {
    VFStageObject *object;
    for (object = g_vfStageObjects; object; object = object->next) {
        Vector3 direction;
        VFStageHitProbe probe;
        probe.hitState = 0;
        probe.position = object->position;
        {
const VFStageObjectDefinition *const definition = object->definition;
        vfclResolveStageObjectMotion(object, game, &probe);
        if ((probe.hitState & 0x10U) == 0)
            continue;
        {
    direction.x = object->position.x - probe.position.x;
    direction.y = object->position.y - probe.position.y;
    direction.z = object->position.z - probe.position.z;
}
        if (direction.x != 0.0f || direction.z != 0.0f) {
            if ((object->flags & 8U) != 0) {
                if ((definition->flags & 0x20U) != 0)
                    vfclCreateStageAngularVelocity(object, &direction);
                else if ((definition->flags & 0x40U) != 0)
                    vfclAdjustStageAngularVelocity(object, &direction);
            }
        } else if (direction.y == 0.0f) {
            vfResetStageObjectAcceleration(object);
        }
        if ((object->flags & 0x60U) != 0 && ((definition->flags & 0x60U) == 0 || (object->flags & 8U) == 0))
            vfclReapplyStageAngularVelocity(object);
        CHAR_SetWorldPosition(object->currentCharacter, &object->position);
        CHAR_SetWorldRotation(object->currentCharacter, &object->u.rotation);
        vfAdvanceStageObject(object);
    
}
}
}

void VFCL_CheckAllStageIntersections(VFMADataPrefix *game) {
    int32_t slot;
    for (slot = 0; slot < 4; ++slot) {
        VFStageObject *object;
        FightingMotionWorkPrefix *actor;
        if (!game->characters[slot])
            continue;
        actor = game->actors[slot];
        for (object = g_vfStageObjects; object; object = object->next) {
            float x;
            float z;
            if (!((!object->mode && (object->definition->flags & 2U) != 0) || (object->mode && (object->definition->flags & 4U) != 0)))
                continue;
            if ((object->flags & 1U) != 0 && (object->hitCharacter == actor->character || (actor->u10.hitStateFlags2 & 0xc4000U) != 0))
                continue;
            if (!vfclCheckStageActorContact(object, actor, 0))
                continue;
            vfclFilterObjectHit(actor, object);
            if (!object->mode && (object->retained08 & 0x40U) != 0) {
                if ((object->retained08 & 0x20U) != 0) {
                    vfclBreakStageObject(object);
                    if (!((!object->mode && (object->definition->flags & 2U) != 0) || (object->mode && (object->definition->flags & 4U) != 0)))
                        continue;
                } else if ((object->retained08 & 0x10U) != 0 &&
                           ((0.0f > object->velocity.x ? -object->velocity.x : object->velocity.x) > 0.02f ||
                               (0.0f > object->velocity.y ? -object->velocity.y : object->velocity.y) > 0.02f ||
                               (0.0f > object->velocity.z ? -object->velocity.z : object->velocity.z) > 0.02f) &&
                           SHEN_FMA(object->velocity.x, actor->u2.contactCurrentPosition.x - object->position.x,
                               (actor->u2.contactCurrentPosition.z - object->position.z) * object->velocity.z) > 0.0f) {
                    vfclBreakStageObject(object);
                    if (!((!object->mode && (object->definition->flags & 2U) != 0) || (object->mode && (object->definition->flags & 4U) != 0)))
                        continue;
                } else if ((object->retained08 & 0x200U) != 0 &&
                           ((actor->u10.hitStateFlags2 & 0x80000U) != 0 || ((actor->u10.hitStateFlags2 & 0x10U) != 0 && (actor->u10.hitStateFlags2 & 0x4000U) != 0))) {
                    vfclBreakStageObject(object);
                    if (!((!object->mode && (object->definition->flags & 2U) != 0) || (object->mode && (object->definition->flags & 4U) != 0)))
                        continue;
                }
            }
            object->retained10 |= 1U << actor->slotIndex;
            vfclUpdateStageObjectSeparation(actor, object);
            if ((object->retained08 & 1U) != 0 && (object->flags & 1U) == 0) {
                float fraction = 1.0f - object->definition->launchResponse * 0.044999998f;
                if (0.0f > fraction)
                    fraction = 0.0f;
                x = -((1.0f - fraction) * object->contactDisplacement.x);
                z = -((1.0f - fraction) * object->contactDisplacement.y);
                if ((object->definition->flags & 0x40U) != 0) {
                    Vector3 slide;
                    slide.x = object->contactDisplacement.x;
                    slide.y = 0.0f;
                    slide.z = object->contactDisplacement.y;
                    VFCL_RotateStageObjectVector(object, &slide);
                    object->contactDisplacement.x = slide.x * fraction;
                    object->contactDisplacement.y = slide.z * fraction;
                } else {
                    object->contactDisplacement.x *= fraction;
                    object->contactDisplacement.y *= fraction;
                }
            } else {
                x = -object->contactDisplacement.x;
                z = -object->contactDisplacement.y;
                object->contactDisplacement.x = 0.0f;
                object->contactDisplacement.y = 0.0f;
            }
            if (vfclStageActorWouldHitMap(actor, x, z)) {
                VFCL_MoveActorContact(actor, actor->previousContactPosition.x - actor->u2.contactCurrentPosition.x,
                    actor->previousContactPosition.z - actor->u2.contactCurrentPosition.z);
                break;
            }
            VFCL_MoveActorContact(actor, x, z);
        }
    }
}

#endif
