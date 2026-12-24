#include "shenmue_dc.h"
#include "s1/party_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "s1/task/ctrl_dc.h"
#include <mathf.h>

void PTMV_TracePath(PartyWork *work, CollisionQuery *query, const Vector3 *start, const Vector3 *end, float radius) {
    uint32_t hit;
    Character *character;
    const CollisionQuery *shape;
    query->mode = CQ_Unknown10;
    query->shape.extended10.CCSQ_U type = CQ_Unknown10;
    query->shape.extended10.CCSQ_U1 result.fraction = 1e+37f;
    query->shape.extended10.CCSQ_U1 result.flags.result = 0;
    query->shape.extended10.CCSQ_U1 result.flags.hitRecordRequested = 0;
    query->shape.extended10.direction.x = end->x - start->x;
    query->shape.extended10.direction.y = end->z - start->z;
    query->shape.extended10.position.x = start->x;
    query->shape.extended10.position.y = start->z;
    query->shape.extended10.width = radius;
    query->shape.extended10.CCSQ_U1 result.flags.alternate = 0;
    COLS_QuerySweptMap(query, MAPCTRL_GetCollisionMask());
    hit = query->shape.extended10.CCSQ_U1 result.flags.result;

    shape = COLS_BeginCharacterCollisionShape(&character);
    while (shape) {
        if (character != work->owner && character != work->source) {
            query->shape.extended10.CCSQ_U1 result.flags.result = 0;
            COLS_DispatchSweptQuery(shape, &query->shape.extended10);
            if (query->shape.extended10.CCSQ_U1 result.flags.result == 1)
                hit = 1;
            else if (query->shape.extended10.CCSQ_U1 result.flags.result == 2) {
                hit = 2;
                break;
            }
        }
        shape = COLS_NextCharacterCollisionShape(&character);
    }
    query->shape.extended10.CCSQ_U1 result.flags.result = hit;
}

static void PTMV_ResetSourceSteps(PartyWork *work) {
    int32_t index;
    for (index = 0; index < 5; ++index)
        work->sourceSteps[index] = 0.0f;
    work->sourceStepSum = 0.0f;
    work->sourceStepCursor = 0;
}

static void PTMV_UpdateSourceStep(PartyWork *work) {
    const float step = CalculatePlanarMagnitude(work->latest.offset.x - work->latest.source.x, work->latest.offset.z - work->latest.source.z);
    work->sourceStepSum -= work->sourceSteps[work->sourceStepCursor];
    work->sourceSteps[work->sourceStepCursor] = step;
    work->sourceStepSum += step;
    if (++work->sourceStepCursor > 4)
        work->sourceStepCursor = 0;
    work->averageSourceStep = work->sourceStepSum * 0.19999999f;
}

void PTMV_ResetTrail(PartyWork *work) {
    int32_t index;
    Vector3 position;
    PTMV_ResetSourceSteps(work);
    CHAR_GetPosition(work->source, &position);
    for (index = 0; index < 50; ++index) {
        work->trail[(int16_t)(index)].source = position;
        work->trail[(int16_t)(index)].offset = position;
    }
    work->trailWriteIndex = 0;
    work->trailTargetIndex = 0;
    work->latest.source = position;
    work->latest.offset = position;
}

static void OffsetPoint(const Vector3 *position, int32_t yaw, Vector3 *output, float lateral, float forward) {
    output->x = position->x + njCos(yaw) * lateral + forward * njSin(yaw);
    output->z = position->z - lateral * njSin(yaw) + forward * njCos(yaw);
}

