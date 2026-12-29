#define MT5_APPLY_LOCAL_TRANSFORM(node) do { \
    const Vector3 *position = &(node)->position; \
    Matrix4x4_preTranslate(position->x, position->y, position->z); \
    if ((node)->rotation.z) \
        Matrix4x4_RotateAroundZ_Wrapper((node)->rotation.z); \
    if ((node)->rotation.y) \
        Matrix4x4_RotateAroundY_Wrapper((node)->rotation.y); \
    if ((node)->rotation.x) \
        Matrix4x4_RotateAroundX_Wrapper((node)->rotation.x); \
    { \
        const Vector3 *scale = &(node)->scale; \
        if (scale->x != 1.0f || scale->y != 1.0f || scale->z != 1.0f) { \
            const Vector3 *applied = &(node)->scale; \
            Matrix4x4_Scale(applied->x, applied->y, applied->z); \
        } \
    } \
} while (0)
