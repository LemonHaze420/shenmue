#include "shenmue_dc.h"

#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterCollisionTokens[] = {"Level", "Adjust", "Contact", "Size", "Weight", nullptr};
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterCollisionContactTokens[] = {"Range", "Radius", "Height", nullptr};
#endif
#include "s1/task/char_dc.h"
#include "s1/chrd_base_dc.h"
#include "s1/map_frustum_dc.h"
#include "s1/map_state_retail_dc.h"
#include "s1/player_control_dc.h"
#include "s1/motion_dc.h"
int strcasecmp(const char *first, const char *second);
#include "s1/shadow_volume_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/hlib_dc.h"
#include <mathf.h>
#include <errno.h>
#include <string.h>
#include "platform/dc/matrix_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/osage_dc.h"
#include "s1/date_time_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/came_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/debug_print_dc.h"
#endif

extern double fabs(double);

#if SHENMUE_IS_S1
int32_t GetPlayerAnimationState();
float g_characterGroundDropLimit = 0.0f;
CharacterCollisionWork *g_characterCollisionHead = nullptr;
CharacterCollisionWork *g_characterCollisionIterator = nullptr;
CollisionQuery g_characterCollisionShapeScratch = SHEN_ZERO;

void InitializeCharacterGroundDropLimit() {
    g_characterGroundDropLimit = 0.069999993f;
    g_characterCollisionHead = nullptr;
}

void CCOW_Allocate(Character *character) {
    CharacterCollisionWork *const work =
        ((CharacterCollisionWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW), sizeof(CharacterCollisionWork), CCOW_Callback)));
    if (!work)
        return;
    CCOW_ApplyDefaultDefinition(character);
    if ((work->next = g_characterCollisionHead) != nullptr)
        work->next->previous = work;
    work->previous = nullptr;
    g_characterCollisionHead = work;
    work->character = character;
    work->publishedFlags = work->stateFlags;
    SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_CCOW), CCOW_Cleanup);
}

void CCOW_ApplyDefaultDefinition(Character *character) {
    CharacterCollisionWork *const work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))));
    if (!work)
        return;
    work->groundDropLimit = (-68342.0f);
    work->level = 0;
    work->stateByte = 0;
    work->maxAngle = 0;
    work->distanceLimit = 0.0f;
    work->interactionHeight = 0.0f;
    work->u.shapeMode = 3;
    work->width = 0.39999998f;
    work->height = 1.5f;
    work->depth = 0.39999998f;
    work->radialExtent = work->width;
    work->lateralDamp = 0.0f;
    work->lastAdjustMagnitude = 0.0f;
    work->forwardDamp = 0.0f;
    work->verticalClampAcceleration = 0.0f;
    work->verticalClampLimit = 0.0f;
    work->weight = 60.0f;
    work->stateFlags = 7;
    CCOW_ControlCandidateObjects(character, 0, 0);
    CCOW_SetProximityState(character, 0, 0, 0.0f);
    work->previousY = 0.0f;
    work->changed = 1;
    work->movementFailTimer = 0.0f;
    work->lastRepositionYaw = 0;
    work->lastRepositionPosition.y = 0.0f;
    work->lastRepositionPosition.x = work->lastRepositionPosition.z = (-99999.9f);
    work->groundYOffset = 0.0f;
}

void CCOW_Cleanup(Character *character, void *payload) {
    if (((CharacterCollisionWork *)(payload))->next)
        ((CharacterCollisionWork *)(payload))->next->previous = ((CharacterCollisionWork *)(payload))->previous;
    if (((CharacterCollisionWork *)(payload))->previous)
        ((CharacterCollisionWork *)(payload))->previous->next = ((CharacterCollisionWork *)(payload))->next;
    else
        g_characterCollisionHead = ((CharacterCollisionWork *)(payload))->next;
}
#endif

void CCOW_ApplyDefinition(Character *character, SHEN_CONST SceneTokenArgument *arguments, int32_t unused) {
    const uint32_t *cursor;
    Vector3 position;
    CCOW_ApplyDefaultDefinition(character);
    {
    CharacterCollisionWork *const work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))));
#if SHENMUE_IS_S1
    if (!work)
        return;
#endif
    cursor = arguments[0].source + 1;
    {
    const uint32_t *const end = cursor + arguments[0].value.integer;
    while (cursor < end) {
        SceneToken token;
        cursor = CHRD_DecodeToken(&token, kCharacterCollisionTokens, cursor);
        switch (token.index) {
        case 0:
            work->level = ((uint8_t)(((int32_t)(token.arguments[0].value.number))));
            break;
        case 1: {
            int32_t index;
            work->stateFlags = 1;
            for (index = 0; index < token.count; ++index) {
                if (!strcasecmp(token.arguments[((int8_t)(index))].value.string, "MAP"))
                    work->stateFlags |= 2U;
                else if (!strcasecmp(token.arguments[((int8_t)(index))].value.string, "CHAR"))
                    work->stateFlags |= 4U;
                else if (!strcasecmp(token.arguments[((int8_t)(index))].value.string, "FLOAT"))
                    work->stateFlags |= 0x80U;
            }
            break;
        }
        case 2:
            CCOW_ApplyContactDefinition(character, work, token.arguments, token.count);
            break;
        case 3:
            switch (token.count) {
            case 1:
                work->CCW_U shape.mode = CQ_Circle;
                work->radialExtent = work->width = work->depth = token.arguments[0].value.number;
                break;
            case 2:
                work->CCW_U shape.mode = CQ_Circle;
                work->radialExtent = work->width = work->depth = token.arguments[0].value.number;
                work->height = token.arguments[1].value.number;
                break;
            case 3:
                work->CCW_U shape.mode = CQ_Parallelogram;
                work->width = token.arguments[0].value.number;
                work->height = token.arguments[1].value.number;
                work->depth = token.arguments[2].value.number;
                work->radialExtent = CalculatePlanarMagnitude(work->width, work->depth);
                break;
            }
            break;
        case 4:
            work->weight = token.arguments[0].value.number;
            break;
        }
    }

    CHAR_GetLocalPosition(character, &position);
#if SHENMUE_IS_S1
    CCOW_UpdateShape(work, &position, ((uint32_t)(MOTM_GetLocalYaw(character))));
#else
    CCOW_UpdateShape(work, &position, cpctGetAccumYaw(character));
#endif
}
}
}

