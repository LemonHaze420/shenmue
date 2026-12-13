#include "shenmue_dc.h"

#define VF_STAGE_WORD_FLOAT(bits) u32AsFloat(bits)

#define VF_STAGE_ZERO(value) memset(&(value), 0, sizeof(value))

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "shenmue_dc.h"
#include "s1/task/vf_stage_utils_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/task/vfcl_dc.h"
#include "s1/task/vf_fighting_style_base_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/mt5_types_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include <mathf.h>

#include <string.h>
#include "s1/task/vf_internal_dc.h"

void EFFE_SpawnVFFightGroundEffect(uint8_t type, VFActor *actor, Character *character);

typedef float StageScalar;
#define g_pVOBJ g_vfStageAnimationSlots
int32_t g_vfStageObjectHandledSlots = 0;
#define g_vfHitObjectHandled g_vfStageObjectHandledSlots
#define g_maxDist g_vfStageObjectMaximumDistanceSquared

struct QueryShape {
    int32_t mode;
    Vector3 packed[3];
};
typedef struct StageCircleQuery {
    int32_t mode;
    CollisionCircle circle;
} StageCircleQuery;
typedef struct StageParallelogramQuery {
    int32_t mode;
    CollisionParallelogram parallelogram;
} StageParallelogramQuery;

enum { SimpleRadial_CircleXZ_CalculateDistanceWithinRange = CQ_Circle };
enum { OrientedBox_OrientedRectXZ_IsPointInTriangle = CQ_Parallelogram };
struct CharacterVectorCollisionResult {
    uint32_t flags;
    float fraction;
    int32_t angle;
};
void SelectCharacterMapQuery(Character *character) {
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
}
#define ExecuteMathFnWrapper vfStageExecuteMathFnWrapper
int32_t ExecuteMathFnWrapper(const QueryShape *query, const uint8_t *mask) {
    return COLS_QueryMapShape(query, mask);
}
bool CheckVectorWithinConditions(SHEN_CREF(QueryShape) first, SHEN_CREF(QueryShape) second) {
    return COLS_TestShapeIntersection(&first, &second) != 0;
}
void DispatchVectorOrientationTests(
    SHEN_CREF(QueryShape) shape, CharacterVectorCollisionResult *result, SHEN_CREF(Vector2) origin, SHEN_CREF(Vector2) movement, float radius) {
    CollisionCircleSweepQuery sweep;
    sweep.u.type = CQ_Unknown10;
    sweep.direction = movement;
    sweep.u1.result.flags.result = result->flags & 7U;
    sweep.u1.result.flags.hitRecordRequested = (result->flags & 8U) != 0;
    sweep.u1.result.flags.alternate = 0;
    sweep.u1.result.fraction = result->fraction;
    sweep.u1.result.hitRecord = result->angle;
    sweep.width = radius;
    sweep.position = origin;
    COLS_DispatchSweptQuery(((const CollisionQuery *)(&shape)), &sweep);
    result->flags = (result->flags & ~7U) | sweep.u1.result.flags.result;
    result->fraction = sweep.u1.result.fraction;
    result->angle = sweep.u1.result.hitRecord;
}
Vector3i CHAR_EulerAnglesFromMatrix(SHEN_CREF(Matrix4x4) matrix) {
    Vector3i angles;
    Matrix4x4_ExtractEulerAngles(&matrix, &angles);
    return angles;
}

SHEN_INLINE constexpr StageScalar StageConstant(double pcValue, uint32_t dcBits) {
    return u32AsFloat(dcBits);
}

void StageLoadIdentity() {
    UnitCurrentMatrix();
}
Matrix4x4 StageCurrentMatrix() {
    Matrix4x4 matrix;
    GetMatrix(&matrix);
    return matrix;
}
static const Matrix4x4 *StageCopyCurrentMatrix(Matrix4x4 *matrix) {
    *matrix = StageCurrentMatrix();
    return matrix;
}
Vector3 StageCharacterPosition(Character *character) {
    Vector3 position;
    CHAR_GetPosition(character, &position);
    return position;
}
void StageTransposeMatrix() {
    Matrix4x4 matrix;
    matrix = StageCurrentMatrix();
    {
    size_t row = 0;
    for (; row < 4; ++row)
        {
        size_t column = row + 1;
        for (; column < 4; ++column) {
            float *const rowData = (float *)&matrix.rows[row];
            float *const columnData = (float *)&matrix.rows[column];
            const float swapped = rowData[column];
            rowData[column] = columnData[row];
            columnData[row] = swapped;
        }
    }
        }
    LoadMatrix(&matrix);
}
void StagePublishCharacter(VFStageObject *object) {
    if (!object->VFSO_U10 otherCharacter)
        return;
    CHAR_SetLocalPosition(object->u10.otherCharacter, &object->position);
    CHAR_SetLocalRotation(object->u10.otherCharacter, &object->rotation);
}

void ResetStageObjectMotion(VFStageObject *object) {
    object->VFSO_U8 localVelocity.x = 0.0f;
    object->VFSO_U8 localVelocity.y = 0.0f;
    object->VFSO_U8 localVelocity.z = 0.0f;
    object->VFSO_U9 angle.x = 0;
    object->VFSO_U9 angle.y = 0;
    object->VFSO_U9 angle.z = 0;
    object->VFSO_U3 stateFlags &= 0xfffffd84U;
}

void vfStageObjectResetHit(VFActor *actor) {
    vfSetStageObjectHit(actor->stageHitObjectIndex, NULL);
}

void vfStageObjectApplyVelocity(VFActor *actor) {
    vfSetStageObjectHit(actor->stageHitObjectIndex, NULL);
    vfSetStageObjectVelocity(actor->stageHitObjectIndex, -(CalculateFixedSine((int16_t)actor->hitDirectionAngle) * 0.2f), 0.099999995f,
                             -(CalculateFixedCosine((int16_t)actor->hitDirectionAngle) * 0.2f));
}

static void vfStageEulerFromMatrix(const Matrix4x4 *m, Vector3i *rotation) {
    float sine;
    rotation->z = 0;
    if (((const float *)(m))[0] * ((const float *)(m))[6] - ((const float *)(m))[2] * ((const float *)(m))[4] < 0.0f)
        sine = -SHEN_SQRT(((const float *)(m))[6] * ((const float *)(m))[6] + ((const float *)(m))[4] * ((const float *)(m))[4]);
    else
        sine = SHEN_SQRT(((const float *)(m))[6] * ((const float *)(m))[6] + ((const float *)(m))[4] * ((const float *)(m))[4]);
    rotation->x = Shenmue_Atan2Fixed(sine, ((const float *)(m))[5]);
    rotation->y = -((int32_t)(Shenmue_Atan2Fixed(((const Vector3 *)(m))->z, ((const Vector3 *)(m))->x)));
}

void vfStageObjectResetAndActivateForChara(int32_t index, Character *character) {
    VFStageObject *object = &(*g_vfStageObjs[index]);
    ResetStageObjectMotion(&((*object)));
    if (!character)
        return;
    if ((object->VFSO_U2 object->VFSAW_U1 entityFlags & 0x40U) != 0) {
        Vector3 position;
        position = StageCharacterPosition(character);
        {
        const uint16_t bearing = Shenmue_Atan2Fixed(position.z - object->position.z, position.x - object->position.x);
        if (((0U - (((uint32_t)(object->rotation.y)) + bearing)) & 0x8000U) == 0)
            object->VFSO_U3 stateFlags |= 0x200U;
        object->VFSO_U6 field38 = object->rotation.x;
    }
    }
    object->VFSO_U3 stateFlags |= 1U;
    object->VFSO_U12 character = character;
}

static constexpr float kStageObjectEpsilon = 1.1920929e-07f;
static constexpr uint32_t kVobjToken = SHEN_NAME4('V', 'O', 'B', 'J');

struct VFStageHitProbe {
    uint32_t hitState;
    Vector3 position;
    VFStageObject *other;
    VFActor *actor;
};

VFCLTaskData *StageObjectCollision(const VFActor *actor) {
    return ((VFCLTaskData *)(actor->game->collisionData));
}

const uint8_t *StageObjectCollisionMask() {
    MapControlData *const control = g_mapControlTask ? ((MapControlData *)(g_mapControlTask->task_data_ptr)) : nullptr;
    return control ? ((const uint8_t *)(control->cycleMask)) : nullptr;
}

void SetStageCharacterVisible(Character *character, bool visible) {
    CHAR_SetMotionFlags(character, 3, visible);
}

float StageObjectGroundHeight(Vector3 *position) {
    if (SHEN_FABS(position->y) < kStageObjectEpsilon)
        position->y = 0.0f;
    {
    const float y = position->y;
    position->y = ((float)(((StageScalar)(y)) + ((StageScalar)(1.0))));
    {
    const float ground = mapUpdateIntersectionStateAtLocalPoint(position);
    position->y = y;
    return ground;
}
}
}

bool StageObjectMovingFast(SHEN_CREF(Vector3) velocity) {
    return ((StageScalar)(SHEN_FABS(velocity.x))) > ((StageScalar)(0.02)) || ((StageScalar)(SHEN_FABS(velocity.y))) > ((StageScalar)(0.02)) ||
        ((StageScalar)(SHEN_FABS(velocity.z))) > ((StageScalar)(0.02));
}

void RotateAroundAxis_PrecomputedTrig(SHEN_CREF(Vector3) axis, float sine, float cosine) {
    const float x = axis.x;
    const float y = axis.y;
    const float z = axis.z;
    const float inverse = 1.0f - cosine;
    const float zx = z * x * inverse;
    const float yx = y * x * inverse;
    const float zy = z * y * inverse;
    Matrix4x4 rotation;
    memset(&rotation, 0, sizeof(rotation));
    rotation.rows[0].x = (1.0f - x * x) * cosine + x * x;
    rotation.rows[0].y = z * sine + yx;
    rotation.rows[0].z = zx - y * sine;
    rotation.rows[0].w = 0.0f;
    rotation.rows[1].x = yx - z * sine;
    rotation.rows[1].y = (1.0f - y * y) * cosine + y * y;
    rotation.rows[1].z = x * sine + zy;
    rotation.rows[1].w = 0.0f;
    rotation.rows[2].x = y * sine + zx;
    rotation.rows[2].y = zy - x * sine;
    rotation.rows[2].z = (1.0f - z * z) * cosine + z * z;
    rotation.rows[2].w = 0.0f;
    rotation.rows[3].x = 0.0f;
    rotation.rows[3].y = 0.0f;
    rotation.rows[3].z = 0.0f;
    rotation.rows[3].w = 1.0f;
    MATRIX_CALL(Multiply)(&rotation);
}

