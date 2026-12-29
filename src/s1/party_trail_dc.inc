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
    if (++work->sourceStepCursor >= 5)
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

static void OffsetPoint(float lateral, float forward, const Vector3 *position, int32_t yaw, Vector3 *output) {
#if defined(SHENMUE_S1_SHC)
    output->x = position->x + lateral * CosFixed(yaw) + forward * SinFixed(yaw);
    output->z = position->z - lateral * SinFixed(yaw) + forward * CosFixed(yaw);
#else
    output->x = position->x + njCos(yaw) * lateral + forward * njSin(yaw);
    output->z = position->z - lateral * njSin(yaw) + forward * njCos(yaw);
#endif
}

#if defined(SHENMUE_S1_SHC)
float PTMV_OffsetTrailPoint(PartyWork *work, float lateral, float forward, const Vector3 *position, int32_t yaw, register Vector3 *output) {
#else
float PTMV_OffsetTrailPoint(PartyWork *work, const Vector3 *position, int32_t yaw, Vector3 *output, float lateral, float forward) {
#endif
    CollisionQuery query;
    OffsetPoint(lateral, forward, position, yaw, output);
    PTMV_TracePath(work, &query, position, output, 0.29999998f);
    if (query.shape.extended10.CCSQ_U1 result.flags.result == 2) {
        query.shape.extended10.CCSQ_U1 result.flags.result = 1;
        query.shape.extended10.CCSQ_U1 result.fraction = 0.0f;
    }
    if (query.shape.extended10.CCSQ_U1 result.flags.result != 1 || query.shape.extended10.CCSQ_U1 result.fraction > 1.0f)
        return lateral;
    if (!((lateral < 0.0f ? -lateral : lateral) * query.shape.extended10.CCSQ_U1 result.fraction / 1.0f > 0.19999999f)) {
        lateral = -lateral;
        OffsetPoint(lateral, forward, position, yaw, output);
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
#if defined(SHENMUE_S1_SHC)
    PTMV_OffsetTrailPoint(work, lateral, forward, &work->latest.offset, yaw, &offset);
#else
    PTMV_OffsetTrailPoint(work, &work->latest.offset, yaw, &offset, lateral, forward);
#endif
    CHAR_GetPosition(source, &saved);
    CHAR_SetWorldPosition(source, &target->offset);
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(source));
    CHAR_SetWorldPosition(source, &saved);
    PTMV_TracePath(work, &query, &target->offset, &offset, 0.29f);
    if (query.shape.extended10.CCSQ_U1 result.flags.result &&
        (query.shape.extended10.CCSQ_U1 result.flags.result != 1 || !(query.shape.extended10.CCSQ_U1 result.fraction > 1.0f))) {
        if (++work->trailWriteIndex >= 50)
            work->trailWriteIndex = 0;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        if (work->trailTargetIndex == work->trailWriteIndex) {
            if (++work->trailTargetIndex >= 50)
                work->trailTargetIndex = 0;
        }
#else
        if (work->trailTargetIndex == work->trailWriteIndex && ++work->trailTargetIndex >= 50)
            work->trailTargetIndex = 0;
#endif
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