void CCOW_ApplyContactDefinition(Character *character, CharacterCollisionWork *work, SHEN_CONST SceneTokenArgument *arguments, int32_t count) {
    const uint32_t *cursor = arguments[0].source + 1;
    const uint32_t *const end = cursor + arguments[0].value.integer;
    while (cursor < end) {
        SceneToken token;
        cursor = CHRD_DecodeToken(&token, kCharacterCollisionContactTokens, cursor);
        switch (token.index) {
        case 0:
            work->maxAngle = ((uint32_t)(((int32_t)((token.arguments[0].value.number * 8192.0f) / 45.0f)))) & 0xffffU;
            break;
        case 1:
            work->distanceLimit = token.arguments[0].value.number;
            break;
        case 2:
            work->interactionHeight = token.arguments[0].value.number;
            break;
        }
    }
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#define CCOW_RETAIL_SHC 1
#else
#define CCOW_RETAIL_SHC 0
#endif

Character *CCOW_SelectMovementCandidate(
    CharacterMovementWork *work, CharacterMovementCandidatePredicate predicate, float distanceWeight, float yawWeight, float heightWeight) {
    int32_t index;
    float bestScore = 0.0f;
    Character *selected = nullptr;
    for (index = 0; index < work->candidateCount; ++index) {
        const CharacterMovementCandidate *candidate;
        float distance;
        float score;
        if ((work->candidates[index].flags & 0x10U) || (predicate && !predicate(work, &(work->candidates[index]))))
            continue;
        candidate = &(work->candidates[index]);
        distance = (-(candidate->distance / (work->extents.x + work->extents.z)) + 1.0f) * distanceWeight;
        score = 10.0f * distance +
                yawWeight * (-((float)((candidate->yawError < 0 ? 0U - ((uint32_t)(candidate->yawError)) : ((uint32_t)(candidate->yawError))) /
                                       ((uint32_t)(work->yawTolerance)))) + 1.0f) * 10.0f;
        score = 10.0f * (heightWeight * (-(fabs(candidate->bottom - work->basePosition.y) / 3.0f) + 1.0f)) + score;
        if (score > bestScore) {
            bestScore = score;
            selected = candidate->character;
        }
    }
    return selected;
}

void CCOW_BuildShape(CollisionQuery *shape, const Vector3 *position, uint32_t yaw, const Vector3 *extents) {
    switch (shape->mode) {
    case CQ_Circle:
        shape->shape.circle.radius = extents->x;
        shape->shape.circle.center.x = position->x;
        shape->shape.circle.center.y = position->z;
        break;
    case CQ_Parallelogram: {
        float rotation[2];
        CalculateFixedSinCos(yaw, ((Vector2 *)(rotation)));
        shape->shape.parallelogram.edgeA.x = (extents->x * rotation[1]) * 2.0f;
        shape->shape.parallelogram.edgeA.y = -((extents->x * rotation[0]) * 2.0f);
        shape->shape.parallelogram.edgeB.x = (extents->z * rotation[0]) * 2.0f;
        shape->shape.parallelogram.edgeB.y = (extents->z * rotation[1]) * 2.0f;
#if SHENMUE_IS_S1
        shape->shape.parallelogram.origin.x =
            position->x - ((*((Vector2 (*)[2])&shape->shape.parallelogram.edgeA))[0].x + (*((Vector2 (*)[2])&shape->shape.parallelogram.edgeA))[1].x) * 0.5f;
        shape->shape.parallelogram.origin.y =
            position->z - ((*((Vector2 (*)[2])&shape->shape.parallelogram.edgeA))[0].y + (*((Vector2 (*)[2])&shape->shape.parallelogram.edgeA))[1].y) * 0.5f;
#else
        shape->shape.parallelogram.origin.x =
            position->x - ((*((Vector2 (*)[2])&shape->shape.parallelogram.edgeA))[0].x + (*((Vector2 (*)[2])&shape->shape.parallelogram.edgeA))[1].x) / 2.0f;
        shape->shape.parallelogram.origin.y =
            position->z - ((*((Vector2 (*)[2])&shape->shape.parallelogram.edgeA))[0].y + (*((Vector2 (*)[2])&shape->shape.parallelogram.edgeA))[1].y) / 2.0f;
#endif
        break;
    }
    }
}

void CCOW_UpdateShape(CharacterCollisionWork *work, const Vector3 *position, uint32_t yaw) {
    work->targetPosition.x = position->x;
    work->targetPosition.y = position->y;
    work->targetPosition.z = position->z;
    work->cachedYaw = yaw;
    CCOW_BuildShape(&work->CCW_U shape, position, yaw, ((const Vector3 *)(&work->width)));
}

void CCOW_BuildMovementShape(CharacterMovementWork *work) {
    work->intersection.x = work->basePosition.x + work->movement.x;
    work->intersection.y = work->basePosition.y + work->movement.y;
    work->intersection.z = work->basePosition.z + work->movement.z;
#if CCOW_RETAIL_SHC
    *(float *)((unsigned char *)work + offsetof(CharacterMovementWork, bottom)) = work->intersection.y;
#else
    work->bottom = work->intersection.y;
#endif
    work->top = work->intersection.y + work->extents.y;
    CCOW_BuildShape(&work->shape, &work->intersection, work->yaw, &work->extents);
}

void CCOW_UpdateMovementHeightBounds(CharacterMovementWork *work) {
    work->intersection.y = work->basePosition.y + work->movement.y;
    *((float *)(((uintptr_t)(work)) + offsetof(CharacterMovementWork, bottom))) = work->intersection.y;
    work->top = work->intersection.y + work->extents.y;
}

void CCOW_PrepareMovementCircleSweep(CharacterMovementWork *work, CollisionQuery *query) {
    query->mode = CQ_Unknown10;
    query->shape.extended10.CCSQ_U type = CQ_Unknown10;
    query->shape.extended10.CCSQ_U1 result.fraction = 1e+37f;
    query->shape.extended10.CCSQ_U1 result.flags.result = 0;
    query->shape.extended10.CCSQ_U1 result.flags.hitRecordRequested = 1;
    query->shape.extended10.direction.x = work->movement.x;
    query->shape.extended10.direction.y = work->movement.z;
    query->shape.extended10.position.x = work->basePosition.x;
    query->shape.extended10.position.y = work->basePosition.z;
    query->shape.extended10.width = work->shape.shape.circle.radius;
    query->shape.extended10.CCSQ_U1 result.flags.alternate = 0;
}

void CCOW_PrepareMovementRaySweep(CharacterMovementWork *work, CollisionQuery *query) {
    query->mode = CQ_Unknown9;
    query->shape.extended9.CRQ_U type = CQ_Unknown9;
    query->shape.extended9.CRQ_U1 result.fraction = 1e+37f;
    query->shape.extended9.CRQ_U1 result.flags.result = 0;
    query->shape.extended9.CRQ_U1 result.flags.hitRecordRequested = 1;
    query->shape.extended9.direction.x = work->movement.x;
    query->shape.extended9.direction.y = work->movement.z;
    query->shape.extended9.position.x = work->basePosition.x;
    query->shape.extended9.position.y = work->basePosition.z;
    query->shape.extended9.CRQ_U1 result.flags.alternate = 0;
}

void CCOW_PrepareMovementAlternateRaySweep(CharacterMovementWork *work, CollisionQuery *query) {
    query->mode = CQ_Unknown9;
    query->shape.extended9.CRQ_U type = CQ_Unknown9;
    query->shape.extended9.CRQ_U1 result.fraction = 1e+37f;
    query->shape.extended9.CRQ_U1 result.flags.result = 0;
    query->shape.extended9.CRQ_U1 result.flags.hitRecordRequested = 1;
    query->shape.extended9.direction.x = work->movement.x;
    query->shape.extended9.direction.y = work->movement.z;
    query->shape.extended9.position.x = work->basePosition.x;
    query->shape.extended9.position.y = work->basePosition.z;
    query->shape.extended9.CRQ_U1 result.flags.alternate = 1;
}

int32_t CCOW_TestCharacterAvoidanceSweep(CharacterMovementWork *work, const CollisionQuery *shape) {
    CollisionQuery query;
    if (work->shape.mode != CQ_Circle)
        return 0;

    CCOW_PrepareMovementCircleSweep(work, &query);
    COLS_DispatchSweptQuery(shape, &query.shape.extended10);
    if (query.shape.extended10.CCSQ_U1 result.flags.result == 1) {
        if (!(query.shape.extended10.CCSQ_U1 result.fraction > 1.0f))
#if SHENMUE_IS_S1
            work->collision->steeringAngle = -query.shape.extended10.CCSQ_U1 result.hitRecord;
#else
            work->collision->avoidanceParameter = -query.shape.extended10.CCSQ_U1 result.hitRecord;
#endif
        else
            query.shape.extended10.CCSQ_U1 result.flags.result = 0;
    }
    return query.shape.extended10.CCSQ_U1 result.flags.result;
}

#if SHENMUE_IS_S1
#pragma inline(CCOW_GetGroundHeight)
static float CCOW_GetGroundHeight(CharacterCollisionWork *collision, const Vector3 *position) {
    return MapProbe_UpdateIntersectionStateAtPoint(position) + collision->groundYOffset;
}

#pragma inline(CCOW_GetLocalGroundHeight)
static float CCOW_GetLocalGroundHeight(CharacterCollisionWork *collision, const Vector3 *position) {
    return mapUpdateIntersectionStateAtLocalPoint(position) + collision->groundYOffset;
}
#endif

#if CCOW_RETAIL_SHC

#define CCOW_MAP_SWEEP(prepare) \
    do { \
        prepare(work, &query); \
        COLS_NormalizeQuery(&normalized, &query); \
        COLS_DispatchSweptQuery((const CollisionQuery *)work->collision->intersectionContext, &normalized.shape.extended9); \
    } while (0)
#else
#define CCOW_MAP_SWEEP(prepare) prepare(work, &query)
#endif

int32_t CCOW_TestMapAvoidanceSweep(CharacterMovementWork *work) {
    CollisionQuery normalized;
    CollisionQuery query;
    normalized.shape.extended9.CRQ_U1 result.flags.result = 0;
    if (work->shape.mode != CQ_Circle)
        return 0;
#if SHENMUE_IS_S1
    if (work->collision->intersectionContext) {
#else
    if (work->collision->avoidanceTarget) {
#endif
        switch (work->collision->avoidanceMode) {
#if SHENMUE_IS_S1
        case 2:
            CCOW_MAP_SWEEP(CCOW_PrepareMovementCircleSweep);
            break;
        case 7:
            return CCOW_TestCharacterAvoidanceSweep(work, ((const CollisionQuery *)(work->collision->intersectionContext)));
#else
        case 7:
        case 2:
            CCOW_MAP_SWEEP(CCOW_PrepareMovementCircleSweep);
            break;
#endif
        case 3:
            CCOW_MAP_SWEEP(CCOW_PrepareMovementRaySweep);
            break;
        case 5:
            CCOW_MAP_SWEEP(CCOW_PrepareMovementAlternateRaySweep);
            break;
        case 4:
#if SHENMUE_IS_S1
            if (!(CCOW_GetGroundHeight(work->collision, &work->intersection) - work->intersection.y > 0.5f))
#else
            if (!(MapProbe_UpdateIntersectionStateAtPoint(&work->intersection) - work->intersection.y > 0.5f))
#endif
                return 0;
            CCOW_MAP_SWEEP(CCOW_PrepareMovementRaySweep);
            break;
        case 6:
#if SHENMUE_IS_S1
            if (!(CCOW_GetGroundHeight(work->collision, &work->intersection) - work->intersection.y > 0.5f))
#else
            if (!(MapProbe_UpdateIntersectionStateAtPoint(&work->intersection) - work->intersection.y > 0.5f))
#endif
                return 0;
            CCOW_MAP_SWEEP(CCOW_PrepareMovementAlternateRaySweep);
            break;
#if !CCOW_RETAIL_SHC
        default:
            goto test;
#endif
        }
#if !CCOW_RETAIL_SHC
        COLS_NormalizeQuery(&normalized, &query);
#if SHENMUE_IS_S1
        COLS_DispatchSweptQuery(((const CollisionQuery *)(work->collision->intersectionContext)), &normalized.shape.extended9);
#else
        COLS_DispatchSweptQuery(((const CollisionQuery *)(work->collision->avoidanceTarget)), &normalized.shape.extended9);
#endif
    test:
#endif
        if (normalized.shape.extended9.CRQ_U1 result.flags.result == 1) {
            if (!(normalized.shape.extended9.CRQ_U1 result.fraction > 1.0f))
#if SHENMUE_IS_S1
                work->collision->steeringAngle = normalized.shape.extended9.CRQ_U1 result.hitRecord;
#else
                work->collision->avoidanceParameter = normalized.shape.extended9.CRQ_U1 result.hitRecord;
#endif
            else
                normalized.shape.extended9.CRQ_U1 result.flags.result = 0;
        }
    }
    return normalized.shape.extended9.CRQ_U1 result.flags.result;
}

#undef CCOW_MAP_SWEEP

uint32_t CCOW_ResolveMovementContact(CharacterMovementWork *work) {
    const CharacterMovementCandidate *candidate = &(work->candidates[work->candidateCount]);
    if (candidate->flags & 0x100U) {
        if (!(work->basePosition.y < candidate->top)) {
            const float difference = work->basePosition.y - candidate->top;
            work->movementLength = work->movementLength - fabs(work->movement.y + difference);
            work->movement.y = -difference;
#if SHENMUE_IS_S1
            work->collision->lastAdjustMagnitude = 0.0f;
#else
            work->collision->lastAdjustMagnitude *= -work->collision->groundOffset;
#endif
            if (0.010888887f > fabs(work->collision->lastAdjustMagnitude)) {
                work->collision->lastAdjustMagnitude = 0.0f;
                work->collision->lateralDamp = 0.0f;
                work->collision->forwardDamp = 0.0f;
            } else {
#if SHENMUE_IS_S1
                work->collision->lateralDamp *= 0.29999999f;
                work->collision->forwardDamp *= 0.29999999f;
#else
                work->collision->lateralDamp *= work->collision->radius;
                work->collision->forwardDamp *= work->collision->radius;
#endif
            }
            goto resolved;
        }
        if (!(work->basePosition.y + work->extents.y > candidate->bottom)) {
            const float difference = (candidate->bottom - work->intersection.y) - work->extents.y;
            work->movementLength -= difference;
            work->movement.y += difference;
#if SHENMUE_IS_S1
            work->collision->lastAdjustMagnitude = 0.0f;
#else
            work->collision->lastAdjustMagnitude *= -work->collision->groundOffset;
#endif
            if (0.010888887f > fabs(work->collision->lastAdjustMagnitude)) {
                work->collision->lastAdjustMagnitude = 0.0f;
                work->collision->lateralDamp = 0.0f;
                work->collision->forwardDamp = 0.0f;
            } else {
#if SHENMUE_IS_S1
                work->collision->lateralDamp *= 0.29999999f;
                work->collision->forwardDamp *= 0.29999999f;
#else
                work->collision->lateralDamp *= work->collision->radius;
                work->collision->forwardDamp *= work->collision->radius;
#endif
            }
            goto resolved;
        }
        if (candidate->flags & 8U) {
            work->movementLength -= work->movement.y;
            work->movement.y = candidate->top - work->basePosition.y;
            work->movementLength += work->movement.y;
#if SHENMUE_IS_S1
            work->collision->lastAdjustMagnitude = 0.0f;
#else
            work->collision->lastAdjustMagnitude *= -work->collision->groundOffset;
#endif
            if (0.010888887f > fabs(work->collision->lastAdjustMagnitude)) {
                work->collision->lastAdjustMagnitude = 0.0f;
                work->collision->lateralDamp = 0.0f;
                work->collision->forwardDamp = 0.0f;
            } else {
#if SHENMUE_IS_S1
                work->collision->lateralDamp *= 0.29999999f;
                work->collision->forwardDamp *= 0.29999999f;
#else
                work->collision->lateralDamp *= work->collision->radius;
                work->collision->forwardDamp *= work->collision->radius;
#endif
            }
            goto resolved;
        }
    }
#if SHENMUE_IS_S1
    work->blocked = 1;
#else
    if (!work->blocked) {
        work->blocked = 1;
    } else {
        work->movement.x = 0.0f;
        work->movement.y = 0.0f;
        work->movement.z = 0.0f;
        work->movementLength = 0.0f;
        work->collision->lateralDamp = 0.0f;
        work->collision->lastAdjustMagnitude = 0.0f;
        work->collision->forwardDamp = 0.0f;
        work->collision->avoidanceResult = 2;
    }
#endif
    CCOW_BuildMovementShape(work);
    return 0U;
resolved:
    CCOW_BuildMovementShape(work);
    return 1U;
}

int32_t CCOW_TestMovementAuxiliaryCollision(CharacterMovementWork *work) {
    const CollisionQuery *shape;
    int32_t result = 0;
    if (work->collision->avoidanceLock == 1)
        return 0;
    shape = COLS_BeginAuxiliaryCollisionShape();
    while (shape) {
        if (COLS_TestShapeIntersection(&work->shape, shape)) {
            COLS_SetCollisionSelection(shape, 0);
            result = 1;
            shape = nullptr;
        } else {
            shape = COLS_NextAuxiliaryCollisionShape();
        }
    }
    return result;
}

int32_t CCOW_TestMovementMapCollision(CharacterMovementWork *work)
#if SHENMUE_IS_S1
{
    const uint8_t *const mask = MAPCTRL_GetCollisionMask();
    return ExecuteMathFnWrapper(((const CollisionLineQuery *)(&work->shape)), mask);
}
#else
{
    const uint8_t *const mask = MAPCTRL_GetCollisionMask();
    return ((int8_t)(ExecuteMathFnWrapper(((const CollisionLineQuery *)(&work->shape)), mask)));
}
#endif

uint32_t CCOW_GatherMapMovementCandidates(CharacterMovementWork *work, int32_t adjust) {
    int32_t avoidance;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(work->character));
    memset(&work->candidates[0], 0, sizeof(work->candidates[0]));
    avoidance = 0;
    for (;;) {
        float difference;
        uint32_t flags;
        uint32_t result;
#if SHENMUE_IS_S1
        work->candidates[0].top = CCOW_GetGroundHeight(work->collision, &work->intersection);
#else
        work->candidates[0].top = MapProbe_UpdateIntersectionStateAtPoint(&work->intersection);
#endif
        work->candidates[0].bottom = work->candidates[0].top + -100.0f;
        work->indices[0] = 0;
        difference = work->candidates[0].top - work->intersection.y;

#if SHENMUE_IS_S1
        if ((work->collision->stateFlags & 2U) && !(work->collision->stateFlags & 0x1000U) && !(work->collision->stateFlags & 0x400U) && difference > 0.5f) {
#else
        if ((work->collision->stateFlags & 0x1402U) == 2U && difference > 0.5f) {
#endif
            flags = 0x3b1U;
            avoidance = COLS_GetCollisionSelectionFlags() ? 4 : 3;
#if SHENMUE_IS_S1
        } else if ((work->collision->stateFlags & 2U) && !(work->collision->stateFlags & 0x1000U) && !(work->collision->stateFlags & 0x400U) && CCOW_TestMovementMapCollision(work)) {
#else
        } else if ((work->collision->stateFlags & 0x1402U) == 2U && CCOW_TestMovementMapCollision(work)) {
#endif
            flags = 0x231U;
            avoidance = 2;
            if (!(0.0f > difference)) {
                flags = 0x239U;
                work->grounded = 1;
            }
#if SHENMUE_IS_S1
        } else if ((work->collision->stateFlags & 2U) && !(work->collision->stateFlags & 0x1000U) && !(work->collision->stateFlags & 0x400U) && CCOW_TestMovementAuxiliaryCollision(work) &&
                   work->collision->avoidanceLock != 1) {
#else
        } else if ((work->collision->stateFlags & 0x1402U) == 2U && CCOW_TestMovementAuxiliaryCollision(work)) {
#endif
            flags = 0x231U;
            avoidance = 7;
            if (!(0.0f > difference)) {
                flags = 0x239U;
                work->grounded = 1;
            }
        } else {
            const float dropLimit = work->collision->groundDropLimit == -68342.0f ? g_characterGroundDropLimit : work->collision->groundDropLimit;
            if (-dropLimit > difference) {
                flags = 0x14U;
#if SHENMUE_IS_S1
            } else if (0.0f > difference && ((work->collision->stateFlags & 0x2000U) || work->movement.y > 0.0f || (work->collision->stateFlags & 0x80U))) {
#else
            } else if (0.0f > difference && (work->movement.y > 0.0f || (work->collision->stateFlags & 0x80U))) {
#endif
                flags = 0x14U;
            } else {
                if (0.0f > difference) {
                    work->movement.y = work->candidates[0].top - work->basePosition.y;
                    CCOW_UpdateMovementHeightBounds(work);
                    difference = 0.0f;
                }
                work->grounded = 1;
                flags = 0x18U;
                if (adjust == 1) {
                    if (difference > 0.0f) {
                        flags = 0x119U;
                    } else {
                        work->collision->lateralDamp = 0.0f;
                        work->collision->lastAdjustMagnitude = 0.0f;
                        work->collision->forwardDamp = 0.0f;
                    }
                }
            }
        }
        work->candidates[0].flags = flags;
        if (!adjust || !(flags & 0x21U))
            return flags;
        result = CCOW_ResolveMovementContact(work);
        if (!(result & 1U)) {
            if (avoidance == 2 || avoidance == 7 || COLS_ResolveSelectedCollisionFunction()) {
#if SHENMUE_IS_S1
                work->collision->intersectionContext = COLS_ResolveSelectedCollisionFunction();
#else
                work->collision->avoidanceTarget = ((int32_t *)(COLS_ResolveSelectedCollisionFunction()));
#endif
            } else {
#if SHENMUE_IS_S1
                CCOW_GetGroundHeight(work->collision, &work->intersection);
#else
                MapProbe_UpdateIntersectionStateAtPoint(&work->intersection);
#endif
#if SHENMUE_IS_S1
                work->collision->intersectionContext = COLS_ResolveSelectedCollisionFunction();
#else
                work->collision->avoidanceTarget = ((int32_t *)(COLS_ResolveSelectedCollisionFunction()));
#endif
                avoidance = COLS_GetCollisionSelectionFlags() ? 6 : 5;
            }
#if SHENMUE_IS_S1
            if (!work->collision->intersectionContext)
#else
            if (!work->collision->avoidanceTarget)
#endif
                avoidance = 0;
            work->collision->avoidanceMode = avoidance;
        }
        if (!(result & 2U))
            return flags;
    }
}

#if SHENMUE_IS_S1
int32_t CCOW_GatherCharacterMovementCandidate(Character *character, CharacterMovementContext *context) {
    int32_t yaw;
    Vector3 delta;
    uint32_t result;
    int32_t tolerance;
    CharacterMovementWork *const work = context->work;
    const int32_t adjust = context->adjust;
    CharacterMovementCandidate *const candidate = &(work->candidates[work->candidateCount]);
    CharacterCollisionWork *const other = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))));
    delta.x = other->targetPosition.x - work->intersection.x;
    delta.z = other->targetPosition.z - work->intersection.z;
    if (work->queryFlags & 0x40U) {
        candidate->distance = CalculatePlanarMagnitude(delta.x, delta.z);
        if (0.001f > SHEN_FABS(delta.x) && 0.001f > SHEN_FABS(delta.z))
            goto done;
        yaw = Shenmue_Atan2Fixed(-delta.x, -delta.z);
        if (candidate->distance > other->distanceLimit || candidate->distance > work->radialExtent)
            goto done;
        if (other->maxAngle < (((int16_t)(yaw - MOTM_GetLocalYaw(character) + 0x8000)) < 0 ? -((int16_t)(yaw - MOTM_GetLocalYaw(character) + 0x8000))
                                                                                       : ((int16_t)(yaw - MOTM_GetLocalYaw(character) + 0x8000))))
            goto done;
    } else {
        if (fabs(delta.x) > other->radialExtent + work->radialExtent)
            goto done;
        if (fabs(delta.z) > other->radialExtent + work->radialExtent)
            goto done;
        if (adjust == 1) {
            if (other->targetPosition.y + other->height < work->bottom + work->verticalOffset)
                goto done;
            if (other->targetPosition.y > work->top + work->verticalOffset)
                goto done;
        }
        candidate->distance = CalculatePlanarMagnitude(delta.x, delta.z);
        if (!(0.001f > SHEN_FABS(delta.x) && 0.001f > SHEN_FABS(delta.z)))
            yaw = Shenmue_Atan2Fixed(-delta.x, -delta.z);
        else
            yaw = 0;
    }
    if (CHAR_GetTransformNode(character)->child != CHAR_GetTransformNode(work->character)->child)
        goto done;
    do {
        if (!COLS_TestShapeIntersection(&work->shape, &other->CCW_U shape))
            goto done;
        candidate->flags = 0;
        if (!(0.001f > SHEN_FABS(delta.x) && 0.001f > SHEN_FABS(delta.z)))
            candidate->yawError = (int16_t)(yaw - work->yaw);
        else
            candidate->yawError = 0;
        tolerance = work->yawTolerance;
        if (tolerance != 0x7fff) {
            if ((candidate->yawError < 0 ? -candidate->yawError : candidate->yawError) >= (tolerance < 0 ? -tolerance : tolerance))
                goto done;
        }
        candidate->character = character;
        candidate->collision = other;
        candidate->bottom = other->targetPosition.y;
        candidate->top = candidate->bottom + other->height;
        if (1.1920929e-07f > SHEN_FABS(candidate->top - work->intersection.y) && COLS_TestShapeIntersection(&work->collision->u.shape, &other->u.shape)) {
            if (work->queryFlags & 0x20U)
                goto done;
            candidate->flags |= 8U;
            work->grounded = 1;
        } else if (work->bottom + work->verticalOffset > candidate->top) {
            candidate->flags |= 0x244U;
        } else if (work->top + work->verticalOffset > candidate->bottom) {
            candidate->flags |= 0x341U;
        } else {
            candidate->flags |= 0x242U;
        }
        if (!adjust) {
            int32_t slot;
            register int32_t index;
            for (index = 0; index < work->candidateCount; ++index) {
                if (work->candidates[work->indices[index]].bottom > work->candidates[work->candidateCount].bottom)
                    break;
            }
            for (slot = work->candidateCount; slot > index; --slot)
                work->indices[slot] = work->indices[slot - 1];
            work->indices[index] = work->candidateCount;
            ++work->candidateCount;
            goto done;
        }
        if (!(candidate->flags & 1U)) {
            ++work->candidateCount;
            goto done;
        }
        if (work->collision->stateFlags & 0x400U) {
            other->stateFlags |= 0x800U;
            other->avoidanceMode = 1;
            other->movementCharacter = work->character;
            if (0.5f > work->movementLength) {
                other->carryDelta.x = work->movement.x;
                other->carryDelta.y = work->movement.y;
                other->carryDelta.z = work->movement.z;
            }
            goto done;
        }
        result = CCOW_ResolveMovementContact(work);
        if (!(result & 1U)) {
            work->collision->avoidanceMode = 1;
            work->collision->movementCharacter = character;
        }
    } while (result & 2U);
    ++work->candidateCount;
