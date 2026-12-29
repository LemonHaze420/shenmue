void PTMV_TracePath(PartyWork *work, CollisionQuery *query, const Vector3 *start, const Vector3 *end, float radius) {
    uint32_t hit;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    int32_t result;
#endif
    Character *character;
    const CollisionQuery *shape;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    query->mode = query->shape.extended10.CCSQ_U type = CQ_Unknown10;
#else
    query->mode = CQ_Unknown10;
    query->shape.extended10.CCSQ_U type = CQ_Unknown10;
#endif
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
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
            result = query->shape.extended10.CCSQ_U1 result.flags.result;
            if (result == 1)
#else
            if (query->shape.extended10.CCSQ_U1 result.flags.result == 1)
#endif
                hit = 1;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
            else if (result == 2) {
#else
            else if (query->shape.extended10.CCSQ_U1 result.flags.result == 2) {
#endif
                hit = 2;
                break;
            }
        }
        shape = COLS_NextCharacterCollisionShape(&character);
    }
    query->shape.extended10.CCSQ_U1 result.flags.result = hit;
}
