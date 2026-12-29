#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/player_control_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/map_state_retail_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_PASSPORT)
constexpr CollisionIntersection kCollisionIntersections[] = {
#include "s1/collision_intersections_dc.inc"
};
#endif

AuxiliaryCollisionRecord g_auxiliaryCollisionRecords[kAuxiliaryCollisionCapacity] = SHEN_ZERO;
int32_t g_auxiliaryCollisionCount = 0;
int32_t g_auxiliaryCollisionIndex = 0;
uint32_t g_skipAuxiliaryCollisionRefresh = 0;
MapQueryGridBinding g_collisionGridBindings[6] = SHEN_ZERO;
PlayerCollisionCache g_playerCollisionCache = SHEN_ZERO;

void COLS_RefreshAuxiliaryCollisionShapes() {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (g_skipAuxiliaryCollisionRefresh) {
        g_skipAuxiliaryCollisionRefresh = 0;
        return;
    }
    g_auxiliaryCollisionCount = 0;
    COLS_CollectCycleCollisionShapes(control->ryo);
    COLS_CollectIntersectionCollisionShapes();
    COLS_CollectCharacterCollisionShapes();
}

CollisionLineQuery *COLS_GetPolylineHit() {
    return &g_collisionPolylineHit;
}

const int32_t *COLS_ResolveSelectedCollisionFunction() {
    if (g_selectedCollisionFunction && *g_selectedCollisionFunction == CQ_Polyline)
        g_selectedCollisionFunction = ((const int32_t *)(COLS_GetPolylineHit()));
    return g_selectedCollisionFunction;
}

#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT) || SHENMUE_IS_DEMO
int32_t COLS_TestShapeIntersection(const void *first, const void *second) {
    int32_t high = *((const int32_t *)(first));
    int32_t low = *((const int32_t *)(second));
    first = ((const int32_t *)(first)) + 1;
    second = ((const int32_t *)(second)) + 1;
    if (low > high) {
        const void *saved;
        int32_t mode;
        saved = first;
        mode = high;
        first = second;
        second = saved;
        high = low;
        low = mode;
    }
    high -= low;
    return kCollisionIntersections[low * 9 + high - (((uint32_t)((low - 1) * low)) >> 1)](first, second);
}
#endif

void CHAR_WorldToLocalPoint(Character *character, const Vector3 *world, Vector3 *local) {
    CharacterNode *node;
    const float *source = &world->x;
    local->x = *source++;
    local->y = *source++;
    local->z = *source;
    node = character->entity.node.child;
    if (!node)
        return;
    WorldToEntityLocalPoint(node, local);
}

void CHAR_LocalToWorldPoint(Character *character, const Vector3 *local, Vector3 *world) {
    CharacterNode *node;
#if defined(SHENMUE_S1_SHC)
    const float *source = &local->x;
    world->x = *source++;
    world->y = *source++;
    world->z = *source;
    node = character->entity.node.child;
    if (node)
        LocalToEntityWorldPoint(node, world);
#else
    *world = *local;
    node = CHAR_GetTransformNode(character);
    if (node->child)
        LocalToEntityWorldPoint(node->child, world);
#endif
}

void COLS_TransformCharacterParallelogram(Character *character, const CollisionQuery *input, CollisionQuery *output) {
    Vector3 origin;
    Vector3 endpoint;
    Vector3 transformedOrigin;
    Vector3 transformedEndpoint;
    output->mode = input->mode;
    origin.y = 0.0f;
    origin.x = input->shape.parallelogram.origin.x;
    origin.z = input->shape.parallelogram.origin.y;
    endpoint.y = 0.0f;
    endpoint.x = input->shape.parallelogram.origin.x + input->shape.parallelogram.edgeA.x;
    endpoint.z = input->shape.parallelogram.origin.y + input->shape.parallelogram.edgeA.y;

    CHAR_WorldToLocalPoint(character, &origin, &transformedOrigin);
    CHAR_WorldToLocalPoint(character, &endpoint, &transformedEndpoint);
    output->shape.parallelogram.origin.x = transformedOrigin.x;
    output->shape.parallelogram.origin.y = transformedOrigin.z;
    output->shape.parallelogram.edgeA.x = transformedEndpoint.x - transformedOrigin.x;
    output->shape.parallelogram.edgeA.y = transformedEndpoint.z - transformedOrigin.z;
    endpoint.x = input->shape.parallelogram.origin.x + input->shape.parallelogram.edgeB.x;
    endpoint.z = input->shape.parallelogram.origin.y + input->shape.parallelogram.edgeB.y;
    CHAR_WorldToLocalPoint(character, &endpoint, &transformedEndpoint);
    output->shape.parallelogram.edgeB.x = transformedEndpoint.x - transformedOrigin.x;
    output->shape.parallelogram.edgeB.y = transformedEndpoint.z - transformedOrigin.z;
}

