#if SHENMUE_IS_DEMO
#define MOTN_ROOT_KIND(node) ((node)->kind)
#else
#define MOTN_ROOT_KIND(node) ((node)->nodeKind)
#endif
#define MOTN_MIRROR_ROOT_AXIS(frame, node, axis) \
    ((int32_t)((float)(frame)->currentWords[0][axis] * kMotionMirrorDirections[MOTN_ROOT_KIND(node)][axis] \
        - kMotionMirrorDirections[MOTN_ROOT_KIND(node)][(axis) + 3] * 65536.0f))

#if SHENMUE_IS_DEMO
void MOTN_ApplyRawRootTransform(MotionInformationPrefix *motion, SHEN_CONST MotionRawFrameContext *context, MotionNodeRuntime *node) {
#else
void MOTN_ApplyRawRootTransform(MotionInformationWork *motion, SHEN_CONST MotionRawFrameContext *context, MotionNodeRuntime *node) {
#endif
    const Vector3 *translate;
    UnitCurrentMatrix();
#if SHENMUE_IS_DEMO
    translate = &motion->rootReferencePosition;
#else
    translate = &motion->rootPreTranslate;
#endif
    Matrix4x4_preTranslate(translate->x, translate->y, translate->z);
#if SHENMUE_IS_DEMO
    Matrix4x4_RotateAroundY_Wrapper((uint16_t)motion->rootRotation.y);
#else
    Matrix4x4_RotateAroundY_Wrapper((uint16_t)motion->entityEuler.y);
#endif
    translate = &context->rootPosition;
    Matrix4x4_preTranslate(translate->x, translate->y, translate->z);
    if (g_motnMirror) {
        Matrix4x4_SetViewMatrixFromEuler(
            MOTN_MIRROR_ROOT_AXIS(context, node, 0), MOTN_MIRROR_ROOT_AXIS(context, node, 1), MOTN_MIRROR_ROOT_AXIS(context, node, 2));
    } else {
        const int16_t *words = context->currentWords[0];
        Matrix4x4_SetViewMatrixFromEuler((uint16_t)words[0], (uint16_t)words[1], (uint16_t)words[2]);
    }
}

#undef MOTN_MIRROR_ROOT_AXIS
#undef MOTN_ROOT_KIND
