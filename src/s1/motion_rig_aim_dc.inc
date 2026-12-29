void MOTN_ApplyRotationAim(MotionNodeRuntime *node, const Vector3 *target) {
#if defined(SHENMUE_S1_SHC)
    float local[3];
    Matrix4x4 frame;
#else
    Matrix4x4 frame;
    Vector3 local;
#endif
    const Vector3s *rotation = &node->bindEuler;
    Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_StoreCurrentPairs(node->transform);
    local[0] = target->x;
    local[1] = target->y;
    local[2] = target->z;
    GetMatrix(&frame);
    WorldToMatrixLocalPoint(&frame, (Vector3 *)local);
    Matrix4x4_RotateZY((Vector3 *)local);
#else
    GetMatrix(node->transform);
    GetMatrix(&frame);
    local = *target;
    WorldToMatrixLocalPoint(&frame, &local);
    Matrix4x4_RotateZY(&local);
#endif
}

void MOTN_ApplyBindRotationAim(MotionNodeRuntime *node, const Vector3 *target) {
#if defined(SHENMUE_S1_SHC)
    float local[3];
    Matrix4x4 frame;
#else
    Matrix4x4 frame;
    Vector3 local;
#endif
    Matrix4x4_SetViewMatrixFromEuler(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);

#if defined(SHENMUE_S1_SHC)
    local[0] = target->x;
    local[1] = target->y;
    local[2] = target->z;
    GetMatrix(&frame);
    WorldToMatrixLocalPoint(&frame, (Vector3 *)local);
    Matrix4x4_RotateZY((Vector3 *)local);
#else
    GetMatrix(&frame);
    local = *target;
    WorldToMatrixLocalPoint(&frame, &local);
    Matrix4x4_RotateZY(&local);
#endif
}

void MOTN_BlendPosition(float amount, Vector3 *output, const Vector3 *source, const Vector3 *active) {
#if defined(SHENMUE_S1_SHC)
    int32_t axis;
    for (axis = 0; axis < 3; ++axis)
        ((float *)output)[axis] = SHEN_FMA(1.0f - amount, ((const float *)source)[axis], amount * ((const float *)active)[axis]);
#else
    const float inverse = 1.0f - amount;
    output->x = SHEN_FMA(inverse, source->x, amount * active->x);
    output->y = SHEN_FMA(inverse, source->y, amount * active->y);
    output->z = SHEN_FMA(inverse, source->z, amount * active->z);
#endif
}