void COLS_CollectCharacterCollisionShapes() {
    Character *character;
    const CollisionQuery *source = COLS_BeginCharacterCollisionShape(&character);
    while (source && g_auxiliaryCollisionCount < kAuxiliaryCollisionCapacity) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (control->ryo != character && source->mode == CQ_Circle && MOTN_getMOTM(character)) {
            CollisionQuery *query;
            AuxiliaryCollisionRecord *record = &(g_auxiliaryCollisionRecords[g_auxiliaryCollisionCount]);
            record->kind = 1;
            record->flags04 = 0;
            record->flags08 = 0;
            record->flags0c = 0;
            record->distance = 0.0f;
            query = &record->shape;
            ++g_auxiliaryCollisionCount;
            query->mode = CQ_Circle;
            query->shape.circle.center.x = source->shape.circle.center.x;
            query->shape.circle.center.y = source->shape.circle.center.y;
            query->shape.circle.radius = source->shape.circle.radius;
        }
        source = COLS_NextCharacterCollisionShape(&character);
    }
}

void COLS_CollectCycleCollisionShapes(Character *character) {
    const int32_t group = CHAR_GetLayer(character);
    MobjCycle *cycle = GetFirstCollisionCycle();
    while (cycle && g_auxiliaryCollisionCount < kAuxiliaryCollisionCapacity) {
        if (CHAR_GetLayer(cycle->obj) == group) {
            AuxiliaryCollisionRecord *record;
            CollisionQuery *query;
            Vector3 position;
            CHAR_GetPosition(cycle->obj, &position);
            record = &(g_auxiliaryCollisionRecords[g_auxiliaryCollisionCount]);
            record->kind = 0;
            record->flags04 = 0;
            record->flags08 = 0;
            record->flags0c = 0;
            record->distance = 0.0f;
            ++g_auxiliaryCollisionCount;
            query = &record->shape;
            if (SHEN_FABS(cycle->steeringHalfDepth) < 1.1920929e-07f) {
                query->mode = CQ_Circle;
                query->shape.circle.center.x = position.x;
                query->shape.circle.center.y = position.z;
                query->shape.circle.radius = cycle->steeringHalfWidth;
            } else {
                Vector2 angle;
                float offset;
                float xOffset;
                float zOffset;
                query->mode = CQ_Parallelogram;

                CalculateFixedSinCos(((uint32_t)(cycle->desiredPathYaw)), &angle);
                query->shape.parallelogram.edgeA.x = (cycle->steeringHalfDepth * angle.y) * 2.0f;
                query->shape.parallelogram.edgeA.y = -((cycle->steeringHalfDepth * angle.x) * 2.0f);
                query->shape.parallelogram.edgeB.x = (cycle->steeringHalfWidth * angle.x) * 2.0f;
                query->shape.parallelogram.edgeB.y = (cycle->steeringHalfWidth * angle.y) * 2.0f;
                offset = -GetMoveObjectCollisionOffset(cycle);
                xOffset = angle.x * offset;
                zOffset = angle.y * offset;
                query->shape.parallelogram.origin.x = (position.x + xOffset) - (query->shape.parallelogram.edgeA.x + query->shape.parallelogram.edgeB.x) * 0.5f;
                query->shape.parallelogram.origin.y = (position.z + zOffset) - (query->shape.parallelogram.edgeA.y + query->shape.parallelogram.edgeB.y) * 0.5f;
            }
        }
        cycle = GetNextCollisionCycle();
    }
}

