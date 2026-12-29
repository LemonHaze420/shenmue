#define MRT_MATRIX(name) Matrix4x4_##name

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#pragma inline(MOTN_TranslateEffector)
static void MOTN_TranslateEffector(const Vector3 *position) {
    Matrix4x4_preTranslate(position->x, position->y, position->z);
}

#pragma inline(MOTN_RotateBindEuler)
static void MOTN_RotateBindEuler(const Vector3s *rotation) {
    Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
}
#else
#define MOTN_TranslateEffector(position) njTranslate(nullptr, (position)->x, (position)->y, (position)->z)
#define MOTN_RotateBindEuler(rotation) Matrix4x4_SetViewMatrixFromEuler((rotation)->x, (rotation)->y, (rotation)->z)
#endif

#if defined(SHENMUE_S1_SHC)
#define MOTN_LOAD_RIG_MATRIX Matrix4x4_LoadCurrentPairs
#define MOTN_STORE_RIG_MATRIX Matrix4x4_StoreCurrentPairs
#else
#define MOTN_LOAD_RIG_MATRIX LoadMatrix
#define MOTN_STORE_RIG_MATRIX GetMatrix
#endif

void MOTN_TranslateRotateNode(MotionNodeRuntime *node) {
    MOTN_TranslateEffector(&node->effectorPosition);
    MOTN_RotateBindEuler(&node->bindEuler);
    MOTN_STORE_RIG_MATRIX(node->transform);
    node->MNR_U_U bindFlags |= 2U;
}

void MOTN_BuildBoneTransform(MotionNodeRuntime *node) {
    MOTN_TranslateEffector(&node->effectorPosition);
#if SHENMUE_IS_DEMO
    GetMatrix(&g_motnBoneFrame);
#endif
    MOTN_RotateBindEuler(&node->bindEuler);
    Matrix4x4_Push(nullptr);
    MOTN_SolveBoneTransform(node);
    MRT_MATRIX(Pop)(1);
    MOTN_STORE_RIG_MATRIX(node->transform);
    node->MNR_U_U bindFlags |= 2U;
}

#if SHENMUE_IS_S1