void CreateAndApplyRotationMatrix(const Vector3 *from, const Vector3 *to) {
    Vector3 axis;
    axis.x = to->z * from->y - to->y * from->z;
    axis.y = to->x * from->z - from->x * to->z;
    axis.z = from->x * to->y - to->x * from->y;
    {
    const float length = SHEN_SQRT(axis.y * axis.y + axis.x * axis.x + axis.z * axis.z);
    if (length > 0.0f) {
        const float inverse = 1.0f / length;
        {
            Vector3 assignTemp;
            assignTemp.x = axis.x * inverse;
            assignTemp.y = axis.y * inverse;
            assignTemp.z = axis.z * inverse;
            axis = assignTemp;
        }
    }
    {
    float cosine = from->x * to->x + to->y * from->y + from->z * to->z;
    float sine = length;
    if (length == 0.0f) {
        if (cosine >= 0.0f)
            return;
        cosine = -1.0f;
        sine = 0.0f;
        axis.x = from->y;
        axis.y = from->z;
        axis.z = from->x;
    }
    RotateAroundAxis_PrecomputedTrig(axis, sine, cosine);
}
}
}

void vfApplyLocalAxisRotationToVector(const VFStageObject *object, Vector3 *vector) {
    StageLoadIdentity();
    MATRIX_CALL(SetViewMatrixFromEuler)(object->rotation.x, object->rotation.y, object->rotation.z);
    Matrix4x4_Push(nullptr);
    StageTransposeMatrix();
    {
    Matrix4x4 localCopy; const Matrix4x4 *local = StageCopyCurrentMatrix(&localCopy);
    const float y = local->rows[1].y * vector->y + local->rows[0].y * vector->x + local->rows[2].y * vector->z;
    const float z = local->rows[1].z * vector->y + local->rows[0].z * vector->x + local->rows[2].z * vector->z;
    MATRIX_CALL(Pop)(1);
    {
    Matrix4x4 worldCopy; const Matrix4x4 *world = StageCopyCurrentMatrix(&worldCopy);
    vector->x = world->rows[1].x * y + world->rows[0].x * 0.0f + world->rows[2].x * z;
    vector->y = world->rows[1].y * y + world->rows[0].y * 0.0f + world->rows[2].y * z;
    vector->z = world->rows[1].z * y + world->rows[0].z * 0.0f + world->rows[2].z * z;
}
}
}

void vfUpdateStageObjectWorldPos(VFStageObject *object) {
    vfAdvanceStageObject(object);
}

void vfclAdjustMovementByTriangleContact(VFActor *actor, VFStageObject *object, SHEN_CREF(VFStageObjectShape) shape) {
    const VFCLTaskData *collision = StageObjectCollision(actor);
    const Vector3 *previous = &(collision->previousContact[actor->slotIndex]);
    const Vector3 *current = &(collision->currentContact[actor->slotIndex]);
    QueryShape box = {OrientedBox_OrientedRectXZ_IsPointInTriangle};
    memcpy(box.packed, shape.values, sizeof(shape.values));
    {
    CharacterVectorCollisionResult result = {8U, 1e+37f, 0};
    Vector2 origin;
    Vector2 movement;
    origin.x = current->x;
    origin.y = current->z;
    movement.x = previous->x - current->x;
    movement.y = previous->z - current->z;
    DispatchVectorOrientationTests(box, &(result), origin, movement, 0.9f);
    {
    const uint32_t hit = result.flags & 7U;
    if (hit == 2) {
        const float moveX = previous->x - current->x;
        const float moveZ = previous->z - current->z;
        const float centerX =
            ((float)(((StageScalar)(shape.values[4] + shape.values[2])) * ((StageScalar)(0.5)) + ((StageScalar)(shape.values[0])) - ((StageScalar)(current->x))));
        const float centerZ =
            ((float)(((StageScalar)(shape.values[3] + shape.values[5])) * ((StageScalar)(0.5)) + ((StageScalar)(shape.values[1])) - ((StageScalar)(current->z))));
        if (moveZ * centerZ + moveX * centerX > 0.0f) {
            object->VFSO_U7_U velocityX = moveX;
            {
            const float scale = 0.00125f / SHEN_SQRT(centerX * centerX + 0.0f + centerZ * centerZ);
            object->VFSO_U7_U velocityY = scale * centerZ + moveZ;
            object->VFSO_U7_U velocityX = scale * centerX + object->VFSO_U7_U velocityX;
        }
        }
        return;
    }
    if (hit != 1 || !(1.0f > result.fraction) || result.fraction < 0.0f)
        return;
    {
    const float dx = current->x - previous->x;
    const float dz = current->z - previous->z;
    const float remaining = ((float)(((StageScalar)(1.0)) - ((StageScalar)(result.fraction))));
    const uint16_t angle = ((uint16_t)(result.angle));
    const int32_t folded = angle > 0x8000U ? 0x10000 - angle : angle;
    const float cosine = sin_fixed16(((int16_t)(0x4000 - folded)));
    const float slideX = dx * remaining * cosine;
    const float slideZ = dz * remaining * cosine;
    float pushX = 0.0f;
    float pushZ = 0.0f;
    if (SHEN_FABS(slideX) < kStageObjectEpsilon && SHEN_FABS(slideZ) < kStageObjectEpsilon) {
        pushX = dx * cosine;
        pushZ = dz * cosine;
    } else {
        const float sine = sin_fixed16(((int16_t)(angle)));
        const float rotatedX = cosine * slideX - sine * slideZ;
        const float rotatedZ = cosine * slideZ + sine * slideX;
        const uint16_t direction = Shenmue_Atan2Fixed(rotatedZ, rotatedX);
        const int32_t foldedDirection = direction > 0x8000U ? 0x10000 - direction : direction;
        pushX = ((float)(((StageScalar)(sin_fixed16(((int16_t)(0x4000 - foldedDirection))))) * ((StageScalar)(0.01)) + ((StageScalar)(rotatedX))));
        pushZ = ((float)(((StageScalar)(sin_fixed16(((int16_t)(direction))))) * ((StageScalar)(0.01)) + ((StageScalar)(rotatedZ))));
    }
    if (pushZ * pushZ + pushX * pushX > object->VFSO_U7_U velocityY * object->VFSO_U7_U velocityY + object->VFSO_U7_U velocityX * object->VFSO_U7_U velocityX) {
        object->VFSO_U7_U velocityX = -pushX;
        object->VFSO_U7_U velocityY = -pushZ;
    }
}
}
}
}

bool vfclCheckRayIntersection(VFActor *actor, float x, float z) {
    (void)SelectCharacterMapQuery(actor->character);
    {
    const Vector3 *previous = &(StageObjectCollision(actor)->previousContact[actor->slotIndex]);
    QueryShape query = {SimpleRadial_CircleXZ_CalculateDistanceWithinRange};
    query.packed[0].x = 0.9f; query.packed[0].y = x + previous->x; query.packed[0].z = z + previous->z;
    return ExecuteMathFnWrapper(&query, StageObjectCollisionMask()) != 0;
}
}

bool vfclCheckContactWithStageObject(VFStageObject *object, VFActor *actor, bool useObjectVelocity);

bool vfStageObjectBuildKeyframeCursors(VFStageObject *object) {
    const VOBJ *source = object->VFSO_U2 object;
    VFStageObjectKeyframeCursor *const cursors = ((VFStageObjectKeyframeCursor *)(HLib_AllocHeapMemBlock(
        ((int32_t)(sizeof(VFStageObjectKeyframeCursor))) * source->animatedNodeCount, ((int32_t)(kVobjToken)))));
    if (!cursors)
        return true;
    object->keyframeCursors = cursors;
    {
    Mt5Object *const model = ((Mt5Object *)(object->u11.linkedObject->model));
    {
    const int32_t *entry = source->keyframeData;
    const int16_t *kind = source->animatedNodeKinds;
    {
    int32_t index = 0;
    for (; index < source->animatedNodeCount; ++index, kind += 2) {
        Mt5Object *const node = shenGetNodeByChildIdx(model, *kind);
        VFStageObjectKeyframeCursor *cursor = &(cursors[index]);
        cursor->node = node;
        {
        const int32_t *channel = entry + 1;
        {
            uint32_t trackIndex;
            for (trackIndex = 0; trackIndex < sizeof(cursor->channels) / sizeof((cursor->channels)[0]); ++trackIndex) {
                VFStageObjectKeyframeChannel *track = &(cursor->channels)[trackIndex];
                const int32_t count = channel[0];
                const int32_t *const keys = channel + 1;
                int32_t key = 1;
                while (key < count && source->startFrame >= keys[2 * key])
                    ++key;
                track->keys = keys;
                track->cursor = ((int16_t)(key));
                track->count = ((int16_t)(count));
                channel = keys + 2 * count;
            }
        }
        entry = ((const int32_t *)(((const SHEN_BYTE *)(entry)) + entry[0]));
    }
    }
    }
    return false;
}
}
}

void vfStageObjectBreak(VFStageObject *object);

