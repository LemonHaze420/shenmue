void ReleaseCycleFace(MobjCycle *cycle) {
#if SHENMUE_IS_S1
    Character *const character = cycle->obj;
#else
    Character *const character = cycle->object;
#endif
    FaceWork *face;
    if (!character || !MOTM_HasComponent(character))
        return;
    if ((face = FACE_GetWork(character)) != nullptr) {
        FACE_SetExpressionState(face, 0, 0, 0);
        FACE_ReleaseCacheReference(face, 0, ((int8_t)(face->cacheIndex)));
    }
}