float PTMV_OffsetTrailPoint(PartyWork *work, const Vector3 *position, int32_t yaw, Vector3 *output, float lateral, float forward) {
    CollisionQuery query;
    OffsetPoint(position, yaw, output, lateral, forward);
    PTMV_TracePath(work, &query, position, output, 0.29999998f);
    if (query.shape.extended10.CCSQ_U1 result.flags.result == 2) {
        query.shape.extended10.CCSQ_U1 result.flags.result = 1;
        query.shape.extended10.CCSQ_U1 result.fraction = 0.0f;
    }
    if (query.shape.extended10.CCSQ_U1 result.flags.result != 1 || query.shape.extended10.CCSQ_U1 result.fraction > 1.0f)
        return lateral;
    if (!((lateral < 0.0f ? -lateral : lateral) * query.shape.extended10.CCSQ_U1 result.fraction / 1.0f > 0.19999999f)) {
        lateral = -lateral;
        OffsetPoint(position, yaw, output, lateral, forward);
        PTMV_TracePath(work, &query, position, output, 0.29999998f);
        if (query.shape.extended10.CCSQ_U1 result.flags.result == 2) {
            query.shape.extended10.CCSQ_U1 result.flags.result = 1;
            query.shape.extended10.CCSQ_U1 result.fraction = 0.0f;
        }
        if (query.shape.extended10.CCSQ_U1 result.flags.result != 1 || query.shape.extended10.CCSQ_U1 result.fraction > 1.0f)
            return lateral;
    }
    {
    const float fraction = query.shape.extended10.CCSQ_U1 result.fraction / 1.0f;
    output->x = SHEN_FMA(fraction, output->x - position->x, position->x);
    output->z = SHEN_FMA(fraction, output->z - position->z, position->z);
    }
    return lateral;
}

void PTMV_UpdateSourceTrail(PartyWork *work, float lateral, float forward) {
    Vector3 offset;
    CollisionQuery query;
    Vector3 saved;
    int32_t yaw;
    PartyTrailSegment *target;
    int32_t previous;
    Character *const source = work->source;
    work->latest.source = work->latest.offset;
    CHAR_GetPosition(source, &work->latest.offset);
    PTMV_UpdateSourceStep(work);
    previous = work->trailWriteIndex - 1;
    if (previous < 0)
        previous = 49;
    target = &work->trail[((int16_t)(previous))];
    yaw = MOTM_GetWorldYaw(source);
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(source));
    PTMV_OffsetTrailPoint(work, &work->latest.offset, yaw, &offset, lateral, forward);
    CHAR_GetPosition(source, &saved);
    CHAR_SetWorldPosition(source, &target->offset);
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(source));
    CHAR_SetWorldPosition(source, &saved);
    PTMV_TracePath(work, &query, &target->offset, &offset, 0.29f);
    if (query.shape.extended10.CCSQ_U1 result.flags.result &&
        (query.shape.extended10.CCSQ_U1 result.flags.result != 1 || !(query.shape.extended10.CCSQ_U1 result.fraction > 1.0f))) {
        if (++work->trailWriteIndex >= 50)
            work->trailWriteIndex = 0;
        if (work->trailTargetIndex == work->trailWriteIndex && ++work->trailTargetIndex >= 50)
            work->trailTargetIndex = 0;
    }
    {
    PartyTrailSegment *const entry = &work->trail[((int16_t)(work->trailWriteIndex))];
    entry->source = work->latest.offset;
    entry->offset = offset;
    }
}

void PTMV_SelectReachableTrail(Character *character, PartyWork *work, int32_t mode) {
    Vector3 position;
    CollisionQuery query;
    int32_t stop;
    int32_t index = work->trailWriteIndex;
    switch (mode) {
    case 0:
        stop = index + 1;
        if (stop >= 50)
            stop = 0;
        break;
    case 1:
        stop = work->trailTargetIndex;
        break;
    }
    CHAR_GetPosition(character, &position);
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    while (index != stop) {
        PTMV_TracePath(work, &query, &position, &work->trail[((int16_t)(index))].offset, 0.29f);
        if (!query.shape.extended10.CCSQ_U1 result.flags.result ||
            (query.shape.extended10.CCSQ_U1 result.flags.result == 1 && query.shape.extended10.CCSQ_U1 result.fraction > 1.0f))
            break;
        if (--index < 0)
            index = 49;
    }
    work->trailTargetIndex = index;
}

#endif