done:
    return (!adjust || work->movementLength > 0.0f) && work->candidateCount < 20 ? 1 : 0;
}
#else
int32_t CCOW_GatherCharacterMovementCandidate(Character *character, CharacterMovementContext *context) {
    int32_t adjust;
    CharacterMovementCandidate *candidate;
    float dx;
    float dz;
    uint16_t yaw;
    CharacterMovementWork *const work = context->work;
    adjust = context->adjust;
    candidate = &(work->candidates[work->candidateCount]);
    {
    CharacterCollisionWork *const other = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))));
    dx = other->targetPosition.x - work->intersection.x;
    dz = other->targetPosition.z - work->intersection.z;

    do {
        if (work->queryFlags & 0x40U) {
            candidate->distance = CalculatePlanarMagnitude(dx, dz);
            yaw = COLS_ArcTan2Fixed(-dx, -dz);
            if (candidate->distance > other->distanceLimit || candidate->distance > work->radialExtent)
                break;
            {
const int32_t first = ((int16_t)(yaw - cpctGetAccumYaw(character) + 0x8000U));
            const int32_t second = ((int16_t)(yaw - cpctGetAccumYaw(character) + 0x8000U));
            if (((int32_t)(other->maxAngle)) < (first < 0 ? -second : second))
                break;

}
} else {
            if (SHEN_FABS(dx) > other->radialExtent + work->radialExtent || SHEN_FABS(dz) > other->radialExtent + work->radialExtent)
                break;
            if (adjust == 1 &&
                (work->bottom + work->verticalOffset > other->height + other->targetPosition.y || other->targetPosition.y > work->top + work->verticalOffset))
                break;
            candidate->distance = CalculatePlanarMagnitude(dx, dz);
            yaw = COLS_ArcTan2Fixed(-dx, -dz);
        }
        {
        const CharacterNodePrefix *const parent = CHAR_GetTransformNode(character)->transformLink;
        if (parent != CHAR_GetTransformNode(work->character)->transformLink)
            break;
        while (COLS_TestShapeIntersection(&work->shape, &other->CCW_U shape)) {
            candidate->flags = 0;
            candidate->yawError = dx == 0.0f && dz == 0.0f ? 0 : ((int16_t)(yaw - work->yaw));
            if (work->yawTolerance != 0x7fff) {
                const int32_t error = candidate->yawError < 0 ? -candidate->yawError : candidate->yawError;
                const int32_t tolerance = work->yawTolerance < 0 ? -work->yawTolerance : work->yawTolerance;
                if (error >= tolerance)
                    break;
            }
            candidate->character = character;
            candidate->collision = other;
            candidate->bottom = other->targetPosition.y;
            candidate->top = candidate->bottom + other->height;
            if (candidate->top == work->intersection.y && COLS_TestShapeIntersection(&work->collision->shape, &other->shape)) {
                if (work->queryFlags & 0x20U)
                    break;
                candidate->flags |= 8U;
                work->grounded = 1;
            } else if (work->bottom + work->verticalOffset > candidate->top) {
                candidate->flags |= 0x244U;
            } else if (work->top + work->verticalOffset > candidate->bottom) {
                candidate->flags |= 0x341U;
            } else {
                candidate->flags |= 0x242U;
            }
            if (!adjust) {
                int32_t slot;
                int32_t index = 0;
                while (index < work->candidateCount && !(work->candidates[work->indices[index]].bottom > candidate->bottom))
                    ++index;
                for (slot = work->candidateCount; slot > index; --slot)
                    work->indices[slot] = work->indices[slot - 1];
                work->indices[index] = work->candidateCount;
            } else if (candidate->flags & 1U) {
                uint32_t result;
                if (work->collision->stateFlags & 0x400U) {
                    other->stateFlags |= 0x800U;
                    other->avoidanceMode = 1;
                    other->avoidanceTarget = work->character;
                    if (0.5f > work->movementLength)
                        other->carryDelta = work->movement;
                    break;
                }
                result = CCOW_ResolveMovementContact(work);
                if (!(result & 1U)) {
                    work->collision->avoidanceMode = 1;
                    work->collision->avoidanceTarget = character;
                }
                if (result & 2U)
                    continue;
            }
            ++work->candidateCount;
            break;
        }
        }
    } while (false);
    return (!adjust || work->movementLength > 0.0f) && work->candidateCount < 20 ? 1 : 0;
}
}
#endif