void MOTN_ApplyHeadTransform(MotionNodeRuntime *node) {
#if defined(SHENMUE_S1_SHC)
    Matrix4x4 blended;
    float target[3];
    Vector3 *targetPoint;
    MOTN_TranslateEffector(&node->effectorPosition);
    targetPoint = (Vector3 *)target;
    targetPoint->x = node->children[0]->children[0]->effectorPosition.x;
    targetPoint->y = node->children[0]->children[0]->effectorPosition.y;
    targetPoint->z = node->children[0]->children[0]->effectorPosition.z;
    MOTN_TransformHeadTarget(&g_motnHeadFrame, &node->children[0]->children[0]->effectorPosition, targetPoint);
#else
    MotionNodeRuntime *targetNode;
    Vector3 target;
    Vector3 *const targetPoint = &target;
    njTranslate(nullptr, node->effectorPosition.x, node->effectorPosition.y, node->effectorPosition.z);
    targetNode = node->children[0]->children[0];
    target = targetNode->effectorPosition;
    MOTN_TransformHeadTarget(&g_motnHeadFrame, &targetNode->effectorPosition, targetPoint);
#endif
    if (0.0f == g_pMotion->blendScratch[3]) {
#if defined(SHENMUE_S1_SHC)
        MOTN_RotateBindEuler(&node->bindEuler);
#else
        MATRIX_CALL(SetViewMatrixFromEuler)(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
#endif
        Matrix4x4_Push(nullptr);
        MOTN_AimHeadChild(node, targetPoint);
        MATRIX_CALL(Pop)(1);
    } else {
#if !defined(SHENMUE_S1_SHC)
        Matrix4x4 blended;
#endif
        Matrix4x4_Push(nullptr);
        Matrix4x4_Push(nullptr);
        MOTN_ApplyRotationAim(node, targetPoint);
        GetMatrix(&g_motnBlendEndFrame);
        MATRIX_CALL(Pop)(1);
        Matrix4x4_Invert(nullptr);
        MATRIX_CALL(Multiply)(&g_motnBlendEndFrame);
        GetMatrix(&g_motnBlendEndFrame);
        MATRIX_CALL(Pop)(1);
        Matrix4x4_Push(nullptr);
        Matrix4x4_Push(nullptr);
        MOTN_ApplyBindRotationAim(node, targetPoint);
        GetMatrix(&g_motnBlendStartFrame);
        MATRIX_CALL(Pop)(1);
        Matrix4x4_Invert(nullptr);
        MATRIX_CALL(Multiply)(&g_motnBlendStartFrame);
        GetMatrix(&g_motnBlendStartFrame);
        MATRIX_CALL(Pop)(1);

        MATRIX_CALL(Multiply)(
            MOTN_InterpolateMatrices(g_pMotion->blendScratch[3], &blended, &g_motnBlendEndFrame, &g_motnBlendStartFrame) ? &blended : &g_motnBlendStartFrame);
        MOTN_STORE_RIG_MATRIX(node->children[0]->transform);
    }
    MOTN_STORE_RIG_MATRIX(node->transform);
    node->u.u.bindFlags |= 2U;
}

#endif

void MOTN_ApplyChestTransform(MotionNodeRuntime *node) {
    MOTN_TranslateEffector(&node->effectorPosition);
    MOTN_RotateBindEuler(&node->bindEuler);
    Matrix4x4_Push(nullptr);
    MOTN_AimChestNode(node);
    MRT_MATRIX(Pop)(1);
    MOTN_STORE_RIG_MATRIX(node->transform);
    node->MNR_U_U bindFlags |= 2U;
}

void MOTN_AdoptNodeTransform(MotionNodeRuntime *node) {
    MOTN_LOAD_RIG_MATRIX(node->transform);
#if SHENMUE_IS_DEMO
    if (node->nodeId == 9) {
        njRotateX(nullptr, ((int32_t)(((float)(-((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend)));
        MOTN_STORE_RIG_MATRIX(node->transform);
        g_pMotion->rightHandTwistYaw = ((int32_t)(((float)(((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend));
    }
    if (node->nodeId == 15) {
        njRotateX(nullptr, ((int32_t)(((float)(-((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend)));
        MOTN_STORE_RIG_MATRIX(node->transform);
        g_pMotion->leftHandTwistYaw = ((int32_t)(((float)(((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend));
    }
#endif
    node->MNR_U_U bindFlags |= 2U;
}

void MOTN_PublishNodeState(MotionNodeRuntime *node) {
#if SHENMUE_IS_DEMO
    if (node->nodeId == 9) {
        MOTN_LOAD_RIG_MATRIX(node->transform);
        njRotateX(nullptr, ((int32_t)(((float)(-((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend)));
        MOTN_STORE_RIG_MATRIX(node->transform);
        g_pMotion->rightHandTwistYaw = ((int32_t)(((float)(((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend));
    }
    if (node->nodeId == 15) {
        MOTN_LOAD_RIG_MATRIX(node->transform);
        njRotateX(nullptr, ((int32_t)(((float)(-((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend)));
        MOTN_STORE_RIG_MATRIX(node->transform);
        g_pMotion->leftHandTwistYaw = ((int32_t)(((float)(((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend));
    }
#endif
    node->MNR_U_U bindFlags |= 2U;
}

#undef MOTN_LOAD_RIG_MATRIX

void MOTN_ApplyRootTransform(MotionNodeRuntime *node) {
    MOTN_TranslateEffector(&node->effectorPosition);
    if (g_motnEntityEuler)
        MRT_MATRIX(SetViewMatrixFromEuler)(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
    MOTN_RotateBindEuler(&node->bindEuler);
    MOTN_STORE_RIG_MATRIX(node->transform);
    node->MNR_U_U bindFlags |= 2U;
}

void MOTN_ApplyTransformation(MotionNodeRuntime *node) {
    MOTN_TranslateEffector(&node->effectorPosition);
    MOTN_RotateBindEuler(&node->bindEuler);
    Matrix4x4_Push(nullptr);
    MOTN_AimChildNode(node);
    MRT_MATRIX(Pop)(1);
    MOTN_STORE_RIG_MATRIX(node->transform);
    node->MNR_U_U bindFlags |= 2U;
}

void MOTN_TranslateNode(MotionNodeRuntime *node) {
    Matrix4x4_preTranslate(node->bindPosition->x, node->bindPosition->y, node->bindPosition->z);
    MOTN_STORE_RIG_MATRIX(node->transform);
    node->MNR_U_U bindFlags |= 2U;
#if SHENMUE_IS_S1
    if (node->nodeId == 38 && (g_pMotion->rootAngleFlags & 0x80U))
        GetMatrix(&g_motnHeadFrame);
#endif
}

void MOTN_ApplyAnkleFrame(MotionNodeRuntime *node) {
    Vector3 position;
    Vector3 *const translation = &position;
    (void)node;
    GetTranslation(translation);
    UnitCurrentMatrix();
    Matrix4x4_preTranslate(translation->x, translation->y, translation->z);
    if (g_motnEntityEuler)
        MRT_MATRIX(SetViewMatrixFromEuler)(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
}

void MOTN_AdjustLookTargets(MotionNodeRuntime *node, int32_t first, int32_t second) {
#if SHENMUE_IS_S1
    if (g_pMotion->rootAngleFlags & 0x80U)
        return;
#endif
    GetMatrix(&g_motnHeadFrame);
    MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &(node + second)->effectorPosition, &(node + second)->effectorPosition);
    MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &(node + first)->effectorPosition, &(node + first)->effectorPosition);
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/motion_rig_children_dc.inc"
#endif
