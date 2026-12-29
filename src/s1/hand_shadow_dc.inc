void Recursive_RenderShadowCasters(Matrix4x4 *matrices, ShadowCaster *caster) {
    ShadowVolume *const volume = &caster->volume;
    const Vector3 *normals = ((const Vector3 *)(caster->sourceNormals));
    const Vector3 *source = ((const Vector3 *)(caster->sourceVertices));
    Vector3 *vertices = ((Vector3 *)(volume->vertices));
    ShadowFace *faces = ((ShadowFace *)(volume->faces));
#if SHENMUE_IS_S1
    int32_t index;
    if (caster->nodeId == -65)
        index = 0;
    else
        index = (&g_shadowMatrixIndices[0])[caster->nodeId];
    LoadMatrix(matrices + index);
    if (index == 0)
        Matrix4x4_RotateAroundZ_Wrapper(0x4000);
#else
    const int32_t matrixIndex = caster->nodeId == -65 ? 0 : (&g_shadowMatrixIndices[0])[caster->nodeId];
    int32_t index;
    LoadMatrix(matrices + matrixIndex);
    if (matrixIndex == 0)
        Matrix4x4_RotateAroundZ_Wrapper(0x4000);
#endif
    for (index = 0; index < volume->vertexCount; ++index)
        Matrix4x4_TransformPoint(source++, vertices++);
    for (index = 0; index < volume->faceCount; ++index)
        Matrix4x4_Transform(normals++, &(faces++)->normal);
    GetPreviousMatrix(nullptr);
    g_shadowCasterList[0] = volume;
    DrawShadowVolumes(g_shadowCasterList, &g_moveShadow);
    if (caster->child)
        Recursive_RenderShadowCasters(matrices, ((ShadowCaster *)(caster->child)));
    if (caster->sibling)
        Recursive_RenderShadowCasters(matrices, ((ShadowCaster *)(caster->sibling)));
}

void HND_DrawArmShadow(Character *character, int32_t side) {
    Vector3 position;
    Vector3 point;
    Vector3 direction;
    int16_t index;
    Matrix4x4 *matrices = HND_GetJointMatrices(character, side);
    if (!matrices)
        return;

    CHAR_GetPosition(character, &position);
    g_shadowStrength = 128;
    g_moveShadow.flags &= ~1U;
    g_shadowLength = 50.0f;
    for (index = 0; index < 32; ++index) {
        int32_t draw;
        uint32_t type;
        if (!(CHAR_GetLightMask(character) & (1 << index)) || GetLightEnabled(index) != 1)
            continue;

        type = GetLightBaseType(index);
        if (type == 2) {
            GetLightDirection(index, &point);
            Matrix4x4_Transform(&point, &point);
            njUnitVector(&point);
            g_shadowLightDirection.x = -point.x;
            g_shadowLightDirection.y = -point.y;
            g_shadowLightDirection.z = -point.z;
            g_moveShadow.flags &= ~1U;
            draw = 1;
        } else if (type == 3 || type == 4) {
            float distance;
            GetLightPosition(index, &point);
            direction.x = point.x - position.x;
            direction.y = point.y - position.y;
            direction.z = point.z - position.z;
            distance = SHEN_SQRT(SHEN_FMA(direction.z, direction.z, SHEN_FMA(direction.x, direction.x, direction.y * direction.y)));
            if (distance > CHAR_GetLightRadius(character)) {
                draw = 0;
            } else {
                Matrix4x4_Transform(&direction, &direction);
                njUnitVector(&direction);
                g_shadowLightDirection.x = direction.x;
                g_shadowLightDirection.y = direction.y;
                g_shadowLightDirection.z = direction.z;
                draw = 1;
            }
        } else {
            draw = 0;
        }
        if (draw) {
            ShadowCaster *const casters = g_armShadowCasters;
            Matrix4x4_Push(nullptr);
            Recursive_RenderShadowCasters(matrices, casters);
            Matrix4x4_Pop(1);
        }
    }
}