uint8_t CCOW_GatherMovementCandidates(CharacterMovementWork *work, int32_t adjust) {
    CharacterMovementContext context;
    int32_t locked;
    work->candidateCount = 0;
    CCOW_GatherMapMovementCandidates(work, adjust);
    work->candidateCount = 1;
    if (work->collision->avoidanceLock == 1)
        locked = 1;
    else
        locked = 0;
    context.work = work;
    context.adjust = adjust;
    if (adjust) {
        if (!(work->collision->stateFlags & 4U))
            return work->candidateCount;
        if (!(work->movementLength > 0.0f))
            return work->candidateCount;
        if (work->collision->stateFlags & 0x1000U)
            return work->candidateCount;
        if (locked)
            return work->candidateCount;
    }
    if (work->collision->candidateObjectCount) {
        int32_t index;
        int32_t remaining = work->collision->candidateObjectCount;
        int32_t result = 1;
        for (index = 0; index < 8 && result && remaining > 0; ++index) {
            if (work->collision->candidateObjects[index]) {
                Character *const character =
                    CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, work->collision->candidateObjects[index]);
                if (character) {
                    CharacterCollisionWork *const other = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))));
                    if (other && other->character != work->character && (!adjust || !(other->publishedFlags & 0x1000U)) && (other->publishedFlags & 4U) &&
                        (other->publishedFlags & 0x300U) == 0x300U) {
                        if (CHAR_IsActive(other->character) && CHAR_IsVisible(other->character))
                            result = CCOW_GatherCharacterMovementCandidate(other->character, &context);
                        else
                            other->publishedFlags &= ~0x100U;
                    }
                }
                --remaining;
            }
        }
    } else {
        CharacterCollisionWork *other;
        for (other = g_characterCollisionHead; other; other = other->next) {
            if (other->character == work->character || (adjust && (other->publishedFlags & 0x1000U)) || !(other->publishedFlags & 4U) ||
                (other->publishedFlags & 0x300U) != 0x300U)
                continue;
            if (CHAR_IsActive(other->character) && CHAR_IsVisible(other->character)) {
                if (!CCOW_GatherCharacterMovementCandidate(other->character, &context))
                    break;
            } else {
                other->publishedFlags &= ~0x100U;
            }
        }
    }
    return work->candidateCount;
}

#if SHENMUE_IS_S1
int32_t CCOW_AdjustAvoidanceMovement(CharacterMovementWork *work) {
    Vector2 rotation;
    Vector3 vector;
    Character *volatile target;
    CharacterCollisionWork *other;
    CollisionQuery *shape;
    int32_t result;
    int32_t angle;
    int32_t state;
    float length;
    float scale;
    float attenuation;
    float epsilon;
    other = nullptr;
    shape = nullptr;
    if ((target = work->collision->movementCharacter) && CHAR_IsActive(target))
        other = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(work->collision->movementCharacter, SHEN_NAME_VALUE(COMPONENT_CCOW))));
    if (1.1920929e-07f > SHEN_FABS(work->movement.x) && 1.1920929e-07f > SHEN_FABS(work->movement.z)) {
        result = 0;
    } else if (work->collision->avoidanceMode != 1 || !other) {
        result = CCOW_TestMapAvoidanceSweep(work);
    } else {
        shape = &other->CCW_U shape;
        result = CCOW_TestCharacterAvoidanceSweep(work, shape);
    }
    switch (result) {
    case 0:
        work->collision->avoidanceMode = 0;
        work->collision->intersectionContext = nullptr;
        break;
    case 1:
        angle = work->collision->steeringAngle + (work->collision->steeringAngle > 0 ? 0xc000 : 0x4000);
        length = CalculatePlanarMagnitude(work->movement.x, work->movement.z);
        scale = length * CosFixed(angle);
        work->movement.x = (work->movement.x * scale) / length;
        work->movement.z = (work->movement.z * scale) / length;
        CalculateFixedSinCos(angle, &rotation);
        (&vector)->x = SHEN_FMA((&rotation)->y, work->movement.x, work->movement.z * (&rotation)->x);
        (&vector)->z = SHEN_FMA((&rotation)->y, work->movement.z, -(work->movement.x * (&rotation)->x));
        if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo == work->character && ((uint8_t)(ryoGetControlMode())) == 2) {
            state = GetPlayerAnimationState();
            if (state == 3 || state == 7 || navGetMovementAnimationFrames() >= 20) {
                attenuation = SinFixed(work->collision->steeringAngle);
                if (0.0f > attenuation)
                    attenuation = -attenuation;
                (&vector)->x *= attenuation;
                (&vector)->z *= attenuation;
            }
        } else {
            attenuation = SinFixed(work->collision->steeringAngle);
            if (0.0f > attenuation)
                attenuation = -attenuation;
            (&vector)->x *= attenuation;
            (&vector)->z *= attenuation;
        }
        work->movement.x = (&vector)->x;
        work->movement.z = (&vector)->z;
        break;
    case 2:
        if (!shape || shape->mode != CQ_Circle)
            break;
        if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo != work->character) {
            if (!other)
                break;
            if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo != other->movementCharacter)
                break;
        }
        vector.x = work->basePosition.x - shape->shape.circle.center.x;
        vector.y = 0.0f;
        vector.z = work->basePosition.z - shape->shape.circle.center.y;
        epsilon = 0.001f;
        if (!(epsilon > SHEN_FABS((&vector)->x) && epsilon > SHEN_FABS((&vector)->y) && epsilon > SHEN_FABS((&vector)->z)))
            SHEN_NORMALIZE_PTR(&vector);
        work->movement.x = vector.x * 0.04f;
        work->movement.z = vector.z * 0.04f;
        work->collision->avoidanceLock = 1;
        break;
    }
    return result;
}
#else
int32_t CCOW_AdjustAvoidanceMovement(CharacterMovementWork *work) {
    CollisionQuery *shape;
    int32_t result;
    CharacterCollisionWork *other = nullptr;
    Character *const target = ((Character *)(work->collision->avoidanceTarget));
    if (target && CHAR_IsActive(target))
        other = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(target, SHEN_NAME_VALUE(COMPONENT_CCOW))));
    shape = nullptr;

    if (work->movement.x == 0.0f && work->movement.z == 0.0f) {
        result = 0;
    } else if (work->collision->avoidanceMode == 1 && other) {
        shape = &other->CCW_U shape;
        result = CCOW_TestCharacterAvoidanceSweep(work, shape);
    } else {
        result = CCOW_TestMapAvoidanceSweep(work);
    }
    if (!result) {
        work->collision->avoidanceMode = 0;
        work->collision->avoidanceTarget = nullptr;
    } else if (result == 1) {
        Vector2 rotation;
        float x;
        float z;
        const int32_t steeringAngle = work->collision->avoidanceParameter;
        const int32_t angle = steeringAngle + (steeringAngle > 0 ? 0xc000 : 0x4000);
        const float length = CalculatePlanarMagnitude(work->movement.x, work->movement.z);
        const float scale = length * CosFixed(angle);
    float attenuation;

        work->movement.x = (work->movement.x * scale) / length;
        work->movement.z = (work->movement.z * scale) / length;

        CalculateFixedSinCos(angle, &rotation);
        x = work->movement.z * rotation.x;
        x = SHEN_FMA(rotation.y, work->movement.x, x);
        z = -(work->movement.x * rotation.x);
        z = SHEN_FMA(rotation.y, work->movement.z, z);
            attenuation = SinFixed(steeringAngle);
            if (0.0f > attenuation)
                attenuation = -attenuation;
            x *= attenuation;
            z *= attenuation;
        {
        work->movement.x = x;
        work->movement.z = z;
    }
    } else if (result == 2 && shape && shape->mode == CQ_Circle) {
        Vector3 separation;
        float speed;
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (control->ryo != work->character) {
            const MapControlData *const current = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            if (current->ryo != other->avoidanceTarget)
                return result;
        }
        separation.x = work->basePosition.x - shape->shape.circle.center.x;
        separation.y = 0.0f;
        separation.z = work->basePosition.z - shape->shape.circle.center.y;
        if (separation.x != 0.0f || separation.z != 0.0f)
            SHEN_NORMALIZE_PTR(&separation);
        speed = 0.04f;
        work->movement.x = separation.x * speed;
        work->movement.z = separation.z * speed;
        work->collision->avoidanceLock = 1;
    }
    return result;
}

#endif

int32_t CCOW_GetMovementAngleToTarget(const Vector3 *position, const Vector3 *target, const Vector3 *movement) {
#if SHENMUE_IS_S1
    int32_t result;
#endif
    Vector3 direction;
    direction.x = target->x - position->x;
    direction.y = 0.0f;
    direction.z = target->z - position->z;
#if SHENMUE_IS_S1
    {
    const float epsilon = 0.001f;
    if ((SHEN_FABS(movement->x) < epsilon && SHEN_FABS(movement->z) < epsilon) || (SHEN_FABS(direction.x) < epsilon && SHEN_FABS(direction.z) < epsilon)) {
        result = 0;
    } else {
        result = ((int16_t)(((uint32_t)(Shenmue_Atan2Fixed(movement->x, movement->z))) - ((uint32_t)(Shenmue_Atan2Fixed(direction.x, direction.z)))));
    }
    return result;
    }
#else
    {
    if ((movement->x == 0.0f && movement->z == 0.0f) || (direction.x == 0.0f && direction.z == 0.0f))
        return 0;
    {
const uint32_t movementYaw = ArcTan2Fixed(movement->x, movement->z);
    const uint32_t targetYaw = ArcTan2Fixed(direction.x, direction.z);
    return ((int16_t)(movementYaw - targetYaw));
}
}
#endif
}

#if SHENMUE_IS_S1
int32_t CCOW_AdjustMovementAroundAuxiliary(CharacterMovementWork *state) {
    Vector3 target;
    Vector2 point;
    Vector3 rotated;
    Vector2 rotation;
    Vector2 *sincos;
    Vector3 *out;
    int32_t difference;
    int32_t magnitude;
    int32_t angle;
    int32_t animation;
    int32_t result;
    float length;
    float projection;
    result = 0;
    if (!COLS_GetShapeRepresentativePoint(&point, ((const CollisionQuery *)(state->collision->intersectionContext))))
        return 0;
    target.x = (&point)->x;
    target.y = 0.0f;
    target.z = (&point)->y;
    difference = CCOW_GetMovementAngleToTarget(&state->basePosition, &target, &state->movement);
    magnitude = difference < 0 ? -difference : difference;
    if (magnitude >= 0x4000) {
        state->collision->avoidanceLock = 1;
        result = 1;
    } else {
        angle = (difference > 0 ? 0x4000 : -0x4000) - difference;
        length = CalculatePlanarMagnitude(state->movement.x, state->movement.z);
        projection = length * CosFixed(angle);
        if (length > 0.0f) {
            state->movement.x = (state->movement.x * projection) / length;
            state->movement.z = (state->movement.z * projection) / length;
            sincos = &rotation;
            CalculateFixedSinCos(angle, sincos);
            out = &rotated;
            out->x = SHEN_FMA(sincos->y, state->movement.x, state->movement.z * sincos->x);
            out->z = SHEN_FMA(sincos->y, state->movement.z, -(state->movement.x * sincos->x));
            animation = GetPlayerAnimationState();
            if (animation == 3 || animation == 7 || navGetMovementAnimationFrames() >= 20) {
                float attenuation = SinFixed(difference);
                if (0.0f > attenuation)
                    attenuation = -attenuation;
                out->x *= attenuation;
                out->z *= attenuation;
            }
            state->movement.x = out->x;
            state->movement.z = out->z;
            result = 1;
            state->collision->avoidanceLock = 0;
        }
    }
    return result;
}

