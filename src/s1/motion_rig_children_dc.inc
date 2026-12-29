#if defined(SHENMUE_S1_SHC)
#pragma inline(MOTN_AimAtGrandchild)
#endif
static inline void MOTN_AimAtGrandchild(MotionNodeRuntime *child) {
    MotionNodeRuntime *const grandchild = child->children[0];
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    if (grandchild->translationKeys) {
        Matrix4x4 frame;
        float target[3];
        Matrix4x4_preTranslate(child->bindPosition->x, child->bindPosition->y, child->bindPosition->z);
        GetMatrix(&frame);
        target[0] = grandchild->effectorPosition.x;
        target[1] = grandchild->effectorPosition.y;
        target[2] = grandchild->effectorPosition.z;
        WorldToMatrixLocalPoint(&frame, (Vector3 *)target);
        Matrix4x4_RotateZY((Vector3 *)target);
    } else {
        MOTN_TranslateRotateNode(child);
    }
#else
    if (!grandchild->translationKeys) {
        MOTN_TranslateRotateNode(child);
    } else {
        Matrix4x4 frame;
        Vector3 target;
        njTranslate(nullptr, child->bindPosition->x, child->bindPosition->y, child->bindPosition->z);
        GetMatrix(&frame);
        target = grandchild->effectorPosition;
        WorldToMatrixLocalPoint(&frame, &target);
        Matrix4x4_RotateZY(&target);
    }
#endif
}

void MOTN_AimChildNode(MotionNodeRuntime *node) {
    MotionNodeRuntime *const child = node->children[0];
    MOTN_AimAtGrandchild(child);
    MOTN_ApplyHalfUpperBodyTurn();
    MOTN_STORE_RIG_MATRIX(child->transform);
}

void MOTN_AimChestNode(MotionNodeRuntime *node) {
    MotionNodeRuntime *const child = node->children[0];
    MOTN_AimAtGrandchild(child);
    MOTN_ApplyUpperBodyTurn();
    MOTN_STORE_RIG_MATRIX(child->transform);
}

void MOTN_AimHeadChild(MotionNodeRuntime *node, const Vector3 *target) {
    MotionNodeRuntime *const child = node->children[0];
    MotionNodeRuntime *const grandchild = child->children[0];
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    if (grandchild->translationKeys) {
        Matrix4x4 frame;
        float local[3];
        local[0] = target->x;
        local[1] = target->y;
        local[2] = target->z;
        Matrix4x4_preTranslate(child->bindPosition->x, child->bindPosition->y, child->bindPosition->z);
        GetMatrix(&frame);
        WorldToMatrixLocalPoint(&frame, (Vector3 *)local);
        Matrix4x4_RotateZY((Vector3 *)local);
    } else {
        MOTN_TranslateRotateNode(child);
    }
#else
    if (!grandchild->translationKeys) {
        MOTN_TranslateRotateNode(child);
    } else {
        Matrix4x4 frame;
        Vector3 local;
        local = *target;
        njTranslate(nullptr, child->bindPosition->x, child->bindPosition->y, child->bindPosition->z);
        GetMatrix(&frame);
        WorldToMatrixLocalPoint(&frame, &local);
        Matrix4x4_RotateZY(&local);
    }
#endif
    MOTN_STORE_RIG_MATRIX(child->transform);
}