void vfProcessHitOutcome(VFStageObject *object, VFActor *self, uint8_t guardState, int16_t hitParameter, int8_t hitDamage) {
    VFMAData *game = &(*self->game);
    g_vfHitObjectHandled |= 1 << self->slotIndex;
    {
    VFActor *owner = nullptr;
    {
        Character *const character = object->VFSO_U12 character;
        if (character) {
            {
            size_t slot = 0;
            for (; slot < kBattleSlots; ++slot) {
                if (game->characters[slot] == character) {
                    owner = game->actors[slot];
                    break;
                }
            }
            }
        }
    }
    if ((object->VFSO_U3 stateFlags & 1U) != 0 && owner && (object->flags & 0x4000U) != 0) {
        const int8_t guardLevel = owner->guardLevel;
        owner->guardLevel = self->guardLevel;
        VFCL_ApplyImpact(owner, self);
        owner->guardLevel = guardLevel;
        return;
    }
    {
    VFActor attacker;
    VF_STAGE_ZERO(attacker);
    {
    VFActor *const hitSource = self->FMWP_U hitSourceActor;
    attacker.game = &(*game);
    {
    VFActor *const target = self->FMW_U1 targetActor;
    self->FMW_U1 targetActor = &attacker;
    self->FMWP_U hitSourceActor = &attacker;
    attacker.FMW_U1 targetActor = self;
    attacker.FMWP_U hitSourceActor = self;
    attacker.hitStateFlags2 = 0x100U;
    attacker.fighterRankId = 80;
    attacker.fighterIdAlt = 80;
    if (guardState == 0xffU) {
        const float ground = StageObjectGroundHeight(&(object->position));
        const float drop = object->position.y - ground;
        guardState = 0.59999996f > ((StageScalar)(drop)) ? 2U : (((StageScalar)(drop)) <= 1.1999999f ? 1U : 0U);
    }
    {
    uint16_t parameter = attacker.hitParameter;
    if (((uint16_t)(hitParameter - 8)) <= 7U) {
        parameter = ((uint16_t)(1U << ((uint8_t)(hitParameter))));
        attacker.hitParameter = parameter;
    }
    attacker.guardState = guardState;
    if (guardState == 0)
        attacker.hitParameter = parameter | 0x1eU;
    else if (guardState == 1)
        attacker.hitParameter = parameter | 0x1fU;
    else if (guardState == 2)
        attacker.hitParameter = parameter | 0x20U;
    attacker.hitDirectionAngle =
        Shenmue_Atan2Fixed(object->position.x - self->FMWP_U2 contactCurrentPosition.x, object->position.z - self->FMWP_U2 contactCurrentPosition.z);
    attacker.hitDamage = ((uint8_t)(hitDamage));
    attacker.postReactionAnimationId = 284;
    attacker.guardLevel = 100;
    VFCL_ApplyImpact(&attacker, self);
    self->FMWP_U hitSourceActor = hitSource;
    self->FMW_U1 targetActor = target;
}
}
}
}
}
}

void vfclFilterObjectHit(VFActor *actor, VFStageObject *object);

void CalculateEulerAnglesFromRotationMatrix(VFStageObject *object, SHEN_CREF(Vector3) axis) {
    Vector3 up;
    up.x = axis.x;
    up.y = 0.0f;
    up.z = axis.z;
    {
    const float length = SHEN_SQRT(axis.x * axis.x + 0.0f + axis.z * axis.z);
    if (length > 0.0f) {
        const float inverse = 1.0f / length;
        up.x = axis.x * inverse;
        up.y = inverse * 0.0f;
        up.z = axis.z * inverse;
    }
    StageLoadIdentity();
    CreateAndApplyRotationMatrix(&axis, &up);
    MATRIX_CALL(SetViewMatrixFromEuler)(object->rotation.x, object->rotation.y, object->rotation.z);
    object->rotation = CHAR_EulerAnglesFromMatrix(StageCurrentMatrix());
}
}

void CalculateAndSetEulerAnglesFromRotationMatrix(VFStageObject *object) {
    StageLoadIdentity();
    MATRIX_CALL(SetViewMatrixFromEuler)(object->rotation.x, object->rotation.y, object->rotation.z);
    {
    const uint32_t flags = object->VFSO_U2 object->VFSAW_U1 entityFlags;
    Matrix4x4 mCopy; const Matrix4x4 *m = StageCopyCurrentMatrix(&mCopy);
    Vector3 axis;
    VF_STAGE_ZERO(axis);
    if ((flags & 0x1c00U) == 0) {
        float a = 0.0f;
        float b = 0.0f;
        float c = 0.0f;
        if ((flags & 0x2000U) != 0)
            a = 1.0f;
        else if ((flags & 0x4000U) != 0)
            b = 1.0f;
        else
            c = 1.0f;
        axis.x = m->rows[1].x * b + m->rows[0].x * a + m->rows[2].x * c;
        axis.y = m->rows[1].y * b + m->rows[0].y * a + m->rows[2].y * c;
        axis.z = m->rows[1].z * b + m->rows[0].z * a + m->rows[2].z * c;
        if (axis.y < 1.0f && axis.y > -1.0f) {
            Vector3 up;
            StageLoadIdentity();
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
            CreateAndApplyRotationMatrix(&axis, &up);
            MATRIX_CALL(SetViewMatrixFromEuler)(object->rotation.x, object->rotation.y, object->rotation.z);
            object->rotation = CHAR_EulerAnglesFromMatrix(StageCurrentMatrix());
        }
        return;
    }
    if ((flags & 0x400U) != 0) {
        axis.x = m->rows[1].x * 0.0f + m->rows[0].x + m->rows[2].x * 0.0f;
        axis.y = m->rows[1].y * 0.0f + m->rows[0].y + m->rows[2].y * 0.0f;
        axis.z = m->rows[1].z * 0.0f + m->rows[0].z + m->rows[2].z * 0.0f;
    } else if ((flags & 0x800U) != 0) {
        axis.x = m->rows[0].x * 0.0f + m->rows[1].x + m->rows[2].x * 0.0f;
        axis.y = m->rows[0].y * 0.0f + m->rows[1].y + m->rows[2].y * 0.0f;
        axis.z = m->rows[0].z * 0.0f + m->rows[1].z + m->rows[2].z * 0.0f;
        if (axis.y >= 1.0f || axis.y <= -1.0f) {
            object->rotation.x = 0x4000;
            object->rotation.y = 0;
            object->rotation.z = 0;
            return;
        }
        CalculateEulerAnglesFromRotationMatrix(&((*object)), axis);
        return;
    } else {
        axis.x = m->rows[0].x * 0.0f + m->rows[1].x * 0.0f + m->rows[2].x;
        axis.y = m->rows[0].y * 0.0f + m->rows[1].y * 0.0f + m->rows[2].y;
        axis.z = m->rows[0].z * 0.0f + m->rows[1].z * 0.0f + m->rows[2].z;
    }
    if (axis.y < 1.0f && axis.y > -1.0f)
        CalculateEulerAnglesFromRotationMatrix(&((*object)), axis);
    else
        memset(&(object->rotation), 0, sizeof(object->rotation));
}
}

void vfCalculateAndTransformPoint(VFStageObject *object, VFStageHitProbe *probe) {
    const VOBJ *source = object->VFSO_U2 object;
    object->position.x = object->position.x + object->VFSO_U7_U velocityX;
    object->position.z = object->VFSO_U7_U velocityY + object->position.z;
    {
    const float floor = StageObjectGroundHeight(&(object->position)) + source->groundOffset;
    const float y = object->position.y;
    if (floor < y) {
        Vector3 ahead;
        ahead.x = object->VFSO_U8 localVelocity.x + object->position.x;
        ahead.y = 0.0f;
        ahead.z = object->VFSO_U8 localVelocity.z + object->position.z;
        ahead.y = ((float)(((StageScalar)(y)) + ((StageScalar)(10.0))));
        {
        float aheadFloor = StageObjectGroundHeight(&(ahead)) + source->groundOffset;
        const float currentY = object->position.y;
        if (aheadFloor > currentY) {
            object->VFSO_U8 localVelocity.x = 0.0f;
            aheadFloor = floor;
            object->VFSO_U8 localVelocity.z = 0.0f;
        }
        {
        const float fall = ((float)(((StageScalar)(object->VFSO_U8 localVelocity.y)) - 0.032666665f));
        object->VFSO_U8 localVelocity.y = fall;
        if (aheadFloor >= fall + currentY)
            object->VFSO_U8 localVelocity.y = aheadFloor - currentY;
        if ((object->VFSO_U3 stateFlags & 2U) != 0 && (source->VFSAW_U1 entityFlags & 0x380U) != 0) {
            StageLoadIdentity();
            MATRIX_CALL(SetViewMatrixFromEuler)(object->rotation.x, object->rotation.y, object->rotation.z);
            if ((source->VFSAW_U1 entityFlags & 0x80U) != 0)
                MATRIX_CALL(RotateAroundX_Wrapper)(((uint16_t)(source->axisRotateStep)));
            else if ((source->VFSAW_U1 entityFlags & 0x100U) != 0)
                MATRIX_CALL(RotateAroundY_Wrapper)(((uint16_t)(source->axisRotateStep)));
            else
                MATRIX_CALL(RotateAroundZ_Wrapper)(((uint16_t)(source->axisRotateStep)));
            object->rotation = CHAR_EulerAnglesFromMatrix(StageCurrentMatrix());
        }
    }
    }
    } else {
        if ((object->VFSO_U3 stateFlags & 0x10U) != 0) {
            if ((object->VFSO_U2 object->VFSAW_U1 entityFlags & 0x40U) != 0)
                vfApplyLocalAxisRotationToVector(object, &(object->VFSO_U8 localVelocity));
            object->VFSO_U8 localVelocity.x = ((float)(((StageScalar)(object->VFSO_U8 localVelocity.x)) * 0.59999996f));
            object->VFSO_U8 localVelocity.z = ((float)(((StageScalar)(object->VFSO_U8 localVelocity.z)) * 0.59999996f));
            if ((source->VFSAW_U1 entityFlags & 0xfc00U) != 0)
                CalculateAndSetEulerAnglesFromRotationMatrix(&((*object)));
            probe->hitState |= 0x10U;
        }
        {
        const float velocityX = object->VFSO_U8 localVelocity.x;
        if (SHEN_FABS(velocityX) < kStageObjectEpsilon && SHEN_FABS(object->VFSO_U8 localVelocity.z) < kStageObjectEpsilon &&
            SHEN_FABS(object->VFSO_U7_U velocityX) < kStageObjectEpsilon && SHEN_FABS(object->VFSO_U7_U velocityY) < kStageObjectEpsilon) {
            object->VFSO_U8 localVelocity.y = 0.0f;
            if (floor <= object->position.y)
                return;
            object->position.y = floor;
            probe->hitState |= 0x10U;
            return;
        }
        if ((object->flags & 0x1000000U) != 0) {
            object->VFSO_U8 localVelocity.x = 0.0f;
            object->VFSO_U8 localVelocity.z = 0.0f;
            object->VFSO_U8 localVelocity.y = floor - object->position.y;
        } else {
            const float currentY = object->position.y;
            object->VFSO_U8 localVelocity.y = floor - currentY;
            object->VFSO_U8 localVelocity.x = ((float)(((StageScalar)(velocityX)) * 0.91999996f));
            object->VFSO_U8 localVelocity.z = ((float)(((StageScalar)(object->VFSO_U8 localVelocity.z)) * 0.91999996f));
            {
            Vector3 ahead;
            ahead.x = object->VFSO_U8 localVelocity.x + object->position.x;
            ahead.y = ((float)(((StageScalar)(currentY)) + ((StageScalar)(10.0))));
            ahead.z = object->VFSO_U8 localVelocity.z + object->position.z;
            if (StageObjectGroundHeight(&(ahead)) + source->groundOffset > floor) {
                object->VFSO_U8 localVelocity.x = 0.0f;
                object->VFSO_U8 localVelocity.z = 0.0f;
            }
        }
        }
    }
    }
    {
    const float moveX = object->VFSO_U8 localVelocity.x;
    const float moveZ = object->VFSO_U8 localVelocity.z;
    object->position.x = moveX + object->position.x;
    object->position.y = object->position.y + object->VFSO_U8 localVelocity.y;
    object->position.z = moveZ + object->position.z;
    if (((StageScalar)(SHEN_FABS(moveX))) < ((StageScalar)(0.01)) && ((StageScalar)(SHEN_FABS(moveZ))) < ((StageScalar)(0.01))) {
        object->VFSO_U8 localVelocity.x = 0.0f;
        object->VFSO_U8 localVelocity.z = 0.0f;
    }
    probe->hitState |= 0x10U;
}
}
}