void COLS_CollectIntersectionCollisionShapes() {
    IntersectionEntry *volume = GetFirstIntersectionVolume();
    while (volume && g_auxiliaryCollisionCount < kAuxiliaryCollisionCapacity) {
        CollisionQuery *query;
        AuxiliaryCollisionRecord *record = &(g_auxiliaryCollisionRecords[g_auxiliaryCollisionCount]);
        record->kind = 0;
        record->flags04 = 0;
        record->flags08 = 0;
        record->flags0c = 0;
        record->distance = 0.0f;
        ++g_auxiliaryCollisionCount;
        query = &record->shape;
        if (SHEN_FABS(volume->halfDepth) < 1.1920929e-07f) {
            query->mode = CQ_Circle;
            query->shape.circle.center.x = volume->position.x;
            query->shape.circle.center.y = volume->position.z;
            query->shape.circle.radius = volume->halfWidth;
        } else {
            Vector2 angle;
            float zOffset;
            float xOffset;
            query->mode = CQ_Parallelogram;

            CalculateFixedSinCos(volume->yaw, &angle);
            query->shape.parallelogram.edgeA.x = (volume->halfDepth * angle.y) * 2.0f;
            query->shape.parallelogram.edgeA.y = -((volume->halfDepth * angle.x) * 2.0f);
            query->shape.parallelogram.edgeB.x = (volume->halfWidth * angle.x) * 2.0f;
            query->shape.parallelogram.edgeB.y = (volume->halfWidth * angle.y) * 2.0f;

            if (SHEN_FABS(volume->yawOffset) < 1.1920929e-07f) {
                zOffset = 0.0f;
                xOffset = 0.0f;
            } else {
                zOffset = volume->yawOffset * angle.y;
                xOffset = volume->yawOffset * angle.x;
            }
            query->shape.parallelogram.origin.x = (volume->position.x + xOffset) - (query->shape.parallelogram.edgeA.x + query->shape.parallelogram.edgeB.x) * 0.5f;
            query->shape.parallelogram.origin.y = (volume->position.z + zOffset) - (query->shape.parallelogram.edgeA.y + query->shape.parallelogram.edgeB.y) * 0.5f;
        }
        volume = GetNextIntersectionVolume();
    }
}

#if SHENMUE_IS_S1
void COLS_NoOp_7() {
}
#endif

#if defined(SHENMUE_S1_SHC)
void CPCT_StorePlayerCollisionCache(SHEN_CONST CollisionQuery *shape, int32_t source, int32_t result);

#endif

int32_t navTestCharacterCollision(SHEN_CONST CollisionQuery *query, SHEN_CONST CollisionQuery **hit) {
    Character *character;
    const CollisionQuery *shape = COLS_BeginMovingCharacterCollisionShape(&character);
    while (shape) {
        if (COLS_TestShapeIntersection(shape, query) == 1) {
            *hit = shape;
#if defined(SHENMUE_S1_SHC)
            CPCT_StorePlayerCollisionCache(shape, 2, 0);
#else
            g_playerCollisionCache.shape = shape;
            g_playerCollisionCache.source = 2;
            g_playerCollisionCache.result = 0;
            g_navigationHitCacheValid = 1;
#endif
            return 1;
        }
        shape = COLS_NextMovingCharacterCollisionShape(&character);
    }
    return 0;
}

int32_t navTestAuxiliaryCollision(SHEN_CONST CollisionQuery *query, SHEN_CONST CollisionQuery **hit) {
    const CollisionQuery *shape;
    g_auxiliaryCollisionIndex = 0;
    shape = COLS_NextAuxiliaryCollisionShape();
    while (shape) {
        if (COLS_TestShapeCircle(shape, &query->shape.circle) == 1) {
            *hit = shape;
#if defined(SHENMUE_S1_SHC)
            CPCT_StorePlayerCollisionCache(shape, 2, 0);
#else
            g_playerCollisionCache.shape = shape;
            g_playerCollisionCache.source = 2;
            g_playerCollisionCache.result = 0;
            g_navigationHitCacheValid = 1;
#endif
            return 1;
        }
        shape = COLS_NextAuxiliaryCollisionShape();
    }
    return 0;
}