int32_t CCOW_RepositionFromFacing(CharacterMovementWork *state, int32_t normalYaw, int32_t tangentYaw, float displacement) {
    float epsilon;
    float tangentDistance;
    Vector3 reposition;
    if (!(CalculatePlanarMagnitude(state->collision->lastRepositionPosition.x - state->collision->targetPosition.x,
                                   state->collision->lastRepositionPosition.z - state->collision->targetPosition.z) > 0.0059999996f)) {
        if ((((int16_t)(state->collision->lastRepositionYaw - normalYaw)) < 0 ? -((int16_t)(state->collision->lastRepositionYaw - normalYaw))
                                                                              : ((int16_t)(state->collision->lastRepositionYaw - normalYaw))) >= 0x78e3)
            return 0;
    }
    epsilon = 0.001f;
    if (!(epsilon > SHEN_FABS(state->movement.x) && epsilon > SHEN_FABS(state->movement.z))) {
        tangentDistance = CalculatePlanarMagnitude(state->movement.x, state->movement.z) * CosFixed(Shenmue_Atan2Fixed(-state->movement.x, -state->movement.z) - tangentYaw);
    } else {
        tangentDistance = 0.0f;
    }
    reposition.x = reposition.y = reposition.z = 0.0f;
    navGetOffsetPoint(&reposition, normalYaw, &reposition, displacement);
    state->collision->lastRepositionPosition = state->collision->targetPosition;
    state->collision->lastRepositionYaw = normalYaw;
    state->reposition = reposition;
    navGetOffsetPoint(&reposition, tangentYaw, &state->movement, tangentDistance);
    return 2;
}

int32_t CCOW_RepositionFromLine(CharacterMovementWork *state, const CollisionQueryLine *line) {
    float dx;
    float dz;
    float epsilon;
    int32_t tangent;
    float firstX;
    float firstZ;
    float secondX;
    float secondZ;
    float targetX;
    float targetZ;
    int32_t normal;
    float cross;
    targetX = state->collision->targetPosition.x;
    targetZ = state->collision->targetPosition.z;
    dx = line->start.x - line->end.x;
    dz = -line->start.y + line->end.y;
    epsilon = 0.001f;
    if (epsilon > SHEN_FABS(dx) && epsilon > SHEN_FABS(dz))
        goto degenerate;
    tangent = ((int16_t)(Shenmue_Atan2Fixed(-dx, -dz)));
    firstX = line->end.x - targetX;
    firstZ = -line->end.y - targetZ;
    secondX = line->start.x - targetX;
    secondZ = -line->start.y - targetZ;
    if ((epsilon > SHEN_FABS(firstX) && epsilon > SHEN_FABS(firstZ)) || (epsilon > SHEN_FABS(secondX) && epsilon > SHEN_FABS(secondZ)))
        goto degenerate;
    cross = firstX * secondZ - firstZ * secondX;
    normal = ((int16_t)(tangent + (0.0f > cross ? 0x4000 : -0x4000)));
    return CCOW_RepositionFromFacing(state, normal, tangent, state->collision->movementFailTimer);

degenerate:
    return 0;
}

int32_t CCOW_RepositionFromPoint(CharacterMovementWork *state, const CollisionQuery *shape, int32_t mapCoordinates) {
    float dx;
    float dz;
    float epsilon;
    int16_t yaw;
    Vector2 point;
    if (!COLS_GetShapeRepresentativePoint(&point, shape))
        return 0;
    dx = point.x - state->collision->targetPosition.x;
    dz = (mapCoordinates ? -point.y : point.y) - state->collision->targetPosition.z;
    epsilon = 0.001f;
    if (epsilon > SHEN_FABS(dx) && epsilon > SHEN_FABS(dz))
        return 0;
    yaw = ((int16_t)(Shenmue_Atan2Fixed(dx, dz)));
    return CCOW_RepositionFromFacing(state, yaw, ((int16_t)(yaw + 0x4000)), state->collision->movementFailTimer);
}

int32_t CCOW_RecoverControlledMovement(CharacterMovementWork *state) {
    int32_t recovered = 0;
    if (state->controlledPlayer) {
        CCOW_AdjustAvoidanceMovement(state);
        CCOW_BuildMovementShape(state);
        recovered = 1;
    }
    return recovered;
}

int32_t CCOW_RecoverFacingMovement(CharacterMovementWork *state) {
    int32_t result = 0;
    if (state->controlledPlayer) {
        switch (state->collision->avoidanceMode) {
        case 2:
            if (state->collision->intersectionContext) {
                if (((const CollisionQuery *)state->collision->intersectionContext)->mode == CQ_Line)
                    result = CCOW_RepositionFromLine(state, &((const CollisionQuery *)state->collision->intersectionContext)->shape.line);
                else
                    result = CCOW_RepositionFromPoint(state, ((const CollisionQuery *)state->collision->intersectionContext), 1);
            }
            break;
        case 1:
            if (state->collision->movementCharacter && CHAR_IsActive(state->collision->movementCharacter)) {
                result = CCOW_RepositionFromPoint(state, &((const CharacterCollisionWork *)GetHeapMemoryForMODL(
                    state->collision->movementCharacter, SHEN_NAME_VALUE(COMPONENT_CCOW)))->u.shape, 0);
            }
            break;
        case 7:
            switch (((const CollisionQuery *)state->collision->intersectionContext)->mode) {
            case CQ_Circle:
            case CQ_Parallelogram:
                if (((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo == state->character &&
                    (uint8_t)ryoGetControlMode() == 2 && CCOW_AdjustMovementAroundAuxiliary(state)) {
                    result = 2;
                    state->reposition.x = 0.0f;
                    state->reposition.y = 0.0f;
                    state->reposition.z = 0.0f;
                }
                break;
            }
            break;
        }
    }
    if (result)
        CCOW_BuildMovementShape(state);
    return result;
}

int32_t CCOW_ShouldClampVerticalMovement(CharacterCollisionWork *work, CharacterMovementWork *state) {
    float magnitude = state->movement.y;
    if (0.0f > magnitude)
        magnitude = -magnitude;
    if (1.1920929e-07f > magnitude || (state->collision->stateFlags & 0x2000U))
        return 0;
    if (!(0.5f > magnitude)) {
        work->verticalClampLimit = 0.0f;
        work->verticalClampAcceleration = 0.0f;
        return 0;
    }
    return 1;
}

void CCOW_Callback(Character *character, void *payload) {
    CharacterMovementWork state;
    Vector3 original;
    Vector3 world;
    CharacterCollisionWork *const work = ((CharacterCollisionWork *)(payload));

    if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo == character && ((uint8_t)(ryoGetControlMode())) == 2) {
        g_ryoFootVerticalOffset = 0.0f;
        state.controlledPlayer = 1;
    } else {
        state.controlledPlayer = 0;
    }

    CHAR_GetPosition(character, &world);
    if (world.y != work->previousY)
        work->changed = 1;
    else
        work->changed = 0;
    if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo == character)
        COLS_RefreshAuxiliaryCollisionShapes();
    work->stateFlags &= 0xffffe9ffU;
    work->stateFlags |= 0x100U;
    if (work->proximityFlags & 7U) {
        if (work->proximityCooldown) {
            --work->proximityCooldown;
        } else {
            if (work->proximityFlags & 8U)
                work->proximityFlags |= 0x10U;
            if (work->proximityFlags & 0x10U) {
                float distance;
                Vector3 position;
                Vector3 targetPosition;
                Character *target;
                CHAR_GetPosition(character, &position);
                {
                const uint32_t object = work->proximityObject;
                target = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, object);
                }
                if (!target)
                    return;
                CHAR_GetPosition(target, &targetPosition);
                distance = CalculatePlanarDistanceBetweenPoints(&position, &targetPosition);
                if (work->proximityDistance > distance)
                    work->stateFlags |= (work->proximityFlags & 7U) | 1U;
                else
                    work->stateFlags &= ~((work->proximityFlags & 7U) | 1U);
                if (work->proximityFlags & 0x20U) {
                    const int32_t frames = ((int32_t)((distance - work->proximityDistance) * 4.0f));
                    work->proximityCooldown = ((uint32_t)(frames < 0 ? -frames : frames));
                }
            }
        }
        work->proximityFlags &= ~0x10U;
    }
    CHAR_GetLocalPosition(character, &state.basePosition);
    state.yaw = ((uint32_t)(MOTM_GetWorldYaw(character)));
    CHAR_GetAccumulatedDisplacement(character, &state.movement);
    if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo == character && ((uint8_t)(ryoGetControlMode())) == 2) {
        const float speed = CalculatePlanarMagnitude(state.movement.x, state.movement.z);
        CPCT_SetResolvedMovementSpeed(speed);
    }
    if (!(work->stateFlags & 7U))
        goto publish;
    if (!(work->publishedFlags & 7U))
        CCOW_UpdateShape(work, &state.basePosition, state.yaw);
    if (MOTM_HasComponent(character) && MOTM_GetPoseEvaluationStage(character) >= 2 && !CHAR_HasMotionFlags(character, 5))
        goto publish;
    work->stateFlags |= 0x200U;
    {
        float verticalOffset;
        original = state.movement;
        state.movement.x += work->lateralDamp;
        state.movement.y += work->lastAdjustMagnitude;
        state.movement.z += work->forwardDamp;
        if (work->stateFlags & 0x800U) {
            state.basePosition.x += work->carryDelta.x;
            state.basePosition.y += work->carryDelta.y;
            state.basePosition.z += work->carryDelta.z;
            state.movement.x -= work->carryDelta.x;
            state.movement.y -= work->carryDelta.y;
            state.movement.z -= work->carryDelta.z;
        }
        if (!state.controlledPlayer) {
            if (work->targetPosition.x == state.basePosition.x && work->targetPosition.y == state.basePosition.y &&
                work->targetPosition.z == state.basePosition.z) {
                if ((int8_t)(work->stateByte) == 1 && state.yaw == work->cachedYaw && SHEN_FABS(state.movement.x) < 0.001f && SHEN_FABS(state.movement.y) < 0.001f &&
                    SHEN_FABS(state.movement.z) < 0.001f)
                    goto publish;
            } else if (!(work->stateFlags & 0x800U) && SHEN_FABS(state.movement.x) < 0.001f && SHEN_FABS(state.movement.y) < 0.001f &&
                       SHEN_FABS(state.movement.z) < 0.001f) {
                work->stateFlags |= 0x400U;
                state.movement.x = state.basePosition.x - work->targetPosition.x;
                state.movement.y = state.basePosition.y - work->targetPosition.y;
                state.movement.z = state.basePosition.z - work->targetPosition.z;
                state.basePosition.x = work->targetPosition.x;
                state.basePosition.y = work->targetPosition.y;
                state.basePosition.z = work->targetPosition.z;
            }
        }
        state.movementLength = Vector3_CalcMagnitude(&state.movement);
        state.grounded = 0;
        state.queryFlags = 0x10;
        state.character = character;
        state.collision = work;
        state.yawTolerance = 0x7fff;
        verticalOffset = 0.0f;
        state.verticalOffset = verticalOffset;
        state.shape.mode = work->u.shape.mode;
        state.extents.x = work->width;
        state.extents.y = work->height;
        state.extents.z = work->depth;
        state.radialExtent = work->radialExtent;
        CCOW_BuildMovementShape(&state);
        work->avoidanceLock = 0;
        work->avoidanceResult = 0;
        if (work->avoidanceMode) {
            work->avoidanceResult = ((uint32_t)(CCOW_AdjustAvoidanceMovement(&state)));
            if (work->stateFlags & 0x800U) {
                state.basePosition.x -= work->carryDelta.x;
                state.basePosition.y -= work->carryDelta.y;
                state.basePosition.z -= work->carryDelta.z;
                state.movement.x += work->carryDelta.x;
                state.movement.y += work->carryDelta.y;
                state.movement.z += work->carryDelta.z;
            }
            CCOW_BuildMovementShape(&state);
        }
        state.blocked = 0;
        CCOW_GatherMovementCandidates(&state, 1);
        if (state.blocked) {
            if (work->movementFailTimer < 0.005f)
                work->movementFailTimer += 0.001f;
            if (CCOW_RecoverControlledMovement(&state)) {
                state.blocked = 0;
                CCOW_GatherMovementCandidates(&state, 1);
                if (state.blocked)
                    state.movement = original;
            }
            if (state.blocked) {
                switch (CCOW_RecoverFacingMovement(&state)) {
                case 1:
                    state.blocked = 0;
                    CCOW_GatherMovementCandidates(&state, 1);
                    break;
                case 2:
                    state.blocked = 0;
                    CCOW_GatherMovementCandidates(&state, 1);
                    if (state.blocked) {
                        state.movement = state.reposition;
                        state.blocked = 0;
                    }
                    break;
                }
            }
        } else {
            work->movementFailTimer = 0.0f;
        }
        if (state.blocked) {
            state.movement.x = 0.0f;
            state.movement.y = 0.0f;
            state.movement.z = 0.0f;
            state.movementLength = 0.0f;
            work->lateralDamp = 0.0f;
            work->lastAdjustMagnitude = 0.0f;
            work->forwardDamp = 0.0f;
            work->avoidanceResult = 2;
            work->movementFailTimer = 0.0f;
        }
        if (!(work->stateFlags & 0x80U)) {
            if (!state.grounded) {
                if (work->stateFlags | 0x2000U) {
                    const Vector3 *intersection = &state.intersection;
                    verticalOffset = CCOW_GetLocalGroundHeight(work, intersection) - state.basePosition.y;
                    work->lastAdjustMagnitude = state.movement.y = verticalOffset;
                    if (work->lastAdjustMagnitude < -0.29999999f) {
                        work->lastAdjustMagnitude = 0.0f;
                        state.movement.y = 0.0f;
                    }
                } else {
                    work->lastAdjustMagnitude -= 0.010888887f;
                    if (-0.5f > work->lastAdjustMagnitude)
                        work->lastAdjustMagnitude = -0.5f;
                    goto grounded;
                }
            }
            work->stateByte = 1;
            goto grounded;
        } else {
            state.movement.y -= work->lastAdjustMagnitude;
            work->lastAdjustMagnitude = 0.0f;
            work->stateByte = 1;
        }
grounded:
        if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo == state.character && ((uint8_t)(ryoGetControlMode())) == 2 &&
            GetPlayerAnimationState() == 10)
            state.movement.y = 0.0f;
        if (!(work->stateFlags & 0x400U)) {
            MotionInformationWork *const motion = MOTN_getMOTM(character);
            CHAR_SetAccumulatedDisplacement(character, &state.movement);
            work->previousY = world.y + state.movement.y;
            if (motion && (SHEN_FABS(state.movement.x - original.x) >= 1.1920929e-07f || SHEN_FABS(state.movement.y - original.y) >= 1.1920929e-07f ||
                           SHEN_FABS(state.movement.z - original.z) >= 1.1920929e-07f)) {
                g_ryoFootVerticalOffset = state.movement.y - original.y;
                MOTI_ApplyPositionOffset(motion, state.movement.x - original.x, g_ryoFootVerticalOffset, state.movement.z - original.z);
            }
            original = state.movement;
            if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo == character && ((uint8_t)(ryoGetControlMode())) == 2) {
                const float speed = CalculatePlanarMagnitude(state.movement.x, state.movement.z);
                CPCT_SetResolvedMovementSpeed(speed);
            }
        } else {
            state.movement = original;
        }
        if (CCOW_ShouldClampVerticalMovement(work, &state)) {
            float correction;
            MotionInformationWork *const motion = MOTN_getMOTM(character);
            CHAR_GetLocalY(character);
            work->verticalClampLimit += (work->verticalClampAcceleration += 0.0019999999f);
            if (state.movement.y > work->verticalClampLimit) {
                state.movement.y = work->verticalClampLimit;
            } else if (-work->verticalClampLimit > state.movement.y) {
                state.movement.y = -work->verticalClampLimit;
            } else {
                if ((work->verticalClampLimit -= 0.0019999999f) < 0.0f)
                    work->verticalClampLimit = 0.0f;
                work->verticalClampAcceleration = 0.0f;
            }
            CHAR_SetAccumulatedDisplacement(character, &state.movement);
            work->previousY = world.y + state.movement.y;
            correction = state.movement.y - original.y;
            if (SHEN_FABS(correction) >= 1.1920929e-07f && motion) {
                MOTI_ApplyPositionOffset(motion, 0.0f, correction, 0.0f);
                g_ryoFootVerticalOffset += correction;
            }
        } else {
            if ((work->verticalClampLimit -= 0.005f) < 0.0f)
                work->verticalClampLimit = 0.0f;
            work->verticalClampAcceleration = 0.0f;
        }
        CCOW_UpdateShape(work, &state.intersection, state.yaw);
    }