void vfCheckStageObjectCollisionHitProbe(VFStageObject *object, VFStageHitProbe *probe) {
    (void)SelectCharacterMapQuery(object->VFSO_U10 otherCharacter);
    {
    const VOBJ *source = object->VFSO_U2 object;
    QueryShape query = {SimpleRadial_CircleXZ_CalculateDistanceWithinRange};
    {
    int32_t index = 0;
    for (; index < source->VFSAW_U2 entryCount; ++index) {
        const float *const world = object->worldShapes[index].values;
        if (source->VFSAW_U3 entries[index].type == 1) {
            query.packed[0].x = source->VFSAW_U3 entries[index].values[3];
            query.packed[0].y = world[0] + object->VFSO_U8 localVelocity.x;
            query.packed[0].z = world[2] + object->VFSO_U8 localVelocity.z;
        } else if (source->VFSAW_U3 entries[index].type == 2) {
            const float edgeA = world[2] * world[2] + world[3] * world[3];
            const float edgeB = world[5] * world[5] + world[4] * world[4];
            const float radius = ((float)(((StageScalar)(SHEN_SQRT(edgeA > edgeB ? edgeA : edgeB))) * ((StageScalar)(0.5))));
            const float x = ((float)(((StageScalar)(world[0] + object->VFSO_U8 localVelocity.x)) + ((StageScalar)(world[2] + world[4])) * ((StageScalar)(0.5))));
            const float z = ((float)(((StageScalar)(world[1] + object->VFSO_U8 localVelocity.z)) + ((StageScalar)(world[3] + world[5])) * ((StageScalar)(0.5))));
            query.packed[0].x = radius; query.packed[0].y = x; query.packed[0].z = z;
        }
        if (ExecuteMathFnWrapper(&query, StageObjectCollisionMask())) {
            probe->hitState |= 2U;
            return;
        }
    }
    }
}
}