int32_t navGetCollisionFacingDifference(SHEN_CONST CollisionQuery *shape) {
    int32_t facing;
    Vector3 position;
    float x;
    float z;
    Vector2 point;
    if (!COLS_GetShapeRepresentativePoint(&point, shape))
        return 0x8000;
    facing = charaGetWorldYaw(g_playerCharacter);

    CHAR_GetPosition(g_playerCharacter, &position);
    x = position.x - point.x;
    z = position.z - point.y;
    if (SHEN_FABS(x) < 0.001f && SHEN_FABS(z) < 0.001f)
        return 0x8000;
    return ((int16_t)(ArcTan2Fixed(x, z) - ((int16_t)(facing))));
}

int32_t navTestCollisionAtPoint(const Vector3 *position, const uint8_t *mask, float radius) {
    SHEN_CONST CollisionQuery *hit;
    CollisionQuery query;
    query.mode = CQ_Circle;
    query.shape.circle.center.x = position->x;
    query.shape.circle.center.y = position->z;
    query.shape.circle.radius = radius;
    if (g_navigationMapCollisionEnabled && navTestCollisionCache(&query, 1, nullptr) >= 0)
        return 1;

    if (g_navigationCharacterCollisionEnabled &&
        (navTestCollisionCache(&query, 2, &hit) >= 0 || navTestCharacterCollision(&query, &hit) == 1 || navTestAuxiliaryCollision(&query, &hit) == 1)) {
        int32_t limit;
        if (hit->mode == CQ_Circle)
            limit = 0x4000;
        else
            limit = 0x6000;
        if ((navGetCollisionFacingDifference(hit) < 0 ? -navGetCollisionFacingDifference(hit) : navGetCollisionFacingDifference(hit)) < limit)
            return 1;
    }
    if (g_navigationMapCollisionEnabled && navTestMapCollisionQuery(&query, mask) >= 0)
        return 1;
    return 0;
}