publish:
    work->stateFlags &= ~0x800U;
    work->publishedFlags = work->stateFlags;
    work->groundYOffset = 0.0f;
}
#endif

Character *CCOW_FindInteractionTarget(Character *character, const Vector3 *position, uint32_t flags) {
    CharacterMovementWork work;
#if CCOW_RETAIL_SHC
    float offset;
    float *bottom;
    CharacterCollisionWork *collision;
    if (!(collision = (CharacterCollisionWork *)GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))
#else
    CharacterCollisionWork *const collision = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))));
    if (!collision)
#endif
        return nullptr;

    work.grounded = 0;
    work.character = character;
    work.collision = collision;
    work.queryFlags = flags;
#if SHENMUE_IS_S1
    work.yaw = MOTM_GetLocalYaw(character);
#else
    work.yaw = cpctGetAccumYaw(character);
#endif
#if CCOW_RETAIL_SHC
    offset = 0.0f;
    work.verticalOffset = offset;
#else
    work.verticalOffset = 0.0f;
#endif
    work.basePosition.x = work.intersection.x = position->x;
    work.basePosition.y = work.intersection.y = position->y;
    work.basePosition.z = work.intersection.z = position->z;
    if (flags & 7U) {
        work.shape.mode = collision->CCW_U shape.mode;
        work.radialExtent = collision->radialExtent;
        work.extents.x = collision->width;
        work.extents.y = collision->height;
        work.extents.z = collision->depth;
    } else {
        work.shape.mode = CQ_Circle;
#if CCOW_RETAIL_SHC
        work.extents.x = work.extents.z = work.radialExtent = collision->distanceLimit;
        work.extents.y = collision->height;
#else
        work.radialExtent = collision->distanceLimit;
        work.extents.x = collision->distanceLimit;
        work.extents.y = collision->height;
        work.extents.z = collision->distanceLimit;
#endif
    }
    if (flags & 8U) {
        work.movement.x = 0.099999995f;
        work.movement.y = 0.0f;
        work.movement.z = 0.099999995f;
    } else {
        work.movement.x = work.movement.y = work.movement.z = 0.0f;
    }
    work.movementLength = VECTOR3_MAGNITUDE(work.movement);
    CCOW_BuildMovementShape(&work);
#if CCOW_RETAIL_SHC
    bottom = &work.bottom;
    if (flags & 0x40U) {
        *bottom = position->y;
        work.top = position->y + collision->interactionHeight;
        work.yawTolerance = ((int32_t)(collision->maxAngle));
        CCOW_GatherMovementCandidates(&work, 0);
        return CCOW_SelectMovementCandidate(&work, nullptr, collision->distanceLimit,
                                            ((float)(int32_t)collision->maxAngle * 360.0f) / 65536.0f, collision->interactionHeight);
    }
    *bottom = position->y;
#else
    if (flags & 0x40U) {
        float degrees;
        work.bottom = position->y;
        work.top = position->y + collision->interactionHeight;
        work.yawTolerance = ((int32_t)(collision->maxAngle));
        CCOW_GatherMovementCandidates(&work, 0);
        degrees = (((float)(((int32_t)(collision->maxAngle)))) * 360.0f) / 65536.0f;
        return CCOW_SelectMovementCandidate(&work, nullptr, collision->distanceLimit, degrees, collision->interactionHeight);
    }
    work.bottom = position->y;
#endif
    work.top = position->y + collision->height;
    work.yawTolerance = 0x7fff;
    CCOW_GatherMovementCandidates(&work, 0);
    return CCOW_SelectMovementCandidate(&work, nullptr, 1.0f, 2.0f, 0.0f);
}

#undef CCOW_RETAIL_SHC

void ccowSetDistanceInteractLimits(Character *character, float distanceLimit, float interactionHeight, int32_t maxAngle) {
    CharacterCollisionWork *work;
    if ((work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))) != nullptr) {
        work->distanceLimit = distanceLimit;
        work->interactionHeight = interactionHeight;
        work->maxAngle = ((uint32_t)(maxAngle));
    }
}

void CCOW_SetInteractionFlags(Character *character, uint32_t flags) {
    CharacterCollisionWork *work;
    if ((work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))) != nullptr)
        work->interactionFlags |= flags;
}

void ccowClearInteractionFlags(Character *character, uint32_t flags) {
    CharacterCollisionWork *work;
    if ((work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))) != nullptr)
        work->interactionFlags &= ~flags;
}

uint32_t ccowGetInteractionFlags(Character *character) {
    uint32_t flags;
    CharacterCollisionWork *work;
    if ((work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))) == nullptr)
        flags = 0U;
    else
        flags = work->interactionFlags;
    return flags;
}

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void ccowEnableCharaFlags(Character *character, uint32_t flags) {
    CharacterCollisionWork *work;
    if ((work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))) != nullptr) {
        work->stateByte = 0;
        work->stateFlags |= flags;
    }
}
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void ccowDisableCharaFlags(Character *character, uint32_t flags) {
    CharacterCollisionWork *work;
    if ((work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))) != nullptr) {
        work->stateByte = 0;
        work->stateFlags &= ~flags;
    }
}
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
int32_t CCOW_CheckStateFlags(Character *character, uint32_t mask) {
    const CharacterCollisionWork *work;
    if ((work = ((const CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))) != nullptr && (work->stateFlags & mask))
        return 1;
    return 0;
}
#endif

int32_t CCOW_HasWork(Character *character) {
    if (!GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW)))
        return 0;
    return 1;
}

void CCOW_GetExtents(Character *character, Vector3 *extents) {
    const CharacterCollisionWork *work;
    if ((work = ((const CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))) == nullptr)
        extents->x = extents->y = extents->z = 0.0f;
    else
        *extents = *((const Vector3 *)(&work->width));
}

void ccowSetLevel(Character *character, int32_t level) {
    CharacterCollisionWork *work;
    if ((work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))) != nullptr)
        work->level = ((uint8_t)(level));
}

int32_t ccowGetLevel(Character *character) {
    int32_t level;
    CharacterCollisionWork *work;
    if ((work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))) == nullptr)
        level = 0;
    else
#if SHENMUE_IS_S1
        level = ((int8_t)(work->level));
#else
        level = work->level;
#endif
    return level;
}

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
int32_t CCOW_HasComponent(Character *character) {
    return GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW)) ? 1 : 0;
}
#endif