void vfCheckStageObjectProximityCollision(VFStageObject *object, VFStageHitProbe *probe) {
    const float limit = g_maxDist;
    const VOBJ *source = object->VFSO_U2 object;
    {
    VFStageObject *other = g_vfObjectRoot;
    for (; other; other = other->next) {
        const VOBJ *otherSource = other->VFSO_U2 object;
        if ((otherSource->VFSAW_U1 entityFlags & (other->VFSO_U1 state ? 4U : 2U)) == 0 || other == object)
            continue;
        {
        const float dx = other->position.x - object->position.x;
        const float dy = other->position.y - object->position.y;
        const float dz = other->position.z - object->position.z;
        if (dy * dy + dx * dx + dz * dz > limit)
            continue;
        {
        int32_t otherIndex = 0;
        for (; otherIndex < otherSource->VFSAW_U2 entryCount; ++otherIndex) {
            const float *const ow = other->worldShapes[otherIndex].values;
            {
            int32_t index = 0;
            for (; index < source->VFSAW_U2 entryCount; ++index) {
                const float *const sw = object->worldShapes[index].values;
                const float selfRadius = source->VFSAW_U3 entries[index].values[3];
                bool hit = false;
                if (otherSource->VFSAW_U3 entries[otherIndex].type == 1) {
                    const float otherRadius = otherSource->VFSAW_U3 entries[otherIndex].values[3];
                    if (source->VFSAW_U3 entries[index].type == 1) {
                        const float ex = ow[0] - (object->VFSO_U8 localVelocity.x + sw[0]);
                        const float ey = ow[1] - (object->VFSO_U8 localVelocity.y + sw[1]);
                        const float ez = ow[2] - (object->VFSO_U8 localVelocity.z + sw[2]);
                        const float reach = selfRadius + otherRadius;
                        hit = ey * ey + ex * ex + ez * ez <= reach * reach;
                    } else {
                        QueryShape circle = {SimpleRadial_CircleXZ_CalculateDistanceWithinRange};
                        circle.packed[0].x = otherRadius; circle.packed[0].y = ow[0]; circle.packed[0].z = ow[2];
                        {
                        QueryShape box = {OrientedBox_OrientedRectXZ_IsPointInTriangle};
                        box.packed[0].x = object->VFSO_U8 localVelocity.x + sw[0]; box.packed[0].y = object->VFSO_U8 localVelocity.z + sw[1]; box.packed[0].z = sw[2];
                        box.packed[1].x = sw[3]; box.packed[1].y = sw[4]; box.packed[1].z = sw[5];
                        hit = CheckVectorWithinConditions(circle, box);
                    }
                    }
                } else if (source->VFSAW_U3 entries[index].type == 1) {
                    QueryShape circle = {SimpleRadial_CircleXZ_CalculateDistanceWithinRange};
                    circle.packed[0].x = selfRadius; circle.packed[0].y = object->VFSO_U8 localVelocity.x + sw[0]; circle.packed[0].z = sw[2] + object->VFSO_U8 localVelocity.z;
                    {
                    QueryShape box = {OrientedBox_OrientedRectXZ_IsPointInTriangle};
                    box.packed[0].x = ow[0]; box.packed[0].y = ow[1]; box.packed[0].z = ow[2];
                    box.packed[1].x = ow[3]; box.packed[1].y = ow[4]; box.packed[1].z = ow[5];
                    hit = CheckVectorWithinConditions(circle, box);
                }
                } else {
                    QueryShape record = {OrientedBox_OrientedRectXZ_IsPointInTriangle};
                    record.packed[0].x = ow[0]; record.packed[0].y = ow[1]; record.packed[0].z = ow[2];
                    record.packed[1].x = ow[3]; record.packed[1].y = ow[4]; record.packed[1].z = ow[5];
                    {
                    QueryShape box = {OrientedBox_OrientedRectXZ_IsPointInTriangle};
                    box.packed[0].x = object->VFSO_U8 localVelocity.x + sw[0]; box.packed[0].y = sw[1] + object->VFSO_U8 localVelocity.z; box.packed[0].z = sw[2];
                    box.packed[1].x = sw[3]; box.packed[1].y = sw[4]; box.packed[1].z = sw[5];
                    hit = CheckVectorWithinConditions(record, box);
                }
                }
                if (hit) {
                    probe->hitState |= 8U;
                    probe->other = other;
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

void vfCheckRingParticipantContact(VFStageObject *object, VFStageHitProbe *probe, VFMAData *game);

void SnapStageObjectTowardImpactAndBreak(VFStageObject *object, float x, float z) {
    if ((SHEN_FABS(x) >= kStageObjectEpsilon || SHEN_FABS(z) >= kStageObjectEpsilon) && (object->VFSO_U2 object->VFSAW_U1 entityFlags & 8U) != 0) {
        const int32_t yaw = object->rotation.y;
        const uint16_t relative = ((uint16_t)(0x8000 - yaw + Shenmue_Atan2Fixed(x, z)));
        if (relative > 0x2000U) {
            if (relative <= 0x6000U)
                object->rotation.y = yaw + 0x4000;
            else if (relative <= 0xa000U)
                object->rotation.y = yaw + 0x8000;
            else if (relative <= 0xe000U)
                object->rotation.y = yaw + 0xc000;
            object->rotation.y = ((uint16_t)(object->rotation.y));
        }
    }
    vfStageObjectBreak(&((*object)));
}

void vfResolveStageObjectCollisionResponse(VFStageObject *object, VFMAData *game, VFStageHitProbe *probe) {
    if ((object->VFSO_U2 object->VFSAW_U1 entityFlags & (object->VFSO_U1 state ? 4U : 2U)) == 0)
        return;
    vfCheckStageObjectCollisionHitProbe(&((*object)), &((*probe)));
    if ((probe->hitState & 3U) != 0) {
        if (!object->VFSO_U1 state && (object->flags & 0x100U) != 0 &&
            ((object->flags & 0x20U) != 0 || ((object->flags & 0x10U) != 0 && StageObjectMovingFast(object->VFSO_U8 localVelocity)))) {
            SnapStageObjectTowardImpactAndBreak(&((*object)), -object->VFSO_U8 localVelocity.x, -object->VFSO_U8 localVelocity.z);
        }
        object->VFSO_U3 stateFlags &= ~2U;
        VF_STAGE_ZERO(object->VFSO_U9 angle);
        {
        const float velocityX = object->VFSO_U8 localVelocity.x;
        const float velocityZ = object->VFSO_U8 localVelocity.z;
        object->VFSO_U3 stateFlags &= ~0x60U;
        object->position.x = probe->position.x;
        object->position.z = probe->position.z;
        object->VFSO_U7_U velocityX = 0.0f;
        object->VFSO_U7_U velocityY = 0.0f;
        object->VFSO_U8 localVelocity.x = ((float)(((StageScalar)(velocityX)) * -0.39999998f));
        object->VFSO_U8 localVelocity.z = ((float)(((StageScalar)(velocityZ)) * -0.39999998f));
        return;
    }
    }
    vfCheckStageObjectProximityCollision(&((*object)), &((*probe)));
    if ((probe->hitState & 8U) == 0) {
        vfCheckRingParticipantContact(&((*object)), &((*probe)), &((*game)));
        if ((probe->hitState & 4U) == 0) {
            object->VFSO_U7_U velocityX = 0.0f;
            object->VFSO_U7_U velocityY = 0.0f;
            return;
        }
        {
        VFActor *actor = &(*probe->actor);
        vfclFilterObjectHit(&((*actor)), &((*object)));
        if (!object->VFSO_U1 state && (object->flags & 0x40U) != 0) {
            const uint32_t hitState = actor->hitStateFlags2;
            if ((object->flags & 0x20U) != 0 || ((object->flags & 0x10U) != 0 && StageObjectMovingFast(object->VFSO_U8 localVelocity)) ||
                ((object->flags & 0x200U) != 0 && ((hitState & 0x80000U) != 0 || ((hitState & 0x10U) != 0 && (hitState & 0x4000U) != 0)))) {
                SnapStageObjectTowardImpactAndBreak(&((*object)), -object->VFSO_U8 localVelocity.x, -object->VFSO_U8 localVelocity.z);
            }
        }
        if ((object->VFSO_U2 object->VFSAW_U1 entityFlags & (object->VFSO_U1 state ? 4U : 2U)) != 0) {
            object->VFSO_U4 contactSlotMask |= 1 << actor->slotIndex;
            actor->stateFlags |= 0x20U;
        }
        object->VFSO_U3 stateFlags &= ~2U;
        VF_STAGE_ZERO(object->VFSO_U9 angle);
        {
        const float velocityX = object->VFSO_U8 localVelocity.x;
        const float velocityZ = object->VFSO_U8 localVelocity.z;
        object->VFSO_U3 stateFlags &= ~0x60U;
        object->position.x = probe->position.x;
        object->position.z = probe->position.z;
        object->VFSO_U8 localVelocity.x = ((float)(((StageScalar)(velocityX)) * -((StageScalar)(0.5))));
        object->VFSO_U8 localVelocity.z = ((float)(((StageScalar)(velocityZ)) * -((StageScalar)(0.5))));
        object->VFSO_U7_U velocityX = 0.0f;
        object->VFSO_U7_U velocityY = 0.0f;
        return;
    }
    }
    }
    {
    VFStageObject *other = &(*probe->other);
    if (!object->VFSO_U1 state && (object->flags & 0x80U) != 0 &&
        ((object->flags & 0x20U) != 0 ||
            ((object->flags & 0x10U) != 0 && StageObjectMovingFast(object->VFSO_U8 localVelocity) &&
                (other->position.z - probe->position.z) * object->VFSO_U8 localVelocity.z +
                        (other->position.x - probe->position.x) * object->VFSO_U8 localVelocity.x >
                    0.0f))) {
        SnapStageObjectTowardImpactAndBreak(&((*object)), -object->VFSO_U8 localVelocity.x, -object->VFSO_U8 localVelocity.z);
    }
    object->VFSO_U3 stateFlags &= ~2U;
    VF_STAGE_ZERO(object->VFSO_U9 angle);
    object->VFSO_U3 stateFlags &= ~0x60U;
    object->position.x = probe->position.x;
    object->position.z = probe->position.z;
    if (!other->VFSO_U1 state && (other->flags & 0x80U) != 0 &&
        ((other->flags & 0x20U) != 0 || ((other->flags & 0x10U) != 0 && StageObjectMovingFast(object->VFSO_U8 localVelocity)))) {
        SnapStageObjectTowardImpactAndBreak(&((*other)), object->VFSO_U8 localVelocity.x, object->VFSO_U8 localVelocity.z);
        other->VFSO_U3 stateFlags &= ~2U;
        other->VFSO_U7_U velocityX = 0.0f;
        other->VFSO_U7_U velocityY = 0.0f;
        VF_STAGE_ZERO(other->VFSO_U9 angle);
        other->VFSO_U3 stateFlags &= 0xffffff9fU;
        {
        const float velocityZ = object->VFSO_U8 localVelocity.z;
        const float velocityX = object->VFSO_U8 localVelocity.x;
        object->VFSO_U7_U velocityX = 0.0f;
        object->VFSO_U7_U velocityY = 0.0f;
        object->VFSO_U8 localVelocity.x = ((float)(((StageScalar)(velocityX)) * ((StageScalar)(0.5))));
        object->VFSO_U8 localVelocity.z = ((float)(((StageScalar)(velocityZ)) * ((StageScalar)(0.5))));
        return;
    }
    }
    other->VFSO_U3 stateFlags &= ~2U;
    VF_STAGE_ZERO(other->VFSO_U9 angle);
    other->VFSO_U3 stateFlags &= 0xffffff9fU;
    if ((other->flags & 1U) != 0 && (other->VFSO_U3 stateFlags & 1U) == 0) {
        other->VFSO_U8 localVelocity.x = object->VFSO_U8 localVelocity.x + other->VFSO_U8 localVelocity.x;
        other->VFSO_U8 localVelocity.z = object->VFSO_U8 localVelocity.z + other->VFSO_U8 localVelocity.z;
        other->VFSO_U7_U velocityX = object->VFSO_U7_U velocityX + other->VFSO_U7_U velocityX;
        other->VFSO_U7_U velocityY = object->VFSO_U7_U velocityY + other->VFSO_U7_U velocityY;
        if ((other->VFSO_U2 object->VFSAW_U1 entityFlags & 0x40U) != 0) {
            vfApplyLocalAxisRotationToVector(other, &(other->VFSO_U8 localVelocity));
            {
            Vector3 slide;
            slide.x = other->VFSO_U7_U velocityX;
            slide.y = 0.0f;
            slide.z = other->VFSO_U7_U velocityY;
            vfApplyLocalAxisRotationToVector(other, &(slide));
            other->VFSO_U7_U velocityX = slide.x;
            other->VFSO_U7_U velocityY = slide.z;
        }
        }
    }
    object->VFSO_U7_U velocityY = 0.0f;
    object->VFSO_U8 localVelocity.x = 0.0f;
    object->VFSO_U8 localVelocity.z = 0.0f;
    object->VFSO_U7_U velocityX = 0.0f;
}
}

void vfUpdateRotationAnglesFromStageObject(VFStageObject *object, VFMAData *game) {
    Character *const character = object->VFSO_U12 character;
    if (character) {
        {
        size_t slot = 0;
        for (; slot < kBattleSlots; ++slot) {
            if (game->characters[slot] != character)
                continue;
            {
            const VFActor *const actor = game->actors[slot];
            if (actor && ((((actor->hitStateFlags2 & 0x4000U) != 0 && (object->flags & 0x400000U) == 0)) || (actor->moveFlags & 0x20U) != 0)) {
                ResetStageObjectMotion(&(*g_vfStageObjs[object->VFSO_U objectIndex]));
                return;
            }
            break;
        }
        }
        }
    }
    {
    const VOBJ *source = object->VFSO_U2 object;
    if ((object->flags & 0x800000U) == 0) {
        object->position = source->position;
        object->rotation = source->rotation;
        Matrix4x4_TransformMatrixAndCalculateEulerAngles(
            GetTransformForFACE_ForSpecificChara(character, ((int32_t)(source->boneId))), &(object->position), &(object->rotation));
        return;
    }
    StageLoadIdentity();
    {
    Vector3 bone;
    VF_STAGE_ZERO(bone);
    MOTM_GetWorldNodePosition(object->u12.character, source->boneId, &bone);
    MATRIX_CALL(preTranslate)(bone.x, bone.y, bone.z);
    MATRIX_CALL(RotateAroundY_Wrapper)(((uint16_t)(charaGetWorldYaw(object->VFSO_U12 character))));
    MATRIX_CALL(preTranslate)(source->position.x, source->position.y, source->position.z);
    MATRIX_CALL(SetViewMatrixFromEuler)(source->rotation.x, source->rotation.y, source->rotation.z);
    if ((source->VFSAW_U1 entityFlags & 0x40U) == 0) {
        object->position.x = StageCurrentMatrix().rows[3].x;
        object->position.y = StageCurrentMatrix().rows[3].y;
        object->position.z = StageCurrentMatrix().rows[3].z;
        object->rotation = CHAR_EulerAnglesFromMatrix(StageCurrentMatrix());
        return;
    }
    if ((object->VFSO_U3 stateFlags & 0x200U) != 0) {
        const float cosine = sin_fixed16(-16384);
        MATRIX_CALL(RotateAroundY)(sin_fixed16(((int16_t)(0x8000))), cosine);
    }
    MATRIX_CALL(RotateAroundX_Wrapper)(((uint16_t)(object->VFSO_U6 field38)));
    {
    Matrix4x4 mCopy; const Matrix4x4 *m = StageCopyCurrentMatrix(&mCopy);
    object->position.x = m->rows[3].x;
    object->position.y = m->rows[3].y;
    object->position.z = m->rows[3].z;
    object->rotation.z = 0;
    {
    const float horizontal = m->rows[1].x * m->rows[1].x + m->rows[1].z * m->rows[1].z;
    const float sine = m->rows[1].z * m->rows[0].x - m->rows[1].x * m->rows[0].z >= 0.0f ? SHEN_SQRT(horizontal) : -SHEN_SQRT(horizontal);
    object->rotation.x = Shenmue_Atan2Fixed(sine, m->rows[1].y);
    object->rotation.y = -((int32_t)(Shenmue_Atan2Fixed(m->rows[0].z, m->rows[0].x)));
}
}
}
}
}

float Vector3_Magnitude(const Vector3 *value);

void vfCreateRotationMatrix(VFStageObject *object, const Vector3 *direction) {
    Matrix4x4 matrix;
    Vector3 up;
    Vector3 yAxis;
    Vector3i angle;
    int32_t pitch;
    pitch = ((int32_t)(((float)(((int32_t)(object->VFSO_U2 object->rotationAmount)))) * Vector3_Magnitude(direction))) & 0xffff;
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(ArcTan2Fixed(direction->x, direction->z) & 0xffff);
    Matrix4x4_RotateAroundX_Wrapper(pitch);
    yAxis.x = 0.0f;
    yAxis.y = 1.0f;
    yAxis.z = 0.0f;
    Matrix4x4_Transform(&yAxis, &up);
    UnitCurrentMatrix();
    CreateAndApplyRotationMatrix(&yAxis, &up);
    GetMatrix(&matrix);
    Matrix4x4_ExtractEulerAngles(&matrix, &angle);
    Matrix4x4_SetViewMatrixFromEuler(object->rotation.x, object->rotation.y, object->rotation.z);
    GetMatrix(&matrix);
    Matrix4x4_ExtractEulerAngles(&matrix, &object->rotation);
    object->VFSO_U9 angle = angle;
    object->VFSO_U3 stateFlags |= 0x20U;
}

void vfRecalcLocalEulerFromWorld(VFStageObject *object) {
    Matrix4x4 matrix;
    UnitCurrentMatrix();
    if (object->VFSO_U3 stateFlags & 0x20U) {
        Matrix4x4_SetViewMatrixFromEuler(object->VFSO_U9 angle.x, object->VFSO_U9 angle.y, object->VFSO_U9 angle.z);
        Matrix4x4_SetViewMatrixFromEuler(object->rotation.x, object->rotation.y, object->rotation.z);
    } else {
        Matrix4x4_SetViewMatrixFromEuler(object->rotation.x, object->rotation.y, object->rotation.z);
        Matrix4x4_SetViewMatrixFromEuler(object->VFSO_U9 angle.x, object->VFSO_U9 angle.y, object->VFSO_U9 angle.z);
    }
    GetMatrix(&matrix);
    Matrix4x4_ExtractEulerAngles(&matrix, &object->rotation);
}

bool vfclIsActorNearStageObject(VFActor *actor, VFStageObject *object) {
    Vector3 delta;
    const Vector3 *point = &(StageObjectCollision(actor)->previousContact[actor->slotIndex]);
    delta.x = point->x - object->position.x;
    delta.y = point->y - object->position.y;
    delta.z = point->z - object->position.z;
    if (delta.y * delta.y + delta.x * delta.x + delta.z * delta.z > g_maxDist)
        return false;
    return true;
}

bool vfclSpheresOverlap(const Vector3 *first, const Vector3 *second, float firstRadius, float secondRadius) {
    Vector3 delta;
    const float reach = firstRadius + secondRadius;
    delta.x = first->x - second->x;
    delta.y = first->y - second->y;
    delta.z = first->z - second->z;
    if (delta.y * delta.y + delta.x * delta.x + delta.z * delta.z > reach * reach)
        return false;
    return true;
}

bool vfclCircleTouchesParallelogram(const Vector3 *point, const Vector3 *first, const Vector3 *second, const Vector3 *third, float radius) {
    CollisionParallelogram box;
    StageCircleQuery circle;
    StageCircleQuery *query = &circle;
    CollisionCircle *shape = &query->circle;
    query->mode = CQ_Circle;
    shape->center.x = point->x;
    shape->center.y = point->z;
    shape->radius = radius;
    box.origin.x = first->x;
    box.origin.y = first->z;
    box.edgeA.x = second->x;
    box.edgeA.y = second->z;
    box.edgeB.x = third->x;
    box.edgeB.y = third->z;
    return COLS_TestShapeIntersection(query, &box) != 0;
}

void vfclUpdateSeparationFromContacts(VFActor *actor, VFStageObject *object, const VFStageObjectShape *shape) {
    int32_t probe;
    const Vector3 *previous = &((VFCLTaskData *)actor->game->collisionData)->previousContact[actor->slotIndex];
    float best = SHEN_SQRT(object->VFSO_U7_U velocityX * object->VFSO_U7_U velocityX + object->VFSO_U7_U velocityY * object->VFSO_U7_U velocityY);
    const Vector3 *point;
    float dx;
    float dy;
    float dz;
    float distance;
    float penetration;
    float pushX;
    float pushZ;
    for (probe = 0; probe < 10; ++probe) {
        point = &actor->contactProbePositions[probe];
        dx = shape->values[0] - point->x;
        dy = shape->values[1] - point->y;
        dz = shape->values[2] - point->z;
        distance = SHEN_SQRT(dy * dy + dx * dx + dz * dz);
        penetration = ((const VFContactVolumeRecord *)actor->contactVolumeRecords)[probe].radius + shape->values[3] - distance + 0.01f;
        if (!(penetration > 0.0f))
            continue;
        if ((0.0f > distance ? -distance : distance) < 1.1920929e-07f) {
            dx = object->position.x - previous->x;
            dz = object->position.z - previous->z;
            distance = SHEN_SQRT(dz * dz + dx * dx);
            if ((0.0f > distance ? -distance : distance) < 1.1920929e-07f) {
                pushX = object->VFSO_U7_U velocityX > 0.0f ? penetration : -penetration;
                pushZ = 0.0f;
            } else {
                pushX = penetration * dx / distance;
                pushZ = penetration * dz / distance;
            }
        } else {
            pushX = penetration * dx / distance;
            pushZ = penetration * dz / distance;
        }
        if (0.0f > pushZ * object->VFSO_U7_U velocityY + pushX * object->VFSO_U7_U velocityX) {
            if ((object->position.z - previous->z) * pushZ + (object->position.x - previous->x) * pushX > 0.0f) {
                object->VFSO_U7_U velocityX = pushX;
                object->VFSO_U7_U velocityY = pushZ;
                best = penetration;
            }
        } else if (penetration > best) {
            object->VFSO_U7_U velocityX = pushX;
            object->VFSO_U7_U velocityY = pushZ;
            best = penetration;
        }
    }
}

void vfclProcessStageObjectContacts(VFActor *actor, VFStageObject *object) {
    const VOBJ *source = object->VFSO_U2 object;
    {
    int32_t index = 0;
    for (; index < source->VFSAW_U2 entryCount; ++index) {
        if (source->VFSAW_U3 entries[index].type == 1) {
            object->worldShapes[index].values[3] = source->VFSAW_U3 entries[index].values[3];
            vfclUpdateSeparationFromContacts(&((*actor)), &((*object)), &object->worldShapes[index]);
        } else if (source->VFSAW_U3 entries[index].type == 2) {
            vfclAdjustMovementByTriangleContact(&((*actor)), &((*object)), object->worldShapes[index]);
        }
    }
    }
}

bool vfclCheckContactWithStageObject(VFStageObject *object, VFActor *actor, bool useObjectVelocity) {
    const VOBJ *source;
    const Vector3 *point;
    Vector3 velocity;
    int32_t index;
    const VFContactVolumeRecord *root;
    if (!vfclIsActorNearStageObject(actor, object))
        return false;
    source = object->VFSO_U2 object;
    if (useObjectVelocity) {
        velocity = object->VFSO_U8 localVelocity;
    } else {
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
    }
    point = &(StageObjectCollision(actor)->previousContact[actor->slotIndex]);
    root = &kVFRootContactVolume;
    for (index = 0; index < source->VFSAW_U2 entryCount; ++index) {
        switch (source->VFSAW_U3 entries[index].type) {
        case 1: {
            Vector3 center;
            int32_t probe;
            center.x = object->worldShapes[index].values[0] + velocity.x;
            center.y = object->worldShapes[index].values[1] + velocity.y;
            center.z = object->worldShapes[index].values[2] + velocity.z;
            if (vfclSpheresOverlap(point, &center, root->radius, source->VFSAW_U3 entries[index].values[3]))
                object->VFSO_U5 environmentFlags |= 1 << actor->slotIndex;
            for (probe = 0; probe < 10; ++probe) {
                if (vfclSpheresOverlap(&actor->contactProbePositions[probe], &center, ((const VFContactVolumeRecord *)(actor->contactVolumeRecords))[probe].radius,
                        source->VFSAW_U3 entries[index].values[3]))
                    return true;
            }
            break;
        }
        case 2: {
            Vector3 first;
            Vector3 second;
            Vector3 third;
            first.x = object->worldShapes[index].values[0] + velocity.x;
            first.y = 0.0f;
            first.z = object->worldShapes[index].values[1] + velocity.z;
            second.x = object->worldShapes[index].values[2];
            second.y = 0.0f;
            second.z = object->worldShapes[index].values[3];
            third.x = object->worldShapes[index].values[4];
            third.y = 0.0f;
            third.z = object->worldShapes[index].values[5];
            if (vfclCircleTouchesParallelogram(point, &first, &second, &third, root->radius)) {
                object->VFSO_U5 environmentFlags |= 1 << actor->slotIndex;
                return true;
            }
            break;
        }
        }
    }
    return false;
}

void vfCheckRingParticipantContact(VFStageObject *object, VFStageHitProbe *probe, VFMAData *game) {
    {
    int32_t slot = 0;
    for (; slot < kBattleSlots; ++slot) {
        if (!game->characters[slot])
            continue;
        {
        VFActor *const actor = game->actors[slot];
        if (((object->VFSO_U3 stateFlags & 1U) == 0 || object->VFSO_U12 character != actor->character) &&
            vfclCheckContactWithStageObject(&((*object)), actor, true)) {
            probe->hitState |= 4U;
            probe->actor = actor;
            return;
        }
    }
    }
    }
}

VFActor *vfFindActorForCharacter(Character *character, VFMAData *game) {
    int32_t slot;
    if (character) {
        for (slot = 0; slot < kBattleSlots; ++slot) {
            if (game->characters[slot] == character)
                return game->actors[slot];
        }
    }
    return nullptr;
}

void vfResetStageObjectAcceleration(VFStageObject *object) {
    Vector3i *const angle = &object->u9.angle;
    angle->x = 0;
    object->u9.angle.y = 0;
    object->u9.angle.z = 0;
    object->u3.controlFlags &= ~0x60U;
}

void vfStageObjectBreak(VFStageObject *object) {
    if (vfStageObjectBuildKeyframeCursors(object))
        return;
    object->VFSO_U3 stateFlags &= ~0x62U;
    object->VFSO_U1 state = 1;
    object->frameIndex = object->VFSO_U2 object->startFrame;
    if (object->VFSO_U2 object->reactionSoundCommand)
        Execute3DSoundCommand(object->VFSO_U2 object->reactionSoundCommand, 4, &object->position, 2.0f, 20.0f, 0);
    if (object->VFSO_U3 stateFlags & 1U) {
        VFStageObject *current = object;
#if MATCHING
        (void)&current;
#endif
        vfSetStageObjectHit(current->VFSO_U objectIndex, NULL);
    }
    CHAR_SetMotionFlags(object->VFSO_U11 linkedObject, 3, 1);
    CHAR_SetMotionFlags(object->otherCharacter2, 3, 0);
    object->VFSO_U10 otherCharacter = object->VFSO_U11 linkedObject;
    CHAR_SetWorldPosition(object->VFSO_U10 otherCharacter, &object->position);
    CHAR_SetWorldRotation(object->VFSO_U10 otherCharacter, &object->rotation);
    EFFE_SpawnVFFightGroundEffect(5, nullptr, object->VFSO_U10 otherCharacter);
    vfResetStageObjectAcceleration(object);
    object->VFSO_U4 contactSlotMask = 0;
    object->VFSO_U5 environmentFlags = 0;
    object->VFSO_U8 localVelocity.x = 0.0f;
    object->VFSO_U8 localVelocity.z = 0.0f;
}

void vfclFilterObjectHit(VFActor *actor, VFStageObject *object) {
    uint32_t hitState;
    const VOBJ *source;
    VFActor *thrower;
    if (g_vfHitObjectHandled & (1 << actor->slotIndex))
        return;
    hitState = actor->hitStateFlags2;
    if (hitState & 0x10064000U)
        return;
    if (actor->moveFlags & 0x40000U)
        return;
    if ((hitState & 0x80000U) && (actor->FMWP_U hitSourceActor->hitStateFlags2 & 0x40000U))
        return;
    if (object->VFSO_U12 character == actor->character)
        return;
    source = object->VFSO_U2 object;
    if ((object->VFSO_U3 stateFlags & 1U) && (object->flags & 0x4000U)) {
        if (actor->motionFlags & 0x2000000U)
            return;
        thrower = vfFindActorForCharacter(object->VFSO_U12 character, actor->game);
        if (!thrower)
            return;
        if (!(thrower->hitStateFlags2 & 0x100U))
            return;
        if (thrower->hitStateFlags2 & 2U)
            return;
        if (source->boneId == 18) {
            if (!(kVFMoveCategoryMasks[thrower->moveId] & 0x10U))
                return;
        } else if (source->boneId != 12 || !(kVFMoveCategoryMasks[thrower->moveId] & 0x80U)) {
            return;
        }
    } else if (!(object->flags & 0x2000U)) {
        if (!(object->flags & 0x1000U))
            return;
        if (!((object->VFSO_U8 localVelocity.x < 0.0f ? -object->VFSO_U8 localVelocity.x : object->VFSO_U8 localVelocity.x) > 0.02f ||
                (object->VFSO_U8 localVelocity.y < 0.0f ? -object->VFSO_U8 localVelocity.y : object->VFSO_U8 localVelocity.y) > 0.02f ||
                (object->VFSO_U8 localVelocity.z < 0.0f ? -object->VFSO_U8 localVelocity.z : object->VFSO_U8 localVelocity.z) > 0.02f))
            return;
        if (!((actor->FMWP_U2 contactCurrentPosition.x - object->position.x) * object->VFSO_U8 localVelocity.x +
                    (actor->FMWP_U2 contactCurrentPosition.z - object->position.z) * object->VFSO_U8 localVelocity.z >
                0.0f))
            return;
    }
    vfProcessHitOutcome(object, actor, source->hitReactionGuardType, source->hitParameter, source->hitGuardStrength);
    if (source->hitReactionSoundCommand)
        Execute3DSoundCommand(source->hitReactionSoundCommand, 4, &object->position, 2.0f, 20.0f, 0);
}

void vfclResolveProbeContacts(VFStageObject *object, VFMAData *game, VFStageHitProbe *probe) {
    if ((object->VFSO_U3 stateFlags & 1U) != 0) {
        vfUpdateRotationAnglesFromStageObject(&((*object)), &((*game)));
        probe->hitState |= 0x10U;
    } else {
        vfCalculateAndTransformPoint(&((*object)), &((*probe)));
    }
    if ((object->VFSO_U3 stateFlags & 1U) == 0 && (probe->hitState & 0x10U) != 0)
        vfResolveStageObjectCollisionResponse(&((*object)), &((*game)), &((*probe)));
    {
    const float ground = StageObjectGroundHeight(&(object->position));
    const VOBJ *source = object->VFSO_U2 object;
    if (ground + source->groundOffset < object->position.y) {
        object->VFSO_U3 stateFlags &= ~0x18U;
    } else if ((object->VFSO_U3 stateFlags & 8U) != 0) {
        object->VFSO_U3 stateFlags &= ~0x10U;
    } else {
        if (-0.039199993f > ((StageScalar)(object->VFSO_U8 localVelocity.y)) && source->landingSoundCommand)
            Execute3DSoundCommand(((uint32_t)(source->landingSoundCommand)), 4, &object->position, 2.0f, 20.0f, 0);
        object->VFSO_U3 stateFlags = (object->VFSO_U3 stateFlags & ~2U) | 0x18U;
    }
}
}

void vfAdjustStageObjectRotationFromVector(VFStageObject *object, const Vector3 *direction) {
    Matrix4x4 matrix;
    Vector3 local;
    int32_t pitch;
    Vector3i *rotation;
    Vector3i *angle;
    pitch = ((int32_t)(((float)(((int32_t)(object->VFSO_U2 object->rotationAmount)))) * Vector3_Magnitude(direction))) & 0xffff;
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(-object->rotation.y);
    Matrix4x4_Transform(direction, &local);
    if (local.z < 0.0f)
        pitch = -pitch;
    UnitCurrentMatrix();
    rotation = &object->rotation;
    Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
    Matrix4x4_RotateAroundX_Wrapper(pitch);
    angle = &object->VFSO_U9 angle;
    angle->x = pitch;
    object->VFSO_U9 angle.y = 0;
    object->VFSO_U9 angle.z = 0;
    object->VFSO_U3 stateFlags |= 0x40U;
    GetMatrix(&matrix);
    vfStageEulerFromMatrix(&matrix, &object->rotation);
}

void vfclCheckAllIntersectionsWithStageObjects(VFMAData *game) {
    VFActor *actor;
    VFStageObject *object;
    int32_t slot;
    float keep;
    float transfer;
    float slideX;
    float slideZ;
    Vector3 slide;
    for (slot = 0; slot < kBattleSlots; ++slot) {
        if (!game->characters[slot])
            continue;
        actor = game->actors[slot];
        for (object = g_vfObjectRoot; object; object = object->next) {
            if (!((!object->VFSO_U1 state && (object->VFSO_U2 object->VFSAW_U1 entityFlags & 2U)) ||
                    (object->VFSO_U1 state && (object->VFSO_U2 object->VFSAW_U1 entityFlags & 4U))))
                continue;
            if ((object->VFSO_U3 stateFlags & 1U) && (object->VFSO_U12 character == actor->character || (actor->hitStateFlags2 & 0xc4000U)))
                continue;
            if (!vfclCheckContactWithStageObject(object, actor, false))
                continue;
            vfclFilterObjectHit(actor, object);
            if (!object->VFSO_U1 state && (object->flags & 0x40U)) {
                if (object->flags & 0x20U) {
                    vfStageObjectBreak(object);
                    if (!((!object->VFSO_U1 state && (object->VFSO_U2 object->VFSAW_U1 entityFlags & 2U)) ||
                            (object->VFSO_U1 state && (object->VFSO_U2 object->VFSAW_U1 entityFlags & 4U))))
                        continue;
                } else if ((object->flags & 0x10U) &&
                    ((object->VFSO_U8 localVelocity.x < 0.0f ? -object->VFSO_U8 localVelocity.x : object->VFSO_U8 localVelocity.x) > 0.02f || (object->VFSO_U8 localVelocity.y < 0.0f ? -object->VFSO_U8 localVelocity.y : object->VFSO_U8 localVelocity.y) > 0.02f ||
                        (object->VFSO_U8 localVelocity.z < 0.0f ? -object->VFSO_U8 localVelocity.z : object->VFSO_U8 localVelocity.z) > 0.02f) &&
                    (actor->FMWP_U2 contactCurrentPosition.x - object->position.x) * object->VFSO_U8 localVelocity.x +
                            (actor->FMWP_U2 contactCurrentPosition.z - object->position.z) * object->VFSO_U8 localVelocity.z >
                        0.0f) {
                    vfStageObjectBreak(object);
                    if (!((!object->VFSO_U1 state && (object->VFSO_U2 object->VFSAW_U1 entityFlags & 2U)) ||
                            (object->VFSO_U1 state && (object->VFSO_U2 object->VFSAW_U1 entityFlags & 4U))))
                        continue;
                } else if ((object->flags & 0x200U) && ((actor->hitStateFlags2 & 0x80000U) || ((actor->hitStateFlags2 & 0x10U) && (actor->hitStateFlags2 & 0x4000U)))) {
                    vfStageObjectBreak(object);
                    if (!((!object->VFSO_U1 state && (object->VFSO_U2 object->VFSAW_U1 entityFlags & 2U)) ||
                            (object->VFSO_U1 state && (object->VFSO_U2 object->VFSAW_U1 entityFlags & 4U))))
                        continue;
                }
            }
            object->VFSO_U4 contactSlotMask |= 1 << actor->slotIndex;
            actor->stateFlags |= 0x20U;
            vfclProcessStageObjectContacts(actor, object);
            if ((object->flags & 1U) && !(object->VFSO_U3 stateFlags & 1U)) {
                keep = 1.0f - object->VFSO_U2 object->timeScale * 0.045f;
                if (0.0f > keep)
                    keep = 0.0f;
                transfer = 1.0f - keep;
                slideX = -(object->VFSO_U7_U velocityX * transfer);
                slideZ = -(object->VFSO_U7_U velocityY * transfer);
                if (object->VFSO_U2 object->VFSAW_U1 entityFlags & 0x40U) {
                    slide.x = object->VFSO_U7_U velocityX;
                    slide.y = 0.0f;
                    slide.z = object->VFSO_U7_U velocityY;
                    vfApplyLocalAxisRotationToVector(object, &slide);
                    object->VFSO_U7_U velocityX = slide.x * keep;
                    object->VFSO_U7_U velocityY = slide.z * keep;
                } else {
                    object->VFSO_U7_U velocityX = object->VFSO_U7_U velocityX * keep;
                    object->VFSO_U7_U velocityY = object->VFSO_U7_U velocityY * keep;
                }
            } else {
                slideX = -object->VFSO_U7_U velocityX;
                slideZ = -object->VFSO_U7_U velocityY;
                object->VFSO_U7_U velocityX = 0.0f;
                object->VFSO_U7_U velocityY = 0.0f;
            }
            if (vfclCheckRayIntersection(actor, slideX, slideZ)) {
                vfclMoveEntityWithContactHistory(actor,
                    ((VFCLTaskData *)game->collisionData)->currentContact[slot].x - ((VFCLTaskData *)game->collisionData)->previousContact[slot].x,
                    ((VFCLTaskData *)game->collisionData)->currentContact[slot].z - ((VFCLTaskData *)game->collisionData)->previousContact[slot].z);
                break;
            }
            vfclMoveEntityWithContactHistory(actor, slideX, slideZ);
        }
    }
}

void vfclUpdateStageObjectHitboxesPhysics(VFMAData *game) {
    VFStageObject *object;
    const VOBJ *source;
    Vector3 delta;
    VFStageHitProbe probe;
    object = g_vfObjectRoot;
    while (object) {
        if (object->flags & 0x700003U) {
            probe.hitState = 0;
            probe.position = object->position;
            source = object->VFSO_U2 object;
            vfclResolveProbeContacts(object, game, &probe);
            if (probe.hitState & 0x10U) {
                delta.x = object->position.x - probe.position.x;
                delta.y = object->position.y - probe.position.y;
                delta.z = object->position.z - probe.position.z;
                if (SHEN_FABS(delta.x) < 1.1920929e-07f && SHEN_FABS(delta.z) < 1.1920929e-07f) {
                    if (SHEN_FABS(delta.y) < 1.1920929e-07f)
                        vfResetStageObjectAcceleration(object);
                } else if (object->VFSO_U3 stateFlags & 8U) {
                    if (source->VFSAW_U1 entityFlags & 0x20U)
                        vfCreateRotationMatrix(object, &delta);
                    else if (source->VFSAW_U1 entityFlags & 0x40U)
                        vfAdjustStageObjectRotationFromVector(object, &delta);
                }
                if ((object->VFSO_U3 stateFlags & 0x60U) && (!(source->VFSAW_U1 entityFlags & 0x60U) || !(object->VFSO_U3 stateFlags & 8U)))
                    vfRecalcLocalEulerFromWorld(object);
                CHAR_SetWorldPosition(object->VFSO_U10 otherCharacter, &object->position);
                CHAR_SetWorldRotation(object->VFSO_U10 otherCharacter, &object->rotation);
                vfAdvanceStageObject(object);
            }
        }
        object = object->next;
    }
}

void vfclTriggerStageObjectHitReaction(VFMAData *game) {
    uint8_t slot;
    for (slot = 0; slot < kBattleSlots; ++slot) {
        VFActor *player;
        VFStageObject *object;
        if (!game->characters[slot])
            continue;
        player = game->actors[slot];
        if (player->slotIndex != game->playerSlot)
            continue;
        if ((1 << player->slotIndex) & g_vfHitObjectHandled)
            continue;
        {
        const uint16_t hit = player->hitParameter;
        if (!(player->hitStateFlags2 & 0x100U))
            return;
        if ((uint8_t)hit != 1 && (uint8_t)hit != 4 && (uint8_t)hit != 15 && (uint8_t)hit != 3)
            return;
        }
        for (object = g_vfObjectRoot; object; object = object->next) {
            if (object->VFSO_U3 stateFlags & 1U)
                continue;
            if (!(object->flags & 2U))
                continue;
            if (!((1 << player->slotIndex) & object->VFSO_U4 contactSlotMask))
                continue;
            if (((int16_t)(ArcTan2Fixed(player->FMWP_U2 contactCurrentPosition.x - object->position.x, player->FMWP_U2 contactCurrentPosition.z - object->position.z) -
                    player->temporaryFacingAngle + 0x4000)) & 0x8000)
                continue;
            Execute3DSoundCommand(object->VFSO_U2 object->soundCommand, 4, &object->position, 2.0f, 20.0f, 0);
            vfSetStageObjectVelocity(object->VFSO_U objectIndex,
                -CalculateFixedSine(player->temporaryFacingAngle) * ((float)(((StageScalar)(0.5)) - ((StageScalar)(object->VFSO_U2 object->timeScale)) * 0.0166f)),
                0.0f,
                -CalculateFixedCosine(player->temporaryFacingAngle) * ((float)(((StageScalar)(0.5)) - ((StageScalar)(object->VFSO_U2 object->timeScale)) * 0.0166f)));
            if (object->VFSO_U2 object->VFSAW_U1 entityFlags & 0x40U)
                vfApplyLocalAxisRotationToVector(object, &(object->VFSO_U8 localVelocity));
            object->VFSO_U12 character = player->character;
        }
        return;
    }
}

static float vfStageEvalKeyframeChannel(VFStageObjectKeyframeChannel *track, int32_t frame) {
    const VFStageKeyframe *previous;
    const VFStageKeyframe *next;
    int32_t previousFrame;
    const VFStageKeyframe *const keys = ((const VFStageKeyframe *)(track->keys));
    int16_t key = track->cursor;
#if MATCHING
    (void)&next;
    (void)&previousFrame;
#endif
    while (key < track->count) {
        if (frame < keys[key].frame)
            break;
        ++key;
    }
    track->cursor = key;
    if (key == track->count)
        return keys[track->count - 1].value;
    previous = &keys[key - 1];
    previousFrame = previous->frame;
    next = &keys[key];
    return previous->value + ((float)(frame - previousFrame)) * (next->value - previous->value) / ((float)(next->frame - previousFrame));
}

void vfStageObjectEvalHitboxKeyframes() {
    VFStageObject *object;
    const VOBJ *source;
    int32_t frame;
    VFStageObjectKeyframeCursor *cursor;
    int32_t index;
    object = g_vfObjectRoot;
    while (object) {
        if (object->VFSO_U1 state == 1) {
            source = object->VFSO_U2 object;
            frame = object->frameIndex;
            cursor = object->keyframeCursors;
            for (index = 0; index < source->animatedNodeCount; ++index, ++cursor) {
                Vector3 *const position = &cursor->node->position;
                Vector3i *const rotation = &cursor->node->rotation;
                position->x = vfStageEvalKeyframeChannel(&cursor->channels[0], frame) * 10.0f;
                position->y = vfStageEvalKeyframeChannel(&cursor->channels[1], frame) * 10.0f;
                position->z = vfStageEvalKeyframeChannel(&cursor->channels[2], frame) * 10.0f;
                rotation->x = ((int32_t)(vfStageEvalKeyframeChannel(&cursor->channels[3], frame) * 182.04444f));
                rotation->y = ((int32_t)(vfStageEvalKeyframeChannel(&cursor->channels[4], frame) * 182.04444f));
                rotation->z = ((int32_t)(vfStageEvalKeyframeChannel(&cursor->channels[5], frame) * 182.04444f));
            }
            object->frameIndex += ((int32_t)(source->frameRate));
            if (((uint32_t)(object->frameIndex)) >= source->maximumFrame) {
                object->frameIndex = ((int32_t)(source->maximumFrame));
                object->VFSO_U1 state = 2;
                HLib_FreeTaskDataDefault(((TaskData *)(object->keyframeCursors)));
                object->keyframeCursors = nullptr;
            }
        }
        object = object->next;
    }
}

void vfUpdateStageObjects(VFMAData *game) {
    Matrix4x4_Push(nullptr);
    {
    VFStageObject *object = g_vfObjectRoot;
    for (; object; object = object->next) {
        object->VFSO_U4 contactSlotMask = 0;
        object->VFSO_U5 environmentFlags = 0;
    }
    }
    g_vfHitObjectHandled = 0;
    vfclCheckAllIntersectionsWithStageObjects(game);
    vfclUpdateStageObjectHitboxesPhysics(game);
    vfclTriggerStageObjectHitReaction(game);
    vfStageObjectEvalHitboxKeyframes();
    MATRIX_CALL(Pop)(1);
}

void vfInitializeStageObjects() {
    memset(g_vfStageAnimationSlots, 0, sizeof(g_vfStageAnimationSlots));
    memset(g_vfStageObjectsByIndex, 0, sizeof(g_vfStageObjectsByIndex));
    g_vfStageObjects = nullptr;
    g_vfStageObjectMaximumDistanceSquared = 16.0f;
}

void vfPlayActorSound(uint32_t command, VFActor *actor) {
    if ((actor->game->flags & (PlayerAggro | FreeBattleIntroActive)) == 0 && actor->character)
        SNDWrapper(command, 5U, actor->character);
}

#if SHENMUE_IS_S1
void VF_NoOp_0() {
}
#endif

#endif