int32_t navTestCollisionCache(SHEN_CONST CollisionQuery *query, uint32_t flags, SHEN_CONST CollisionQuery **hit) {
    if (g_navigationHitCacheValid) {
        if ((flags & 1U) && g_playerCollisionCache.source == 1) {
            CollisionQuery normalized;
            COLS_NormalizeQuery(&normalized, query);
            if (COLS_TestShapeIntersection(&normalized, g_playerCollisionCache.shape) == 1)
                return g_playerCollisionCache.result;
        } else if ((flags & 2U) && g_playerCollisionCache.source == 2 && COLS_TestShapeIntersection(query, g_playerCollisionCache.shape) == 1) {
            *hit = g_playerCollisionCache.shape;
            return 0;
        }
    }
    return -1;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#pragma inline(CPCT_StorePlayerCollisionCache)
void CPCT_StorePlayerCollisionCache(SHEN_CONST CollisionQuery *shape, int32_t source, int32_t result) {
    g_playerCollisionCache.shape = shape;
    g_playerCollisionCache.source = (int16_t)source;
    g_playerCollisionCache.result = (int16_t)result;
    g_navigationHitCacheValid = 1;
}
#endif

int32_t navTestMapCollisionQuery(SHEN_CONST CollisionQuery *query, SHEN_CONST uint8_t *mask) {
    const int32_t result = COLS_QueryMapShape(query, mask);
    if (result != -1) {
        g_playerCollisionCache.shape = ((const CollisionQuery *)(COLS_ResolveSelectedCollisionFunction()));
        g_playerCollisionCache.source = 1;
        g_playerCollisionCache.result = ((int16_t)(result));
        g_navigationHitCacheValid = 1;
    }
    return result;
}

int32_t COLS_TestSegmentAgainstAuxiliaryShapes(float endX, float endZ, float startX, float startZ) {
    const CollisionQuery *shape;
    Vector4 line;
    line.x = endX;
    line.y = endZ;
    line.z = startX;
    line.w = startZ;
    shape = COLS_BeginAuxiliaryCollisionShape();
    while (shape) {
        if (shape->mode == CQ_Parallelogram && COLS_TestShapeLine(shape, ((const CollisionQueryLine *)(&line))))
            return 1;
        shape = COLS_NextAuxiliaryCollisionShape();
    }
    return 0;
}

int32_t ExecuteMathFnWrapper(const CollisionLineQuery *query, const uint8_t *mask) {
    const int32_t *entry;
    int32_t result;
    const SHEN_BYTE *collision;
    Vector2i *lo;
    Vector2i *hi;
    Vector2i *p;
    const MapQueryGridBinding *binding;
    Vector2i position;
    Vector2i maximum;
    Vector2i minimum;
    CollisionQuery normalized;
    if (!g_activeMapQuerySet || !g_activeMapQuerySet->collisionSize)
        return 0;

    COLS_NormalizeQuery(&normalized, query);
    lo = &minimum;
    hi = &maximum;
    result = 0;
    g_selectedCollisionFunction = nullptr;
    collision = ((const SHEN_BYTE *)(g_activeMapQuerySet->collision));

    if (COLS_GetQueryGridBounds(lo, hi, &normalized, 0) != 0)
        return 0;
    p = &position;
    binding = &(g_collisionGridBindings[0]);
    for (p->y = lo->y; p->y <= hi->y; ++p->y) {
        for (p->x = lo->x; p->x <= hi->x; ++p->x) {
            for (entry = ((const int32_t *)(((const SHEN_BYTE *)(binding->entries)) + binding->cellOffsets[binding->header->width * p->y + p->x]));
                 **(&entry) != -1; ++*(&entry)) {
                const int32_t *record = ((const int32_t *)(collision + **(&entry)));
                const int32_t category = *record++;
                if (mask && !(mask[category >> 3] & (1 << (category & 7))))
                    continue;
                if (COLS_TestShapeIntersection(&normalized, record)) {
                    g_selectedCollisionFunction = record;
                    result = 1;
                    goto done;
                }
            }
        }
    }
done:
    return result;
}

int32_t COLS_QueryMapShape(const void *query, const uint8_t *mask) {
    int32_t result;
    if (ExecuteMathFnWrapper(((const CollisionLineQuery *)(query)), mask))
        result = *((const int32_t *)(((const SHEN_BYTE *)(g_selectedCollisionFunction)) - 4));
    else
        result = -1;
    return result;
}

int32_t COLS_TestMapSegment(const Vector2 *start, const Vector2 *end, const uint8_t *mask) {
    CollisionQuery query;
    query.mode = CQ_Line;
    query.shape.line.end = *start;
    query.shape.line.start = *end;
    return ExecuteMathFnWrapper(((const CollisionLineQuery *)(&query)), mask);
}

uint32_t COLS_GetSoundMaterialAt(float x, float z) {
    Vector3 point;
    const int32_t *entry;
    MapQueryGridBinding *binding;
    int32_t cell;
    CollisionQuery query;
    uint32_t material;
    point.x = x;
    point.y = 0.0f;
    point.z = z;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&point, &point);
        MATRIX_CALL(Pop)(1);
    }
    material = 0;
    if (!g_activeMapQuerySet || !g_activeMapQuerySet->soundSize)
        return 0;

    query.mode = CQ_Point;
    query.shape.point.x = point.x;
    query.shape.point.y = -point.z;
    cell = COLS_GetPointGridCell(point.x, point.z, 4);
    if (cell < 0)
        return 0;
    binding = &(g_collisionGridBindings[4]);
    entry = ((const int32_t *)(((const SHEN_BYTE *)(binding->entries)) + binding->cellOffsets[cell]));
    for (; *entry != -1; ++entry) {
        uint32_t value;
        const uint32_t *const record = ((const uint32_t *)(((const SHEN_BYTE *)(g_activeMapQuerySet->sound)) + *entry));
        if (!COLS_TestShapeIntersection(&query, record + 1))
            continue;
        value = *record & 0xffffU;
        if (!g_collisionForecastFlag02) {
            const uint32_t kind = value % 100U;
            if (kind == 15U || kind == 19U || kind == 20U)
                continue;
        }
        if ((material & 0xffffU) < value)
            material = *record;
    }
    return material ? (material & 0xffff0000U) | ((material & 0xffffU) % 100U) : 0;
}

#endif