int32_t CCOW_GetFacingTargetNullsub(Character *character) {
    return 0;
}

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
int32_t CCOW_ControlCandidateObjects(Character *character, int32_t mode, uint32_t object) {
    int32_t index;
    CharacterCollisionWork *work;
    if ((work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))) == nullptr)
        return 0;
    switch (mode) {
    case 0: {
        int32_t slot;
        uint32_t *candidate;
        work->candidateObjectCount = 0;
        slot = 0;
        candidate = work->candidateObjects;
        do {
            *candidate++ = 0;
            slot += 2;
            *candidate++ = 0;
        } while (slot < 8);
        index = 0;
        break;
    }
    case 1:
        for (index = 0; work->candidateObjects[index] != object;)
            if (++index >= 8)
                break;
        break;
    case 2:
        if (object && !CCOW_ControlCandidateObjects(character, 1, object)) {
            for (index = 0; index < 8; index++) {
                if (!work->candidateObjects[index]) {
                    work->candidateObjects[index] = object;
                    work->candidateObjectCount++;
                    break;
                }
            }
        }
        break;
    case 3:
        if (object) {
            for (index = 0; index < 8; index++) {
                if (work->candidateObjects[index] == object) {
                    work->candidateObjects[index] = 0;
                    work->candidateObjectCount--;
                    break;
                }
            }
        }
        break;
    }
    return index != 8;
}
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
int32_t CCOW_SetProximityState(Character *character, uint32_t flags, uint32_t object, float distance) {
    CharacterCollisionWork *work;
    if ((work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))) == nullptr)
        return 0;
    if (flags) {
        work->proximityCooldown = 0;
        if (flags & 0x10U)
            work->proximityFlags |= 0x10U;
        if (flags & 0x100U)
            work->proximityFlags = flags & 0x3fU;
        if (flags & 0x80U)
            work->proximityObject = object;
        if (flags & 0x40U)
            work->proximityDistance = distance;
    } else {
        work->proximityCooldown = 0;
        work->proximityFlags = 0;
        work->proximityObject = 0;
        work->proximityDistance = 0.0f;
    }
    return 1;
}
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
float CCOW_ProcessGroundDropLimit(Character *character, int32_t mode, float limit) {
    CharacterCollisionWork *work;
    if ((work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))))) == nullptr)
        return g_characterGroundDropLimit;
    switch (mode) {
    case 0:
        break;
    case 1:
        work->groundDropLimit = limit;
        break;
    case 2:
        work->groundDropLimit = -68342.0f;
        break;
    }
    if (work->groundDropLimit == -68342.0f)
        return g_characterGroundDropLimit;
    return work->groundDropLimit;
}
#endif

float CCOW_ProcessGlobalGroundDropLimit(int32_t mode, float limit) {
    switch (mode) {
    case 1:
        g_characterGroundDropLimit = limit;
        break;
    case 2:
        g_characterGroundDropLimit = 0.069999993f;
        break;
    }
    return g_characterGroundDropLimit;
}

int32_t CCOW_GetCharacterShape(Character *character, const Vector3 *position, CollisionQuery *shape) {
    Character *volatile owner = character;
    const Vector3 *volatile origin = position;
    const CharacterCollisionWork *volatile work;
    if (!owner)
        return 0;
    if (!(work = ((const CharacterCollisionWork *)(GetHeapMemoryForMODL(owner, SHEN_NAME_VALUE(COMPONENT_CCOW))))))
        return 0;
    if (!origin) {
        *shape = work->CCW_U shape;
    } else {
        shape->mode = work->CCW_U shape.mode;
        shape->shape.parallelogram.edgeA.x = work->CCW_U shape.shape.parallelogram.edgeA.x;
        shape->shape.parallelogram.edgeA.y = work->CCW_U shape.shape.parallelogram.edgeA.y;
        shape->shape.parallelogram.edgeB.x = work->CCW_U shape.shape.parallelogram.edgeB.x;
        shape->shape.parallelogram.edgeB.y = work->CCW_U shape.shape.parallelogram.edgeB.y;
        CCOW_BuildShape(shape, origin, work->cachedYaw, ((const Vector3 *)(&work->width)));
    }
    return 1;
}

uint32_t CCOW_GetAvoidanceResult(Character *character) {
    const CharacterCollisionWork *const work = ((const CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))));
    if (!work)
        return 0;
    return work->avoidanceResult;
}

int32_t CCOW_GetSteeringAngle(Character *character) {
    const CharacterCollisionWork *const work = ((const CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))));
    if (!work)
        return 0;
#if SHENMUE_IS_S1
    return work->steeringAngle;
#else
    return work->avoidanceParameter;
#endif
}

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
float CCOW_GetRadialExtent(Character *character) {
    const CharacterCollisionWork *const work = ((const CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))));
    if (!work)
        return 0.39999998f;
    return work->radialExtent;
}
#endif

int32_t CCOW_IsPositionChanged(Character *character) {
    const CharacterCollisionWork *const work = ((const CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))));
    if (!work)
        return 1;
    return (int8_t)(work->changed);
}

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void ccowSetGroundYOffset(Character *character, float offset) {
    CharacterCollisionWork *const work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))));
    if (work)
        work->groundYOffset = offset;
}
#endif

#if SHENMUE_IS_S1
float ccowGetGroundYOffset(Character *character) {
    const CharacterCollisionWork *const work = ((const CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))));
    if (!work)
        return 0.0f;
    return work->groundYOffset;
}
#endif

#if SHENMUE_IS_S1
const CollisionQuery *COLS_BeginMovingCharacterCollisionShape(Character **character) {
    g_characterCollisionIterator = g_characterCollisionHead;
    return COLS_GetNextCharacterCollisionShape(character, 0);
}

const CollisionQuery *COLS_NextMovingCharacterCollisionShape(Character **character) {
    return COLS_GetNextCharacterCollisionShape(character, 0);
}

const CollisionQuery *COLS_BeginCharacterCollisionShape(Character **character) {
    g_characterCollisionIterator = g_characterCollisionHead;
    return COLS_GetNextCharacterCollisionShape(character, 1);
}

const CollisionQuery *COLS_NextCharacterCollisionShape(Character **character) {
    return COLS_GetNextCharacterCollisionShape(character, 1);
}

const CollisionQuery *COLS_GetNextCharacterCollisionShape(Character **character, int32_t mode) {
    Vector3 position;
    float playerY;
    register float playerTop;
    CharacterCollisionWork *work;
    CollisionQuery *result;
    Character *const player = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;

    CHAR_GetPosition(player, &position);
    playerY = position.y;
    *character = nullptr;
    result = nullptr;
    playerTop = playerY + 1.8f;
    while (!result && (work = g_characterCollisionIterator) != nullptr) {
        float height;
        Character *const candidate = work->character;
        if ((work->height < 0.0f ? -work->height : work->height) < 1.1920929e-07f)
            height = 0.0f;
        else
            height = work->height;
        if (CHAR_IsActive(candidate) && candidate != player) {
            CHAR_GetPosition(candidate, &position);
            if ((mode && CAME_IsCollisionEnabled()) || CHAR_GetTransformNode(player)->child == CHAR_GetTransformNode(candidate)->child) {
                if (playerTop > position.y && position.y + height > playerY) {
                    if (!CHAR_IsVisible(candidate))
                        work->publishedFlags &= 0xfffffeffU;
                    if ((work->publishedFlags & 0x100U) && (work->publishedFlags & 4U) && (mode || CHAR_HasMotionFlags(candidate, 0))) {
                        *character = candidate;
                        result = &work->u.shape;
                        if (mode && CAME_IsCollisionEnabled() && work->u.shape.mode == CQ_Parallelogram) {
                            COLS_TransformCharacterParallelogram(player, result, &g_characterCollisionShapeScratch);
                            result = &g_characterCollisionShapeScratch;
                        }
                    }
                }
            }
        }
        g_characterCollisionIterator = g_characterCollisionIterator->next;
    }
    return result;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/chrd_dc.h"
#include "s1/map_frustum_dc.h"
#include "s1/shadow_volume_dc.h"
#if SHENMUE_IS_S1
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterCollisionTokens[] = {"Level", "Adjust", "Contact", "Size", "Weight", nullptr};
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterCollisionContactTokens[] = {"Range", "Radius", "Height", nullptr};
#endif
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/motion_dc.h"
#include "s1/player_control_dc.h"
#include "platform/dc/sdk_dc.h"
#include "common/matrix_stack_dc.h"
#include <errno.h>
#include <mathf.h>
#include <string.h>
#include <strings.h>

int32_t CCOW_HasComponent(Character *character) {
    return GetHeapMemoryForMODL(character, COMPONENT_CCOW) ? 1 : 0;
}

float CCOW_GetRadialExtent(Character *character) {
    const CharacterCollisionWork *const work = ((const CharacterCollisionWork *)(GetHeapMemoryForMODL(character, COMPONENT_CCOW)));
    if (!work)
        return 0.39999998f;
    return work->radialExtent;
}

void CCOW_Allocate(Character *character) {
    CharacterCollisionWork *const work =
        ((CharacterCollisionWork *)(AllocateHeapMemoryMODL(character, COMPONENT_CCOW, sizeof(CharacterCollisionWork), CCOW_Callback)));
    CCOW_ApplyDefaultDefinition(character);
    if ((work->next = g_characterCollisionHead) != nullptr)
        work->next->previous = work;
    work->previous = nullptr;
    g_characterCollisionHead = work;
    work->character = character;
    work->publishedFlags = work->stateFlags;
    SetHeapMemoryFreeCallback(character, COMPONENT_CCOW, CCOW_Cleanup);
}

void CCOW_Cleanup(Character * unused, void *data) {
    CharacterCollisionWork *const work = ((CharacterCollisionWork *)(data));
    if (work->next)
        work->next->previous = work->previous;
    if (work->previous)
        work->previous->next = work->next;
    else
        g_characterCollisionHead = work->next;
}

void CCOW_ApplyDefaultDefinition(Character *character) {
    CharacterCollisionWork *const work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, COMPONENT_CCOW)));
    work->radius = 0.29999999f;
    work->groundOffset = 0.0f;
    work->groundDropLimit = -68342.0f;
    work->level = 0;
    work->stateByte = 0;
    work->maxAngle = 0;
    work->distanceLimit = 0.0f;
    work->interactionHeight = 0.0f;
    work->shape.mode = CQ_Circle;
    work->width = 0.39999998f;
    work->height = 1.5f;
    work->depth = 0.39999998f;
    work->radialExtent = work->width;
    work->lateralDamp = 0.0f;
    work->lastAdjustMagnitude = 0.0f;
    work->forwardDamp = 0.0f;
    work->verticalClampAcceleration = 0.0f;
    work->verticalClampLimit = 0.0f;
    work->weight = 60.0f;
    work->stateFlags = 7;
    work->interactionState = 0;
    work->adjustmentScale = 1.0f;
    CCOW_ControlCandidateObjects(character, 0, 0);
    CCOW_SetProximityState(character, 0, 0, 0.0f);
    work->previousY = 0.0f;
    work->changed = 1;
}

int32_t CCOW_ControlCandidateObjects(Character *character, int32_t mode, uint32_t object) {
    int32_t index;
    CharacterCollisionWork *const work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, COMPONENT_CCOW)));
    if (!work)
        return 0;
    index = 0;
    if (mode == 0) {
        int32_t slot;
        work->candidateObjectCount = 0;
        for (slot = 0; slot < 8; slot += 2) {
            work->candidateObjects[slot] = 0;
            work->candidateObjects[slot + 1] = 0;
        }
    } else if (mode == 1) {
        while (index < 8 && work->candidateObjects[index] != object)
            ++index;
    } else if (mode == 2) {
        if (object && !CCOW_ControlCandidateObjects(character, 1, object)) {
            while (index < 8 && work->candidateObjects[index])
                ++index;
            if (index < 8) {
                work->candidateObjects[index] = object;
                ++work->candidateObjectCount;
            }
        }
    } else if (mode == 3 && object) {
        while (index < 8 && work->candidateObjects[index] != object)
            ++index;
        if (index < 8) {
            work->candidateObjects[index] = 0;
            --work->candidateObjectCount;
        }
    }
    return index != 8;
}

float CCOW_ProcessGroundDropLimit(Character *character, int32_t mode, float value) {
    CharacterCollisionWork *const work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, COMPONENT_CCOW)));
    if (!work)
        return g_characterGroundDropLimit;
    if (mode == 1)
        work->groundDropLimit = value;
    else if (mode == 2)
        work->groundDropLimit = kUnspecifiedCharacterGroundDropLimit;
    return work->groundDropLimit == kUnspecifiedCharacterGroundDropLimit ? g_characterGroundDropLimit : work->groundDropLimit;
}

int32_t CCOW_SetProximityState(Character *character, uint32_t flags, uint32_t object, float distance) {
    CharacterCollisionWork *const work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, COMPONENT_CCOW)));
    if (!work)
        return 0;
    work->proximityCooldown = 0;
    if (!flags) {
        work->proximityFlags = 0;
        work->proximityObject = 0;
        work->proximityDistance = 0.0f;
    } else {
        if (flags & 0x10U)
            work->proximityFlags |= 0x10U;
        if (flags & 0x100U)
            work->proximityFlags = flags & 0x3fU;
        if (flags & 0x80U)
            work->proximityObject = object;
        if (flags & 0x40U)
            work->proximityDistance = distance;
    }
    return 1;
}

int32_t CCOW_CheckStateFlags(Character *character, uint32_t mask) {
    const CharacterCollisionWork *work;
    if ((work = ((const CharacterCollisionWork *)(GetHeapMemoryForMODL(character, COMPONENT_CCOW)))) != nullptr && (work->stateFlags & mask))
        return 1;
    return 0;
}

int32_t CCOW_RecoverCircleFacingMovement(CharacterMovementWork *work) {
    Vector3 target;
    int32_t difference;
    int32_t magnitude;
    int32_t angle;
    float length;
    float scale;
    Vector2 rotation;
    float x;
    float z;
    float attenuation;
    const CollisionQuery *const shape = ((const CollisionQuery *)(work->collision->avoidanceTarget));
    {
    struct Vector3 initialValue1 = {0};
    initialValue1.x = shape->shape.circle.center.x;
    initialValue1.y = 0.0f;
    initialValue1.z = shape->shape.circle.center.y;
    target = initialValue1;
}
    difference = CCOW_GetMovementAngleToTarget(&work->basePosition, &target, &work->movement);
    magnitude = difference < 0 ? -difference : difference;
    if (magnitude >= 0x4000) {
        work->collision->avoidanceLock = 1;
        return 1;
    }
    if (magnitude < 0x2000)
        return 0;
    angle = (difference > 0 ? 0x4000 : -0x4000) - difference;
    length = CalculatePlanarMagnitude(work->movement.x, work->movement.z);
    scale = length * CosFixed(angle);
    if (!(length > 0.0f))
        return 0;
    work->movement.x = (work->movement.x * scale) / length;
    work->movement.z = (work->movement.z * scale) / length;

    CalculateFixedSinCos(angle, &rotation);
    x = work->movement.z * rotation.x;
    x = __builtin_fmaf(rotation.y, work->movement.x, x);
    z = -(work->movement.x * rotation.x);
    z = __builtin_fmaf(rotation.y, work->movement.z, z);
    attenuation = SinFixed(difference);
    if (0.0f > attenuation)
        attenuation = -attenuation;
    x *= attenuation;
    z *= attenuation;
    work->movement.x = x;
    work->movement.z = z;
    work->collision->avoidanceLock = 1;
    return 1;
}

int32_t CCOW_RecoverFacingMovement(CharacterMovementWork *work) {
    int32_t recovered = 0;
    if ((work->collision->avoidanceMode == 1 || work->collision->avoidanceMode == 7) && *((const int32_t *)(work->collision->avoidanceTarget)) == CQ_Circle &&
        CCOW_RecoverCircleFacingMovement(work))
        recovered = 1;
    if (!recovered && work->collision->avoidanceMode != 7) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (control->ryo == work->character && ((uint8_t)(ryoGetControlMode())) == 2 && navIsNavigationControlBlocked() &&
            (!navGetTurnConstraintActive() || !navGetSpeedConstraintActive() || navGetPathState() != 1)) {
            int32_t base;
            int32_t offset;
            work->movement.x = 0.0f;
            work->movement.z = -(work->movementLength * CosFixed(navGetMovementYawOffset()));
            Matrix4x4_Push(nullptr);
            njUnitMatrix(nullptr);
            base = navGetMovementBaseYaw();
            offset = navGetMovementYawOffset();
            Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(base + offset)));
            Matrix4x4_TransformPoint(&work->movement, &work->movement);
            Matrix4x4_Pop(1);
            recovered = 1;
        }
    }
    if (!recovered) {
        work->movement.x = 0.0f;
        work->movement.y = 0.0f;
        work->movement.z = 0.0f;
        work->movementLength = 0.0f;
        work->collision->lateralDamp = 0.0f;
        work->collision->lastAdjustMagnitude = 0.0f;
        work->collision->forwardDamp = 0.0f;
        work->collision->avoidanceResult = 2;
    } else {
        work->collision->avoidanceMode = 0;
        work->collision->avoidanceTarget = nullptr;
        work->candidates[0].flags = 0;
        work->grounded = 0;
        work->collision->avoidanceResult = 1;
        CCOW_BuildMovementShape(work);
    }
    return recovered;
}

void CCOW_Callback(Character *character, void *data) {
    Vector3 world;
    CharacterMovementWork state;
    CharacterCollisionWork *const work = ((CharacterCollisionWork *)(data));
    const MapControlData * control;

    CHAR_GetPosition(character, &world);
    work->changed = world.y != work->previousY ? 1 : 0;
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo == character)
        navRefreshAuxiliaryCollisionShapes();
    work->stateFlags &= 0xffffe9ffU;
    work->stateFlags |= 0x100U;
    if (work->proximityFlags & 7U) {
        if (work->proximityCooldown) {
            --work->proximityCooldown;
        } else {
            if (work->proximityFlags & 8U)
                work->proximityFlags |= 0x10U;
            if (work->proximityFlags & 0x10U) {
                float distance;
                uint32_t mask;
                Vector3 position;
                Vector3 target;
    const MapControlData * current;
    Character * other;

                CHAR_GetPosition(character, &position);
                current = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                other = CHID_Find(current->scenarioTask, work->proximityObject);
                CHAR_GetPosition(other, &target);
                distance = CalculatePlanarDistanceBetweenPoints(&position, &target);
                mask = (work->proximityFlags & 7U) | 1U;
                if (work->proximityDistance > distance)
                    work->stateFlags |= mask;
                else
                    work->stateFlags &= ~mask;
                if (work->proximityFlags & 0x20U) {
                    const int32_t frames = ((int32_t)((distance - work->proximityDistance) * 4.0f));
                    work->proximityCooldown = ((uint32_t)(frames < 0 ? -frames : frames));
                }
            }
        }
        work->proximityFlags &= ~0x10U;
    }

    CHAR_GetLocalPosition(character, &state.basePosition);
    state.yaw = ((uint32_t)(MOTM_GetWorldYaw(character)));
    if (!(work->stateFlags & 7U))
        goto publish;
    if (!(work->publishedFlags & 7U))
        CCOW_UpdateShape(work, &state.basePosition, state.yaw);
    if (MOTM_HasComponent(character) && MOTM_GetPoseEvaluationStage(character) >= 2 && !CHAR_HasMotionFlags(character, 5))
        goto publish;
    work->stateFlags |= 0x200U;
    CHAR_GetAccumulatedDisplacement(character, &state.movement);
    {
        Vector3 original;
    original = state.movement;
        state.movement.x += work->lateralDamp;
        state.movement.y += work->lastAdjustMagnitude;
        state.movement.z += work->forwardDamp;
        if (work->stateFlags & 0x800U) {
            state.basePosition.x += work->carryDelta.x;
            state.basePosition.y += work->carryDelta.y;
            state.basePosition.z += work->carryDelta.z;
            state.movement.x -= work->carryDelta.x;
            state.movement.y -= work->carryDelta.y;
            state.movement.z -= work->carryDelta.z;
        }
        if (work->targetPosition.x == state.basePosition.x && work->targetPosition.y == state.basePosition.y &&
            work->targetPosition.z == state.basePosition.z) {
            if (work->stateByte == 1 && work->cachedYaw == state.yaw && state.movement.x == 0.0f && state.movement.y == 0.0f && state.movement.z == 0.0f)
                goto publish;
        } else if (!(work->stateFlags & 0x800U) && state.movement.x == 0.0f && state.movement.y == 0.0f && state.movement.z == 0.0f) {
            work->stateFlags |= 0x400U;
            state.movement.x = state.basePosition.x - work->targetPosition.x;
            state.movement.y = state.basePosition.y - work->targetPosition.y;
            state.movement.z = state.basePosition.z - work->targetPosition.z;
            state.basePosition = work->targetPosition;
        }
        state.movementLength = Vector3_CalcMagnitude(&(state.movement));
        state.grounded = 0;
        state.queryFlags = 0x10;
        state.character = character;
        state.collision = work;
        state.yawTolerance = 0x7fff;
        state.verticalOffset = 0.0f;
        state.shape.mode = work->shape.mode;
        {
    struct Vector3 initialValue2 = {0};
    initialValue2.x = work->width;
    initialValue2.y = work->height;
    initialValue2.z = work->depth;
    state.extents = initialValue2;
}
        state.radialExtent = work->radialExtent;
        CCOW_BuildMovementShape(&state);
        work->avoidanceLock = 0;
        work->avoidanceResult = 0;
        if (work->avoidanceMode) {
            work->avoidanceResult = ((uint32_t)(CCOW_AdjustAvoidanceMovement(&state)));
            if (work->stateFlags & 0x800U) {
                state.basePosition.x -= work->carryDelta.x;
                state.basePosition.y -= work->carryDelta.y;
                state.basePosition.z -= work->carryDelta.z;
                state.movement.x += work->carryDelta.x;
                state.movement.y += work->carryDelta.y;
                state.movement.z += work->carryDelta.z;
            }
            CCOW_BuildMovementShape(&state);
        }
        state.blocked = 0;
        CCOW_GatherMovementCandidates(&state, 1);
        if (state.blocked && CCOW_RecoverFacingMovement(&state))
            CCOW_GatherMovementCandidates(&state, 1);
        if (!(work->stateFlags & 0x80U)) {
            if (!state.grounded) {
                work->lastAdjustMagnitude -= 0.010888887f;
                if (-0.5f > work->lastAdjustMagnitude)
                    work->lastAdjustMagnitude = -0.5f;
            } else {
                work->stateByte = 1;
            }
        } else {
            state.movement.y -= work->lastAdjustMagnitude;
            work->lastAdjustMagnitude = 0.0f;
            work->stateByte = 1;
        }
        if (!(work->stateFlags & 0x400U)) {
            MotionInformationPrefix *const motion = MOTN_getMOTM(character);
            CHAR_SetAccumulatedDisplacement(character, &state.movement);
            work->previousY = world.y + state.movement.y;
            if (motion)
                MOTI_ApplyPositionOffset(motion, state.movement.x - original.x, state.movement.y - original.y, state.movement.z - original.z);
        } else {
            state.movement = original;
        }
        if (state.movement.y != 0.0f) {
            float acceleration;
            float difference;
            MotionInformationPrefix *const motion = MOTN_getMOTM(character);
            CHAR_GetLocalY(character);
            acceleration = 0.0019999999f;
            work->verticalClampAcceleration += acceleration;
            work->verticalClampLimit += work->verticalClampAcceleration;
            if (state.movement.y > work->verticalClampLimit) {
                state.movement.y = work->verticalClampLimit;
            } else if (-work->verticalClampLimit > state.movement.y) {
                state.movement.y = -work->verticalClampLimit;
            } else {
                work->verticalClampLimit -= acceleration;
                if (0.0f > work->verticalClampLimit)
                    work->verticalClampLimit = 0.0f;
                work->verticalClampAcceleration = 0.0f;
            }
            CHAR_SetAccumulatedDisplacement(character, &state.movement);
            work->previousY = world.y + state.movement.y;
            difference = state.movement.y - original.y;
            if (difference != 0.0f && motion)
                MOTI_ApplyPositionOffset(motion, 0.0f, difference, 0.0f);
        } else {
            work->verticalClampLimit -= 0.005f;
            if (0.0f > work->verticalClampLimit)
                work->verticalClampLimit = 0.0f;
            work->verticalClampAcceleration = 0.0f;
        }
        CCOW_UpdateShape(work, &state.intersection, state.yaw);
    }
publish:
    work->stateFlags &= ~0x800U;
    work->publishedFlags = work->stateFlags;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

int32_t COLS_TestMapSegment(const Vector2 *start, const Vector2 *end, const uint8_t *mask) {
    CollisionQuery query;
    query.mode = CQ_Line;
    query.shape.line.end = *start;
    query.shape.line.start = *end;
    return ExecuteMathFnWrapper(((const CollisionLineQuery *)(&query)), mask);
}

#endif
